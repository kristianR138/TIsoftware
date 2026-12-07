#include <Arduino.h>
#include "SPIslave.h"

float value; // analog read value
// byteArray wijst naar de eerste byte van de 4 byte float van value. byteArray maakt geen nieuwe copie hiervan.
// van je bv. byteArray[2] doet dan haalt het de derde byte van de float vandaan
uint8_t *byteArray = (uint8_t *)&value;

void myFunc() {
  for (uint8_t i = 0; i < sizeof(value); i++) { // hier kan je geen sizeof(byteArray) doen sinds byte array geen wijzer is zonder een reflectie
                                                // op de grootte ervan
    SPIslave.transfer(byteArray[i]);
  }
}


void setup() {
  SPIslave.begin(myFunc); // elke keer dat keer dat er een input benodigd is word myFunc geactiveerd
}

void loop() {
  value = (float)analogRead(A2) / 1023.0f * 3.3; // Hier moet je A2 inplaatsvan PB3 lezen anders geeft tie je geen goede analoge waarde
  SPIslave.sleep(); // nu wacht de ATtiny totdat die geroept wordt
}