//
// Created by kekekeks on 29.10.2025.
//

#ifndef REPRO_GLEXTERNALS_H
#define REPRO_GLEXTERNALS_H


class GlExternalTexture {
    int textureId = 0;
    int memoryObject = 0;
public:
    int getTextureId() const { return textureId; }
    GlExternalTexture(int fd, int width, int height, int memorySize);
    ~GlExternalTexture();
};

class GlExternalSemaphore
{
    int semaphoreId = 0;
public:
    int getSemaphoreId() const { return semaphoreId; }
    GlExternalSemaphore(int fd);
    ~GlExternalSemaphore();

    void waitSemaphore(GlExternalTexture* texture);
    void signalSemaphore(GlExternalTexture* texture);
};


#endif //REPRO_GLEXTERNALS_H
