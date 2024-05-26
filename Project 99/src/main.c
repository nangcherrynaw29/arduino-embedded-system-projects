#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <display.h>
#include <stdbool.h>
#include <buzzerLib.h>
#include <ledLibrary.h>
#include <potentiometer.h>

#define CONGRATSSOUND 392
#define ERRORSOUND 277.18

#define BUTTON_DDR DDRC
#define BUTTON1 PC1
#define BUTTON2 PC2
#define BUTTON3 PC3
#define BUTTON_PORT PORTC
#define BUTTON_PIN PINC

#define SOUNDDURATION 100

volatile int playerScore = 0;
volatile int computerScore = 0;
volatile int turnScore = 0;
volatile bool isPlayerTurn = true;
volatile int diceValue=0;
volatile int decrementScore = 0;

volatile bool gameActive = true;
volatile bool button1Pressed = false;
volatile bool button2Pressed = false;
volatile bool button3Pressed = false;
 volatile ledState = false; // Keeps track of LED state (on/off)
 volatile ledFlashCounter = 0; // Counter to manage LED flash timing

volatile bool decrementPlayerScore = false;
volatile bool decrementComputerScore = false;

void initTimer() {
    // Configure Timer1 for 375ms intervals
    TCCR1B |= (1 << WGM12); // CTC mode
    TCCR1B |= (1 << CS12) | (1 << CS10); // Prescaler 1024
    OCR1A = 5859; // (16MHz / (1024 * 2.666)) - 1
    TIMSK1 |= (1 << OCIE1A); // Enable Timer1 compare interrupt
}
void subtractScoreFromOpponent() {
    if (computerScore > 0) {
        decrementScore = playerScore;
        decrementComputerScore = true;
        printf("Reducing one every 375 ms ");
        TIMSK1 |= (1 << OCIE1A); // Enable Timer1 interrupt for score reduction
    }
}
///not sure if i can use sei() to call the interrupt(timer) only ,
// so i just use timsk to enable the interrpt.
void subtractScoreFromPlayer() {
    if (playerScore > 0) {
        decrementScore = computerScore;
        decrementPlayerScore = true;
          printf("Reducing one every 375 ms ");
        TIMSK1 |= (1 << OCIE1A); // Enable Timer1 interrupt for score reduction
    }
}
ISR(TIMER1_COMPA_vect) {
    // Flash LEDs every 375 ms
    if (ledFlashCounter++ >= 1) {
        if (ledState) {
            lightUpAllLeds();
        } else {
            lightDownAllLeds();
        }
        ledState = !ledState;
        ledFlashCounter = 0;
    }

    // Decrement score
    if (decrementScore > 0) {
        if (decrementPlayerScore && playerScore > 0) {
            playerScore--;
        }
        if (decrementComputerScore && computerScore > 0) {
            computerScore--;
        }
        decrementScore--;

        // Display the current score
        if (isPlayerTurn) {
            writeNumberAndWait(playerScore, 2000);
        } else {
            writeNumberAndWait(computerScore, 2000);
        }
    } else {
        // Disable timer interrupt when done
        TIMSK1 &= ~(1 << OCIE1A);
        decrementPlayerScore = false;
        decrementComputerScore = false;
        lightDownAllLeds();
    }
}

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

void displayTurnIndicator(bool isPlayerTurn) {
    if (isPlayerTurn) {
        printf("It's the player's turn.\n");
        writeCharToSegment(1, 'P');
    } else {
        printf("It's the computer's turn.\n");
        writeCharToSegment(1, 'C');
    }
}

void setup() {
    initUSART();
    initDisplay();
    printf("Use potentiometer first\n");
    _delay_ms(3000);
    initADC();

    ADCSRA |= (1 << ADSC); // Start the analog --> digital conversion
    loop_until_bit_is_clear(ADCSRA, ADSC); // Wait until the conversion is completed
    uint16_t value = ADC; // Read the result
    srand(value);

    isPlayerTurn = rand() % 2 == 0; // 50% chance for player to start
    displayTurnIndicator(isPlayerTurn);

    BUTTON_DDR &= ~(_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    BUTTON_PORT |= (_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    PCICR |= _BV(PCIE1);
    PCMSK1 |= (_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    sei();

    initTimer(); // Initialize the timer
}

void rollDice() {
    diceValue = rand() % 6 + 1;
    printf("The number on the dice is %d\n", diceValue);
    writeNumberToSegment(0, diceValue);
    _delay_ms(1500);
}

void switchTurn() {
    isPlayerTurn = !isPlayerTurn;
    displayTurnIndicator(isPlayerTurn);
    printf("%s's turn\n", isPlayerTurn ? "Player" : "Computer");
}


void handleScore(int score) {
    if (isPlayerTurn) {
        if (score == 1) {
            enableBuzzer();
            playTone(ERRORSOUND, SOUNDDURATION);
            _delay_ms(1000);
            disableBuzzer();
            playerScore = 0;
             writeNumberAndWait(playerScore,2000);
            printf("SORRY! YOUR SCORE JUST TURNED BACK TO %d.\n", playerScore);
            switchTurn();
        } else {
            playerScore += score;
             writeNumberAndWait(playerScore,2000);
            printf("Current total player score is %d \n", playerScore);
            if (playerScore >= 99) {
                printf("The player has won");
                enableBuzzer();
                playTone(CONGRATSSOUND, SOUNDDURATION);
                _delay_ms(1000);
                disableBuzzer();
                gameActive = false;
            }
        }
    } else {
        if (score == 1) {
            enableBuzzer();
            playTone(ERRORSOUND, SOUNDDURATION);
            _delay_ms(1000);
            disableBuzzer();
            computerScore = 0;
             writeNumberAndWait(computerScore,2000);
            printf("SORRY! AI SCORE JUST TURNED BACK TO %d again.\n", computerScore);
            switchTurn();
        } else {
            computerScore += score;
            writeNumberAndWait(computerScore,2000);
            printf("Current total computer score is %d \n", computerScore);
            if (computerScore % 10 == 5) {
                printf("Mr.AI is thinking..Gimme a sec!\n");
                _delay_ms(1000);
                printf("Mr.AI decided to subtract!\n");
                subtractScoreFromPlayer();
               // printf("Update : Player score is %d.\n",playerScore);
            }
            if (computerScore % 10 == 0) {
                printf("Mr.AI is thinking..Gimme a sec!\n");
                _delay_ms(1000);
                printf("Mr.AI decided to subtract!\n");
                subtractScoreFromPlayer();
               //  printf("Update : Player score is %d.\n",playerScore);
            }
            if (computerScore >= 99) {
                printf("The computer has won");
                enableBuzzer();
                playTone(CONGRATSSOUND, SOUNDDURATION);
                _delay_ms(1000);
                disableBuzzer();
                gameActive = false;
            }
        }
    }
}


int main() {
    setup();
    while (gameActive) {
        
            if (button1Pressed) {
                rollDice();
                handleScore(diceValue);
                button1Pressed = false;
            }
            if (button2Pressed) {
               
                switchTurn();
                button2Pressed = false;
            }
            if (button3Pressed) {
                subtractScoreFromOpponent();
                // printf("Update : AI score is %d.\n",computerScore);
                button3Pressed = false;
            }
        
    }
    return 0;
}
