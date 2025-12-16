#include "input_reading.h"

// Các bộ đệm chống dội (Debouncing buffers)
// KeyReg0, KeyReg1, KeyReg2 dùng để lưu trạng thái quá khứ
static GPIO_PinState KeyReg0[NO_OF_BUTTONS];
static GPIO_PinState KeyReg1[NO_OF_BUTTONS];
static GPIO_PinState KeyReg2[NO_OF_BUTTONS];

// KeyReg3 lưu trạng thái ổn định cuối cùng đã xử lý
static GPIO_PinState KeyReg3[NO_OF_BUTTONS];

// Biến đếm thời gian nhấn giữ (Long press)
static uint16_t TimeOutForKeyPress[NO_OF_BUTTONS];

// Cờ báo hiệu sự kiện
int button_flag[NO_OF_BUTTONS];
int button_long_pressed_flag[NO_OF_BUTTONS];

// Cấu hình chân nút nhấn (PA13, PA14, PA15)
uint16_t buttonPin[NO_OF_BUTTONS] = {Button0_Pin, Button1_Pin, Button2_Pin};
GPIO_TypeDef* buttonPort[NO_OF_BUTTONS] = {Button0_GPIO_Port, Button1_GPIO_Port, Button2_GPIO_Port};

void initButton(){
	for(int i = 0; i < NO_OF_BUTTONS; i++){
		KeyReg0[i] = BUTTON_IS_RELEASED;
		KeyReg1[i] = BUTTON_IS_RELEASED;
		KeyReg2[i] = BUTTON_IS_RELEASED;
		KeyReg3[i] = BUTTON_IS_RELEASED;
		TimeOutForKeyPress[i] = 0;
		button_flag[i] = 0;
		button_long_pressed_flag[i] = 0;
	}
}

void button_reading(void){
	for(int i = 0; i < NO_OF_BUTTONS; i++){
		// Đẩy dữ liệu vào thanh ghi dịch (Shift Register) để lọc nhiễu
		KeyReg2[i] = KeyReg1[i];
		KeyReg1[i] = KeyReg0[i];
		KeyReg0[i] = HAL_GPIO_ReadPin(buttonPort[i], buttonPin[i]);

		// Kiểm tra tính ổn định: Nếu 3 lần đọc giống nhau -> Tín hiệu ổn định
		if((KeyReg1[i] == KeyReg0[i]) && (KeyReg1[i] == KeyReg2[i])){
			// Trạng thái đã ổn định. So sánh với trạng thái cũ (KeyReg3)
			if(KeyReg2[i] != KeyReg3[i]){
				// PHÁT HIỆN THAY ĐỔI TRẠNG THÁI (EDGE)
				KeyReg3[i] = KeyReg2[i]; // Cập nhật trạng thái mới

				if(KeyReg3[i] == BUTTON_IS_PRESSED){
					// Xử lý sự kiện NHẤN (PRESS)
					button_flag[i] = 1;
					TimeOutForKeyPress[i] = DURATION_FOR_AUTO_INCREASING; // Nạp timer đếm ngược 1s
				}
			} else {
				// TRẠNG THÁI GIỮ NGUYÊN (HOLDING)
				if(KeyReg3[i] == BUTTON_IS_PRESSED){
					// Nếu nút vẫn đang được nhấn
					TimeOutForKeyPress[i]--;
					if(TimeOutForKeyPress[i] == 0){
						// Đã giữ đủ 1 giây -> Cờ nhấn giữ
						button_long_pressed_flag[i] = 1;
						// Reset timer để không kích hoạt liên tục quá nhanh (hoặc để 100 nếu muốn lặp lại mỗi 1s)
						// Set 25 (250ms) để tăng nhanh hơn khi giữ lâu (Auto-repeat)
						TimeOutForKeyPress[i] = 25;
					}
				}
			}
		}
	}
}

unsigned char isButtonPressed(unsigned char index){
	if(index >= NO_OF_BUTTONS) return 0;
	if(button_flag[index] == 1){
		button_flag[index] = 0;
		return 1;
	}
	return 0;
}

unsigned char isButtonPressed1s(unsigned char index){
	if(index >= NO_OF_BUTTONS) return 0;
	if(button_long_pressed_flag[index] == 1){
		button_long_pressed_flag[index] = 0;
		return 1;
	}
	return 0;
}
