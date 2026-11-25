#include <OLED.h>

extern I2C_HandleTypeDef hi2c2;

// 写命令
void OLED_WriteCmd(uint8_t cmd)
{
    uint8_t retry = 3;
    while(retry--)
    {
        if(HAL_I2C_Mem_Write(&hi2c2, OLED_ADDRESS, 0x00, 1, &cmd, 1, 50) == HAL_OK)
        {
            return;
        }
    }
    I2C2_Bus_Reset(); // 多次失败自动复位总线
}
// 写数据
void OLEDD(uint8_t data)
{
    uint8_t retry = 3;
    while(retry--)
    {
        if(HAL_I2C_Mem_Write(&hi2c2, OLED_ADDRESS, 0x40, 1, &data, 1, 50) == HAL_OK)
        {
            return;
        }
    }
    I2C2_Bus_Reset();
}

// 设置坐标
void OLEDS(uint8_t y, uint8_t x)
{
    OLED_WriteCmd(0xb0 + y);
    OLED_WriteCmd(((x & 0xf0) >> 4) | 0x10);
    OLED_WriteCmd((x & 0x0f) | 0x01);
}

// I2C2 默认引脚：PB10 = SCL，PB11 = SDA；如果你的引脚不同，对应修改
void I2C2_Bus_Reset(void)
{
    // 1. 反初始化外设，清空所有错误标志
    HAL_I2C_DeInit(&hi2c2);

    // 2. 配置为开漏输出，手动发9个时钟释放SDA
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_10 | GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET);
    for(uint8_t i = 0; i < 9; i++)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_RESET);
        HAL_Delay(1);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET);
        HAL_Delay(1);
    }

    // 3. 重新初始化I2C2外设
    HAL_I2C_Init(&hi2c2);
}
// OLED初始化
void OLED_Init(void)
{
    HAL_Delay(100);
    OLED_WriteCmd(0xAE); // 关闭显示
    OLED_WriteCmd(0x20); // 设置内存地址模式
    OLED_WriteCmd(0x10); // 页地址模式
    OLED_WriteCmd(0xb0); // 设置页起始地址
    OLED_WriteCmd(0xc8); // 行扫描方向
    OLED_WriteCmd(0x00); // 低位列地址
    OLED_WriteCmd(0x10); // 高位列地址
    OLED_WriteCmd(0x40); // 起始行地址
    OLED_WriteCmd(0x81); // 对比度设置
    OLED_WriteCmd(0xFF); // 对比度最大
    OLED_WriteCmd(0xa1); // 段重映射
    OLED_WriteCmd(0xa6); // 正常显示
    OLED_WriteCmd(0xa8); // 多路复用率
    OLED_WriteCmd(0x3F); // 1/64
    OLED_WriteCmd(0xa4); // 全局显示开启
    OLED_WriteCmd(0xd3); // 显示偏移
    OLED_WriteCmd(0x00); // 无偏移
    OLED_WriteCmd(0xd5); // 时钟分频
    OLED_WriteCmd(0xf0); // 分频值
    OLED_WriteCmd(0xd9); // 预充电周期
    OLED_WriteCmd(0x22);
    OLED_WriteCmd(0xda); // 引脚配置
    OLED_WriteCmd(0x12);
    OLED_WriteCmd(0xdb); // VCOMH
    OLED_WriteCmd(0x20);
    OLED_WriteCmd(0x8d); // 电荷泵
    OLED_WriteCmd(0x14); // 开启电荷泵
    OLED_WriteCmd(0xaf); // 开启显示
    OLED_Clear();
}

// 清屏
void OLED_Clear(void)
{
    uint8_t i, n;
    for(i = 0; i < 8; i++)
    {
        OLED_WriteCmd(0xb0 + i);
        OLED_WriteCmd(0x00);
        OLED_WriteCmd(0x10);
        for(n = 0; n < 128; n++)
            OLEDD(0x00);
    }
}





/* 6x8 数字 0~9 点阵 */
static const uint8_t OLED_NumFont[10][6] =
{
    {0x3E, 0x51, 0x49, 0x45, 0x3E, 0x00},  /* 0 */
    {0x00, 0x42, 0x7F, 0x40, 0x00, 0x00},  /* 1 */
    {0x42, 0x61, 0x51, 0x49, 0x46, 0x00},  /* 2 */
    {0x21, 0x41, 0x45, 0x4B, 0x31, 0x00},  /* 3 */
    {0x18, 0x14, 0x12, 0x7F, 0x10, 0x00},  /* 4 */
    {0x27, 0x45, 0x45, 0x45, 0x39, 0x00},  /* 5 */
    {0x3C, 0x4A, 0x49, 0x49, 0x30, 0x00},  /* 6 */
    {0x01, 0x71, 0x09, 0x05, 0x03, 0x00},  /* 7 */
    {0x36, 0x49, 0x49, 0x49, 0x36, 0x00},  /* 8 */
    {0x06, 0x49, 0x49, 0x29, 0x1E, 0x00}   /* 9 */
};

/* 负号点阵 */
static const uint8_t OLED_MinusFont[6] =
{
    0x08, 0x08, 0x08, 0x08, 0x08, 0x00
};

/* 显示一个数字字符，x 为列，y 为页 */
void OLED_ShowNumChar(uint8_t y, uint8_t x, char num)
{
    uint8_t i;

    if(num < '0' || num > '9')
        return;

    OLEDS(y, x);

    for(i = 0; i < 6; i++)
    {
        OLEDD(OLED_NumFont[num - '0'][i]);
    }
}

/* 显示负号 */
void OLED_ShowMinus(uint8_t y, uint8_t x)
{
    uint8_t i;

    OLEDS(y, x);

    for(i = 0; i < 6; i++)
    {
        OLEDD(OLED_MinusFont[i]);
    }
}

/* 显示一个整数，支持负数 */
void OLED_ShowInt(uint8_t y, uint8_t x, int num)
{
    char buf[12];
    uint8_t i = 0;
    uint8_t len;
    int temp;

    if(num < 0)
    {
        OLED_ShowMinus(y, x);
        x += 6;
        temp = -num;
    }
    else
    {
        temp = num;
    }

    /* 把数字拆成字符串 */
    if(temp == 0)
    {
        buf[i++] = '0';
    }
    else
    {
        while(temp > 0)
        {
            buf[i++] = (char)(temp % 10 + '0');
            temp /= 10;
        }
    }

    len = i;

    /* 逆序显示 */
    while(i > 0)
    {
        OLED_ShowNumChar(y, x, buf[i - 1]);
        x += 6;
        i--;
    }
}

// 显示浮点数：最大3位整数 + 1位小数，支持负数
// ye: 页坐标  wei: 列坐标  shu: 待显示浮点数
void OLED4(uint8_t ye, uint8_t wei, float shu)
{
    // 1. 符号处理 + 全范围限制
    if (shu < 0)
    {
        OLED_ShowMinus(ye, wei);
        wei += 6;
        shu = -shu;
    }
    if (shu > 999.9f) shu = 999.9f; // 限制最大值，防止溢出

    // 2. 四舍五入转整数，int_part改用uint16_t
    uint16_t temp = (uint16_t)(shu * 10.0f + 0.5f);
    uint16_t int_part = temp / 10;
    uint8_t dec_part = temp % 10;

    uint8_t bai = int_part / 100;
    uint8_t shi = (int_part / 10) % 10;
    uint8_t ge  = int_part % 10;

    // 3. 显示整数部分（高位消零，逻辑不变）
    if (bai != 0)
    {
        OLED_ShowNumChar(ye, wei, bai + '0');
        wei += 6;
        OLED_ShowNumChar(ye, wei, shi + '0');
        wei += 6;
        OLED_ShowNumChar(ye, wei, ge + '0');
        wei += 6;
    }
    else if (shi != 0)
    {
        OLED_ShowNumChar(ye, wei, shi + '0');
        wei += 6;
        OLED_ShowNumChar(ye, wei, ge + '0');
        wei += 6;
    }
    else
    {
        OLED_ShowNumChar(ye, wei, ge + '0');
        wei += 6;
    }

    // 4. 小数点
    OLEDS(ye, wei);
    OLEDD(0x00);
    OLEDD(0x03);
    wei += 2;

    // 5. 小数位
    OLED_ShowNumChar(ye, wei, dec_part + '0');
}
