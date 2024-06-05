#include <util/delay.h>
#include <avr/io.h>
#include <stdbool.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <display.h>
#include <ledLibrary.h>
#include <usart.h>
#include <potentiometer.h>

#define BUTTON1 PC1
#define BUTTON2 PC2
#define BUTTON3 PC3
#define BUTTON_PORT PORTC
#define BUTTON_PIN PINC
#define BUTTON_DDR DDRC

#define MINIMUM 1
#define DEFAULTDELAY 1000
const int MAX = 3;
volatile bool isPlayerTurn = false;
volatile bool button1Pressed = false;
volatile bool button2Pressed = false;
volatile bool button3Pressed = false;
volatile int startNumber = 21;
volatile int currentTotal = 0;
volatile int numWishToReduce = 0;
volatile bool computerDecisionMade = false; 
volatile int computerChoice = 0;

typedef struct {
    bool isPlayerTurn;
    int matchesTaken;
    int matchesLeft;
} TurnInfo;

TurnInfo* gameProgress = NULL;
int turnCount = 0;

void setup() {
    initDisplay();
    initUSART();
    BUTTON_DDR &= ~(_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    BUTTON_PORT |= (_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));

    PCICR |= _BV(PCIE1);  // Enable Pin Change Interrupts for PCINT[14:8]
    PCMSK1 |= _BV(PCINT9) | _BV(PCINT10) | _BV(PCINT11);  // Enable interrupts for buttons

    sei();  // Enable global interrupts

    isPlayerTurn = rand() % 2 == 0; // 50% chance for player to start
    displayTurnIndicator(isPlayerTurn);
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

void switchTurn() {
    isPlayerTurn = !isPlayerTurn;
    computerDecisionMade = false; 
    displayTurnIndicator(isPlayerTurn);
    // printf("%s's turn\n", isPlayerTurn ? "Player" : "Computer");
}

void startGameStage() {
    currentTotal = startNumber;
    writeNumberAndWait(currentTotal, DEFAULTDELAY);
      gameProgress = (TurnInfo*)malloc(sizeof(TurnInfo));
       if (gameProgress == NULL) {
        printf("Memory allocation failed!\n");
        //while (1); // Halt the program if memory allocation fails
    }
}
void logTurn(bool isPlayerTurn, int matchesTaken, int matchesLeft) {
    // if (turnCount < MAX_TURNS) {
        gameProgress[turnCount].isPlayerTurn = isPlayerTurn;
        gameProgress[turnCount].matchesTaken = matchesTaken;
        gameProgress[turnCount].matchesLeft = matchesLeft;
        turnCount++;
   // }
}
void whenButton1Pressed() {
    if (isPlayerTurn) {
        currentTotal -= numWishToReduce;
        logTurn(isPlayerTurn, numWishToReduce, currentTotal);
        numWishToReduce=0;
        writeNumberAndWait(currentTotal, DEFAULTDELAY);
        
        button1Pressed = false;
        switchTurn();
    }
}

void whenButton2Pressed() {
    if (isPlayerTurn) {
        if (numWishToReduce <= MAX) {
            printf("Confirmed to decrease %d.\n",numWishToReduce);
            button2Pressed = false;
            //logTurn(isPlayerTurn, numWishToReduce, currentTotal);
        }
    } else {
        if (!computerDecisionMade) {
        
            computerChoice = (currentTotal - 1) % (MAX + 1);
            if (computerChoice == 0) {
                computerChoice = (rand() % MAX) + 1; 
            }
            printf("Computer chooses to take %d matches.\n", computerChoice);
            writeNumberToSegment(0, computerChoice);
            computerDecisionMade = true;
            button2Pressed = false;
        } else {
            currentTotal -= computerChoice;
            writeNumberAndWait(currentTotal, DEFAULTDELAY);
            logTurn(isPlayerTurn, computerChoice, currentTotal);
            button2Pressed = false;
            switchTurn();
        }
    }
}

void whenButton3Pressed() {
    if (isPlayerTurn) {
        if (numWishToReduce < MAX) {
            numWishToReduce++;
            writeNumberToSegment(0, numWishToReduce);
            _delay_ms(DEFAULTDELAY);
        } else {
            printf("Maximum number that is allowed to decrease is %d\n", MAX);
        }
        button3Pressed = false;
    }
}
void displayGameProgress() {
    printf("\nGame Progress:\n");
    for (int i = 0; i < turnCount; i++) {
        printf("Turn %d: %s took %d matches. Matches left: %d\n",
               i + 1,
               gameProgress[i].isPlayerTurn ? "Player" : "Computer",
               gameProgress[i].matchesTaken,
               gameProgress[i].matchesLeft);
    }
}
int main() {
    setup();
    startGameStage();
    while (currentTotal > 1) {
        if (isPlayerTurn) {
            if (button1Pressed) {
                whenButton1Pressed();
            }
            if (button2Pressed) {
                whenButton2Pressed();
            }
            if (button3Pressed) {
                whenButton3Pressed();
            }
        } else {
            if (button2Pressed) {
                whenButton2Pressed();

            }
        }
    }
    displayGameProgress(); 
    if (isPlayerTurn) {
        printf("You lost!\n");
    } else {
        printf("You won!\n");
    }
    free(gameProgress);

    return 0;
}
