#include <avr/io.h>
#include <stdio.h>
#include <usart.h>

void pow2(volatile int* a){
    *a= *a * *a;

}

int main(){
    int var = 5;
    initUSART();
    //calculate power 2 -> write as a function  3
     pow2(&var);
     
     printf(" Power 2 of 5 is %d ",var);
     return 0 ;
}