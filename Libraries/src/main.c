#include <led.h>
#include <util/delay.h>
#include <usart.h>

int main()
{   initUSART();
    for ( int i = 0; i < 4; i++ )
    {
        enableLed(i);
    }
    while (1)
    {   printf("Hello world\n");
        for ( int i = 0; i < 4; i++ )
        {
            lightUpLed(i);
            _delay_ms( 100 );
        }
        for ( int i = 0; i < 4; i++ )
        {
            lightDownLed(i);
            _delay_ms( 100 );
        }
    }
    return 0;
}