#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "Skybox.h"
#include "Camera.h"
#include "Planet.h"
#include <iostream>
#include <fstream>
#include <sstream>

const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 800;

float deltaTime = 0.0f;
float lastFrame = 0.0f;
Skybox skybox;
Camera camera(glm::vec3(0.0f, 5.0f, 20.0f));

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;
float iceTransparency = 0.3f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    
    lastX = xpos;
    lastY = ypos;
    
    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    camera.ProcessMouseScroll(yoffset);
}

unsigned int compileShader(unsigned int type, const char* source) {
    unsigned int id = glCreateShader(type);
    glShaderSource(id, 1, &source, NULL);
    glCompileShader(id);
    
    int success;
    char infoLog[512];
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(id, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    
    return id;
}

unsigned int createShaderProgram(const char* vertexSrc, const char* fragmentSrc) {
    unsigned int program = glCreateProgram();
    unsigned int vs = compileShader(GL_VERTEX_SHADER, vertexSrc);
    unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fragmentSrc);
    
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    
    int success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    
    glDeleteShader(vs);
    glDeleteShader(fs);
    
    return program;
}

std::string readFile(const char* filePath) {
    std::string content;
    std::ifstream fileStream(filePath, std::ios::in);
    
    if (fileStream.is_open()) {
        std::stringstream sstr;
        sstr << fileStream.rdbuf();
        content = sstr.str();
        fileStream.close();
    } else {
        std::cout << "Could not open file: " << filePath << std::endl;
    }
    
    return content;
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Solar System", nullptr, nullptr);
    if (!window) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    
    glEnable(GL_DEPTH_TEST);
    
    // Шейдери для планет
    std::string vertCode = readFile("shaders/planet.vert");
    std::string fragCode = readFile("shaders/planet.frag");
    unsigned int planetShader = createShaderProgram(vertCode.c_str(), fragCode.c_str());
    
    // Шейдер для блискіток
    std::string iceFragCode = readFile("shaders/ice.frag");
    unsigned int iceShader = createShaderProgram(vertCode.c_str(), iceFragCode.c_str());
    
    // Ініціалізація фонового неба
    skybox.initializeVars();
    
    // Шлях до текстури блискіток
    std::string iceTexturePath = "assets/textures/heart_pink.jpg";
    
    // Планети
    Planet sun(3.0f, 0.0f, 0.0f, 0.05f, "assets/textures/planets/8k_sun.jpg", "");
    Planet mercury(0.4f, 5.0f, 0.8f, 0.3f, "assets/textures/planets/2k_mercury.jpg", iceTexturePath);
    Planet venus(0.6f, 7.0f, 0.6f, 0.2f, "assets/textures/planets/2k_venus.jpg", iceTexturePath);
    Planet earth(0.7f, 10.0f, 0.5f, 0.4f, "assets/textures/planets/earth2k.jpg", iceTexturePath);
    Planet mars(0.5f, 13.0f, 0.4f, 0.3f, "assets/textures/planets/2k_mars.jpg", iceTexturePath);
    Planet jupiter(1.8f, 18.0f, 0.2f, 0.5f, "assets/textures/planets/2k_jupiter.jpg", iceTexturePath);
    Planet saturn(1.5f, 23.0f, 0.15f, 0.4f, "assets/textures/planets/2k_saturn.jpg", iceTexturePath);
    Planet uranus(1.2f, 28.0f, 0.1f, 0.3f, "assets/textures/planets/2k_uranus.jpg", iceTexturePath);
    Planet neptune(1.2f, 33.0f, 0.08f, 0.3f, "assets/textures/planets/2k_neptune.jpg", iceTexturePath);
    
    // Орбіти навколо Сонця
    mercury.setParent(&sun);
    venus.setParent(&sun);
    earth.setParent(&sun);
    mars.setParent(&sun);
    jupiter.setParent(&sun);
    saturn.setParent(&sun);
    uranus.setParent(&sun);
    neptune.setParent(&sun);
    
    // Джерела світла
    glm::vec3 lightPos1(0.0f, 0.0f, 0.0f);  // Сонце
    glm::vec3 lightColor1(1.2f, 1.0f, 0.8f);
    
    glm::vec3 lightPos2(0.0f, 50.0f, 0.0f);  // Синє світло зверху
    glm::vec3 lightColor2(0.4f, 0.5f, 0.9f);
    
    // UNIFORM локації
    // Для основних планет
    int lightPos1Loc = glGetUniformLocation(planetShader, "lightPos1");
    int lightColor1Loc = glGetUniformLocation(planetShader, "lightColor1");
    int lightPos2Loc = glGetUniformLocation(planetShader, "lightPos2");
    int lightColor2Loc = glGetUniformLocation(planetShader, "lightColor2");
    int isSunLoc = glGetUniformLocation(planetShader, "isSun");
    int viewPosLoc = glGetUniformLocation(planetShader, "viewPos");
    
    // Для блискіток
    int iceLightPos1Loc = glGetUniformLocation(iceShader, "lightPos1");
    int iceLightColor1Loc = glGetUniformLocation(iceShader, "lightColor1");
    int iceLightPos2Loc = glGetUniformLocation(iceShader, "lightPos2");
    int iceLightColor2Loc = glGetUniformLocation(iceShader, "lightColor2");
    int iceViewPosLoc = glGetUniformLocation(iceShader, "viewPos");
    
    // Основний цикл рендерингу
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        // Управління камерою
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);
        
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            camera.ProcessKeyboard(FORWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            camera.ProcessKeyboard(BACKWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            camera.ProcessKeyboard(LEFT, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            camera.ProcessKeyboard(RIGHT, deltaTime);
        
        // Рух вгору/вниз
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            camera.Position += glm::vec3(0.0f, 1.0f, 0.0f) * camera.MovementSpeed * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
            camera.Position -= glm::vec3(0.0f, 1.0f, 0.0f) * camera.MovementSpeed * deltaTime;
        
        // Очищення екрану
        glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // Матриці
        glm::mat4 projection = glm::perspective(
            glm::radians(camera.Zoom),
            (float)SCR_WIDTH / (float)SCR_HEIGHT,
            0.1f,
            100.0f
        );
        glm::mat4 view = camera.GetViewMatrix();
        
        // МАЛЮВАННЯ 
        
        // Скайбокс
        skybox.Draw(view, projection);
        
        // Оновлення планет
        sun.update(deltaTime);
        mercury.update(deltaTime);
        venus.update(deltaTime);
        earth.update(deltaTime);
        mars.update(deltaTime);
        jupiter.update(deltaTime);
        saturn.update(deltaTime);
        uranus.update(deltaTime);
        neptune.update(deltaTime);
        
        // 3. ОСНОВНІ ПЛАНЕТИ
        glUseProgram(planetShader);
        
        // Передача світла
        glUniform3f(lightPos1Loc, lightPos1.x, lightPos1.y, lightPos1.z);
        glUniform3f(lightColor1Loc, lightColor1.x, lightColor1.y, lightColor1.z);
        glUniform3f(lightPos2Loc, lightPos2.x, lightPos2.y, lightPos2.z);
        glUniform3f(lightColor2Loc, lightColor2.x, lightColor2.y, lightColor2.z);
        glUniform3f(viewPosLoc, camera.Position.x, camera.Position.y, camera.Position.z);
        
        // Сонце
        glUniform1i(isSunLoc, 1);
        sun.draw(planetShader, view, projection);
        
        // Решта планет
        glUniform1i(isSunLoc, 0);
        mercury.draw(planetShader, view, projection);
        venus.draw(planetShader, view, projection);
        earth.draw(planetShader, view, projection);
        mars.draw(planetShader, view, projection);
        jupiter.draw(planetShader, view, projection);
        saturn.draw(planetShader, view, projection);
        uranus.draw(planetShader, view, projection);
        neptune.draw(planetShader, view, projection);
        
        // Блискітки
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE); // Не записувати глибину для прозорих об'єктів
        
        glUseProgram(iceShader);
        
        // Передача світла для блискіток
        glUniform3f(iceLightPos1Loc, lightPos1.x, lightPos1.y, lightPos1.z);
        glUniform3f(iceLightColor1Loc, lightColor1.x, lightColor1.y, lightColor1.z);
        glUniform3f(iceLightPos2Loc, lightPos2.x, lightPos2.y, lightPos2.z);
        glUniform3f(iceLightColor2Loc, lightColor2.x, lightColor2.y, lightColor2.z);
        glUniform3f(iceViewPosLoc, camera.Position.x, camera.Position.y, camera.Position.z);
        
        // Передача прозорості
        int transparencyLoc = glGetUniformLocation(iceShader, "transparency");
        glUniform1f(transparencyLoc, iceTransparency);
        
        // Малювання блискіток поверх планет
        mercury.drawIceLayer(iceShader, view, projection);
        venus.drawIceLayer(iceShader, view, projection);
        earth.drawIceLayer(iceShader, view, projection);
        mars.drawIceLayer(iceShader, view, projection);
        jupiter.drawIceLayer(iceShader, view, projection);
        saturn.drawIceLayer(iceShader, view, projection);
        uranus.drawIceLayer(iceShader, view, projection);
        neptune.drawIceLayer(iceShader, view, projection);
        
        // Відновити налаштування
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    glfwTerminate();
    return 0;
}