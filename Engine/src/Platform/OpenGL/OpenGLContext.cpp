#include "Engine/Core/Core.h" // Per le tue macro o log
#include "Engine/Platform/OpenGL/OpenGLContext.h"

#include <glad/glad.h> // <--- PRIMA DI WINDOWS.H
#include <Windows.h>
#include <iostream>

namespace Engine {

    OpenGLContext::OpenGLContext(void *windowHandle)
        : m_WindowHandle(windowHandle)
    {
        if (!windowHandle)
            std::cout << "Handle finestra nullo!" << std::endl;
    }

    void OpenGLContext::Init()
    {
        HWND hwnd = (HWND)m_WindowHandle;
        HDC hdc = GetDC(hwnd);

        // 1. Configurazione Pixel Format (Burocrazia di Windows per OpenGL)
        PIXELFORMATDESCRIPTOR pfd = {};
        pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
        pfd.nVersion = 1;
        pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = 32;
        pfd.cDepthBits = 24;
        pfd.cStencilBits = 8;
        pfd.iLayerType = PFD_MAIN_PLANE;

        int pixelFormat = ChoosePixelFormat(hdc, &pfd);
        if (pixelFormat == 0)
            std::cout << "Impossibile trovare un Pixel Format adatto!" << std::endl;

        if (!SetPixelFormat(hdc, pixelFormat, &pfd))
            std::cout << "Impossibile impostare il Pixel Format!" << std::endl;

        // 2. Creazione del Contesto WGL (Old School context per caricare GLAD)
        // Nota: Per usare OpenGL 4.6+ pulito servirebbe un passaggio in più (wglCreateContextAttribsARB)
        // Ma per iniziare questo basta per far funzionare GLAD.
        HGLRC context = wglCreateContext(hdc);
        if (!wglMakeCurrent(hdc, context))
            std::cout << "Impossibile attivare il contesto OpenGL!" << std::endl;

        // 3. Inizializzazione GLAD (Carica le funzioni moderne)
        // gladLoadGL carica i puntatori alle funzioni OpenGL
        int status = gladLoadGL();
        if (!status) {
            std::cout << "Errore inizializzazione GLAD!" << std::endl;
        }
        else {
            std::cout << "OpenGL Info:" << std::endl;
            std::cout << "  Vendor: " << glGetString(GL_VENDOR) << std::endl;
            std::cout << "  Renderer: " << glGetString(GL_RENDERER) << std::endl;
            std::cout << "  Version: " << glGetString(GL_VERSION) << std::endl;
        }
    }

    void OpenGLContext::SwapBuffers()
    {
        HDC hdc = GetDC((HWND)m_WindowHandle);
        ::SwapBuffers(hdc); // Funzione nativa di Windows per scambiare i frame
    }
}