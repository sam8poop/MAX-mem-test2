#include <Arduino.h>
#include <EEPROM.h>
uint8_t button_pin = A6;
uint8_t led_pins[6] = { A0,A1,A2,A3,A4,A5 };
uint8_t addr_pins[6] = { 8,9,10,11,12,13 };
uint8_t data_pins[6] = { 2,3,4,5,6,7 };

class pin {
public:
	uint8_t Pins[6] = {};
	pin(uint8_t pins[6], uint8_t mode = INPUT_PULLUP) {
		for (int i = 0; i < 6; i++) {
			Pins[i] = pins[i];
			pinMode(Pins[i], mode);
		}

	}
}Addr(addr_pins), Data(data_pins), Led(led_pins,OUTPUT);

void Write_B_to_leds(unsigned char Number = B101010);
uint8_t input(const pin& z);

unsigned long cmil;
void setup() {
	Serial.begin(115200);
	pinMode(button_pin, INPUT_PULLUP);
	// for (int i = 0;i < 6;i++) {
	// 	pinMode(led_pins[i], OUTPUT);
	// 	pinMode(addr_pins[i], INPUT_PULLUP);
	// 	pinMode(data_pins[i], INPUT_PULLUP);
	// }
}

void loop() {
	if (digitalRead(button_pin)) {cmil = millis();}
	
	uint8_t addr = input(Addr);
	if (!digitalRead(button_pin)) {
		if (millis() -cmil >= 3000) {
			Serial.println("EEPROM CLEARING/ZEROING");
			for (uint16_t i = 0 ;i < EEPROM.length();i++) {
				EEPROM.update(i,0);
			}
			Serial.println("EEPROM CLEARED/ZEROED"); //:3
			cmil = millis();
		}
		EEPROM.update(addr, input(Data));
	}
	Write_B_to_leds(EEPROM.read(addr));


}
void Write_B_to_leds(unsigned char Number) {
	for (int i = 5;i >= 0;i--) {
		digitalWrite(Led.Pins[i], Number % 2);
		Number /= 2;
	}
}
uint8_t input(const pin& z) {
	uint8_t input = 0;
	for (int i = 5;i >= 0;i--) {
		input |= !digitalRead(z.Pins[i]) << i;
	}
	return input;
}