#include <Servo.h>

Servo zavora;
int trig = 11;
int echo = 12;

int zelena=10;
int cervena=6;
void setup() {
  zavora.attach(3);
  zavora.write(90);          // na začátku zavřeno
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(zelena,OUTPUT);
  pinMode(cervena,OUTPUT);
}

int zmerVzdalenost() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long cas = pulseIn(echo, HIGH);
  return cas * 0.034 / 2;
}

void loop() {
  int cm = zmerVzdalenost();

  if (cm > 0 && cm < 10) {
    zavora.write(0);         // otevřít
    digitalWrite(cervena,HIGH);
    digitalWrite(zelena, LOW);

    delay(3000); 
               // počkat, než auto projede
  } else {
    digitalWrite(zelena,HIGH);
    digitalWrite(cervena,LOW);
    zavora.write(90);  
        // zavřít
  }

  delay(200);
}
