#pragma once

#include "common.h" // 包含OpenGL相关的头文件和基础类型定义
#include <cstring>

enum class ResourceType {
	Shader,		// 着色器资源
	Texture,	// 纹理资源
	Mesh,		// 网格资源
	Material,	// 材质资源
	Code,		// 代码资源（如脚本）
	Audio		// 音频资源
};

static unsigned int currentUUID = 0;

unsigned int MakeUUID() {
	return ++currentUUID; // 生成一个递增的唯一标识符
}

class XResource {
	unsigned int m_uuid;
	ResourceType m_type;
public:
	XResource(ResourceType type) : m_uuid(MakeUUID()), m_type(type) {}
	virtual ~XResource() = default;
	unsigned int GetUUID() const { return m_uuid; } // 获取资源的唯一标识符
	virtual ResourceType GetType() const = 0; // 获取资源类型，纯虚函数需要在派生类中实现
	void RequestMemory();
};