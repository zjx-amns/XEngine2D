#pragma once

#include "common.h"

/*
* =======================================================================
* XEngine Window 类，封装了 GLFWwindow 的创建和管理
* 使用 GLFW 库创建窗口，并提供基本的窗口操作接口，如交换缓冲区和检查窗口是否应该关闭
* OpenGL ver 4.6
* created on 2026-06-07
* ========================================================================
*/

namespace XEngine
{

	/* 窗口属性结构体，包含窗口的宽度、高度和标题 */
	struct XWindowProps
	{
		int width;
		int height;
		const char* title;

		XWindowProps(int width = 800, int height = 600, const char* title = "XEngine Window")
			: width(width), height(height), title(title) {}
	};

	class XWindow
	{
		GLFWwindow* m_window = nullptr;

		int			m_width;
		int			m_height;
		std::string m_title;

	public:
		void InitGLFW();
		XWindow(int width, int height, const char* title);
		~XWindow();

		// 静态工厂方法，创建窗口实例
		static XWindow* Create(const XWindowProps& props = XWindowProps());
		static XWindow* Create(int width, int height, const char* title);

		virtual void PollInputEvent(); // 可重写的更新方法，供用户在渲染循环中实现自定义输入控制逻辑
		void PollEvents(); // 处理窗口事件，通常在渲染循环中调用
		void SwapBuffers(); // 交换前后缓冲区，显示渲染结果
		bool ShouldClose() const; // 检查窗口是否应该关闭，通常在渲染循环中使用
		GLFWwindow* GetGLFWwindow() const { return m_window; } // 获取底层 GLFWwindow 指针，供高级用户直接操作
		float GetTime(); // 获取当前时间，单位为秒
		void SetVSync(bool enabled); // 启用或禁用垂直同步
		void SetTitle(const char* title); // 设置窗口标题
		void SetSize(int width, int height); // 设置窗口大小
		void GetSize(int& width, int& height) const; // 获取窗口大小
		void SetBackgroundColor(float r, float g, float b, float a); // 设置窗口背景颜色
		void SetIcon(const char* iconPath); // 设置窗口图标
		void SetCursorMode(int mode); // 设置鼠标光标模式（GLFW_CURSOR_NORMAL, GLFW_CURSOR_HIDDEN, GLFW_CURSOR_DISABLED）
		void GetCursorPos(double& x, double& y) const; // 获取鼠标光标位置
		void SetCursorPos(double x, double y); // 设置鼠标光标位置
		void SetWindowMode(int mode); // 设置窗口模式（GLFW_WINDOWED, GLFW_FULLSCREEN, GLFW_BORDERLESS）
		void SetWindowPos(int x, int y); // 设置窗口位置
		void GetWindowPos(int& x, int& y) const; // 获取窗口位置
		void Close(); // 关闭窗口
	};

} // namespace XEngine