#include <util/delay.h>
#include <avr/io.h>

void enableBuzzer();
void playTone( float frequency, uint32_t duration );
void disableBuzzer();