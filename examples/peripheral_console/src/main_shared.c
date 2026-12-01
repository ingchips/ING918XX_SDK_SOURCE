#define PRINT_PORT    APB_UART0

static uint32_t cb_hard_fault(hard_fault_info_t *info, void *_)
{
    platform_printf("HARDFAULT:\nPC : 0x%08X\nLR : 0x%08X\nPSR: 0x%08X\n"
                    "R0 : 0x%08X\nR1 : 0x%08X\nR2 : 0x%08X\nP3 : 0x%08X\n"
                    "R12: 0x%08X\n",
                    info->pc, info->lr, info->psr,
                    info->r0, info->r1, info->r2, info->r3, info->r12);
    for (;;);
}

static uint32_t cb_assertion(assertion_info_t *info, void *_)
{
    platform_printf("[ASSERTION] @ %s:%d\n",
                    info->file_name,
                    info->line_no);
    for (;;);
}

static uint32_t cb_heap_out_of_mem(uint32_t tag, void *_)
{
    platform_printf("[OOM] @ %d\n", tag);
    for (;;);
}

uint32_t cb_putc(char *c, void *dummy)
{
    while (apUART_Check_TXFIFO_FULL(PRINT_PORT) == 1);
    UART_SendData(PRINT_PORT, (uint8_t)*c);
    return 0;
}
#if defined (__CC_ARM) || defined (__ICCARM__) || (defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050))
int fputc(int ch, FILE *f)
{
    cb_putc((char *)&ch, NULL);
    return ch;
}
#elif defined (__GNUC__)
int _write(int fd, char *ptr, int len)
{
    int i;
    for (i = 0; i < len; i++)
        cb_putc(ptr + i, NULL);

    return len;
}
#endif

void config_uart(uint32_t freq, uint32_t baud)
{
    UART_sStateStruct config;

    config.word_length       = UART_WLEN_8_BITS;
    config.parity            = UART_PARITY_NOT_CHECK;
    config.fifo_enable       = 1;
    config.two_stop_bits     = 0;
    config.receive_en        = 1;
    config.transmit_en       = 1;
    config.UART_en           = 1;
    config.cts_en            = 0;
    config.rts_en            = 0;
    config.rxfifo_waterlevel = 1;
    config.txfifo_waterlevel = 1;
    config.ClockFrequency    = freq;
    config.BaudRate          = baud;

    apUART_Initialize(PRINT_PORT, &config, 0);
}

#ifdef DETECT_KEY

extern void on_key_event(key_press_event_t evt);

uint32_t gpio_isr(void *user_data)
{
    GIO_ClearAllIntStatus();
    key_detector_start_on_demand();
    return 0;
}
#endif

#define PIN_BUZZER 8
#define PIN_WAKEUP 0        // For ING916xx: GPIO 0 belongs to Group A

void setup_peripherals(void)
{
   // SYSCTRL_SetClkGateMulti((1 << SYSCTRL_ClkGate_APB_UART0));
#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
    SYSCTRL_ClearClkGateMulti(0
                              | SYSCTRL_ITEM_MASK(SYSCTRL_ITEM_APB1_UART0)
#ifdef USE_WATCHDOG
                              | SYSCTRL_ITEM_MASK(SYSCTRL_ITEM_APB1_WDT)
#endif
#if (defined DETECT_KEY) || (LISTEN_TO_POWER_SAVING)
                              | SYSCTRL_ITEM_MASK(SYSCTRL_ITEM_APB1_GPIO0)
                              | SYSCTRL_ITEM_MASK(SYSCTRL_ITEM_APB1_PinCtrl)
#endif
    );
#else
    SYSCTRL_ClearClkGateMulti(0
#ifdef USE_WATCHDOG
                              | (1 << SYSCTRL_ClkGate_APB_WDT)
#endif
#if (defined DETECT_KEY) || (LISTEN_TO_POWER_SAVING)
                              | (1 << SYSCTRL_ClkGate_APB_GPIO0)
                              | (1 << SYSCTRL_ClkGate_APB_PinCtrl)
#endif
    );
#endif

#ifdef DETECT_KEY
    PINCTRL_SetPadMux(KEY_PIN, IO_SOURCE_GPIO);
    GIO_SetDirection(KEY_PIN, GIO_DIR_INPUT);
    PINCTRL_Pull(KEY_PIN, PINCTRL_PULL_DOWN);
    GIO_ConfigIntSource(KEY_PIN, GIO_INT_EN_LOGIC_HIGH_OR_RISING_EDGE, GIO_INT_EDGE);
    platform_set_irq_callback(PLATFORM_CB_IRQ_GPIO, gpio_isr, NULL);
#endif

#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_918)
    config_uart(OSC_CLK_FREQ, 115200);
#elif ((INGCHIPS_FAMILY == INGCHIPS_FAMILY_916) || (INGCHIPS_FAMILY == INGCHIPS_FAMILY_20) || (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26))
    config_uart(SYSCTRL_GetClk(SYSCTRL_ITEM_APB_UART0), 115200);

#ifdef DETECT_KEY
    // GPIO 0 (also connected to KEY) emulating EXT_INT as in ING918XX
    GIO_EnableRetentionGroupA(0);
    PINCTRL_SetPadMux(PIN_WAKEUP, IO_SOURCE_GPIO);
    GIO_SetDirection((GIO_Index_t)PIN_WAKEUP, GIO_DIR_INPUT);
    PINCTRL_Pull(PIN_WAKEUP, PINCTRL_PULL_DOWN);
#endif
#else
    #error unknown or unsupported chip family
#endif

#ifdef LISTEN_TO_POWER_SAVING
    PINCTRL_SetPadMux(PIN_BUZZER, IO_SOURCE_GPIO);
    GIO_SetDirection((GIO_Index_t)PIN_BUZZER, GIO_DIR_OUTPUT);
    GIO_WriteValue((GIO_Index_t)PIN_BUZZER, 1);
#endif

#ifdef USE_WATCHDOG
    // Watchdog will timeout after 10sec
    TMR_WatchDogEnable(TMR_CLK_FREQ * 5);
#endif
}

uint32_t on_deep_sleep_wakeup(const platform_wakeup_call_info_t *info, void *user_data)
{
#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_918)
#ifdef USE_POWER_LIB
    power_ctrl_deep_sleep_wakeup();
#endif
    setup_peripherals();
#elif (INGCHIPS_FAMILY == INGCHIPS_FAMILY_916)
    if (PLATFORM_WAKEUP_REASON_NORMAL == info->reason)
        setup_peripherals();
    else
        GIO_EnableRetentionGroupA(0);
#elif ((INGCHIPS_FAMILY == INGCHIPS_FAMILY_20) || (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26))
    if (PLATFORM_WAKEUP_REASON_NORMAL == info->reason)
        setup_peripherals();
    else
        GIO_EnableRetentionGroupA(0);
#endif
#ifdef DETECT_KEY
    key_detector_start_on_demand();
#endif
    return 1;
}

uint32_t query_deep_sleep_allowed(void *dummy, void *user_data)
{
    (void)(dummy);
    (void)(user_data);
    // If power saving has to be disabled when debugging, un-comment these two lines:
    // if (IS_DEBUGGER_ATTACHED())
    //     return 0;

#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_918)
#ifdef USE_POWER_LIB
    power_ctrl_before_deep_sleep();
#endif
    return PLATFORM_ALLOW_DEEP_SLEEP;
#elif (INGCHIPS_FAMILY == INGCHIPS_FAMILY_916)
    GIO_EnableRetentionGroupA(1);
    return PLATFORM_ALLOW_DEEP_SLEEP | PLATFORM_ALLOW_BLE_ONLY_SLEEP;
#elif (INGCHIPS_FAMILY == INGCHIPS_FAMILY_20)
    GIO_EnableRetentionGroupA(1);
    return PLATFORM_ALLOW_DEEP_SLEEP | PLATFORM_ALLOW_BLE_ONLY_SLEEP;
#elif (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
    return 0;
#else
    #error unknown or unsupported chip family
    return 0;
#endif
}

uint32_t idle_proc(void *dummy, void *user_data)
{
    __DSB();
    __WFI();
    __ISB();
	return 0;
}

#ifdef USE_TRACE
trace_rtt_t trace_ctx = {0};
#endif

const platform_evt_cb_table_t evt_cb_table =
{
    .callbacks = {
        [PLATFORM_CB_EVT_HARD_FAULT] = {
            .f = (f_platform_evt_cb)cb_hard_fault
        },
        [PLATFORM_CB_EVT_ASSERTION] = {
            .f = (f_platform_evt_cb)cb_assertion
        },
        [PLATFORM_CB_EVT_HEAP_OOM] = {
            .f = (f_platform_evt_cb)cb_heap_out_of_mem
        },
        [PLATFORM_CB_EVT_PUTC] = {
            .f = (f_platform_evt_cb)cb_putc
        },
        [PLATFORM_CB_EVT_ON_DEEP_SLEEP_WAKEUP] = {
            .f = (f_platform_evt_cb)on_deep_sleep_wakeup
        },
        [PLATFORM_CB_EVT_QUERY_DEEP_SLEEP_ALLOWED] = {
            .f = query_deep_sleep_allowed
        },
        [PLATFORM_CB_EVT_PROFILE_INIT] = {
            .f = setup_profile
        },
#ifdef USE_TRACE
        [PLATFORM_CB_EVT_TRACE] = {
            .f = (f_platform_evt_cb)cb_trace_rtt,
            .user_data = &trace_ctx
        },
#endif
#if ((INGCHIPS_FAMILY == INGCHIPS_FAMILY_916) && (defined CUSTOMIZE_IDLE_PROC))
        [PLATFORM_CB_EVT_IDLE_PROC] = {
            .f = idle_proc
        },
#endif
    }
};


#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_20)
void config_core_clocks_like_ing916(void)
{
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_SLOW);
    SYSCTRL_SelectHClk(SYSCTRL_CLK_SLOW);
    SYSCTRL_ConfigPLLClk(5, 70, 1);
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_2);
    SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_3);
}
#endif

void _app_main()
{
    SYSCTRL_Init();

#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_918)
    #ifdef USE_POWER_LIB
        power_ctrl_init(POWER_CTRL_MODE_BALANCED);
    #endif
#elif (INGCHIPS_FAMILY == INGCHIPS_FAMILY_916)
#ifdef DETECT_KEY
    // configure it only once
    GIO_EnableDeepSleepWakeupSource(PIN_WAKEUP, 1, 1, PINCTRL_PULL_DOWN);
#endif
#endif

#if (INGCHIPS_FAMILY != INGCHIPS_FAMILY_26)
#ifdef USE_OSC32K
    platform_config(PLATFORM_CFG_RT_OSC_EN, PLATFORM_CFG_ENABLE);
    platform_config(PLATFORM_CFG_RT_CLK, PLATFORM_RT_OSC);
    platform_config(PLATFORM_CFG_RT_RC_EN, PLATFORM_CFG_DISABLE);
#else
    platform_config(PLATFORM_CFG_RT_OSC_EN, PLATFORM_CFG_DISABLE);
#if (INGCHIPS_FAMILY != INGCHIPS_FAMILY_20)
    platform_config(PLATFORM_CFG_RT_CLK_ACC, 500);
#else
    platform_config(PLATFORM_CFG_RT_CLK_ACC, 800);
#endif
#endif
#endif

    // setup handlers
    platform_set_evt_callback_table(&evt_cb_table);

#ifdef DETECT_KEY
    key_detect_init(on_key_event);
#endif
    setup_peripherals();

#ifdef USE_TRACE
    trace_rtt_init(&trace_ctx);
    platform_config(PLATFORM_CFG_TRACE_MASK, 0x0);
#endif

#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
    platform_config(PLATFORM_CFG_POWER_SAVING, PLATFORM_CFG_DISABLE);
#else
    platform_config(PLATFORM_CFG_POWER_SAVING, PLATFORM_CFG_ENABLE);
#endif

#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_918)
    // make sure that RAM does not exceed 0x20004000
    // then, we can power off the unused blocks
    SYSCTRL_SelectMemoryBlocks(SYSCTRL_RESERVED_MEM_BLOCKS);
#elif (INGCHIPS_FAMILY == INGCHIPS_FAMILY_916)
#ifdef DETECT_KEY
    // configure it only once
    GIO_EnableDeepSleepWakeupSource(PIN_WAKEUP, 1, 1, PINCTRL_PULL_DOWN);
#endif
    #ifdef USE_SLOW_CLK_RC
        #if (USE_SLOW_CLK_RC == 8)
            SYSCTRL_EnableSlowRC(1, SYSCTRL_SLOW_RC_8M);
            platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, 9000);
        #elif (USE_SLOW_CLK_RC == 16)
            SYSCTRL_EnableSlowRC(1, SYSCTRL_SLOW_RC_16M);
            platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, 5000);
        #elif (USE_SLOW_CLK_RC == 24)
            SYSCTRL_EnableSlowRC(1, SYSCTRL_SLOW_RC_24M);
            platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, 2500);
        #elif (USE_SLOW_CLK_RC == 32)
            SYSCTRL_EnableSlowRC(1, SYSCTRL_SLOW_RC_32M);
            platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, 2000);
        #elif (USE_SLOW_CLK_RC == 48)
            SYSCTRL_EnableSlowRC(1, SYSCTRL_SLOW_RC_48M);
            platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, 1200);
        #else
            #error unsupported USE_SLOW_CLK_RC
        #endif
        SYSCTRL_AutoTuneSlowRC();
        SYSCTRL_SelectFlashClk(SYSCTRL_CLK_SLOW);
        SYSCTRL_SelectHClk(SYSCTRL_CLK_SLOW);
        SYSCTRL_EnablePLL(0);
        SYSCTRL_SelectSlowClk(SYSCTRL_SLOW_RC_CLK);
    #else
        #define HCLK_DIV SYSCTRL_CLK_PLL_DIV_5

        #ifdef OPT_RAM_CODE
            platform_config(PLATFORM_CFG_DEEP_SLEEP_TIME_REDUCTION, 4100 - 400);
            platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, 165);
            SYSCTRL_EnableConfigClocksAfterWakeup(1,
                PLL_HW_DEF_LOOP,
                HCLK_DIV,
                SYSCTRL_CLK_PLL_DIV_2,
                0);
        #else
            platform_config(PLATFORM_CFG_DEEP_SLEEP_TIME_REDUCTION, 4000);
            platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, 245);
            SYSCTRL_EnableConfigClocksAfterWakeup(1,
                PLL_BOOT_DEF_LOOP,
                HCLK_DIV,
                SYSCTRL_CLK_PLL_DIV_2,
                0);
        #endif


        SYSCTRL_EnableSlowRC(0, SYSCTRL_SLOW_RC_24M);
        SYSCTRL_SelectHClk(HCLK_DIV);
        SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_2);
    #endif
#elif (INGCHIPS_FAMILY == INGCHIPS_FAMILY_20)
#ifdef DETECT_KEY
    // configure it only once
    GIO_EnableDeepSleepWakeupSource(PIN_WAKEUP, 1, 1, PINCTRL_PULL_DOWN);
#endif
    config_core_clocks_like_ing916();
    platform_config(PLATFORM_CFG_DEEP_SLEEP_TIME_REDUCTION, 3800);
    platform_config(PLATFORM_CFG_LL_DELAY_COMPENSATION, 2045);
#elif (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
    SYSCTRL_EnableDCDCMode(0);
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_SLOW);
    SYSCTRL_SelectHClk(SYSCTRL_CLK_SLOW);
    SYSCTRL_ConfigPLLClk(5, 70, 1);
    SYSCTRL_SelectFlashClk(SYSCTRL_CLK_PLL_DIV_4);
    SYSCTRL_SelectHClk(SYSCTRL_CLK_PLL_DIV_3);
#endif
}
