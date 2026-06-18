#include "XEngine.h"

using namespace XEngine;

int main()
{
	XEngineInit();

	auto window = XWindow::Create(800, 600, "XEngine Window");
	
	Input::Init(window);

	while (!window->ShouldClose())
	{
		window->PollInputEvent(); // 处理输入事件，默认实现是按下 ESC 键时关闭窗口
		window->PollEvents(); // 处理窗口事件，通常在渲染循环中调用

		// 渲染代码
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // 设置清屏颜色为深灰色
		glClear(GL_COLOR_BUFFER_BIT);

		if (Input::IsKeyPressed(Key::Escape)) {
			window->Close(); // 如果按下 ESC 键，关闭窗口
		}

		window->SwapBuffers(); // 交换前后缓冲区，显示渲染结果
	}

	return 0;
}