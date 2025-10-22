#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <HX711.h>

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

// --- Celda de carga HX711 ---
HX711 balanza;
const int DOUT = 4;   // Pin DATA del HX711
const int CLK = 5;    // Pin CLK del HX711
long pesoRaw = 0;     // Valor raw del peso sin calibrar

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

void leerPeso() {
  if (balanza.is_ready()) {
    pesoRaw = balanza.read();
    Serial.print("Peso raw: ");
    Serial.println(pesoRaw);
  } else {
    Serial.println("HX711 no encontrado");
  }
}

// ============================================================
//                    CONFIGURACIÓN DE CADA MODULO
// ============================================================
void setup() {
  Serial.begin(9600);
  
  // Configurar pines de sensores
  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);
  pinMode(sensorRampa, INPUT);

  // Configurar pines de actuadores
  pinMode(speedPin, OUTPUT);
  pinMode(dirPin1, OUTPUT);
  pinMode(dirPin2, OUTPUT);
  pinMode(pumpPin, OUTPUT);

  // Inicializar HX711
  Serial.println("Inicializando HX711...");
  balanza.begin(DOUT, CLK);
  balanza.set_scale();  // No se establece factor de calibración
  balanza.tare();       // Tare para establecer cero inicial
  
  // Inicializar pantalla OLED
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

  Serial.println("Sistema listo");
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

  // Leer peso en cada ciclo
  leerPeso();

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

  // Mostrar en pantalla OLED
  display.clearDisplay();
  display.setTextSize(1);
  
  // Mostrar mensaje principal
  display.setCursor(0, 0);
  display.setTextSize(2);
  display.println(mensaje);
  
  // Mostrar peso raw
  display.setTextSize(1);
  display.setCursor(0, 30);
  display.print("Peso raw: ");
  display.println(pesoRaw);
  
  // Mostrar estado de sensores
  display.setCursor(0, 45);
  display.print("S1:");
  display.print(detecta1 ? "ON " : "OFF");
  display.print(" S2:");
  display.print(detecta2 ? "ON " : "OFF");
  display.print(" R:");
  display.print(detectaRampa ? "ON" : "OFF");
  
  display.display();

  delay(600);
}
