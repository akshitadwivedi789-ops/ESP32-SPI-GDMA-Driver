#include <stdint.h>
#include "esp_attr.h"
#include "esp_err.h"
#include "SPI.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <esp_wifi.h>




esp_err_t SPI2_CPU_init(void){

    SYSTEM_PERIP_CLK_EN0_REG |= (1 << 6); // enable SPI2 clock
    SYSTEM_PERIP_RST_EN0_REG |=  (1 << 6);  // assert reset
    SYSTEM_PERIP_RST_EN0_REG &= ~(1 << 6);  // release reset
    
    SPI_CLK_GATE_REG |= (1 << 0); // enable clock gate
    SPI_CLK_GATE_REG |= (1 << 1); //power on module clock
    SPI_CLK_GATE_REG |= (1 << 2); // 1: PLL_F80M_CLK


    SPI_CLOCK_REG &= ~((0x3F << SPI_CLKCNT_L) | (0x3F << SPI_CLKCNT_H) | (0x3F << SPI_CLKCNT_N) | (0xF << SPI_CLKDIV_PRE) | (0x1 << SPI_CLK_EQU_SYSCLK));
    SPI_CLOCK_REG |= (9 << SPI_CLKCNT_L) | (4 << SPI_CLKCNT_H) | (9 << SPI_CLKCNT_N) | (7 << SPI_CLKDIV_PRE); // 80MHz / 10 = 8MHz
    SPI_CLOCK_REG &= ~(1 << SPI_CLK_EQU_SYSCLK); // 1: SPI clock = system clock, 0: SPI clock = system clock / (pre+1) / (cnt_n+1)

    SPI_USER_REG2 |= (1 << 0); // enable full duplex com
    SPI_SLAVE_REG &= ~(1 << 26); // clear slave mode

    SPI_USER_REG2 |= (1 << 27); //MOSI enable, allows both ways data transfer
    SPI_USER_REG2 |= (1 << 28); //MISO enable, allows both ways data transfer

     // Configure the IO path via IO MUX or GPIO matrix betweeen GP-SPI2 and an extrnal SPI device.


    GPIO_FUNC15_OUT_SEL_CFG_REG &= ~(0x1FF << 0);
    GPIO_FUNC15_OUT_SEL_CFG_REG |= (103 << 0);// index signal number for FSPI
    GPIO_FUNC15_OUT_SEL_CFG_REG &= ~(1 << 10);// don't control by GPIO_ENABLE

    GPIO_FUNC17_OUT_SEL_CFG_REG &= ~(0x1FF << 0);
    GPIO_FUNC17_OUT_SEL_CFG_REG |= (101 << 0); // index signal number for FSPI
    GPIO_FUNC17_OUT_SEL_CFG_REG &= ~(1 << 10); // don't control by GPIO_ENABLE

    GPIO_FUNC18_OUT_SEL_CFG_REG &= ~(0x1FF << 0);
    GPIO_FUNC18_OUT_SEL_CFG_REG |= (110 << 0); // index signal number for FSPI
    GPIO_FUNC18_OUT_SEL_CFG_REG &= ~(1 << 10); // don't control by GPIO_ENABLE


    GPIO_FUNC102_IN_SEL_CFG_REG &= ~(0x3F << 0); 
    GPIO_FUNC102_IN_SEL_CFG_REG |= (16 << 0); // index signal number for FSPI

    // GPIO_FUNC102_IN_SEL_CFG_REG = (16 & 0x3F) | (1 << 7);
     

    IO_MUX_GPIO15_REG &= ~(0x7 << 12);
    IO_MUX_GPIO15_REG |=  (1 << 12); // route through GPIO_MATRIX

    IO_MUX_GPIO16_REG &= ~(0x7 << 12);
    IO_MUX_GPIO16_REG |=  (1 << 12); // route through GPIO_MATRIX

    IO_MUX_GPIO17_REG &= ~(0x7 << 12);
    IO_MUX_GPIO17_REG |=  (1 << 12); // route through GPIO_MATRIX

    IO_MUX_GPIO18_REG &= ~(0x7 << 12);
    IO_MUX_GPIO18_REG |=  (1 << 12); // route through GPIO_MATRIX

    SPI_MISC_REG &= ~(1 << 29); // SPI_CK_IDLE_EDGE low when SP-SPI2 is in idle
    SPI_USER_REG2 &= ~(1 << 9); // SPI_CK_OUT_EDGE 



    return ESP_OK;
}


esp_err_t SPI_CPU_transferBuffer(void){
    SPI_W0_REG = '9'; // actual data in buffer 0
    SPI_MS_DLEN_REG &= ~0x3FFFF; // clear data length reg
    SPI_MS_DLEN_REG |= (7 << 0); // 8 bits

    SPI_DMA_CONF_REG |= (1 << 31); // SPI_DMA_AFIFO_RST to clear 
    SPI_DMA_CONF_REG |= (1 << 30); // SPI_BUF_AFIFO_RST to clear 
    SPI_DMA_CONF_REG |= (1 << 29); // SPI_RX_AFIFO_RST to clear

    return ESP_OK;
}


uint32_t SPI_CPU_Transaction(void){
    SPI_CMD_REG |= (1 << 24); // enable!!!

    //wait for some random bit
    while(SPI_CMD_REG & (1 << 24)){

    }

    //get value from slave
    uint32_t value =  SPI_W0_REG;

    return value;
}





















// static gdma_desc_t tx_desc __attribute__((aligned(16)));
// static gdma_desc_t rx_desc __attribute__((aligned(16)));

static gdma_desc_t tx_desc 
__attribute__((aligned(16), section(".dram0.data")));

static gdma_desc_t rx_desc 
__attribute__((aligned(16), section(".dram0.data")));

static uint8_t tx_data[] __attribute__((aligned(4), section(".dram0.data"))) = {
    1, 2, 3, 4, 5
};

static uint8_t rx_data[5] __attribute__((aligned(4), section(".dram0.data")));


// uint8_t tx_data[] = {
//     1, 2, 3, 4, 5
// };

// uint8_t rx_data[5] = {0};



esp_err_t SPI2_DMA_init(void){
    // step 1 
    GPIO_FUNC15_OUT_SEL_CFG_REG &= ~(0x1FF << 0);
    GPIO_FUNC15_OUT_SEL_CFG_REG |= (103 << 0);// index signal number for FSPI
    GPIO_FUNC15_OUT_SEL_CFG_REG &= ~(1 << 10);// don't control by GPIO_ENABLE

    GPIO_FUNC17_OUT_SEL_CFG_REG &= ~(0x1FF << 0);
    GPIO_FUNC17_OUT_SEL_CFG_REG |= (101 << 0); // index signal number for FSPI
    GPIO_FUNC17_OUT_SEL_CFG_REG &= ~(1 << 10); // don't control by GPIO_ENABLE

    GPIO_FUNC18_OUT_SEL_CFG_REG &= ~(0x1FF << 0);
    GPIO_FUNC18_OUT_SEL_CFG_REG |= (110 << 0); // index signal number for FSPI
    GPIO_FUNC18_OUT_SEL_CFG_REG &= ~(1 << 10); // don't control by GPIO_ENABLE


    GPIO_FUNC102_IN_SEL_CFG_REG &= ~(0x3F << 0); 
    GPIO_FUNC102_IN_SEL_CFG_REG |= (16 << 0); // index signal number for FSPI
     

    IO_MUX_GPIO15_REG &= ~(0x7 << 12);
    IO_MUX_GPIO15_REG |=  (1 << 12); // route through GPIO_MATRIX

    IO_MUX_GPIO16_REG &= ~(0x7 << 12);
    IO_MUX_GPIO16_REG |=  (1 << 12); // route through GPIO_MATRIX

    IO_MUX_GPIO17_REG &= ~(0x7 << 12);
    IO_MUX_GPIO17_REG |=  (1 << 12); // route through GPIO_MATRIX

    IO_MUX_GPIO18_REG &= ~(0x7 << 12);
    IO_MUX_GPIO18_REG |=  (1 << 12); // route through GPIO_MATRIX

    //step 2

    SYSTEM_PERIP_CLK_EN0_REG |= (1 << 6); // enable SPI2 clock
    SYSTEM_PERIP_RST_EN0_REG |=  (1 << 6);  // assert reset
    SYSTEM_PERIP_RST_EN0_REG &= ~(1 << 6);  // release reset

    // 2. Enable GDMA Clock and Reset (REQUIRED for GDMA_IN_LINK_CH0_REG!)
    SYSTEM_PERIP_CLK_EN1_REG |= (1 << 6);   // Enable GDMA clock
    SYSTEM_PERIP_RST_EN1_REG |= (1 << 6);   // Assert GDMA reset
    SYSTEM_PERIP_RST_EN1_REG &= ~(1 << 6);  // De-assert GDMA reset

    SPI_CLK_GATE_REG |= (1 << 0); // enable clock gate
    SPI_CLK_GATE_REG |= (1 << 1); //power on module clock
    SPI_CLK_GATE_REG |= (1 << 2); // 1: PLL_F80M_CLK
    


    SPI_CLOCK_REG &= ~((0x3F << SPI_CLKCNT_L) | (0x3F << SPI_CLKCNT_H) | (0x3F << SPI_CLKCNT_N) | (0xF << SPI_CLKDIV_PRE) | (0x1 << SPI_CLK_EQU_SYSCLK));
    SPI_CLOCK_REG |= (9 << SPI_CLKCNT_L) | (4 << SPI_CLKCNT_H) | (9 << SPI_CLKCNT_N) | (7 << SPI_CLKDIV_PRE); // 80MHz / 10 = 8MHz
    SPI_CLOCK_REG &= ~(1 << SPI_CLK_EQU_SYSCLK); // 1: SPI clock = system clock, 0: SPI clock = system clock / (pre+1) / (cnt_n+1)

    //step 3

    SPI_USER_REG2 |= (1 << 0); // enable full duplex com
    SPI_SLAVE_REG &= ~(1 << 26); // clear slave mode

    SPI_USER_REG2 |= (1 << 27); //MOSI enable, allows both ways data transfer
    SPI_USER_REG2 |= (1 << 28); //MISO enable, allows both ways data transfer

    //step 4
    SPI_MS_DLEN_REG &= ~0x3FFFF; // clear data length reg
    SPI_MS_DLEN_REG |= (39 << 0); // 40 bits


    //step 6, i think we are meant to miss 5 like we did last time cuz the slave device is the master device
    SPI_MISC_REG &= ~(1 << 29); // SPI_CK_IDLE_EDGE low when SP-SPI2 is in idle
    SPI_USER_REG2 &= ~(1 << 9); // SPI_CK_OUT_EDGE 


    //hahaha another step bonus i had to add
    SPI_DMA_CONF_REG |= (1 << 28); //SPI_DMA_TX_ENA_BIT
    SPI_DMA_CONF_REG |= (1 << 27); //SPI_DMA_RX_ENA_BIT

    GDMA_IN_PERI_SEL_CH0_REG &= ~(0x3F);
    GDMA_IN_PERI_SEL_CH0_REG |= 0; // link in channel of gdma to SPI2
    printf("IN_PERI_SEL = %08lx\n", GDMA_IN_PERI_SEL_CH0_REG);
    GDMA_OUT_PERI_SEL_CH0_REG &= ~(0x3F);
    GDMA_OUT_PERI_SEL_CH0_REG  |= 0; // link out channel of gdma to SPI2
    printf("OUT_PERI_SEL = %08lx\n", GDMA_OUT_PERI_SEL_CH0_REG);


    return ESP_OK;
}



esp_err_t SPI_DMA_transferBuffer(void){

    //step 7 and step 8 and step 9 
    //lowkey gonna start crying in a second. wth is this. who documented this so bad

    tx_desc.dw0 = 0;
    tx_desc.dw0 |= (1 << GDMA_OWNER_BIT);
    tx_desc.dw0 |= (1 << GDMA_SUC_EOF_BIT);

    tx_desc.dw0 |= ((sizeof(tx_data) & GDMA_LENGTH_MASK)
                    << GDMA_LENGTH_SHIFT);

    tx_desc.dw0 |= ((sizeof(tx_data) & GDMA_SIZE_MASK)
                    << GDMA_SIZE_SHIFT);

    tx_desc.dw1 = (uint32_t)tx_data;
    tx_desc.dw2 = 0;




    rx_desc.dw0 = 0;
    rx_desc.dw0 |= (1 << GDMA_OWNER_BIT);

    rx_desc.dw0 |= ((sizeof(rx_data) & GDMA_LENGTH_MASK)
                    << GDMA_LENGTH_SHIFT);

    rx_desc.dw0 |= ((sizeof(rx_data) & GDMA_SIZE_MASK)
                    << GDMA_SIZE_SHIFT);

    rx_desc.dw1 = (uint32_t)rx_data;
    rx_desc.dw2 = 0;

    return ESP_OK;

    
}



esp_err_t SPI_DMA_Transaction(void){

    printf("&tx_desc = %08lx\n",(uint32_t)&tx_desc);
    printf("&rx_desc = %08lx\n",(uint32_t)&rx_desc);

    GDMA_OUT_CONF0_CH0_REG |= (1 << 0);
    GDMA_OUT_CONF0_CH0_REG &= ~(1 << 0);

    GDMA_IN_CONF0_CH0_REG |= ~(1 << 0);
    GDMA_IN_CONF0_CH0_REG &= ~(1 << 0);

    //step 10
    printf("OUT before START = %08lx\n", GDMA_OUT_LINK_CH0_REG);
    GDMA_OUT_LINK_CH0_REG &= ~(0xFFFFF);// clear address fields
    GDMA_OUT_LINK_CH0_REG |= ((uint32_t)&tx_desc & 0xFFFFF); // point to head address of tx
    GDMA_OUT_LINK_CH0_REG |= (1 << 21); // enable GDMA's transmit channel
    printf("OUT after START = %08lx\n", GDMA_OUT_LINK_CH0_REG);
    
    printf("step 10 done \n");


    // step 11 
    SPI_DMA_CONF_REG &= ~(1 << 21); // clear RX_EOF


    printf("IN before START = %08lx\n", GDMA_IN_LINK_CH0_REG);
    GDMA_IN_LINK_CH0_REG &= ~(0xFFFFF); // clear address fields
    GDMA_IN_LINK_CH0_REG|= ((uint32_t)&rx_desc & 0xFFFFF); // point to head address of rx 
    printf("IN after START = %08lx\n", GDMA_IN_LINK_CH0_REG);
    GDMA_IN_LINK_CH0_REG |= (1 << 22); // enable GDMA's receive channel

    printf("step 11 done \n");

    
    //step 12
    SPI_SLAVE_REG &= ~(1 << 28); // enable CONF state

    printf("step 12 done \n");


    //step 13
    SPI_DMA_INT_ENA_REG |= (1 << 12); // SPI_DMA_TRANS_DONE_INT_ENA the enable bit for this
    GDMA_IN_INT_ENA_CH0_REG |= (1 << 1);
    GDMA_OUT_INT_ENA_CH0_REG |= (1 << 3); //GDMA_OUT_TOTAL_EOF_CH0_INT_ENA

    printf("step 13 done \n");

    //step 14 skip cuz its a loopback test

    //step 15
    SPI_DMA_CONF_REG |= (1 << 31); // reset by setting SPI_DMA_AFIFO_RST 
    SPI_DMA_CONF_REG &= ~(1 << 31);
    SPI_DMA_CONF_REG |= (1 << 30); // reset by setting SPI_BUF_AFIFO_RST
    SPI_DMA_CONF_REG &= ~(1 << 30);
    SPI_DMA_CONF_REG |= (1 << 29); // reset by setting SPI_RX_AFIFO_RST
    SPI_DMA_CONF_REG &= ~(1 << 29);

    printf("step 15 done \n");

    //step 16
    printf("USER   = %08lx\n", SPI_USER_REG2);
    printf("MSLEN  = %08lx\n", SPI_MS_DLEN_REG);
    printf("IN_STATE before = %08lx\n", GDMA_IN_STATE_CH0_REG);
    printf("OUT_STATE before = %08lx\n", GDMA_OUT_STATE_CH0_REG);



    // SPI_W0_REG = 0xA5A5A5A5;

    SPI_CMD_REG |= (1 << 24); // start this DMA-controlled transfer -> SPI_USR
    printf("CMD=%08lx\n", SPI_CMD_REG);

    printf("IN_STATE after = %08lx\n", GDMA_IN_STATE_CH0_REG);
    printf("OUT_STATE after = %08lx\n", GDMA_OUT_STATE_CH0_REG);
    
    // printf("OUT_DSCR_ADDR = %08lx\n", GDMA_OUT_STATE_CH0_REG & 0x3FFFF);
    printf("DMA_CONF=%08lx\n", SPI_DMA_CONF_REG);
    // printf("STATUS=%08lx\n", SPI_STATUS_REG);
    printf("DMA_INT_ST=%08lx\n", SPI_DMA_INT_ST_REG);
    printf("GDMA_IN_INT_ST_CH0_REG=%08lx\n", GDMA_IN_INT_ST_CH0_REG);
   

    printf("step 16 done \n");

    printf("TX DW0=%08lx\n", tx_desc.dw0);
    printf("TX DW1=%08lx\n", tx_desc.dw1);
    printf("RX DW0=%08lx\n", rx_desc.dw0);
    printf("RX DW1=%08lx\n", rx_desc.dw1);




    //step 17 AT LAST

   uint32_t timeout = 10000000;

    // while(!(SPI_DMA_INT_ST_REG & (1 << SPI_TRANS_DONE_INT_ST)))
    // {
    //     if(--timeout == 0)
    //     {
    //         printf("Timeout!\n");
    //         break;
    //     }
    // }

      while(!(GDMA_IN_INT_ST_CH0_REG & (1 << GDMA_IN_SUC_EOF_CH0_INT_ST)))
    {
        if(--timeout == 0)
        {
            printf("Timeout!\n");
            break;
        }
    }


    printf("OUT_INT_ST AAAAAA = %08lx\n", GDMA_OUT_INT_ST_CH0_REG);
    printf("IN_INT_ST  AAAAAA= %08lx\n", GDMA_IN_INT_ST_CH0_REG);
    printf("SPI_DMA_INT_ST AAAAAA= %08lx\n", SPI_DMA_INT_ST_REG);


    
    printf("DMA complete\n");  // DMA finished
    
    __asm__ __volatile__("memw" ::: "memory");

    for(int i = 0; i < 5; i++)
    {
        printf("%d\n", rx_data[i]);
    }


    return ESP_OK;
}


void SPI_core0(void *pvParameters){
    //test1
    vTaskDelay(pdMS_TO_TICKS(3000));
    SPI2_CPU_init();

    SPI_CPU_transferBuffer();

    uint32_t rx = SPI_CPU_Transaction();

    printf("RX char = %c\n", (char)rx);
     vTaskDelete(NULL);


    //test2
    // vTaskDelay(pdMS_TO_TICKS(3000));

}

void SPI_core1(void *pvParameters){
    vTaskDelay(pdMS_TO_TICKS(6000));

    printf("SPI DMA init...\n");
    SPI2_DMA_init();

    printf("Preparing descriptors...\n");
    SPI_DMA_transferBuffer();

    printf("Starting transaction...\n");
    SPI_DMA_Transaction();

    printf("Finished.\n");

    vTaskDelete(NULL);
}






//WTH DOES THIS MEAN BROCHACHO:
// Prepare descriptors for GDMA CONF buffer and TX data (optional) for each segment. Chain the
// descriptors of CONF buffer and TX buffers of several segments into one linked list.
//my thought: basically we define what data a buffer has to send and chain them so the DMA process can just go for it one by one. 











// Mask

// 1 bit

// 0x1

// 2 bits

// 0x3

// 3 bits

// 0x7

// 4 bits

// 0xF

// 6 bits

// 0x3F

// 10 bits

// 0x3FF







// TESTS TO DO:
// tx_desc.dw2 = (uint32_t)&tx_desc; -> for circular DMA test pls 
// rx_desc.dw2 = (uint32_t)&rx_desc; -> for circular DMA test pls 