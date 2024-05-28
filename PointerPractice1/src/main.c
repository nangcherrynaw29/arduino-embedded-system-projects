             //2.7.2 Pointers Practice///

// #include <stdio.h>
// #include <usart.h>

// // Function declaration
// void printArray(int array[]);

// // Macro definition
// #define MAX 5
// #define SEVENFOLD 7
// // Function definition
// void printArray(int array[]) {
//     for (int i = 0; i < MAX; i++) {
//         int *value = &array[i];
//         printf("Address : 0x%x has a value : %d \n", (unsigned int)value, *value);
//     }
// }

// void printArray7FOLD(int array[]) {
//     for (int i = 0; i < MAX; i++) {
//         int multipliedValue = array[i] * SEVENFOLD;
//         int *value = &multipliedValue;
//         printf("Address : 0x%x has a value : %d \n", (unsigned int)value, *value);
//     }
// }

// int main() {
//     initUSART();
//     int array[MAX] = {1,2,3,4,5}; // Initialize array with all elements set to 0
//     printf("Content of array:\n");
//     printArray(array);
//     printArray7FOLD(array);
//     return 0;
// }

                              ///String 2//

// #include <stdio.h>
// #include <usart.h>
// #include <string.h>

// char arr[] = { 'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd', '!', '\0' } ;

// void arrchar1(char *arr, int pos)
// {
//   printf("[%d]: %c\n", pos, arr[pos] );
// }

// void arrchar2(char *arr, int pos)
// {
  
//   printf("[%d]: %c\n", pos, *(arr+pos));
// }
// ///Note : *arr will not give the whole array , but the first element of the array.
// int main()
// {
//   initUSART();
//   printf("size of arr: %d\n", (int) sizeof(arr));
//   arrchar1(arr, 6);
//   arrchar2(arr, 6);
//   return 0;
// }  
//  size of arr: 13
//   [6]: W


                    ////Stringpractice3//
#include <stdio.h>
#include <usart.h>
#include <string.h>
 #define MAX 5
void printFirstLetters(char array[10][MAX+1]){
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 1; j++)
        {
            printf("%c",array[i][j]);
        }
        
    }
}

void printLastLetters(char array[10][MAX+1]){
    for (int i = 0; i < 10; i++) {
        // for (int j = strlen(array[i]) - 2; j >= 0; j--) {
            printf("%c", array[i][strlen(array[i]) - 1]);
       // }
    }
}

char* searchShortestName(char array[10][MAX+1]) {
    int shortestLength = MAX + 1; // Initialize shortest length to maximum possible length
    char* shortestName = NULL; // Initialize pointer to shortest name to NULL

    for (int i = 0; i < 10; i++) {
        int nameLength = strlen(array[i]);
        if (nameLength < shortestLength) {
            shortestLength = nameLength;
            shortestName = array[i];
        }
    }

    return shortestName;
}

int main(){
    initUSART();
    char names[10][MAX+1] = {"Moe", "Larry", "Curly", "Viki", "Bro", "Lucy", "Naing", "Oo", "Hlain","Sis"};
    printFirstLetters(names);
    printLastLetters(names);
    char* smallest = searchShortestName(names);
    printf(smallest);
}

    


