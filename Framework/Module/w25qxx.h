#ifndef __W25QXX_H
#define __W25QXX_H

#include "main.h"
#include <stdint.h>
#include <stdbool.h>
#include "stm32f1xx_hal.h"

/* 芯片ID定义 */
#define W25Q80      0xEF13
#define W25Q16      0xEF14
#define W25Q32      0xEF15
#define W25Q64      0xEF16
#define W25Q128     0xEF17
#define W25Q256     0xEF18

/* 指令定义 */
#define W25X_WriteEnable        0x06
#define W25X_WriteDisable       0x04
#define W25X_ReadStatusReg1     0x05
#define W25X_ReadStatusReg2     0x35
#define W25X_WriteStatusReg     0x01
#define W25X_ReadData           0x03
#define W25X_FastReadData       0x0B
#define W25X_PageProgram        0x02
#define W25X_SectorErase        0x20
#define W25X_BlockErase32K      0x52
#define W25X_BlockErase64K      0xD8
#define W25X_ChipErase          0xC7
#define W25X_ManufactDeviceID   0x90
#define W25X_JedecDeviceID      0x9F

/* 常量 */
#define W25Q_PAGE_SIZE          256
#define W25Q_SECTOR_SIZE        4096    // 4KB
#define W25Q_BLOCK_32K_SIZE     32768   // 32KB
#define W25Q_BLOCK_64K_SIZE     65536   // 64KB

/* 芯片信息结构体 */
typedef struct {
    SPI_HandleTypeDef   *hspi;      // SPI句柄
    GPIO_TypeDef        *cs_port;   // CS端口
    uint16_t            cs_pin;     // CS引脚
    uint16_t            chip_id;    // 芯片ID
    uint32_t            capacity;   // 总容量(字节)
    uint32_t            page_count; // 总页数
    uint32_t            sector_count;// 总扇区数
} W25QXX_HandleTypeDef;

/* 初始化与识别 */
bool W25QXX_Init(W25QXX_HandleTypeDef *w25q, SPI_HandleTypeDef *hspi,
                 GPIO_TypeDef *cs_port, uint16_t cs_pin);

/* ID读取 */
uint32_t W25QXX_ReadJEDEC_ID(W25QXX_HandleTypeDef *w25q);
uint16_t W25QXX_ReadDeviceID(W25QXX_HandleTypeDef *w25q);

/* 读写操作 */
void W25QXX_Read(W25QXX_HandleTypeDef *w25q, uint8_t *pbuf, uint32_t addr, uint32_t len);
void W25QXX_Write(W25QXX_HandleTypeDef *w25q, const uint8_t *pbuf, uint32_t addr, uint32_t len);

/* 擦除操作 */
void W25QXX_EraseSector(W25QXX_HandleTypeDef *w25q, uint32_t addr);
void W25QXX_EraseBlock32K(W25QXX_HandleTypeDef *w25q, uint32_t addr);
void W25QXX_EraseBlock64K(W25QXX_HandleTypeDef *w25q, uint32_t addr);
void W25QXX_EraseChip(W25QXX_HandleTypeDef *w25q);

/* 状态与控制 */
uint8_t W25QXX_ReadStatus1(W25QXX_HandleTypeDef *w25q);
void W25QXX_WriteEnable(W25QXX_HandleTypeDef *w25q);
void W25QXX_WaitBusy(W25QXX_HandleTypeDef *w25q);
bool W25QXX_IsBusy(W25QXX_HandleTypeDef *w25q);

#endif