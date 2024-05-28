#include <util/delay.h>
#include <avr/io.h>

void enableBuzzer()
{
   DDRD |= ( 1 << PD3 ); //Buzzer is connected to PD3
}

void customDelayMicroseconds(uint32_t microseconds) {
    // A simple loop-based delay
    while (microseconds--) {
        for (volatile uint32_t i = 0; i < 4; i++); // Adjust the number for calibration
    }
}

void playTone(float frequency, uint32_t duration) {
    uint32_t periodInMicro = (uint32_t)(1000000 / frequency); // Calculate the period in microseconds
    uint32_t halfPeriod = periodInMicro / 2;
    uint32_t durationInMicro = duration * 1000;

    for (uint32_t time = 0; time < durationInMicro; time += periodInMicro) {
        PORTD &= ~(1 << PD3);  // Turn the buzzer on
        customDelayMicroseconds(halfPeriod);  // Wait for half of the period
        PORTD |= (1 << PD3);  // Turn the buzzer off
        customDelayMicroseconds(halfPeriod);  // Wait again for half of the period
    }
}
void disableBuzzer(){
    DDRD &= ~( 1 << PD3 );
}



   

// }
