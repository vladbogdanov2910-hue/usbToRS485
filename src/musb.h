#ifndef _mUSB_H_
#define _mUSB_H_

#include "MDR32FxQI_config.h"
#include "MDR32F9Q2I.h"
#include "MDR32FxQI_rst_clk.h"
#include "MDR32FxQI_port.h"
#include "board.h"
#include "Error.h"
//usb
#include "MDR32FxQI_usb_device.h"
#include "MDR32FxQI_usb_CDC.h"
#include "MDR32FxQI_usb.h"
#include "MDR32FxQI_usb_handlers.h"
#include "MDR32FxQI_eeprom.h"
#include "MDR32FxQI_bkp.h"

#include "led.h"


#define TX_BUF_SIZE 64 // Linear TX buf size
#define NUM_RX_BUFS 8  // Number of RX buffers in FIFO
#define RX_BUF_SIZE MAX_PACKET_SIZE // SIZE of RX buffer item 

typedef struct _usbrx_buf_
{
    // received buffering: circular buffer FIFO
    uint8_t buf[NUM_RX_BUFS][RX_BUF_SIZE];
    uint32_t msglen[NUM_RX_BUFS];
    uint8_t head; 
    uint8_t tail;
} usbrx_buf_t; 

typedef void (*usb_rx_callback_t)(const uint8_t *data, uint32_t size, void *user_data);
void set_usb_rx_callback(usb_rx_callback_t callback, void *user_data);

void initMUSB(void);
void cdc_process(void);

USB_Result StateBufUsbFull(void); 
void startRecive(); 



#endif //_mUSB_H_