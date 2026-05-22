#include <Servo.h>
#include <avr/wdt.h>

Servo servo1;  
Servo servo2;  
Servo servo3;  

#define electroiman 3 // Pin donde está conectado el electroimán

// Declaración de variables de posición
int posc1s1, posc1s2, posc1s3;
int posc2s1, posc2s2, posc2s3;
int posc3s1, posc3s2, posc3s3;
int posc4s1, posc4s2, posc4s3;
int posc5s1, posc5s2, posc5s3;
int posc6s1, posc6s2, posc6s3;

void setup() {
    Serial.begin(9600);
    
    wdt_disable();
    // Asignación de pines a los servos
    servo1.attach(9);  
    servo2.attach(10);  
    servo3.attach(11);  
    
    pinMode(electroiman, OUTPUT); 

    // Posición inicial de los servos
    servo1.write(0);
    servo2.write(0);
    servo3.write(0);

    // Apagar el electroimán al inicio
    analogWrite(electroiman, 0);
}

void loop() {
    // POSICIÓN 0
    posc1s1 = 0;
    posc1s2 = 2;
    posc1s3 = 0;

    // POSICIÓN 1
    posc2s1 = 0;
    posc2s2 = 90;
    posc2s3 = 0;

    // POSICIÓN 2
    posc3s1 = 90;
    posc3s2 = 90;
    posc3s3 = 0;

    // POSICIÓN 3
    posc4s1 = 90;
    posc4s2 = 40;
    posc4s3 = 0;

    // POSICIÓN 4
    posc5s1 = 30;
    posc5s2 = 90;
    posc5s3 = 0;

    //Posicion 5
    posc6s1 = 180;
    posc6s2 = 0;
    posc6s3 = 0;



    // POSICIÓN INICIAL
    analogWrite(electroiman, 255);
    delay(5000);
    servo1.write(posc1s1);
    servo2.write(posc1s2);
    servo3.write(posc1s3);
    delay(5000);

    // PRIMERA POSICIÓN
    //analogWrite(electroiman, 255);
    servo1.write(posc2s1);
    servo2.write(posc2s2);
    servo3.write(posc2s3);
    delay(10000);

    // SEGUNDA POSICIÓN
    servo1.write(posc3s1);
    servo2.write(posc3s2);
    servo3.write(posc3s3);
    delay(5000);

    // CUARTA POSICIÓN
    servo1.write(posc4s1);
    servo2.write(posc4s2);
    servo3.write(posc4s3);
    delay(1000);
    delay(5000);
    analogWrite(electroiman, 68);
    delay(5000);
    analogWrite(electroiman,255);
    delay(1000);

    //Quinta posicion
    servo1.write(posc6s1);
    servo1.write(posc6s1);
    servo1.write(posc6s1);
    delay(1000);
    analogWrite(electroiman,0);
    delay(5000);

        // Sexta POSICIÓN
    servo1.write(posc5s1);
    servo2.write(posc5s2);
    servo3.write(posc5s3);
    delay(3000);

}

