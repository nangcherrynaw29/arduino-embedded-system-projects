#include "display.h"
#include <avr/io.h>
#include <util/delay.h>

/* Segment byte maps for numbers 0 to 9 */
const uint8_t SEGMENT_MAP[] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0X80, 0X90};

/* Byte maps to select digit 1 to 4 */
const uint8_t SEGMENT_SELECT[] = {0xF1, 0xF2, 0xF4, 0xF8};

void initDisplay() {
    sbi(DDRD, LATCH_DIO);
    sbi(DDRD, CLK_DIO);
    sbi(DDRB, DATA_DIO);
}

// loop through seven segments of LED display and shift the correct bits in the data register
void shift(uint8_t val, uint8_t bitorder) {
    uint8_t bit;
    for (uint8_t i = 0; i < NUMBER_OF_SEGMENTS; i++) {
        if (bitorder == LSBFIRST) {
            bit = !!(val & (1 << i));
        } else {
            bit = !!(val & (1 << (7 - i)));
        }
        // write bit to register
        if (bit == HIGH) {
            sbi(PORTB, DATA_DIO);
        } else {
            cbi(PORTB, DATA_DIO);
        }
        // Trigger the clock pin so the display updates
        sbi(PORTD, CLK_DIO);
        cbi(PORTD, CLK_DIO);
    }
}

// Writes a digit to a certain segment. Segment 0 is the leftmost.
void writeNumberToSegment(uint8_t segment, uint8_t value) {
    cbi(PORTD, LATCH_DIO);
    shift(SEGMENT_MAP[value], MSBFIRST);
    shift(SEGMENT_SELECT[segment], MSBFIRST);
    sbi(PORTD, LATCH_DIO);
}

// Writes a number between 0 and 9999 to the display. To be used in a loop...
void writeNumber(int number) {
    if (number < 0 || number > 9999) return;
    writeNumberToSegment(0, number / 1000);
    writeNumberToSegment(1, (number / 100) % 10);
    writeNumberToSegment(2, (number / 10) % 10);
    writeNumberToSegment(3, number % 10);
}

void writeNumberAndWait(int number, int delay) {
    if (number < 0 || number > 99) return;

    int tens = number / 10;
    int units = number % 10;

    for (int i = 0; i < delay / 10; i++) {
        writeNumberToSegment(2, tens);
        _delay_ms(5);
        writeNumberToSegment(3, units);
        _delay_ms(5);
    }
   // writeCharToSegment(3,' ');
}

void write4NumberAndWait(int number, int delay) {
    if (number < 0 || number > 9999) return;
    for (int i = 0; i < delay / 20; i++) {
        writeNumberToSegment(0, number / 1000);
        _delay_ms(5);
        writeNumberToSegment(1, (number / 100) % 10);
        _delay_ms(5);
        writeNumberToSegment(2, (number / 10) % 10);
        _delay_ms(5);
        writeNumberToSegment(3, number % 10);
        _delay_ms(5);
    }
}

const uint8_t CHAR_MAP[] = {
    0x88, // A:  10001000
    0x83, // B:  10000011
    0xC6, // C:  11000110
    0xA1, // D:  10100001
    0x86, // E:  10000110
    0x8E, // F:  10001110
    0xC2, // G:  11000010
    0x8B, // H:  10001011
    0xF9, // I:  11111001
    0xE1, // J:  11100001
    0x8B, // K:  10001011 
    0xC7, // L:  11000111
    0xAA, // M:  10101010 
    0xAB, // N:  10101011 
    0xC0, // O:  11000000
    0x8C, // P:  10001100
    0x98, // Q:  10011000 
    0xAC, // R:  10101100 
    0x92, // S:  10010010
    0x87, // T:  10000111
    0xC1, // U:  11000001
    0xC1, // V:  11000001
    0xD5, // W:  11010101 
    0x9B, // X:  10011011 
    0x91, // Y:  10010001
    0xA4,  // Z:  10100100 
    0xFF //' '
};

void writeCharToSegment(uint8_t segment, char character) {
    cbi(PORTD, LATCH_DIO);
    shift(CHAR_MAP[character - 65], MSBFIRST);
    shift(SEGMENT_SELECT[segment], MSBFIRST);
    sbi(PORTD, LATCH_DIO);
}

void writeCharacter(char character) {
    if (character >= 'A' && character <= 'Z') { 
        uint8_t segmentIndex = 2; 
        writeCharToSegment(segmentIndex, character);
    }
}

void writeCharacterAndWait(char character, int delay) {
    if (character >= 'A' && character <= 'Z') {
        uint8_t segmentIndex = 1; 
        for (int i = 0; i < delay / 20; i++) {
            writeCharToSegment(segmentIndex, character);
            _delay_ms(100);
        }
    }
}

// Blanks a certain segment. Segment 0 is the leftmost.
void blankSegment(uint8_t segment) {
    cbi(PORTD, LATCH_DIO);
    shift(0xFF, MSBFIRST);
    shift(SEGMENT_SELECT[segment], MSBFIRST);
    sbi(PORTD, LATCH_DIO);
}


