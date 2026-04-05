#include <SoftwareSerial.h>
#include "DFRobotDFPlayerMini.h"
#include <Wire.h>
#include <Arduino.h>
#include <MrtDuino.h>

// --- DFPlayer y Bluetooth ---
SoftwareSerial mySoftwareSerial(10, 11); // RX, TX para DFPlayer
DFRobotDFPlayerMini myDFPlayer;

// --- Pines estándar ---
int led1 = 7;
int ledDog = 8;
int ledSound = 9;
int ledHeat = 6;
int tempPin = A0;

// --- MRTduino ---
MrtButton button1(1);        // Botón en puerto 1
MrtServo servo9;             // Servo en puerto 9

float temperatura = 0;

void setup() {
  // Pines de salida
  pinMode(led1, OUTPUT);
  pinMode(ledDog, OUTPUT);
  pinMode(ledSound, OUTPUT);
  pinMode(ledHeat, OUTPUT);
  pinMode(tempPin, INPUT);

  // Comunicación
  Serial.begin(9600);        // Monitor serial
  Serial1.begin(9600);       // Bluetooth (Leonardo)
  mySoftwareSerial.begin(9600); // DFPlayer

  // DFPlayer
  Serial.println("Inicializando DFPlayer...");
  if (!myDFPlayer.begin(mySoftwareSerial)) {
    Serial.println("Error al iniciar DFPlayer");
    while (true); // Se queda aquí si falla
  }
  myDFPlayer.volume(30); // Volumen al máximo

  // Espera para estabilizar
  delay(1000);
  // Posición inicial del servo (importante para evitar movimiento loco)
  servo9.runServoMotor(9, 0, 2);
}

void loop() {
  // --- Lectura de temperatura LM35 ---
  int valor = analogRead(tempPin);
  float voltaje = valor * (5.0 / 1023.0);
  temperatura = voltaje * 100.0; // LM35: 10 mV por grado

  if (temperatura > 80.0) {
    digitalWrite(ledHeat, HIGH);
  } else {
    digitalWrite(ledHeat, LOW);
  }

  // --- Botón para mover el servo ---
  if (button1.isPressed(0)) {
    Serial.println("Botón presionado: moviendo servo");
    servo9.runServoMotor(9, 90, 4);   // Gira a 90 grados
    delay(800);
    servo9.runServoMotor(9, 0, 4);    // Regresa a 0
    delay(800);
  }

  // --- Comandos Bluetooth ---
  if (Serial1.available()) {
    char comando = Serial1.read();

    if (comando == '1') {
      digitalWrite(led1, HIGH);
      Serial1.println("LED 1 encendido");
    } else if (comando == '0') {
      // Apaga todo
      digitalWrite(led1, LOW);
      digitalWrite(ledDog, LOW);
      digitalWrite(ledSound, LOW);
      digitalWrite(ledHeat, LOW);
      myDFPlayer.stop();
      Serial1.println("Todo apagado");
    } else if (comando == '3') {
      if (temperatura > 20.0) {
        digitalWrite(ledDog, HIGH);
        Serial1.println("Temperatura Alta, LED Dog encendido");
      } else {
        Serial1.println("Temperatura baja, LED Dog apagado");
      }
    } else if (comando == '4') {
      digitalWrite(ledDog, LOW);
    } else if (comando == '5') {
      digitalWrite(ledSound, HIGH);
      myDFPlayer.play(1); // Reproduce 0001.mp3
      Serial1.println("Sonido encendido");
    } else if (comando == '6') {
      digitalWrite(ledSound, LOW);
      myDFPlayer.stop();
      Serial1.println("Sonido apagado");
    }
  }

  delay(100); // Suaviza la lectura
}
