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

#ifdef AZOTH_TEST_STANDARD_HEADERS_FIRST
	#include <assert.h>
	#include <stdalign.h>
	#include <stdbool.h>
#endif

#include "azoth/base/cc/attr/deprecated.h"
#include "azoth/base/cc/attr/fallthrough.h"
#include "azoth/base/cc/attr/maybe_unused.h"
#include "azoth/base/cc/attr/nodiscard.h"
#include "azoth/base/cc/attr/noreturn.h"
#include "azoth/base/cc/config/std.h"
#include "azoth/base/cc/pp/unreachable.h"
#include "azoth/base/cc/std/alignas.h"
#include "azoth/base/cc/std/alignof.h"
#include "azoth/base/cc/std/bool.h"
#include "azoth/base/cc/std/static_assert.h"
#include "azoth/base/cc/std/thread_local.h"
#include "azoth/base/cc/std/typeof.h"
#include "azoth/base/cc/std/typeof_unqual.h"

static_assert(sizeof(bool) == 1);
static_assert(true && !false, "true and false");
static_assert(alignof(int) == sizeof(int));

#if __STDC_VERSION__ == 201710L
static_assert(!AZOTH_CC_HAS_NATIVE_BOOL);
#endif

#if AZOTH_CC_HAS_NATIVE_BOOL
static_assert(_Generic(true, bool: 1, default: 0));
#endif

#if AZOTH_CC_HAS_CONSTEXPR
constexpr int constant = 7;
static_assert(constant == 7);
#endif

#if AZOTH_CC_HAS_NULLPTR
static_assert(_Generic(nullptr, void *: 0, default: 1));
#endif

#if AZOTH_CC_HAS_BITINT
static_assert(sizeof(unsigned _BitInt(8)) == 1);
#endif

struct aligned_block
{
	alignas(16) unsigned char bytes[16];
};

static thread_local int counter;

AZO_ATTR_NODISCARD static int next(void)
{
	return ++counter;
}

static int classify(int value)
{
	switch (value)
	{
	case 0:	 value = 1; AZO_ATTR_FALLTHROUGH;
	case 1:	 return value;
	default: return -1;
	}
}

int main(void)
{
	AZO_ATTR_MAYBE_UNUSED struct aligned_block block = { { 0 } };
#if AZOTH_CC_HAS_TYPEOF
	typeof(counter) copy = next();
#else
	int copy = next();
#endif
#if AZOTH_CC_HAS_TYPEOF_UNQUAL
	const int qualified					 = copy;
	typeof_unqual(qualified) unqualified = 0;
	unqualified							 = qualified;
	if (unqualified != copy)
		return 1;
#endif
#if AZOTH_CC_HAS_AUTO
	auto inferred = 1.5;
	static_assert(_Generic(inferred, double: 1, default: 0));
	if (inferred != 1.5)
		return 1;
#endif
#if AZOTH_CC_HAS_NULLPTR
	int * null_pointer = nullptr;
	if (null_pointer != 0)
		return 1;
#endif
	return (copy == 1 && classify(0) == 1 && classify(7) == -1) ? 0 : 1;
}
