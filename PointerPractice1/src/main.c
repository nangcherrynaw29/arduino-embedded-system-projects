#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>

#define MAX(var) (sizeof(var));
 
 int main(){
  initUSART();
  char var = "sde";
  printf(int a = MAX(var));
 }