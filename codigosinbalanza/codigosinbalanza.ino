#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ============================================================
//                  DECLARACIÓN DE VARIABLES GLOBALES
// ============================================================

// --- Sensores infrarrojos ---
int sensorRampa = 8;
int sensor1 = 9;
int sensor2 = 10;

// --- Pines del motor ---
int speedPin = 11;
int dirPin1  = 12;
int dirPin2  = 13;
int speedMotor = 70;

// --- Bomba de agua ---
int pumpPin = 7;

// --- Pantalla OLED ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ============================================================
//                         FUNCIONES
// ============================================================

void activarMotor() {
  digitalWrite(dirPin1, LOW);
  digitalWrite(dirPin2, HIGH);
  analogWrite(speedPin, speedMotor);
  Serial.println("Motor activado");
}

void desactivarMotor() {
  digitalWrite(dirPin1, LOW);
  digitalWrite(dirPin2, LOW);
  analogWrite(speedPin, 0);
  Serial.println("Motor desactivado");
}

void activarBomba() {
  digitalWrite(pumpPin, HIGH);
  Serial.println("Bomba ACTIVADA");
}

void desactivarBomba() {
  digitalWrite(pumpPin, LOW);
  Serial.println("Bomba DESACTIVADA");
}

// ============================================================
//                    CONFIGURACIÓN DE CADA MODULO
// ============================================================
void setup() {
  Serial.begin(9600);
  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);
  pinMode(sensorRampa, INPUT);

  pinMode(speedPin, OUTPUT);
  pinMode(dirPin1, OUTPUT);
  pinMode(dirPin2, OUTPUT);
  pinMode(pumpPin, OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Error al inicializar la pantalla OLED"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(20, 30);
  display.println("Iniciando...");
  display.display();
  delay(2000);
}

// ============================================================
//                           BUCLE PRINCIPAL
// ============================================================
void loop() { 
  int estado1 = digitalRead(sensor1); 
  int estado2 = digitalRead(sensor2); 
  int estadoRampa = digitalRead(sensorRampa);

  bool detecta1 = (estado1 == LOW);
  bool detecta2 = (estado2 == LOW);
  bool detectaRampa = (estadoRampa == LOW);

  String mensaje;

  if (detectaRampa) {  
    mensaje = "En rampa";
    activarMotor();
    delay(10000);
    desactivarMotor();
     
  }
  else if (!detecta1 && !detecta2) { 
    mensaje = "Esperando...";
     
  }
  else if (!detecta1 && detecta2) {
    mensaje = "Tamanio 2";
    activarBomba();
    delay(5000);
    desactivarBomba();
    
  }
  else if (detecta1 && !detecta2) {
    mensaje = "Tamanio 1";
    activarBomba();
    delay(2500);
    desactivarBomba();
   
  }
  else if (detecta1 && detecta2) {
    mensaje = "Tamanio 2";
    activarBomba();
    delay(5000);
    desactivarBomba();
 
  }

  
  Serial.println(mensaje);

  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.println(mensaje);
  display.display();

  delay(600);
}
