/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * RK3576 cpu3 bare-metal bring-up: UART + basic DWMAC MDIO scan.
 */

#include "hal_bsp.h"
#include "hal_base.h"

#include "dwmac_minimal.h"

/* Use UART8 for remote core by default (same as rk3576-64 demo) */
static struct UART_REG *pUart = UART8;

static void HAL_IOMUX_Uart8M2Config(void)
{
    HAL_PINCTRL_SetIOMUX(GPIO_BANK2, GPIO_PIN_A6, PIN_CONFIG_MUX_FUNC9);
    HAL_PINCTRL_SetIOMUX(GPIO_BANK2, GPIO_PIN_A7, PIN_CONFIG_MUX_FUNC9);
}

/* Minimal GIC routing: keep default, just init controller */
#ifdef HAL_GIC_MODULE_ENABLED
static struct GIC_AMP_IRQ_INIT_CFG irqsConfig[] = {
    GIC_AMP_IRQ_CFG_ROUTE(0, 0, 0),
};

static struct GIC_IRQ_AMP_CTRL irqConfig = {
    .cpuAff = CPU_GET_AFFINITY(3, 0),
    .defPrio = 0xd0,
    .defRouteAff = CPU_GET_AFFINITY(3, 0),
    .irqsCfg = &irqsConfig[0],
};
#endif

#ifdef __GNUC__
HAL_VISIBLE int _write(int fd, char *ptr, int len)
{
    int i = 0;
    if (fd > 2) return -1;
    while (*ptr && (i < len)) {
        if (*ptr == '\n')
            HAL_UART_SerialOutChar(pUart, '\r');
        HAL_UART_SerialOutChar(pUart, *ptr);
        i++; ptr++;
    }
    return i;
}
#endif

static void eth_mdio_demo(void)
{
    /* GMAC0 base from rk3576.dtsi: ethernet@2a220000 */
    const uintptr_t gmac0_base = 0x2a220000u;

    /*
     * mdio_clk_csr is platform dependent.
     * We start with 0 (slowest/most compatible on many designs).
     * If MDIO reads always time out, adjust this value.
     */
    dwmac_t d;
    dwmac_init(&d, gmac0_base, 0);

    printf("DWMAC: base=0x%lx, MAC_VERSION=0x%08x\n",
           (unsigned long)gmac0_base, dwmac_read_mac_version(&d));

    for (uint8_t phy = 0; phy < 32; phy++) {
        uint32_t phy_id = 0;
        if (dwmac_phy_read_id(&d, phy, &phy_id)) {
            /* 0x00000000 / 0xffffffff are usually invalid/no-phy */
            if (phy_id != 0x00000000u && phy_id != 0xffffffffu) {
                printf("MDIO: found PHY addr=%u, phy_id=0x%08x\n", phy, phy_id);
            }
        }
    }
}

void main(void)
{
    struct HAL_UART_CONFIG hal_uart_config = {
        .baudRate = UART_BR_1500000,
        .dataBit = UART_DATA_8B,
        .stopBit = UART_ONE_STOPBIT,
        .parity = UART_PARITY_DISABLE,
    };

    HAL_Init();
    BSP_Init();

#ifdef HAL_GIC_MODULE_ENABLED
    HAL_GIC_Init(&irqConfig);
#endif

    HAL_IOMUX_Uart8M2Config();
    HAL_UART_Init(&g_uart8Dev, &hal_uart_config);

    printf("\n[RK3576 cpu3] ethercat_rk3576 AP bring-up start\n");

    /*
     * NOTE:
     * This demo only does MAC version + MDIO scan.
     * For real frame TX/RX we will extend this with DMA descriptor rings.
     */
    eth_mdio_demo();

    while (1) {
        HAL_DelayMs(1000);
    }
}

HAL_VISIBLE void _start(void)
{
    main();
}

