#pragma once

// XEngine API 接口

#include "Window.h"
#include "Input.h"
#include "Shader.h"

void XEngineInit()
{
	// 这里可以添加一些全局初始化代码，例如日志系统、资源管理器等
#ifdef WIN32
	SetConsoleOutputCP(CP_UTF8); // 设置控制台输出编码为 UTF-8，支持中文字符显示
#endif
}