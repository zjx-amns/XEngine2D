#include "Renderer.h"

namespace XEngine {
	Renderer2D::Renderer2D() {
		InitBuffers();
	}

	Renderer2D::~Renderer2D() {
		glDeleteBuffers(1, &m_VBO);
		glDeleteBuffers(1, &m_IBO);
		glDeleteVertexArrays(1, &m_VAO);
	}

	void Renderer2D::BeginScene(const Shader* shader) {
		if (!is_initialized) {
			std::cerr << "[Renderer2D] Error: Renderer not initialized.\n";
			state = state_invalid;
			return;
		}
		if (!shader) {
			std::cerr << "[Renderer2D] Error: No shader provided to BeginScene.\n";
			state = state_invalid;
			return;
		}
		m_CurrentShader = shader;
		m_CurrentShader->Bind();
		state = state_batching; // 进入批处理状态
	}

	void Renderer2D::EndScene() {
		if (state != state_batching) {
			std::cerr << "[Renderer2D] Error: EndScene called without a valid batch.\n";
			state = state_invalid;
			return;
		}
		Flush(); // 提交批处理数据到 GPU 并执行绘制调用
		state = state_flushed; // 进入已提交状态
	}

	void Renderer2D::DrawTraingle(float* vertices, Color& color) {
		if (state != state_batching) {
			std::cerr << "[Renderer2D] Error: DrawTriangle called outside of a valid batch.\n";
			state = state_invalid;
			return;
		}
		
		// 将顶点数据复制到 VBO 中
		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
		// 设置顶点属性
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
		// 设置颜色属性
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, 0, (void*)0);
		// 绘制三角形
		glDrawArrays(GL_TRIANGLES, 0, 3);
	}

	void Renderer2D::DrawQuad(float x, float y, float width, float height, const Color& color) {
		if (state != state_batching) {
			std::cerr << "[Renderer2D] Error: DrawQuad called outside of a valid batch.\n";
			state = state_invalid;
			return;
		}
		if (m_QuadCount >= MaxQuads) {
			std::cerr << "[Renderer2D] Warning: Max quad count reached, flushing batch.\n";
			Flush(); // 批处理满了，先提交当前数据
			ResetBatch(); // 重置批处理状态，准备下一批绘制
		}
		// 计算矩形的四个顶点位置
		float end_x = x + width;
		float end_y = y + height;
		
		// 绘制2个三角形组成一个矩形

		float vertices_first[3][3] = {
			{x, y, 0.0f}, // 左下
			{end_x, y, 0.0f}, // 右下
			{end_x, end_y, 0.0f} // 右上
		};

		float vertices_second[3][3] = {
			{x, y, 0.0f}, // 左下
			{end_x, end_y, 0.0f}, // 右上
			{x, end_y, 0.0f} // 左上
		};

		// 开始绘制

	}
}