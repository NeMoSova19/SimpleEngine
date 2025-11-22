#pragma once

#ifdef ENGINE_API
#undef  ENGINE_API
#define ENGINE_API __declspec(dllexport)
	
#else								 
#define ENGINE_API __declspec(dllimport)

#endif

#ifdef ENCODING_API
#undef  ENCODING_API
#define ENCODING_API __declspec(dllexport)

#else								 
#define ENCODING_API __declspec(dllimport)

#endif