#pragma once

#ifdef OE_SCRIPTING_BUILD
#define OE_API __declspec(dllexport)
#else
#define OE_API __declspec(dllimport)
#endif