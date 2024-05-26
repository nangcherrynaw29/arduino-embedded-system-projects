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
char player_p = 'P';
char computer_C = 'C';
const int SOUNDDURATION = 100; // Duration for sound effects
const int sound_delay = 100; // Delay between sound effects

volatile int playerScore = 0;
volatile int computerScore = 0;
volatile bool isPlayerTurn = true; // true: player, false: computer
volatile int diceValue;
volatile int pZeroCounter=0;
volatile int cZeroCounter=0;

volatile bool gameActive = true;
volatile bool diceRolled = false; // Flag for dice roll completion
volatile bool button1Pressed = false; // Flag for debouncing Button 1
volatile bool button2Pressed = false; // Flag for debouncing Button 2
volatile bool button3Pressed = false; // Flag for debouncing Button 2
volatile bool waitForNextPress = false; // Flag to wait for next press



void setup() {
    initUSART();
    initDisplay();
    printf("Use potentiometer first\n");
    _delay_ms(3000);
    initADC();
    
    ADCSRA |= ( 1 << ADSC );    //Start the analog --> digital conversion
        loop_until_bit_is_clear( ADCSRA, ADSC );    //Wait until the conversion is completed
        uint16_t value = ADC;   //Read the result
       // printf( "Value: %d\n", value );
        srand(value);
   
    writeCharacterAndWait(player_p, 100);

    BUTTON_DDR &= ~(_BV(BUTTON1) | _BV(BUTTON2 | _BV(BUTTON3)));
    BUTTON_PORT |= (_BV(BUTTON1) | _BV(BUTTON2)| _BV(BUTTON3));
    PCICR |= _BV(PCIE1);
    PCMSK1 |= (_BV(BUTTON1) | _BV(BUTTON2)| _BV(BUTTON3));
    sei();
}

void rollDice() {
    
    diceValue = rand() % 6 + 1 ;
    printf("The number on the dice is %d\n", diceValue);
    writeNumberToSegment(0, diceValue);
    _delay_ms(1500);
}

void takeTurns() {
    isPlayerTurn = !isPlayerTurn;
    writeCharacterAndWait(isPlayerTurn ? player_p : computer_C, 100);
    printf("%s turn\n", isPlayerTurn ? "Player" : "Computer");
}
void winningMoment(){
    if(gameActive==false){
        enableAllLeds();
        while(1){
            lightUpAllLeds();
            _delay_ms(1000);
            lightDownAllLeds();
            writeCharToSegment(1,'E');
            writeCharToSegment(2,'N');
            writeCharToSegment(3,'D');

        }
       
        
    }
}

void zeroChecker(int zeros){
    if(isPlayerTurn){
        if( pZeroCounter==4){
        printf("Dear player,You are one step close to lose.\n");
        }
        if(pZeroCounter==5){
        printf("Dear player,You are dead now.\n");
        gameActive=false;
         winningMoment();
        }
    }
    ///AI turn
    else{
        
        if( pZeroCounter==4){
        printf("Dear AI,You are one step close to lose.\n");
        }
        if( pZeroCounter==5){
        printf("Dear AI,You are dead now.\n");
        gameActive=false;
        winningMoment();
        }
    }
    
}

ISR(PCINT1_vect) {
    if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
        _delay_ms(100);
        if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
            button1Pressed = true;
        }
    }

    if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
        _delay_ms(100);
        if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
            button2Pressed = true;
        }
    }
    if (bit_is_clear(BUTTON_PIN, BUTTON3)) {
        _delay_ms(100);
        if (bit_is_clear(BUTTON_PIN, BUTTON3)) {
            button3Pressed = true;
        }
    }
}



void dealingWithScores(int score) {
    if (isPlayerTurn) {
        if (score == 1) {
            enableBuzzer();
            playTone(ERRORSOUND, SOUNDDURATION);
            _delay_ms(1000);
            disableBuzzer();
            write2digitsNumber(playerScore);

            playerScore = 0;
            printf("SORRY! YOUR SCORE JUST TURNED BACK TO %d.\n ", playerScore);
            pZeroCounter++;
            printf(" Player's Zero counter : %d .\n",pZeroCounter);
            zeroChecker(pZeroCounter);
        } else {
            playerScore += score;
            write2digitsNumber(playerScore);
            printf("Current total player score is %d \n", playerScore);
            if (playerScore == 99) {
                printf("The player has won, with the score %d \n", playerScore);
                  enableBuzzer();
                  playTone(CONGRATSSOUND, SOUNDDURATION);
                  _delay_ms(1000);
                  disableBuzzer();
               
                gameActive = false;
                 winningMoment();
            }
        }
    } else {
        ///if AI is playing now;
        if (score == 1) {
            enableBuzzer();
            playTone(ERRORSOUND, SOUNDDURATION);
            _delay_ms(1000);
            disableBuzzer();
            write2digitsNumber(computerScore);
            computerScore = 0;
            printf("SORRY! AI SCORE JUST TURNED BACK TO %d again.\n", computerScore);
            cZeroCounter++;
            printf(" AI's Zero counter : %d .\n",cZeroCounter);
            zeroChecker(cZeroCounter);
        
        } else {
            computerScore += score;
            write2digitsNumber(computerScore);
            printf("current total computer score is %d \n", computerScore);
             

            if(computerScore %10==5) {
               
                printf("Mr.AI is thinking..Gimme a sec!\n");
               _delay_ms(1000);
                playerScore = playerScore - computerScore;
                
                if(playerScore<0) {
                    playerScore=0;
                    printf("Opps! The player has to start again form  %d \n",playerScore);
                    pZeroCounter++;
                    printf("Player's Zero counter : %d .\n",pZeroCounter);
                    zeroChecker(pZeroCounter);
                } else {
                    printf("Update: The player has only %d points left.\n ",playerScore);
                }
            }
            if(computerScore%10==0) { 
                
                printf("Mr.AI is thinking..Gimme a sec!\n"); 
                _delay_ms(1000);
                playerScore = playerScore - (computerScore);
                    if(playerScore<0) {
                    playerScore=0;
                    printf("Opps! The player has to start again form  %d \n",playerScore);
                    pZeroCounter++;
                    printf("Player's Zero counter : %d\n",pZeroCounter);
                    zeroChecker(pZeroCounter);
                    } else {
                    printf("Update: The player has only %d points left.\n ",playerScore);
                    }
            }
            if (computerScore == 99) {
                printf("The computer has won, with the score: %d \n", computerScore);
                enableBuzzer();
                  playTone(CONGRATSSOUND, SOUNDDURATION);
                  _delay_ms(1000);
                  disableBuzzer();
               
                gameActive = false;
                 winningMoment();
            }
        }
    }
    _delay_ms(1000);
}

void subtractingScores(){
  computerScore= computerScore-playerScore;
  if(computerScore<0){
    computerScore=0;
     printf("Opps! The AI has to start again from  %d \n",computerScore);
    cZeroCounter++;
    printf(" AI's Zero counter : %d\n",cZeroCounter);
    zeroChecker(computerScore);
  }
  else{
     printf("Update: The AI has only %d points left.\n ",computerScore);
  }
}

//////////////////////MAIN/////////////////////////////////
int main() {
    setup();
    while (gameActive) {
        if (button1Pressed) {
            if (!diceRolled) {
                rollDice();
                diceRolled = true;
                dealingWithScores(diceValue);
                waitForNextPress = true;
                button1Pressed = false;
            } else {
                waitForNextPress = false;
                diceRolled = false;
            }
        }
        if (button2Pressed) {
            takeTurns();
            //waitForNextPress=true; //to test
            //when the button 2 is pressed , automatically roll the dice. 
            rollDice();
            dealingWithScores(diceValue);
            waitForNextPress = true;
            button2Pressed = false;
        }
        //////this is only for player, as AI has some intelligence already;
        if(button3Pressed==true  && isPlayerTurn==true){
            subtractingScores();
            button3Pressed= false;
        }
        if(button3Pressed==true  && isPlayerTurn==false){
            printf("D0 N0T CHEAT,MR.AI \n");
            button3Pressed= false;
        }

    }
    return 0;
}

