#include "GStreamerModule.h"
#include "GstCoreImpl.h"
#include "SharedUnreal.h"
#include "Runtime/Core/Public/Misc/Paths.h"

#if PLATFORM_WINDOWS
	#include "Windows/AllowWindowsPlatformTypes.h"
	#include <windows.h>
	#include "Windows/HideWindowsPlatformTypes.h"
#endif

DEFINE_LOG_CATEGORY(LogGStreamer);

class FGStreamerModule : public IGStreamerModule
{
public:

	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};

static FString GetGstRoot()
{
	// Priority: 1) Environment variable (for development), 2) Bundled ThirdParty (for distribution)
	auto RootPath = FPlatformMisc::GetEnvironmentVariable(TEXT("GSTREAMER_1_0_ROOT_MSVC_X86_64"));
	if (RootPath.IsEmpty())
		RootPath = FPlatformMisc::GetEnvironmentVariable(TEXT("GSTREAMER_ROOT_X86_64"));
	if (RootPath.IsEmpty())
		RootPath = FPlatformMisc::GetEnvironmentVariable(TEXT("GSTREAMER_ROOT"));

	// If no environment variable, use bundled GStreamer
	if (RootPath.IsEmpty())
	{
		// Get plugin base directory and navigate to ThirdParty
		FString PluginBaseDir = FPaths::Combine(FPaths::ProjectPluginsDir(), TEXT("GStreamer"));
		if (!FPaths::DirectoryExists(PluginBaseDir))
		{
			// Try engine plugins directory
			PluginBaseDir = FPaths::Combine(FPaths::EnginePluginsDir(), TEXT("GStreamer"));
		}

		// Absolute, because AddDllDirectory() rejects relative paths and a packaged build's
		// plugin directory is relative to the executable.
		RootPath = FPaths::ConvertRelativePathToFull(FPaths::Combine(PluginBaseDir, TEXT("ThirdParty"), TEXT("GStreamer"), TEXT("Win64")));
		UE_LOG(LogGStreamer, Display, TEXT("Using bundled GStreamer at: \"%s\""), *RootPath);
	}

	return RootPath;
}

void FGStreamerModule::StartupModule()
{
	UE_LOG(LogGStreamer, Display, TEXT("GStreamerModule::StartupModule"));

	INIT_PROFILER;

	FString BinPath, PluginPath;

#if PLATFORM_WINDOWS
	FString RootPath = GetGstRoot();
	if (!RootPath.IsEmpty())
	{
		UE_LOG(LogGStreamer, Display, TEXT("GSTREAMER_ROOT: \"%s\""), *RootPath);
		BinPath = FPaths::Combine(RootPath, TEXT("bin"));
		if (FPaths::DirectoryExists(BinPath))
		{
			SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
			//SetDllDirectoryW(*BinPath);
			AddDllDirectory(*BinPath);
		}
		else
		{
			UE_LOG(LogGStreamer, Error, TEXT("Directory not found: \"%s\""), *BinPath);
			BinPath = "";
		}
		PluginPath = FPaths::Combine(RootPath, TEXT("lib"), TEXT("gstreamer-1.0"));
		if (!FPaths::DirectoryExists(PluginPath))
		{
			UE_LOG(LogGStreamer, Error, TEXT("Directory not found: \"%s\""), *PluginPath);
			PluginPath = "";
		}
	}
	else
	{
		UE_LOG(LogGStreamer, Error, TEXT("GSTREAMER_ROOT not found. Checked environment variables and bundled path."));
	}
#elif PLATFORM_LINUX
	// On Linux, use system GStreamer - paths are found automatically via pkg-config at build time
	// Standard system paths: /usr/lib/x86_64-linux-gnu/gstreamer-1.0 for plugins
	UE_LOG(LogGStreamer, Display, TEXT("Using system GStreamer on Linux"));
	// BinPath and PluginPath can be empty - gst_init will find system libraries
#endif

	if (FGstCoreImpl::Init(TCHAR_TO_ANSI(*BinPath), TCHAR_TO_ANSI(*PluginPath)))
	{
		UE_LOG(LogGStreamer, Display, TEXT("GstCore: Init SUCCESS"));
	}
	else
	{
		UE_LOG(LogGStreamer, Error, TEXT("GstCore: Init FAILED"));
	}
}

void FGStreamerModule::ShutdownModule()
{
	GST_LOG_DBG(TEXT("ShutdownModule"));

	FGstCoreImpl::Deinit();

	SHUT_PROFILER;
}

IMPLEMENT_MODULE(FGStreamerModule, GStreamer)
