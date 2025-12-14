#include "Planet.h"
#include <glad/glad.h>
#include <vector>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Конструктор з текстурою блискіток
Planet::Planet(float size, float orbitRadius, float orbitSpeed, float rotationSpeed,
               const std::string &diffuseMapPath,
               const std::string &iceMapPath)
    : size(size), orbitRadius(orbitRadius), orbitSpeed(orbitSpeed), rotationSpeed(rotationSpeed) {
    
    generateSphere();
    diffuseMap = loadTexture(diffuseMapPath.c_str());
    
    // Завантаження текстури, якщо шлях не порожній
    if (!iceMapPath.empty()) {
        iceMap = loadTexture(iceMapPath.c_str());
        hasIce = true;
    }
}

// Завантаження текстури
unsigned int Planet::loadTexture(const char *path) {
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    
    // Для блискіток інші параметри
    bool isIce = std::string(path).find("ice") != std::string::npos;
    
    if (isIce) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    } else {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }
    
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(path, &width, &height, &nrChannels, 0);
    
    if (data) {
        GLenum format = GL_RGB;
        if (nrChannels == 1) format = GL_RED;
        else if (nrChannels == 3) format = GL_RGB;
        else if (nrChannels == 4) format = GL_RGBA;  // Для PNG з альфа-каналом
        
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        
        std::cout << "Loaded texture: " << path << " (" << width << "x" << height 
                  << ", channels: " << nrChannels << ")" << std::endl;
    } else {
        std::cout << "Failed to load texture: " << path << std::endl;
    }
    
    stbi_image_free(data);
    return texture;
}

// Генерація сфери
void Planet::generateSphere() {
    const unsigned int X_SEGMENTS = 64;
    const unsigned int Y_SEGMENTS = 64;
    const float PI = 3.14159265359f;
    
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    
    for (unsigned int y = 0; y <= Y_SEGMENTS; ++y) {
        for (unsigned int x = 0; x <= X_SEGMENTS; ++x) {
            float xSegment = (float)x / X_SEGMENTS;
            float ySegment = (float)y / Y_SEGMENTS;
            
            float xPos = cos(xSegment * 2.0f * PI) * sin(ySegment * PI);
            float yPos = cos(ySegment * PI);
            float zPos = sin(xSegment * 2.0f * PI) * sin(ySegment * PI);
            
            vertices.push_back(xPos);
            vertices.push_back(yPos);
            vertices.push_back(zPos);
            
            vertices.push_back(xSegment);
            vertices.push_back(ySegment);
        }
    }
    
    for (unsigned int y = 0; y < Y_SEGMENTS; ++y) {
        for (unsigned int x = 0; x < X_SEGMENTS; ++x) {
            unsigned int i1 = y * (X_SEGMENTS + 1) + x;
            unsigned int i2 = (y + 1) * (X_SEGMENTS + 1) + x;
            unsigned int i3 = (y + 1) * (X_SEGMENTS + 1) + (x + 1);
            unsigned int i4 = y * (X_SEGMENTS + 1) + (x + 1);
            
            indices.push_back(i1);
            indices.push_back(i2);
            indices.push_back(i3);
            
            indices.push_back(i1);
            indices.push_back(i3);
            indices.push_back(i4);
        }
    }
    
    indexCount = indices.size();
    
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    
    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), &vertices[0], GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    glBindVertexArray(0);
}


// Встановлення батьківської планети
void Planet::setParent(Planet *parentPlanet) {
    this->parentPlanet = parentPlanet;
}

// Оновлення позиції
void Planet::update(float deltaTime) {
    orbitAngle += orbitSpeed * deltaTime;
    rotationAngle += rotationSpeed * deltaTime;
    
    if (parentPlanet) {
        glm::vec3 parentPosition = parentPlanet->getPosition();
        position = parentPosition + glm::vec3(
            orbitRadius * cos(orbitAngle),
            0.0f,
            orbitRadius * sin(orbitAngle)
        );
    } else {
        position = glm::vec3(
            orbitRadius * cos(orbitAngle),
            0.0f,
            orbitRadius * sin(orbitAngle)
        );
    }
}

// Малювання планети
void Planet::draw(unsigned int shaderProgram, const glm::mat4 &view, const glm::mat4 &projection) {
    glUseProgram(shaderProgram);
    
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    model = glm::rotate(model, rotationAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(size));
    
    int modelLoc = glGetUniformLocation(shaderProgram, "model");
    int viewLoc = glGetUniformLocation(shaderProgram, "view");
    int projLoc = glGetUniformLocation(shaderProgram, "projection");
    
    if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &model[0][0]);
    if (viewLoc != -1) glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
    if (projLoc != -1) glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);
    
    // Основний шар текстури
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, diffuseMap);
    
    int texLoc = glGetUniformLocation(shaderProgram, "texture1");
    if (texLoc != -1) glUniform1i(texLoc, 0);
    
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

// Малювання блискіток
void Planet::drawIceLayer(unsigned int shaderProgram, const glm::mat4 &view, const glm::mat4 &projection) {
    if (!hasIce || iceMap == 0) return;
    
    glUseProgram(shaderProgram);
    
    // Трохи більше за планету і обертається швидше
    glm::mat4 iceModel = glm::translate(glm::mat4(1.0f), position);
    iceModel = glm::rotate(iceModel, rotationAngle * 1.5f, glm::vec3(0.0f, 1.0f, 0.0f));
    iceModel = glm::scale(iceModel, glm::vec3(size * 1.005f));  // На 0.5% більше
    
    int modelLoc = glGetUniformLocation(shaderProgram, "model");
    int viewLoc = glGetUniformLocation(shaderProgram, "view");
    int projLoc = glGetUniformLocation(shaderProgram, "projection");
    
    if (modelLoc != -1) glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &iceModel[0][0]);
    if (viewLoc != -1) glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
    if (projLoc != -1) glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);
    
    // Текстура блискіток
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, iceMap);
    
    int texLoc = glGetUniformLocation(shaderProgram, "texture1");
    if (texLoc != -1) glUniform1i(texLoc, 0);
    
    // Увімкнути прозорість для ефекту
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
    
    glDisable(GL_BLEND);
}