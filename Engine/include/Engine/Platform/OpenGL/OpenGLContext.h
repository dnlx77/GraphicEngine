#pragma once
#include "Engine/Renderer/GraphicsContext.h"

struct GLFWwindow; // Forward declaration (non serve includere tutto qui)

namespace Engine {

    class OpenGLContext : public GraphicsContext
    {
    public:
        OpenGLContext(void *windowHandle); // void* perché usiamo HWND nativo

        virtual void Init() override;
        virtual void SwapBuffers() override;

    private:
        void *m_WindowHandle; // Qui salveremo l'HWND
    };
}