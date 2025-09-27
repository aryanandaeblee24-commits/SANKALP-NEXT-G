#include <SPI.h>
#include <LoRa.h>

// LoRa pins
#define LORA_SCK 5
#define LORA_MISO 19
#define LORA_MOSI 27
#define LORA_SS 18
#define LORA_RST 14
#define LORA_DIO0 26
#define LORA_BAND 433E6

int officerID = 1;

// Button pins
#define BTN1 32
#define BTN2 33
#define BTN3 25

void setup() {
  Serial.begin(115200);

  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(LORA_BAND)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }

  Serial.println("LoRa Transmitter with 3 SOS buttons ready!");
}

void loop() {
  if (digitalRead(BTN1) == LOW) {
    sendSOS(1);
    delay(500); // debounce
  }
  if (digitalRead(BTN2) == LOW) {
    sendSOS(2);
    delay(500);
  }
  if (digitalRead(BTN3) == LOW) {
    sendSOS(3);
    delay(500);
  }
}

void sendSOS(int btnNumber) {
  String message = "Officer " + String(officerID) + " pressed SOS" + String(btnNumber);
  Serial.println("Sending: " + message);
  LoRa.beginPacket();
  LoRa.print(message);
  LoRa.endPacket();
}
