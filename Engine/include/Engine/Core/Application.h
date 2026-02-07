#pragma once
#include "Core.h"
#include "Window.h"
#include "Engine/Events/ApplicationEvent.h"

namespace Engine {

    class ENGINE_API Application
    {
    public:
        Application();
        virtual ~Application();

        void Run(); // Qui dentro ci sarà il while(true)

        // Funzione chiamata quando arriva un evento
        void OnEvent(Event &e);

    private:
        // Funzione interna per gestire la chiusura
        bool OnWindowClose(WindowCloseEvent &e);

    private:
        std::unique_ptr<Window> m_Window; // Usiamo unique_ptr per gestione automatica memoria
        bool m_Running = true;
    };

    // Questa funzione sarà definita DAL CLIENTE (Sandbox)
    Application *CreateApplication();
}