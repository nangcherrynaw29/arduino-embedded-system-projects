#include <util/delay.h>
#include <avr/io.h>
#define __DELAY_BACKWARD_COMPATIBLE__  
#include <util/delay.h> 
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
void dimLed(int lednumber, int percentage, int duration);
void dimAllLed( int percentage, int duration);
void fadeInLed (int led, int duration);
void fadeOutLed (int led, int duration);
void randomLedLightsUp();