#pragma once

// GStreamer Linux Compatibility Header
// This header provides glibc compatibility macros needed when building with
// UE5's bundled clang toolchain on modern Linux distributions.
//
// UE5's binary distribution uses a clang that targets CentOS 7's glibc,
// which lacks some macros that newer glibc versions define.

#if PLATFORM_LINUX

// Suppress the "macro is not defined" warning for glibc macros
// This is needed because system headers may check for these macros
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wundef"
#pragma clang diagnostic ignored "-Wexpansion-to-defined"
#endif

// Define missing glibc macros if not already defined
#ifndef __glibc_clang_prereq
#define __glibc_clang_prereq(major, minor) 0
#endif

#ifndef __GLIBC_USE
#define __GLIBC_USE(F) 0
#endif

// C++ namespace compatibility
#ifndef __BEGIN_NAMESPACE_STD
#define __BEGIN_NAMESPACE_STD
#endif

#ifndef __END_NAMESPACE_STD
#define __END_NAMESPACE_STD
#endif

#ifndef __USING_NAMESPACE_STD
#define __USING_NAMESPACE_STD(name)
#endif

#ifndef __BEGIN_NAMESPACE_C99
#define __BEGIN_NAMESPACE_C99
#endif

#ifndef __END_NAMESPACE_C99
#define __END_NAMESPACE_C99
#endif

// Throw specifier compatibility
#ifndef __THROW
#define __THROW
#endif

#ifndef __THROWNL
#define __THROWNL
#endif

#ifndef __NTH
#define __NTH(fct) fct
#endif

#ifndef __NTHNL
#define __NTHNL(fct) fct
#endif

// Attribute compatibility
#ifndef __nonnull
#define __nonnull(params)
#endif

#ifndef __wur
#define __wur
#endif

#ifndef __attribute_malloc__
#define __attribute_malloc__
#endif

#ifndef __attribute_alloc_size__
#define __attribute_alloc_size__(params)
#endif

#ifndef __attribute_pure__
#define __attribute_pure__
#endif

#ifndef __attribute_const__
#define __attribute_const__
#endif

#ifndef __attribute_deprecated__
#define __attribute_deprecated__
#endif

#ifndef __attribute_format_arg__
#define __attribute_format_arg__(x)
#endif

#ifndef __attribute_format_strfmon__
#define __attribute_format_strfmon__(a,b)
#endif

#ifndef __attribute_noinline__
#define __attribute_noinline__
#endif

// Restrict keyword
#ifndef __restrict
#define __restrict
#endif

#ifndef __restrict_arr
#define __restrict_arr
#endif

// Inline compatibility
#ifndef __extern_inline
#define __extern_inline extern inline
#endif

#ifndef __extern_always_inline
#define __extern_always_inline extern inline
#endif

#ifndef __fortify_function
#define __fortify_function extern inline
#endif

// Leaf attribute
#ifndef __LEAF
#define __LEAF
#endif

#ifndef __LEAF_ATTR
#define __LEAF_ATTR
#endif

#endif // PLATFORM_LINUX
