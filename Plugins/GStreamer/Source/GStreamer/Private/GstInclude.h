#pragma once

// GStreamer Include Wrapper
// Use this header instead of directly including <gst/gst.h> and related headers.
//
// IMPORTANT: Include this header AS THE VERY FIRST INCLUDE in .cpp files!
// GLib defines 'GError' as a typedef, but UE's CoreGlobals.h declares
// 'GError' as an extern variable. These conflict if UE headers are included first.
//
// Correct usage in .cpp files:
//   #include "GstInclude.h"  // FIRST!
//   #include "GstCoreImpl.h"
//   // ... other includes

// Check that no UE headers have been included yet
#ifdef COREMINIMAL_H
#error "GstInclude.h must be included before CoreMinimal.h or any UE headers!"
#endif

// Platform detection without UE headers
#if defined(__linux__) || defined(__linux)
#define GST_PLATFORM_LINUX 1
#else
#define GST_PLATFORM_LINUX 0
#endif

#if GST_PLATFORM_LINUX
// Suppress warnings for undefined macros in glibc headers
// UE5's bundled clang uses a CentOS 7 sysroot which lacks some modern glibc macros
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wundef"
#pragma clang diagnostic ignored "-Wexpansion-to-defined"
#pragma clang diagnostic ignored "-Wreserved-id-macro"
#pragma clang diagnostic ignored "-Wdeprecated-register"
#pragma clang diagnostic ignored "-Wmissing-noreturn"
#endif

#ifdef _MSC_VER
// The GLib/GStreamer headers test undefined macros and cast function pointers; newer UE build settings make those errors.
#pragma warning(push)
#pragma warning(disable : 4668 4191)
#endif

// GStreamer core includes - these must come before UE headers!
#include <gst/gst.h>
#include <gst/gstregistry.h>
#include <gst/video/video-format.h>
#include <gst/app/gstappsrc.h>
#include <gst/app/gstappsink.h>

#ifdef _MSC_VER
#pragma warning(pop)
#endif

#if GST_PLATFORM_LINUX
#pragma clang diagnostic pop
#endif

// Now hide GLib's GError before including UE headers
// UE will declare its own GError, and we'll use GLib's via the _GError struct name
typedef struct _GError GLibError;
#define GError UE_GError_Hidden_By_GstInclude

// Include UE's shared header (which brings in CoreMinimal.h)
#include "Shared.h"

// Restore access to GLib's GError type
#undef GError
typedef struct _GError GError;
