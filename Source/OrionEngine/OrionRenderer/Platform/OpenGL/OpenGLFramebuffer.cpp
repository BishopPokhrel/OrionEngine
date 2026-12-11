
#define GLFW_INCLUDE_NONE

#include "OpenGLFramebuffer.h"

#include <OrionEngine/Core/OEAssert.h>

#include <glad/glad.h>

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>

namespace
{
    constexpr uint32_t MAX_OPENGL_ERRORS = 16;

    struct OEFramebufferAttachmentInfo
    {
        GLint ObjectType = GL_NONE;
        GLint ObjectName = 0;
        GLint TextureLevel = 0;
    };

    struct OEFramebufferDiagnostic
    {
        GLenum Status = GL_FRAMEBUFFER_UNDEFINED;

        OEFramebufferAttachmentInfo ColorAttachment;
        OEFramebufferAttachmentInfo DepthAttachment;

        GLint TextureWidth = 0;
        GLint TextureHeight = 0;

        std::array<GLenum, MAX_OPENGL_ERRORS> Errors{};
        uint32_t ErrorCount = 0;

        GLint MaxTextureSize = 0;
    };

    const char* GetFramebufferStatusName(GLenum status) noexcept
    {
        switch (status)
        {
        case GL_FRAMEBUFFER_COMPLETE:
            return "GL_FRAMEBUFFER_COMPLETE";

        case GL_FRAMEBUFFER_UNDEFINED:
            return "GL_FRAMEBUFFER_UNDEFINED";

        case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
            return "GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT";

        case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
            return "GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT";

        case GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER:
            return "GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER";

        case GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER:
            return "GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER";

        case GL_FRAMEBUFFER_UNSUPPORTED:
            return "GL_FRAMEBUFFER_UNSUPPORTED";

        case GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE:
            return "GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE";

        case GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS:
            return "GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS";

        default:
            return "UNKNOWN_FRAMEBUFFER_STATUS";
        }
    }

    const char* GetOpenGLErrorName(GLenum error) noexcept
    {
        switch (error)
        {
        case GL_INVALID_ENUM:
            return "GL_INVALID_ENUM";

        case GL_INVALID_VALUE:
            return "GL_INVALID_VALUE";

        case GL_INVALID_OPERATION:
            return "GL_INVALID_OPERATION";

        case GL_OUT_OF_MEMORY:
            return "GL_OUT_OF_MEMORY";

        case GL_INVALID_FRAMEBUFFER_OPERATION:
            return "GL_INVALID_FRAMEBUFFER_OPERATION";

        default:
            return "UNKNOWN_OPENGL_ERROR";
        }
    }

    void CollectOpenGLErrors(
        std::array<GLenum, MAX_OPENGL_ERRORS>& errors,
        uint32_t& errorCount)
    {
        errorCount = 0;

        while (errorCount < MAX_OPENGL_ERRORS)
        {
            const GLenum error = glGetError();

            if (error == GL_NO_ERROR)
                break;

            errors[errorCount++] = error;
        }
    }

    void QueryFramebufferAttachment(
        GLenum attachment,
        OEFramebufferAttachmentInfo& info)
    {
        glGetFramebufferAttachmentParameteriv(
            GL_FRAMEBUFFER,
            attachment,
            GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE,
            &info.ObjectType
        );

        glGetFramebufferAttachmentParameteriv(
            GL_FRAMEBUFFER,
            attachment,
            GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME,
            &info.ObjectName
        );

        if (info.ObjectType == GL_TEXTURE)
        {
            glGetFramebufferAttachmentParameteriv(
                GL_FRAMEBUFFER,
                attachment,
                GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LEVEL,
                &info.TextureLevel
            );
        }
    }

    void DiagnoseFramebuffer(
        const OEFramebufferDiagnostic& diagnostic,
        uint32_t width,
        uint32_t height,
        uint32_t framebufferID,
        uint32_t colorAttachmentID,
        uint32_t depthAttachmentID)
    {
        std::cerr
            << "\n========== OPENGL FRAMEBUFFER DIAGNOSTIC ==========\n";

        std::cerr
            << "Status: "
            << GetFramebufferStatusName(diagnostic.Status)
            << '\n';

        std::cerr
            << "Status Code: 0x"
            << std::hex << diagnostic.Status << std::dec
            << '\n';

        std::cerr
            << "Framebuffer ID: " << framebufferID << '\n';

        std::cerr
            << "Requested Dimensions: "
            << width << "x" << height << '\n';

        std::cerr
            << "Allocated Color Texture Dimensions: "
            << diagnostic.TextureWidth << "x"
            << diagnostic.TextureHeight << '\n';

        std::cerr
            << "Maximum Texture Size: "
            << diagnostic.MaxTextureSize << '\n';

        std::cerr << "\nColor Attachment:\n";
        std::cerr << "  ID: " << colorAttachmentID << '\n';
        std::cerr << "  Object Type: " << diagnostic.ColorAttachment.ObjectType << '\n';
        std::cerr << "  Object Name: " << diagnostic.ColorAttachment.ObjectName << '\n';
        std::cerr << "  Texture Level: " << diagnostic.ColorAttachment.TextureLevel << '\n';

        std::cerr << "\nDepth Attachment:\n";
        std::cerr << "  ID: " << depthAttachmentID << '\n';
        std::cerr << "  Object Type: " << diagnostic.DepthAttachment.ObjectType << '\n';
        std::cerr << "  Object Name: " << diagnostic.DepthAttachment.ObjectName << '\n';
        std::cerr << "  Texture Level: " << diagnostic.DepthAttachment.TextureLevel << '\n';

        std::cerr << "\nOpenGL Errors:\n";

        if (diagnostic.ErrorCount == 0)
        {
            std::cerr << "  No OpenGL errors reported.\n";
        }
        else
        {
            for (uint32_t index = 0; index < diagnostic.ErrorCount; ++index)
            {
                const GLenum error = diagnostic.Errors[index];

                std::cerr
                    << "  "
                    << GetOpenGLErrorName(error)
                    << " (0x"
                    << std::hex << error << std::dec
                    << ")\n";
            }
        }

        std::cerr
            << "===================================================\n\n";
    }
}

namespace OrionEngine::OrionRenderer
{
    OpenGLFrameBuffer::OpenGLFrameBuffer(uint32_t width, uint32_t height)
        : m_Width(width), m_Height(height)
    {
        Invalidate();
    }

    OpenGLFrameBuffer::~OpenGLFrameBuffer()
    {
        Destroy();
    }

    void OpenGLFrameBuffer::Bind()
    {
        glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);

        glViewport(
            0,
            0,
            static_cast<GLsizei>(m_Width),
            static_cast<GLsizei>(m_Height)
        );
    }

    void OpenGLFrameBuffer::Unbind()
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void OpenGLFrameBuffer::Resize(uint32_t width, uint32_t height)
    {
        if (width == 0 || height == 0)
            return;

        if (width == m_Width && height == m_Height)
            return;

        m_Width = width;
        m_Height = height;

        Invalidate();
    }

    void OpenGLFrameBuffer::Destroy()
    {
        if (m_ColorAttachmentRendererID != 0)
        {
            glDeleteTextures(1, &m_ColorAttachmentRendererID);
            m_ColorAttachmentRendererID = 0;
        }

        if (m_DepthAttachmentRendererID != 0)
        {
            glDeleteTextures(1, &m_DepthAttachmentRendererID);
            m_DepthAttachmentRendererID = 0;
        }

        if (m_RendererID != 0)
        {
            glDeleteFramebuffers(1, &m_RendererID);
            m_RendererID = 0;
        }
    }

    void OpenGLFrameBuffer::Invalidate()
    {
        OE_CORE_ASSERT(
            m_Width > 0 && m_Height > 0,
            "Framebuffer dimensions must be greater than zero!"
        );

        if (m_Width == 0 || m_Height == 0)
            return;

        constexpr uint32_t MAX_GL_SIZE =
            static_cast<uint32_t>(std::numeric_limits<GLsizei>::max());

        OE_CORE_ASSERT(
            m_Width <= MAX_GL_SIZE && m_Height <= MAX_GL_SIZE,
            "Framebuffer dimensions exceed GLsizei limits!"
        );

        if (m_Width > MAX_GL_SIZE || m_Height > MAX_GL_SIZE)
            return;

        GLint maxTextureSize = 0;
        glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTextureSize);

        OE_CORE_ASSERT(
            maxTextureSize > 0 &&
            m_Width <= static_cast<uint32_t>(maxTextureSize) &&
            m_Height <= static_cast<uint32_t>(maxTextureSize),
            "Framebuffer dimensions exceed the OpenGL maximum texture size!"
        );

        if (
            maxTextureSize <= 0 ||
            m_Width > static_cast<uint32_t>(maxTextureSize) ||
            m_Height > static_cast<uint32_t>(maxTextureSize)
            )
        {
            return;
        }

        // Preserve the current OpenGL state.
        GLint previousDrawFramebuffer = 0;
        GLint previousReadFramebuffer = 0;
        GLint previousTexture2D = 0;

        glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousDrawFramebuffer);
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previousReadFramebuffer);
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture2D);

        // Collect errors that existed before framebuffer creation.
        std::array<GLenum, MAX_OPENGL_ERRORS> previousErrors{};
        uint32_t previousErrorCount = 0;

        CollectOpenGLErrors(previousErrors, previousErrorCount);

        // Avoid deleting a framebuffer while it is currently bound.
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        Destroy();

        OEFramebufferDiagnostic diagnostic{};
        diagnostic.MaxTextureSize = maxTextureSize;

        glGenFramebuffers(1, &m_RendererID);
        glBindFramebuffer(GL_FRAMEBUFFER, m_RendererID);

        // Color attachment.
        glGenTextures(1, &m_ColorAttachmentRendererID);
        glBindTexture(GL_TEXTURE_2D, m_ColorAttachmentRendererID);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA8,
            static_cast<GLsizei>(m_Width),
            static_cast<GLsizei>(m_Height),
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            nullptr
        );

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        // Query the actual allocated color texture dimensions.
        glGetTexLevelParameteriv(
            GL_TEXTURE_2D,
            0,
            GL_TEXTURE_WIDTH,
            &diagnostic.TextureWidth
        );

        glGetTexLevelParameteriv(
            GL_TEXTURE_2D,
            0,
            GL_TEXTURE_HEIGHT,
            &diagnostic.TextureHeight
        );

        glFramebufferTexture2D(
            GL_FRAMEBUFFER,
            GL_COLOR_ATTACHMENT0,
            GL_TEXTURE_2D,
            m_ColorAttachmentRendererID,
            0
        );

        // Depth attachment.
        glGenTextures(1, &m_DepthAttachmentRendererID);
        glBindTexture(GL_TEXTURE_2D, m_DepthAttachmentRendererID);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_DEPTH24_STENCIL8,
            static_cast<GLsizei>(m_Width),
            static_cast<GLsizei>(m_Height),
            0,
            GL_DEPTH_STENCIL,
            GL_UNSIGNED_INT_24_8,
            nullptr
        );

        glFramebufferTexture2D(
            GL_FRAMEBUFFER,
            GL_DEPTH_STENCIL_ATTACHMENT,
            GL_TEXTURE_2D,
            m_DepthAttachmentRendererID,
            0
        );

        glDrawBuffer(GL_COLOR_ATTACHMENT0);

        diagnostic.Status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

        QueryFramebufferAttachment(
            GL_COLOR_ATTACHMENT0,
            diagnostic.ColorAttachment
        );

        QueryFramebufferAttachment(
            GL_DEPTH_STENCIL_ATTACHMENT,
            diagnostic.DepthAttachment
        );

        CollectOpenGLErrors(
            diagnostic.Errors,
            diagnostic.ErrorCount
        );

        // Restore the previous OpenGL state.
        glBindTexture(
            GL_TEXTURE_2D,
            static_cast<GLuint>(previousTexture2D)
        );

        glBindFramebuffer(
            GL_DRAW_FRAMEBUFFER,
            static_cast<GLuint>(previousDrawFramebuffer)
        );

        glBindFramebuffer(
            GL_READ_FRAMEBUFFER,
            static_cast<GLuint>(previousReadFramebuffer)
        );

        if (
            diagnostic.Status != GL_FRAMEBUFFER_COMPLETE ||
            diagnostic.TextureWidth != static_cast<GLint>(m_Width) ||
            diagnostic.TextureHeight != static_cast<GLint>(m_Height) ||
            diagnostic.ErrorCount > 0
            )
        {
            DiagnoseFramebuffer(
                diagnostic,
                m_Width,
                m_Height,
                m_RendererID,
                m_ColorAttachmentRendererID,
                m_DepthAttachmentRendererID
            );
        }

        if (previousErrorCount > 0)
        {
            std::cerr
                << "\n========== PRE-EXISTING OPENGL ERRORS ==========\n";

            for (uint32_t index = 0; index < previousErrorCount; ++index)
            {
                const GLenum error = previousErrors[index];

                std::cerr
                    << GetOpenGLErrorName(error)
                    << " (0x"
                    << std::hex << error << std::dec
                    << ")\n";
            }

            std::cerr
                << "================================================\n";
        }

        OE_CORE_ASSERT(
            diagnostic.ErrorCount == 0,
            "OpenGL errors occurred during framebuffer creation!"
        );

        OE_CORE_ASSERT(
            diagnostic.TextureWidth == static_cast<GLint>(m_Width) &&
            diagnostic.TextureHeight == static_cast<GLint>(m_Height),
            "Framebuffer color texture dimensions do not match the requested dimensions!"
        );

        OE_CORE_ASSERT(
            diagnostic.Status == GL_FRAMEBUFFER_COMPLETE,
            "OpenGL framebuffer process is not complete!"
        );
    }
}
