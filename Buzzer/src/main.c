#include <avr/io.h>
#include <usart.h>
#define __DELAY_BACKWARD_COMPATIBLE__
#include <util/delay.h>
#include <buzzerLib.h>
//DURATION IS IN MILLISECONDS
#define DURATION 150

//FREQUENCIES OF THE NOTES
#define C5 523.250
#define D5 587.330
#define E5 659.250
#define F5 698.460
#define G5 783.990
#define A5 880.00
#define B5 987.770
#define C6 1046.500
#define C 16.50
#define D 18.35
#define E 20.60
#define F 21.83
#define G 24.50



int main()
{
initUSART();
float frequencies[] = { C5, D5, E5, F5, G5, A5, B5, C6 }; //do-re-mi...
enableBuzzer();
while(1){
for ( int note = 0; note < 8; note++ )
 {
  playTone( frequencies[note], DURATION );
  printf( "Period: %d\n", (int) frequencies[ note ] );
  _delay_ms( DURATION ); 
 }}
return 0;


// float frequencies[] ={ C,D,E,C};
// float frequencies1[] ={ E,F,G};

// enableBuzzer();
// for (int i = 0; i < 2; i++){ 
//   for (int note  = 0; note < 4; i++){
//   playTone(frequencies[note],DURATION);
//    printf( "Period: %d\n", (int) frequencies[ note ] );
//    _delay_ms( DURATION ); 
 
//    };
    
//  };
//  disableBuzzer();


// //  for (int i  = 0; i < 4; i++)
// // {
// //   playTone(frequencies1[i],DURATION);
// //    printf( "Period: %d\n", (int) frequencies[ i ] );
// //    _delay_ms( DURATION ); 

// // }


 };


