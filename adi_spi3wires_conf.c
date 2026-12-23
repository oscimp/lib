#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#include "fpgagen_conf.h"
#include "adi_spi3wires_conf.h"

//#define DEBUG_SPI
#define SPI_READY   0x1
#define SPI_TIMEOUT 1000000

static uint32_t set_word(const adi_spi3w_dev *dev, uint8_t is_wr,
	uint32_t reg_addr, uint32_t reg_val)
{
	/*
	 * CTRL_LEN-1: rd/wrn
	 * [CTRL_LEN-2: CTRL_LEN-3]: data length (always 0 -> one data)
	 * [CTRL_LEN-4: 0]: register
	 */
	const uint32_t ctrl_word = 
		(((uint32_t)is_wr & 0x01) << (dev->ctrl_len - 1)) |
		(reg_addr & ((1 << dev->ctrl_len) - 1));
	return (reg_val & ((1 << dev->data_len) - 1)) |
		(ctrl_word << dev->data_len);
}

int spi_init(adi_spi3w_dev *dev, int fd, uint8_t ctrl_len, uint8_t data_len,
    uint32_t rd_addr, uint32_t wr_addr, uint32_t status_addr,
	uint32_t clk_div_addr, uint32_t clk_div)
{
	dev->dev = fd;
	dev->data_len = data_len;
	dev->ctrl_len = ctrl_len;
	dev->rd_addr = rd_addr;
	dev->wr_addr = wr_addr;
	dev->status_addr = status_addr;
	dev->clk_div_addr = clk_div_addr;

	// Configure SPI clock frequency
	return spi_set_clk_div(dev, clk_div);
}

int spi_set_clk_div(const adi_spi3w_dev *dev, uint32_t clk_div)
{
	const int ret = fpgagen_writel(dev->dev, dev->clk_div_addr, clk_div);
	if (ret < 0)
		fprintf(stderr, "Fails to configure SPI Clock div\n");
	return ret;
}

static int spi_wait_ready(const adi_spi3w_dev *dev)
{
	uint32_t reg_val;
	for (int timeout = 0; timeout < SPI_TIMEOUT; timeout++) {
		const int ret = fpgagen_readl(dev->dev, dev->status_addr, &reg_val);
		if (ret < 0)
			return ret;
		if (reg_val & SPI_READY)
			return 0;
	}
	return -2; // -1 is used by fpgagen_readl
}

static int spi_xfer(const adi_spi3w_dev *dev, uint32_t word, uint32_t *rd)
{
	int ret;
	if (spi_wait_ready(dev) < 0) {
		fprintf(stderr, "SPI timeout before xfer 0x%08x\n", word);
		return -1;
	}

	ret = fpgagen_writel(dev->dev, dev->wr_addr, word);
	if (ret < 0) {
		fprintf(stderr, "Fails to write register\n");
		return ret;
	}

	if (spi_wait_ready(dev) < 0) {
		fprintf(stderr, "SPI timeout after xfer 0x%08x\n", word);
		return -1;
	}

	if (rd != NULL) {
		ret = fpgagen_readl(dev->dev, dev->rd_addr, rd);
		if (ret < 0) {
			fprintf(stderr, "Fails to read register\n");
			return ret;
		}
		*rd &= 0xff;
	}

	return 0;
}

uint32_t spi_read(const adi_spi3w_dev *dev, uint16_t addr)
{
	const uint32_t wr = set_word(dev, 1, addr, 0);
	uint32_t rd = 0;

	if (spi_xfer(dev, wr, &rd) < 0)
		return 0xffffffff;
#ifdef DEBUG_SPI
	printf("read 0x%08x @ 0x%04x (0x%08x)\n", rd, addr, wr);
#endif
	return rd;
}

int spi_write(const adi_spi3w_dev *dev, uint16_t addr, uint8_t val)
{
	const uint32_t wr = set_word(dev, 0, addr, val);

	const int ret = spi_xfer(dev, wr, NULL);
	if (ret < 0)
		return ret;
#ifdef DEBUG_SPI
	printf("write 0x%02x @ 0x%04x (0x%08x)\n", val, addr, wr);
#endif
	return 0;
}
