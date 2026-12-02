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

#include "azoth/base/cc/std/static_assert.h"

#include "azoth/base/config/platform.hpp"
#include "azoth/base/config/sanitizers.hpp"
#include "azoth/base/config/threading.hpp"
#include "azoth/base/pp/discard.hpp"
#include "azoth/base/pp/forward.hpp"
#include "azoth/base/pp/noexcept.hpp"
#include "azoth/base/pp/stringify.hpp"

static inline int increment(int count) AZO_NOEXCEPT
{
	return AZO_FWD(count) + 1;
}

static int conditional_increment(int count) AZO_NOEXCEPT_COND(cpp_only_condition)
{
	return count + 1;
}

static int expression_increment(int count) AZO_NOEXCEPT_EXPR(cpp_only_expression)
{
	return count + 1;
}

static_assert(AZOTH_CPU_X64 + AZOTH_CPU_ARM == 1, "CPU detection");
static_assert(AZOTH_COMPILER_MSVC + AZOTH_COMPILER_CLANG + AZOTH_COMPILER_GCC == 1, "Compiler detection");
static_assert(AZOTH_LITTLE_ENDIAN + AZOTH_BIG_ENDIAN == 1, "Byte order detection");
static_assert(AZOTH_OS_WINDOWS + AZOTH_OS_APPLE + AZOTH_OS_LINUX + AZOTH_OS_FREEBSD == 1, "OS detection");
static_assert(AZOTH_WIN32_THREADS + AZOTH_POSIX_THREADS == 1, "Threading detection");
static_assert(AZOTH_COMPILER_EXCEPTIONS == 0 && AZOTH_COMPILER_RTTI == 0, "C compiler features");
static_assert(AZOTH_ASAN_ENABLED == 0 || AZOTH_ASAN_ENABLED == 1, "ASan detection");
static_assert(AZOTH_TSAN_ENABLED == 0 || AZOTH_TSAN_ENABLED == 1, "TSan detection");
static_assert(sizeof(AZO_STRINGIFY(AZO_NOEXCEPT)) == 1, "C exception specification");

int main(void)
{
	int count		= 7;
	int evaluations = 0;
	AZO_FWD(count)	= 8;
	AZO_DISCARD(AZO_FWD(++evaluations));

	return count != 8 || evaluations != 1 || increment(7) != 8 || conditional_increment(7) != 8 || expression_increment(7) != 8;
}
