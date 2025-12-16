#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "input_reading.h"

// Định nghĩa các trạng thái FSM Tự động
#define INIT 1
#define AUTO_RED 2
#define AUTO_GREEN 3
#define AUTO_YELLOW 4
#define WAIT 5

// Định nghĩa các trạng thái FSM Hiệu chỉnh (3 Mode)
#define MODIFY_RED1 6    // Mode 2: Điều chỉnh GREEN2/RED1
#define MODIFY_YELLOW1 7 // Mode 3: Điều chỉnh YELLOW
#define MODIFY_GREEN1 8  // Mode 4: Điều chỉnh GREEN1/RED2

// Định nghĩa các nút bấm (Giả định mapping button)
#define CONTROL_MODE 0 // Button 0
#define SET_TIME 1     // Button 1
#define RETURN 2       // Button 2 (SET & THOÁT)

// Biến trạng thái FSM
extern int status1;
extern int lastState1;
extern int status2;
extern int lastState2;
extern int status3;

// Thời gian đèn giao thông (tính bằng ticks, 1 tick = 10ms)
extern int red_duration1;
extern int yellow_duration1;
extern int green_duration1;
extern int red_duration2;
extern int yellow_duration2;
extern int green_duration2;

// Biến cho chế độ hiệu chỉnh và hiển thị
extern int time_input;
extern int mode;
extern int timeCountdown1;
extern int timeCountdown2;
extern int returnFlag1;
extern int returnFlag2;

// Con trỏ hiển thị LED 7 đoạn (từ 7SegmentDisplay.c)
extern int * set1;
extern int * set2;

//// Định nghĩa GPIO Ports cho LED 7-Segment (Giả định Port B)
//#define LED7PORT GPIOB
//#define EN0_Pin GPIO_PIN_14
//#define EN0_GPIO_Port GPIOA
//#define EN1_Pin GPIO_PIN_15
//#define EN1_GPIO_Port GPIOA


void systemInit();

// Hàm điều khiển LED
void setRedLed1();
void setGreenLed1();
void setYellowLed1();
void setRedLed2();
void setGreenLed2();
void setYellowLed2();
void clearAllLed();
void toggleRed1();
void toggleGreen2();
void toggleYellow1();
void toggleYellow2();
void toggleGreen1();
void toggleRed2();


#endif /* INC_GLOBAL_H_ */
