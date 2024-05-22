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


// Functions
void rollDice() {
    diceValue = rand() % 6 + 1;
    printf("The number on the dice is %d\n", diceValue);
    writeNumberToSegment(0, diceValue);
    _delay_ms(1000);
}

void dealingWithScores( int  score) {
        if (isPlayerTurn==0) { 
            score = computerScore;
            if(computerScore<10){
                        rollDice;
                        write2digitsNumber(computerScore);
                        dealingWithScores(computerScore);
                    }
                    if(computerScore<=15 && computerScore>= 10){
                        isPlayerTurn=0;
                        write2digitsNumber(computerScore);
                    }
                    if(computerScore<= 80 ){
                        playerScore= playerScore-computerScore;
                    }
                    if(computerScore==99){
                         printf("The computer has won, with the score: %d \n", score);
                    }
        }
        
    else {
        score =playerScore;
        write2digitsNumber(playerScore);
        if(playerScore==99){
            printf("The player has won, with the score %d \n",playerScore);
        }
    
    }
    gameActive = false;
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


}
void takeTurns(){
         if(switchTurn==true) {
            if (isPlayerTurn) {
                isPlayerTurn = 0; //if the current player is player, make it computer oponent. 
                 writeCharacterAndWait(computer_C, 100);
                 printf("Now computer is gonna play.\n");
               
                }
             else {
                isPlayerTurn = 1;
                 writeCharacterAndWait(player_p, 100);
                 printf("Now player is gonna play.\n");
                
                }
        }

    }

int main() {
    setup();
    // Main loop
    while (gameActive) {
        if (diceRolled==true) {
            if(diceValue==1){
                if(isPlayerTurn==1){
                     playerScore=0;
                }
                else{
                    computerScore=0;
                }
            }
            else {
                if(isPlayerTurn==1){
                    playerScore+= diceValue;
                    write2digitsNumber(playerScore);
                    dealingWithScores(playerScore);
                }
                else{
                    computerScore+= diceValue;
                    write2digitsNumber(computerScore);
                    dealingWithScores(computerScore);
                }
            }
        }

    }
 
}

// Interrupt Service Routine with debouncing
ISR(PCINT1_vect) {
    if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
            rollDice();
            diceRolled = true;
            printf("Button 1 pressed.\n");
        }
    
    if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
       
            switchTurn = true;
            printf("Button 2 pressed.\n");
        }
    }






