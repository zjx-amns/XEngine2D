#pragma once

#include <iostream>
#include <string>

#define LOG_INFO(msg) Logger::Log("INFO", msg)
#define LOG_ERROR(msg) Logger::Log("ERROR", msg)
#define LOG_WARNING(msg) Logger::Log("WARNING", msg)
#define LOG_DEBUG(msg) Logger::Log("DEBUG", msg)

class Logger
{
public:
	static void Log(const std::string& level, const std::string& message)
	{
		std::cout << "[" << level << "] " << message << std::endl;
	}
};