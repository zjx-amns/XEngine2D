#pragma once
// ============================================================
//  GLSL 着色器封装
// ============================================================
#include <string>
#include <glm/glm.hpp>

namespace XEngine {

    class Shader {
    public:
        // 从 GLSL 源码字符串创建
        static Shader* FromSource(const char* vertSrc, const char* fragSrc);
        // 从文件路径创建
        static Shader* FromFile(const char* vertPath, const char* fragPath);

        ~Shader();

        void Bind()   const;
        void Unbind() const;

        // Uniform 设置工具
		void SetInt(const char* name, int v)              const; // 整数
		void SetFloat(const char* name, float v)          const; // 浮点数
		void SetVec2(const char* name, const glm::vec2& v)const; // 2D 向量
		void SetVec4(const char* name, const glm::vec4& v)const; // 4D 向量
		void SetMat4(const char* name, const glm::mat4& m)const; // 4x4 矩阵

		unsigned int GetID() const { return m_id; } // 获取底层 OpenGL 程序 ID，供高级用户直接操作 
    private:
        Shader() = default;
        unsigned int m_id = 0;

        static unsigned int CompileShader(unsigned int type, const char* src);
        static bool CheckLinkErrors(unsigned int program);
    };

} // namespace XEngine
