#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
#include <stdlib.h>

/////we use pointers when it comes to assigning value to the hardware registers.

void enableLed(int lednumber)
{
    if ( lednumber < 0 || lednumber > 3 ) return;
    DDRB |= ( 1 << ( PB2 + lednumber ));
}

void writeMask(volatile uint8_t *reg, uint8_t bitmask) {
    *reg = bitmask;
}

int main(void) {
  int lednumber=2;
    enableLed(lednumber);

    // Create the bitmask
    uint8_t bitmask = (1 << (PB2 + lednumber));

    // Write the bitmask to DDRB using writeMask function
    writeMask(&DDRB, bitmask);


}


//// write value LOW (0) or HIGH (1) to a specific digital pin on a specific register
void writePin( volatile uint8_t* regist, uint8_t pin, uint8_t value ){
  int *pReg = regist;
  if(value==0){
    *pReg &= ~(_BV(pin));

  }
  else{
     *pReg |= (_BV(pin));
  }
};