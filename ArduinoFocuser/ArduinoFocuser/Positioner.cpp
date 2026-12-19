// This class is the base class for a focus positioner.
// 
// 

#include "Positioner.h"
#include <util/atomic.h>

// `change` is a 32-bit long that the encoder interrupt handlers increment
// (ISR context) while the main loop reads and clears it. On AVR, a long is
// read/written as four separate bytes, so every access that could interleave
// with an ISR increment must be wrapped in an atomic block.
// ATOMIC_RESTORESTATE restores the previous interrupt-enable state, which is
// correct from both contexts (inside an ISR, I-bit stays cleared).

Positioner::Positioner()
{
	position = 10000;
	change = 0;
}

Positioner::~Positioner()
{

}

void Positioner::setPosition(long _position)
{
	position = _position;
}

long Positioner::getPosition()
{
	return position;
}

void Positioner::moveRelative(long _change)
{
	addChange(_change);	
}

void Positioner::increment(long _change)
{
	moveRelative(_change);
}

long Positioner::getChange()
{
	long value;
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		value = change;
	}
	return value;
}

long Positioner::takeChange()
{
	long value;
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		value = change;
		change = 0;
	}
	return value;
}

void Positioner::setLimitThreshold(long _limitThreshold)
{
	limitThreshold = _limitThreshold;
}

void Positioner::setLowLimit(long _lowLimit)
{
	lowLimit = _lowLimit;
}

void Positioner::setHighLimit(long _highLimit)
{
	highLimit = _highLimit;
}

long Positioner::getLowLimit()
{
	return lowLimit;
}

long Positioner::getHighLimit()
{
	return highLimit;
}

double Positioner::getStepSize()
{
	return stepSize;
}

void Positioner::setChange(long _change){
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		change = _change;
	}
}

void Positioner::halt() {
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		change = 0;
	}
}

void Positioner::addChange(long _change) {
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		change += _change;
	}
//	if (position + change < lowLimit) {
//		change = lowLimit - position;
//	} else if (position + change > highLimit) {
//		change = highLimit - position;
//	}
}
