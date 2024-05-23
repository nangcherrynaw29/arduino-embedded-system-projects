#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <display.h>
#include <stdbool.h>
#include <buzzerLib.h>
#define CONGRATSSOUND 392
#define ERRORSOUND 277.18

#define BUTTON_DDR DDRC
#define BUTTON1 PC1
#define BUTTON2 PC2
#define BUTTON_PORT PORTC
#define BUTTON_PIN PINC

const int SOUNDDURATION = 500; // Duration for sound effects
const int sound_delay = 100; // Delay between sound effects

volatile int playerScore = 0;
volatile int computerScore = 0;
volatile bool isPlayerTurn = true; // true: player, false: computer
volatile int diceValue;
char player_p = 'P';
char computer_C = 'C';
volatile bool gameActive = true;
volatile bool diceRolled = false; // Flag for dice roll completion
volatile bool button1Pressed = false; // Flag for debouncing Button 1
volatile bool button2Pressed = false; // Flag for debouncing Button 2
volatile bool waitForNextPress = false; // Flag to wait for next press

void rollDice() 
{
    diceValue = rand() % 6 + 1;
    printf("The number on the dice is %d\n", diceValue);
    writeNumberToSegment(0, diceValue);
    _delay_ms(2000);
}

void takeTurns() 
{
    isPlayerTurn = !isPlayerTurn;
    writeCharacterAndWait(isPlayerTurn ? player_p : computer_C, 100);
    printf("%s turn\n", isPlayerTurn ? "Player" : "Computer");
}

void setup() 
{
    initUSART();
    initDisplay();
    writeCharacterAndWait(player_p, 100);
    BUTTON_DDR &= ~(_BV(BUTTON1) | _BV(BUTTON2));
    BUTTON_PORT |= (_BV(BUTTON1) | _BV(BUTTON2));
    PCICR |= _BV(PCIE1);
    PCMSK1 |= (_BV(BUTTON1) | _BV(BUTTON2));
    sei();
}

ISR(PCINT1_vect)
{
    if (bit_is_clear(BUTTON_PIN, BUTTON1)) 
    {
        _delay_ms(100);
        if (bit_is_clear(BUTTON_PIN, BUTTON1)) 
        {
            button1Pressed = true;
        }
    }

    if (bit_is_clear(BUTTON_PIN, BUTTON2))
     {
        _delay_ms(100);
        if (bit_is_clear(BUTTON_PIN, BUTTON2))
         {
            button2Pressed = true;
        }
    }
}



void dealingWithScores(int score) 
{
    if (isPlayerTurn)
     {
        if (score == 1) 
        {
            playerScore = 0;
            playTone(ERRORSOUND, SOUNDDURATION);
            _delay_ms(1000); 
            write2digitsNumber(playerScore);
            printf("SORRY! YOUR SCORE JUST TURNED BACK TO %d.\n ",playerScore);
        } 
        else 
        {
            playerScore += score;
            write2digitsNumber(playerScore);
            printf("current total player score is %d \n", playerScore);
            if (playerScore == 99) {
                printf("The player has won, with the score %d \n", playerScore);
                playTone(CONGRATSSOUND, SOUNDDURATION);
                _delay_ms( 1000); 
                gameActive = false;
            }
        }
    }
     else 
     {
        if (score == 1)
         {
            computerScore = 0;
            playTone(ERRORSOUND, SOUNDDURATION);
            _delay_ms(1000); 
            write2digitsNumber(computerScore);
            printf("SORRY! COMPUTER SCORE JUST TURNED BACK TO %d.\n ",computerScore);
        } 
        else 
        {
            computerScore += score;
            write2digitsNumber(computerScore);
            printf("current total computer score is %d \n", computerScore);
            if (computerScore == 15)
             {
                waitForNextPress = true;
                button2Pressed = false;
            }
            if (computerScore == 99) 
            {
                printf("The computer has won, with the score: %d \n", computerScore);
                playTone(CONGRATSSOUND, SOUNDDURATION);
                _delay_ms(1000); 
                gameActive = false;
            }
        }
    }
    _delay_ms( 1000); 
}
//////////////////////MAIN/////////////////////////////////
int main()
 {
    setup();
    while (gameActive) 
    {
        if (button1Pressed) 
        {
            if (!diceRolled) 
            {
                rollDice();
                diceRolled = true;
                dealingWithScores(diceValue);
                waitForNextPress = true;
                button1Pressed = false;
            }
             else 
            {
                waitForNextPress = false;
                diceRolled = false;
            }
        }
        if (button2Pressed) 
        {
            takeTurns();
           // waitForNextPress=true; //to test
           //when the button 2 is pressed , automatically roll the dice. 
            rollDice();
            dealingWithScores(diceValue);
            waitForNextPress = true;
            button2Pressed = false;
        }

   }
    return 0;
}
