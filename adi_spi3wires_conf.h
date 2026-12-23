#ifndef ADI_SPI3WIRES_CONF_H
#define ADI_SPI3WIRES_CONF_H

#include <stdint.h>

typedef struct {
    int dev;
	uint8_t data_len;
	uint8_t ctrl_len;
    uint32_t rd_addr;
    uint32_t wr_addr;
    uint32_t status_addr;
    uint32_t clk_div_addr;
} adi_spi3w_dev;

int spi_init(adi_spi3w_dev *dev, int fd, uint8_t ctrl_len, uint8_t data_len,
    uint32_t rd_addr, uint32_t wr_addr, uint32_t status_addr,
	uint32_t clk_div_addr, uint32_t clk_div);

int spi_set_clk_div(const adi_spi3w_dev *dev, uint32_t clk_div);

uint32_t spi_read(const adi_spi3w_dev *dev, uint16_t addr);
int spi_write(const adi_spi3w_dev *dev, uint16_t addr, uint8_t val);

#endif /* ADI_SPI3WIRES_CONF_H */
