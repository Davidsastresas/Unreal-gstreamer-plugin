#pragma once

// IMPORTANT: Include UE headers FIRST to establish correct sysroot on Linux
#include "CoreMinimal.h"

// Include Linux compatibility defines for glibc when using GStreamer
#if PLATFORM_LINUX
#include "GstLinuxCompat.h"
#endif

// CONFIG

#define GST_ENABLE_DEBUG_LOG

// LOG

namespace EGstVerbosity
{
	enum Type : uint8
	{
		Error = 0,
		Warning,
		Info,
		Debug,
		_COUNT
	};
}

void GstSetVerbosity(EGstVerbosity::Type Verbosity);
EGstVerbosity::Type GstGetVerbosity();

void GstLogA(const char* File, int Line, EGstVerbosity::Type Verbosity, const char* Format, ...);
void GstLogT(const char* File, int Line, EGstVerbosity::Type Verbosity, const TCHAR* Format, ...);

#define GST_LOG_ERR_A(format, ...) GstLogA(__FILE__, __LINE__, EGstVerbosity::Error, format, ##__VA_ARGS__)
#define GST_LOG_ERR(format, ...) GstLogT(__FILE__, __LINE__, EGstVerbosity::Error, format, ##__VA_ARGS__)

#define GST_LOG_WARN_A(format, ...) GstLogA(__FILE__, __LINE__, EGstVerbosity::Warning, format, ##__VA_ARGS__)
#define GST_LOG_WARN(format, ...) GstLogT(__FILE__, __LINE__, EGstVerbosity::Warning, format, ##__VA_ARGS__)

#define GST_LOG_INFO_A(format, ...) GstLogA(__FILE__, __LINE__, EGstVerbosity::Info, format, ##__VA_ARGS__)
#define GST_LOG_INFO(format, ...) GstLogT(__FILE__, __LINE__, EGstVerbosity::Info, format, ##__VA_ARGS__)

#if defined(GST_ENABLE_DEBUG_LOG)
	#define GST_LOG_DBG_A(format, ...) GstLogA(__FILE__, __LINE__, EGstVerbosity::Debug, format, ##__VA_ARGS__)
	#define GST_LOG_DBG(format, ...) GstLogT(__FILE__, __LINE__, EGstVerbosity::Debug, format, ##__VA_ARGS__)
#else
	#define GST_LOG_DBG_A(format, ...)
	#define GST_LOG_DBG(format, ...)
#endif

// PROFILER

#define INIT_PROFILER
#define SHUT_PROFILER
#define SCOPED_PROFILER
#define NAMED_PROFILER(name)

// UTILS

void* SysLoadLibrary(const TCHAR* Name);
void SysFreeLibrary(void* Handle);
void* SysGetProcAddress(void* Handle, const char* Name);

template<typename T>
inline void SafeDestroy(T*& Obj) { if (Obj) { Obj->Destroy(); Obj = nullptr; } }
