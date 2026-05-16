#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int LED_PIN = 13; 
LiquidCrystal_I2C lcd(0x27, 16, 2); 

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("System Ready");

  lcd.init();           // Initialisation de l'écran
  lcd.backlight();      // Allume la lumière de fond
  
}

void loop() {
  delay(4000);
  lcd.setCursor(0, 0); 
  lcd.print("Bonjour maman");
  delay(2000);
  lcd.setCursor(0, 1);
  lcd.print("Je veux savoir");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("A quelle heure");
  lcd.setCursor(0, 1);
  lcd.print("on soupe?");
  delay(10000);
}

