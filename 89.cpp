#include <iostream>
#include <vector>
#include <Windows.h>

// Class to represent a keyboard action
class KeyboardAction {
public:
    // Constructor to initialize the keyboard action
    KeyboardAction(int keyCode, bool isKeyDown) : keyCode_(keyCode), isKeyDown_(isKeyDown) {}

    // Function to perform the keyboard action
    void perform() {
        if (isKeyDown_) {
            keybd_event(keyCode_, 0, KEYEVENTF_EXTENDEDKEY, 0);
        } else {
            keybd_event(keyCode_, 0, KEYEVENTF_KEYUP, 0);
        }
    }

private:
    // Key code
    int keyCode_;
    // Is key down
    bool isKeyDown_;
};

// Class to represent a mouse action
class MouseAction {
public:
    // Constructor to initialize the mouse action
    MouseAction(int x, int y, int button) : x_(x), y_(y), button_(button) {}

    // Function to perform the mouse action
    void perform() {
        SetCursorPos(x_, y_);
        mouse_event(MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_MOVE, x_, y_, 0, 0);
        if (button_ == 0) {
            mouse_event(MOUSEEVENTF_LEFTDOWN, x_, y_, 0, 0);
            mouse_event(MOUSEEVENTF_LEFTUP, x_, y_, 0, 0);
        } else if (button_ == 1) {
            mouse_event(MOUSEEVENTF_RIGHTDOWN, x_, y_, 0, 0);
            mouse_event(MOUSEEVENTF_RIGHTUP, x_, y_, 0, 0);
        }
    }

private:
    // X-coordinate
    int x_;
    // Y-coordinate
    int y_;
    // Mouse button
    int button_;
};

// Class to record and replay user keyboard and mouse actions
class ActionRecorder {
public:
    // Function to record keyboard actions
    void recordKeyboardActions() {
        // Record keyboard actions
        while (true) {
            for (int i = 0; i < 256; i++) {
                if (GetAsyncKeyState(i) < 0) {
                    keyboardActions_.push_back(KeyboardAction(i, true));
                } else if (GetAsyncKeyState(i) >= 0) {
                    keyboardActions_.push_back(KeyboardAction(i, false));
                }
            }
            Sleep(10);
        }
    }

    // Function to record mouse actions
    void recordMouseActions() {
        // Record mouse actions
        while (true) {
            POINT cursorPos;
            GetCursorPos(&cursorPos);
            mouseActions_.push_back(MouseAction(cursorPos.x, cursorPos.y, 0));
            Sleep(10);
        }
    }

    // Function to replay keyboard actions
    void replayKeyboardActions() {
        // Replay keyboard actions
        for (const auto& action : keyboardActions_) {
            action.perform();
            Sleep(10);
        }
    }

    // Function to replay mouse actions
    void replayMouseActions() {
        // Replay mouse actions
        for (const auto& action : mouseActions_) {
            action.perform();
            Sleep(10);
        }
    }

private:
    // Keyboard actions
    std::vector<KeyboardAction> keyboardActions_;
    // Mouse actions
    std::vector<MouseAction> mouseActions_;
};

int main() {
    // Create an action recorder
    ActionRecorder actionRecorder;

    // Record keyboard actions
    std::thread keyboardThread([&actionRecorder] {
        actionRecorder.recordKeyboardActions();
    });

    // Record mouse actions
    std::thread mouseThread([&actionRecorder] {
        actionRecorder.recordMouseActions();
    });

    // Wait for 10 seconds
    Sleep(10000);

    // Replay keyboard actions
    actionRecorder.replayKeyboardActions();

    // Replay mouse actions
    actionRecorder.replayMouseActions();

    return 0;
}
