#pragma once

#ifdef ENGINE_PLATFORM_WINDOWS

extern Engine::Application *Engine::CreateApplication();

int main(int argc, char **argv)
{
    // Inizializzazione Log, Memoria, ecc... (futuro)

    // Creiamo l'app (il Sandbox definirà QUESTA funzione)
    auto app = Engine::CreateApplication();

    // Facciamo partire il loop
    app->Run();

    // Pulizia
    delete app;
}

#endif