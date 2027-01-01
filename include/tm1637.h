#ifndef TM1637_H
#define TM1637_H
#include <Arduino.h>

//Communication setting between ESP32-TM1637
#define TM1637_CLK 18 //It's been set for esp32 wroom 32-u 's GPIO pins
#define TM1637_DIO 19

//
//      A
//     ---
//  F |   | B
//     -G-
//  E |   | C
//     ---
//      D

//Segment settings
#define SEG_A   0b00000001 
#define SEG_B   0b00000010  //DP G F E D C B A 
#define SEG_C   0b00000100
#define SEG_D   0b00001000
#define SEG_E   0b00010000
#define SEG_F   0b00100000
#define SEG_G   0b01000000
#define SEG_DP  0b10000000


#define tm1637_Command1     0x40    //Data command setting
#define tm1637_Command2     0xC0    //Address command setting 
#define tm1637_Display_ON   0x88    // Display On address


//GRID-DIGIT ADDRESSES
#define tm1637_COH          0xC0
#define tm1637_C1H          0xC1
#define tm1637_C2H          0xC2
#define tm1637_C3H          0xC3

//INITIALIZATION
void tm1637_init(); //tm1637 initialization

//COMMUNICATION SETTINGS
void tm1637_start(); //start communication with esp32
void tm1637_stop(); //stop communication with esp32

//SEND BYTE SETTINGS
void tm1637_send_byte(uint8_t data);// set data,address or display commands

//ACKNOWLEDGEMENT 
bool tm1637_read_ack(); //acknowledgement of data receipt

//4 DIGIT 7-SEGMENT DISPLAY BRIGHTNESS SETTINGS
void tm1637_set_brightness(uint8_t brightness);

//DISPLAY DATA 
void tm1637_display(uint8_t digits[4], bool dp);



#endif

