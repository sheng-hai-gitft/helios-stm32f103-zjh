#ifndef BSP_I2C_HPP
#define BSP_I2C_HPP

#include <cstdint>
#include <variant>

namespace bsp {

// 传输方向
enum class I2cDir { Read, Write };

// 错误类型（不同错误对应不同处理）
enum class I2cError {
    NotOpen,    // 总线未开启
    ParamErr,   // 参数非法
    Busy,       // 总线忙
    Nack,       // 从机无应答/硬件错误
    Timeout     // 传输超时（总线死锁典型）
};

// 统一返回：成功=传输字节数，失败=错误类型
using I2cResult = std::variant<uint16_t, I2cError>;

/**
 * @brief  开启指定I2C总线并设置时钟
 * @param  bus_num: 1=I2C1，2=I2C2
 * @param  clock_hz: 时钟频率，100000=标准模式，400000=快速模式
 * @retval true=成功
 */
bool i2c_open(uint8_t bus_num, uint32_t clock_hz);

/**
 * @brief  关闭指定I2C总线
 * @param  bus_num: 1/2
 */
void i2c_close(uint8_t bus_num);

/**
 * @brief  唯一通讯接口：寄存器读写（阻塞式）
 * @param  bus_num: 1=I2C1，2=I2C2
 * @param  dev_addr: 从机7位地址
 * @param  reg: 从机寄存器地址
 * @param  buf: 数据缓冲区
 * @param  len: 传输字节数
 * @param  dir: Read/Write
 * @param  timeout_ms: 超时时间
 */
I2cResult i2c_mem_transfer(uint8_t bus_num,
                           uint8_t dev_addr,
                           uint8_t reg,
                           uint8_t* buf,
                           uint16_t len,
                           I2cDir dir,
                           uint32_t timeout_ms = 100);

/**
 * @brief  软件复位指定总线（解决死锁）
 * @param  bus_num: 1/2
 */
void i2c_bus_reset(uint8_t bus_num);

} // namespace bsp

#endif