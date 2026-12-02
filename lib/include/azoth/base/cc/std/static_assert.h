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

#ifndef __cplusplus
	#include "azoth/base/cc/config/std.h"

	#if __STDC_VERSION__ == 201710L || !INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(static_assert)
		#include <assert.h>
		// MSVC takes a lone condition. UCRT and glibc assert.h redefine static_assert as _Static_assert on each include.
		#if !defined(_MSC_VER) || defined(__clang__)
			#ifdef static_assert
				#undef static_assert
			#endif
			// The adapter adds C17's required message when only a condition is supplied.
			#ifndef INTERNAL_AZOTH_STATIC_ASSERT_SELECT
				#define INTERNAL_AZOTH_STATIC_ASSERT_1(condition)						  _Static_assert(condition, #condition)
				#define INTERNAL_AZOTH_STATIC_ASSERT_2(condition, message)				  _Static_assert(condition, message)
				#define INTERNAL_AZOTH_STATIC_ASSERT_SELECT(first, second, selected, ...) selected
			#endif
			#ifdef __clang__
				#pragma clang diagnostic push
				#pragma clang diagnostic ignored "-Wkeyword-macro"
			#endif
			#if defined(_MSC_VER) || defined(__GLIBC__)
				// The UCRT and glibc redefinition of static_assert still reaches an adapter on _Static_assert.
				#define static_assert _Static_assert
				#define _Static_assert(...)                                                                                                                    \
					INTERNAL_AZOTH_STATIC_ASSERT_SELECT(__VA_ARGS__, INTERNAL_AZOTH_STATIC_ASSERT_2, INTERNAL_AZOTH_STATIC_ASSERT_1, unused)(__VA_ARGS__)
			#else
				#define static_assert(...)                                                                                                                     \
					INTERNAL_AZOTH_STATIC_ASSERT_SELECT(__VA_ARGS__, INTERNAL_AZOTH_STATIC_ASSERT_2, INTERNAL_AZOTH_STATIC_ASSERT_1, unused)(__VA_ARGS__)
			#endif
			#ifdef __clang__
				#pragma clang diagnostic pop
			#endif
		#endif
	#endif
#endif
