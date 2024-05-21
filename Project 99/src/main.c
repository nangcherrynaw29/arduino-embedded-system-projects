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

volatile int playerScore = 0 ;
volatile int computerScore = 0 ;
volatile int isPlayerTurn = 1; // when computer plays, it will be 0 
int diceValue;
char player_p='P';
char computer_C='C';

//functions 

void rollDice(){
diceValue  = rand() % 6 + 1 ;
       printf("The number on the dice is %d\n",diceValue);
     writeNumberToSegment(0,diceValue);
     _delay_ms(1000);
}

void checkTotalScore(){
  if(isPlayerTurn== 1 && playerScore == 99 ){
    printf("The player has won , with the score : %d \n", playerScore);
  }
  else
 printf("The computer has won , with the score : %d \n", computerScore);
}


int main(){
  
  initUSART();
  initDisplay();
 
  writeCharacterAndWait(player_p,100);
  
 ///for button 1 
    BUTTON_DDR &= ~_BV( BUTTON1 );          
    BUTTON_PORT |= _BV( BUTTON1 );         
    PCICR |= _BV( PCIE1 );  
    PCMSK1 |= _BV( BUTTON1 );

//for button 2
    BUTTON_DDR &= ~_BV( BUTTON2 );          
    BUTTON_PORT |= _BV( BUTTON2 );  
    PCMSK1 |= _BV(BUTTON2);                     
    sei();


//loop
 while (1)
 {
  if(isPlayerTurn==0){
    playerScore += diceValue;
    checkTotalScore();
    
  }
  else{
    computerScore += diceValue ;
    checkTotalScore();

  }
 }
}
///Interrupts
 ISR( PCINT1_vect )
{
if (bit_is_clear(BUTTON_PIN, BUTTON1))
{ 
  rollDice();
}
if (bit_is_clear(BUTTON_PIN, BUTTON2)){
   if(isPlayerTurn==1){
    printf("Now computer is gonna play. ");
    //this will change to computer
    isPlayerTurn = 0; // call by ref , it will affect the original value
    writeCharacterAndWait(computer_C,1000);
  }
}
}











