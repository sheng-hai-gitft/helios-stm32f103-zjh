#include "bsp_i2c.hpp"
#include "stm32f1xx_hal.h"

// CubeMX 生成的全局I2C句柄
extern I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hi2c2;

namespace bsp {
namespace { // 内部私有：外部看不到

// 两路总线各自的初始化状态
bool g_is_opened[2] = {false, false};

// 根据总线号获取HAL句柄
I2C_HandleTypeDef* get_handle(uint8_t bus_num)
{
    if(bus_num == 1) return &hi2c1;
    if(bus_num == 2) return &hi2c2;
    return nullptr;
}

// 获取对应引脚（总线复位用）
bool get_pins(uint8_t bus_num, GPIO_TypeDef*& scl_port, uint16_t& scl_pin,
              GPIO_TypeDef*& sda_port, uint16_t& sda_pin)
{
    if(bus_num == 1) {
        scl_port = GPIOB; scl_pin = GPIO_PIN_6;
        sda_port = GPIOB; sda_pin = GPIO_PIN_7;
        return true;
    }
    else if(bus_num == 2) {
        scl_port = GPIOB; scl_pin = GPIO_PIN_10;
        sda_port = GPIOB; sda_pin = GPIO_PIN_11;
        return true;
    }
    return false;
}

} // namespace

// ========== 对外函数实现 ==========

bool i2c_open(uint8_t bus_num, uint32_t clock_hz)
{
    auto* hi2c = get_handle(bus_num);
    if(!hi2c) return false;

    HAL_I2C_DeInit(hi2c);
    hi2c->Init.ClockSpeed = clock_hz;
    hi2c->Init.OwnAddress1 = 0;
    hi2c->Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c->Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c->Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c->Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

    uint8_t idx = bus_num - 1;
    g_is_opened[idx] = (HAL_I2C_Init(hi2c) == HAL_OK);
    return g_is_opened[idx];
}

void i2c_close(uint8_t bus_num)
{
    auto* hi2c = get_handle(bus_num);
    if(!hi2c) return;

    uint8_t idx = bus_num - 1;
    if(g_is_opened[idx]) {
        HAL_I2C_DeInit(hi2c);
        g_is_opened[idx] = false;
    }
}

I2cResult i2c_mem_transfer(uint8_t bus_num,
                           uint8_t dev_addr,
                           uint8_t reg,
                           uint8_t* buf,
                           uint16_t len,
                           I2cDir dir,
                           uint32_t timeout_ms)
{
    uint8_t idx = bus_num - 1;
    if(bus_num != 1 && bus_num != 2) return I2cError::ParamErr;
    if(!g_is_opened[idx])            return I2cError::NotOpen;
    if(!buf || len == 0)             return I2cError::ParamErr;

    auto* hi2c = get_handle(bus_num);
    uint16_t dev_addr_8b = static_cast<uint16_t>(dev_addr << 1);
    HAL_StatusTypeDef hal_ret;

    // 阻塞式读写：函数不返回，直到完成/出错/超时
    if(dir == I2cDir::Read) {
        hal_ret = HAL_I2C_Mem_Read(hi2c, dev_addr_8b, reg,
                                   I2C_MEMADD_SIZE_8BIT, buf, len, timeout_ms);
    } else {
        hal_ret = HAL_I2C_Mem_Write(hi2c, dev_addr_8b, reg,
                                    I2C_MEMADD_SIZE_8BIT, buf, len, timeout_ms);
    }

    // 映射HAL状态到自定义错误
    switch(hal_ret) {
        case HAL_OK:      return len;
        case HAL_BUSY:    return I2cError::Busy;
        case HAL_ERROR:   return I2cError::Nack;
        case HAL_TIMEOUT: return I2cError::Timeout;
        default:          return I2cError::Nack;
    }
}

void i2c_bus_reset(uint8_t bus_num)
{
    GPIO_TypeDef *scl_port, *sda_port;
    uint16_t scl_pin, sda_pin;
    if(!get_pins(bus_num, scl_port, scl_pin, sda_port, sda_pin))
        return;

    // 切换为开漏输出，软件发时钟释放总线
    GPIO_InitTypeDef gpio_cfg = {0};
    gpio_cfg.Pin = scl_pin | sda_pin;
    gpio_cfg.Mode = GPIO_MODE_OUTPUT_OD;
    gpio_cfg.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(scl_port, &gpio_cfg);

    // 标准复位：9个时钟脉冲释放SDA
    HAL_GPIO_WritePin(sda_port, sda_pin, GPIO_PIN_SET);
    for(int i = 0; i < 9; i++) {
        HAL_GPIO_WritePin(scl_port, scl_pin, GPIO_PIN_RESET);
        HAL_Delay(1);
        HAL_GPIO_WritePin(scl_port, scl_pin, GPIO_PIN_SET);
        HAL_Delay(1);
    }

    // 恢复硬件I2C模式
    auto* hi2c = get_handle(bus_num);
    if(hi2c) HAL_I2C_Init(hi2c);
}

} // namespace bsp