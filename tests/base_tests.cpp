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

#include "azoth/base/attr/force_inline.hpp"
#include "azoth/base/attr/force_inline_lambda.hpp"
#include "azoth/base/config/platform.hpp"
#include "azoth/base/config/sanitizers.hpp"
#include "azoth/base/config/threading.hpp"
#include "azoth/base/pp/forward.hpp"
#include "azoth/base/pp/join.hpp"
#include "azoth/base/pp/likely.hpp"
#include "azoth/base/pp/noexcept.hpp"
#include "azoth/base/pp/stringify.hpp"
#include "azoth/base/pp/unlikely.hpp"

#include <cstring>
#include <print>
#include <type_traits>

static inline int increment(int count) AZO_NOEXCEPT
{
	return AZO_FWD(count) + 1;
}

static inline int conditional_increment(int count) AZO_NOEXCEPT_COND(true)
{
	return count + 1;
}

static inline int expression_increment(int count) AZO_NOEXCEPT_EXPR(increment(count))
{
	return increment(count);
}

static_assert(noexcept(increment(0)) == !AZOTH_CONFIG_DISABLE_NOEXCEPT);
static_assert(noexcept(conditional_increment(0)) == !AZOTH_CONFIG_DISABLE_NOEXCEPT);
static_assert(noexcept(expression_increment(0)) == !AZOTH_CONFIG_DISABLE_NOEXCEPT);
static_assert(AZOTH_CONFIG_DISABLE_FORCE_INLINE == 0 || AZOTH_CONFIG_DISABLE_FORCE_INLINE == 1);
static_assert(!AZOTH_CONFIG_DISABLE_FORCE_INLINE || sizeof(AZO_STRINGIFY(AZO_FORCE_INLINE)) == 7);
static_assert(!AZOTH_CONFIG_DISABLE_FORCE_INLINE || sizeof(AZO_STRINGIFY(AZO_FORCE_INLINE_LAMBDA)) == 1);
static_assert(std::is_same_v<decltype(AZO_FWD(*static_cast<int *>(nullptr))), int &>);
static_assert(std::is_same_v<decltype(AZO_FWD(0)), int &&>);

static_assert(AZOTH_ASAN_ENABLED == 0 || AZOTH_ASAN_ENABLED == 1);
static_assert(AZOTH_TSAN_ENABLED == 0 || AZOTH_TSAN_ENABLED == 1);
static_assert(AZOTH_CPU_X64 + AZOTH_CPU_ARM == 1);
static_assert(AZOTH_COMPILER_MSVC + AZOTH_COMPILER_CLANG + AZOTH_COMPILER_GCC == 1);
static_assert(AZOTH_LITTLE_ENDIAN + AZOTH_BIG_ENDIAN == 1);
static_assert(AZOTH_64BIT == 1 && AZOTH_32BIT == 0);
static_assert(AZOTH_OS_WINDOWS + AZOTH_OS_APPLE + AZOTH_OS_LINUX + AZOTH_OS_FREEBSD == 1);
static_assert(AZOTH_OS_APPLE == AZOTH_OS_MAC + AZOTH_OS_IOS);
static_assert(AZOTH_OS_POSIX + AZOTH_OS_WINDOWS == 1);
static_assert(AZOTH_WIN32_THREADS + AZOTH_POSIX_THREADS == 1);
static_assert(azo::platform::is_windows() == (AZOTH_OS_WINDOWS == 1));
static_assert(azo::platform::is_posix() == (AZOTH_OS_POSIX == 1));
static_assert(azo::platform::is_64bit());
static_assert(sizeof(void *) == 8);

#define AZOTH_BASE_TEST_VALUE 128
static_assert(AZO_PP_JOIN(AZOTH_BASE_TEST_, VALUE) == 128);

int main()
{
	int failures = 0;
	if (increment(7) != 8 || conditional_increment(7) != 8 || expression_increment(7) != 8)
	{
		++failures;
	}

	if (std::strcmp(AZO_STRINGIFY(AZOTH_BASE_TEST_VALUE), "128") != 0)
	{
		std::println("AZO_STRINGIFY did not expand its argument");
		++failures;
	}

	const bool debug =
#ifdef NDEBUG
		false;
#else
		true;
#endif
	if (azo::platform::is_debug_build() != debug)
	{
		std::println("is_debug_build disagrees with NDEBUG");
		++failures;
	}

	if (AZO_UNLIKELY(failures != 0) || !AZO_LIKELY(failures == 0))
	{
		return 1;
	}

	return 0;
}
