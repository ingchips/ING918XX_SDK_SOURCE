#ifndef INGSOC_H
#define INGSOC_H

#ifdef __cplusplus
 extern "C" {
#endif

typedef enum IRQn
{
    /* -------------------  Cortex-M4 Processor Exceptions Numbers  ------------------- */
    NonMaskableInt_IRQn           = -14,      /*!<  2 Non Maskable Interrupt          */
    HardFault_IRQn                = -13,      /*!<  3 HardFault Interrupt             */
    MemoryManagement_IRQn         = -12,      /*!<  4 Memory Management Interrupt     */
    BusFault_IRQn                 = -11,      /*!<  5 Bus Fault Interrupt             */
    UsageFault_IRQn               = -10,      /*!<  6 Usage Fault Interrupt           */
    SVCall_IRQn                   =  -5,      /*!< 11 SV Call Interrupt               */
    DebugMonitor_IRQn             =  -4,      /*!< 12 Debug Monitor Interrupt         */
    PendSV_IRQn                   =  -2,      /*!< 14 Pend SV Interrupt               */
    SysTick_IRQn                  =  -1,      /*!< 15 System Tick Interrupt           */
} IRQn_Type;

typedef enum
{
    PLATFORM_CB_IRQ_GPIO0,
    PLATFORM_CB_IRQ_GPIO1,
    PLATFORM_CB_IRQ_TIMER0,
    PLATFORM_CB_IRQ_TIMER1,
    PLATFORM_CB_IRQ_TIMER2,
    PLATFORM_CB_IRQ_TIMER3,
    PLATFORM_CB_IRQ_WDT,
    PLATFORM_CB_IRQ_AHPSPI,
    PLATFORM_CB_IRQ_SPI0 = PLATFORM_CB_IRQ_AHPSPI,
    PLATFORM_CB_IRQ_APBSPI,
    PLATFORM_CB_IRQ_SPI1 = PLATFORM_CB_IRQ_APBSPI,
    PLATFORM_CB_IRQ_SADC,
    PLATFORM_CB_IRQ_I2S,
    PLATFORM_CB_IRQ_UART0,
    PLATFORM_CB_IRQ_UART1,
    PLATFORM_CB_IRQ_I2C0,
    PLATFORM_CB_IRQ_DMA,
    PLATFORM_CB_IRQ_KEYSCAN,
    PLATFORM_CB_IRQ_PCAP0,
    PLATFORM_CB_IRQ_PCAP1,
    PLATFORM_CB_IRQ_PCAP2,
    PLATFORM_CB_IRQ_QDEC0,
    PLATFORM_CB_IRQ_QDEC1,
    PLATFORM_CB_IRQ_QDEC2,
    PLATFORM_CB_IRQ_USB,
    PLATFORM_CB_IRQ_PMU_PVD,
    PLATFORM_CB_IRQ_PMU_PDR,
    PLATFORM_CB_IRQ_32K_CNT,
    PLATFORM_CB_IRQ_ASDM,
    PLATFORM_CB_IRQ_XO_READY,
    PLATFORM_CB_IRQ_CAN0,
    PLATFORM_CB_IRQ_CAN1,

    PLATFORM_CB_IRQ_MAX
} platform_irq_callback_type_t;

// WARNING: Defined for compatibility with ING918xx. Do not use this.
#define PLATFORM_CB_IRQ_GPIO        PLATFORM_CB_IRQ_GPIO0

/* ================================================================================ */
/* ================      Processor and Core Peripheral Section     ================ */
/* ================================================================================ */

/* Configuration of the Cortex-M# Processor and Core Peripherals */
#define __CM4_REV                 0x0001    /*!< Core Revision r0p1                               */
#define __NVIC_PRIO_BITS          5         /*!< Number of Bits used for Priority Levels          */
#define __Vendor_SysTickConfig    0         /*!< Set to 1 if different SysTick Config is used     */
#define __MPU_PRESENT             1         /*!< MPU present or not                               */
#define __FPU_PRESENT             1         /*!< FPU present or not                               */

#include <core_cm4.h>                       /* Processor and core peripherals                    */
#include <stdint.h>

#include "../__ingsoc.h"

#define INGCHIPS_FAMILY                 INGCHIPS_FAMILY_26

/* ================================================================================ */
/* ================       Device Specific Peripheral Section       ================ */
/* ================================================================================ */

typedef struct
{
    __IO uint32_t OUT_CTRL[10];      // 0x00
         uint32_t Reserved0[6];
    __IO uint32_t IN_CTRL[16];      // 0x40..0x7C: io_mux_in_ctrl0..15
    __IO uint32_t PE_CTRL[2];       // 0x80
    __IO uint32_t PS_CTRL[2];       // 0x88
    __IO uint32_t PU_SEL_CTRL[2];   // 0x90
    __IO uint32_t Reserved2[26];
    __IO uint32_t IS_CTRL[2];       // 0x100
    __IO uint32_t DR_CTRL[3];       // 0x108
    __IO uint32_t SPI_CFG0;         // 0x114
    __IO uint32_t SPI_CFG1;         // 0x118
    __IO uint32_t Reserved3;
    __IO uint32_t RD_IO[6];         // 0x120
    __IO uint32_t Reserved4;
    __IO uint32_t DR_CTRL4;         // 0x140
    __IO uint32_t VDD_STATUS;       // 0x144
    __IO uint32_t Reserved5[2];
    __IO uint32_t SYS_IN_STATUS[2];  // 0x150
} PINCTRL_TypeDef;

typedef struct
{
    __IO uint32_t Reserved[4];
    __IO uint32_t Cfg;                          //0x10
    __IO uint32_t IntEn;                        //0x14
    __IO uint32_t Status;                       //0x18
    __IO uint32_t Addr;                         //0x1C
    __IO uint32_t Data;                         //0x20
    __IO uint32_t Ctrl;                         //0x24
    __IO uint32_t Cmd;                          //0x28
    __IO uint32_t Setup;                        //0x2C
    __IO uint32_t TPM;                          //0x30
} I2C_TypeDef;

//uart
typedef struct
{
    __IO uint32_t  DataRead;                    // 0x00
    __IO uint32_t  StatusClear;                 // 0x04
    __IO uint32_t  Reserved1;                   // 0x08
    __IO uint32_t  Reserved2;                   // 0x0C
    __IO uint32_t  Reserved3;                   // 0x10
    __IO uint32_t  Reserved4;                   // 0x14
    __IO uint32_t  Flag;                        // 0x18
    __IO uint32_t  Reserved5;                   // 0x1C
    __IO uint32_t  LowPower;                    // 0x20
    __IO uint32_t  IntBaudDivisor;              // 0x24
    __IO uint32_t  FractBaudDivisor;            // 0x28
    __IO uint32_t  LineCon_H;                   // 0x2C
    __IO uint32_t  Control;                     // 0x30
    __IO uint32_t  FifoSelect;                  // 0x34
    __IO uint32_t  IntMask;                     // 0x38
    __IO uint32_t  IntRaw;                      // 0x3C
    __IO uint32_t  Interrupt;                   // 0x40  // Masked Interrupt
    __IO uint32_t  IntClear;                    // 0x44
    __IO uint32_t  DmaCon;                      // 0x48
} UART_TypeDef;

typedef struct
{
    __IO uint32_t Ctrl;
    __IO uint32_t Reload;
    __IO uint32_t Counter;
    __IO uint32_t Reserved;
} TMR_CH_TypeDef;

// timer
#define CHANNEL_NUMBER_PER_TMR                    2           // each TMR has `CHANNEL_NUMBER_PER_TMR` channels
typedef struct
{
    __IO uint32_t Reserved[4];
    __IO uint32_t Cfg;                  // 0x10
    __IO uint32_t IntEn;                // 0x14
    __IO uint32_t IntStatus;            // 0x18
    __IO uint32_t ChEn;                 // 0x1c
    TMR_CH_TypeDef Channels[CHANNEL_NUMBER_PER_TMR];   // 0x20
} TMR_TypeDef;

// function-reduced timer
typedef struct
{
    __IO uint32_t CTL;
    __IO uint32_t RELOAD;
    __IO uint32_t CNT;
} ETMR_TypeDef;

// watchdog timer
typedef struct
{
    __IO uint32_t Reserved[4];
    __IO uint32_t Ctrl;                 // 0x10
    __IO uint32_t Reset;                // 0x14
    __IO uint32_t WrEn;                 // 0x18
    __IO uint32_t St;                   // 0x1c
} WDT_TypeDef;


typedef struct
{
    __IO uint32_t Ctrl0;                // 0x00
    __IO uint32_t Ctrl1;                // 0x04
    __IO uint32_t Reserved[2];
    __IO uint32_t PeraTh;               // 0x10
    __IO uint32_t HighTh;               // 0x14
    __IO uint32_t DZoneTh;              // 0x18
    __IO uint32_t DmaData;              // 0x1c
} PWM_ChannelDef;

typedef struct
{
    __IO uint32_t Ctrl0;                // 0x00
    __IO uint32_t Ctrl1;                // 0x04
    __IO uint32_t Reserved[2];
} PCAP_ChannelDef;

typedef struct
{
    __IO uint32_t step0; // 0x00
    __IO uint32_t step1; // 0x04
    __IO uint32_t Reserved[2];
} PWM_STEP_ChannelDef;

// dedicated PWM
typedef struct
{
    PWM_ChannelDef Channels[3];         // 0x00
    PCAP_ChannelDef PCAPChannels[3];    // 0x60
    __IO uint32_t CapCntEn;             // 0x90
    __IO uint32_t CapCounter;           // 0x94
    __IO uint32_t Reserved[26];
    PWM_STEP_ChannelDef STEPChannels[3]; //0x100
} PWM_TypeDef;

// I2S
typedef struct
{
    __IO uint32_t ModeConfig;           // 0x00
    __IO uint32_t ClkDiv;               // 0x04
    __IO uint32_t Config;               // 0x08
    __IO uint32_t TX;                   // 0x0c
    __IO uint32_t RX;                   // 0x10
    __IO uint32_t Trig;                 // 0x14
    __IO uint32_t Status;               // 0x18
    __IO uint32_t FifoStatus;           // 0x1c
} I2S_TypeDef;

// GPIO
typedef struct
{
    __IO uint32_t Reserved[4];
    __IO uint32_t Cfg;                  // 0x10
    __IO uint32_t Reserved2[3];
    __IO uint32_t DataIn;               // 0x20
    __IO uint32_t DataOut;              // 0x24
    __IO uint32_t ChDir;                // 0x28
    __IO uint32_t DoutClear;            // 0x2c
    __IO uint32_t DoutSet;              // 0x30
    __IO uint32_t IOIE;                 // 0x34
    __IO uint32_t Reserved3[2];         // 0x38
    __IO uint32_t PullEn;               // 0x40
    __IO uint32_t PullType;             // 0x44
    __IO uint32_t Reserved4[2];         // 0x48
    __IO uint32_t IntEn;                // 0x50
    __IO uint32_t IntMod[4];            // 0x54
    __IO uint32_t IntStatus;            // 0x64
    __IO uint32_t Reserved6[2];
    __IO uint32_t DeBounceEn;           // 0x70
    __IO uint32_t DeBounceCtrl;         // 0x74
} GIO_TypeDef;

typedef struct tagDMA_Descriptor
{
    uint32_t Ctrl;                  // +0x00
    uint32_t TranSize;              // +0x04
    uint32_t SrcAddr;               // +0x08
    uint32_t Reserved1;
    uint32_t DstAddr;               // +0x10
    uint32_t Reserved2;
    struct tagDMA_Descriptor *Next; // +0x18    (8-bytes aligned address)
} DMA_Descriptor;

typedef struct
{
    DMA_Descriptor Descriptor;      // +0x00
    uint32_t Reserved3;             // +0x1c
} DMA_ChannelReg;

// DMA
typedef struct{
    __IO uint32_t Reserved1[8];
    __IO uint32_t Ctrl;                 // 0x20
    __IO uint32_t Abort;                // 0x24
    __IO uint32_t Reserved2[2];
    __IO uint32_t IntStatus;            // 0x30
    __IO uint32_t En;                   // 0x34
    __IO uint32_t Reserved3[2];
    DMA_ChannelReg Channels[4];         // 0x40
} DMA_TypeDef;

// System Control
typedef struct{
    __IO uint32_t CguCfg[8];           // 0x00
    __IO uint32_t RstuCfg[2];          // 0x20
    __IO uint32_t SysCtrl;             // 0x28
    __IO uint32_t CguCfg8;             // 0x2c
    __IO uint32_t DmaCtrl[2];          // 0x30
    __IO uint32_t Dma1Ctrl[2];         // 0x38
    __IO uint32_t PllCtrl;             // 0x40
    __IO uint32_t AnaCtrl;             // 0x44
    __IO uint32_t Reserved1[3];
    __IO uint32_t QdecCfg;             // 0x54
    __IO uint32_t Reserved2[2];
    __IO uint32_t SysIoStatus;         // 0x60
    __IO uint32_t SysIoWkSource;       // 0x64
    __IO uint32_t Reserved5[2];
    __IO uint32_t PCAPCtrl;            // 0x70
    __IO uint32_t SysEco;              // 0x74
    __IO uint32_t Fpu;                 // 0x78
    __IO uint32_t SysClk;              // 0x7C
    __IO uint32_t USBCfg;              // 0x80
} SYSCTRL_TypeDef;


typedef struct
{
    __IO uint32_t Reserved0[4];       //0x0
    __IO uint32_t TransFmt;           //0x10
    __IO uint32_t DirectIO;           //0x14
    __IO uint32_t Reserved1[2];       //0x18
    __IO uint32_t TransCtrl;          //0x20
    __IO uint32_t Cmd;                //0x24
    __IO uint32_t Addr;               //0x28
    __IO uint32_t Data;               //0x2C
    __IO uint32_t Ctrl;               //0x30
    __IO uint32_t Status;             //0x34
    __IO uint32_t IntrEn;             //0x38
    __IO uint32_t IntrSt;             //0x3C
    __IO uint32_t Timing;             //0x40
    __IO uint32_t Reserved2[3];       //0x44
    __IO uint32_t MemCtrl;            //0x50
    __IO uint32_t Reserved3[3];       //0x54
    __IO uint32_t SlvSt;              //0x60
    __IO uint32_t SlvDataCnt;         //0x64
    __IO uint32_t Reserved4[5];       //0x68
    __IO uint32_t Config;             //0x7C
} SSP_TypeDef;

typedef struct{
    __IO uint32_t sadc_cfg[3];            // 0x0
    __IO uint32_t sadc_data;              // 0x0c
    __IO uint32_t sadc_status;            // 0x10
    __IO uint32_t sadc_cfg3;              // 0x14
    __IO uint32_t Reserved[6];            // 0x18
    __IO uint32_t sadc_int_mask;          // 0x30
    __IO uint32_t sadc_int;               // 0x34
} SADC_TypeDef;

//QDEC
typedef struct
{
    __IO uint32_t channel_ctrl          ; // 0x00
    __IO uint32_t channel_mode          ; // 0x04
    __IO uint32_t channel_step          ; // 0x08
    __IO uint32_t channel_read_rab      ; // 0x0c
    __IO uint32_t channel_read_tc       ; // 0x10
    __IO uint32_t channel_write_a       ; // 0x14
    __IO uint32_t channel_write_b       ; // 0x18
    __IO uint32_t channel_write_c       ; // 0x1c
    __IO uint32_t channel_tiob0_rd      ; // 0x20
    __IO uint32_t channel_int_en        ; // 0x24
    __IO uint32_t channel_int_dis       ; // 0x28
    __IO uint32_t channel_int_rd        ; // 0x2c
    __IO uint32_t Reserved[4]           ; // 0x30
} QDEC_ChannelCtrlReg;

typedef struct{
    __IO QDEC_ChannelCtrlReg channels[3]; // 0x0
    __IO uint32_t bcr;                    // 0xc0
    __IO uint32_t bmr;                    // 0xc4
    __IO uint32_t qdec_inten;             // 0xc8
    __IO uint32_t qdec_intdis;            // 0xcc
    __IO uint32_t qdec_inten_rd;          // 0xd0
    __IO uint32_t qdec_status_sel;        // 0xd4
    __IO uint32_t pwm_fault;              // 0xd8
    __IO uint32_t Reserved;               // 0xdc
    __IO uint32_t dummy;                  // 0xe0
    __IO uint32_t wpmode;                 // 0xe4
    __IO uint32_t Reserved1;              // 0xe8
    __IO uint32_t addrsize;               // 0xec
    __IO uint32_t name1;                  // 0xf0
    __IO uint32_t name2;                  // 0xf4
    __IO uint32_t FEATURES;               // 0xf8
} QDEC_TypeDef;

typedef struct
{
    __IO uint32_t Config;
    __IO uint32_t IntEn;
    __IO uint32_t Cnt;
    __IO uint32_t DmaData;
    __IO uint32_t IntStatus;
} LPQDEC_TypeDef;

typedef struct{
    __IO uint32_t      DICtrlx;     //0x900 + i*20
    __IO uint8_t      _NOT_USED_25[4];
    __IO uint32_t      DIIntx;      //0x908 + i*20
    __IO uint8_t      _NOT_USED_26[4];
    __IO uint32_t      DISizex;     //0x910 + i*20
    __IO uint32_t      DIDmax;      //0x914 + i*20
    __IO uint32_t      DIFifox;     //0x918 + i*20
    __IO uint32_t      DIDmaxx;     //0x91C + i*20
}USB_DIEPReg;

typedef struct{
    __IO uint32_t      DOCtrlx;     //0xB00 + i*20
    __IO uint8_t      _NOT_USED_39[4];//
    __IO uint32_t      DOIntx;      //0xB08 + i*20
    __IO uint8_t      _NOT_USED_40[4];//
    __IO uint32_t      DOSizex;     //0xB10 + i*20
    __IO uint32_t      DODmax;      //0xB14 + i*20
    __IO uint8_t      _NOT_USED_41[4];//
    __IO uint32_t      DODmaxx;     //0xB1C + i*20
}USB_DOEPReg;

typedef struct
{
    __IO uint32_t      _NOT_USED_0;
    __IO uint32_t      UsbOTGIntStat;   //0x0004
    __IO uint32_t      UsbAConfig;      //0x0008
    __IO uint32_t      UsbConfig;       //0x000C
    __IO uint32_t      UsbRControl;     //0x0010
    __IO uint32_t      UsbIntStat;      //0x0014
    __IO uint32_t      UsbIntMask;      //0x0018
    __IO uint32_t      _NOT_USED_1[2];
    __IO uint32_t      UsbRFifoSize;    //0x0024
    __IO uint32_t      UsbTFifoSize;    //0x0028
    __IO uint32_t      _NOT_USED_2[3];  //0x002C
    __IO uint32_t      UsbGCCFG;        //0x0038
    __IO uint32_t      UsbCID;          //0x003C
    __IO uint32_t      UsbGSNPSID;      //0x0040
    __IO uint32_t      _NOT_USED_2b[2]; //0x0044
    __IO uint32_t      UsbHConfig3;     //0x004C
    __IO uint32_t      _NOT_USED_3[45];
    __IO uint32_t      UsbIFifo[5];     //0x0104
    __IO uint32_t      _NOT_USED_4[442];
    __IO uint32_t      UsbDConfig;      //0x0800
    __IO uint32_t      UsbDControl;     //0x0804
    __IO uint32_t      UsbDStatus;      //0x0808
    __IO uint32_t      _NOT_USED_5[1];
    __IO uint32_t      UsbDIMask;       //0x0810
    __IO uint32_t      UsbDOMask;       //0x0814
    __IO uint32_t      UsbDInt;         //0x0818
    __IO uint32_t      UsbDIntMask;     //0x081C
    __IO uint32_t      _NOT_USED_51[4];
    __IO uint32_t      UsbDThreCtrl;    //0x0830
    __IO uint32_t      _NOT_USED_6[51];
    __IO uint32_t      UsbDICtrl0;      //0x0900
    __IO uint8_t       _NOT_USED_23[4]; //0x0904
    __IO uint32_t      UsbDIInt0;       //0x0908
    __IO uint8_t       _NOT_USED_24[4]; //0x090C
    __IO uint32_t      UsbDISize0;      //0x0910
    __IO uint32_t      UsbDIDma0;       //0x0914
    __IO uint32_t      UsbDIFifo0;      //0x0918
    __IO uint32_t      UsbDIDmax0;      //0x091C
    USB_DIEPReg        UsbDIxConfig[5]; //0x0920
    __IO uint8_t       _NOT_USED_35[320];//0x09C0
    __IO uint32_t      UsbDOCtrl0;      //0x0B00
    __IO uint8_t       _NOT_USED_36[4]; //0x0B04
    __IO uint32_t      UsbDOInt0;       //0x0B08
    __IO uint8_t       _NOT_USED_37[4]; //0x0B0C
    __IO uint32_t      UsbDOSize0;      //0x0B10
    __IO uint32_t      UsbDODma0;       //0x0B14
    __IO uint8_t       _NOT_USED_38[4]; //0x0B18
    __IO uint32_t      UsbDODmax0;      //0x0B1C
    USB_DOEPReg        UsbDOxConfig[5]; //0x0B20
    __IO uint8_t       _NOT_USED_54[576];//0x0BC0
    __IO uint32_t      UsbPCConfig;     //0x0E00
} USB_TypeDef;

typedef struct
{
    __IO uint32_t      PHY_CTRL_CFG0;   //0x0000: USB 2.0 HS nanoPHY Control Configuration0
    __IO uint32_t      PHY_CTRL_CFG1;   //0x0004: USB 2.0 HS nanoPHY Control Configuration1
} USB_PHY_CTRL_TypeDef;

#define USB_PHY_CFG0_DEFAULT            0x09210000UL
#define USB_PHY_CFG1_DEFAULT            0x0338F434UL
#define USB_PHY_CFG0_DRVVBUS_Pos        0U
#define USB_PHY_CFG0_DRVVBUS_Msk        (1UL << USB_PHY_CFG0_DRVVBUS_Pos)
#define USB_PHY_CFG0_CHRGVBUS_Pos       1U
#define USB_PHY_CFG0_CHRGVBUS_Msk       (1UL << USB_PHY_CFG0_CHRGVBUS_Pos)
#define USB_PHY_CFG0_DISCHRGVBUS_Pos    2U
#define USB_PHY_CFG0_DISCHRGVBUS_Msk    (1UL << USB_PHY_CFG0_DISCHRGVBUS_Pos)
#define USB_PHY_CFG0_VBUSVLDEXTSEL_Pos  3U
#define USB_PHY_CFG0_VBUSVLDEXTSEL_Msk  (1UL << USB_PHY_CFG0_VBUSVLDEXTSEL_Pos)
#define USB_PHY_CFG0_VBUSVLDEXT_Pos     4U
#define USB_PHY_CFG0_VBUSVLDEXT_Msk     (1UL << USB_PHY_CFG0_VBUSVLDEXT_Pos)
#define USB_PHY_CFG0_OTGDISABLE_Pos     5U
#define USB_PHY_CFG0_OTGDISABLE_Msk     (1UL << USB_PHY_CFG0_OTGDISABLE_Pos)
#define USB_PHY_CFG0_COMMONONN_Pos      24U
#define USB_PHY_CFG0_COMMONONN_Msk      (1UL << USB_PHY_CFG0_COMMONONN_Pos)
#define USB_PHY_CFG0_PORTRESET_Pos      25U
#define USB_PHY_CFG0_PORTRESET_Msk      (1UL << USB_PHY_CFG0_PORTRESET_Pos)
#define USB_PHY_CFG0_LOOPBACKENB_Pos    26U
#define USB_PHY_CFG0_LOOPBACKENB_Msk    (1UL << USB_PHY_CFG0_LOOPBACKENB_Pos)
#define USB_PHY_CFG0_SLEEPM_Pos         27U
#define USB_PHY_CFG0_SLEEPM_Msk         (1UL << USB_PHY_CFG0_SLEEPM_Pos)

typedef struct
{
    __IO uint32_t      key_scanner_ctrl0; //0x0000
    __IO uint32_t      key_scanner_ctrl1; //0x0004
    __IO uint32_t      key_row_mask_ctrl; //0x0008
    __IO uint32_t      key_col_mask_ctrl; //0x000C
    __IO uint32_t      key_int_en;        //0x0010
    __IO uint32_t      key_int;           //0x0014
    __IO uint32_t      fifo_status;       //0x0018
    __IO uint32_t      key_data;          //0x001C
    __IO uint32_t      key_trig;          //0x0020
    __IO uint32_t      key_err_cfg;       //0x0024
    __IO uint32_t      key_debouncd_cfg0; //0x0028
    __IO uint32_t      key_debouncd_cfg1; //0x002C
} KEYSCAN_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task_chg_en[4];     //0x000
    __IO uint32_t      reg_task_chg_DIS[4];    //0x010
    __IO uint32_t      reg_sub_task_chg_en[4]; //0x020
    __IO uint32_t      reg_sub_task_chg_DIS[4];//0x030
    __IO uint32_t      _NOT_USED_1[48];        //0x040
    __IO uint32_t      reg_ch_en;              //0x100
    __IO uint32_t      reg_ch_en_set;          //0x104
    __IO uint32_t      reg_ch_en_clr;          //0x108
    __IO uint32_t      ReservedMap[61];        //0x10c..0x1fc
    __IO uint32_t      reg_chg_map[4];         //0x200
}PTEC_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task[6];         //0x000
    __IO uint32_t      _NOT_USED_1[2];         //0x01c
    __IO uint32_t      reg_sub_task[6];     //0x020
    __IO uint32_t      _NOT_USED_2[2];         //0x03c
    __IO uint32_t      reg_event;           //0x040
    __IO uint32_t      reg_pub_event[3];    //0x044
}PTE_QDEC_TypeDef;

typedef struct
{
    __IO uint32_t      reg_event;           //0x050
    __IO uint32_t      reg_pub_event[8];    //0x054
    __IO uint32_t      _NOT_USED_3[3];         //0x074
}PTE_DMA_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task[24];         //0x080
    __IO uint32_t      reg_sub_task[24];         //0x0f0
    __IO uint32_t      reg_event;           //0x160
    __IO uint32_t      reg_pub_event[8];         //0x164
    __IO uint32_t      _NOT_USED[3];
}PTE_GPIOTE_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task[16];         //0x0170
    __IO uint32_t      reg_sub_task[16];         //0x160
    __IO uint32_t      reg_event;           //0x160
    __IO uint32_t      reg_pub_event[8];         //0x164
    __IO uint32_t      _NOT_USED[3];
}PTE_Timer_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task[2];         //0x220
    __IO uint32_t      reg_sub_task[2];         //0x160
    __IO uint32_t      reg_event;           //0x160
    __IO uint32_t      reg_pub_event0;         //0x164
    __IO uint32_t      _NOT_USED[2];
}PTE_QSPI_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task0;         //0x240
    __IO uint32_t      reg_sub_task0;         //0x160
    __IO uint32_t      reg_event;           //0x160
    __IO uint32_t      reg_pub_event0;         //0x164
}PTE_I2C_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task[3];         //0x250
    __IO uint32_t      _NOT_USED;
    __IO uint32_t      reg_sub_task[3];         //0x260
    __IO uint32_t      _NOT_USED1;
    __IO uint32_t      reg_event;           //0x270
    __IO uint32_t      reg_pub_event[2];         //0x164
    __IO uint32_t      _NOT_USED2;
}PTE_SADC_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task[4];         //0x280
    __IO uint32_t      reg_sub_task[4];         //0x160
    __IO uint32_t      reg_event;           //0x160
    __IO uint32_t      reg_pub_event[2];         //0x164
    __IO uint32_t      _NOT_USED;
}PTE_Uart_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task[2];         //0x2e0
    __IO uint32_t      reg_sub_task[2];         //0x160
    __IO uint32_t      reg_event;           //0x160
    __IO uint32_t      reg_pub_event0;         //0x164
    __IO uint32_t      _NOT_USED[2];
}PTE_SPI_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task[21];         //0x300
    __IO uint32_t      _NOT_USED0[3];
    __IO uint32_t      reg_sub_task[21];         //0x160
    __IO uint32_t      _NOT_USED1[3];
    __IO uint32_t      reg_event;           //0x160
    __IO uint32_t      reg_pub_event[9];         //0x164
    __IO uint32_t      _NOT_USED2[2];
}PTE_PWM_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task[4];         //0x4a0
    __IO uint32_t      reg_sub_task[4];         //0x4b0
}PTE_I2S_TypeDef;

typedef struct
{
    __IO uint32_t      reg_task0;         //0x4c0
    __IO uint32_t      reg_sub_task0;         //0x4c4
    __IO uint32_t      reg_task1;         //0x4c8
    __IO uint32_t      reg_sub_task1;         //0x4cc
    __IO uint32_t      Reserved[8];
    __IO uint32_t      reg_event;           //0x4f0
    __IO uint32_t      reg_pub_event0;         //0x4f4
    __IO uint32_t      ReservedEnd[2];
}PTE_ASDM_TypeDef;

typedef struct
{
    PTE_QDEC_TypeDef 	PTE_QDEC;
    PTE_DMA_TypeDef 	PTE_DMA;
    PTE_GPIOTE_TypeDef 	PTE_GPIOTE;
    PTE_Timer_TypeDef 	PTE_TIMER0;
    PTE_QSPI_TypeDef 	PTE_QSPI;
    PTE_I2C_TypeDef 	PTE_I2C;
    PTE_SADC_TypeDef 	PTE_SADC;
    PTE_Uart_TypeDef 	PTE_UART0;
    PTE_Uart_TypeDef 	PTE_UART1;
    PTE_SPI_TypeDef 	PTE_SPI;
    PTE_PWM_TypeDef 	PTE_PWM;
    PTE_Timer_TypeDef 	PTE_TIMER1;
    PTE_I2S_TypeDef 	PTE_I2S;
    PTE_ASDM_TypeDef 	PTE_ASDM;
    PTE_SPI_TypeDef     PTE_SPI2;
}PTE_BUS_TypeDef;

typedef struct
{
    __IO uint32_t reg_gpiote_config[4];
}GPIOTE_TypeDef;

typedef struct
{
    __IO uint32_t asdm_ctrl;
    __IO uint32_t asdm_sr;
    __IO uint32_t asdm_clr;
    __IO uint32_t asdm_mute_ctrl;
    __IO uint32_t asdm_vol_ctrl;
    __IO uint32_t asdm_dout;
    __IO uint32_t asdm_hpf_coef;
    __IO uint32_t asdm_rx_ctrl;
    __IO uint32_t asdm_agc_ctrl0;
    __IO uint32_t asdm_agc_ctrl1;
    __IO uint32_t asdm_agc_ctrl2;
    __IO uint32_t asdm_agc_st;
    __IO uint32_t asdm_ana_ctrl0;
    __IO uint32_t asdm_pga_en_ibias;
    __IO uint32_t Reserved1;
    __IO uint32_t pga_l_ctrl;
    __IO uint32_t pga_l_vol_ctrl;
    __IO uint32_t micbias_ctrl;
    __IO uint32_t ckgt_ctrl;
    __IO uint32_t fifo_addr;
}ASDM_TypeDef;

typedef struct
{
    __IO uint32_t uart_cfg;
    __IO uint32_t uart_irq;
    __IO uint32_t uart_baud;
    __IO uint32_t uart_data;
}HUART_TypeDef;

typedef struct
{
    __IO uint32_t isu_clk_ctrl;
    __IO uint32_t isu_trng_ctrl;//0x200
    __IO uint32_t isu_entropy_src;
    __IO uint32_t isu_entropy_sample;
    __IO uint32_t isu_post_process;
    __IO uint32_t isu_evalue;
    __IO uint32_t isu_trng_status;
    __IO uint32_t isu_int_mask;
    __IO uint32_t isu_pool_fifo;//0x280
    __IO uint32_t isu_pool_status;
    __IO uint32_t isu_aca_status;//0x312c
    __IO uint32_t isu_sram_write_addr;
    __IO uint32_t isu_sram_write_data;
    __IO uint32_t isu_sram_read_addr;
    __IO uint32_t isu_sram_read_data;
}ISU_TypeDef;

typedef struct
{
    __IO uint32_t mmc_arg;
    __IO uint32_t mmc_cmd_cfg;
    __IO uint32_t mmc_resp[4];
    __IO uint32_t mmc_data_timeout;
    __IO uint32_t mmc_ctrl;
    __IO uint32_t mmc_cmd_timeout;
    __IO uint32_t mmc_div;
    __IO uint32_t mmc_reset;
    __IO uint32_t mmc_vol_power;
    uint32_t reserved;
    __IO uint32_t mmc_cmd_event;
    __IO uint32_t mmc_cmd_event_mask;
    __IO uint32_t mmc_data_event;
    __IO uint32_t mmc_data_event_mask;
    __IO uint32_t mmc_block_size;
    __IO uint32_t mmc_block_count;
    __IO uint32_t mmc_data_buf_addr;
}SDIO_TypeDef;
/******************************************************************************/
/*                         memory map                                         */
/******************************************************************************/

#define ROM_BASE           ((uint32_t)0x00000000UL)
#define FLASH_BASE         ((uint32_t)0x02000000UL)
#define QSPI1_MEM_BASE     ((uint32_t)0x04000000UL)
#define QSPI2_MEM_BASE     ((uint32_t)0x06000000UL)
#define SYS_MEM_BASE       ((uint32_t)0x20000000UL)
#define SHARE_MEM_BASE     ((uint32_t)0x40120000UL)
#define QSPI1_RAM_BASE     ((uint32_t)0x24000000UL)
#define QSPI2_RAM_BASE     ((uint32_t)0x26000000UL)

#define APB1_BASE           ((uint32_t)0x40000000UL)
#define APB1_SYSCTRL_BASE   (APB1_BASE + 0x00000)
#define APB1_WDT_BASE       (APB1_BASE + 0x01000)
#define APB1_TMR0_BASE      (APB1_BASE + 0x02000)
#define APB1_TMR1_BASE      (APB1_BASE + 0x03000)
#define APB1_UART0_BASE     (APB1_BASE + 0x04000)
#define APB1_IOMUX_BASE     (APB1_BASE + 0x05000)
#define APB1_GPIO0_BASE     (APB1_BASE + 0x06000)
#define APB1_GPIO1_BASE     (APB1_BASE + 0x07000)
#define APB1_HUART0_BASE    (APB1_BASE + 0x08000)
#define APB1_HUART1_BASE    (APB1_BASE + 0x09000)
#define APB1_ISU_BASE       (APB1_BASE + 0x0a000)
#define APB1_USB_PHY_CTRL_BASE (APB1_BASE + 0x0c000)
#define APB1_DMA0_BASE      (APB1_BASE + 0x10000)
#define APB1_SPI1_BASE      (APB1_BASE + 0x11000)
#define APB1_RTIMER2_BASE   (APB1_BASE + 0x12000)
#define APB1_RTIMER3_BASE   (APB1_BASE + 0x12010)
#define APB1_UART1_BASE     (APB1_BASE + 0x13000)
#define APB1_TRNG_BASE      (APB1_BASE + 0x14000)
#define APB1_QSPI2_BASE     (APB1_BASE + 0x16000)
#define APB1_SADC_BASE      (APB1_BASE + 0x17000)
#define APB1_PTE_BUS_BASE   (APB1_BASE + 0x18000)
#define APB1_PTEC_BASE      (APB1_BASE + 0x19000)
#define APB1_I2C0_BASE      (APB1_BASE + 0x1a000)

#define APB2_BASE           ((uint32_t)0x40020000UL)
#define APB2_KEYSCAN_BASE   (APB2_BASE + 0x00000)
#define APB2_HUART2_BASE    (APB2_BASE + 0x01000)
#define APB2_QSPI0_BASE     (APB2_BASE + 0x02000)
#define APB2_SDIO_BASE      ((uint32_t)0x40230000UL) /* register-list mmch base */
#define APB2_I2S_BASE       (APB2_BASE + 0x04000)
#define APB2_PWM_BASE       (APB2_BASE + 0x05000)
#define APB2_QDEC_BASE      (APB2_BASE + 0x06000)
#define APB2_DADC_BASE      (APB2_BASE + 0x07000)
#define APB2_DMA_BASE       (APB2_BASE + 0x08000)
#define APB2_GPIOTE_BASE    (APB2_BASE + 0x09000)
/* Silicon-verified APB2 map: CAN0=0x4002A000 (VER=0x0706), CAN1=0x4002B000 (VER=0x0706), I2S_TDM=0x4002C000. */
#define APB2_CAN0_BASE      (APB2_BASE + 0x0a000)
#define APB2_CAN1_BASE      (APB2_BASE + 0x0b000)
#define APB2_I2S_TDM_BASE   (APB2_BASE + 0x0c000)
#define APB2_CAN0           ((CAN_TypeDef *)APB2_CAN0_BASE)
#define APB2_CAN1           ((CAN_TypeDef *)APB2_CAN1_BASE)
#define APB2_I2S_TDM        ((I2S_TypeDef *)APB2_I2S_TDM_BASE)


#define AON_APB_BASE        ((uint32_t)0x40100000UL)
#define AON2_CTRL_BASE      (AON_APB_BASE + 0x0000)
#define AONAPB_LPUART_BASE  (AON_APB_BASE + 0x0800)
#define AONAPB_LPTIMER_BASE (AON_APB_BASE + 0x1000)
#define AONAPB_LPQDEC_BASE  (AON_APB_BASE + 0x1800)
#define AON1_CTRL_BASE      (AON_APB_BASE + 0x2000)
#define AHB_USB_BASE        (AON_APB_BASE + 0x80000)


#define APB1_SYSCTRL        ((SYSCTRL_TypeDef *)APB1_SYSCTRL_BASE)
#define APB1_WDT            ((WDT_TypeDef *)APB1_WDT_BASE)
#define APB1_TMR0           ((TMR_TypeDef *)APB1_TMR0_BASE)
#define APB1_TMR1           ((TMR_TypeDef *)APB1_TMR1_BASE)
#define APB1_UART0          ((UART_TypeDef *)APB1_UART0_BASE)
#define APB1_PINCTRL        ((PINCTRL_TypeDef *)APB1_IOMUX_BASE)
#define APB1_GPIO0          ((GIO_TypeDef *)APB1_GPIO0_BASE)
#define APB1_GPIO1          ((GIO_TypeDef *)APB1_GPIO1_BASE)
#define APB1_DMA0           ((DMA_TypeDef *)APB1_DMA0_BASE)
#define APB1_SSP1           ((SSP_TypeDef *)APB1_SPI1_BASE)
#define APB1_ETMR2          ((ETMR_TypeDef *)APB1_RTIMER2_BASE)
#define APB1_ETMR3          ((ETMR_TypeDef *)APB1_RTIMER3_BASE)
#define APB1_UART1          ((UART_TypeDef *)APB1_UART1_BASE)
#define APB1_SSP2           ((SSP_TypeDef *)APB1_QSPI2_BASE)
#define APB1_SADC           ((SADC_TypeDef *)APB1_SADC_BASE)
#define APB1_PTE            ((PTEC_TypeDef *)APB1_PTEC_BASE)
#define APB1_PTE_BUS        ((PTE_BUS_TypeDef *)APB1_PTE_BUS_BASE)
#define APB1_I2C0           ((I2C_TypeDef *)APB1_I2C0_BASE)
#define APB1_HUART0         ((HUART_TypeDef *)APB1_HUART0_BASE)
#define APB1_HUART1         ((HUART_TypeDef *)APB1_HUART1_BASE)

#define APB2_KEYSCAN        ((KEYSCAN_TypeDef *)APB2_KEYSCAN_BASE)
#define APB2_I2S            ((I2S_TypeDef *)APB2_I2S_BASE)
#define APB2_PWM            ((PWM_TypeDef *)APB2_PWM_BASE)
#define APB2_QDEC           ((QDEC_TypeDef *)APB2_QDEC_BASE)
#define APB2_ASDM           ((ASDM_TypeDef *)APB2_DADC_BASE)
#define APB2_DMA1           ((DMA_TypeDef *)APB2_DMA_BASE)
#define APB2_GPIOTE         ((GPIOTE_TypeDef *)APB2_GPIOTE_BASE)
#define APB2_SSP0           ((SSP_TypeDef *)APB2_QSPI0_BASE)
#define APB2_HUART2         ((HUART_TypeDef *)APB2_HUART2_BASE)
#define APB2_SDIO           ((SDIO_TypeDef *)APB2_SDIO_BASE)

#define AHB_LPUART          ((HUART_TypeDef *)AONAPB_LPUART_BASE)
#define AHB_LPTIMER         ((ETMR_TypeDef *)AONAPB_LPTIMER_BASE)
#define AHB_LPQDEC          ((LPQDEC_TypeDef *)AONAPB_LPQDEC_BASE)
#define AHB_USB             ((USB_TypeDef *)AHB_USB_BASE)
#define APB1_USB_PHY_CTRL   ((USB_PHY_CTRL_TypeDef *)APB1_USB_PHY_CTRL_BASE)


#define APB_SPI             APB1_SSP1
#define APB_QSPI1           APB2_SSP0
#define APB_QSPI2           APB1_SSP2
#define APB_UART0           APB1_UART0
#define APB_UART1           APB1_UART1
#define APB_I2C0            APB1_I2C0

// Test if in interrupt mode
#define IS_IN_INTERRUPT() ((SCB->ICSR & SCB_ICSR_VECTACTIVE_Msk) != 0)

// Test if debugger is attached
#define IS_DEBUGGER_ATTACHED() (CoreDebug->DHCSR & CoreDebug_DHCSR_C_DEBUGEN_Msk)

#ifdef USE_STDPERIPH_DRIVER
    #include "peripheral_pinctrl.h"
    #include "peripheral_adc.h"
    #include "peripheral_asdm.h"
    #include "peripheral_dma.h"
    #include "peripheral_gpio.h"
    #include "peripheral_i2c.h"
    #include "peripheral_i2s.h"
    #include "peripheral_pte.h"
    #include "peripheral_pwm.h"
    #include "peripheral_qdec.h"
    #include "peripheral_ssp.h"
    #include "peripheral_sysctrl.h"
    #include "peripheral_timer.h"
    #include "peripheral_etimer.h"
    #include "peripheral_uart.h"
    #include "peripheral_lpuart.h"
    #include "peripheral_usb.h"
    #include "peripheral_gpiote.h"
    #include "peripheral_trng.h"
    #include "peripheral_sdio.h"
    #include "peripheral_can.h"
    #include "peripheral_isu.h"
#endif

#define OSC_CLK_FREQ  24000000UL

#define RTC_CLK_FREQ  32768

#ifdef __cplusplus
}
#endif

#endif




