#include "Shader.h"
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

namespace XEngine {

    // ------------------------------------------------------------------
	//  编译单个着色器（顶点或片段）
    // ------------------------------------------------------------------
    unsigned int Shader::CompileShader(unsigned int type, const char* src) {
        unsigned int id = glCreateShader(type);
        glShaderSource(id, 1, &src, nullptr);
        glCompileShader(id);

        int ok;
        glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char log[1024];
            glGetShaderInfoLog(id, sizeof(log), nullptr, log);
            std::cerr << "[Ember2D::Shader] Compile error ("
                << (type == GL_VERTEX_SHADER ? "vert" : "frag")
                << "): " << log << "\n";
            glDeleteShader(id);
            return 0;
        }
        return id;
    }

    // ------------------------------------------------------------------
    bool Shader::CheckLinkErrors(unsigned int program) {
        int ok;
        glGetProgramiv(program, GL_LINK_STATUS, &ok);
        if (!ok) {
            char log[1024];
            glGetProgramInfoLog(program, sizeof(log), nullptr, log);
            std::cerr << "[Ember2D::Shader] Link error: " << log << "\n";
            return false;
        }
        return true;
    }

    // ------------------------------------------------------------------
    Shader* Shader::FromSource(const char* vertSrc, const char* fragSrc) {
        unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertSrc);
        unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragSrc);
        if (!vs || !fs) return nullptr;

        unsigned int prog = glCreateProgram();
        glAttachShader(prog, vs);
        glAttachShader(prog, fs);
        glLinkProgram(prog);
        glDeleteShader(vs);
        glDeleteShader(fs);

        if (!CheckLinkErrors(prog)) {
            glDeleteProgram(prog);
            return nullptr;
        }

        Shader* s = new Shader();
        s->m_id = prog;
        return s;
    }

    // ------------------------------------------------------------------
    Shader* Shader::FromFile(const char* vertPath, const char* fragPath) {
        auto readFile = [](const char* path) -> std::string {
            std::ifstream f(path);
            if (!f) throw std::runtime_error(std::string("Cannot open shader: ") + path);
            std::ostringstream ss;
            ss << f.rdbuf();
            return ss.str();
            };
        std::string vs = readFile(vertPath);
        std::string fs = readFile(fragPath);
        return FromSource(vs.c_str(), fs.c_str());
    }

    // ------------------------------------------------------------------
    Shader::~Shader() {
        if (m_id) glDeleteProgram(m_id); // 销毁
    }

    inline void Shader::Bind()   const { glUseProgram(m_id); }
    inline void Shader::Unbind() const { glUseProgram(0); }

    // ------------------------------------------------------------------
	//  获取 uniform 位置
    // ------------------------------------------------------------------
	static int GetLoc(unsigned int program_id, const char* name) {
		int loc = glGetUniformLocation(program_id, name);
		if (loc == -1) {
			std::cerr << "[Ember2D::Shader] Warning: uniform '" << name << "' not found in shader " << program_id << "\n";
		}
		return loc;
	}

    void Shader::SetInt(const char* n, int v)               const { glUniform1i(GetLoc(m_id, n), v); }
    void Shader::SetFloat(const char* n, float v)           const { glUniform1f(GetLoc(m_id, n), v); }
    void Shader::SetVec2(const char* n, const glm::vec2& v) const { glUniform2fv(GetLoc(m_id, n), 1, glm::value_ptr(v)); }
    void Shader::SetVec4(const char* n, const glm::vec4& v) const { glUniform4fv(GetLoc(m_id, n), 1, glm::value_ptr(v)); }
    void Shader::SetMat4(const char* n, const glm::mat4& m) const { glUniformMatrix4fv(GetLoc(m_id, n), 1, GL_FALSE, glm::value_ptr(m)); }

} // namespace XEngine
