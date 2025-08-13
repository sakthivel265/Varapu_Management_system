#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// LCD Setup
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Change 0x27 to 0x3F if needed

// DHT11 Setup
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Sensor Pins
#define SOIL_SENSOR_1 A0
#define SOIL_SENSOR_2 A1
#define GAS_SENSOR A2

// Relay Pins
#define VALVE_RELAY 3
#define MOTOR_RELAY 4

void setup() {
    Serial.begin(9600);
    dht.begin();

    // LCD Setup
    lcd.begin(16, 2);  // For a 16x2 LCD display
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Smart Irrigation");
    lcd.setCursor(0, 1);
    lcd.print("  System Active  ");
    delay(2000);
    lcd.clear();

    // Pin Modes
    pinMode(SOIL_SENSOR_1, INPUT);
    pinMode(SOIL_SENSOR_2, INPUT);
    pinMode(GAS_SENSOR, INPUT);
    pinMode(VALVE_RELAY, OUTPUT);
    pinMode(MOTOR_RELAY, OUTPUT);

    digitalWrite(VALVE_RELAY, HIGH);  // Initially off
    digitalWrite(MOTOR_RELAY, HIGH);  // Initially off
}

void loop() {
    int soil1 = analogRead(SOIL_SENSOR_1);
    int soil2 = analogRead(SOIL_SENSOR_2);
    int gas = analogRead(GAS_SENSOR);
    float temp = dht.readTemperature();
    float humidity = dht.readHumidity();

    Serial.print("Soil 1: ");
    Serial.print(soil1);
    Serial.print(" | Soil 2: ");
    Serial.print(soil2);
    Serial.print(" | Gas: ");
    Serial.print(gas);
    Serial.print(" | Temp: ");
    Serial.print(temp);
    Serial.print("C | Humidity: ");
    Serial.print(humidity);
    Serial.println("%");

    // Display on LCD
    lcd.setCursor(0, 0);
    lcd.print("S1: "); lcd.print(soil1);
    lcd.setCursor(9, 0);
    lcd.print("S2: "); lcd.print(soil2);
    lcd.setCursor(0, 1);
    lcd.print("Gas: "); lcd.print(gas);
    
    // Soil Moisture Control
    if (soil1 < 400 || soil2 < 400) {  // Adjust threshold as needed
        digitalWrite(VALVE_RELAY, LOW);  // Open valve
    } else {
        digitalWrite(VALVE_RELAY, HIGH);  // Close valve
    }

    // Gas Sensor Control
    if (gas > 500) {  // Adjust threshold based on calibration
        digitalWrite(MOTOR_RELAY, HIGH);  // Turn off motor
    } else {
        digitalWrite(MOTOR_RELAY, LOW);  // Keep motor on
    }

    delay(2000);
}
