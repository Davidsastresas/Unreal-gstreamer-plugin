using UnrealBuildTool;
using System.IO;
using System;

public class GStreamer : ModuleRules
{
    public GStreamer(ReadOnlyTargetRules Target) : base(Target)
    {
        DefaultBuildSettings = BuildSettingsVersion.V2;
        PCHUsage = PCHUsageMode.NoPCHs; // UseExplicitOrSharedPCHs;
        bUseUnity = false;
        bEnableUndefinedIdentifierWarnings = false;

        PublicDependencyModuleNames.AddRange(
            new string[] {
                "Core",
                "CoreUObject",
                "Engine",
                "InputCore",
                "RHI",
                "RenderCore",
                "Slate",
                "SlateCore"
            }
        );

        if (Target.Platform == UnrealTargetPlatform.Win64)
        {
            // Determine GStreamer root path
            // Priority: 1) Environment variable (for development), 2) Bundled ThirdParty (for distribution)
            string GStreamerRoot = Environment.GetEnvironmentVariable("GSTREAMER_1_0_ROOT_MSVC_X86_64");

            if (string.IsNullOrEmpty(GStreamerRoot))
            {
                // Use bundled GStreamer from ThirdParty
                GStreamerRoot = Path.Combine(ModuleDirectory, "..", "..", "ThirdParty", "GStreamer", "Win64");
                Console.WriteLine("Using bundled GStreamer at: " + GStreamerRoot);
            }
            else
            {
                Console.WriteLine("Using GStreamer from environment variable: " + GStreamerRoot);
            }

            // Verify GStreamer path exists
            if (!Directory.Exists(GStreamerRoot))
            {
                throw new BuildException("GStreamer not found at: " + GStreamerRoot +
                    ". Please install GStreamer or set GSTREAMER_1_0_ROOT_MSVC_X86_64 environment variable.");
            }

            // Include paths
            PrivateIncludePaths.Add(Path.Combine(GStreamerRoot, "include"));
            PrivateIncludePaths.Add(Path.Combine(GStreamerRoot, "include", "gstreamer-1.0"));
            PrivateIncludePaths.Add(Path.Combine(GStreamerRoot, "include", "glib-2.0"));
            PrivateIncludePaths.Add(Path.Combine(GStreamerRoot, "lib", "glib-2.0", "include"));

            // Library paths
            var GStreamerLibPath = Path.Combine(GStreamerRoot, "lib");
            PublicSystemLibraryPaths.Add(GStreamerLibPath);

            // Link libraries
            PublicAdditionalLibraries.Add(Path.Combine(GStreamerLibPath, "glib-2.0.lib"));
            PublicAdditionalLibraries.Add(Path.Combine(GStreamerLibPath, "gobject-2.0.lib"));
            PublicAdditionalLibraries.Add(Path.Combine(GStreamerLibPath, "gstreamer-1.0.lib"));
            PublicAdditionalLibraries.Add(Path.Combine(GStreamerLibPath, "gstvideo-1.0.lib"));
            PublicAdditionalLibraries.Add(Path.Combine(GStreamerLibPath, "gstapp-1.0.lib"));

            // Delay-load DLLs
            PublicDelayLoadDLLs.Add("glib-2.0-0.dll");
            PublicDelayLoadDLLs.Add("gobject-2.0-0.dll");
            PublicDelayLoadDLLs.Add("gstreamer-1.0-0.dll");
            PublicDelayLoadDLLs.Add("gstvideo-1.0-0.dll");
            PublicDelayLoadDLLs.Add("gstapp-1.0-0.dll");

            // Stage runtime DLLs for packaged builds
            string BinPath = Path.Combine(GStreamerRoot, "bin");
            if (Directory.Exists(BinPath))
            {
                RuntimeDependencies.Add(Path.Combine(BinPath, "*.dll"));
            }

            // Stage plugin DLLs
            string PluginPath = Path.Combine(GStreamerRoot, "lib", "gstreamer-1.0");
            if (Directory.Exists(PluginPath))
            {
                RuntimeDependencies.Add(Path.Combine(PluginPath, "*.dll"));
            }
        }
    }
}
