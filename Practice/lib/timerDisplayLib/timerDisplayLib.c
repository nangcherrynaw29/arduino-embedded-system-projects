#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
#include <display.c>
#include <avr/interrupt.h>

// Blanks a certain segment. Segment 0 is the leftmost.
void blankSegment(uint8_t segment)
{
  cbi(PORTD, LATCH_DIO);
  shift(0xFF, MSBFIRST);
  shift(SEGMENT_SELECT[segment], MSBFIRST);
  sbi(PORTD, LATCH_DIO);
}