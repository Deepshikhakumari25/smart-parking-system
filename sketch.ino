#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Number of parking slots
const int SLOT_COUNT = 4;

// Parking slot sensors
const int trigPins[SLOT_COUNT] = {2, 4, 6, 8};
const int echoPins[SLOT_COUNT] = {3, 5, 7, 9};

// Entry sensor
const int entryTrig = 10;
const int entryEcho = 11;

// Exit sensor
const int exitTrig = 12;
const int exitEcho = 13;

// Slot 1 LED
const int ledPin = A1;

// Buzzer
const int buzzerPin = A0;

// Occupied distance threshold
const int OCCUPIED_DISTANCE = 20;


// ------------------------------------
// Read ultrasonic distance
// ------------------------------------
long readDistance(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0)
  {
    return 400;
  }

  return duration / 58;
}


// ------------------------------------
// Setup
// ------------------------------------
void setup()
{
  Serial.begin(9600);

  // LCD
  lcd.init();
  lcd.backlight();

  // Parking slot sensors
  for (int i = 0; i < SLOT_COUNT; i++)
  {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);

    digitalWrite(trigPins[i], LOW);
  }

  // Entry sensor
  pinMode(entryTrig, OUTPUT);
  pinMode(entryEcho, INPUT);

  // Exit sensor
  pinMode(exitTrig, OUTPUT);
  pinMode(exitEcho, INPUT);

  // LED
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  // Buzzer
  pinMode(buzzerPin, OUTPUT);

  // Startup message
  lcd.setCursor(0, 0);
  lcd.print("SMART PARKING");

  lcd.setCursor(0, 1);
  lcd.print("Initializing");

  delay(2000);

  lcd.clear();
}


// ------------------------------------
// Main loop
// ------------------------------------
void loop()
{
  int availableSlots = 0;

  // --------------------------------
  // Check all parking slots
  // --------------------------------
  for (int i = 0; i < SLOT_COUNT; i++)
  {
    long distance = readDistance(
      trigPins[i],
      echoPins[i]
    );

    Serial.print("Slot ");
    Serial.print(i + 1);
    Serial.print(": ");

    if (distance < OCCUPIED_DISTANCE)
    {
      Serial.println("OCCUPIED");
    }
    else
    {
      Serial.println("EMPTY");
      availableSlots++;
    }

    delay(80);
  }


  // --------------------------------
  // Slot 1 LED
  // --------------------------------
  long slot1Distance = readDistance(
    trigPins[0],
    echoPins[0]
  );

  if (slot1Distance < OCCUPIED_DISTANCE)
  {
    digitalWrite(ledPin, HIGH);
  }
  else
  {
    digitalWrite(ledPin, LOW);
  }


  // --------------------------------
  // Check Entry
  // --------------------------------
  long entryDistance = readDistance(
    entryTrig,
    entryEcho
  );

  if (entryDistance < OCCUPIED_DISTANCE)
  {
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("VEHICLE ENTRY");

    lcd.setCursor(0, 1);

    if (availableSlots > 0)
    {
      lcd.print("Slots Available");

      Serial.println("ENTRY DETECTED");
    }
    else
    {
      lcd.print("PARKING FULL");

      Serial.println("PARKING FULL");

      // Buzzer alert
      tone(buzzerPin, 1000, 500);
    }

    delay(1500);
  }


  // --------------------------------
  // Check Exit
  // --------------------------------
  long exitDistance = readDistance(
    exitTrig,
    exitEcho
  );

  if (exitDistance < OCCUPIED_DISTANCE)
  {
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("VEHICLE EXIT");

    lcd.setCursor(0, 1);
    lcd.print("Thank You!");

    Serial.println("EXIT DETECTED");

    delay(1500);
  }


  // --------------------------------
  // Normal LCD display
  // --------------------------------
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SMART PARKING");

  lcd.setCursor(0, 1);
  lcd.print("Free: ");
  lcd.print(availableSlots);
  lcd.print("/");
  lcd.print(SLOT_COUNT);

  Serial.print("Available Slots: ");
  Serial.print(availableSlots);
  Serial.println("/4");

  delay(1000);
}