#include <stdio.h>
#include <string.h>
#include <stdlib.h>

 #include <usart.h>

typedef struct {
  char make[19];
  char model[20];
  int year; 

} CAR;


int main(){
   initUSART();

  // CAR car1 = {"Ford", "Mustang", 1963}; 
  // CAR car1Copy = car1;

  // car1.year = 2003; 
  // strcpy(car1.model, "Bone");
  // printf("Brand name: %s, Model: %s, Year: %d\n", car1Copy.make, car1Copy.model, car1Copy.year);
  // printf("Size of my car: %zu\n", sizeof(CAR)); 

//   ///array
// #define SIZE 3
//   CAR cars[SIZE] ={
//      { "Ford","Mustag",1963},
//      {"Ferrari","250 Testarossa",1957},
//      {"Jaguar","E-type Series",1961}};
  
//    printf("Brand name: %s, Model: %s, Year: %d\n", cars[0].make, cars[0].model, cars[0].year);
//    printf("Brand name: %s, Model: %s, Year: %d\n", cars[1].make, cars[1].model, cars[1].year);
//    printf("Brand name: %s, Model: %s, Year: %d\n", cars[2].make, cars[2].model, cars[2].year);
//   printf("The size of one record is %d ",sizeof(cars[2]));
//   printf("The size of all records is %d \n ",sizeof(cars));

//   for (size_t i = 0; i < SIZE; i++)
//   {
//     printf("Brand name: %s, Model: %s, Year: %d\n", cars[i].make, cars[i].model, cars[i].year);
//   }
  
   CAR* cars[3] = {NULL};
    
   for(int i = 0; i < 3; i++) {
   cars[i] = malloc (sizeof(CAR));
        if (cars[i] == NULL) {
            printf(stderr, "Memory allocation failed\n");
           return 1;
        }
  }
    strcpy(cars[0]->make, "Ferrari");
    strcpy(cars[0]->model, "250 Testarossa");
    cars[0]->year = 2020;

    strcpy(cars[1]->make, "Ford");
    strcpy(cars[1]->model, "Mustag");
    cars[1]->year = 2018;

  

    strcpy(cars[2]->make, "Jaguar");
    strcpy(cars[2]->model, "E-type Series");
    cars[2]->year = 2022;


  for (size_t i = 0; i < 3; i++)
  {
  //   printf("Brand name: %s, Model: %s, Year: %d\n", cars[i]-> make, cars[i]-> model, cars[i]-> year);
  // }
  };

