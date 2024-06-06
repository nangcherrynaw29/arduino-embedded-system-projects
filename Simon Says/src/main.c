#include <util/delay.h>
#include <avr/io.h>
#include <stdbool.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <display.h>
#include <ledLibrary.h>
#include <usart.h>

#define DEFAULTDELAY 500
#define BUTTON_DDR DDRC
#define BUTTON1 PC1
#define BUTTON2 PC2
#define BUTTON3 PC3
#define BUTTON_PORT PORTC
#define BUTTON_PIN PINC
#define NUM_RANDOM_NUMBERS 10

volatile int counter = 0;
volatile bool button1Pressed = false;
volatile bool button2Pressed = false;
volatile bool button3Pressed = false;
volatile bool gameActive = false;
int array[NUM_RANDOM_NUMBERS];

ISR(PCINT1_vect) {
    if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
        _delay_ms(50); // Debounce delay
        if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
            button1Pressed = true;
        }
    }
    if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
        _delay_ms(50); // Debounce delay
        if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
            button2Pressed = true;
        }
    }
    if (bit_is_clear(BUTTON_PIN, BUTTON3)) {
        _delay_ms(50); // Debounce delay
        if (bit_is_clear(BUTTON_PIN, BUTTON3)) {
            button3Pressed = true;
        }
    }
}

void flashLed4() {
    while (!button1Pressed) {
        lightUpOneLed(3);
        _delay_ms(DEFAULTDELAY);
        lightDownOneLed(3);
        _delay_ms(DEFAULTDELAY);
        counter++; // Increment counter as long as button1 is not pressed
    }
}

void setUp() {
    initDisplay();
    initUSART();
    initLeds();
    BUTTON_DDR &= ~(_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    BUTTON_PORT |= (_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    PCICR |= _BV(PCIE1);
    PCMSK1 |= (_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    sei();
}

void generatePuzzle() {
    for (int i = 0; i < NUM_RANDOM_NUMBERS; i++) {
        array[i] = rand() % 3 + 1;
    }
}

void playPuzzle() {
    for (int i = 0; i < NUM_RANDOM_NUMBERS; i++) {
        switch (array[i]) {
            case 1:
                lightUpOneLed(0);
            
                break;
            case 2:
                lightUpOneLed(1);
                break;
            case 3:
                lightUpOneLed(2);
                break;
        }
        _delay_ms(DEFAULTDELAY*3);
        lightDownAllLeds();
        _delay_ms(DEFAULTDELAY);
    }
}

bool readInput() {
    for (int i = 0; i < NUM_RANDOM_NUMBERS; i++) {
        // Wait for the player's input
        while (!(button1Pressed || button2Pressed || button3Pressed)) {
            // Do nothing
        }
        if (button1Pressed) {
            button1Pressed = false;
            if (array[i] != 1) {
                return false;
            }
        } else if (button2Pressed) {
            button2Pressed = false;
            if (array[i] != 2) {
                return false;
            }
        } else if (button3Pressed) {
            button3Pressed = false;
            if (array[i] != 3) {
                return false;
            }
        }
    }
    return true;
}

void printPuzzle() {
    printf("[");
    for (int i = 0; i < NUM_RANDOM_NUMBERS; i++) {
        printf("%d", array[i]);
        if (i < NUM_RANDOM_NUMBERS - 1) {
            printf(" ");
        }
    }
    printf("]\n");
}

int main() {
    setUp();
    flashLed4();
    srand(counter); // Seed random number generator with counter value
    
    if (button1Pressed) {
        gameActive = true;
        button1Pressed = false;
        while (gameActive) {
            generatePuzzle();
            printPuzzle();
            playPuzzle();

            if (readInput()) {
                lightDownOneLed(4);
                _delay_ms(DEFAULTDELAY);
                lightDownOneLed(4);
                _delay_ms(DEFAULTDELAY);
                printf("Correct sequence \n");
            } else {
                printf("Incorrect sequence\n");
                lightUpAllLeds(); // Incorrect sequence
                _delay_ms(2000); // Keep all LEDs on for 2 seconds
                lightDownAllLeds();
                gameActive = false; // End the game on incorrect sequence
            }
        }
    }

    return 0;
}
