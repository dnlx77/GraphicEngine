#pragma once

#ifdef ENGINE_PLATFORM_WINDOWS
#ifdef ENGINE_BUILD_DLL
#define ENGINE_API __declspec(dllexport)
#else
#define ENGINE_API __declspec(dllimport)
#endif
#else
// Se ti da errore qui, significa che ENGINE_PLATFORM_WINDOWS non è definito nelle proprietà!
#define ENGINE_API 
#error "Windows non rilevato! Controlla le proprietà del preprocessore."
#endif