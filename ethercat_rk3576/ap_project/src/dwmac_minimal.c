/* SPDX-License-Identifier: BSD-3-Clause */
#include "dwmac_minimal.h"

/* MMIO helpers */
static inline void mmio_w32(uintptr_t addr, uint32_t v)
{
    *(volatile uint32_t *)addr = v;
}

static inline uint32_t mmio_r32(uintptr_t addr)
{
    return *(volatile uint32_t *)addr;
}

/* DWMAC register offsets (subset) */
#define MAC_VERSION_OFF              0x0110
#define MAC_MDIO_ADDRESS_OFF         0x0200
#define MAC_MDIO_DATA_OFF            0x0204

/*
 * MAC_MDIO_ADDRESS layout (Synopsys DWMAC 4.x)
 * - PA[20:16]  PHY addr
 * - RDA[15:11] reg addr
 * - CR[10:8]   clock range (platform config)
 * - GOC[3:2]   operation (read=3, write=1)
 * - GB[0]      busy (1 = in progress)
 */
#define MDIO_PA_SHIFT   16
#define MDIO_RDA_SHIFT  11
#define MDIO_CR_SHIFT   8
#define MDIO_GOC_SHIFT  2
#define MDIO_GB_BIT     (1u << 0)

#define MDIO_GOC_READ   (3u << MDIO_GOC_SHIFT)
#define MDIO_GOC_WRITE  (1u << MDIO_GOC_SHIFT)

static bool mdio_wait_not_busy(dwmac_t *d)
{
    /* crude timeout loop (no timer dependency) */
    for (uint32_t i = 0; i < 1000000; i++) {
        if ((mmio_r32(d->mac_base + MAC_MDIO_ADDRESS_OFF) & MDIO_GB_BIT) == 0)
            return true;
    }
    return false;
}

void dwmac_init(dwmac_t *d, uintptr_t mac_base, uint32_t mdio_clk_csr)
{
    d->mac_base = mac_base;
    d->mdio_clk_csr = mdio_clk_csr;
}

uint32_t dwmac_read_mac_version(dwmac_t *d)
{
    return mmio_r32(d->mac_base + MAC_VERSION_OFF);
}

bool dwmac_mdio_read(dwmac_t *d, uint8_t phy, uint8_t reg, uint16_t *out)
{
    uint32_t addr = 0;

    if (!mdio_wait_not_busy(d))
        return false;

    addr |= ((uint32_t)phy & 0x1f) << MDIO_PA_SHIFT;
    addr |= ((uint32_t)reg & 0x1f) << MDIO_RDA_SHIFT;
    addr |= (d->mdio_clk_csr & 0x7) << MDIO_CR_SHIFT;
    addr |= MDIO_GOC_READ;
    addr |= MDIO_GB_BIT;

    mmio_w32(d->mac_base + MAC_MDIO_ADDRESS_OFF, addr);

    if (!mdio_wait_not_busy(d))
        return false;

    *out = (uint16_t)(mmio_r32(d->mac_base + MAC_MDIO_DATA_OFF) & 0xffffu);
    return true;
}

bool dwmac_mdio_write(dwmac_t *d, uint8_t phy, uint8_t reg, uint16_t val)
{
    uint32_t addr = 0;

    if (!mdio_wait_not_busy(d))
        return false;

    mmio_w32(d->mac_base + MAC_MDIO_DATA_OFF, (uint32_t)val);

    addr |= ((uint32_t)phy & 0x1f) << MDIO_PA_SHIFT;
    addr |= ((uint32_t)reg & 0x1f) << MDIO_RDA_SHIFT;
    addr |= (d->mdio_clk_csr & 0x7) << MDIO_CR_SHIFT;
    addr |= MDIO_GOC_WRITE;
    addr |= MDIO_GB_BIT;

    mmio_w32(d->mac_base + MAC_MDIO_ADDRESS_OFF, addr);

    return mdio_wait_not_busy(d);
}

bool dwmac_phy_read_id(dwmac_t *d, uint8_t phy, uint32_t *phy_id)
{
    /* Clause22: PHYID1=reg2, PHYID2=reg3 */
    uint16_t id1 = 0, id2 = 0;
    if (!dwmac_mdio_read(d, phy, 2, &id1))
        return false;
    if (!dwmac_mdio_read(d, phy, 3, &id2))
        return false;
    *phy_id = ((uint32_t)id1 << 16) | id2;
    return true;
}

