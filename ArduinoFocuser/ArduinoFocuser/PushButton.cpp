// 
// 
// 

#include "PushButton.h"

PushButton::PushButton()
{
	buttonPin = -1;
	LEDPin = -1;
}

PushButton::PushButton(short _buttonPin, short _LEDPin)
{
	buttonPin = _buttonPin;
	LEDPin = _LEDPin;
	pinMode(buttonPin, INPUT);
	pinMode(LEDPin, OUTPUT);
}

PushButton::~PushButton()
{
}

void PushButton::refresh()
{
	debounce();
	setLED(pushed);
}

bool PushButton::isPushed()
{
	refresh();
	return pushed;
}

bool PushButton::isHeld()
{
	return held;
}

bool PushButton::debounce()
{
	if (buttonPin == -1) {
		return false;
	}
	unsigned long now = millis();
	int reading = digitalRead(buttonPin);

	// Non-blocking debounce: a new pin level is only accepted after it has
	// been stable for debounceTime milliseconds. Unlike the previous
	// delay()-based version, this is safe to call from an ISR context
	// (the encoder interrupt handlers poll the turbo button through here).
	if (reading != lastRawReading) {
		lastRawReading = reading;
		lastDebounceTime = now;
		return pushed;
	}
	if ((unsigned long)(now - lastDebounceTime) < (unsigned long)debounceTime) {
		return pushed;
	}

	// The reading has been stable for debounceTime ms - accept it.
	if (reading == HIGH) {
		pushed = true;
		if (lastButtonPushTime == 0) {
			lastButtonPushTime = now;
		} else if ((unsigned long)(now - lastButtonPushTime) > (unsigned long)heldThreshold) {
			held = true;
		}
	} else {
		pushed = false;
		held = false;
		lastButtonPushTime = 0;
	}
	return pushed;
}

void PushButton::setLED(bool _state)
{
	if (LEDPin == -1) {
		return;
	}
	lit = _state;
	if (lit) {
		analogWrite(LEDPin, defaultBrightness);
	} else {
		analogWrite(LEDPin, 0);
	}
}
