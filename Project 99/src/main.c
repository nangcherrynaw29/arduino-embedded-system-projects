#include <util/delay.h>
#include <avr/io.h>
#include <stdbool.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <display.h>
#include <buzzerLib.h>
#include <ledLibrary.h>
#include <usart.h>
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
#define MAXROLLS 10

volatile int targetScore = 0;
volatile int AIRolls = 0;
volatile int playerScore = 0;
volatile int computerScore = 0;
volatile bool isPlayerTurn = true;
volatile int diceValue = 0;
volatile bool gameActive = true;
volatile bool button1Pressed = false;
volatile bool button2Pressed = false;
volatile bool button3Pressed = false;
volatile int displayScore = 0; // Variable to hold the score displayed on the screen
volatile bool decrementPlayerScore = false;
volatile bool decrementComputerScore = false;
volatile bool ledState = false;
volatile int flashCount = 0;

typedef struct {
    bool isPlayerTurn;
    int rollCount;
    int rollResults[10]; // assuming max 10 rolls per turn for simplicity
    bool subtractOpponent;
    int newScore;
} TurnData;
TurnData* gameProgress[100]; // array to hold pointers to TurnData
int turnCount = 0; // keep track of the number of turns



void subtractScoreFromOpponent() {
    if (computerScore > 0 ) {
        targetScore = computerScore-playerScore;
         if(targetScore<0){
            targetScore=0;
         }
         else{
            targetScore=targetScore;
         }
       
        displayScore = computerScore;
        decrementComputerScore = true; // Enable decrement flag for the opponent
        TIMSK1 |= (1 << OCIE1A); // Enable timer interrupt to start decrementing
    }
}

void subtractScoreFromPlayer() {
    if (playerScore > 0) {
        targetScore = playerScore-computerScore;
        if(targetScore<0){
            targetScore=0;
         }
         else{
            targetScore=targetScore;
         }
        displayScore = playerScore;
        decrementPlayerScore = true; // Enable decrement flag for the player
        TIMSK1 |= (1 << OCIE1A); // Enable timer interrupt to start decrementing
    }
}


ISR(TIMER1_COMPA_vect) {

    // Decrement score gradually every 375ms until target score is reached
    if (decrementComputerScore) {
        if (displayScore > targetScore) {
            displayScore--; // Decrement display score
           
            writeNumberAndWait(displayScore, defaultDelay);
        } else {
            decrementComputerScore = false; // Stop decrementing when target score is reached
            TIMSK1 &= ~(1 << OCIE1A); // Disable Timer1 interrupt
            computerScore = targetScore; // Update computer score to match target score
        }
    }

    if (decrementPlayerScore) {
        if (displayScore > targetScore) {
            displayScore--; // Decrement display score
            
            writeNumberAndWait(displayScore, defaultDelay);
        } else {
            decrementPlayerScore = false; // Stop decrementing when target score is reached
            TIMSK1 &= ~(1 << OCIE1A); // Disable Timer1 interrupt
            playerScore = targetScore; // Update player score to match target score
        }
    }
}

void initTimer() {
    // Configure Timer1 for 375ms intervals
    TCCR1B |= (1 << WGM12); // CTC mode
    TCCR1B |= (1 << CS12) | (1 << CS10); // Prescaler 1024
    OCR1A = 5859; // (16MHz / (1024 * 2.666)) - 1
    TIMSK1 |= (1 << OCIE1A); // Enable Timer1 compare interrupt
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
    initDisplay();
    initUSART();
    initADC();
    printf("Use potentiometer first\n");
    _delay_ms(defaultDelay * 2);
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
    initTimer();
}

void rollDice() {
    diceValue = rand() % 6 + 2;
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
    // Implement the logic to track game progress here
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
    // Implement the logic to handle score here
}
void endingMoment(){
    while(!gameActive){
    
        writeCharToSegment(1, 'E');
        _delay_ms(1);
        writeCharToSegment(2, 'N');
        _delay_ms(1);
        writeCharToSegment(3, 'D');
        _delay_ms(1); // Adjust the delay for flicker speed
    }
       enableAllLeds();
       lightUpAllLeds();
       _delay_ms(1000);
       lightDownAllLeds();
       _delay_ms(1000);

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
                endingMoment();
                
                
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
                endingMoment();
                
            }
        }
    }

}

void computerTurn() {
    AIRolls = rand() % 10 + 1;
    for (int i = 0; i < AIRolls; i++) {
        rollDice();
        if (diceValue == 1) {
            handleScore(diceValue);
            break;
        } else {
            handleScore(diceValue);
        }
    }
}

int main() {
    setup();
    while (gameActive) {
        if (button1Pressed) {
            button1Pressed = false;
            if (isPlayerTurn) {
                rollDice();
                handleScore(diceValue);
            } else {
                computerTurn();
            }
        }
        if (button2Pressed) {
            button2Pressed = false;
            if (isPlayerTurn) {
                printf("Player ends turn, decides to add score.\n");
                logTurn(playerScore, false);
                switchTurn();
            } else {
                printf("Computer ends turn, decides to add score.\n");
                logTurn(computerScore, false);
                switchTurn();
            }
        }
        if (button3Pressed) {
            button3Pressed = false;
            if (isPlayerTurn) {
                printf("Player ends turn, decides to subtract opponent's score.\n");
                subtractScoreFromOpponent();
            } else {
                printf("Computer ends turn, decides to subtract player's score.\n");
                subtractScoreFromPlayer();
            }
        }
    
    }
    
    // Implement code to display game progress log here
         for (int i = 0; i < turnCount; i++) {
        TurnData* turn = gameProgress[i];
      
        free(turn); // Free allocated memory

    return 0;
}
} 

//as long as the initial score is greater than 0 , scores are reduced no matter what.