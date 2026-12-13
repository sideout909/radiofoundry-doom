#ifndef DP10_SPI_READ_H
#define DP10_SPI_READ_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Initializes the data-flash SPI controller and checks the expected JEDEC ID. */
bool dp10_spi_init(void);
bool dp10_spi_read(void *unused, uint32_t address, uint8_t *out, size_t count);
bool dp10_spi_transaction(void *context,const uint8_t *tx,size_t txlen,uint8_t *rx,size_t rxlen);
#endif
