#pragma once

//#undef  COMMAND_HISTORY_API
//#define COMMAND_HISTORY_API

#ifdef COMMAND_HISTORY_API
#undef  COMMAND_HISTORY_API
#define COMMAND_HISTORY_API __declspec(dllexport)

#else								 
#define COMMAND_HISTORY_API __declspec(dllimport)

#endif