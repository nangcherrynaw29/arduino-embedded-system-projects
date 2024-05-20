 #include <string.h>
#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
#include <stdio.h>

#define MAX 7 
#define TotalC 10

char names[MAX][10] = {"Moe", "Larry", "Curly", "Cherry" , "Vitoria", "Dobisova","Tuffin"};


void printFirstLetters(char arr[MAX][TotalC]) {
   printf("First letter of name :");
    for (int i = 0; i < MAX; i++) 
     printf(" %c", arr[i][0]);
}
void printLastLetters(char arr[MAX][TotalC]) {
   printf("Last letter of name :"); 
    for (int i = 0; i < MAX; i++) 
     printf(" %c", arr[i][strlen(arr[i])-1]);
}


void searchShortestName(char arr[MAX][TotalC]) {
    
        char * shortestName = arr[0];
     for (size_t i = 0; i < MAX; i++)
     {
        if (strlen(arr[i])< strlen(shortestName))
        {
           shortestName = arr[i];
       } 
     }
     printf("%s",shortestName);
     
  
}

int main(){
  initUSART();
   printFirstLetters(names);
   printLastLetters(names);

   searchShortestName(names);
    
}


