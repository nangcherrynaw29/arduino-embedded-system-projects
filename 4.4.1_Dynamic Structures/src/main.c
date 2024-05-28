// #include <avr/io.h>
// #include <stdlib.h>
// #include <usart.h>
// #include <util/delay.h>
// #include <string.h>

// typedef struct
// {
//     int value;
//     char* suit; // Changed to pointer
// } CARD;

// void fullDeck(CARD* deck)
// {
//     char suits[4][10] = { "hearts","diamonds","spades","clubs" };
//     int index;
//     for (int i = 0; i < 4; i++)
//     {
//         for (int j = 0; j < 13; j++)
//         {
//             index = (i * 13) + j;
//             deck[index].value = (j + 1);
//             deck[index].suit = (char*)malloc(strlen(suits[i]) + 1); // Allocate memory for suit
//             strcpy(deck[index].suit, suits[i]); // Copy suit name
//         }
//     }
// }

// void showCard(CARD* theCard)
// {
//     switch (theCard->value)
//     {
//         case 1:
//             printf("ace of %s", theCard->suit);
//             break;
//         case 11:
//             printf("jack of %s", theCard->suit);
//             break;
//         case 12:
//             printf("queen of %s", theCard->suit);
//             break;
//         case 13:
//             printf("king of %s", theCard->suit);
//             break;
//         default:
//             printf("%d of %s", theCard->value, theCard->suit);
//     }
// }

// CARD* drawCard(CARD deck[])
// {
//     int randm = rand() % 52;
//     return &deck[randm]; // Return pointer to random card
// }

// int main()
// {
//     initUSART();
//     CARD* deck = (CARD*)calloc(52, sizeof(CARD)); // Use calloc to allocate memory for deck
//     fullDeck(deck);

//     for (int i = 0; i < 10; i++)
//     {
//         CARD* card = drawCard(deck); // Change card to pointer
//         showCard(card); // Change card to pointer
//         printf("\n");
//     }

//     for (int i = 0; i < 52; i++)
//     {
//         free(deck[i].suit); // Free memory for suit of each card
//     }
//     free(deck); // Free memory for deck

//     return 0;
// }
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int gardenPlot;
} VEGETABLE;

int main() {
    VEGETABLE* ptrArray[6];
    char data[6][15] = {"chives", "leek", "onion", "carrots", "parsnip", "red cabbage"};

    for (int i = 0; i < 6; i++) {
        ptrArray[i] = malloc(sizeof(VEGETABLE));
        ptrArray[i]->name = malloc(strlen(data[i]) + 1);
        strcpy(ptrArray[i]->name, data[i]);
        ptrArray[i]->gardenPlot = i + 1; // corrected syntax here
    }

    

    return 0;
}

