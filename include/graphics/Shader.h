#pragma once
#include <string>
#include <glm/glm.hpp>

class Shader {
public:
    Shader();
    ~Shader();

    // Ładuje shadery z plików tekstowych
    bool loadFromFile(const std::string& vertexPath, const std::string& fragmentPath);
    
    // Ładuje shadery z podanych stringów (przydatne do testów)
    bool loadFromSource(const std::string& vertexSource, const std::string& fragmentSource);

    void use() const;
    
    // Funkcje do ustawiania uniformów
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setMat4(const std::string& name, const glm::mat4& value) const;

    unsigned int getID() const { return m_id; }

private:
    unsigned int m_id;
    
    // Funkcje pomocnicze
    unsigned int compileShader(unsigned int type, const std::string& source);
    std::string readFile(const std::string& path);
};