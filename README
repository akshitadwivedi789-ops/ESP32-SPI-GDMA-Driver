ESP32 SPI & GDMA Driver

A register-level implementation of SPI and General Direct Memory Access (GDMA) for the ESP32, written in C using ESP-IDF and FreeRTOS.

Overview:
         
         This project explores low-level peripheral programming through direct manipulation of memory-mapped hardware registers, without relying on high-level SPI or DMA driver APIs.
         
         The implementation includes CPU-driven SPI transactions, single-descriptor DMA transfers, chained DMA descriptors and sequential execution using core-pinned FreeRTOS tasks.
         
         Features
         
         * Direct memory-mapped register access
         * Custom peripheral register definitions
         * Peripheral clock and reset configuration
         * GPIO matrix and I/O routing
         * CPU-driven SPI transactions
         * GDMA transmit and receive channel configuration
         * Custom DMA descriptor structures
         * Chained DMA descriptors
         * Aligned buffers and explicit memory placement
         * Hardware completion flag monitoring
         * Core-pinned FreeRTOS tasks
         * SPI loopback testing
         * Serial debugging and register inspection
         
         Technology Stack
         
         * C
         * ESP32
         * ESP-IDF
         * FreeRTOS
         * PlatformIO
         * SPI
         * GDMA
         * Xtensa assembly

Project Structure:
         
         ESP32-SPI-GDMA-Driver/
         ├── README.md
         ├── TEST_RESULTS.txt
         ├── .gitignore
         ├── CMakeLists.txt
         ├── platformio.ini
         ├── include/
         │   └── SPI.h
         └── src/
             ├── SPI_main.c
             ├── SPI.c
             └── SPI_DMA.c
         
         * SPI.h — Register definitions, DMA descriptor structures and function declarations.
         * SPI.c — CPU-driven SPI, single-descriptor DMA and core-pinned task implementations.
         * SPI_DMA.c — Chained DMA descriptor implementation.
         * SPI_main.c — Hardware test application.
         * TEST_RESULTS.txt — Recorded serial output from hardware experiments.
         * platformio.ini — PlatformIO project configuration.

DMA Descriptor Architecture:
         
         The chained DMA implementation uses linked descriptors to reference multiple independent memory buffers.
         
         Transmit:
         Descriptor 0 → Descriptor 1 → Descriptor 2 → NULL
             [1–5]         [6–10]        [11–15]
         Receive:
         Descriptor 0 → Descriptor 1 → Descriptor 2 → NULL
            Buffer 0      Buffer 1      Buffer 2
         
         Each descriptor contains control information, a buffer address and a pointer to the next descriptor.

Hardware Testing:
         
         Four hardware experiments are included:
         
         Test	Description	Recorded received data
         1	CPU-driven SPI loopback	ASCII ‘9’
         2	Single-descriptor GDMA transfer	1–5
         3	Chained GDMA descriptor transfer	1–15
         4	Core-pinned CPU and DMA transactions	ASCII ‘9’ and 1–5
         
         Raw serial output, register states, descriptor addresses and received data are available in TEST_RESULTS.txt.

Building and Running:
         
         1. Open the project in PlatformIO.
         2. Connect a compatible ESP32 development board. (I used ESP32-S3, exact board config in platform.ini)
         3. Configure the appropriate hardware loopback connections.
         4. Uncomment one test block in SPI_main.c.
         5. Build and upload the firmware.
         6. Open the serial monitor to inspect the output.

Development Objectives:
         
         This project was developed to gain practical experience with:
         
         * Peripheral architecture and hardware registers
         * Technical reference manuals
         * DMA memory management
         * Hardware-controlled data transfers
         * Descriptor-based memory structures
         * Multicore embedded systems
         * Low-level hardware debugging

Development Status:
         
         This is an experimental embedded systems project rather than a production-ready general-purpose driver.
         
         The current implementation uses fixed GPIO assignments, fixed-size buffers and polling-based transaction completion.
         
         The chained DMA transaction length requires further validation. The dual-core experiment demonstrates sequential transactions executed on separate CPU cores, rather than concurrent access to the SPI peripheral.
