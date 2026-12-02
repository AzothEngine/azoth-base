// Copyright (c) 2026 Ian Pike.
// SPDX-License-Identifier: LicenseRef-Azoth-Public-1.0 OR LicenseRef-Azoth-Commercial
//
// Licensed under the Azoth Public License, Version 1.0 (the "License"). You may
// not use this file except in compliance with the License. You may obtain a copy
// of the License in LICENSES/LicenseRef-Azoth-Public-1.0.txt or in a LICENSE
// file at the root of the repository or package that contains this file.
//
// Unless a Commercial License covers it, copying, modifying, distributing,
// deploying, installing, or running this file, or Training an AI System on it,
// with notice of the License accepts the License as its Section 8 provides. The
// License allows noncommercial use only, requires everything built from this
// file, including trained models and their weights, to be shared under the
// License with its source, and forbids Military Use and License Washing. Text
// and data mining of this file is reserved under Section 11.5 of the License.
//
// This file is provided "AS IS", WITHOUT WARRANTY OF ANY KIND. See the License
// for the terms governing it.
//
// Commercial licensing: ianpike98cs@gmail.com.

#pragma once

// IWYU pragma: always_keep

#include "azoth/base/pp/noexcept.hpp"

#if defined(__aarch64__) || defined(_M_ARM64) || defined(_M_ARM64EC) || defined(__arm64ec__)
	#define AZOTH_CPU_ARM 1
#elif defined(__x86_64__) || defined(_M_X64)
	#define AZOTH_CPU_X64 1
	// The x86-64 floor is AVX2 with FMA F16C BMI1 and BMI2. MSVC defines only __AVX2__ for /arch:AVX2.
	#if !defined(__AVX2__) ||                                                                                                                                  \
		((!defined(__FMA__) || !defined(__F16C__) || !defined(__BMI__) || !defined(__BMI2__)) && !(defined(_MSC_VER) && !defined(__clang__)))
		#error x86-64 builds require AVX2, FMA, F16C, BMI1 and BMI2. Build with -mavx2 -mfma -mf16c -mbmi -mbmi2 or /arch:AVX2.
	#endif
#elif defined(__i386) || defined(_M_IX86) || defined(__arm__)
	#error 32-bit platforms are not supported.
#else
	#error Unknown CPU architecture
#endif

#if defined(_WIN32) || defined(_WIN64)
	#define AZOTH_OS_WINDOWS 1
#elif defined(__APPLE__)
	#define AZOTH_OS_APPLE 1
	#define AZOTH_OS_POSIX 1
	#include "TargetConditionals.h" // IWYU pragma: keep
	#if TARGET_OS_OSX
		#define AZOTH_OS_MAC 1
	#elif TARGET_OS_IPHONE
		#define AZOTH_OS_IOS 1
	#else
		#error Unknown Apple platform
	#endif
#elif defined(__ANDROID__)
	#define AZOTH_OS_ANDROID 1
	#define AZOTH_OS_LINUX	 1
	#define AZOTH_OS_POSIX	 1
#elif defined(__linux__)
	#define AZOTH_OS_LINUX 1
	#define AZOTH_OS_POSIX 1
#elif defined(__FreeBSD__)
	#define AZOTH_OS_FREEBSD 1
	#define AZOTH_OS_POSIX	 1
#else
	#error Unknown operating system
#endif

#ifdef _MSC_VER
	// ReSharper disable once CppUnusedIncludeDirective
	#include "azoth/base/config/__compilers/compiler_msvc.hpp"
#elif defined(__clang__)
	// ReSharper disable once CppUnusedIncludeDirective
	#include "azoth/base/config/__compilers/compiler_clang.hpp"
#elif defined(__GNUC__)
	// ReSharper disable once CppUnusedIncludeDirective
	#include "azoth/base/config/__compilers/compiler_gcc.hpp"
#else
	#error Unknown compiler
#endif

// NOLINTNEXTLINE: Don't assume this is always true.
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
	#define AZOTH_LITTLE_ENDIAN 1
#elif defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
	#define AZOTH_BIG_ENDIAN 1
#elif defined(_WIN32) || defined(__x86_64__) || defined(__aarch64__) || defined(_M_ARM64)
	// Every desktop and console target azoth supports is little endian.
	#define AZOTH_LITTLE_ENDIAN 1
#else
	#error Unable to determine endianness
#endif

// _DEBUG or DEBUG or a missing NDEBUG selects debug unless the build pins a mode.
#if !defined(AZOTH_CONFIG_DEBUG) && !defined(AZOTH_CONFIG_RELEASE)
	#if defined(_DEBUG) || defined(DEBUG) || !defined(NDEBUG)
		#define AZOTH_CONFIG_DEBUG
	#else
		#define AZOTH_CONFIG_RELEASE
	#endif
#endif

// Pointer-width flags for #if. sizeof(void *) is unavailable there.
#if defined(_WIN64) || defined(__x86_64__) || defined(__aarch64__) || defined(__LP64__) || defined(_M_ARM64)
	#define AZOTH_64BIT 1
	#define AZOTH_32BIT 0
#else
	#define AZOTH_64BIT 0
	#define AZOTH_32BIT 1
#endif

#ifndef AZOTH_CPU_X64
	#define AZOTH_CPU_X64 0
#endif
#ifndef AZOTH_CPU_ARM
	#define AZOTH_CPU_ARM 0
#endif
#ifndef AZOTH_OS_WINDOWS
	#define AZOTH_OS_WINDOWS 0
#endif
#ifndef AZOTH_OS_APPLE
	#define AZOTH_OS_APPLE 0
#endif
#ifndef AZOTH_OS_MAC
	#define AZOTH_OS_MAC 0
#endif
#ifndef AZOTH_OS_IOS
	#define AZOTH_OS_IOS 0
#endif
#ifndef AZOTH_OS_ANDROID
	#define AZOTH_OS_ANDROID 0
#endif
#ifndef AZOTH_OS_LINUX
	#define AZOTH_OS_LINUX 0
#endif
#ifndef AZOTH_OS_FREEBSD
	#define AZOTH_OS_FREEBSD 0
#endif
#ifndef AZOTH_OS_POSIX
	#define AZOTH_OS_POSIX 0
#endif
#ifndef AZOTH_COMPILER_MSVC
	#define AZOTH_COMPILER_MSVC 0
#endif
#ifndef AZOTH_COMPILER_CLANG
	#define AZOTH_COMPILER_CLANG 0
#endif
#ifndef AZOTH_COMPILER_GCC
	#define AZOTH_COMPILER_GCC 0
#endif
#ifndef AZOTH_LITTLE_ENDIAN
	#define AZOTH_LITTLE_ENDIAN 0
#endif
#ifndef AZOTH_BIG_ENDIAN
	#define AZOTH_BIG_ENDIAN 0
#endif

#include "../pp/noexcept.hpp"

#ifdef __cplusplus
namespace azo::platform
{
	[[nodiscard]] constexpr bool is_windows() AZO_NOEXCEPT
	{
		return AZOTH_OS_WINDOWS;
	}

	[[nodiscard]] constexpr bool is_apple() AZO_NOEXCEPT
	{
		return AZOTH_OS_APPLE;
	}

	[[nodiscard]] constexpr bool is_mac() AZO_NOEXCEPT
	{
		return AZOTH_OS_MAC;
	}

	[[nodiscard]] constexpr bool is_linux() AZO_NOEXCEPT
	{
		return AZOTH_OS_LINUX;
	}

	[[nodiscard]] constexpr bool is_free_bsd() AZO_NOEXCEPT
	{
		return AZOTH_OS_FREEBSD;
	}

	[[nodiscard]] constexpr bool is_posix() AZO_NOEXCEPT
	{
		return AZOTH_OS_POSIX;
	}

	[[nodiscard]] constexpr bool is_64bit() AZO_NOEXCEPT
	{
		return AZOTH_64BIT;
	}

	[[nodiscard]] constexpr bool is_debug_build() AZO_NOEXCEPT
	{
	#ifdef AZOTH_CONFIG_DEBUG
		return true;
	#else
		return false;
	#endif
	}
} // namespace azo::platform
#endif
