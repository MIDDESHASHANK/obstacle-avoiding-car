#include <Servo.h>
#define IN1 9
#define IN2 10
#define IN3 3
#define IN4 4
#define ENA 5
#define trans 6
#define resev 7
int k;
int u;
Servo h;
int y;
int l;
void setup() {
pinMode(IN1,OUTPUT);
pinMode(IN2,OUTPUT);
pinMode(trans,OUTPUT);
pinMode(resev,INPUT);
h.attach(11);
}
void loop() {
long duration;
float distance;
digitalWrite(trans,LOW);
delayMicroseconds(2);
digitalWrite(trans,HIGH);
delayMicroseconds(10);
digitalWrite(trans,LOW);
duration=pulseIn(resev,HIGH);
distance=(duration*0.0343)/2;
for(l=0;l<254;l++){
analogWrite(ENA,l);
}
if(distance<=10){
for(u=0;u<145;u++){
    h.write(u);
    delay(5);
}
for(u=145;u>=0;u--){
    h.write(u);
    delay(5);
}
for(y=254;y>=0;y--){
analogWrite(ENA,0);
delay(10);
}
delay(50);
digitalWrite(IN1,HIGH);
digitalWrite(IN2,LOW);
digitalWrite(IN3,HIGH);
digitalWrite(IN4,LOW);
delay(10);
}
if(distance==0){
h.write(0);
delay(10);
digitalWrite(IN1,LOW);
digitalWrite(IN2,HIGH);
digitalWrite(IN3,LOW);
digitalWrite(IN4,HIGH);
delay(50);
}
}
