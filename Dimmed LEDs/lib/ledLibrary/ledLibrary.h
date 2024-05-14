#include <util/delay.h>
#include <avr/io.h>
void enableLed ( int lednumber );
void enableMultipleLeds(uint8_t leds);
void enableAllLeds ();
void enableOneLed(int ledNo);
void lightUpLed ( int lednumber );
void lightDownLed ( int lednumber );
void lightUpMultipleLeds(uint8_t leds) ;
void lightDownMultipleLeds(uint8_t leds) ;
void lightUpAllLeds ();
void lightDownAllLeds ();
void lightToggleOneLed(int led);