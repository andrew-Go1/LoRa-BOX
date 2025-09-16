#include <SPI.h>
#include <LoRa.h>

const int ledPin = 13;
String receivedData = "";

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  Serial.begin(115200);
  while (!Serial);
  
  if (!LoRa.begin(869E6)) { // Частота 869 МГц
    Serial.println("LoRa init failed!");
    while (1);
  }
  
  // Синхрослово ДОЛЖНО совпадать с передатчиком!
  LoRa.setSyncWord(0xF3);
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  
  Serial.println("Receiver ready");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  
  if (packetSize) {
    receivedData = "";
    
    while (LoRa.available()) {
      receivedData += (char)LoRa.read();
    }
    
    float rssi = LoRa.packetRssi();
    float snr = LoRa.packetSnr();
    
    Serial.print("Received: ");
    Serial.println(receivedData);
    Serial.print("RSSI: ");
    Serial.println(rssi);
    Serial.print("SNR: ");
    Serial.println(snr);
    
    if (isDataValid(receivedData)) {
      Serial.println("Data integrity OK");
      blinkLED(3, 200);
    } else {
      Serial.println("Data integrity FAILED");
    }
  }
  
  delay(50);
}

bool isDataValid(String data) {
  if (data != "BUTTON_PRESSED") return false;
  return true;
}

void blinkLED(int count, int duration) {
  for (int i = 0; i < count; i++) {
    digitalWrite(ledPin, HIGH);
    delay(duration);
    digitalWrite(ledPin, LOW);
    if (i < count - 1) delay(duration); // Не ждать после последнего мигания
  }
}
