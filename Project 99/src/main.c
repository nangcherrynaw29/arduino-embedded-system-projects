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
#define defaultDelay 500

typedef struct {
    bool isPlayerTurn;
    int rollCount;
    int rollResults[10]; // assuming max 10 rolls per turn for simplicity
    bool subtractOpponent;
    int newScore;
} TurnData;

volatile int playerScore = 0;
volatile int computerScore = 0;
volatile bool isPlayerTurn = true;
volatile int diceValue = 0;
volatile int decrementScore = 0;
volatile bool gameActive = true;
volatile bool button1Pressed = false;
volatile bool button2Pressed = false;
volatile bool button3Pressed = false;
volatile bool ledState = false; 
volatile int ledFlashCounter = 0; 
volatile bool decrementPlayerScore = false;
volatile bool decrementComputerScore = false;

TurnData* gameProgress[100]; // array to hold pointers to TurnData
int turnCount = 0; // keep track of the number of turn
void initTimer() {
    // Configure Timer1 for 375ms intervals
    TCCR1B |= (1 << WGM12); // CTC mode
    TCCR1B |= (1 << CS12) | (1 << CS10); // Prescaler 1024
    OCR1A = 5859; // (16MHz / (1024 * 2.666)) - 1
    TIMSK1 |= (1 << OCIE1A); // Enable Timer1 compare interrupt
}

void subtractScoreFromOpponent() {
    if (computerScore > 0) {
        decrementScore = computerScore; 
        decrementComputerScore = true;
        printf("Reducing one every 375 ms ");
        TIMSK1 |= (1 << OCIE1A);
    }
}

void subtractScoreFromPlayer() {
    if (playerScore > 0) {
        decrementScore = playerScore; 
        decrementPlayerScore = true;
        printf("Reducing one every 375 ms ");
        TIMSK1 |= (1 << OCIE1A); 
    }
}

void flashingLeds(){
   
    if (ledState) {
        lightUpAllLeds();
    } else {
        lightDownAllLeds();
    }
    ledState = !ledState;
}

ISR(TIMER1_COMPA_vect) {
    // Decrement score
    if (decrementScore > 0) {
        if (decrementPlayerScore && playerScore > 0) {
            playerScore--;
            flashingLeds();
        }
        if (decrementComputerScore && computerScore > 0) {
            computerScore--;
            flashingLeds();
        }
        decrementScore--;
        // Display the current score
        if (isPlayerTurn) {
            writeNumberAndWait(playerScore, defaultDelay);
        } else {
            writeNumberAndWait(computerScore, defaultDelay);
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
    _delay_ms(defaultDelay*2);
    initADC();

    ADCSRA |= (1 << ADSC); 
    loop_until_bit_is_clear(ADCSRA, ADSC);
    uint16_t value = ADC; 

    srand(value);
    isPlayerTurn = rand() % 2 == 0; 
    displayTurnIndicator(isPlayerTurn);

    BUTTON_DDR &= ~(_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    BUTTON_PORT |= (_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    PCICR |= _BV(PCIE1);
    PCMSK1 |= (_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    sei();
    initTimer(); 
}

void rollDice() {
    diceValue = rand() % 6 + 1;
    printf("The number on the dice is %d\n", diceValue);
    writeNumberToSegment(0, diceValue);
    _delay_ms(defaultDelay);
}

void switchTurn() {
    isPlayerTurn = !isPlayerTurn;
    displayTurnIndicator(isPlayerTurn);
    printf("%s's turn\n", isPlayerTurn ? "Player" : "Computer");
}

void logTurn(int score, bool subtractOpponent) {
    TurnData* turn = (TurnData*)malloc(sizeof(TurnData));
    if (turn == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    turn->isPlayerTurn = isPlayerTurn;
    turn->rollCount = 1; 
    turn->rollResults[0] = score;
    turn->subtractOpponent = subtractOpponent;
    turn->newScore = isPlayerTurn ? playerScore : computerScore;
    gameProgress[turnCount++] = turn;
}

void handleScore(int score) {
    if (isPlayerTurn) {
        if (score == 1) {
            enableBuzzer();
            playTone(ERRORSOUND, SOUNDDURATION);
            _delay_ms(defaultDelay);
            disableBuzzer();
            playerScore = 0;
            writeNumberAndWait(playerScore, defaultDelay);
            printf("SORRY! YOUR SCORE JUST TURNED BACK TO %d.\n", playerScore);
            switchTurn();
        } else {
            playerScore += score;
            writeNumberAndWait(playerScore, defaultDelay);
            printf("Current total player score is %d \n", playerScore);
            logTurn(score, false);
            if (playerScore >= 99) {
                printf("The player has won");
                enableBuzzer();
                playTone(CONGRATSSOUND, SOUNDDURATION);
                _delay_ms(defaultDelay);
                disableBuzzer();
                gameActive = false;
            }
        }
    } else {
        if (score == 1) {
            enableBuzzer();
            playTone(ERRORSOUND, SOUNDDURATION);
            _delay_ms(defaultDelay);
            disableBuzzer();
            computerScore = 0;
            writeNumberAndWait(computerScore, defaultDelay);
            printf("SORRY! AI SCORE JUST TURNED BACK TO %d again.\n", computerScore);
            switchTurn();
        } else {
            computerScore += score;
            writeNumberAndWait(computerScore, defaultDelay);
            printf("Current total computer score is %d \n", computerScore);
            logTurn(score, false);
            if (computerScore % 10 == 5 || computerScore % 10 == 0) {
                printf("Mr.AI is thinking..Gimme a sec!\n");
                _delay_ms(defaultDelay);
                printf("Mr.AI decided to subtract!\n");
                subtractScoreFromPlayer();
            }
            if (computerScore >= 99) {
                printf("The computer has won");
                enableBuzzer();
                playTone(CONGRATSSOUND, SOUNDDURATION);
                _delay_ms(defaultDelay);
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
            button3Pressed = false;
        }
    }
   
    for (int i = 0; i < turnCount; i++) {
        TurnData* turn = gameProgress[i];
        // printf("Turn %d: %s, Rolls: %d, Subtract: %s, New Score: %d\n", i + 1, 
        //     turn->isPlayerTurn ? "Player" : "Computer",
        //     turn->rollCount, 
        //     turn->subtractOpponent ? "Yes" : "No", 
        //     turn->newScore);
        free(turn); // Free allocated memory
    }
    return 0;
}

// led are not working
// while reducing score in every 375 ms , 
// it has to be stopped when we pressed button 1 or 2 (requirement isnt clear enough)
