#include "musb.h"
#include "stddef.h"

USB_Clock_TypeDef USB_Clock_InitStruct;
USB_DeviceBUSParam_TypeDef USB_DeviceBUSParam;

#define DEBUG_MY_USB
#ifdef DEBUG_MY_USB
typedef struct{
    uint32_t countRead; 
    uint32_t sizeRead; 
    uint32_t countError;
    uint32_t sizeError; 
    uint32_t countBusy; 
    uint32_t countFullFifo; 
    uint32_t countNotFullFifo;
}debugReadUsb;  
debugReadUsb debugUsb;
#endif /* DEBUG_MY_USB */



static volatile usbrx_buf_t rxbuf_usb = {0};


#define USB_INT_HANDLE_REQUIRED

#ifdef USB_CDC_LINE_CODING_SUPPORTED
static USB_CDC_LineCoding_TypeDef LineCoding;
#endif /* USB_CDC_LINE_CODING_SUPPORTED */

#ifdef USB_VCOM_SYNC
volatile uint32_t PendingDataLength = 0;
#endif /* USB_VCOM_SYNC */

/* USB protocol debugging */
#ifdef USB_DEBUG_PROTO

#define USB_DEBUG_NUM_PACKETS 100

typedef struct
{
    USB_SetupPacket_TypeDef packet;
    uint32_t address;
} TDebugInfo;

static TDebugInfo SetupPackets[USB_DEBUG_NUM_PACKETS];
static uint32_t SPIndex;
static uint32_t ReceivedByteCount, SentByteCount, SkippedByteCount;

#endif /* USB_DEBUG_PROTO */

/* Private function prototypes -----------------------------------------------*/
static void Setup_USB(void);
static void VCom_Configuration(void);

static usb_rx_callback_t g_usb_rx_callback = NULL;
static void *g_usb_rx_user_data = NULL;


void initMUSB(void)
{
    #ifdef DEBUG_SL_CAN
    resetDebugCommand();
    #endif 
    VCom_Configuration();
    USB_CDC_Init((uint8_t *)rxbuf_usb.buf[rxbuf_usb.head], 1, SET);
    Setup_USB();
    #ifdef DEBUG_MY_USB
    debugUsb.countRead = 0;
    debugUsb.sizeRead = 0;
    debugUsb.countError = 0;
    debugUsb.sizeError = 0;
    debugUsb.countBusy = 0;
    debugUsb.countFullFifo = 0;
    debugUsb.countNotFullFifo = 0;
    #endif /* DEBUG_MY_USB */

   
}

void set_usb_rx_callback(usb_rx_callback_t callback, void *user_data)
{
    g_usb_rx_callback = callback;
    g_usb_rx_user_data = user_data;
}

USB_Result StateBufUsbFull(void)
{
      if(((rxbuf_usb.head+1)&(NUM_RX_BUFS-1)) == rxbuf_usb.tail )
      {
        #ifdef DEBUG_MY_USB
        debugUsb.countFullFifo++;
        #endif /* DEBUG_MY_USB */
        return USB_SUCCESS;
        
      }else
      {
        #ifdef DEBUG_MY_USB
        debugUsb.countNotFullFifo++;
        #endif /* DEBUG_MY_USB */
        return USB_ERROR;
      }
}
void startRecive()
{
    USB_CDC_SetReceiveBuffer((uint8_t *)rxbuf_usb.buf[rxbuf_usb.head], 1);
	USB_CDC_ReceiveStart();
}

static void Setup_USB(void)
{
    /* Enables the CPU_CLK clock on USB */
    RST_CLK_PCLKcmd(RST_CLK_PCLK_USB, ENABLE);

    /* Device layer initialization */
    USB_Clock_InitStruct.USB_USBC1_Source = USB_C1HSEdiv1;
    USB_Clock_InitStruct.USB_PLLUSBMUL = USB_PLLUSBMUL6;

    USB_DeviceBUSParam.MODE = USB_SC_SCFSP_Full;
    USB_DeviceBUSParam.SPEED = USB_SC_SCFSR_12Mb;
    USB_DeviceBUSParam.PULL = USB_HSCR_DP_PULLUP_Set;

    USB_DeviceInit(&USB_Clock_InitStruct, &USB_DeviceBUSParam);

    /* Enable all USB interrupts */
    USB_SetSIM(USB_SIS_Msk);

    USB_DevicePowerOn();

    /* Enable interrupt on USB */
#ifdef USB_INT_HANDLE_REQUIRED
    NVIC_EnableIRQ(USB_IRQn);
#endif /* USB_INT_HANDLE_REQUIRED */

    USB_DEVICE_HANDLE_RESET;
}

static void VCom_Configuration(void)
{
#ifdef USB_CDC_LINE_CODING_SUPPORTED
    LineCoding.dwDTERate = 921600; //460800; //115200;
    LineCoding.bCharFormat = 0;
    LineCoding.bParityType = 0;
    LineCoding.bDataBits = 8;
#endif /* USB_CDC_LINE_CODING_SUPPORTED */
}

/**
 * @brief  USB_CDC_HANDLE_DATA_RECEIVE implementation - data echoing
 * @param  Buffer: Pointer to the user's buffer with received data
 * @param  Length: Length of data
 * @retval @ref USB_Result.
 */

USB_Result USB_CDC_RecieveData(uint8_t *Buffer, uint32_t Length)
{


     rxbuf_usb.msglen[rxbuf_usb.head] = Length;
     uint8_t index_new = (rxbuf_usb.head+1)&(NUM_RX_BUFS-1);
     rxbuf_usb.head = index_new;

     if(StateBufUsbFull()==USB_SUCCESS)
     //if(((rxbuf_usb.head+1)&(NUM_RX_BUFS-1)) == rxbuf_usb.tail )
     {
        #ifdef DEBUG_MY_USB
        debugUsb.countError++;
        debugUsb.sizeError = Length;
        #endif /* DEBUG_MY_USB */
        return USB_ERROR;
     }
     else    // start listening again on next buffer. Previous buffer will be processed in main loop
     {
        USB_CDC_SetReceiveBuffer((uint8_t *)rxbuf_usb.buf[rxbuf_usb.head], 1);
        USB_CDC_ReceiveStart();
        #ifdef DEBUG_MY_USB
        debugUsb.countRead++;
        debugUsb.sizeRead = Length;
        #endif /* DEBUG_MY_USB */
     }  


    
    return USB_SUCCESS;
}


void cdc_process(void)
{
	if(rxbuf_usb.tail == rxbuf_usb.head){
        // нет данных для обработки
        return; 
    }
    uint8_t*data_ptr; 
    uint32_t data_size; 
    uint8_t tail_index; 

    system_irq_disable(); 
    {
        tail_index = rxbuf_usb.tail;
        data_size = rxbuf_usb.msglen[tail_index];
        data_ptr = rxbuf_usb.buf[tail_index];
        rxbuf_usb.tail = (tail_index + 1) & (NUM_RX_BUFS - 1); 
    }
    system_irq_enable(); 
    if (g_usb_rx_callback && data_size > 0) {
        g_usb_rx_callback(data_ptr, data_size, g_usb_rx_user_data);
    }
}



USB_Result USB_CDC_RecieveData2(uint8_t *Buffer, uint32_t Length)
{
    USB_Result result;
    char value = (char)Buffer[0]; 
    Buffer[1] = '_'; 
    Buffer[2] = 't'; 
    Buffer[3] = 'e'; 
    Buffer[4] = 's'; 
    Buffer[5] = 't';
    Buffer[6] = ' ';  
    switch (value)
    {
    case 'a': {led_toggle(LED_RED);
        
        break;}
    case 'b': { led_toggle(LED_GREEN); 
        break;}
    default:
        break;
    }

#ifdef USB_DEBUG_PROTO
    ReceivedByteCount += Length;
#endif /* USB_DEBUG_PROTO */

    /* Send back received data portion */
    for(int i=0; i<130; i++) 
    {
        Buffer[i] = 0x30 + i%10; 
    }
    result = USB_CDC_SendData(Buffer, 130);

#ifdef USB_DEBUG_PROTO
    if (result == USB_SUCCESS)
    {
        SentByteCount += Length;
    }
#ifndef USB_VCOM_SYNC
    else
    {
        SkippedByteCount += Length;
    }
#endif /* !USB_VCOM_SYNC */
#endif /* USB_DEBUG_PROTO */

#ifdef USB_VCOM_SYNC
    if (result != USB_SUCCESS)
    {
        /* If data cannot be sent now, it will await nearest possibility
         * (see USB_CDC_DataSent) */
        PendingDataLength = Length;
    }
    return result;
#else
    return USB_SUCCESS;
#endif /* USB_VCOM_SYNC */
    return result; 
}

#ifdef USB_VCOM_SYNC

/**
 * @brief  USB_CDC_HANDLE_DATA_SENT implementation - sending of pending data
 * @param  None
 * @retval @ref USB_Result.
 */
USB_Result USB_CDC_DataSent(void)
{
    USB_Result result = USB_SUCCESS;

    if (PendingDataLength)
    {
        result = USB_CDC_SendData(Buffer, PendingDataLength);
#ifdef USB_DEBUG_PROTO
        if (result == USB_SUCCESS)
        {
            SentByteCount += PendingDataLength;
        }
        else
        {
            SkippedByteCount += PendingDataLength;
        }
#endif /* USB_DEBUG_PROTO */
        PendingDataLength = 0;
        USB_CDC_ReceiveStart();
    }
    return USB_SUCCESS;
}

#endif /* USB_VCOM_SYNC */

#ifdef USB_CDC_LINE_CODING_SUPPORTED

/**
 * @brief  USB_CDC_HANDLE_GET_LINE_CODING implementation example
 * @param  wINDEX: Request value 2nd word (wIndex)
 * @param  DATA: Pointer to the USB_CDC Line Coding Structure
 * @retval @ref USB_Result.
 */
USB_Result USB_CDC_GetLineCoding(uint16_t wINDEX, USB_CDC_LineCoding_TypeDef *DATA)
{
    assert_param(DATA);

    if (wINDEX != 0)
    {
        /* Invalid interface */
        return USB_ERR_INV_REQ;
    }

    /* Just store received settings */
    *DATA = LineCoding;

    return USB_SUCCESS;
}

/**
 * @brief  USB_CDC_HANDLE_SET_LINE_CODING implementation example
 * @param  wINDEX: Request value 2nd word (wIndex)
 * @param  DATA: Pointer to the USB_CDC Line Coding Structure
 * @retval @ref USB_Result.
 */
USB_Result USB_CDC_SetLineCoding(uint16_t wINDEX, const USB_CDC_LineCoding_TypeDef *DATA)
{
    assert_param(DATA);

    if (wINDEX != 0)
    {
        /* Invalid interface */
        return USB_ERR_INV_REQ;
    }

    /* Just send back settings stored earlier */
    LineCoding = *DATA;

    return USB_SUCCESS;
}

#endif /* USB_CDC_LINE_CODING_SUPPORTED */

#ifdef USB_DEBUG_PROTO

/**
 * @brief  Overwritten USB_DEVICE_HANDLE_SETUP default handler - to dump received setup packets
 * @param  EPx: USB Control EndPoint (EP0) number
 * @param  USB_SetupPacket: Pointer to a USB_SetupPacket_TypeDef structure
 *         that contains received setup packet contents (on success)
 * @retval @ref USB_Result.
 */
USB_Result USB_DeviceSetupPacket_Debug(USB_EP_TypeDef EPx, const USB_SetupPacket_TypeDef *USB_SetupPacket)
{
#ifdef USB_DEBUG_PROTO
    SetupPackets[SPIndex].packet = *USB_SetupPacket;
    SetupPackets[SPIndex].address = USB_GetSA();
    SPIndex = (SPIndex < USB_DEBUG_NUM_PACKETS ? SPIndex + 1 : 0);
#endif /* USB_DEBUG_PROTO */

    return USB_DeviceSetupPacket(EPx, USB_SetupPacket);
}

#endif /* USB_DEBUG_PROTO */
