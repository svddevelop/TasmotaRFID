#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "system.h"

#define RX_BUFFER_SIZE    128           // должно быть степенью двойки для быстрого %
#define RX_BUFFER_MASK    (RX_BUFFER_SIZE - 1)

void usart1_init_rx_interrupt();

uint8_t usart_rx_available(void);
uint8_t usart_rx_line_available(void);

uint8_t usart_rx_get(uint8_t *byte);

extern volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
extern volatile uint8_t rx_head;
extern volatile uint8_t rx_tail;
extern volatile uint8_t rx_count;
extern volatile uint8_t rx_line_idx;

#ifdef __cplusplus
};
#endif
