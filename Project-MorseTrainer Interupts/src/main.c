#include <ledLibrary.h>
#include <display.h>
#include <usart.h>
#include <util/delay.h>
#include <avr/io.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <avr/interrupt.h>

#define defaultdelay 1200
#define shortdelay 500
#define longdelay 1000
#define intersymbolDelay 300
#define BUTTON_DDR DDRC
#define BUTTON1 PC1
#define BUTTON2 PC2
#define BUTTON3 PC3
#define BUTTON_PORT PORTC
#define BUTTON_PIN PINC
volatile bool button1Pressed = false;
volatile bool button2Pressed = false;
volatile bool button3Pressed = false;

volatile int randomIndex = 0;
volatile char correctChar = 'A';
volatile char chosenChar = 'A';
 char options[3];

char morseCodes[][6] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",  // A-J
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",  // K-T
    "..-", "...-", ".--", "-..-", "-.--", "--..",  // U-Z
    
};

void dash(){
    lightUpAllLeds();
    _delay_ms(longdelay);
    lightDownAllLeds();
}

void dot(){
    lightUpAllLeds();
    _delay_ms(shortdelay);
    lightDownAllLeds();
}

void interpretCode(char code[]) {
    for (int i = 0; code[i] != '\0'; i++) {
        if (code[i] == '.') {
            dot();
        } else if (code[i] == '-') {
            dash();
        }
        _delay_ms(intersymbolDelay);
    }
    _delay_ms(defaultdelay);
}

void setUp(){
    enableAllLeds();
    initDisplay();
    initUSART();
    BUTTON_DDR &= ~(_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
    BUTTON_PORT |= (_BV(BUTTON1) | _BV(BUTTON2) | _BV(BUTTON3));
     PCICR |= (1 << PCIE1);
    PCMSK1 |= (1 << PCINT9) | (1 << PCINT10) | (1 << PCINT11);
    
    sei(); // Enable global interrupts
}

void countDown(){
    int count = 4;
    lightDownAllLeds();
    for (int i = 0; i < count; i++) {
        lightUpLed(i);
        _delay_ms(defaultdelay);
        lightDownLed(i);
    }
}

void generateRandomCode(){
    randomIndex = rand() % 25;
  //  printf("Random index is %c \n", randomIndex + 'A' );
}

void generateOptions(char options[], char correctChar) {
    options[0] = correctChar;
    for (int i = 1; i < 3; i++) {
        char randomChar;
        do {
            randomChar = 'A' + rand() % 26; 
        } while (randomChar == correctChar);
        options[i] = randomChar;
    }
 
    printf("Button 1 -> %c\nButton 2 -> %c\nButton 3 -> %c\n", options[0], options[1], options[2]);
}

void checkChioce(){
  if(chosenChar==correctChar){
    printf("You have guessed the correct answer ");

  }
  else{
    printf("Opps! Wrong guess");
  }

}
ISR(PCINT1_vect) {
    if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
        button1Pressed = true;
        chosenChar = options[0];
    }

    if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
        button2Pressed = true;
          chosenChar = options[1];
    }

    if (bit_is_clear(BUTTON_PIN, BUTTON3)) {
        button3Pressed = true;
          chosenChar = options[2];
    }
}

int main(){
    setUp();
    countDown();
    srand(time(NULL));
    generateRandomCode();
    interpretCode(morseCodes[randomIndex]);
    correctChar = randomIndex +'A';

    generateOptions(options, correctChar);
    printf("Now its time to guess\n");
    _delay_ms(5000);
    while (1) {
        
        if (button1Pressed || button2Pressed || button3Pressed) {
            checkChioce();
            // Reset button flags
            button1Pressed = false;
            button2Pressed = false;
            button3Pressed = false;
        }
    }
    return 0;
}
