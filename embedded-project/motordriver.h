#ifndef _MOTORDRIVER_H_
#define _MOTORDRIVER_H_

#include "mbed.h"

class Motor{
	public:
		Motor(PinName pwm, PinName dir);
		void forward();
		void backward();
		void stop();
	
	private:
		PwmOut _pwm;
		DigitalOut _dir;
		int _sign;
};

#endif //_MOTORDRIVER_H_