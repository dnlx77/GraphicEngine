#include "Engine/Core/Application.h" 
#include "Engine/Events/ApplicationEvent.h"

#include <glad/glad.h>
#include <iostream>

namespace Engine {

    // Macro per semplificare il binding degli eventi
#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

    Application::Application()
    {
        // Crea la finestra
        m_Window = std::unique_ptr<Window>(Window::Create());

        // Collega la funzione OnEvent agli eventi della finestra
        m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));
    }

    Application::~Application()
    {
    }

    void Application::OnEvent(Event &e)
    {
        // 1. Creiamo il dispatcher con l'evento ricevuto
        EventDispatcher dispatcher(e);

        // 2. Proviamo a smistarlo (Dispatch)
        // Sintassi: Dispatch<TIPO_EVENTO>(FUNZIONE_DA_CHIAMARE)
        // BIND_EVENT_FN collega la funzione membro 'OnWindowClose' a 'this'
        dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(OnWindowClose));

        // Esempio futuro:
        // dispatcher.Dispatch<WindowResizeEvent>(BIND_EVENT_FN(OnWindowResize));

        // Debug: stampa tutto ciò che passa
        // std::cout << e.ToString() << std::endl;
    }

    void Application::Run()
    {
        while (m_Running)
        {
            // --------------------------------------------------
            // R, G, B, Alpha (da 0 a 1). 
            // Proviamo un bel viola "Magenta" per vedere se funziona (1, 0, 1)
            glClearColor(1.0f, 0.0f, 1.0f, 1.0f);

            // Pulisce il buffer dei colori (riempie lo schermo col colore sopra)
            glClear(GL_COLOR_BUFFER_BIT);
            // --------------------------------------------------

            m_Window->OnUpdate();
        }
    }

    bool Application::OnWindowClose(WindowCloseEvent &e)
    {
        m_Running = false;
        return true;
    }
}