#include "tm1637.h"



static const uint8_t digitToSegment[10] =
{
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F  // 9


};

void tm1637_init(){
    pinMode(TM1637_CLK,OUTPUT); 
    pinMode(TM1637_DIO,OUTPUT);

    digitalWrite(TM1637_CLK,HIGH); 
    digitalWrite(TM1637_DIO,HIGH);

}

void tm1637_start(){
    digitalWrite(TM1637_CLK,HIGH); 
    digitalWrite(TM1637_DIO,HIGH);
    delayMicroseconds(5);

    digitalWrite(TM1637_DIO,LOW);
    delayMicroseconds(5);

    digitalWrite(TM1637_CLK,LOW);

}

void tm1637_stop(){
    digitalWrite(TM1637_CLK,LOW);
    digitalWrite(TM1637_DIO,LOW);
    delayMicroseconds(5);

    digitalWrite(TM1637_CLK,HIGH);
    delayMicroseconds(5);

    digitalWrite(TM1637_DIO, HIGH);
    delayMicroseconds(5);
}


void tm1637_send_byte(uint8_t data){  //Data is sent from the ESP32 to the TM1637; this applies to addresses, commands, and display data alike
    
    for(uint8_t i = 0 ;i < 8; i++){

        digitalWrite(TM1637_CLK,LOW);
        digitalWrite(TM1637_DIO, data & 0x01); //An AND operation and bit-shifting are used to read the 8-bit data one bit at a time
        delayMicroseconds(5);
        digitalWrite(TM1637_CLK,HIGH);
        delayMicroseconds(5);
        data >>= 1;
    }
}

bool tm1637_read_ack(){ // The part where the TM1637 acknowledges receipt of the 8-bit data sent from the ESP32

    digitalWrite(TM1637_CLK,LOW);
    pinMode(TM1637_DIO,INPUT);
    delayMicroseconds(5);

    digitalWrite(TM1637_CLK,HIGH);
    delayMicroseconds(5);

    bool ack = (digitalRead(TM1637_DIO) == LOW);
    digitalWrite(TM1637_CLK, LOW);
    pinMode(TM1637_DIO, OUTPUT);
    return ack;

}

void tm1637_set_brightness(uint8_t brightness){
    if(brightness > 7)
    {
        brightness = 7;
    }
    tm1637_start();
    tm1637_send_byte(tm1637_Display_ON | brightness);
    tm1637_stop();
}


void tm1637_display(uint8_t digits[4], bool dp){ //Displaying numbers, time, etc., on an 4 digit 7 segment display

    tm1637_start();
    tm1637_send_byte(tm1637_Command1);
    tm1637_read_ack();
    tm1637_stop();

    tm1637_start();
    tm1637_send_byte(tm1637_Command2);
    tm1637_read_ack();

    for(uint8_t i = 0; i<4 ; i++){
        uint8_t segment = digitToSegment[digits[i]];
        if(i == 1 && dp)
        {
            segment |= 0x80;
        }
        tm1637_send_byte(segment);
        tm1637_read_ack();
    
    }

    tm1637_stop();
    

}