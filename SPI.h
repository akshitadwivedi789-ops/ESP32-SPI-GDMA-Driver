#pragma once 
#include <stdint.h>
#include "esp_attr.h"
#include "esp_err.h"

//BASES
#define SYSTEM_REG_BASE 0x600C0000 
#define SPI_CTRL_2 0x60024000 
#define GPIO_BASE 0x60004000
#define GDMA_CTRL 0x6003F000 



//REGISTERS
#define SYSTEM_PERIP_CLK_EN0_REG (*(volatile uint32_t*)(SYSTEM_REG_BASE + 0x0018))
#define SYSTEM_PERIP_RST_EN0_REG (*(volatile uint32_t*)(SYSTEM_REG_BASE + 0x0020))
#define SYSTEM_PERIP_CLK_EN1_REG  (*(volatile uint32_t*)(SYSTEM_REG_BASE + 0x001C))
#define SYSTEM_PERIP_RST_EN1_REG  (*(volatile uint32_t*)(SYSTEM_REG_BASE + 0x0024))


#define SPI_USER_REG2 (*(volatile uint32_t*)(SPI_CTRL_2 + 0x0010))
#define SPI_SLAVE_REG (*(volatile uint32_t*)(SPI_CTRL_2 + 0x00E0))
#define SPI_W0_REG (*(volatile uint32_t*)(SPI_CTRL_2 + 0x0098))
#define SPI_CLK_GATE_REG (*(volatile uint32_t*)(SPI_CTRL_2 + 0x00E8))
#define SPI_CLOCK_REG (*(volatile uint32_t*)(SPI_CTRL_2 + 0x000C))
#define SPI_MISC_REG  (*(volatile uint32_t*)(SPI_CTRL_2 + 0x0020))
#define SPI_MS_DLEN_REG (*(volatile uint32_t*)(SPI_CTRL_2 + 0x001C))
#define SPI_DMA_CONF_REG (*(volatile uint32_t*)(SPI_CTRL_2 + 0x0030))
#define SPI_CMD_REG (*(volatile uint32_t*)(SPI_CTRL_2 + 0x0000))
#define SPI_DMA_INT_ENA_REG (*(volatile uint32_t*)(SPI_CTRL_2 + 0x0034))
#define SPI_DMA_INT_ST_REG (*(volatile uint32_t*)(SPI_CTRL_2 + 0x0040))
#define SPI_CLKCNT_L 0
#define SPI_CLKCNT_H 6
#define SPI_CLKCNT_N 12
#define SPI_CLKDIV_PRE 18
#define SPI_CLK_EQU_SYSCLK 31
#define SPI_DMA_SEG_TRANS_DONE_INT_ST 13
#define SPI_TRANS_DONE_INT_ST 12
#define GDMA_IN_SUC_EOF_CH0_INT_ST 1


#define GPIO_FUNC15_OUT_SEL_CFG_REG  (*(volatile uint32_t*)(GPIO_BASE + (0x0554+0x4*15))) // 103
#define GPIO_FUNC16_OUT_SEL_CFG_REG  (*(volatile uint32_t*)(GPIO_BASE + (0x0554+0x4*16))) // 102
#define GPIO_FUNC17_OUT_SEL_CFG_REG  (*(volatile uint32_t*)(GPIO_BASE + (0x0554+0x4*17))) // 101
#define GPIO_FUNC18_OUT_SEL_CFG_REG  (*(volatile uint32_t*)(GPIO_BASE + (0x0554+0x4*18))) // 110
#define  GPIO_FUNC102_IN_SEL_CFG_REG  (*(volatile uint32_t*)(GPIO_BASE + (0x0154+0x4*102))) // 102
#define IO_MUX_GPIO15_REG (*(volatile uint32_t*)(GPIO_BASE + (0x0004+4*15))) 
#define IO_MUX_GPIO16_REG (*(volatile uint32_t*)(GPIO_BASE + (0x0004+4*16))) 
#define IO_MUX_GPIO17_REG (*(volatile uint32_t*)(GPIO_BASE + (0x0004+4*17))) 
#define IO_MUX_GPIO18_REG (*(volatile uint32_t*)(GPIO_BASE + (0x0004+4*18))) 



#define GDMA_OWNER_BIT       31
#define GDMA_SUC_EOF_BIT     30
#define GDMA_ERR_EOF_BIT     28



#define GDMA_LENGTH_SHIFT    12
#define GDMA_LENGTH_MASK     0xFFF



#define GDMA_SIZE_SHIFT      0
#define GDMA_SIZE_MASK       0xFFF


#define  GDMA_OUT_LINK_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x0080))
#define  GDMA_IN_LINK_CH0_REG  (*(volatile uint32_t*)(GDMA_CTRL + 0x0020))
#define  GDMA_IN_PERI_SEL_CH0_REG  (*(volatile uint32_t*)(GDMA_CTRL + 0x0048))
#define  GDMA_OUT_PERI_SEL_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x00A8))
#define  GDMA_IN_INT_ST_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x000C))
#define  GDMA_IN_INT_ENA_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x0010))
#define  GDMA_OUT_INT_ENA_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x0070))
#define GDMA_OUT_INT_ST_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x006C))
#define GDMA_OUT_CONF0_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x0060)) // 0 for RST_CH0
#define  GDMA_IN_CONF0_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x0000)) // 0 for RST_CH0

//status
#define GDMA_IN_STATE_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x0024))
#define GDMA_OUT_STATE_CH0_REG (*(volatile uint32_t*)(GDMA_CTRL + 0x0084))




esp_err_t SPI2_CPU_init(void);
esp_err_t SPI_CPU_transferBuffer(void);
uint32_t SPI_CPU_Transaction(void);




esp_err_t SPI2_DMA_init(void);
esp_err_t SPI_DMA_transferBuffer(void);
esp_err_t SPI_DMA_Transaction(void);



esp_err_t SPI2_DMA_chain_init(void);
esp_err_t SPI_DMA_chain_transferBuffer(void);
esp_err_t SPI_DMA_chain_Transaction(void);



esp_err_t SPI2_DMA_ring_init(void);
esp_err_t SPI_DMA_ring_transferBuffer(void);
esp_err_t SPI_DMA_ring_Transaction(void);


void SPI_core0(void *pvParameters);
void SPI_core1(void *pvParameters);

typedef struct {

    uint32_t dw0;
    uint32_t dw1;
    uint32_t dw2;

} gdma_desc_t;



// esp_err_t SPI_setClock(void);
// esp_err_t SPI_setMode(void);
// esp_err_t SPI_setBitOrder(void);
// esp_err_t SPI_transfer(void);
// esp_err_t SPI_write(void);
// esp_err_t SPI_read(void);
// esp_err_t SPI_endTransaction(void);


// SPI_init()
// ---------
// ☑ Enable clock
// ☑ Reset peripheral
// ☑ Configure GPIO matrix
// ☑ Configure clock
// ☑ Configure Mode 0
// ☑ Verify master mode bit

// SPI_transfer()
// --------------
// ☑ Copy data to W0
// ☑ Set bit length
// ☑ Reset FIFOs
// ☑ Set SPI_USR
// ☑ Wait until BUSY = 0
// ☑ Read W0



