// PushButton.h

#ifndef _PUSHBUTTON_h
#define _PUSHBUTTON_h
#include "Arduino.h"

class PushButton {
public:
	PushButton();
	PushButton(short _buttonPin, short _LEDPin);
	~PushButton();
	virtual void refresh();
	bool isPushed();
	bool isHeld();
	bool debounce();
	void setLED(bool _state);

private:
	short buttonPin = 0, LEDPin = 0;
	bool pushed = false, held=false, lit=false, blink=false;
	volatile long lastButtonPushTime = 0;
	// Non-blocking debounce state (touched from both ISR and main-loop context):
	volatile int lastRawReading = LOW;          // last raw pin level seen
	volatile unsigned long lastDebounceTime = 0; // millis() timestamp of last level change
	int heldThreshold = 1 * 1000; // 2 Seconds
	uint8_t debounceTime = 30; // 50 milliseconds
	uint8_t defaultBrightness = 128;
};

#endif
