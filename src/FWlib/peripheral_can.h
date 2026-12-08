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

/**
 * @brief Get CAN controller IP version
 *
 * @param[in] base              CAN controller base address (`APB2_CAN0` or `APB2_CAN1`)
 * @return                      16-bit version value (`TRIG.VER`), or 0 if `base` is NULL
 */
uint16_t CAN_GetVersion(CAN_TypeDef *base);

/**
 * @brief Convert CAN / CAN-FD DLC code to payload length in bytes
 *
 * @param[in] dlc               Raw DLC value (0..15; values > 15 are clamped to 15)
 * @return                      Payload length in bytes (0..8, 12, 16, 20, 24, 32, 48, 64)
 */
uint8_t  CAN_DlcToLen(uint8_t dlc);

/**
 * @brief Convert payload length in bytes to smallest fitting CAN / CAN-FD DLC
 *
 * @param[in] len               Payload length in bytes (0..64)
 * @return                      Encoded DLC value (0..15; values > 64 return 15)
 */
uint8_t  CAN_LenToDlc(uint8_t len);

/**
 * @brief Calculate bit-timing parameters for nominal or CAN-FD data phase
 *
 * Searches prescaler (1..256) and segment lengths targeting the requested bitrate
 * and sample point (`seg1` 2..257, `seg2` 2..128 for nominal; `seg1` 2..33, `seg2`
 * 2..16 for data phase).
 *
 * @param[in]  can_clk_hz               CAN protocol clock frequency in Hz
 * @param[in]  bitrate_bps              Target bitrate in bps
 * @param[in]  sample_point_permille    Target sample point in permille (500..950; out-of-range defaults to 800)
 * @param[in]  is_data_phase            0: nominal (slow) phase, non-zero: CAN-FD data (fast) phase
 * @param[out] out                      Calculated bit-timing parameters
 * @return                              0 on success, -1 on invalid parameters or if no timing fits
 */
int  CAN_CalcBitTiming(uint32_t can_clk_hz, uint32_t bitrate_bps,
                       uint16_t sample_point_permille, uint8_t is_data_phase,
                       CAN_BitTiming_t *out);

/**
 * @brief Enter or exit controller software reset (`CTRL0.RESET`)
 *
 * Controller must be in reset before modifying bit timing (`CAN_ConfigBitTiming`)
 * or acceptance filters (`CAN_ConfigFilter` / `CAN_EnableFilter`).
 *
 * @param[in] base              CAN controller base address
 * @param[in] reset             Non-zero to enter reset, 0 to release reset
 */
void CAN_SetReset(CAN_TypeDef *base, uint8_t reset);

/**
 * @brief Configure nominal and optional CAN-FD data phase bit timing registers
 *
 * @note Controller must be in reset (`CTRL0.RESET == 1`) before calling.
 *
 * @param[in] base              CAN controller base address
 * @param[in] nominal           Nominal bit timing (`TIME0`; presc 1..256, seg1 2..257, seg2/sjw 1..128)
 * @param[in] data              Optional CAN-FD data bit timing (`TIME1`; presc 1..256, seg1 2..33, seg2/sjw 1..16), or NULL to skip
 * @return                      0 on success, -1 if `base`/`nominal` is NULL, controller is not in reset, or timing values are out of range
 */
int  CAN_ConfigBitTiming(CAN_TypeDef *base, const CAN_BitTiming_t *nominal,
                         const CAN_BitTiming_t *data);

/**
 * @brief Configure CAN-FD Transmitter Delay Compensation (TDC)
 *
 * @param[in] base              CAN controller base address
 * @param[in] enable            Non-zero to enable TDC (`ERROR0.TDCEN`), 0 to disable
 * @param[in] ssp_offset        Secondary sample point offset (0..127)
 * @return                      0 on success, -1 if `base` is NULL or `ssp_offset > 127`
 */
int  CAN_ConfigTDC(CAN_TypeDef *base, uint8_t enable, uint8_t ssp_offset);

/**
 * @brief Initialize CAN controller with full timing, buffer, filter, and mode settings
 *
 * Enters reset, programs bit timing, TDC, `CTRL0` buffer/FD options, `CTRL1` EWL/AFWL
 * (preserving existing interrupt enables), optional filter 0 accept-all, releases
 * reset, applies the requested operating mode, and clears pending interrupt flags.
 *
 * @param[in] base              CAN controller base address
 * @param[in] cfg               Initialization configuration structure
 * @return                      0 on success, -1 on invalid arguments or configuration failure
 */
int  CAN_Init(CAN_TypeDef *base, const CAN_Config_t *cfg);

/**
 * @brief Set CAN controller operating mode
 *
 * @param[in] base              CAN controller base address
 * @param[in] mode              Target operating mode (`CAN_MODE_NORMAL`, loopback, or listen-only)
 * @param[in] self_ack          Non-zero to enable self-ACK (`CTRL0.SACK`) in `CAN_MODE_LOOPBACK_EXTERNAL`
 * @return                      0 on success, -1 if `base` is NULL or `mode` is invalid
 */
int  CAN_SetMode(CAN_TypeDef *base, CAN_Mode_t mode, uint8_t self_ack);

/**
 * @brief Control external transceiver standby signal output (`CTRL0.STBY`)
 *
 * @param[in] base              CAN controller base address
 * @param[in] enable            Non-zero to assert standby, 0 for normal active state
 */
void CAN_SetStandby(CAN_TypeDef *base, uint8_t enable);

/**
 * @brief Enable or disable CAN RBUF/TBUF DMA handshake requests
 *
 * @param[in] base              CAN controller base address
 * @param[in] rx_dma_en         Non-zero to enable RX buffer DMA (`CTRL0.RBUF_DMA_ENA`)
 * @param[in] tx_dma_en         Non-zero to enable TX buffer DMA (`CTRL0.TBUF_DMA_ENA`)
 */
void CAN_ConfigDma(CAN_TypeDef *base, uint8_t rx_dma_en, uint8_t tx_dma_en);

/**
 * @brief Configure CiA 603 timestamp capture
 *
 * @param[in] base              CAN controller base address
 * @param[in] enable            Non-zero to enable timestamping (`AC0.TIMEEN`)
 * @param[in] at_eof            Capture point (`AC0.TIMEPOS`): 0 = SOF, non-zero = EOF
 */
void CAN_ConfigTimestamp(CAN_TypeDef *base, uint8_t enable, uint8_t at_eof);

/**
 * @brief Configure an acceptance filter slot
 *
 * @note Controller must be in reset (`CTRL0.RESET == 1`) before calling.
 *
 * @param[in] base              CAN controller base address
 * @param[in] index             Filter slot index (0..15)
 * @param[in] filter            Filter code, mask (`1` = don't care, `0` = must match), IDE check, and enable flag
 * @return                      0 on success, -1 on invalid arguments, `index >= 16`, or not in reset
 */
int  CAN_ConfigFilter(CAN_TypeDef *base, uint8_t index, const CAN_FilterConfig_t *filter);

/**
 * @brief Enable or disable an acceptance filter slot
 *
 * @note Controller must be in reset (`CTRL0.RESET == 1`) before calling.
 *
 * @param[in] base              CAN controller base address
 * @param[in] index             Filter slot index (0..15)
 * @param[in] enable            Non-zero to enable, 0 to disable
 * @return                      0 on success, -1 if `base` is NULL, `index >= 16`, or not in reset
 */
int  CAN_EnableFilter(CAN_TypeDef *base, uint8_t index, uint8_t enable);

/**
 * @brief Configure an acceptance filter slot to accept all standard and extended frames
 *
 * @note Controller must be in reset (`CTRL0.RESET == 1`) before calling.
 *
 * @param[in] base              CAN controller base address
 * @param[in] index             Filter slot index (0..15)
 * @return                      0 on success, -1 if `base` is NULL, `index >= 16`, or not in reset
 */
int  CAN_SetFilterAcceptAll(CAN_TypeDef *base, uint8_t index);

/**
 * @brief Load a frame into the Primary Transmit Buffer (PTB) and start transmission
 *
 * @param[in] base              CAN controller base address
 * @param[in] frame             Frame descriptor and payload to transmit
 * @return                      0 on success, -1 if `base`/`frame` is NULL, 1 if in reset or PTB busy (`TPE == 1`)
 */
int  CAN_SendPTB(CAN_TypeDef *base, const CAN_Frame_t *frame);

/**
 * @brief Push a frame into the Secondary Transmit Buffer (STB) FIFO/priority queue
 *
 * Does not trigger transmission automatically; call `CAN_StartSTB()` afterward.
 *
 * @param[in] base              CAN controller base address
 * @param[in] frame             Frame descriptor and payload to enqueue
 * @return                      0 on success, -1 if `base`/`frame` is NULL, 1 if in reset or STB full (`TSFF == 1`)
 */
int  CAN_PushSTB(CAN_TypeDef *base, const CAN_Frame_t *frame);

/**
 * @brief Trigger transmission of queued Secondary Transmit Buffer (STB) frame(s)
 *
 * @param[in] base              CAN controller base address
 * @param[in] send_all          Non-zero to send all queued STB frames (`TSALL`), 0 to send one (`TSONE`)
 */
void CAN_StartSTB(CAN_TypeDef *base, uint8_t send_all);

/**
 * @brief Abort pending Primary Transmit Buffer (PTB) transmission (`CTRL0.TPA`)
 *
 * @param[in] base              CAN controller base address
 */
void CAN_AbortPTB(CAN_TypeDef *base);

/**
 * @brief Abort pending Secondary Transmit Buffer (STB) transmission(s) (`CTRL0.TSA`)
 *
 * @param[in] base              CAN controller base address
 */
void CAN_AbortSTB(CAN_TypeDef *base);

/**
 * @brief Read the oldest frame from the Receive Buffer (RB) and release the slot
 *
 * @param[in]  base             CAN controller base address
 * @param[out] frame            Destination frame structure (ID, flags, DLC/len, KOER, timestamp, payload)
 * @return                      0 if a frame was read, -1 if `base`/`frame` is NULL, 1 if RB is empty (`RSTAT == 0`)
 */
int  CAN_Receive(CAN_TypeDef *base, CAN_Frame_t *frame);

/**
 * @brief Get Receive Buffer status (`CTRL0.RSTAT`)
 *
 * @param[in] base              CAN controller base address
 * @return                      0: empty, 1: below `AFWL`, 2: `>= AFWL` (not full), 3: full; 0 if `base` is NULL
 */
uint8_t  CAN_GetRxStatus(CAN_TypeDef *base);

/**
 * @brief Get Secondary Transmit Buffer fill status (`CTRL0.TSSTAT`)
 *
 * @param[in] base              CAN controller base address
 * @return                      0: empty, 1: `<=` half full, 2: `>` half full, 3: full; 0 if `base` is NULL
 */
uint8_t  CAN_GetTxSecondaryStatus(CAN_TypeDef *base);

/**
 * @brief Get 64-bit CiA 603 transmission timestamp (`TTS[1]:TTS[0]`)
 *
 * @param[in] base              CAN controller base address
 * @return                      64-bit transmission timestamp, or 0 if `base` is NULL
 */
uint64_t CAN_GetTxTimestamp(CAN_TypeDef *base);

/**
 * @brief Enable CAN controller interrupt sources (`CTRL1`)
 *
 * @param[in] base              CAN controller base address
 * @param[in] ie_mask           Bitmask of interrupt enables (`CAN_CTRL1_*IE_Msk` / `CAN_INT_IE_ALL`)
 */
void     CAN_EnableInt(CAN_TypeDef *base, uint32_t ie_mask);

/**
 * @brief Disable CAN controller interrupt sources (`CTRL1`)
 *
 * @param[in] base              CAN controller base address
 * @param[in] ie_mask           Bitmask of interrupt enables (`CAN_CTRL1_*IE_Msk` / `CAN_INT_IE_ALL`)
 */
void     CAN_DisableInt(CAN_TypeDef *base, uint32_t ie_mask);

/**
 * @brief Read active CAN controller interrupt flags (`CTRL1`)
 *
 * @param[in] base              CAN controller base address
 * @return                      Bitmask of pending interrupt flags (`CAN_INT_FLAG_ALL`), or 0 if `base` is NULL
 */
uint32_t CAN_GetIntFlags(CAN_TypeDef *base);

/**
 * @brief Clear write-1-to-clear CAN interrupt flags (`CTRL1`)
 *
 * @param[in] base              CAN controller base address
 * @param[in] if_mask           Bitmask of interrupt flags to clear (`CAN_CTRL1_*IF_Msk` / `CAN_INT_FLAG_ALL`)
 */
void     CAN_ClearIntFlags(CAN_TypeDef *base, uint32_t if_mask);

/**
 * @brief Read controller error counters, Bus-Off/Passive/Warning state, ALC, and KOER
 *
 * @param[in]  base             CAN controller base address
 * @param[out] status           Destination error status structure
 */
void CAN_GetErrorStatus(CAN_TypeDef *base, CAN_ErrorStatus_t *status);

/**
 * @brief Initiate recovery from Bus-Off by clearing `CTRL0.BUSOFF`
 *
 * @param[in] base              CAN controller base address
 */
void CAN_RecoverBusOff(CAN_TypeDef *base);

/**
 * @brief Write raw 18-word TX buffer slot directly into PTB and start transmission
 *
 * @param[in] base              CAN controller base address
 * @param[in] words             18-word buffer mapped to `TBUF[0..17]`
 * @return                      0 on success, -1 if `base`/`words` is NULL, 1 if in reset or TX pending/active
 */
int CAN_TransmitRawSlot(CAN_TypeDef *base, const uint32_t words[18]);

/**
 * @brief Read raw 18-word RX buffer slot plus 2-word timestamp and release RB slot
 *
 * @param[in]  base             CAN controller base address
 * @param[out] words            20-word destination (`words[0..17]` = `RBUF[0..17]`, `words[18..19]` = `RTS[0..1]`)
 * @return                      0 on success, -1 if `base`/`words` is NULL, 1 if RB is empty
 */
int CAN_ReceiveRawSlot(CAN_TypeDef *base, uint32_t words[20]);

#endif /* INGCHIPS_FAMILY_26 */

#ifdef __cplusplus
}
#endif

#endif /* PERIPHERAL_CAN_H */
