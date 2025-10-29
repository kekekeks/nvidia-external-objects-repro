#include "GlQuad.h"

GlQuad::GlQuad(float left, float right, float bottom, float top) {
    float vertices[] = {
        // pos.x, pos.y,   u, v
        left,  bottom,    0.0f, 0.0f,  // bottom-left
        right, bottom,    1.0f, 0.0f,  // bottom-right
        right, top,       1.0f, 1.0f,  // top-right
        left,  top,       0.0f, 1.0f   // top-left
    };

    unsigned int indices[] = { 0, 1, 2, 2, 3, 0 };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    GLint posLoc = 0;
    GLint texLoc = 1;
    glEnableVertexAttribArray(posLoc);
    glVertexAttribPointer(posLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(texLoc);
    glVertexAttribPointer(texLoc, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glBindVertexArray(0);
}

GlQuad::~GlQuad() {
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
}

void GlQuad::bind() const {
    glBindVertexArray(VAO);
}

void GlQuad::draw() const {
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

