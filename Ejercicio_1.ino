//Bruno Rodriguez
#include <HardwareSerial.h>


const int RX1_PIN = 16;
const int TX1_PIN = 17;   // no usamos retorno a UART0

const int led1 = 25, led2 = 26, led3 = 27;

HardwareSerial MySerial(1);

void setup() {
  
  Serial.begin(115200);                          // UART0 (USB)
  MySerial.begin(115200, SERIAL_8N1, RX1_PIN, TX1_PIN); // UART1
  
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT); 
  pinMode(led3, OUTPUT);
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW); 
  digitalWrite(led3, LOW);
}

void loop() { 
  //transmisor
  while (Serial.available()) {
    char c = (char)Serial.read();
    Serial.write(c);   // lo escribimos para que salga por TX0
  }

  // Receptor
  while (MySerial.available()) {
    char c = (char)MySerial.read();
    if      (c == '1' || c== '2' || c == '3') { 
      digitalWrite(led1, HIGH); 
      digitalWrite(led2, HIGH);  
      digitalWrite(led3, HIGH);}
    else               { 
      digitalWrite(led1, LOW);  
      digitalWrite(led2, LOW);  
      digitalWrite(led3, LOW);  }
  }
}
