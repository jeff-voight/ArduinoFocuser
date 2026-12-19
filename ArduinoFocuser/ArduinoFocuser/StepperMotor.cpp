// 
// 
// 

#include "StepperMotor.h"

StepperMotor::StepperMotor()
{
}

StepperMotor::StepperMotor(short _rstPin, short _stepPin, short _dirPin, short _stepSizePin, Positioner * _positioner)
{
	rstPin = _rstPin;
	stepPin = _stepPin;
	dirPin = _dirPin;
	stepSizePin = _stepSizePin;
	positioner = _positioner;
  stepper = AccelStepper(1, _stepPin, _dirPin);
  stepper.setMaxSpeed(800);
  stepper.setAcceleration(200);
  
	pinMode(rstPin, OUTPUT);
	digitalWrite(rstPin, HIGH);
	pinMode(stepSizePin, OUTPUT);
  pinMode(stepSizePin, LOW);
}

StepperMotor::~StepperMotor()
{
}

void StepperMotor::refresh()
{
	// takeChange() reads and clears the pending change atomically. Using a
	// getChange()/setChange(0) pair here would drop encoder ticks that arrive
	// between the two calls (the ISR increments change while the main loop
	// runs, and setChange(0) would clobber them).
	change = positioner->takeChange();
  	long currentPosition = stepper.currentPosition()+change;
	if (change != 0) {
		stepper.runToNewPosition(currentPosition);
	}
  	positioner->setPosition(currentPosition);
}

bool StepperMotor::isMoving()
{
	return stepper.isRunning();
}

bool StepperMotor::disconnect()
{
	digitalWrite(rstPin, LOW);
	return true;
}
