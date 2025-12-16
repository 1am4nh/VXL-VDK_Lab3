#include "fsm_automatic.h"
#include "timer.h"
void fsm1_automatic_run(){
	switch(status1){
		case INIT:
			// Khởi tạo đèn đỏ
			clearAllLed();
			setRedLed1();
			setGreenLed2();

			status1 = AUTO_RED;

			// Set thời gian cho Red 1
			setTimer1(red_duration1);
			setTimer3(100);
			timeCountdown1 = red_duration1 / 100;
			set1 = &timeCountdown1;
			break;

		case AUTO_RED:
			setRedLed1();
			// Logic đếm ngược hiển thị 7SEG
			if(isTimer3Expired()){
				setTimer3(100);
				timeCountdown1--;
				if(timeCountdown1 < 0) timeCountdown1 = 0;
			}

			// Hết thời gian Đỏ -> Chuyển Xanh
			if(isTimer1Expired()){
				status1 = AUTO_GREEN;
				setTimer1(green_duration1);
				setTimer3(100);
				timeCountdown1 = green_duration1 / 100;
			}
			break;

		case AUTO_GREEN:
			setGreenLed1();
			if(isTimer3Expired()){
				setTimer3(100);
				timeCountdown1--;
				if(timeCountdown1 < 0) timeCountdown1 = 0;
			}

			if(isTimer1Expired()){
				status1 = AUTO_YELLOW;
				setTimer1(yellow_duration1);
				setTimer3(100);
				timeCountdown1 = yellow_duration1 / 100;
			}
			break;

		case AUTO_YELLOW:
			setYellowLed1();
			if(isTimer3Expired()){
				setTimer3(100);
				timeCountdown1--;
				if(timeCountdown1 < 0) timeCountdown1 = 0;
			}

			if(isTimer1Expired()){
				status1 = AUTO_RED;
				setTimer1(red_duration1);
				setTimer3(100);
				timeCountdown1 = red_duration1 / 100;
			}
			break;

		default:
			break;
	}
}

void fsm2_automatic_run(){
	// Logic FSM2 tương tự FSM1 nhưng cho Hướng 2 (Timer2 và Timer4)
	switch(status2){
		case INIT:
			status2 = AUTO_GREEN; // Hướng 2 bắt đầu Xanh
			setTimer2(green_duration2);
			setTimer4(100);
			timeCountdown2 = green_duration2 / 100;
			set2 = &timeCountdown2;
			break;

		case AUTO_RED:
			setRedLed2();
			if(isTimer4Expired()){
				setTimer4(100);
				timeCountdown2--;
			}
			if(isTimer2Expired()){
				status2 = AUTO_GREEN;
				setTimer2(green_duration2);
				setTimer4(100);
				timeCountdown2 = green_duration2 / 100;
			}
			break;

		case AUTO_GREEN:
			setGreenLed2();
			if(isTimer4Expired()){
				setTimer4(100);
				timeCountdown2--;
			}
			if(isTimer2Expired()){
				status2 = AUTO_YELLOW;
				setTimer2(yellow_duration2);
				setTimer4(100);
				timeCountdown2 = yellow_duration2 / 100;
			}
			break;

		case AUTO_YELLOW:
			setYellowLed2();
			if(isTimer4Expired()){
				setTimer4(100);
				timeCountdown2--;
			}
			if(isTimer2Expired()){
				status2 = AUTO_RED;
				setTimer2(red_duration2);
				setTimer4(100);
				timeCountdown2 = red_duration2 / 100;
			}
			break;
		default:
			break;
	}
}
