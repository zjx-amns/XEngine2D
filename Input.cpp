// ============================================================
//  Ember2D/core/Input.cpp
// ============================================================
#include "Input.h"
#include <GLFW/glfw3.h>
#include <cstring>  // memcpy / memset

namespace XEngine {

    GLFWwindow* Input::s_window = nullptr;
    bool        Input::s_prevKeys[1024] = {};
    bool        Input::s_currKeys[1024] = {};

    void Input::KeyCallback(GLFWwindow* /*w*/, int key, int /*sc*/, int action, int /*mods*/) {
        if (key < 0 || key >= 1024) return;
        if (action == GLFW_PRESS)   s_currKeys[key] = true;
        if (action == GLFW_RELEASE) s_currKeys[key] = false;
    }

    void Input::Init(GLFWwindow* window) {
        s_window = window;
        std::memset(s_prevKeys, 0, sizeof(s_prevKeys));
        std::memset(s_currKeys, 0, sizeof(s_currKeys));
        glfwSetKeyCallback(window, KeyCallback);
    }

    void Input::Init(XWindow* window) {
		if (window->GetGLFWwindow()) Init(window->GetGLFWwindow());
    }

    bool Input::IsKeyDown(int keyCode) {
        if (!s_window || keyCode < 0 || keyCode >= 1024) return false;
        return s_currKeys[keyCode];
    }

    bool Input::IsKeyPressed(int keyCode) {
        if (!s_window || keyCode < 0 || keyCode >= 1024) return false;
        return s_currKeys[keyCode] && !s_prevKeys[keyCode];
    }

    bool Input::IsMouseButtonDown(int button) {
        if (!s_window) return false;
        return glfwGetMouseButton(s_window, button) == GLFW_PRESS;
    }

    std::pair<float, float> Input::GetMousePos() {
        if (!s_window) return { 0.f, 0.f };
        double x, y;
        glfwGetCursorPos(s_window, &x, &y);
        return { (float)x, (float)y };
    }

    void Input::EndFrame() {
        std::memcpy(s_prevKeys, s_currKeys, sizeof(s_currKeys));
    }

} // namespace XEngine
