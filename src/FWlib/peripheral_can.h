#ifndef PERIPHERAL_CAN_H
#define PERIPHERAL_CAN_H

#include "ingsoc.h"

#ifdef __cplusplus
extern "C" {
#endif

#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)

/* ============================================================================
 * Register Layout (apb_can: CAN0 @ 0x4002B000, CAN1 @ 0x4002C000)
 * ============================================================================ */
typedef struct {
    __I  uint32_t RBUF[18];      /* 0x00..0x44: Receive Buffer slot */
    __I  uint32_t RTS[2];        /* 0x48..0x4C: Reception Time Stamp (64-bit) */
    __IO uint32_t TBUF[18];      /* 0x50..0x94: Transmit Buffer slot */
    __I  uint32_t TTS[2];        /* 0x98..0x9C: Transmission Time Stamp (64-bit) */
    __IO uint32_t CTRL0;         /* 0xA0: Control register 0 */
    __IO uint32_t CTRL1;         /* 0xA4: Control register 1 (IE + W1C IF + EWL/AFWL) */
    __IO uint32_t TIME0;         /* 0xA8: Nominal (slow) bit timing */
    __IO uint32_t TIME1;         /* 0xAC: Data (fast) bit timing */
    __IO uint32_t ERROR0;        /* 0xB0: Error & TDC register */
    __IO uint32_t AC0;           /* 0xB4: Acceptance filter control & timestamp enable */
    __IO uint32_t ACODE;         /* 0xB8: Acceptance code/mask value */
    __IO uint32_t TRIG;          /* 0xBC: Version & TTCAN trigger control */
    __IO uint32_t REF_MSG;       /* 0xC0: TTCAN reference message ID */
    __IO uint32_t TRIG_CFG;      /* 0xC4: TTCAN trigger configuration */
    __IO uint32_t TTWT;          /* 0xC8: TTCAN watch trigger time */
} CAN_TypeDef;

/* ============================================================================
 * CTRL0 (0xA0) Bitfields
 * ============================================================================ */
#define CAN_CTRL0_BUSOFF_Pos        0U
#define CAN_CTRL0_BUSOFF_Msk        (1UL << CAN_CTRL0_BUSOFF_Pos)
#define CAN_CTRL0_TACTIVE_Pos       1U
#define CAN_CTRL0_TACTIVE_Msk       (1UL << CAN_CTRL0_TACTIVE_Pos)
#define CAN_CTRL0_RACTIVE_Pos       2U
#define CAN_CTRL0_RACTIVE_Msk       (1UL << CAN_CTRL0_RACTIVE_Pos)
#define CAN_CTRL0_TSSS_Pos          3U
#define CAN_CTRL0_TSSS_Msk          (1UL << CAN_CTRL0_TSSS_Pos)
#define CAN_CTRL0_TPSS_Pos          4U
#define CAN_CTRL0_TPSS_Msk          (1UL << CAN_CTRL0_TPSS_Pos)
#define CAN_CTRL0_LBMI_Pos          5U
#define CAN_CTRL0_LBMI_Msk          (1UL << CAN_CTRL0_LBMI_Pos)
#define CAN_CTRL0_LBME_Pos          6U
#define CAN_CTRL0_LBME_Msk          (1UL << CAN_CTRL0_LBME_Pos)
#define CAN_CTRL0_RESET_Pos         7U
#define CAN_CTRL0_RESET_Msk         (1UL << CAN_CTRL0_RESET_Pos)
#define CAN_CTRL0_TSA_Pos           8U
#define CAN_CTRL0_TSA_Msk           (1UL << CAN_CTRL0_TSA_Pos)
#define CAN_CTRL0_TSALL_Pos         9U
#define CAN_CTRL0_TSALL_Msk         (1UL << CAN_CTRL0_TSALL_Pos)
#define CAN_CTRL0_TSONE_Pos         10U
#define CAN_CTRL0_TSONE_Msk         (1UL << CAN_CTRL0_TSONE_Pos)
#define CAN_CTRL0_TPA_Pos           11U
#define CAN_CTRL0_TPA_Msk           (1UL << CAN_CTRL0_TPA_Pos)
#define CAN_CTRL0_TPE_Pos           12U
#define CAN_CTRL0_TPE_Msk           (1UL << CAN_CTRL0_TPE_Pos)
#define CAN_CTRL0_STBY_Pos          13U
#define CAN_CTRL0_STBY_Msk          (1UL << CAN_CTRL0_STBY_Pos)
#define CAN_CTRL0_LOM_Pos           14U
#define CAN_CTRL0_LOM_Msk           (1UL << CAN_CTRL0_LOM_Pos)
#define CAN_CTRL0_TBSEL_Pos         15U
#define CAN_CTRL0_TBSEL_Msk         (1UL << CAN_CTRL0_TBSEL_Pos)
#define CAN_CTRL0_TSSTAT_Pos        16U
#define CAN_CTRL0_TSSTAT_Msk        (3UL << CAN_CTRL0_TSSTAT_Pos)
#define CAN_CTRL0_RBUF_DMA_ENA_Pos  18U
#define CAN_CTRL0_RBUF_DMA_ENA_Msk  (1UL << CAN_CTRL0_RBUF_DMA_ENA_Pos)
#define CAN_CTRL0_TBUF_DMA_ENA_Pos  19U
#define CAN_CTRL0_TBUF_DMA_ENA_Msk  (1UL << CAN_CTRL0_TBUF_DMA_ENA_Pos)
#define CAN_CTRL0_TTTBM_Pos         20U
#define CAN_CTRL0_TTTBM_Msk         (1UL << CAN_CTRL0_TTTBM_Pos)
#define CAN_CTRL0_TSMODE_Pos        21U
#define CAN_CTRL0_TSMODE_Msk        (1UL << CAN_CTRL0_TSMODE_Pos)
#define CAN_CTRL0_TSNEXT_Pos        22U
#define CAN_CTRL0_TSNEXT_Msk        (1UL << CAN_CTRL0_TSNEXT_Pos)
#define CAN_CTRL0_FD_ISO_Pos        23U
#define CAN_CTRL0_FD_ISO_Msk        (1UL << CAN_CTRL0_FD_ISO_Pos)
#define CAN_CTRL0_RSTAT_Pos         24U
#define CAN_CTRL0_RSTAT_Msk         (3UL << CAN_CTRL0_RSTAT_Pos)
#define CAN_CTRL0_RBALL_Pos         27U
#define CAN_CTRL0_RBALL_Msk         (1UL << CAN_CTRL0_RBALL_Pos)
#define CAN_CTRL0_RREL_Pos          28U
#define CAN_CTRL0_RREL_Msk          (1UL << CAN_CTRL0_RREL_Pos)
#define CAN_CTRL0_ROV_Pos           29U
#define CAN_CTRL0_ROV_Msk           (1UL << CAN_CTRL0_ROV_Pos)
#define CAN_CTRL0_ROM_Pos           30U
#define CAN_CTRL0_ROM_Msk           (1UL << CAN_CTRL0_ROM_Pos)
#define CAN_CTRL0_SACK_Pos          31U
#define CAN_CTRL0_SACK_Msk          (1UL << CAN_CTRL0_SACK_Pos)

/* Persistent RW config bits in CTRL0 (excludes RO and command/W1P bits) */
#define CAN_CTRL0_STABLE_MASK       0xC8BCE0F8UL

/* ============================================================================
 * CTRL1 (0xA4) Bitfields (IE + W1C IF + EWL/AFWL)
 * ============================================================================ */
#define CAN_CTRL1_TSFF_Pos          0U
#define CAN_CTRL1_TSFF_Msk          (1UL << CAN_CTRL1_TSFF_Pos)
#define CAN_CTRL1_EIE_Pos           1U
#define CAN_CTRL1_EIE_Msk           (1UL << CAN_CTRL1_EIE_Pos)
#define CAN_CTRL1_TSIE_Pos          2U
#define CAN_CTRL1_TSIE_Msk          (1UL << CAN_CTRL1_TSIE_Pos)
#define CAN_CTRL1_TPIE_Pos          3U
#define CAN_CTRL1_TPIE_Msk          (1UL << CAN_CTRL1_TPIE_Pos)
#define CAN_CTRL1_RAFIE_Pos         4U
#define CAN_CTRL1_RAFIE_Msk         (1UL << CAN_CTRL1_RAFIE_Pos)
#define CAN_CTRL1_RFIE_Pos          5U
#define CAN_CTRL1_RFIE_Msk          (1UL << CAN_CTRL1_RFIE_Pos)
#define CAN_CTRL1_ROIE_Pos          6U
#define CAN_CTRL1_ROIE_Msk          (1UL << CAN_CTRL1_ROIE_Pos)
#define CAN_CTRL1_RIE_Pos           7U
#define CAN_CTRL1_RIE_Msk           (1UL << CAN_CTRL1_RIE_Pos)
#define CAN_CTRL1_AIF_Pos           8U
#define CAN_CTRL1_AIF_Msk           (1UL << CAN_CTRL1_AIF_Pos)
#define CAN_CTRL1_EIF_Pos           9U
#define CAN_CTRL1_EIF_Msk           (1UL << CAN_CTRL1_EIF_Pos)
#define CAN_CTRL1_TSIF_Pos          10U
#define CAN_CTRL1_TSIF_Msk          (1UL << CAN_CTRL1_TSIF_Pos)
#define CAN_CTRL1_TPIF_Pos          11U
#define CAN_CTRL1_TPIF_Msk          (1UL << CAN_CTRL1_TPIF_Pos)
#define CAN_CTRL1_RAFIF_Pos         12U
#define CAN_CTRL1_RAFIF_Msk         (1UL << CAN_CTRL1_RAFIF_Pos)
#define CAN_CTRL1_RFIF_Pos          13U
#define CAN_CTRL1_RFIF_Msk          (1UL << CAN_CTRL1_RFIF_Pos)
#define CAN_CTRL1_ROIF_Pos          14U
#define CAN_CTRL1_ROIF_Msk          (1UL << CAN_CTRL1_ROIF_Pos)
#define CAN_CTRL1_RIF_Pos           15U
#define CAN_CTRL1_RIF_Msk           (1UL << CAN_CTRL1_RIF_Pos)
#define CAN_CTRL1_BEIF_Pos          16U
#define CAN_CTRL1_BEIF_Msk          (1UL << CAN_CTRL1_BEIF_Pos)
#define CAN_CTRL1_BEIE_Pos          17U
#define CAN_CTRL1_BEIE_Msk          (1UL << CAN_CTRL1_BEIE_Pos)
#define CAN_CTRL1_ALIF_Pos          18U
#define CAN_CTRL1_ALIF_Msk          (1UL << CAN_CTRL1_ALIF_Pos)
#define CAN_CTRL1_ALIE_Pos          19U
#define CAN_CTRL1_ALIE_Msk          (1UL << CAN_CTRL1_ALIE_Pos)
#define CAN_CTRL1_EPIF_Pos          20U
#define CAN_CTRL1_EPIF_Msk          (1UL << CAN_CTRL1_EPIF_Pos)
#define CAN_CTRL1_EPIE_Pos          21U
#define CAN_CTRL1_EPIE_Msk          (1UL << CAN_CTRL1_EPIE_Pos)
#define CAN_CTRL1_EPASS_Pos         22U
#define CAN_CTRL1_EPASS_Msk         (1UL << CAN_CTRL1_EPASS_Pos)
#define CAN_CTRL1_EWARN_Pos         23U
#define CAN_CTRL1_EWARN_Msk         (1UL << CAN_CTRL1_EWARN_Pos)
#define CAN_CTRL1_EWL_Pos           24U
#define CAN_CTRL1_EWL_Msk           (0xFUL << CAN_CTRL1_EWL_Pos)
#define CAN_CTRL1_AFWL_Pos          28U
#define CAN_CTRL1_AFWL_Msk          (0xFUL << CAN_CTRL1_AFWL_Pos)

#define CAN_INT_IE_ALL              (CAN_CTRL1_EIE_Msk | CAN_CTRL1_TSIE_Msk | CAN_CTRL1_TPIE_Msk | \
                                     CAN_CTRL1_RAFIE_Msk | CAN_CTRL1_RFIE_Msk | CAN_CTRL1_ROIE_Msk | \
                                     CAN_CTRL1_RIE_Msk | CAN_CTRL1_BEIE_Msk | CAN_CTRL1_ALIE_Msk | \
                                     CAN_CTRL1_EPIE_Msk)

#define CAN_INT_FLAG_ALL            (CAN_CTRL1_AIF_Msk | CAN_CTRL1_EIF_Msk | CAN_CTRL1_TSIF_Msk | \
                                     CAN_CTRL1_TPIF_Msk | CAN_CTRL1_RAFIF_Msk | CAN_CTRL1_RFIF_Msk | \
                                     CAN_CTRL1_ROIF_Msk | CAN_CTRL1_RIF_Msk | CAN_CTRL1_BEIF_Msk | \
                                     CAN_CTRL1_ALIF_Msk | CAN_CTRL1_EPIF_Msk)

/* Non-W1C RW fields in CTRL1: IE bits + EWL + AFWL */
#define CAN_CTRL1_RW_MASK           (CAN_INT_IE_ALL | CAN_CTRL1_EWL_Msk | CAN_CTRL1_AFWL_Msk)

/* ============================================================================
 * TIME0 (0xA8), TIME1 (0xAC), ERROR0 (0xB0), AC0 (0xB4), TRIG (0xBC)
 * ============================================================================ */
#define CAN_TIME0_S_SEG1_Pos        0U
#define CAN_TIME0_S_SEG2_Pos        8U
#define CAN_TIME0_S_SJW_Pos         16U
#define CAN_TIME0_S_PRESC_Pos       24U

#define CAN_TIME1_F_SEG1_Pos        0U
#define CAN_TIME1_F_SEG2_Pos        8U
#define CAN_TIME1_F_SJW_Pos         16U
#define CAN_TIME1_F_PRESC_Pos       24U

#define CAN_ERROR0_ALC_Msk          0x1FUL
#define CAN_ERROR0_KOER_Pos         5U
#define CAN_ERROR0_KOER_Msk         (0x7UL << CAN_ERROR0_KOER_Pos)
#define CAN_ERROR0_SSPOFF_Pos       8U
#define CAN_ERROR0_SSPOFF_Msk       (0x7FUL << CAN_ERROR0_SSPOFF_Pos)
#define CAN_ERROR0_TDCEN_Pos        15U
#define CAN_ERROR0_TDCEN_Msk        (1UL << CAN_ERROR0_TDCEN_Pos)
#define CAN_ERROR0_RECNT_Pos        16U
#define CAN_ERROR0_TECNT_Pos        24U

#define CAN_AC0_ACFADR_Msk          0x0FUL
#define CAN_AC0_SELMASK_Msk         (1UL << 5)
#define CAN_AC0_TIMEEN_Msk          (1UL << 8)
#define CAN_AC0_TIMEPOS_Msk         (1UL << 9)
#define CAN_AC0_ACF_EN_Pos          16U
#define CAN_AC0_ACF_EN_Msk          (0xFFFFUL << CAN_AC0_ACF_EN_Pos)

#define CAN_TRIG_VER_Msk            0xFFFFUL

/* ============================================================================
 * Public Types
 * ============================================================================ */
typedef enum {
    CAN_MODE_NORMAL = 0,
    CAN_MODE_LOOPBACK_INTERNAL,
    CAN_MODE_LOOPBACK_EXTERNAL,
    CAN_MODE_LISTEN_ONLY
} CAN_Mode_t;

typedef enum {
    CAN_STB_MODE_FIFO = 0,
    CAN_STB_MODE_PRIORITY
} CAN_StbMode_t;

typedef enum {
    CAN_OVERFLOW_OVERWRITE_OLDEST = 0,
    CAN_OVERFLOW_DROP_NEWEST
} CAN_OverflowMode_t;

typedef enum {
    CAN_FD_MODE_NON_ISO = 0,
    CAN_FD_MODE_ISO
} CAN_FdMode_t;

typedef enum {
    CAN_ERR_NONE = 0,
    CAN_ERR_BIT = 1,
    CAN_ERR_FORM = 2,
    CAN_ERR_STUFF = 3,
    CAN_ERR_ACK = 4,
    CAN_ERR_CRC = 5,
    CAN_ERR_OTHER = 6
} CAN_ErrorKind_t;

typedef struct {
    uint16_t prescaler; /* 1..256 */
    uint16_t seg1;      /* Total TQs before sample point (includes SyncSeg): 2..257 (slow), 2..33 (fast) */
    uint8_t  seg2;      /* PhaseSeg2 TQs: 1..128 (slow), 1..16 (fast) */
    uint8_t  sjw;       /* Synchronization jump width TQs: 1..128 (slow), 1..16 (fast) */
} CAN_BitTiming_t;

typedef struct {
    CAN_BitTiming_t    nominal;
    CAN_BitTiming_t    data;
    uint8_t            enable_fd;
    CAN_FdMode_t       fd_mode;
    CAN_Mode_t         mode;
    uint8_t            self_ack;           /* Used when mode == CAN_MODE_LOOPBACK_EXTERNAL */
    CAN_StbMode_t      stb_mode;
    CAN_OverflowMode_t overflow_mode;
    uint8_t            single_shot_ptb;
    uint8_t            single_shot_stb;
    uint8_t            store_error_frames;
    uint8_t            tdc_enable;
    uint8_t            tdc_ssp_offset;     /* 0..127 fast TQs */
    uint8_t            ewl;                /* 0..15 -> threshold = (ewl + 1) * 8; default 11 (96) */
    uint8_t            afwl;               /* 1..15; default 1 */
    uint8_t            accept_all;         /* Non-zero: enable filter 0 accept-all, disable 1..15 */
} CAN_Config_t;

typedef struct {
    uint32_t code;      /* 29-bit or 11-bit ID code */
    uint32_t mask;      /* 1 = don't care, 0 = must match */
    uint8_t  enable;    /* Non-zero to enable this filter slot */
    uint8_t  check_ide; /* Non-zero to match frame format (AMASK[30]=1) */
    uint8_t  is_ext;    /* When check_ide != 0: 0=standard only, 1=extended only (AMASK[29]) */
} CAN_FilterConfig_t;

typedef struct {
    uint32_t id;         /* 11-bit or 29-bit identifier */
    uint8_t  is_ext;     /* 0: Standard 11-bit, 1: Extended 29-bit */
    uint8_t  is_rtr;     /* 0: Data frame, 1: Remote frame */
    uint8_t  is_fd;      /* 0: Classic CAN 2.0, 1: CAN-FD */
    uint8_t  brs;        /* 0: Nominal bitrate, 1: Bit rate switch (FD data phase) */
    uint8_t  esi;        /* RX Error State Indicator */
    uint8_t  ttsen;      /* TX CiA 603 timestamp capture enable */
    uint8_t  dlc;        /* Raw DLC (0..15) */
    uint8_t  len;        /* Payload length in bytes (0..64) */
    uint8_t  koer;       /* RX Kind of Error when RBALL=1 */
    uint8_t  is_tx_echo; /* RX self-transmitted frame indicator in loopback */
    uint16_t cycle_time; /* RX TTCAN cycle time */
    uint64_t timestamp;  /* RX CiA 603 64-bit timestamp */
    uint8_t  data[64];
} CAN_Frame_t;

typedef struct {
    uint8_t         bus_off;
    uint8_t         error_passive;
    uint8_t         error_warning;
    uint8_t         tec;
    uint8_t         rec;
    uint8_t         alc;
    CAN_ErrorKind_t last_error;
} CAN_ErrorStatus_t;

/* ============================================================================
 * Public APIs
 * ============================================================================ */
uint16_t CAN_GetVersion(CAN_TypeDef *base);
uint8_t  CAN_DlcToLen(uint8_t dlc);
uint8_t  CAN_LenToDlc(uint8_t len);

int  CAN_CalcBitTiming(uint32_t can_clk_hz, uint32_t bitrate_bps,
                       uint16_t sample_point_permille, uint8_t is_data_phase,
                       CAN_BitTiming_t *out);
void CAN_SetReset(CAN_TypeDef *base, uint8_t reset);
int  CAN_ConfigBitTiming(CAN_TypeDef *base, const CAN_BitTiming_t *nominal,
                         const CAN_BitTiming_t *data);
int  CAN_ConfigTDC(CAN_TypeDef *base, uint8_t enable, uint8_t ssp_offset);
int  CAN_Init(CAN_TypeDef *base, const CAN_Config_t *cfg);
int  CAN_SetMode(CAN_TypeDef *base, CAN_Mode_t mode, uint8_t self_ack);
void CAN_SetStandby(CAN_TypeDef *base, uint8_t enable);
void CAN_ConfigDma(CAN_TypeDef *base, uint8_t rx_dma_en, uint8_t tx_dma_en);
void CAN_ConfigTimestamp(CAN_TypeDef *base, uint8_t enable, uint8_t at_eof);

int  CAN_ConfigFilter(CAN_TypeDef *base, uint8_t index, const CAN_FilterConfig_t *filter);
int  CAN_EnableFilter(CAN_TypeDef *base, uint8_t index, uint8_t enable);
int  CAN_SetFilterAcceptAll(CAN_TypeDef *base, uint8_t index);

int  CAN_SendPTB(CAN_TypeDef *base, const CAN_Frame_t *frame);
int  CAN_PushSTB(CAN_TypeDef *base, const CAN_Frame_t *frame);
void CAN_StartSTB(CAN_TypeDef *base, uint8_t send_all);
void CAN_AbortPTB(CAN_TypeDef *base);
void CAN_AbortSTB(CAN_TypeDef *base);
int  CAN_Receive(CAN_TypeDef *base, CAN_Frame_t *frame);

uint8_t  CAN_GetRxStatus(CAN_TypeDef *base);
uint8_t  CAN_GetTxSecondaryStatus(CAN_TypeDef *base);
uint64_t CAN_GetTxTimestamp(CAN_TypeDef *base);

void     CAN_EnableInt(CAN_TypeDef *base, uint32_t ie_mask);
void     CAN_DisableInt(CAN_TypeDef *base, uint32_t ie_mask);
uint32_t CAN_GetIntFlags(CAN_TypeDef *base);
void     CAN_ClearIntFlags(CAN_TypeDef *base, uint32_t if_mask);

void CAN_GetErrorStatus(CAN_TypeDef *base, CAN_ErrorStatus_t *status);
void CAN_RecoverBusOff(CAN_TypeDef *base);

int CAN_TransmitRawSlot(CAN_TypeDef *base, const uint32_t words[18]);
int CAN_ReceiveRawSlot(CAN_TypeDef *base, uint32_t words[20]);

#endif /* INGCHIPS_FAMILY_26 */

#ifdef __cplusplus
}
#endif

#endif /* PERIPHERAL_CAN_H */
