

#include "ch32v003.h"
#include "uart.h"
#include "uart_irq.h"

// ─────────────────────────────────────────────────────────────────────
// USART bit definitions (instead of using library enum/struct)
// ─────────────────────────────────────────────────────────────────────
#define USART_UE                (1u << 13)    // USART Enable
#define USART_RE                (1u << 2)     // Receiver Enable
#define USART_TE                (1u << 3)     // Transmitter Enable
#define USART_RXNEIE            (1u << 5)     // RX Not Empty Interrupt Enable
#define USART_TXEIE             (1u << 7)     // TX Empty Interrupt Enable
#define USART_TCIE              (1u << 6)     // Transmission Complete Interrupt Enable
#define USART_IDLEIE            (1u << 4)     // IDLE Interrupt Enable

#define USART_RXNE              (1u << 5)     // Read Data Register Not Empty
#define USART_TC                (1u << 6)     // Transmission Complete
#define USART_TXE               (1u << 7)     // Transmit Data Register Empty

#define CHAR_CR                 (0x0D)

// ─────────────────────────────────────────────────────────────────────
// Ring buffer configuration
// ─────────────────────────────────────────────────────────────────────

volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
volatile uint8_t rx_head = 0;           // write index
volatile uint8_t rx_tail = 0;           // read index
volatile uint8_t rx_count = 0;          // number of bytes in buffer
volatile uint8_t rx_line_idx = 0;       // index of CHAR_CR ] - it shows than in the buffer contain the line of chars

// ─────────────────────────────────────────────────────────────────────
// Check if there's data available in the ring buffer
// ─────────────────────────────────────────────────────────────────────
uint8_t usart_rx_available(void)
{
    return rx_count;
}


uint8_t usart_rx_line_available(void){

    return rx_line_idx;
}
// ─────────────────────────────────────────────────────────────────────
// Get one byte from ring buffer (non-blocking)
// Returns 1 if byte was read, 0 if buffer empty
// ─────────────────────────────────────────────────────────────────────
uint8_t usart_rx_get(uint8_t *byte)
{
    if (rx_count == 0) {
        return 0;
    }

    *byte = rx_buffer[rx_tail];
    rx_tail = (rx_tail + 1) & RX_BUFFER_MASK;
    rx_count--;

    return 1;
}

// ─────────────────────────────────────────────────────────────────────
// USART1 RX interrupt handler
// ─────────────────────────────────────────────────────────────────────
void USART1_IRQHandler(void) __attribute__((interrupt()));
void USART1_IRQHandler(void)
{
    // RXNE flag is set → new byte received
    if (USART1->STATR & USART_RXNE)
    {
        uint8_t data = USART1->DATAR;           // read clears RXNE

        uint8_t next_head = (rx_head + 1) & RX_BUFFER_MASK; 

        // Buffer not full → store byte
        if (next_head != rx_tail)
        {
            rx_buffer[rx_head] = data;
            if ( data == CHAR_CR)
                rx_line_idx = rx_head;
            rx_head = next_head;
            rx_count++;
        }
        // else: buffer overflow → byte is silently discarded
    }

    // Optional: you can also handle other flags here (IDLE, errors, etc.)
    // For now we only handle RXNE
}

// ─────────────────────────────────────────────────────────────────────
// Initialize USART1 for RX interrupt + ring buffer
//   baud     - desired baudrate (4800, 9600, 115200, etc.)
//   remap    - 0 = default pins (PD5=TX, PD6=RX)
//            - 1 = remapped   (PC0=TX, PC1=RX)  ← most common for CH32V003
// ─────────────────────────────────────────────────────────────────────
void usart1_init_rx_interrupt()
{
    // ── Step 5. USART control register settings ─────────────────────
    USART1->CTLR1 =
        USART_UE |              // enable USART
        USART_RE |              // enable receiver
        USART_RXNEIE;           // enable RX not empty interrupt

    // Optional: enable transmitter if needed later
    // USART1->CTLR1 |= USART_TE;

    // 8N1 by default (M=0, PCE=0, STOP=00)

    // ── Step 6. Enable interrupt in NVIC ────────────────────────────
    NVIC_EnableIRQ(USART1_IRQn);
    // NVIC_SetPriority(USART1_IRQn, 1);   // optional – set priority
}

// ─────────────────────────────────────────────────────────────────────
// Example usage in main()
// ─────────────────────────────────────────────────────────────────────
/*
int main(void)
{
    UART_init();
    usart1_init_rx_interrupt();   

    while(1)
    {
        uint8_t byte;
        while (usart_rx_get(&byte))
        {
            // do something with received byte
            // for example: echo back (if TX is enabled)
            while (!(USART1->STATR & USART_TXE));
            USART1->DATAR = byte;
        }
    }
}
*/