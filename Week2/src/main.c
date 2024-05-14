#include <util/delay.h>
#include <avr/io.h>
#include <led.h>

void fadedLed(int led, int percentage, int ms_duration){
  int on_time ;
  int off_time;
   
 on_time = percentage*10;
 off_time= 1000-on_time;


for(int i = 0 ;i <ms_duration;i++)
{   lightUpLed(0);
    _delay_us(10);
    lightDownLed(0);
    _delay_us(990);}
}

int main()
{
  enableLed(3);
  lightUpLed(3);

  while (1){
 
    fadedLed(3,5,1000);
    fadedLed(2,10,1000);
    _delay_ms(1000);


  }
  

}