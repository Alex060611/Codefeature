#include <LightSens.h>
#include <knopka.h>

LightSens ls(A0);
knopka b(11);


void in(){
  pinMode(11, INPUT);
  pinMode(13, INPUT);
  pinMode(12, OUTPUT);
  pinMode(10, OUTPUT);

}
void led(){
  digitalWrite(12, 1);
}
void ledoff(){
  digitalWrite(12, 0);
}

void setup() {
  // put your setup code here, to run once:
  in();
  Serial.begin(9600);
}
long int t;
long int f;
long int g;
int counter = 0;
void loop() {
  static bool flag = false;
  




  bool now = digitalRead(13); 
  static bool lastState = true;
  if (now and lastState && ls.getLight() < 300){
        delay(10);
        if (digitalRead(13)){
          lastState = false;
          led();
          counter += 1;
          f = millis();
          
          Serial.println(counter);
          if (counter >= 5){
            tone(10,100, 1000);
            counter = 0;
          }
          t = millis();
        }
      }
    if (now == 0 and lastState == false){
        lastState = true;
    }

    if (!digitalRead(13) and !flag){
        if (millis() - t > 5000){
          ledoff();
        }   
      }

  if (millis() - f >= 60000){
            counter = 0;
    }

  if (b.pressed()){
      
      flag = true;
      g = millis();
      led();
      
        // if (millis() - g > 30000){
      //   flag = true;
      //   g = millis();
      // }  
    }
    if (flag) {
      
      if (millis() - g > 30000){
        flag = false;
        g = millis();
        ledoff();
      }  
    }

}
