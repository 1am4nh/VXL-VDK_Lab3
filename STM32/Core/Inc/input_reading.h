#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_

#include "main.h"

#define NO_OF_BUTTONS 3
// Timer interrupt là 10ms. 100 lần = 1000ms = 1s
#define DURATION_FOR_AUTO_INCREASING 	100

// Định nghĩa trạng thái nút (Active Low - Nhấn là 0, Nhả là 1)
#define BUTTON_IS_PRESSED 				GPIO_PIN_RESET
#define BUTTON_IS_RELEASED 				GPIO_PIN_SET

// Định nghĩa chỉ số nút (Mapping theo phần cứng)
#define BUTTON_MODE 	0 // PA13
#define BUTTON_INC  	1 // PA14
#define BUTTON_SET  	2 // PA15

void initButton();
void button_reading(void);
unsigned char isButtonPressed(unsigned char index);
unsigned char isButtonPressed1s(unsigned char index);

#endif /* INC_INPUT_READING_H_ */
