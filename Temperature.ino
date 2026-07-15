#include "DHT.h"
#include <LiquidCrystal_I2C.h>

#define D_pin 2
#define d_type DHT11

DHT dht(D_pin,d_type);
LiquidCrystal_I2C lcd(0x27, 16,2);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();

}

void loop() {
  // put your main code here, to run repeatedly:
  float humidity = dht.readHumidity();
  float temperature_c=dht.readTemperature();
  float temperature_f= dht.readTemperature(true);
  float temperature_k= temperature_c + 273.15;

  if(isnan(humidity)|| isnan(temperature_c)){
    Serial.println("Error reading data!");
    return;
  }

    // Output data to the serial monitor
  Serial.print("Temperature: ");
  Serial.print(temperature_c);
  Serial.print("°C, ");
  Serial.print(temperature_f);
  Serial.print("°F, ");
  Serial.print(temperature_k);
  Serial.println("K");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println("%");
  delay(2000); // Delay between readings
lcd.setCursor(0,0);
lcd.print("Temperature= ");
lcd.print(temperature_c);
lcd.setCursor(0,1);
lcd.print("Humidity= ");
lcd.print(humidity);
  delay(2000);
}
