#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>

#define MAX 5
#define SEVENFOLD(x) ((x)*7)

int main()
{
  initUSART();

  printf("%d\n", SEVENFOLD(4));

 int array1 [MAX]; 


printf("Content of array : \n");
printArray(array1);
}

 void printArray ( int array[]){
    for (int i = 0; i < MAX; i++){
       array[i] =  SEVENFOLD(i);
   printf ( "Address : %p has value %d\n",&array[i],array[i]);
  }
  

}
