#include "Engine/Platform/Windows/WindowsWindow.h"
#include "Engine/Events/ApplicationEvent.h"
#include "Engine/Platform/OpenGL/OpenGLContext.h"
#include <iostream>

namespace Engine {

    // 1. Implementazione del Factory Method (definito in Window.h)
    // Questo è il punto di ingresso che il Sandbox userà.
    Window *Window::Create(const WindowProps &props)
    {
        return new WindowsWindow(props);
    }

    // 2. Forward Declaration della Message Procedure (la funzione globale)
    LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

    // ==========================================
    // Classe WindowsWindow
    // ==========================================

    WindowsWindow::WindowsWindow(const WindowProps &props)
    {
        Init(props);
    }

    WindowsWindow::~WindowsWindow()
    {
        Shutdown();
    }

    // Variabile statica locale: esiste per tutta la durata del programma
    // e mantiene il suo valore tra le diverse chiamate della funzione.
    static bool s_GLFWInitialized = false;

    void WindowsWindow::Init(const WindowProps &props)
    {
        m_Data.Title = props.Title;
        m_Data.Width = props.Width;
        m_Data.Height = props.Height;

        std::cout << "Creazione Finestra Windows: " << props.Title << " (" << props.Width << "x" << props.Height << ")" << std::endl;

        // MODIFICA QUI: Eseguiamo la registrazione SOLO se non è mai stata fatta
        if (!s_GLFWInitialized)
        {
            // A. Definizione della Classe della Finestra (WNDCLASSEX)
            // È come un "template" che dice a Windows come comportarsi.
            WNDCLASSEXA wc = {};
            wc.cbSize = sizeof(WNDCLASSEX);
            wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; // Ridisegna se ridimensioni
            wc.lpfnWndProc = WindowProc; // <--- Qui colleghiamo la funzione globale!
            wc.hInstance = GetModuleHandle(nullptr);
            wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
            wc.lpszClassName = "EngineWindowClass";

            // B. Registrazione
            if (!RegisterClassExA(&wc))
            {
                std::cout << "Errore: Impossibile registrare la classe della finestra!" << std::endl;
                return;
            }

            // Segniamo che abbiamo fatto la registrazione, così la prossima finestra salta questo blocco
            s_GLFWInitialized = true;
        }

        // C. Calcolo dimensioni reali
        // Se chiedi 1280x720, vuoi che l'area DI DISEGNO sia 1280x720, esclusi i bordi.
        RECT windowRect = { 0, 0, (LONG)m_Data.Width, (LONG)m_Data.Height };
        AdjustWindowRect(&windowRect, WS_OVERLAPPEDWINDOW, FALSE);

        // D. Creazione Finestra Reale
        // Nota: Passiamo 'this' (il puntatore alla nostra classe) come ultimo parametro!
        m_Window = CreateWindowExA(
            0,
            "EngineWindowClass",
            m_Data.Title.c_str(),
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT, CW_USEDEFAULT,
            windowRect.right - windowRect.left,
            windowRect.bottom - windowRect.top,
            nullptr, nullptr,
            GetModuleHandle(nullptr),
            this // <--- IL TRUCCO: Passiamo noi stessi alla finestra
        );

        if (!m_Window)
        {
            std::cout << "Errore: Creazione finestra fallita!" << std::endl;
            return;
        }

        m_Context = std::unique_ptr<GraphicsContext>(new OpenGLContext(m_Window));
        m_Context->Init();

        // Mostra la finestra
        ShowWindow(m_Window, SW_SHOW);
    }

    void WindowsWindow::Shutdown()
    {
        DestroyWindow(m_Window);
    }

    void WindowsWindow::OnUpdate()
    {
        // Gestione Messaggi (Message Pump)
        // Senza questo ciclo, la finestra si blocca (diventa bianca e dice "Non risponde")
        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg); // Questo chiama WindowProc
        }

        // SWAP DEI BUFFER (Disegna il frame)
        m_Context->SwapBuffers();
    }

    void WindowsWindow::SetVSync(bool enabled)
    {
        m_Data.VSync = enabled;
        // (Implementeremo il vero VSync quando attiveremo OpenGL/DirectX)
    }

    bool WindowsWindow::IsVSync() const
    {
        return m_Data.VSync;
    }

    // ==========================================
    // Funzione Globale WindowProc (Il Ponte C++ <-> Windows)
    // ==========================================
    LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
    {
        // 1. TENTIAMO SUBITO DI RECUPERARE IL PUNTATORE
        // Se è la prima volta (NCCREATE), questo restituirà nullptr o spazzatura, ma va bene.
        WindowsWindow *window = (WindowsWindow *)GetWindowLongPtr(hwnd, GWLP_USERDATA);

        // 2. GESTIONE SPECIALE CREAZIONE (Il momento in cui salviamo il puntatore)
        if (uMsg == WM_NCCREATE)
        {
            CREATESTRUCT *pCreate = (CREATESTRUCT *)lParam;
            window = (WindowsWindow *)pCreate->lpCreateParams;
            SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)window);
        }

        // 3. ORA CONTROLLIAMO SE ABBIAMO UN PUNTATORE VALIDO
        if (window)
        {
            // Il ponte è attivo, gestiamo i messaggi!
            switch (uMsg)
            {
            case WM_CLOSE:
                // Verifica di sicurezza sulla callback
                if (window->GetData().EventCallback)
                {
                    WindowCloseEvent event;
                    window->GetData().EventCallback(event);
                }
                return 0;

            case WM_SIZE:
                unsigned int width = LOWORD(lParam);
                unsigned int height = HIWORD(lParam);
                window->GetData().Width = width;
                window->GetData().Height = height;

                if (window->GetData().EventCallback)
                {
                    WindowResizeEvent event(width, height);
                    window->GetData().EventCallback(event);
                }
                return 0;
            }
        }

        // 4. PER TUTTO IL RESTO, LASCIAMO FARE A WINDOWS
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }

}