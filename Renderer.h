/*
* 2D 渲染器，负责管理渲染状态、批处理和绘制调用
*/

#pragma once

#include "common.h"
#include "Shader.h"

namespace XEngine {

	enum Color
	{
		Red,
		Green,
		Blue,
		Yellow,
		Cyan,
		Magenta,
		White,
		Black
	};

	glm::vec4 ColorToVec4(Color color) {
		switch (color) {
		case Red:     return glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
		case Green:   return glm::vec4(0.0f, 1.0f, 0.0f, 1.0f);
		case Blue:    return glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);
		case Yellow:  return glm::vec4(1.0f, 1.0f, 0.0f, 1.0f);
		case Cyan:    return glm::vec4(0.0f, 1.0f, 1.0f, 1.0f);
		case Magenta: return glm::vec4(1.0f, 0.0f, 1.0f, 1.0f);
		case White:   return glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
		case Black:   return glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
		default:      return glm::vec4(1.0f); // 默认白色
		}
	}

	// 顶点数据结构，包含位置、颜色、纹理坐标和纹理索引
	struct Vertex {
		glm::vec3 Position; // 顶点位置
		glm::vec4 Color;	// 顶点颜色
		glm::vec2 TexCoord; // 纹理坐标
		float TexIndex;		// 纹理索引，指示使用哪个纹理单元
		char* TexturePath;	// 纹理路径，指示使用哪个纹理资源
	};


	const int state_uninitialized = 0; // 渲染器未初始化
	const int state_batching = 1; // 渲染器正在批处理
	const int state_flushed = 2; // 渲染器已提交批处理数据
	const int state_error = -1; // 渲染器发生错误
	const int state_invalid = -2; // 渲染器处于无效状态
	const int state_texture_error = -3; // 纹理加载错误
	const int state_shader_error = -4; // 着色器错误

	class Renderer2D {
	public:
		Renderer2D();
		~Renderer2D();
		void BeginScene(const Shader* shader); // 开始渲染场景，绑定着色器
		void EndScene(); // 结束渲染场景，提交批处理数据
		void DrawTraingle(float* vertices, Color& color); // 绘制一个三角形
		void DrawQuad(float x, float y, float width, float height, const Color& color); // 绘制一个彩色矩形
		void DrawQuad(float x, float y, float width, float height, const char* texturePath); // 绘制一个纹理矩形
	
	private:
		void Flush(); // 提交批处理数据到 GPU 并执行绘制调用
		void ResetBatch(); // 重置批处理状态，准备下一批绘制
		void InitBuffers(); // 初始化顶点和索引缓冲对象
		void AllocateGPUBuffer(); // 分配 GPU 缓冲区内存

		struct QuadVertex {
			glm::vec3 Position;
			glm::vec4 Color;
			glm::vec2 TexCoord;
			float TexIndex;
		};

		bool is_initialized = false; // 是否已初始化
		int state = state_uninitialized; // 当前渲染器状态
		static const unsigned int MaxQuads = 1000; // 最大批处理数量
		static const unsigned int MaxVertices = MaxQuads * 4; // 每个矩形4个顶点
		static const unsigned int MaxIndices = MaxQuads * 6; // 每个矩形6个索引
		unsigned int m_VAO, m_VBO, m_IBO; // 顶点数组对象、顶点缓冲对象、索引缓冲对象
		unsigned int m_QuadCount; // 当前批处理中的矩形数量
		const Shader* m_CurrentShader; // 当前使用的着色器
	};
} // namespace XEngine
