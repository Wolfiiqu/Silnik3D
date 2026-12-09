#pragma once

#include <glm/glm.hpp>
#include <string>

// Program shaderow GLSL (vertex + fragment) z obsluga uniformow.
class Shader {
public:
    Shader();
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    bool loadFromFile(const std::string& vertexPath, const std::string& fragmentPath);
    bool loadFromSource(const std::string& vertexSource, const std::string& fragmentSource);
    void use() const;
    bool isValid() const { return m_id != 0; }
    unsigned int getID() const { return m_id; }

    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec2(const std::string& name, const glm::vec2& value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setVec4(const std::string& name, const glm::vec4& value) const;
    void setMat3(const std::string& name, const glm::mat3& value) const;
    void setMat4(const std::string& name, const glm::mat4& value) const;

private:
    unsigned int compileShader(unsigned int type, const std::string& source);
    static std::string readFile(const std::string& path);

    unsigned int m_id = 0;
};
