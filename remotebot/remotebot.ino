//Pablo Arrieumerlou
//2025.03.04

/************************
Code on the robot that controls his movement and communication
************************/
#include <VirtualWire.h> //Telecommunication library

enum direction {
  stay = 0x00,
  forward = 0x02,
  backward = 0x04
};

enum turn {
  center = 0x00,
  left = 0x10,
  right = 0x20,
};


#define ENABLE1 5
#define DIR1A 3
#define DIR1B 4

#define ENABLE2 8
#define DIR2A 6
#define DIR2B 7

int i;
 
void setup() {
  //---set pin direction
  pinMode(ENABLE1,OUTPUT);
  pinMode(DIR1A,OUTPUT);
  pinMode(DIR1B,OUTPUT);
  pinMode(ENABLE2,OUTPUT);
  pinMode(DIR2A,OUTPUT);
  pinMode(DIR2B,OUTPUT);
  
  Serial.begin(9600);	// Debugging only
    Serial.println("setup");
    vw_set_rx_pin(12);//connect the receiver data pin to pin 12
  vw_set_ptt_inverted(true); // Required for DR3100
  vw_setup(2000);
  vw_rx_start();  
}

void loop() {
    uint8_t buf[VW_MAX_MESSAGE_LEN];
    uint8_t buflen = VW_MAX_MESSAGE_LEN;
    
    if (vw_get_message(buf, &buflen)) // Non-blocking
    {
      Serial.print("received:");
      Serial.println((int)buf[1]);
      digitalWrite(13, true);
          // Message with a good checksum received, dump it.
      if (buf[0] == (uint8_t)0xff){
        switch((byte)buf[1]){
          case forward:
            move(true, 10);
            Serial.println("forward");
            break;
          case backward:
            move(false, 10);
            Serial.println("backward");
            break;
          default:
            break;
        }
        delay(300);
      }
      digitalWrite(13, false);
    }
}

void move(bool fw, int mseconds) {
    digitalWrite(ENABLE1,HIGH);
    digitalWrite(ENABLE2,HIGH);

    turn_left(fw);
    turn_right(fw);

    digitalWrite(ENABLE1,LOW);
    digitalWrite(ENABLE2,LOW);
}

void turn(int angle, bool fixed){
    if (angle == 0) return;
    digitalWrite(ENABLE1,HIGH);
    digitalWrite(ENABLE2,HIGH);

    if (angle > 0){
      turn_left(true);
      if (fixed) turn_right(false);
    }
    else {
      turn_right(true);
      if (fixed) turn_left(false);
    }
    
    digitalWrite(ENABLE1,LOW);
    digitalWrite(ENABLE2,LOW);
}

void turn_left(bool forward){
    digitalWrite(DIR1A,HIGH ^ !forward);
    digitalWrite(DIR1B,LOW ^ !forward);
}
void turn_right(bool forward){
    digitalWrite(DIR2A,HIGH ^ !forward);
    digitalWrite(DIR2B,LOW ^ !forward);
}
   
