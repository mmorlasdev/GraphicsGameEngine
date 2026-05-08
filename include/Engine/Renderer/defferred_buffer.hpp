#pragma once
#include <cstdint>
#include <memory>
#include <GL/glew.h>

class DeferredBuffer
{
public:
    DeferredBuffer() = default;
    ~DeferredBuffer() = default;

    void CreateBuffer(int32_t width, int32_t height);

    void Resize(int32_t width, int32_t height);

    DeferredBuffer(DeferredBuffer&& other) noexcept {
        std::swap(gFBO, other.gFBO);
        std::swap(gPosition, other.gPosition);
        std::swap(gNormal, other.gNormal);
        std::swap(gColorSpec, other.gColorSpec);
        std::swap(mWidth, other.mWidth);
        std::swap(mHeight, other.mHeight);
    }

    DeferredBuffer& operator=(DeferredBuffer&& other) noexcept {
        if (this != &other)
        {
            gFBO = other.gFBO;
            gPosition = other.gPosition;
            gNormal = other.gNormal;
            mWidth = other.mWidth;
            mHeight = other.mHeight;
            gColorSpec = other.gColorSpec;

        }
        return *this;
    }
    void DeleteBuffer();

    void Bind() ;

    void UnBind() ;

    GLuint getPositionId() const;
    GLuint getNormalId() const;
    GLuint GetColorSpecId() const;

    private:
        GLuint gFBO = 0;
        GLuint gPosition = 0;
        GLuint gNormal = 0;
        GLuint gColorSpec = 0;
        int32_t mWidth = 0;
        int32_t mHeight = 0;
        bool depth_ = false;
};
