#ifndef PLANET_H
#define PLANET_H

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include <string>

class Planet {
public:
    Planet(float size, float orbitRadius, float orbitSpeed, float rotationSpeed,
           const std::string &diffuseMapPath,
           const std::string &iceMapPath = "");  // Новий параметр для блискіток
    
    void setParent(Planet *parentPlanet);
    void update(float deltaTime);
    void draw(unsigned int shaderProgram, const glm::mat4 &view, const glm::mat4 &projection);
    void drawIceLayer(unsigned int shaderProgram, const glm::mat4 &view, const glm::mat4 &projection);
    
    glm::vec3 getPosition() const { return position; }
    float getSize() const { return size; }

private:
    float size;
    float orbitRadius;
    float orbitSpeed;
    float rotationSpeed;
    
    glm::vec3 position = glm::vec3(0.0f);
    float orbitAngle = 0.0f;
    float rotationAngle = 0.0f;
    
    // Текстури
    unsigned int diffuseMap = 0;
    unsigned int iceMap = 0;      // Текстура блискіток
    bool hasIce = false;
    
    // Геометрія
    unsigned int VAO = 0, VBO = 0, EBO = 0;
    unsigned int indexCount = 0;
    
    Planet *parentPlanet = nullptr;
    
    void generateSphere();
    unsigned int loadTexture(const char *path);
};

#endif