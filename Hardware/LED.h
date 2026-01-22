#ifndef __LED_H
#define __LED_H

#define LED PCout(13)

void LED_Init(void);
void LED_ON(void);
void LED_OFF(void);
void LED_Turn(void);
void LED_Flash(uint16_t Time);

#endif
