
#include "Declare.h"


	void UpdateTime(void) {
    sec++;
    if (sec >= 60) {
        sec = 0;
        min++;
        if (min >= 60) {
            min = 0;
            hour++;
            if (hour >= 24) {
                hour = 0;
            }
        }
    }
  }


 // LORA device Driver 



                       //  RegOpMode (0x01) → Mode (sleep, standby, TX, RX).
                       
                       // RegFrfMsb/Mid/Lsb (0x06–0x08) → Frequency.

                       // RegPaConfig (0x09) → Power.

                       // RegFifo (0x00) → Data FIFO.

                       // RegIrqFlags (0x12) → TX/RX done flags.

                       // RegModemConfig1/2/3 → Spreading factor, bandwidth, coding rate.
  
   
/* LOra.h       */                       
#ifndef LORA_H
#define LORA_H

#include <stdint.h>

typedef struct {
    uint32_t frequency;      // Hz (e.g., 433E6, 868E6)
    uint8_t power;           // dBm (2–20)
    uint8_t spreadingFactor; // 6–12
    uint8_t bandwidth;       // kHz (7.8–500)
    uint8_t codingRate;      // 1–4 (4/5 to 4/8)
} LoRa_ConfigTypeDef;

void LoRa_Init(LoRa_ConfigTypeDef *cfg);
void LoRa_Send(uint8_t *data, uint8_t len);
uint8_t LoRa_Receive(uint8_t *buf, uint8_t maxLen);

#endif                     