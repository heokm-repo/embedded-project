#include "mbed.h"
#include "motordriver.h"
#include "Adafruit_GFX/Adafruit_SSD1306.h"
#include "DHT22.h"

#define GREEN_LED_PIN 		PA_13
#define YELLO_LED_PIN 		PB_10
#define RED_LED_PIN 			PA_4

#define MOTOR_A_PWM_PIN		PA_7
#define MOTOR_A_DIR_PIN		PC_8

#define JS_X_AXIS_PIN			PC_2
#define JS_Y_AXIS_PIN			PC_3

#define FIRST_BTN_PIN			PA_14
#define	SECOND_BTN_PIN		PB_7
#define	THIRD_BTN_PIN			PC_4

#define BUZZER_FIN      	PC_9

#define DHT22_DATA_PIN		PB_2

#define NEUTRAL_VALUE			103

DigitalOut gLed(GREEN_LED_PIN);
DigitalOut yLed(YELLO_LED_PIN);
DigitalOut rLed(RED_LED_PIN);

Motor motorA(MOTOR_A_PWM_PIN, MOTOR_A_DIR_PIN);

AnalogIn xAxis(JS_X_AXIS_PIN);
AnalogIn yAxis(JS_Y_AXIS_PIN);

BusIn Btn_Pins(FIRST_BTN_PIN, SECOND_BTN_PIN, THIRD_BTN_PIN);

Ticker jsTicker;

PwmOut buzzer(BUZZER_FIN);

I2C i2cMaster(I2C_SDA, I2C_SCL);
Adafruit_SSD1306_I2c oled(i2cMaster, D13, 0x78, 64, 128);

DHT22 dht22 (DHT22_DATA_PIN);

Timeout soundTO;
Timer soundTimer, autoLockTimer;

void emptyTimeOut(){ }

int textSize = 1;
int cnt = 0;
bool inverted = false;
bool lockCheck = false;

int x, y, PWIndex = 0;
int PW[] = {0, 0, 0, 0};
int inputPW[] = {0, 0, 0, 0};

typedef	enum {
	NO_EDGE=0, RISING_EDGE, FALLING_EDGE
} edge_t;

edge_t detectBtnEdge(int btnNum) {
    static int prevState[3] = {1, 1, 1};
    edge_t edge = NO_EDGE;

    if (Btn_Pins[btnNum] != prevState[btnNum]) {
        wait_ms(50);
        if (Btn_Pins[btnNum] != prevState[btnNum]) {
            if (Btn_Pins[btnNum] == 0){
                edge = FALLING_EDGE;
            } else {
                edge = RISING_EDGE;
            }
            prevState[btnNum] = Btn_Pins[btnNum];
        }
    }
    return edge;
}

void playSound(bool check) {
	int period[] = {3830, 3400, 3038, 2864};
	buzzer.write(0.5);
	
	if (check) {
		for(int i = 0; i <= 3; i++){
			buzzer.period_us(period[i]);
			wait_ms(250);
		}
	} else {
		for(int i = 3; i >= 0; i--){
			buzzer.period_us(period[i]);
			wait_ms(250);
		}
	}
	buzzer.write(0);
}

void failSound(){
	buzzer.write(0.5);
	
	buzzer.period_us(1014);
	wait(1);
	
	buzzer.write(0);
}

void updateOLEDDisplay(){
	oled.clearDisplay();

	for (int i = 0; i < 4; i++) {
		int x = i * 10;
		if(PWIndex == i){
			oled.setTextCursor(x + 2, 11);
			oled.printf("`");
		}
		
		oled.setTextCursor(0, 0);
		
		oled.drawRect(x, 0, 10, 10, WHITE);
		
		oled.setTextCursor(x + 2, 1);
		oled.printf("%d", inputPW[i]);
	}
	
	if(!lockCheck){
		oled.printf("\n\nDoor lock : Open \n\n");
	} else {
		oled.printf("\n\nDoor lock : Close \n\n");
	}
	
	if(dht22.sample()) {
		oled.printf("Temp : %.1f C\t \nHumidity : %.1f %%\n", (dht22.getTemperature() / 10.0), (dht22.getHumidity() / 10.0));
	} else {
		oled.printf("DHT22 is not connected\n");
	}
	
	oled.display();
}

void readJoystick(){
	x = (xAxis * 200) - NEUTRAL_VALUE;
	x = (abs(x) < 10) ? 0 : x;
	
	y = (yAxis * 200) - NEUTRAL_VALUE;
	y = (abs(y) < 10) ? 0 : y;
	
	if(x > 50){
		PWIndex = ++PWIndex % 4;
	}
	else if(x < -50){
		PWIndex = (PWIndex - 1) < 0 ? 3 : --PWIndex;
	}
	
	if(y > 50){
		inputPW[PWIndex] = ++inputPW[PWIndex] % 10;
	}else if(y < -50){
		inputPW[PWIndex] = (inputPW[PWIndex] - 1) < 0 ? 9 : --inputPW[PWIndex];
	}
}

void lockSystem(){
	lockCheck = true;
	motorA.backward();
	rLed = 1;
	gLed = 0;
}

void unlockSystem(){
	lockCheck = false;
	motorA.forward();
	rLed = 0;
	gLed = 1;
	autoLockTimer.reset();
}

void setup(){
	gLed = 1;
	yLed = 0;
	rLed = 0;
	
	motorA.stop();
	
	buzzer = 0;
	
	i2cMaster.frequency(400000);
	oled.clearDisplay();
	
	autoLockTimer.start();
}

int main() {
	setup();
	
	double speed = 0.0;
	double count = 0.1;
	
	bool btnCheck = true;
	bool motorCheck = true;
	
	updateOLEDDisplay();
	
	while(1) {
		if(lockCheck){
			autoLockTimer.reset();
		} else if(autoLockTimer.read() > 30) {
			lockSystem();
		}
		
		if (detectBtnEdge(0) == FALLING_EDGE) {
			if (btnCheck) {
				btnCheck = false;
				autoLockTimer.reset();
				bool check = true;
				for (int i = 0; i < 4; i++) {
					if (PW[i] != inputPW[i]) {
						check = false;
						break;
					}
				}
				if(check){
					if(lockCheck){
						unlockSystem();
						playSound(true);
					}
				} else {
					failSound();
					if(!lockCheck){
						lockSystem();
					}
				}
				updateOLEDDisplay();
				
			}
		} else {
			btnCheck = true;
		}
		
		if (detectBtnEdge(1) == FALLING_EDGE) {
			if (btnCheck) {
				btnCheck = false;
				autoLockTimer.reset();
				if(!lockCheck){
					lockSystem();
					playSound(false);
				}
				updateOLEDDisplay();
			}
		} else {
			btnCheck = true;
		}
		
		if (detectBtnEdge(2) == FALLING_EDGE) {
			if (btnCheck) {
				btnCheck = false;
				autoLockTimer.reset();
				readJoystick();
				wait(1);
				updateOLEDDisplay();
			}
		} else {
			btnCheck = true;
		}
	}
}
