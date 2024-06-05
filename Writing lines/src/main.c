#include <usart.h>
#include <util/delay.h>
#include <avr/io.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BUTTON_DDR DDRC
#define BUTTON1 PC1
#define BUTTON_PORT PORTC
#define BUTTON_PIN PINC

volatile bool button1Pressed = false;
const char sentence[] = "I am not allowed to speak in class.";
int stringLength = strlen(sentence) + 1;
void setUp(){
    initUSART();
    BUTTON_DDR &= ~(_BV(BUTTON1) );
    BUTTON_PORT |= (_BV(BUTTON1) );
}

bool isButtonPressed() {
    if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
        _delay_ms(50);
        if (bit_is_clear(BUTTON_PIN, BUTTON1)) {
            return true;
        }
    }
    return false;
}

void printLines() {
    int count = 100;
    for (int i = 1; i <= count; i++) {
        printf("%d : I am not allowed to speak in class.\n", i);
    }
}


void * writeLinesOnHeap(char sentence []) {
  char* heapSentence = (char*)malloc(stringLength); 
    if (heapSentence != NULL) {
        strcpy(heapSentence, sentence); 
    }
    return heapSentence;
 }

 void printLinesOnHeap(char* heapSentence) {
    int count = 100;
    for (int i = 1; i <= count; i++) {
        printf("%d : %s\n", i, heapSentence);
    }
}
int main() {
    setUp();
    printf("Setting up done.\n");
   
    _delay_ms(2000);

    
    return 0;
}