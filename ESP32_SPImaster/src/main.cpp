#include <Arduino.h>
#include <SPI.h>
// deze zijn hier voor mij (behalve de SS pin natuurlijk)
#define SPI_SCK_PIN 18    
#define SPI_MISO_PIN 19   
#define SPI_MOSI_PIN 23   
#define SPI_SS_PIN 5      

// deze variablen worden gebruikt voor de print statements

int tryNumber = 0;
float result;

void setup() {
  // configuratie en het opstarten van Serial en SPI
  Serial.begin(115200);
  // SS pin moet high zodat de slaaf niet ineens praat
  pinMode(SPI_SS_PIN, OUTPUT);
  digitalWrite(SPI_SS_PIN, HIGH);
  SPISettings settings(100000, MSBFIRST, SPI_MODE0);
  SPI.begin();
  SPI.beginTransaction(settings);
}

void loop() {
  digitalWrite(SPI_SS_PIN, LOW); // SS pin laag zodat de slaaf terug praat
  delay(1); // deze delay is benodigd anders werkt tie nie
  byte recieved_data[4]; // 4 bytes 32 bits
  for (int j = 0; j < 4; j ++){  
    recieved_data[j] = SPI.transfer(0b01010101);// 01010101 is herkenbaar op een logic analyzer
  }
  digitalWrite(SPI_SS_PIN, HIGH); // SSpin back
  memcpy(&result, recieved_data, 4); // deze functie pakt een byte uit de recieved_data array direct uit de memory en stopt het in de geheugen van result
  // waarna de float result de binaire data naar een kommagetal
  Serial.print("Try: ");
  Serial.print(tryNumber);
  Serial.print(" Voltage: ");
  Serial.print(result);
  Serial.println("V");
  tryNumber++;
  delay(999);// 999 omdat de 1 ms aan het begin afgehaalt werd
}
 