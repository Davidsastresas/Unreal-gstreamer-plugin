# GStreamer Minimal Bundle Copy Script
# This script copies the minimal required GStreamer files into the plugin's ThirdParty directory

param(
    [string]$GStreamerRoot = "C:\gstreamer\1.0\msvc_x86_64",
    [string]$PluginRoot = "$PSScriptRoot\Plugins\GStreamer\ThirdParty\GStreamer\Win64"
)

Write-Host "GStreamer Minimal Bundle Copy Script" -ForegroundColor Cyan
Write-Host "=====================================" -ForegroundColor Cyan
Write-Host ""

# Verify GStreamer installation exists
if (-not (Test-Path $GStreamerRoot)) {
    Write-Host "ERROR: GStreamer not found at: $GStreamerRoot" -ForegroundColor Red
    Write-Host "Please specify the correct path using: .\copy_gstreamer_files.ps1 -GStreamerRoot 'C:\path\to\gstreamer'" -ForegroundColor Yellow
    exit 1
}

Write-Host "Source: $GStreamerRoot" -ForegroundColor Green
Write-Host "Target: $PluginRoot" -ForegroundColor Green
Write-Host ""

# Create target directories
Write-Host "Creating directory structure..." -ForegroundColor Yellow
New-Item -ItemType Directory -Force -Path "$PluginRoot\bin" | Out-Null
New-Item -ItemType Directory -Force -Path "$PluginRoot\lib\gstreamer-1.0" | Out-Null
New-Item -ItemType Directory -Force -Path "$PluginRoot\include" | Out-Null

# Core runtime DLLs (bin/)
Write-Host "Copying core runtime DLLs..." -ForegroundColor Yellow
$coreDlls = @(
    # GLib core
    "glib-2.0-0.dll",
    "gobject-2.0-0.dll",
    "gmodule-2.0-0.dll",
    "gthread-2.0-0.dll",
    "gio-2.0-0.dll",

    # GStreamer core
    "gstreamer-1.0-0.dll",
    "gstbase-1.0-0.dll",
    "gstcontroller-1.0-0.dll",
    "gstnet-1.0-0.dll",

    # GStreamer video/app support
    "gstvideo-1.0-0.dll",
    "gstaudio-1.0-0.dll",
    "gstapp-1.0-0.dll",
    "gsttag-1.0-0.dll",
    "gstpbutils-1.0-0.dll",
    "gstrtp-1.0-0.dll",
    "gstrtsp-1.0-0.dll",
    "gstsdp-1.0-0.dll",

    # Dependencies
    "intl-8.dll",
    "ffi-8.dll",
    "orc-0.4-0.dll",
    "z-1.dll",
    "bz2-1.dll"
)

$copiedDlls = 0
$missingDlls = @()

foreach ($dll in $coreDlls) {
    $source = Join-Path "$GStreamerRoot\bin" $dll
    if (Test-Path $source) {
        Copy-Item $source "$PluginRoot\bin\" -Force
        $copiedDlls++
    } else {
        $missingDlls += $dll
    }
}

Write-Host "  Copied $copiedDlls DLLs" -ForegroundColor Green
if ($missingDlls.Count -gt 0) {
    Write-Host "  Warning: Missing DLLs (may not be needed): $($missingDlls -join ', ')" -ForegroundColor Yellow
}

# Plugin DLLs (lib/gstreamer-1.0/)
Write-Host "Copying GStreamer plugins..." -ForegroundColor Yellow
$plugins = @(
    # Core plugins
    "gstcoreelements.dll",

    # Playback
    "gstplayback.dll",
    "gsttypefindfunctions.dll",

    # Video
    "gstvideoconvertscale.dll",
    "gstvideotestsrc.dll",
    "gstvideoparsersbad.dll",

    # App support
    "gstapp.dll",

    # Network/streaming
    "gsttcp.dll",
    "gstudp.dll",
    "gstrtsp.dll",
    "gstrtp.dll",
    "gstrtpmanager.dll",

    # Codecs (add as needed)
    "gstvideocodec.dll",
    "gstx264.dll",
    "gstopenh264.dll",
    "gstvpx.dll",

    # File I/O
    "gstisomp4.dll",
    "gstmatroska.dll",
    "gstavi.dll",

    # Audio (if needed)
    "gstaudioconvert.dll",
    "gstaudioresample.dll",
    "gstaudiotestsrc.dll",

    # Utils
    "gstautodetect.dll"
)

$copiedPlugins = 0
$missingPlugins = @()

foreach ($plugin in $plugins) {
    $source = Join-Path "$GStreamerRoot\lib\gstreamer-1.0" $plugin
    if (Test-Path $source) {
        Copy-Item $source "$PluginRoot\lib\gstreamer-1.0\" -Force
        $copiedPlugins++
    } else {
        $missingPlugins += $plugin
    }
}

Write-Host "  Copied $copiedPlugins plugins" -ForegroundColor Green
if ($missingPlugins.Count -gt 0) {
    Write-Host "  Warning: Missing plugins (may not exist in your version): $($missingPlugins -join ', ')" -ForegroundColor Yellow
}

# Import libraries (lib/*.lib)
Write-Host "Copying import libraries (.lib)..." -ForegroundColor Yellow
$libs = @(
    "glib-2.0.lib",
    "gobject-2.0.lib",
    "gstreamer-1.0.lib",
    "gstvideo-1.0.lib",
    "gstapp-1.0.lib"
)

$copiedLibs = 0
foreach ($lib in $libs) {
    $source = Join-Path "$GStreamerRoot\lib" $lib
    if (Test-Path $source) {
        Copy-Item $source "$PluginRoot\lib\" -Force
        $copiedLibs++
    }
}

Write-Host "  Copied $copiedLibs import libraries" -ForegroundColor Green

# Include files (entire directory structure)
Write-Host "Copying header files..." -ForegroundColor Yellow
$includeSubdirs = @(
    "glib-2.0",
    "gstreamer-1.0"
)

foreach ($subdir in $includeSubdirs) {
    $source = Join-Path "$GStreamerRoot\include" $subdir
    if (Test-Path $source) {
        Copy-Item $source "$PluginRoot\include\" -Recurse -Force
        Write-Host "  Copied $subdir headers" -ForegroundColor Green
    }
}

# Copy glib-2.0 config header from lib
$glibConfig = Join-Path "$GStreamerRoot\lib\glib-2.0\include\glibconfig.h"
if (Test-Path $glibConfig) {
    New-Item -ItemType Directory -Force -Path "$PluginRoot\lib\glib-2.0\include" | Out-Null
    Copy-Item $glibConfig "$PluginRoot\lib\glib-2.0\include\" -Force
    Write-Host "  Copied glibconfig.h" -ForegroundColor Green
}

# Summary
Write-Host ""
Write-Host "=====================================" -ForegroundColor Cyan
Write-Host "Copy complete!" -ForegroundColor Green
Write-Host ""

# Calculate total size
$totalSize = (Get-ChildItem -Path $PluginRoot -Recurse | Measure-Object -Property Length -Sum).Sum / 1MB
Write-Host "Total bundled size: $([math]::Round($totalSize, 2)) MB" -ForegroundColor Cyan

Write-Host ""
Write-Host "Next steps:" -ForegroundColor Yellow
Write-Host "1. Review copied files in: $PluginRoot" -ForegroundColor White
Write-Host "2. Update GStreamer.Build.cs to use bundled paths" -ForegroundColor White
Write-Host "3. Update GStreamerModule.cpp initialization logic" -ForegroundColor White
