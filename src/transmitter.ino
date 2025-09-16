#include <SPI.h>
#include <LoRa.h>

const int buttonPin = A1;        // Пин кнопки - PIN 15
const int ledPin = A0;           // Пин для подсветки - PIN 14

// Переменные для обработки кнопки с защитой от дребезга
bool buttonPressed = false;
bool lastButtonState = HIGH; // Начальное состояние кнопки (не нажата)
bool transmissionComplete = false;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;  // время антидребезга в мс

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  Serial.begin(115200);
  while (!Serial);
  
  if (!LoRa.begin(869E6)) { // Частота 869 МГц
    Serial.println("LoRa init failed!");
    while (1);
  }
  
  // ВАЖНО: синхрослово должно совпадать на передатчике и приёмнике!
  LoRa.setSyncWord(0xF3);
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  
  Serial.println("Transmitter ready");
}

void loop() {
  // Чтение текущего состояния кнопки
  int reading = digitalRead(buttonPin);
  
  // Защита от дребезга контактов
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  // Если состояние стабильно в течение debounceDelay
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // Если кнопка нажата (LOW) и ранее не была нажата
    if (reading == LOW && !buttonPressed) {
      buttonPressed = true;
      transmissionComplete = false;
      
      Serial.println("Button pressed - confirmed");
      blinkLED(2, 100);
      sendData();
    }
    
    // Если кнопка отпущена (HIGH) и ранее была нажата
    if (reading == HIGH && buttonPressed && transmissionComplete) {
      buttonPressed = false;
      Serial.println("Button released");
    }
  }
  
  lastButtonState = reading;
  delay(30); // Небольшая задержка для стабильности
}

void sendData() {
  Serial.println("Sending data...");
  
  LoRa.beginPacket();
  LoRa.print("BUTTON_PRESSED");
  LoRa.endPacket();
  
  Serial.println("Data sent");
  transmissionComplete = true;
}

void blinkLED(int count, int duration) {
  for (int i = 0; i < count; i++) {
    digitalWrite(ledPin, HIGH);
    delay(duration);
    digitalWrite(ledPin, LOW);
    if (i < count - 1) delay(duration); // Не ждать после последнего мигания
  }
}
