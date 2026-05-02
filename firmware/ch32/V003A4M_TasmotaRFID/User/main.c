// ===================================================================================
// Project:   Tasmota-RFID
// Version:   v1.0
// Year:      2026
// Author:    Svddevelop
// Github:    https://github.com/svddevelop/
// ===================================================================================
//
//                      ---------------
//        RFID_NSS    -|°PC1        PC0|-  
//        RFID_SCL    -|PC2         VDD|-  +
//        RFID_IRQ    -|PC3         GND|-  GND
//        RFID_RST    -|PC4         PA2|-  CTL_PWR_RFID
//        RFID_MOSI   -|PC6         PA1|-  CTL_PWR_ESP
//        RFID_MISO   -|PC7         PD7|-  ESP_LED1
//           P_SWIO   -|PD1         PD6|-  ESP_RX
//         ESP_LED2   -|PD4         PD5|-  ESP_TX
//                      ---------------
//

// ===================================================================================
// Libraries, Definitions and Macros
// ===================================================================================
#include "system.h"                               // system functions
#include "gpio.h"                                 // GPIO functions

#define ESP_LED2            PD4
#define ESP_TX              PD5
#define ESP_RX              PD6
#define ESP_LED1            PD7
#define CTL_PWR_ESP         PA1
#define CTL_PWR_RFID        PA2

#define RFID_PWR_ON         1
#define RFID_PWR_OFF        0



#include "rfid/rc522.h"
#include "rfid/rc522_gpio.h"
#include "spi/spi_soft.h"

#include "uart/uart.h"
#include "uart/uart_irq.h"

#include "cmd/cdc_cmd.h"

#include "SYS/print.h"
#include "SYS/millis.h"

#include "ch32v003_pwr.h"

#include <string.h>

__code char c_json_rfiduid[]          = "{\"rfid_uid\":\"";
__code char c_json_end[]              = "\"}";

// Write buffer to OUT buffer
void UART_writeBuffer(const char *buffer, uint16_t size) {
    for (uint16_t i = 0; i < size; i++) {
        while(UART_available());                             // wait for ready to write
        
        UART_write(buffer[i]);
        
    }
}

void UART_writeString(const char *str) {
    while (*str) {
        UART_write(*str++);
    }
}
/*
char* printHexCompact(uint8_t value) {

    static char result[3];  
    
    char nibble;

    nibble = (value >> 4) & 0x0F;
    result[0] = (nibble > 9) ? (nibble - 10 + 'A') : (nibble + '0');

    nibble = value & 0x0F;
    result[1] = (nibble > 9) ? (nibble - 10 + 'A') : (nibble + '0');

    result[2] = '\0';  

    return result;
}
*/
void ESP_pin_init(){

    PIN_input(ESP_LED1);
    PIN_input(ESP_LED2);

}

void RFID_pin_init(){

    PIN_input(RFID_MISO);
    PIN_output(RFID_MOSI);
    PIN_input(RFID_IRQ);
    PIN_output(RFID_NSS);
    PIN_output(RFID_RST);
    PIN_output(RFID_SCL);
    PIN_write(CTL_PWR_RFID, RFID_PWR_OFF);   // RFID module power off
    
}

bool compare_sNum(char * s1, char * s2, uint8_t len){

    bool ret = true;
    for(int i = 0; i < len; i++)
        if (s1[i] != s2[i])
            ret = false;
    return ret;
}


// ===================================================================================
// Main Function
// ===================================================================================
int main(void) {

while(1) {    

  // Setup

  CLK_init();
  HSI_enable();

  ESP_pin_init();

  
  UART_init();
  
  usart1_init_rx_interrupt();
   
  UART_enable();
   
  UART_TX_enable();
   
  UART_RX_enable();
   
  UART_setBAUD(115200);



    //=========== UART ===========
    /*
    while (1) {

        char c = UART_read();
        UART_writeString("read:");
        UART_write(c);
        UART_writeString("\r\n");
    }
    */
    // printS(UART_write, "start:\r\n");
    // while(0)
    // {
    //     uint8_t byte;

    //     //if ( usart_rx_line_available() > 0 )
    //     while (usart_rx_get(&byte))
    //     {
    //         // do something with received byte
    //         // for example: echo back (if TX is enabled)
    //         //while (!(USART1->STATR & USART_TXE));
    //         //USART1->DATAR = byte;
    //         UART_writeString("read:");
    //         UART_write(byte);
    //         if ( usart_rx_line_available() )
    //            printD(  UART_write, usart_rx_line_available() );
    //         UART_writeString("\r\n");
    //     }
    // }    
    //*********** UART ***********

  //================ RFID =====================================
        SPI_init();
        
        RFID_pin_init();

        #define sLen 5
        uint8_t str[MAX_LEN]; // Max_LEN = 16
        uint8_t sNum[sLen];
        uint8_t sNumLast[sLen];


        RC_MFRC522_Init();
        
        uint8_t rc_v = 0;
        if ( MFRC522_Read(VersionReg, &rc_v) == MI_OK){
            /*
            printS(UART_write, "{\"rfid_version\":\""); //(0x91/0x92 = клоне, 0x88 = оригинал)\n
            printH(UART_write, rc_v);
            
            printS(UART_write, "\"}\r");
            */
        }
       


    //============================================================



    //***************  RFID *******************
    RC_MFRC522_Init();
    PIN_write(CTL_PWR_RFID, RFID_PWR_ON);    // RFID Module power on  
    DLY_ms(50);              

                        for (int i = 0; i < sizeof(str); i++)
                            str[i] = 0;
                        uint8_t status1 = MFRC522_Request(PICC_REQIDL, str);
                      
                        uint8_t status2 = MFRC522_Anticoll(str);
                       

                        if (( status1 == MI_OK) & ( status2 == MI_OK))
                        {                          
                          memcpy(sNum, str, sLen);

                          if (! compare_sNum(sNum, sNumLast, sLen)){
                            /*
                            UART_writeString("{\"rfid_uid\":\"");
                            for (int i = 0; i < sLen; i++)
                                UART_writeString( printHexCompact( sNum[i] ) );
                            UART_writeString("\"}\r");
                            */                            
                            
                            UART_writeString(c_json_rfiduid);
                            for (int i = 0; i < sLen; i++)
                                printB(UART_write,  sNum[i]  );
                            UART_writeString(c_json_end);
                            DLY_ms(1000);
                          }
                        } 
                        memcpy(sNumLast, sNum, sLen);

                  
    PIN_write(CTL_PWR_RFID, RFID_PWR_OFF);   // RFID module power off                 
    DLY_ms(50);              
                
    AWU_Init_Xsec(PWR_AWU_Prescaler_16);
    __WFE();

    //**********************************                                    // wait a bit    
}
}
