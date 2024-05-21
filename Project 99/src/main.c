#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <display.h>
#include <stdbool.h>

#define BUTTON_DDR DDRC
#define BUTTON1 PC0
#define BUTTON2 PC1 
#define BUTTON_PORT PORTC
#define BUTTON_PIN PINC

volatile int playerScore = 0;
volatile int computerScore = 0;
volatile int isPlayerTurn = 1; // when computer plays, it will be 0 
volatile int diceValue;
char player_p = 'P';
char computer_C = 'C';
volatile bool gameActive = true;
volatile bool diceRolled = false;
volatile bool switchTurn = false;
volatile int *currentScore; // Pointer to the current player's score

// Debounce delay
#define DEBOUNCE_DELAY 50

// Functions
void rollDice() {
    diceValue = rand() % 6 + 1;
    printf("The number on the dice is %d\n", diceValue);
    writeNumberToSegment(0, diceValue);
    _delay_ms(1000);
}

void checkTotalScore(volatile int * score) {
    if (*score >= 99) {
        if (isPlayerTurn) {
            printf("The player has won, with the score: %d \n", *score);
        } else {
            printf("The computer has won, with the score: %d \n", *score);
        }
        gameActive = false;
    }
}

void setup() {
    initUSART();
    initDisplay();

    writeCharacterAndWait(player_p, 100);

    // Configure button pins
    BUTTON_DDR &= ~(_BV(BUTTON1) | _BV(BUTTON2));          
    BUTTON_PORT |= (_BV(BUTTON1) | _BV(BUTTON2));         
    PCICR |= _BV(PCIE1);  
    PCMSK1 |= (_BV(BUTTON1) | _BV(BUTTON2));
    sei();

    currentScore = &playerScore;
}

int main() {
    setup();

    // Main loop
    while (gameActive) {
        if (diceRolled) {
            *currentScore += diceValue;
            checkTotalScore(currentScore);
            diceRolled = false;
        }

        if (switchTurn) {
            if (isPlayerTurn) {
                isPlayerTurn = 0;
                currentScore = &computerScore;
                printf("Now computer is gonna play.\n");
                writeCharacterAndWait(computer_C, 100);
            } else {
                isPlayerTurn = 1;
                currentScore = &playerScore;
                printf("Now player is gonna play.\n");
                writeCharacterAndWait(player_p, 100);
            }
            switchTurn = false;
        }
        
        _delay_ms(100); // Delay to reduce CPU usage
    }

    printf("Game over.\n");
    while (1); // Halt the program
}

// Interrupt Service Routine with debouncing
ISR(PCINT1_vect) {
    if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
        _delay_ms(DEBOUNCE_DELAY); // Debounce delay
        if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
            rollDice();
            diceRolled = true;
            printf("Button 1 pressed.\n");
        }
    }
    if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
        _delay_ms(DEBOUNCE_DELAY); // Debounce delay
        if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
            switchTurn = true;
            printf("Button 2 pressed.\n");
        }
    }
}
