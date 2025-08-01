//Pablo Arrieumerlou
//2025.03.04

/************************
Code on the remote that controls the instructions and communication
************************/
#include <VirtualWire.h>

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

const int SW_pin = 2;  // digital pin connected to switch output
const int X_pin = 0;   // analog pin connected to X output
const int Y_pin = 1;   // analog pin connected to Y output

void setup() {
  pinMode(SW_pin, INPUT);
  digitalWrite(SW_pin, HIGH);
  Serial.begin(9600);  // Debugging only
  Serial.println("setup");


  // Initialise the IO and ISR
  vw_set_ptt_inverted(true);  // Required for DR3100
  vw_setup(2000);             // Bits per sec
}

int horizontal = 512, vertical = 512;

void loop() {
  uint8_t buf[VW_MAX_MESSAGE_LEN];
  uint8_t buflen = VW_MAX_MESSAGE_LEN;
  byte move = 0x00;
  horizontal = analogRead(X_pin);
  vertical = analogRead(Y_pin);
  Serial.print("H:");
  Serial.println(horizontal);
  if (abs(horizontal - 512) > 100) {
    if (horizontal > 0) {
      move |= right;
    } else {
      move |= left;
    }
  }
  if (abs(vertical - 512) > 100) {
    if (vertical > 0) {
      move |= forward;
    } else {
      move |= backward;
    }
  }

  
  buf[0] = (uint8_t)0xff;
  buf[1] = (uint8_t)move;

  digitalWrite(13, true);  // Flash a light to show transmitting
  vw_send(buf, 2);
  vw_wait_tx();  // Wait until the whole message is gone
  digitalWrite(13, false);
  delay(20);
}
