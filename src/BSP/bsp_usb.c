#include <stdio.h>
#include <string.h>
#include "ingsoc.h"
#include "platform_api.h"
#include "bsp_usb.h"

const USB_DEVICE_DESCRIPTOR_REAL_T DeviceDescriptor __attribute__ ((aligned (4))) = USB_DEVICE_DESCRIPTOR;
const BSP_USB_DESC_STRUCTURE_T ConfigDescriptor __attribute__ ((aligned (4))) =
{USB_CONFIG_DESCRIPTOR, {USB_INTERFACE_DESCRIPTOR},{USB_EP_1_DESCRIPTOR,USB_EP_2_DESCRIPTOR}};
#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
const USB_DEVICE_QUALIFIER_DESCRIPTOR_REAL_T DeviceQualifierDescriptor __attribute__ ((aligned (4))) = USB_DEVICE_QUALIFIER_DESCRIPTOR;
const BSP_USB_DESC_STRUCTURE_T ConfigDescriptorFS __attribute__ ((aligned (4))) =
{USB_CONFIG_DESCRIPTOR, {USB_INTERFACE_DESCRIPTOR},{USB_EP_1_FS_DESCRIPTOR,USB_EP_2_FS_DESCRIPTOR}};
const BSP_USB_DESC_STRUCTURE_T OtherSpeedConfigDescriptorHS __attribute__ ((aligned (4))) =
{USB_OTHER_SPEED_CONFIG_DESCRIPTOR, {USB_INTERFACE_DESCRIPTOR},{USB_EP_1_FS_DESCRIPTOR,USB_EP_2_FS_DESCRIPTOR}};
const BSP_USB_DESC_STRUCTURE_T OtherSpeedConfigDescriptorFS __attribute__ ((aligned (4))) =
{USB_OTHER_SPEED_CONFIG_DESCRIPTOR, {USB_INTERFACE_DESCRIPTOR},{USB_EP_1_DESCRIPTOR,USB_EP_2_DESCRIPTOR}};
static uint32_t g_usb_rx_pkt_cnt = 0;

static const BSP_USB_DESC_STRUCTURE_T *bsp_usb_get_active_config_desc(void)
{
  return (USB_GetDeviceSpeed() == USB_SPEED_FULL) ? &ConfigDescriptorFS : &ConfigDescriptor;
}
#endif
const uint8_t StringDescriptor_0[] __attribute__ ((aligned (4))) = USB_STRING_LANGUAGE;
const uint8_t StringDescriptor_1[] __attribute__ ((aligned (4))) = USB_STRING_MANUFACTURER;
const uint8_t StringDescriptor_2[] __attribute__ ((aligned (4))) = USB_STRING_PRODUCT;
uint8_t DynamicDescriptor[64] __attribute__ ((aligned (4)));

// WCID descriptor
#ifdef FEATURE_WCID_SUPPORT
const uint8_t StringDescriptor_3[] __attribute__ ((aligned (4))) = USB_STRING_WCID;
const uint8_t WcidDescriptor_4[] __attribute__ ((aligned (4))) = USB_WCID_DESCRIPTOR_INDEX_4;
const uint8_t WcidDescriptor_5[] __attribute__ ((aligned (4))) = USB_WCID_DESCRIPTOR_INDEX_5;
#endif

BSP_USB_VAR_s UsbVar;
uint8_t DataRecvBuf[EP_X_MPS_BYTES] __attribute__ ((aligned (4)));
uint8_t DataSendBuf[EP_X_MPS_BYTES] __attribute__ ((aligned (4)));
static uint32_t bsp_usb_event_handler(USB_EVNET_HANDLER_T *event)
{
  uint32_t size;
  uint32_t status = USB_ERROR_NONE;

  switch(event->id)
  {
    case USB_EVENT_DEVICE_RESET:
    {
      #if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
      g_usb_rx_pkt_cnt = 0;
      #endif
      #ifdef FEATURE_DISCONN_DETECT
      platform_set_timer(bsp_usb_device_disconn_timeout,160);
      #endif
    }break;
    #if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
    case USB_EVENT_DEVICE_ENUM_DONE:
    {
      platform_printf("[USB] enum speed: %s\r\n",
                      (USB_GetDeviceSpeed() == USB_SPEED_HIGH) ? "HS (480Mbps)" : "FS (12Mbps)");
    }break;
    #endif
    case USB_EVENT_DEVICE_SOF:
    {
      // handle sof, need enable interrupt in config.intmask
    }break;
    case USB_EVENT_DEVICE_SUSPEND:
    {
      // handle suspend, need enable interrupt in config.intmask
    }break;
    case USB_EVENT_DEVICE_RESUME:
    {
      // handle resume, need enable interrupt in config.intmask
    }break;
    case USB_EVENT_EP0_SETUP:
    {
      USB_SETUP_T* setup = USB_GetEp0SetupData();
      switch(setup->bmRequestType.Recipient)
      {
        case USB_REQUEST_DESTINATION_DEVICE:
        {
          switch(setup->bRequest)
          {
            case USB_REQUEST_DEVICE_SET_ADDRESS:
            {
              // handled internally
              #ifdef FEATURE_DISCONN_DETECT
              platform_set_timer(bsp_usb_device_disconn_timeout,0);
              #endif
              status = USB_ERROR_NONE;
            }
            break;
            case USB_REQUEST_DEVICE_CLEAR_FEATURE:
            {
              UsbVar.remote_wakeup = (setup->wValue&0xF) ? 0 : 1;
              status = USB_ERROR_NONE;
            }
            break;
            case USB_REQUEST_DEVICE_SET_FEATURE:
            {
              UsbVar.remote_wakeup = (setup->wValue&0xF) ? 1 : 0;
              status = USB_ERROR_NONE;
            }
            break;
            case USB_REQUEST_DEVICE_SET_CONFIGURATION:
            {
              // uint8_t cfg_idx = setup->wValue&0xFF;
              // check if the cfg_idx is correct
              #if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
              const BSP_USB_DESC_STRUCTURE_T *cfg = bsp_usb_get_active_config_desc();
              status |= USB_ConfigureEp(&(cfg->endpoint[0]));
              status |= USB_ConfigureEp(&(cfg->endpoint[1]));

              status |= USB_RecvData(cfg->endpoint[EP_OUT-1].ep, DataRecvBuf, cfg->endpoint[EP_OUT-1].mps,
                                     1U << USB_TRANSFERT_FLAG_FLEXIBLE_RECV_LEN);
              platform_printf("[USB] configured speed=%s mps=%u\r\n",
                              (USB_GetDeviceSpeed() == USB_SPEED_HIGH) ? "HS" : "FS",
                              (unsigned int)cfg->endpoint[EP_OUT-1].mps);
              #else
              status |= USB_ConfigureEp(&(ConfigDescriptor.endpoint[0]));
              status |= USB_ConfigureEp(&(ConfigDescriptor.endpoint[1]));

              status |= USB_RecvData(ConfigDescriptor.endpoint[EP_OUT-1].ep, DataRecvBuf, ConfigDescriptor.endpoint[EP_OUT-1].mps, 0);
              #endif
            }
            break;
            case USB_REQUEST_DEVICE_GET_DESCRIPTOR:
            {
              switch(setup->wValue >> 8)
              {
                case USB_REQUEST_DEVICE_DESCRIPTOR_DEVICE:
                {
                  size = sizeof(USB_DEVICE_DESCRIPTOR_REAL_T);
                  size = (setup->wLength <= size) ? (setup->wLength) : ((size > USB_EP0_MPS) ? USB_EP0_MPS : size);

                  status |= USB_SendData(0, (void*)&DeviceDescriptor, size, 0);
                }
                break;
                case USB_REQUEST_DEVICE_DESCRIPTOR_CONFIGURATION:
                {
                  #if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
                  const BSP_USB_DESC_STRUCTURE_T *cfg = bsp_usb_get_active_config_desc();
                  size = sizeof(BSP_USB_DESC_STRUCTURE_T);
                  size = (setup->wLength < size) ? (setup->wLength) : size;

                  status |= USB_SendData(0, (void*)cfg, size, 0);
                  #else
                  size = sizeof(BSP_USB_DESC_STRUCTURE_T);
                  size = (setup->wLength < size) ? (setup->wLength) : size;

                  status |= USB_SendData(0, (void*)&ConfigDescriptor, size, 0);
                  #endif
                }
                break;
                #if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
                case USB_REQUEST_DEVICE_DESCRIPTOR_DEVICE_QUALIFIER:
                {
                  size = sizeof(USB_DEVICE_QUALIFIER_DESCRIPTOR_REAL_T);
                  size = (setup->wLength < size) ? (setup->wLength) : size;

                  status |= USB_SendData(0, (void*)&DeviceQualifierDescriptor, size, 0);
                }
                break;
                case USB_REQUEST_DEVICE_DESCRIPTOR_OTHER_SPEED_CONFIGURATION:
                {
                  const BSP_USB_DESC_STRUCTURE_T *other = (USB_GetDeviceSpeed() == USB_SPEED_FULL)
                      ? &OtherSpeedConfigDescriptorFS
                      : &OtherSpeedConfigDescriptorHS;
                  size = sizeof(BSP_USB_DESC_STRUCTURE_T);
                  size = (setup->wLength < size) ? (setup->wLength) : size;

                  status |= USB_SendData(0, (void*)other, size, 0);
                }
                break;
                #endif
                case USB_REQUEST_DEVICE_DESCRIPTOR_STRING:
                {
                  const uint8_t *addr = NULL;
                  switch(setup->wValue&0xFF)
                  {
                    case USB_STRING_LANGUAGE_IDX:
                    {
                      size = sizeof(StringDescriptor_0);
                      addr = StringDescriptor_0;
                    }break;
                    case USB_STRING_MANUFACTURER_IDX:
                    {
                      size = sizeof(StringDescriptor_1);
                      addr = StringDescriptor_1;
                    }break;
                    case USB_STRING_PRODUCT_IDX:
                    {
                      size = sizeof(StringDescriptor_2);
                      addr = StringDescriptor_2;
                    }break;
                    #ifdef FEATURE_WCID_SUPPORT
                    case USB_STRING_WCID_IDX:
                    {
                      size = sizeof(StringDescriptor_3);
                      addr = StringDescriptor_3;
                    }break;
                    #endif
                    default:
                    {
                      status = USB_ERROR_REQUEST_NOT_SUPPORT;
                    }break;
                  }

                  if (status == USB_ERROR_NONE)
                  {
                    size = (setup->wLength < size) ? (setup->wLength) : size;
                    status |= USB_SendData(0, (void*)addr, size, 0);
                  }
                }
                break;
                default:
                {
                  status = USB_ERROR_REQUEST_NOT_SUPPORT;
                }break;
              }
            }
            break;
            #ifdef FEATURE_WCID_SUPPORT
            case USB_WCID_VENDOR_ID:
            {
              if((setup->wIndex&0xFF) == 0x04)
              {
                size = 0x28;//40
                size = (setup->wLength < size) ? (setup->wLength) : size;

                status |= USB_SendData(0, (void*)&WcidDescriptor_4, size, 0);
              }
              else if((setup->wIndex&0xFF) == 0x05)
              {
                size = 0x8e;//total len 142
                size = (setup->wLength < size) ? (setup->wLength) : size;

                status |= USB_SendData(0, (void*)&WcidDescriptor_5, size, 0);
              }
              else
              {
                status = USB_ERROR_REQUEST_NOT_SUPPORT;
              }
            }
            break;
            #endif
            case USB_REQUEST_DEVICE_GET_STATUS:
            {
              DynamicDescriptor[0] = SELF_POWERED | (REMOTE_WAKEUP << 1);
              DynamicDescriptor[1] = 0;
              status |= USB_SendData(0, DynamicDescriptor, 2, 0);
            }
            break;
            case USB_REQUEST_DEVICE_GET_CONFIGURATION:
            {
              DynamicDescriptor[0] = ConfigDescriptor.config.configIndex;
              status |= USB_SendData(0, DynamicDescriptor, 1, 0);
            }
            break;
            default:
            {
              status = USB_ERROR_REQUEST_NOT_SUPPORT;
            }break;
          }
        }
        break;

        case USB_REQUEST_DESTINATION_INTERFACE:
        {
          switch(setup->bRequest)
          {
            #ifdef FEATURE_WCID_SUPPORT
            case USB_WCID_VENDOR_ID:
            {
              if((setup->wIndex&0xFF) == 0x05)
              {
                size = 0x8e;//total len 142
                size = (setup->wLength < size) ? (setup->wLength) : size;

                status |= USB_SendData(0, (void*)&WcidDescriptor_5, size, 0);
              }
              else
              {
                status = USB_ERROR_REQUEST_NOT_SUPPORT;
              }
            }break;
            #endif
            default:
            {
              status = USB_ERROR_REQUEST_NOT_SUPPORT;
            }break;
          }
        }
        break;

        case USB_REQUEST_DESTINATION_EP:

        break;
        default:
        {
          status = USB_ERROR_REQUEST_NOT_SUPPORT;
        }break;
      }

    // if status equals to USB_ERROR_REQUEST_NOT_SUPPORT: it is not supported request.
    // if status equals to USB_ERROR_NONE: it is successfully executed.
    if((USB_ERROR_NONE != status) && (USB_ERROR_REQUEST_NOT_SUPPORT != status))
    {
      platform_printf("USB event exec error %x (0x%x 0x%x)\n", status, *(uint32_t*)setup,*((uint32_t*)setup+1));
    }
    }break;

    case USB_EVENT_EP_DATA_TRANSFER:
    {
      switch(event->data.type)
      {
        case USB_CALLBACK_TYPE_RECEIVE_END:
        {
          if(event->data.ep == EP_OUT)
          {
            #if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
            const BSP_USB_DESC_STRUCTURE_T *cfg = bsp_usb_get_active_config_desc();
            uint32_t rx_len = event->data.size;

            g_usb_rx_pkt_cnt++;
            if (rx_len > sizeof(DataSendBuf))
            {
              rx_len = sizeof(DataSendBuf);
            }
            if (rx_len > 0U)
            {
              memcpy(DataSendBuf, DataRecvBuf, rx_len);
            }
            if (g_usb_rx_pkt_cnt <= 3U)
            {
              platform_printf("[USB] rx#%u len=%u\r\n",
                              (unsigned int)g_usb_rx_pkt_cnt,
                              (unsigned int)rx_len);
            }

            status |= USB_RecvData(cfg->endpoint[EP_OUT-1].ep, DataRecvBuf, cfg->endpoint[EP_OUT-1].mps,
                                   1U << USB_TRANSFERT_FLAG_FLEXIBLE_RECV_LEN);
            if (rx_len > 0U)
            {
              status |= USB_SendData(cfg->endpoint[EP_IN-1].ep, DataSendBuf, (uint16_t)rx_len, 0);
            }
            #else
            uint32_t i;
            platform_printf("(%d)data: ",event->data.ep);for(i=0;i<10;i++){platform_printf(" 0x%x ",DataRecvBuf[i]);}platform_printf("\n");
            
            status |= USB_RecvData(ConfigDescriptor.endpoint[EP_OUT-1].ep, DataRecvBuf, ConfigDescriptor.endpoint[EP_OUT-1].mps, 0);

            status |= USB_SendData(ConfigDescriptor.endpoint[EP_IN-1].ep, DataRecvBuf, ConfigDescriptor.endpoint[EP_IN-1].mps, 0);
            #endif
          }
        }break;
        case USB_CALLBACK_TYPE_TRANSMIT_END:
        {
          if(event->data.ep == EP_IN)
          {
            #if (INGCHIPS_FAMILY != INGCHIPS_FAMILY_26)
            platform_printf("[USB] usb send data complete.\n");
            #endif
          }
        }break;
        default:
          break;
      }
    }break;
    default:
      break;
  }

  return status;
}

void bsp_usb_init(void)
{
  USB_INIT_CONFIG_T config;

#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
  SYSCTRL_ClearClkGateMulti(SYSCTRL_ITEM_MASK(SYSCTRL_ITEM_AHB_USB)
                          | SYSCTRL_ITEM_MASK(SYSCTRL_ITEM_APB1_PinCtrl)
                          | SYSCTRL_ITEM_MASK(SYSCTRL_ITEM_APB1_GPIO0));
  SYSCTRL_USBPhyConfig(BSP_USB_PHY_ENABLE, BSP_USB_PHY_DP_PULL_UP);
  SYSCTRL_ReleaseBlock(SYSCTRL_ITEM_AHB_USB);
  PINCTRL_SelUSB(USB_PIN_DP, USB_PIN_DM);
  platform_set_irq_callback(PLATFORM_CB_IRQ_USB, USB_IrqHandler, NULL);
#else
  SYSCTRL_ClearClkGateMulti(1 << SYSCTRL_ITEM_APB_USB);
  //use SYSCTRL_GetClk(SYSCTRL_ITEM_APB_USB) to confirm, USB module clock has to be 48M.
  SYSCTRL_SelectUSBClk((SYSCTRL_ClkMode)(SYSCTRL_GetPLLClk()/48000000));

  platform_set_irq_callback(PLATFORM_CB_IRQ_USB, USB_IrqHandler, NULL);

  PINCTRL_SelUSB(USB_PIN_DP,USB_PIN_DM);

  SYSCTRL_USBPhyConfig(BSP_USB_PHY_ENABLE,BSP_USB_PHY_DP_PULL_UP);
#endif

  memset(&config, 0x00, sizeof(USB_INIT_CONFIG_T));
  config.intmask = USBINTMASK_SUSP | USBINTMASK_RESUME;
  config.handler = bsp_usb_event_handler;
  USB_InitConfig(&config);
}

uint32_t bsp_usb_send_data(const uint8_t data[], uint32_t len)
{
  uint32_t size = 0, status, ret = 0;
#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
  const BSP_USB_DESC_STRUCTURE_T *cfg = bsp_usb_get_active_config_desc();
  size = (len > sizeof(DataSendBuf)) ? sizeof(DataSendBuf) : len;

  if (size > 0U)
  {
    memcpy(DataSendBuf, data, size);
  }
  status = USB_SendData(cfg->endpoint[EP_IN-1].ep, DataSendBuf, (uint16_t)size, 0);
#else
  size = (len >= EP_X_MPS_BYTES) ? EP_X_MPS_BYTES : len;
  
  memcpy(DataSendBuf, data, size);
  status = USB_SendData(ConfigDescriptor.endpoint[EP_IN-1].ep, DataSendBuf, ConfigDescriptor.endpoint[EP_IN-1].mps, 0);
#endif
  
  if(USB_ERROR_NONE != status)
  {
    platform_printf("[USB] data send error %d !\n", status);
    ret = 1;
  }
  return ret;
}

void bsp_usb_disable(void)
{
#if (INGCHIPS_FAMILY == INGCHIPS_FAMILY_26)
  platform_enable_irq(PLATFORM_CB_IRQ_USB, 0);
  SYSCTRL_USBPhyConfig(BSP_USB_PHY_DISABLE, 0);
  SYSCTRL_ClearClkGateMulti(SYSCTRL_ITEM_MASK(SYSCTRL_ITEM_AHB_USB));
  USB_Close();
  SYSCTRL_ResetBlock(SYSCTRL_ITEM_AHB_USB);
  SYSCTRL_SetClkGateMulti(SYSCTRL_ITEM_MASK(SYSCTRL_ITEM_AHB_USB));
#else
  SYSCTRL_USBPhyConfig(BSP_USB_PHY_DISABLE,0);
  SYSCTRL_ClearClkGateMulti(1 << SYSCTRL_ITEM_APB_USB);
  USB_Close();
  SYSCTRL_SetClkGateMulti(1 << SYSCTRL_ITEM_APB_USB);
#endif
}

static void internal_bsp_usb_device_remote_wakeup_stop(void)
{
  USB_DeviceSetRemoteWakeupBit(U_FALSE);
}

void bsp_usb_device_remote_wakeup(void)
{
  USB_DeviceSetRemoteWakeupBit(U_TRUE);
  platform_set_timer(internal_bsp_usb_device_remote_wakeup_stop,16);// setup timer for 10ms, then disable resume signal
}

#ifdef FEATURE_DISCONN_DETECT
void bsp_usb_device_disconn_timeout(void)
{
  bsp_usb_disable();
  platform_printf("USB cable disconnected.");
}
#endif
