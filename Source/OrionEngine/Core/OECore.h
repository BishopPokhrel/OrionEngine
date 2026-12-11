#pragma once

#ifdef OE_BUILD_ENGINE_DLL
#define OE_ENGINE_API __declspec(dllexport)
#else
#define OE_ENGINE_API __declspec(dllimport)
#endif