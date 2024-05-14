#include <util/delay.h>
#include <avr/io.h>
#define NUMBER_OF_BUTTONS 3
void enableButton(int button) {
    if (button < 0 || button > NUMBER_OF_BUTTONS - 1) return;
   DDRC &= ( 1 << PC1 +button);
}


int buttonPushed(int button) {
    if (button < 0 || button > NUMBER_OF_BUTTONS - 1) return ;
    if((PINC &(1 << PC1+ button))==0){
        return 1;
    }else{
        return 0;
    }
}


int buttonReleased(int button) {
    if (button < 0 || button > NUMBER_OF_BUTTONS - 1) return 0;
    if((PINC &(1 << PC1 + button))==0){
         return 0;
         }
           else{
        return 1;
}
}