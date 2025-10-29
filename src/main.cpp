#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <memory>
#include "VulkanContent.h"
#include "GlExternals.h"

// embed shaders as raw string literals
static const char* vertex_shader_src = R"glsl(
#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;

out vec2 vUV;

void main() {
    vUV = aUV;
    gl_Position = vec4(aPos, 0.0, 1.0);
}
)glsl";

static const char* fragment_shader_src = R"glsl(
#version 330 core
in vec2 vUV;
out vec4 FragColor;
uniform sampler2D tex;

void main() {
    FragColor = texture(tex, vUV);
}
)glsl";

static GLuint compileShader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char buf[1024];
        glGetShaderInfoLog(s, 1024, nullptr, buf);
        std::cerr << "Shader compile error: " << buf << std::endl;
    }
    return s;
}

static GLuint linkProgram(GLuint vs, GLuint fs) {
    GLuint p = glCreateProgram();
    glAttachShader(p, vs);
    glAttachShader(p, fs);
    glLinkProgram(p);
    GLint ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char buf[1024];
        glGetProgramInfoLog(p, 1024, nullptr, buf);
        std::cerr << "Program link error: " << buf << std::endl;
    }
    return p;
}



int main() {
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Textured Square", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    //glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to init GLEW\n";
        return -1;
    }

    // Print OpenGL renderer information
    const GLubyte* renderer = glGetString(GL_RENDERER);
    const GLubyte* version = glGetString(GL_VERSION);
    std::cout << "OpenGL Renderer: " << renderer << std::endl;
    std::cout << "OpenGL Version: " << version << std::endl;

    // Load shaders from embedded strings
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertex_shader_src);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragment_shader_src);
    GLuint prog = linkProgram(vs, fs);
    glDeleteShader(vs);
    glDeleteShader(fs);

    // Quad (two triangles) with positions and texcoords
    float vertices[] = {
        // pos.x, pos.y,   u, v
        -0.55f, -0.5f,     0.0f, 0.0f,  // bottom-left
        -0.05f, -0.5f,     1.0f, 0.0f,  // bottom-right
        -0.05f,  0.5f,     1.0f, 1.0f,  // top-right
        -0.55f,  0.5f,     0.0f, 1.0f   // top-left
    };

    // Create second quad (for right side)
    float vertices2[] = {
        // pos.x, pos.y,   u, v
        0.05f, -0.5f,     0.0f, 0.0f,
        0.55f, -0.5f,     1.0f, 0.0f,
        0.55f,  0.5f,     1.0f, 1.0f,
        0.05f,  0.5f,     0.0f, 1.0f
    };

    unsigned int indices[] = { 0,1,2, 2,3,0 };

    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    GLint posLoc = 0; // layout location in shader
    GLint texLoc = 1;
    glEnableVertexAttribArray(posLoc);
    glVertexAttribPointer(posLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(texLoc);
    glVertexAttribPointer(texLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glBindVertexArray(0);

    GLuint VAO2, VBO2, EBO2;
    glGenVertexArrays(1, &VAO2);
    glGenBuffers(1, &VBO2);
    glGenBuffers(1, &EBO2);

    glBindVertexArray(VAO2);
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices2), vertices2, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO2);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(posLoc);
    glVertexAttribPointer(posLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(texLoc);
    glVertexAttribPointer(texLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glBindVertexArray(0);


    glUseProgram(prog);
    GLint loc = glGetUniformLocation(prog, "tex");
    glUniform1i(loc, 0);


    // Create first set: 100x100 texture
    auto vulkan = std::make_shared<VulkanContext>();
    VulkanExportableImage vkImage1(vulkan, 100, 100);
    VulkanExportableSemaphore vkSemaphore1(vulkan);
    GlExternalSemaphore glSemaphore1(vkSemaphore1.exportFd());
    GlExternalTexture glTexture1(vkImage1.exportFd(), vkImage1.width, vkImage1.height, vkImage1.memorySize);
    ClearAndPrepareForExport(vulkan, &vkImage1, &vkSemaphore1, 1, 0, 0, 1); // Red
    glSemaphore1.waitSemaphore(&glTexture1);

    // Create second set: 2000x2000 texture
    VulkanExportableImage vkImage2(vulkan, 2000, 2000);
    VulkanExportableSemaphore vkSemaphore2(vulkan);
    GlExternalSemaphore glSemaphore2(vkSemaphore2.exportFd());
    GlExternalTexture glTexture2(vkImage2.exportFd(), vkImage2.width, vkImage2.height, vkImage2.memorySize);
    ClearAndPrepareForExport(vulkan, &vkImage2, &vkSemaphore2, 0, 1, 0, 1); // Green
    glSemaphore2.waitSemaphore(&glTexture2);


    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.2f, 0.25f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(prog);

        // Draw first quad (left side) with 100x100 texture
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, glTexture1.getTextureId());
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // Draw second quad (right side) with 2000x2000 texture
        glBindTexture(GL_TEXTURE_2D, glTexture2.getTextureId());
        glBindVertexArray(VAO2);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO2);
    glDeleteBuffers(1, &EBO2);
    glDeleteVertexArrays(1, &VAO2);
    glDeleteProgram(prog);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
