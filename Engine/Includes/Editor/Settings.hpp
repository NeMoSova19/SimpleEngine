#pragma once

#ifdef EDITOR_API
#undef  EDITOR_API
#define EDITOR_API __declspec(dllexport)

#else								 
#define EDITOR_API __declspec(dllimport)

#endif