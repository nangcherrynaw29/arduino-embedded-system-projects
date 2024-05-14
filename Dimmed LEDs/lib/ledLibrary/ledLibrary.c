#include <util/delay.h>
#include <avr/io.h>

#define NUMBER_OF_LEDS 4
void enableLed ( int lednumber ) //C has no classes; functions can be included directly in the .c file.
{
    if ( lednumber < 0 || lednumber > NUMBER_OF_LEDS-1 ) return;
    DDRB |= ( 1 << ( PB2 + lednumber ));    //Check the tutorial "Writing to a Pin". We know from the documentation on
                                            //the multifunctional shield that the LEDs start at PB2
}
void enableMultipleLeds(uint8_t leds) {
    for (int i = 0; i < NUMBER_OF_LEDS; i++) {
        if (leds & (1 << i)) {
            enableLed(i);
        }
    }
}

void enableAllLeds (){
    for (int i = 0; i < NUMBER_OF_LEDS; i++)
    enableLed(i);

    };

    
void enableOneLed(int ledNo){
    enableLed(ledNo); 
};


void lightUpLed ( int lednumber )    //Note: enabled LEDs light up immediately ( 0 = on )
{
    if ( lednumber < 0 || lednumber > NUMBER_OF_LEDS-1 ) return;
    PORTB &= ~( 1 << ( PB2 + lednumber ));  //Check the tutorial on "Bit Operations" to know what happens in this line.
}

void lightDownLed ( int lednumber )
{
    if ( lednumber < 0 || lednumber > 3 ) return;
    PORTB |= ( 1 << ( PB2 + lednumber ));   //Make sure you understand this line as well!
}


void lightUpMultipleLeds(uint8_t leds) {
    for (int i = 0; i < NUMBER_OF_LEDS; i++) {
        if (leds & (1 << i)) {
            lightUpLed(i);
        }
    }
}

void lightDownMultipleLeds(uint8_t leds) {
    for (int i = 0; i < NUMBER_OF_LEDS; i++) {
        if (leds & (1 << i)) {
            lightDownLed(i);
        }
    }
}

void lightUpAllLeds (){
    for (int i = 0; i < NUMBER_OF_LEDS; i++)
       lightUpLed(i);

}; 


void lightDownAllLeds (){
    for (int i = 0; i < NUMBER_OF_LEDS; i++)
       lightDownLed(i);
};

void lightToggleOneLed(int led){
    if(led < 0 || led > 3 ) return 0;
    PORTB ^= (1 << PB2 + led);   
};


