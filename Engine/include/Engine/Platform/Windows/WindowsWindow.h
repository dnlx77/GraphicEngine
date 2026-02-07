#pragma once

#include "engine/Core/Window.h"
#include "Engine/Renderer/GraphicsContext.h"
#include <memory>

// Includiamo Windows.h in modo sicuro (evita conflitti con macro min/max)
#define WIN32_LEAN_AND_MEAN 
#include <Windows.h>

namespace Engine {

    // Questa classe eredita da Window e implementa i metodi puri
    class WindowsWindow : public Window
    {
    public:
        // Struct interna per tenere i dati sincronizzati
        struct WindowData
        {
            std::string Title;
            unsigned int Width, Height;
            bool VSync;

            EventCallbackFn EventCallback;
        };

        WindowsWindow(const WindowProps &props);
        virtual ~WindowsWindow();

        void OnUpdate() override;

        inline unsigned int GetWidth() const override { return m_Data.Width; }
        inline unsigned int GetHeight() const override { return m_Data.Height; }

        // Per ora vuote, le riempiremo quando gestiremo gli Eventi
        void SetEventCallback(const EventCallbackFn &callback) override { m_Data.EventCallback = callback; }
        void SetVSync(bool enabled) override;
        bool IsVSync() const override;

        WindowData& GetData() { return m_Data; }

    private:
        virtual void Init(const WindowProps &props);
        virtual void Shutdown();

    private:
        // Handle della finestra nativa di Windows
        HWND m_Window;

        WindowData m_Data;

        std::unique_ptr<GraphicsContext> m_Context;
    };

}