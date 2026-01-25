using UnrealBuildTool;
using System.IO;
using System;
using System.Diagnostics;

public class GStreamer : ModuleRules
{
    private string RunPkgConfig(string args)
    {
        try
        {
            ProcessStartInfo startInfo = new ProcessStartInfo
            {
                FileName = "pkg-config",
                Arguments = args,
                RedirectStandardOutput = true,
                UseShellExecute = false,
                CreateNoWindow = true
            };
            using (Process process = Process.Start(startInfo))
            {
                string output = process.StandardOutput.ReadToEnd();
                process.WaitForExit();
                return output.Trim();
            }
        }
        catch
        {
            return "";
        }
    }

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

        if (Target.Platform == UnrealTargetPlatform.Linux)
        {
            // Use system GStreamer via pkg-config
            string GstCflags = RunPkgConfig("--cflags gstreamer-1.0 gstreamer-app-1.0 gstreamer-video-1.0");
            string GstLibs = RunPkgConfig("--libs gstreamer-1.0 gstreamer-app-1.0 gstreamer-video-1.0");

            if (!string.IsNullOrEmpty(GstLibs))
            {
                Console.WriteLine("Using system GStreamer on Linux");

                // Add glibc compatibility defines for UE5's bundled clang
                // These macros are expected by modern glibc headers but not provided
                // by UE5's CentOS 7-based sysroot
                PublicDefinitions.Add("__glibc_clang_prereq(a,b)=0");
                PublicDefinitions.Add("__GLIBC_USE(F)=0");

                // Add include paths using PublicSystemIncludePaths (uses -isystem)
                // Only add GStreamer/GLib specific paths, not generic system paths
                if (!string.IsNullOrEmpty(GstCflags))
                {
                    foreach (string flag in GstCflags.Split(' '))
                    {
                        if (flag.StartsWith("-I"))
                        {
                            string includePath = flag.Substring(2);
                            // Only add paths that are GStreamer or GLib specific
                            if (includePath.Contains("gstreamer") || includePath.Contains("glib"))
                            {
                                PublicSystemIncludePaths.Add(includePath);
                                Console.WriteLine("  Adding include path: " + includePath);
                            }
                        }
                    }
                }

                // Add standard system library path (UE5's bundled linker may not search it by default)
                PublicSystemLibraryPaths.Add("/usr/lib/x86_64-linux-gnu");
                PublicSystemLibraryPaths.Add("/lib/x86_64-linux-gnu");

                // Add library paths and libraries from pkg-config
                foreach (string flag in GstLibs.Split(' '))
                {
                    if (flag.StartsWith("-L"))
                    {
                        string libPath = flag.Substring(2);
                        PublicSystemLibraryPaths.Add(libPath);
                    }
                    else if (flag.StartsWith("-l"))
                    {
                        string libName = flag.Substring(2);
                        PublicSystemLibraries.Add(libName);
                    }
                }

                // Add GStreamer-specific defines
                PublicDefinitions.Add("WITH_GSTREAMER=1");
            }
            else
            {
                Console.WriteLine("WARNING: GStreamer not found on Linux. GStreamer features will be disabled.");
                PublicDefinitions.Add("WITH_GSTREAMER=0");
            }
        }
        else if (Target.Platform == UnrealTargetPlatform.Win64)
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
