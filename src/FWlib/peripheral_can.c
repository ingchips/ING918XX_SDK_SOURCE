#include "peripheral_can.h"

#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)

static const uint8_t can_dlc_to_len_tab[16] = {
    0u, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 12u, 16u, 20u, 24u, 32u, 48u, 64u
};

uint16_t CAN_GetVersion(CAN_TypeDef *base)
{
    if (!base) return 0u;
    return (uint16_t)(base->TRIG & CAN_TRIG_VER_Msk);
}

uint8_t CAN_DlcToLen(uint8_t dlc)
{
    if (dlc > 15u) dlc = 15u;
    return can_dlc_to_len_tab[dlc];
}

uint8_t CAN_LenToDlc(uint8_t len)
{
    uint8_t i;
    if (len <= 8u) return len;
    for (i = 9u; i < 16u; i++) {
        if (len <= can_dlc_to_len_tab[i]) return i;
    }
    return 15u;
}

int CAN_CalcBitTiming(uint32_t can_clk_hz, uint32_t bitrate_bps,
                      uint16_t sample_point_permille, uint8_t is_data_phase,
                      CAN_BitTiming_t *out)
{
    uint32_t max_seg1 = is_data_phase ? 33u : 257u;
    uint32_t max_seg2 = is_data_phase ? 16u : 128u;
    uint32_t max_sjw  = is_data_phase ? 16u : 128u;
    uint32_t best_rate_err = 0xFFFFFFFFUL;
    uint32_t best_sp_err   = 0xFFFFFFFFUL;
    uint32_t best_tq       = 0u;
    uint32_t presc;
    int found = 0;

    if (!out || can_clk_hz == 0u || bitrate_bps == 0u) return -1;
    if (sample_point_permille < 500u || sample_point_permille > 950u) {
        sample_point_permille = 800u;
    }

    for (presc = 1u; presc <= 256u; presc++) {
        uint32_t tq_clk = can_clk_hz / presc;
        uint32_t total_tq;
        uint32_t seg1;
        uint32_t seg2;
        uint32_t actual_rate;
        uint32_t rate_err;
        uint32_t sp;
        uint32_t sp_err;

        if (tq_clk < bitrate_bps * 4u) break;
        total_tq = (tq_clk + (bitrate_bps / 2u)) / bitrate_bps;
        if (total_tq < 4u || total_tq > (max_seg1 + max_seg2)) continue;

        seg1 = (total_tq * sample_point_permille + 500u) / 1000u;
        if (seg1 < 2u) seg1 = 2u;
        if (seg1 > max_seg1) seg1 = max_seg1;
        if (total_tq <= seg1) continue;
        seg2 = total_tq - seg1;
        if (seg2 < 2u) {
            seg2 = 2u;
            if (total_tq <= seg2) continue;
            seg1 = total_tq - seg2;
        }
        if (seg1 > max_seg1 || seg2 > max_seg2) continue;

        actual_rate = can_clk_hz / (presc * total_tq);
        rate_err = (actual_rate >= bitrate_bps) ? (actual_rate - bitrate_bps)
                                                : (bitrate_bps - actual_rate);
        sp = (seg1 * 1000u) / total_tq;
        sp_err = (sp >= sample_point_permille) ? (sp - sample_point_permille)
                                               : (sample_point_permille - sp);

        /* Prefer minimum bitrate error, then >=8 TQs, then closest sample point */
        if (!found ||
            (rate_err < best_rate_err) ||
            (rate_err == best_rate_err && ((best_tq < 8u && total_tq >= 8u) ||
             ((total_tq >= 8u) == (best_tq >= 8u) &&
              (sp_err < best_sp_err || (sp_err == best_sp_err && total_tq > best_tq)))))) {
            uint32_t sjw = (seg2 > 1u) ? (seg2 - 1u) : 1u;
            if (sjw > max_sjw) sjw = max_sjw;
            if (sjw > 4u) sjw = 4u;
            if (sjw == 0u) sjw = 1u;

            best_rate_err  = rate_err;
            best_sp_err    = sp_err;
            best_tq        = total_tq;
            out->prescaler = (uint16_t)presc;
            out->seg1      = (uint16_t)seg1;
            out->seg2      = (uint8_t)seg2;
            out->sjw       = (uint8_t)sjw;
            found          = 1;
            if (rate_err == 0u && sp_err == 0u && total_tq >= 10u) break;
        }
    }

    return found ? 0 : -1;
}

void CAN_SetReset(CAN_TypeDef *base, uint8_t reset)
{
    uint32_t ctrl;
    uint32_t guard = 100000UL;
    if (!base) return;
    ctrl = base->CTRL0 & CAN_CTRL0_STABLE_MASK;
    base->CTRL0 = reset ? (ctrl | CAN_CTRL0_RESET_Msk) : (ctrl & ~CAN_CTRL0_RESET_Msk);
    while (guard-- > 0u) {
        if (((base->CTRL0 & CAN_CTRL0_RESET_Msk) != 0u) == (reset != 0u)) break;
    }
}

int CAN_ConfigBitTiming(CAN_TypeDef *base, const CAN_BitTiming_t *nominal,
                        const CAN_BitTiming_t *data)
{
    if (!base || !(base->CTRL0 & CAN_CTRL0_RESET_Msk) || !nominal) return -1;

    if (nominal->prescaler < 1u || nominal->prescaler > 256u ||
        nominal->seg1 < 2u || nominal->seg1 > 257u ||
        nominal->seg2 < 1u || nominal->seg2 > 128u ||
        nominal->sjw < 1u || nominal->sjw > 128u) {
        return -1;
    }

    base->TIME0 = ((uint32_t)(nominal->seg1 - 2u) << CAN_TIME0_S_SEG1_Pos) |
                  ((uint32_t)(nominal->seg2 - 1u) << CAN_TIME0_S_SEG2_Pos) |
                  ((uint32_t)(nominal->sjw - 1u)  << CAN_TIME0_S_SJW_Pos) |
                  ((uint32_t)(nominal->prescaler - 1u) << CAN_TIME0_S_PRESC_Pos);

    if (data) {
        if (data->prescaler < 1u || data->prescaler > 256u ||
            data->seg1 < 2u || data->seg1 > 33u ||
            data->seg2 < 1u || data->seg2 > 16u ||
            data->sjw < 1u || data->sjw > 16u) {
            return -1;
        }
        base->TIME1 = ((uint32_t)(data->seg1 - 2u) << CAN_TIME1_F_SEG1_Pos) |
                      ((uint32_t)(data->seg2 - 1u) << CAN_TIME1_F_SEG2_Pos) |
                      ((uint32_t)(data->sjw - 1u)  << CAN_TIME1_F_SJW_Pos) |
                      ((uint32_t)(data->prescaler - 1u) << CAN_TIME1_F_PRESC_Pos);
    }

    return 0;
}

int CAN_ConfigTDC(CAN_TypeDef *base, uint8_t enable, uint8_t ssp_offset)
{
    uint32_t err;
    if (!base || ssp_offset > 127u) return -1;
    err = base->ERROR0 & ~(CAN_ERROR0_TDCEN_Msk | CAN_ERROR0_SSPOFF_Msk);
    if (enable) {
        err |= CAN_ERROR0_TDCEN_Msk | ((uint32_t)ssp_offset << CAN_ERROR0_SSPOFF_Pos);
    }
    base->ERROR0 = err;
    return 0;
}

int CAN_SetMode(CAN_TypeDef *base, CAN_Mode_t mode, uint8_t self_ack)
{
    uint32_t ctrl;
    if (!base) return -1;
    ctrl = base->CTRL0 & CAN_CTRL0_STABLE_MASK;
    ctrl &= ~(CAN_CTRL0_LBMI_Msk | CAN_CTRL0_LBME_Msk | CAN_CTRL0_LOM_Msk | CAN_CTRL0_SACK_Msk);

    switch (mode) {
        case CAN_MODE_NORMAL:
            break;
        case CAN_MODE_LOOPBACK_INTERNAL:
            ctrl |= CAN_CTRL0_LBMI_Msk;
            break;
        case CAN_MODE_LOOPBACK_EXTERNAL:
            ctrl |= CAN_CTRL0_LBME_Msk;
            if (self_ack) ctrl |= CAN_CTRL0_SACK_Msk;
            break;
        case CAN_MODE_LISTEN_ONLY:
            ctrl |= CAN_CTRL0_LOM_Msk;
            break;
        default:
            return -1;
    }

    base->CTRL0 = ctrl;
    return 0;
}

int CAN_Init(CAN_TypeDef *base, const CAN_Config_t *cfg)
{
    uint32_t ctrl0;
    uint32_t ctrl1;
    uint8_t i;

    if (!base || !cfg) return -1;

    CAN_SetReset(base, 1u);

    if (CAN_ConfigBitTiming(base, &cfg->nominal, cfg->enable_fd ? &cfg->data : NULL) != 0) {
        return -1;
    }

    if (CAN_ConfigTDC(base, cfg->tdc_enable, cfg->tdc_ssp_offset) != 0) {
        return -1;
    }

    ctrl0 = base->CTRL0 & CAN_CTRL0_STABLE_MASK;
    ctrl0 &= ~(CAN_CTRL0_TSSS_Msk | CAN_CTRL0_TPSS_Msk | CAN_CTRL0_TSMODE_Msk |
               CAN_CTRL0_FD_ISO_Msk | CAN_CTRL0_RBALL_Msk | CAN_CTRL0_ROM_Msk |
               CAN_CTRL0_LBMI_Msk | CAN_CTRL0_LBME_Msk | CAN_CTRL0_LOM_Msk |
               CAN_CTRL0_SACK_Msk | CAN_CTRL0_STBY_Msk);

    if (cfg->single_shot_stb) ctrl0 |= CAN_CTRL0_TSSS_Msk;
    if (cfg->single_shot_ptb) ctrl0 |= CAN_CTRL0_TPSS_Msk;
    if (cfg->stb_mode == CAN_STB_MODE_PRIORITY) ctrl0 |= CAN_CTRL0_TSMODE_Msk;
    if (cfg->fd_mode == CAN_FD_MODE_ISO) ctrl0 |= CAN_CTRL0_FD_ISO_Msk;
    if (cfg->store_error_frames) ctrl0 |= CAN_CTRL0_RBALL_Msk;
    if (cfg->overflow_mode == CAN_OVERFLOW_DROP_NEWEST) ctrl0 |= CAN_CTRL0_ROM_Msk;

    base->CTRL0 = ctrl0 | CAN_CTRL0_RESET_Msk;

    /* Configure EWL and AFWL while preserving IE and NOT touching W1C flags */
    ctrl1 = base->CTRL1 & CAN_CTRL1_RW_MASK;
    ctrl1 &= ~(CAN_CTRL1_EWL_Msk | CAN_CTRL1_AFWL_Msk);
    ctrl1 |= ((uint32_t)(cfg->ewl & 0x0Fu) << CAN_CTRL1_EWL_Pos);
    ctrl1 |= ((uint32_t)((cfg->afwl ? cfg->afwl : 1u) & 0x0Fu) << CAN_CTRL1_AFWL_Pos);
    base->CTRL1 = ctrl1;

    if (cfg->accept_all) {
        if (CAN_SetFilterAcceptAll(base, 0u) != 0) return -1;
        for (i = 1u; i < 16u; i++) {
            (void)CAN_EnableFilter(base, i, 0u);
        }
    }

    CAN_SetReset(base, 0u);
    if (CAN_SetMode(base, cfg->mode, cfg->self_ack) != 0) return -1;
    CAN_ClearIntFlags(base, CAN_INT_FLAG_ALL);
    return 0;
}

void CAN_SetStandby(CAN_TypeDef *base, uint8_t enable)
{
    uint32_t ctrl;
    if (!base) return;
    ctrl = base->CTRL0 & CAN_CTRL0_STABLE_MASK;
    base->CTRL0 = enable ? (ctrl | CAN_CTRL0_STBY_Msk) : (ctrl & ~CAN_CTRL0_STBY_Msk);
}

void CAN_ConfigDma(CAN_TypeDef *base, uint8_t rx_dma_en, uint8_t tx_dma_en)
{
    uint32_t ctrl;
    if (!base) return;
    ctrl = base->CTRL0 & CAN_CTRL0_STABLE_MASK;
    ctrl &= ~(CAN_CTRL0_RBUF_DMA_ENA_Msk | CAN_CTRL0_TBUF_DMA_ENA_Msk);
    if (rx_dma_en) ctrl |= CAN_CTRL0_RBUF_DMA_ENA_Msk;
    if (tx_dma_en) ctrl |= CAN_CTRL0_TBUF_DMA_ENA_Msk;
    base->CTRL0 = ctrl;
}

void CAN_ConfigTimestamp(CAN_TypeDef *base, uint8_t enable, uint8_t at_eof)
{
    uint32_t ac0;
    if (!base) return;
    ac0 = base->AC0 & ~(CAN_AC0_TIMEEN_Msk | CAN_AC0_TIMEPOS_Msk);
    if (at_eof) ac0 |= CAN_AC0_TIMEPOS_Msk;
    if (enable) ac0 |= CAN_AC0_TIMEEN_Msk;
    base->AC0 = ac0;
}

int CAN_ConfigFilter(CAN_TypeDef *base, uint8_t index, const CAN_FilterConfig_t *filter)
{
    uint32_t ac0;
    uint32_t mask_word;
    if (!base || !filter || index >= 16u || !(base->CTRL0 & CAN_CTRL0_RESET_Msk)) return -1;

    ac0 = base->AC0 & ~(CAN_AC0_ACFADR_Msk | CAN_AC0_SELMASK_Msk);
    base->AC0 = ac0 | (uint32_t)index;
    base->ACODE = filter->code & 0x1FFFFFFFUL;

    mask_word = filter->mask & 0x1FFFFFFFUL;
    if (filter->check_ide) {
        mask_word |= (1UL << 30); /* AIDEE = 1 */
        if (filter->is_ext) mask_word |= (1UL << 29); /* AIDE = 1 */
    }
    base->AC0 = ac0 | (uint32_t)index | CAN_AC0_SELMASK_Msk;
    base->ACODE = mask_word;

    if (filter->enable) ac0 |= (1UL << (CAN_AC0_ACF_EN_Pos + index));
    else ac0 &= ~(1UL << (CAN_AC0_ACF_EN_Pos + index));
    base->AC0 = ac0;

    return 0;
}

int CAN_EnableFilter(CAN_TypeDef *base, uint8_t index, uint8_t enable)
{
    uint32_t ac0;
    if (!base || index >= 16u || !(base->CTRL0 & CAN_CTRL0_RESET_Msk)) return -1;
    ac0 = base->AC0;
    if (enable) ac0 |= (1UL << (CAN_AC0_ACF_EN_Pos + index));
    else ac0 &= ~(1UL << (CAN_AC0_ACF_EN_Pos + index));
    base->AC0 = ac0;
    return 0;
}

int CAN_SetFilterAcceptAll(CAN_TypeDef *base, uint8_t index)
{
    CAN_FilterConfig_t cfg;
    cfg.code      = 0x00000000UL;
    cfg.mask      = 0x1FFFFFFFUL;
    cfg.enable    = 1u;
    cfg.check_ide = 0u;
    cfg.is_ext    = 0u;
    return CAN_ConfigFilter(base, index, &cfg);
}

static uint8_t can_pack_tx_slot(CAN_TypeDef *base, const CAN_Frame_t *frame)
{
    uint8_t dlc = frame->dlc;
    uint8_t len = frame->len;
    uint8_t words;
    uint8_t i;
    uint32_t id_word;
    uint32_t ctrl_word;

    if (len > 0u && dlc == 0u) dlc = CAN_LenToDlc(len);
    if (dlc > 15u) dlc = 15u;
    if (len == 0u && !frame->is_rtr) len = CAN_DlcToLen(dlc);
    if (len > 64u) len = 64u;

    id_word = frame->is_ext ? (frame->id & 0x1FFFFFFFUL) : (frame->id & 0x7FFUL);
    if (frame->ttsen) id_word |= (1UL << 31);

    ctrl_word = (uint32_t)(dlc & 0x0Fu)
              | (frame->brs    ? (1UL << 4) : 0UL)
              | (frame->is_fd  ? (1UL << 5) : 0UL)
              | (frame->is_rtr ? (1UL << 6) : 0UL)
              | (frame->is_ext ? (1UL << 7) : 0UL);

    base->TBUF[0] = id_word;
    base->TBUF[1] = ctrl_word;

    words = (uint8_t)((len + 3u) >> 2);
    for (i = 0u; i < words; i++) {
        uint32_t w = 0u;
        uint8_t b;
        for (b = 0u; b < 4u; b++) {
            uint8_t idx = (uint8_t)(i * 4u + b);
            if (idx < len) w |= ((uint32_t)frame->data[idx]) << (b * 8u);
        }
        base->TBUF[2u + i] = w;
    }

    return 0u;
}

int CAN_SendPTB(CAN_TypeDef *base, const CAN_Frame_t *frame)
{
    uint32_t ctrl;
    if (!base || !frame) return -1;
    ctrl = base->CTRL0;
    if (ctrl & (CAN_CTRL0_RESET_Msk | CAN_CTRL0_TPE_Msk)) return 1;

    ctrl = (ctrl & CAN_CTRL0_STABLE_MASK) & ~CAN_CTRL0_TBSEL_Msk;
    base->CTRL0 = ctrl;
    (void)can_pack_tx_slot(base, frame);
    base->CTRL0 = ctrl | CAN_CTRL0_TPE_Msk;
    return 0;
}

int CAN_PushSTB(CAN_TypeDef *base, const CAN_Frame_t *frame)
{
    uint32_t ctrl;
    if (!base || !frame) return -1;
    if (base->CTRL0 & CAN_CTRL0_RESET_Msk) return 1;
    if (base->CTRL1 & CAN_CTRL1_TSFF_Msk) return 1;

    ctrl = (base->CTRL0 & CAN_CTRL0_STABLE_MASK) | CAN_CTRL0_TBSEL_Msk;
    base->CTRL0 = ctrl;
    (void)can_pack_tx_slot(base, frame);
    base->CTRL0 = ctrl | CAN_CTRL0_TSNEXT_Msk;
    return 0;
}

void CAN_StartSTB(CAN_TypeDef *base, uint8_t send_all)
{
    uint32_t ctrl;
    if (!base) return;
    ctrl = base->CTRL0 & CAN_CTRL0_STABLE_MASK;
    base->CTRL0 = ctrl | (send_all ? CAN_CTRL0_TSALL_Msk : CAN_CTRL0_TSONE_Msk);
}

void CAN_AbortPTB(CAN_TypeDef *base)
{
    uint32_t ctrl;
    if (!base) return;
    ctrl = base->CTRL0 & CAN_CTRL0_STABLE_MASK;
    base->CTRL0 = ctrl | CAN_CTRL0_TPA_Msk;
}

void CAN_AbortSTB(CAN_TypeDef *base)
{
    uint32_t ctrl;
    if (!base) return;
    ctrl = base->CTRL0 & CAN_CTRL0_STABLE_MASK;
    base->CTRL0 = ctrl | CAN_CTRL0_TSA_Msk;
}

int CAN_Receive(CAN_TypeDef *base, CAN_Frame_t *frame)
{
    uint32_t ctrl;
    uint32_t w0;
    uint32_t w1;
    uint8_t words;
    uint8_t i;

    if (!base || !frame) return -1;
    ctrl = base->CTRL0;
    if ((ctrl & CAN_CTRL0_RSTAT_Msk) == 0u) return 1;

    w0 = base->RBUF[0];
    w1 = base->RBUF[1];

    frame->is_ext     = (uint8_t)((w1 >> 7) & 1u);
    frame->is_rtr     = (uint8_t)((w1 >> 6) & 1u);
    frame->is_fd      = (uint8_t)((w1 >> 5) & 1u);
    frame->brs        = (uint8_t)((w1 >> 4) & 1u);
    frame->dlc        = (uint8_t)(w1 & 0x0Fu);
    frame->len        = frame->is_rtr ? 0u : CAN_DlcToLen(frame->dlc);
    frame->esi        = (uint8_t)((w0 >> 31) & 1u);
    frame->id         = frame->is_ext ? (w0 & 0x1FFFFFFFUL) : (w0 & 0x7FFUL);
    frame->is_tx_echo = (uint8_t)((w1 >> 12) & 1u);
    frame->koer       = (uint8_t)((w1 >> 13) & 0x07u);
    frame->cycle_time = (uint16_t)(w1 >> 16);
    frame->ttsen      = 0u;

    words = (uint8_t)((frame->len + 3u) >> 2);
    for (i = 0u; i < words; i++) {
        uint32_t w = base->RBUF[2u + i];
        uint8_t b;
        for (b = 0u; b < 4u; b++) {
            uint8_t idx = (uint8_t)(i * 4u + b);
            if (idx < frame->len) frame->data[idx] = (uint8_t)(w >> (b * 8u));
        }
    }

    frame->timestamp = ((uint64_t)base->RTS[1] << 32) | (uint64_t)base->RTS[0];

    {
        uint32_t guard = 10000UL;
        base->CTRL0 = (ctrl & CAN_CTRL0_STABLE_MASK) | CAN_CTRL0_RREL_Msk;
        while (guard-- > 0u && (base->CTRL0 & CAN_CTRL0_RREL_Msk)) {}
    }
    return 0;
}

uint8_t CAN_GetRxStatus(CAN_TypeDef *base)
{
    if (!base) return 0u;
    return (uint8_t)((base->CTRL0 & CAN_CTRL0_RSTAT_Msk) >> CAN_CTRL0_RSTAT_Pos);
}

uint8_t CAN_GetTxSecondaryStatus(CAN_TypeDef *base)
{
    if (!base) return 0u;
    return (uint8_t)((base->CTRL0 & CAN_CTRL0_TSSTAT_Msk) >> CAN_CTRL0_TSSTAT_Pos);
}

uint64_t CAN_GetTxTimestamp(CAN_TypeDef *base)
{
    if (!base) return 0ULL;
    return ((uint64_t)base->TTS[1] << 32) | (uint64_t)base->TTS[0];
}

void CAN_EnableInt(CAN_TypeDef *base, uint32_t ie_mask)
{
    uint32_t ctrl1;
    if (!base) return;
    ctrl1 = base->CTRL1 & CAN_CTRL1_RW_MASK;
    base->CTRL1 = ctrl1 | (ie_mask & CAN_INT_IE_ALL);
}

void CAN_DisableInt(CAN_TypeDef *base, uint32_t ie_mask)
{
    uint32_t ctrl1;
    if (!base) return;
    ctrl1 = base->CTRL1 & CAN_CTRL1_RW_MASK;
    base->CTRL1 = ctrl1 & ~(ie_mask & CAN_INT_IE_ALL);
}

uint32_t CAN_GetIntFlags(CAN_TypeDef *base)
{
    if (!base) return 0u;
    return base->CTRL1 & CAN_INT_FLAG_ALL;
}

void CAN_ClearIntFlags(CAN_TypeDef *base, uint32_t if_mask)
{
    uint32_t ctrl1;
    if (!base) return;
    ctrl1 = base->CTRL1 & CAN_CTRL1_RW_MASK;
    base->CTRL1 = ctrl1 | (if_mask & CAN_INT_FLAG_ALL);
}

void CAN_GetErrorStatus(CAN_TypeDef *base, CAN_ErrorStatus_t *status)
{
    uint32_t ctrl0;
    uint32_t ctrl1;
    uint32_t err0;
    if (!base || !status) return;
    ctrl0 = base->CTRL0;
    ctrl1 = base->CTRL1;
    err0  = base->ERROR0;

    status->bus_off       = (uint8_t)((ctrl0 & CAN_CTRL0_BUSOFF_Msk) != 0u);
    status->error_passive = (uint8_t)((ctrl1 & CAN_CTRL1_EPASS_Msk) != 0u);
    status->error_warning = (uint8_t)((ctrl1 & CAN_CTRL1_EWARN_Msk) != 0u);
    status->alc           = (uint8_t)(err0 & CAN_ERROR0_ALC_Msk);
    status->last_error    = (CAN_ErrorKind_t)((err0 & CAN_ERROR0_KOER_Msk) >> CAN_ERROR0_KOER_Pos);
    status->rec           = (uint8_t)((err0 >> CAN_ERROR0_RECNT_Pos) & 0xFFu);
    status->tec           = (uint8_t)((err0 >> CAN_ERROR0_TECNT_Pos) & 0xFFu);
}

void CAN_RecoverBusOff(CAN_TypeDef *base)
{
    uint32_t ctrl;
    if (!base) return;
    ctrl = base->CTRL0 & CAN_CTRL0_STABLE_MASK;
    base->CTRL0 = ctrl & ~CAN_CTRL0_BUSOFF_Msk;
}

int CAN_TransmitRawSlot(CAN_TypeDef *base, const uint32_t words[18])
{
    uint32_t ctrl;
    unsigned int i;
    if (!base || !words) return -1;
    ctrl = base->CTRL0;
    if (ctrl & (CAN_CTRL0_RESET_Msk | CAN_CTRL0_TPE_Msk | CAN_CTRL0_TACTIVE_Msk)) return 1;
    ctrl = (ctrl & CAN_CTRL0_STABLE_MASK) & ~CAN_CTRL0_TBSEL_Msk;
    base->CTRL0 = ctrl;
    for (i = 0u; i < 18u; i++) base->TBUF[i] = words[i];
    base->CTRL0 = ctrl | CAN_CTRL0_TPE_Msk;
    return 0;
}

int CAN_ReceiveRawSlot(CAN_TypeDef *base, uint32_t words[20])
{
    uint32_t ctrl;
    unsigned int i;
    if (!base || !words) return -1;
    ctrl = base->CTRL0;
    if (!(ctrl & CAN_CTRL0_RSTAT_Msk)) return 1;
    for (i = 0u; i < 18u; i++) words[i] = base->RBUF[i];
    words[18] = base->RTS[0];
    words[19] = base->RTS[1];
    base->CTRL0 = (ctrl & CAN_CTRL0_STABLE_MASK) | CAN_CTRL0_RREL_Msk;
    return 0;
}

#endif /* INGCHIPS_FAMILY_26 */
