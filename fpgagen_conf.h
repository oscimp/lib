#ifndef FPGAGEN_CONF_H
#define FPGAGEN_CONF_H

#ifdef __cplusplus /* if C++, specify external linkage to C functions */
extern "C" {
#endif

int fpgagen_send_conf(char *filename, int reg, int value);
int fpgagen_recv_conf(char *filename, int reg, int *value);

/* Simple wrappers around ioctl for the fpgagen context */

/* \brief Read a register through ioctl using an already open
 *   file descriptor.
 * \param[in] fpgagen: file descriptor
 * \param[in] reg: register ID. It is shifted left by two bits to match
 *   32-bit register accesses.
 * \param[out] value: Pointer receiving the value read from the register.
 * \return ioctl error code -1 or a non-negative on success (see man 2 ioctl).
 */
int fpgagen_readl(int fpgagen, uint32_t reg, uint32_t *value);

/* \brief Write a register through ioctl using an already open
 *   file descriptor.
 * \param[in] fpgagen: file descriptor
 * \param[in] reg: register ID. It is shifted left by two bits to match
 *   32-bit register accesses.
 * \param[in] value: value to write to the register.
 * \return ioctl error code -1 or a non-negative on success (see man 2 ioctl).
 */
int fpgagen_writel(int fpgagen, uint32_t reg, uint32_t value);

#ifdef __cplusplus
}
#endif

#endif /*FPGAGEN_CONF_H*/
