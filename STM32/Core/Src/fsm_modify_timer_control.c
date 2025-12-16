#include "fsm_modify_timer_control.h"

// Biến timer nhấp nháy dùng chung
const int BLINK_DURATION = 25; // 250ms

void fsm_modify_timer_control(){
    // KIỂM TRA NÚT MODE (BUTTON 0) Ở MỌI NƠI
    if(isButtonPressed(BUTTON_MODE)){
        // Nếu đang ở Normal -> Sang Modify Red
        if(status3 == WAIT){
            status3 = MODIFY_RED1;
            mode = 2;

            // Dừng FSM tự động bằng cách đặt trạng thái chờ giả định hoặc đơn giản là logic FSM Modify chiếm quyền
            // Ở đây ta tận dụng việc FSM Modify chạy song song, nhưng ta cần tắt LED cũ
            clearAllLed();

            // Khởi tạo giá trị chỉnh sửa
            time_input = red_duration1 / 100; // Lấy giá trị Red hiện tại
            set1 = &time_input;
            set2 = &mode;

            setTimer1(BLINK_DURATION); // Bắt đầu nhấp nháy
        }
        // Red -> Yellow
        else if(status3 == MODIFY_RED1){
            status3 = MODIFY_YELLOW1;
            mode = 3;
            clearAllLed();
            time_input = yellow_duration1 / 100;
            setTimer1(BLINK_DURATION);
        }
        // Yellow -> Green
        else if(status3 == MODIFY_YELLOW1){
            status3 = MODIFY_GREEN1;
            mode = 4;
            clearAllLed();
            time_input = green_duration1 / 100;
            setTimer1(BLINK_DURATION);
        }
        // Green -> Quay lại Normal (WAIT)
        else if(status3 == MODIFY_GREEN1){
            status3 = WAIT;
            mode = 1;

            // Reset lại toàn bộ hệ thống về trạng thái ban đầu
            status1 = INIT;
            status2 = INIT;
            // FSM Automatic sẽ tự init lại trong vòng lặp kế
        }
    }

    // LOGIC TỪNG MODE
    switch(status3){
        case WAIT:
            break;

        case MODIFY_RED1: // Mode 2
            if(isTimer1Expired()){
                setTimer1(BLINK_DURATION);
                toggleRed1();
                toggleRed2(); // Nháy cả 2 bên
            }

            // Tăng giá trị
            if(isButtonPressed(BUTTON_INC)){
                time_input++;
                if(time_input > 99) time_input = 1;
            }

            // Set giá trị (Lưu và tính bù trừ)
            if(isButtonPressed(BUTTON_SET)){
                // Red = time_input
                red_duration1 = time_input * 100;
                red_duration2 = red_duration1; // Giả sử 2 hướng Red bằng nhau
                // Tính lại Green = Red - Yellow
                green_duration1 = red_duration1 - yellow_duration1;
                green_duration2 = green_duration1;
                // Nếu Green âm (vô lý) -> Reset default
                if(green_duration1 <= 0) {
                     green_duration1 = 300;
                     red_duration1 = 500;
                }
            }
            break;

        case MODIFY_YELLOW1: // Mode 3
            if(isTimer1Expired()){
                setTimer1(BLINK_DURATION);
                toggleYellow1();
                toggleYellow2();
            }
            if(isButtonPressed(BUTTON_INC)){
                time_input++;
                if(time_input > 99) time_input = 1;
            }
            if(isButtonPressed(BUTTON_SET)){
                yellow_duration1 = time_input * 100;
                yellow_duration2 = yellow_duration1;
                // Red = Green + Yellow -> Update Red
                red_duration1 = green_duration1 + yellow_duration1;
                red_duration2 = red_duration1;
            }
            break;

        case MODIFY_GREEN1: // Mode 4
            if(isTimer1Expired()){
                setTimer1(BLINK_DURATION);
                toggleGreen1();
                toggleGreen2();
            }
            if(isButtonPressed(BUTTON_INC)){
                time_input++;
                if(time_input > 99) time_input = 1;
            }
            if(isButtonPressed(BUTTON_SET)){
                green_duration1 = time_input * 100;
                green_duration2 = green_duration1;
                // Red = Green + Yellow -> Update Red
                red_duration1 = green_duration1 + yellow_duration1;
                red_duration2 = red_duration1;
            }
            break;
    }
}
