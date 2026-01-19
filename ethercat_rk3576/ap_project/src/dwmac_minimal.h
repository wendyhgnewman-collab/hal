/* SPDX-License-Identifier: BSD-3-Clause */
#pragma once

#include <stdint.h>
#include <stdbool.h>

/*
 * Very small DWMAC (snps,dwmac-4.20a) helpers for RK3576 bring-up.
 * This is NOT a full Ethernet driver. It's enough to:
 * - read MAC version
 * - do Clause22 MDIO read/write
 * - scan PHY ID
 */

typedef struct {
    uintptr_t mac_base;   /* e.g. 0x2a220000 */
    uint32_t mdio_clk_csr;/* MDC CSR divisor selection (platform-specific) */
} dwmac_t;

void dwmac_init(dwmac_t *d, uintptr_t mac_base, uint32_t mdio_clk_csr);
uint32_t dwmac_read_mac_version(dwmac_t *d);

bool dwmac_mdio_read(dwmac_t *d, uint8_t phy, uint8_t reg, uint16_t *out);
bool dwmac_mdio_write(dwmac_t *d, uint8_t phy, uint8_t reg, uint16_t val);

bool dwmac_phy_read_id(dwmac_t *d, uint8_t phy, uint32_t *phy_id);

