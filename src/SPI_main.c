/*

 * Hardware test application.

 * Uncomment one test block at a time to run the desired experiment.

 * See test_results.txt for recorded hardware output.

 */

#include <stdint.h>
#include "SPI.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"



void app_main(void)
{

    // TEST 1 - CPU
    // vTaskDelay(pdMS_TO_TICKS(2000));
    // SPI2_CPU_init();

    // SPI_CPU_transferBuffer();

    // uint32_t rx = SPI_CPU_Transaction();

    // printf("RX char = %c\n", (char)rx);


    //TEST 2 - GDMA once 
    // vTaskDelay(pdMS_TO_TICKS(2000));

    // printf("SPI DMA init...\n");
    // SPI2_DMA_init();

    // printf("Preparing descriptors...\n");
    // SPI_DMA_transferBuffer();

    // printf("Starting transaction...\n");
    // SPI_DMA_Transaction();

    // printf("Finished.\n");


    //TEST 3 - GDMA chained
    // vTaskDelay(pdMS_TO_TICKS(2000));


    // printf("SPI DMA init...\n");
    // SPI2_DMA_chain_init();

    // printf("Preparing descriptors...\n");
    // SPI_DMA_chain_transferBuffer();

    // printf("Starting transaction...\n");
    // SPI_DMA_chain_Transaction();

    // printf("Finished.\n");
   



    //TEST 4 - dual core test :
    // xTaskCreatePinnedToCore(SPI_core0, "c0", 4096, NULL, 1, NULL, 0);
    // xTaskCreatePinnedToCore(SPI_core1, "c1", 4096, NULL, 1, NULL, 1);

   
}





