#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Configuration de l'écran LCD (Adresse 0x27, 16 colonnes, 2 lignes)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int radarPin = 2; // Pin OUT de l'ampli branchée sur D2

void setup() {
  // 1. Initialisation de la console de débogage (toujours pratique en arrière-plan)
  Serial.begin(115200);
  Serial.println("--- DEMARRAGE DU RADAR ---");

  // 2. Initialisation de l'écran LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();

  // Configuration de la pin du radar
  pinMode(radarPin, INPUT);
}

void loop() {
  // Mesure la durée de l'impulsion haute en microsecondes (timeout de 1 seconde)
  unsigned long duration = pulseIn(radarPin, HIGH, 1000000);

  float frequency = 0.0;
  float speedKmH = 0.0;

  // Si on détecte une impulsion (duration > 0)
  if (duration > 0) {
    // Calcul de la fréquence : Période (T) = 2 * duration (haute + basse)
    // Fréquence (Hz) = 1 / T
    frequency = 1000000.0 / (duration * 2.0);
    
    // Formule Doppler pour le HB100 : Hz / 19.49 = km/h
    speedKmH = frequency / 19.49;
  }

  // --- SECTION DÉBOGAGE CONSOLE ---
  Serial.print("Duree: ");
  Serial.print(duration);
  Serial.print(" us | Freq: ");
  Serial.print(frequency, 1);
  Serial.print(" Hz | Vitesse: ");
  Serial.print(speedKmH, 1);
  Serial.println(" km/h");

  // --- SECTION AFFICHAGE LCD (CHIFFRES UNIQUEMENT) ---
  lcd.setCursor(0, 0); // Aligné à gauche sur la première ligne
  
  if (speedKmH > 2.0) { // Filtre pour ignorer le bruit au repos
    lcd.print(speedKmH, 1); // Affiche juste le chiffre (ex: 24.3)
    lcd.print(" km/h           "); // Unités + espaces pour effacer les anciens chiffres
  } else {
    lcd.print("0.0 km/h        "); // Valeur par défaut au repos
  }

  // Un petit délai pour stabiliser l'affichage et la console
  delay(200);
}