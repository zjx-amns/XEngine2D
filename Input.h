#pragma once

#include <utility>   // std::pair
#include "Window.h"

struct GLFWwindow;

namespace XEngine {

	// ---------------------------------------------------------------------------
	//  Key codes — 直接复用 GLFW 的值，无需包含 GLFW 头文件
	//  使用时: Input::IsKeyDown(Key::W)
	// ---------------------------------------------------------------------------
    namespace Key {
        enum : int {
            Space = 32,
            Apostrophe = 39,
            Comma = 44,
            Minus = 45,
            Period = 46,
            Slash = 47,
            K0 = 48, K1, K2, K3, K4, K5, K6, K7, K8, K9,
            Semicolon = 59,
            Equal = 61,
            A = 65, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
            LeftBracket = 91,
            Backslash = 92,
            RightBracket = 93,
            GraveAccent = 96,
            Escape = 256,
            Enter = 257,
            Tab = 258,
            Backspace = 259,
            Insert = 260,
            Delete = 261,
            Right = 262,
            Left = 263,
            Down = 264,
            Up = 265,
            PageUp = 266,
            PageDown = 267,
            Home = 268,
            End = 269,
            F1 = 290, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
            LeftShift = 340,
            LeftControl = 341,
            LeftAlt = 342,
            RightShift = 344,
            RightControl = 345,
            RightAlt = 346,
        };
    } // namespace Key

    namespace Mouse {
        enum : int { Left = 0, Right = 1, Middle = 2 };
    } // namespace Mouse
    // ---------------------------------------------------------------------------
//  Input — 全局单例（通过 Init 绑定窗口）
// ---------------------------------------------------------------------------
    class Input {
    public:
        bool is_initialized = false;
        // Call once after Window::Create()
        static void Init(GLFWwindow* window);
        static void Init(XWindow* window);

        // Returns true while the key is held down
        static bool IsKeyDown(int keyCode);

        // Returns true only on the first frame the key was pressed
        static bool IsKeyPressed(int keyCode);

        // Mouse button state
        static bool IsMouseButtonDown(int button);

        // Mouse position in screen coordinates
        static std::pair<float, float> GetMousePos();

        // Must be called at the END of each frame to advance "pressed" state
        static void EndFrame();

    private:
        static GLFWwindow* s_window;
        static bool s_prevKeys[1024];
        static bool s_currKeys[1024];

        static void KeyCallback(GLFWwindow* w, int key, int scancode, int action, int mods);
    };

} // namespace XEngine