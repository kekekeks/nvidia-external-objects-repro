#include "GlExternals.h"
#include "GlUtils.h"
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <GL/glext.h>
#include <stdexcept>

// Function pointers for EXT_external_objects_fd extension
static PFNGLIMPORTMEMORYFDEXTPROC glImportMemoryFdEXT = nullptr;
static PFNGLIMPORTSEMAPHOREFDEXTPROC glImportSemaphoreFdEXT = nullptr;
static PFNGLCREATEMEMORYOBJECTSEXTPROC glCreateMemoryObjectsEXT = nullptr;
static PFNGLDELETEMEMORYOBJECTSEXTPROC glDeleteMemoryObjectsEXT = nullptr;
static PFNGLGENSEMAPHORESEXTPROC glGenSemaphoresEXT = nullptr;
static PFNGLDELETESEMAPHORESEXTPROC glDeleteSemaphoresEXT = nullptr;
static PFNGLTEXSTORAGEMEM2DEXTPROC glTexStorageMem2DEXT = nullptr;
static PFNGLWAITSEMAPHOREEXTPROC glWaitSemaphoreEXT = nullptr;
static PFNGLSIGNALSEMAPHOREEXTPROC glSignalSemaphoreEXT = nullptr;

static void initExtensions() {
    static bool initialized = false;
    if (initialized) return;

    glImportMemoryFdEXT = (PFNGLIMPORTMEMORYFDEXTPROC)glfwGetProcAddress("glImportMemoryFdEXT");
    glImportSemaphoreFdEXT = (PFNGLIMPORTSEMAPHOREFDEXTPROC)glfwGetProcAddress("glImportSemaphoreFdEXT");
    glCreateMemoryObjectsEXT = (PFNGLCREATEMEMORYOBJECTSEXTPROC)glfwGetProcAddress("glCreateMemoryObjectsEXT");
    glDeleteMemoryObjectsEXT = (PFNGLDELETEMEMORYOBJECTSEXTPROC)glfwGetProcAddress("glDeleteMemoryObjectsEXT");
    glGenSemaphoresEXT = (PFNGLGENSEMAPHORESEXTPROC)glfwGetProcAddress("glGenSemaphoresEXT");
    glDeleteSemaphoresEXT = (PFNGLDELETESEMAPHORESEXTPROC)glfwGetProcAddress("glDeleteSemaphoresEXT");
    glTexStorageMem2DEXT = (PFNGLTEXSTORAGEMEM2DEXTPROC)glfwGetProcAddress("glTexStorageMem2DEXT");
    glWaitSemaphoreEXT = (PFNGLWAITSEMAPHOREEXTPROC)glfwGetProcAddress("glWaitSemaphoreEXT");
    glSignalSemaphoreEXT = (PFNGLSIGNALSEMAPHOREEXTPROC)glfwGetProcAddress("glSignalSemaphoreEXT");

    initialized = true;
}

GlExternalTexture::GlExternalTexture(int fd, int width, int height, int memorySize) {
    initExtensions();

    if (!glImportMemoryFdEXT || !glCreateMemoryObjectsEXT || !glTexStorageMem2DEXT) {
        throw std::runtime_error("EXT_external_objects_fd extension not available");
    }

    // Create memory object
    GLuint memObj;
    glCreateMemoryObjectsEXT(1, &memObj);
    checkGLError("glCreateMemoryObjectsEXT");
    memoryObject = memObj;

    // Import memory from file descriptor
    glImportMemoryFdEXT(memoryObject, memorySize, GL_HANDLE_TYPE_OPAQUE_FD_EXT, fd);
    checkGLError("glImportMemoryFdEXT");

    // Create texture
    GLuint tex;
    glGenTextures(1, &tex);
    textureId = tex;

    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexStorageMem2DEXT(GL_TEXTURE_2D, 1, GL_RGBA8, width, height, memoryObject, 0);
    checkGLError("glTexStorageMem2DEXT");
    glBindTexture(GL_TEXTURE_2D, 0);
}

GlExternalTexture::~GlExternalTexture() {
    if (textureId != 0) {
        GLuint tex = textureId;
        glDeleteTextures(1, &tex);
    }
    if (memoryObject != 0 && glDeleteMemoryObjectsEXT) {
        GLuint memObj = memoryObject;
        glDeleteMemoryObjectsEXT(1, &memObj);
    }
}

GlExternalSemaphore::GlExternalSemaphore(int fd) {
    initExtensions();

    if (!glImportSemaphoreFdEXT || !glGenSemaphoresEXT) {
        throw std::runtime_error("EXT_external_objects_fd extension not available");
    }

    // Create semaphore object
    GLuint sem;
    glGenSemaphoresEXT(1, &sem);
    checkGLError("glGenSemaphoresEXT");
    semaphoreId = sem;

    // Import semaphore from file descriptor
    glImportSemaphoreFdEXT(semaphoreId, GL_HANDLE_TYPE_OPAQUE_FD_EXT, fd);
    checkGLError("glImportSemaphoreFdEXT");
}

GlExternalSemaphore::~GlExternalSemaphore() {
    if (semaphoreId != 0 && glDeleteSemaphoresEXT) {
        GLuint sem = semaphoreId;
        glDeleteSemaphoresEXT(1, &sem);
    }
}

void GlExternalSemaphore::waitSemaphore(GlExternalTexture* texture) {
    if (!glWaitSemaphoreEXT) {
        throw std::runtime_error("glWaitSemaphoreEXT not available");
    }

    GLuint texId = texture->getTextureId();
    GLenum srcLayout = GL_LAYOUT_TRANSFER_SRC_EXT;

    glWaitSemaphoreEXT(semaphoreId, 0, nullptr, 1, &texId, &srcLayout);
    checkGLError("glWaitSemaphoreEXT");
}

void GlExternalSemaphore::signalSemaphore(GlExternalTexture* texture) {
    if (!glSignalSemaphoreEXT) {
        throw std::runtime_error("glSignalSemaphoreEXT not available");
    }

    GLuint texId = texture->getTextureId();
    GLenum dstLayout = GL_NONE;

    glSignalSemaphoreEXT(semaphoreId, 0, nullptr, 1, &texId, &dstLayout);
    checkGLError("glSignalSemaphoreEXT");
}
