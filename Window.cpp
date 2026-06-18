#include "Window.h"

namespace XEngine
{

	void XWindow::InitGLFW()
	{
		glfwInit();
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); // OpenGL 4.6
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	}

	XWindow::XWindow(int width, int height, const char* title)
		: m_width(width), m_height(height)
	{
		InitGLFW();
		m_window = glfwCreateWindow(width, height, title, NULL, NULL);
		if (m_window == NULL)
		{
			LOG_ERROR("无法创建 GLFW 窗口");
			glfwTerminate();
			exit(-1);
		}
		glfwMakeContextCurrent(m_window);
		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		{
			LOG_ERROR("无法初始化 GLAD");
			exit(-1);
		}
		glViewport(0, 0, width, height);

		LOG_INFO("成功创建 GLFW 窗口");
	}

	XWindow::~XWindow()
	{
		glfwDestroyWindow(m_window);
		glfwTerminate();
	}

	XWindow* XWindow::Create(const XWindowProps& props)
	{
		return new XWindow(props.width, props.height, props.title);
	}

	XWindow* XWindow::Create(int width, int height, const char* title)
	{
		return new XWindow(width, height, title);
	}

	void XWindow::PollInputEvent()
	{
		// 默认实现：按下 ESC 键时关闭窗口
		if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
			glfwSetWindowShouldClose(m_window, true);
	}

	void XWindow::PollEvents()
	{
		// 处理窗口事件，通常在渲染循环中调用
		// 可在此处添加计算帧率和时间戳等功能
		glfwPollEvents();
	}

	void XWindow::SwapBuffers()
	{
		glfwSwapBuffers(m_window);
	}

	bool XWindow::ShouldClose() const
	{
		return glfwWindowShouldClose(m_window);
	}

	float XWindow::GetTime()
	{
		return static_cast<float>(glfwGetTime());
	}

	void XWindow::SetVSync(bool enabled)
	{
		glfwSwapInterval(enabled ? 1 : 0);
	}

	void XWindow::SetTitle(const char* title)
	{
		glfwSetWindowTitle(m_window, title);
		this->m_title = title;
	}

	void XWindow::SetSize(int width, int height)
	{
		glfwSetWindowSize(m_window, width, height);
	}

	void XWindow::GetSize(int& width, int& height) const
	{
		glfwGetWindowSize(m_window, &width, &height);
	}

	void XWindow::SetBackgroundColor(float r, float g, float b, float a)
	{
		glClearColor(r, g, b, a);
	}

	void XWindow::SetIcon(const char* iconPath)
	{
		// 这里可以使用 stb_image 库加载图像文件，并调用 glfwSetWindowIcon 设置窗口图标
		// 由于这是一个示例，这里暂时不实现具体的图像加载逻辑
		LOG_WARNING("SetIcon 功能尚未实现");
	}

	void XWindow::SetCursorMode(int mode)
	{
		glfwSetInputMode(m_window, GLFW_CURSOR, mode);
	}

	void XWindow::GetCursorPos(double& x, double& y) const
	{
		glfwGetCursorPos(m_window, &x, &y);
	}

	void XWindow::SetCursorPos(double x, double y)
	{
		glfwSetCursorPos(m_window, x, y);
	}

	void XWindow::SetWindowMode(int mode)
	{
		// 这里可以实现切换窗口模式的逻辑，例如在窗口模式、全屏模式和无边框模式之间切换
		LOG_WARNING("SetWindowMode 功能尚未实现");
	}

	void XWindow::SetWindowPos(int x, int y)
	{
		glfwSetWindowPos(m_window, x, y);
	}

	void XWindow::GetWindowPos(int& x, int& y) const
	{
		glfwGetWindowPos(m_window, &x, &y);
	}

	void XWindow::Close()
	{
		glfwSetWindowShouldClose(m_window, true);
	}

} // namespace XEngine