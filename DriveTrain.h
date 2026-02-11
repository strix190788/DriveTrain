
#include <Arduino.h>

class DriveTrain {
public: DriveTrain(byte lmdir, byte lmpwm, byte rmdir, byte rmpwm){
	motor[0][0] = lmdir;
	motor[0][1] = lmpwm;
	motor[1][0] = rmdir;
	motor[1][1] = rmpwm;
}
	void initMotors(){
		pinMode(motor[0][0], OUTPUT);
		pinMode(motor[1][0], OUTPUT);
		pinMode(motor[1][1], OUTPUT);
		pinMode(motor[0][1], OUTPUT);
		digitalWrite(motor[0][0], motor[0][2]);
		digitalWrite(motor[1][0], motor[1][2]);
	};
	void reverse(){
		for (int i = 0; i<3; i++){
			byte a = motor[0][i];
			motor[0][i] = motor[1][i];
			motor[1][i] = a;
		}
		reverseMotorNumber(0);
		reverseMotorNumber(1);
	};
	
	void reverseMotorNumber(bool motorNumber){
		motor[motorNumber][2] = not motor[motorNumber][2];
		digitalWrite(motor[motorNumber][0], motor[motorNumber][2]);
	};
	
	void stop(){
		digitalWrite(motor[0][1], 0);
		digitalWrite(motor[1][1], 0);
		delay(50);
	}
	void move(int pwrLeft, int pwrRight){
		pwrLeft = constrain(pwrLeft, -255, 255); 
		pwrRight = constrain(pwrRight, -255, 255);
		if (pwrLeft > 0) digitalWrite(motor[0][0], motor[0][2]);
		else digitalWrite(motor[0][0],not motor[0][2]);
		if (pwrRight > 0) digitalWrite(motor[1][0], motor[1][2]);
		else digitalWrite(motor[1][0],not motor[1][2]);
		analogWrite(motor[0][1], abs(pwrLeft));
		analogWrite(motor[1][1], abs(pwrRight));
	};
	void move(byte pwrLeft, byte pwrRight, int millsec){
		move(pwrLeft, pwrRight);
		delay(millsec);
		stop();
	};
	
private: 
	byte motor[2][3] = {
		{45,44,0}, 	// 0
		{47,46,0}	// 1
	};
};

