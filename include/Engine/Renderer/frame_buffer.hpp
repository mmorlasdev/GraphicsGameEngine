#pragma once
#include <cstdint>
#include <memory>
#include <GL/glew.h>

enum FrameType
{
    kDephtCube,
    kDephtNormal,
    kColorAndDepth
};

class FrameBuffer 
{
public:
    FrameBuffer() = default;
    ~FrameBuffer();
    void CreateBuffer(int32_t width, int32_t height, FrameType type);
    void Resize(int32_t width, int32_t height);
    FrameBuffer(FrameBuffer&& other) noexcept {
        std::swap(mFBO, other.mFBO);
        std::swap(mTexId, other.mTexId);
        std::swap(mDepthId, other.mDepthId);
        std::swap(mWidth, other.mWidth);
        std::swap(mHeight, other.mHeight);
    }

    FrameBuffer& operator=(FrameBuffer&& other) noexcept {
        if (this != &other)
        {
            mFBO = other.mFBO;
            mTexId = other.mTexId;
            mDepthId = other.mDepthId;
            mWidth = other.mWidth;
            mHeight = other.mHeight;
        }
        return *this;
    }
    void DeleteBuffer();

    void Bind(bool clear = false) ;

    void UnBind() ;
    GLuint getID() const { return mFBO;  }
    int32_t getWidth() const { return mWidth; }
    int32_t getHeight() const { return mHeight; }
    GLuint GetTexture() const;
    private:
        GLuint mFBO = 0;
        GLuint mRBO = 0;
        FrameType typeFrame_;
        GLuint mTexId = 0;
        GLuint mDepthId = 0;
        int32_t mWidth = 0;
        int32_t mHeight = 0;
        bool depth_ = false;
};
