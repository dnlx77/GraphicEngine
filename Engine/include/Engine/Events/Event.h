#pragma once
#include "engine/Core/Core.h"
#include <string>
#include <functional>

namespace Engine {

    // Tipi di eventi supportati (per ora ne useremo solo un paio)
    enum class EventType
    {
        None = 0,
        WindowClose, WindowResize,
        KeyPressed, KeyReleased,
        MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled
    };

    // Classe base generica per un evento
    class ENGINE_API Event
    {
    public:        
        virtual EventType GetEventType() const = 0;
        virtual const char *GetName() const = 0;
        virtual std::string ToString() const { return GetName(); }

        // Flag per dire se l'evento è stato gestito (così non si propaga ad altri sistemi)
        bool Handled = false;
    };
    // Macro per definire facilmente il tipo nelle sottoclassi (evita di scrivere codice ripetitivo)
#define EVENT_CLASS_TYPE(type) static EventType GetStaticType() { return EventType::##type; }\
                                   virtual EventType GetEventType() const override { return GetStaticType(); }\
                                   virtual const char* GetName() const override { return #type; }

    class EventDispatcher
    {
        // Definiamo un "tipo" per semplificare la lettura.
        // EventFn<T> sarà una qualsiasi funzione che accetta un evento T& e restituisce bool.
        template<typename T>
        using EventFn = std::function<bool(T &)>;

    public:
        // Il costruttore prende l'evento generico (la busta chiusa)
        EventDispatcher(Event &event)
            : m_Event(event)
        {
        }

        // Questa è la funzione magica.
        // T: Il tipo di evento che VORREMMO gestire (es. WindowCloseEvent)
        // func: La funzione da chiamare se il tipo corrisponde
        template<typename T>
        bool Dispatch(EventFn<T> func)
        {
            // 1. CONTROLLO: "Quello che c'è nella busta (m_Event) è del tipo T?"
            if (m_Event.GetEventType() == T::GetStaticType())
            {
                // 2. CAST & ESECUZIONE:
                // "Sì, è lui! Converto la busta generica nel tipo specifico T
                // e la passo alla funzione 'func'."
                // Il risultato (true/false) lo salviamo in Handled.
                m_Event.Handled = func(*(T *)&m_Event);
                return true; // Abbiamo trovato il destinatario giusto
            }
            return false; // Non era questo il tipo di evento
        }
    private:
        Event &m_Event;
    };
}