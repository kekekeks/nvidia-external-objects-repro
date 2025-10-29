#include "GlUtils.h"
#include <GL/glew.h>
#include <stdexcept>
#include <sstream>

void checkGLError(const char* operation) {
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        std::ostringstream msg;
        msg << "OpenGL error after " << operation << ": 0x" << std::hex << error;
        throw std::runtime_error(msg.str());
    }
}

