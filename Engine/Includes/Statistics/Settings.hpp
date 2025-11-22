#pragma once

#ifdef STATISTICS_API
#undef  STATISTICS_API
#define STATISTICS_API __declspec(dllexport)

#else								 
#define STATISTICS_API __declspec(dllimport)

#endif