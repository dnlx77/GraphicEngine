#include <Engine/Engine.h> // Qui le parentesi angolari < > funzionano perché abbiamo configurato i path

class Sandbox : public Engine::Application
{
public:
    Sandbox()
    {
        // Qui inizializzerai il tuo gioco
    }

    ~Sandbox()
    {
    }
};

// Qui diciamo al motore: "L'applicazione che devi lanciare è la MIA (Sandbox)"
Engine::Application *Engine::CreateApplication()
{
    return new Sandbox();
}