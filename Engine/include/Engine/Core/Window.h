#pragma once

#include "Core.h"
#include <string>
#include <functional>
#include "Engine/Events/Event.h"

namespace Engine {

    // Una struct comoda per passare i dati della finestra tutti insieme
    struct WindowProps
    {
        std::string Title;
        unsigned int Width;
        unsigned int Height;

        WindowProps(const std::string &title = "Engine Window",
            unsigned int width = 1280,
            unsigned int height = 720)
            : Title(title), Width(width), Height(height)
        {
        }
    };

    // Interfaccia pura (Abstract Base Class)
    // Questa classe non può essere istanziata, serve solo come modello.
    class ENGINE_API Window
    {
    public:
        // Callback per gli eventi (ci servirà per tastiera/mouse più avanti)
        using EventCallbackFn = std::function<void(Event&)>; 

        virtual ~Window() {}

        virtual void OnUpdate() = 0; // Aggiorna ogni frame

        virtual unsigned int GetWidth() const = 0;
        virtual unsigned int GetHeight() const = 0;

        // Impostazioni finestra
        virtual void SetEventCallback(const EventCallbackFn &callback) = 0;
        virtual void SetVSync(bool enabled) = 0;
        virtual bool IsVSync() const = 0;

        // Metodo statico per creare la finestra (Factory Method)
        // Questo è il trucco: l'utente chiama Window::Create() e riceve la finestra giusta per il suo OS.
        static Window *Create(const WindowProps &props = WindowProps());
    };

}