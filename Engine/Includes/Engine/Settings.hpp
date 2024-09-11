#pragma once


#if 0
	#ifdef VISUALIZER_EXPORTS
	#define VISUALIZER_DLL __declspec(dllexport)
	
	#else								 
	#define VISUALIZER_DLL __declspec(dllimport)
	#endif

#else
	#define VISUALIZER_DLL

#endif