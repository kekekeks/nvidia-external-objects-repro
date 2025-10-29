#ifndef REPRO_GLQUAD_H
#define REPRO_GLQUAD_H

#include <GL/glew.h>

class GlQuad {
    GLuint VAO, VBO, EBO;
public:
    GlQuad(float left, float right, float bottom, float top);
    ~GlQuad();

    void bind() const;
    void draw() const;
};

#endif //REPRO_GLQUAD_H

