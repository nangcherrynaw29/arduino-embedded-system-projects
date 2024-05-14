#include <display.h>
#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    initDisplay();  // Initialize display ports and pins

    int number = 1234;  // Start with the number 1234

    while (1) {  // Infinite loop to keep the display updating
        // Display the current number
        writeNumber(number);

        _delay_ms(1000);  // Delay of one second between updates

        // Increment the number by 111 to shift from 1234 to 2345 to 3456, etc.
    //     number += 111;

    //     // Check for wrap around manually to handle special cases
    //     if (number % 10 > 9) { // If units place goes beyond 9, fix it
    //         number += 10; // Correct the units digit
    //     }
    //     if ((number / 10) % 10 > 9) { // If tens place goes beyond 9, fix it
    //         number += 100; // Correct the tens digit
    //     }
    //     if ((number / 100) % 10 > 9) { // If hundreds place goes beyond 9, fix it
    //         number += 1000; // Correct the hundreds digit
    //     }
    //     if (number > 9999) { // If the whole number goes beyond 9999, wrap around
    //         number = (number % 10000) + 111; // Reset with necessary increment
    //     }
    // }

   // return 0;
    }}
