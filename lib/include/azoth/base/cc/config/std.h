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

#if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 201710L)
	#error These headers require C17 or newer.
#endif

#ifdef __cplusplus
	#define INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(keyword) 0
#elif defined(__is_identifier)
	// Token pasting keeps compatibility macros from changing keyword spellings.
	#define INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(keyword) INTERNAL_AZOTH_CSTD_NATIVE_##keyword
	#define INTERNAL_AZOTH_CSTD_NATIVE_bool					(!__is_identifier(bool))
	#define INTERNAL_AZOTH_CSTD_NATIVE_true					(!__is_identifier(true))
	#define INTERNAL_AZOTH_CSTD_NATIVE_false				(!__is_identifier(false))
	#define INTERNAL_AZOTH_CSTD_NATIVE_alignas				(!__is_identifier(alignas))
	#define INTERNAL_AZOTH_CSTD_NATIVE_alignof				(!__is_identifier(alignof))
	#define INTERNAL_AZOTH_CSTD_NATIVE_thread_local			(!__is_identifier(thread_local))
	#define INTERNAL_AZOTH_CSTD_NATIVE_static_assert		(!__is_identifier(static_assert))
	#define INTERNAL_AZOTH_CSTD_NATIVE_nullptr				(!__is_identifier(nullptr))
	#define INTERNAL_AZOTH_CSTD_NATIVE_constexpr			(!__is_identifier(constexpr))
	#define INTERNAL_AZOTH_CSTD_NATIVE_typeof				(!__is_identifier(typeof))
	#define INTERNAL_AZOTH_CSTD_NATIVE_typeof_unqual		(!__is_identifier(typeof_unqual))
#elif defined(_MSC_VER)
	#define INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(keyword) (__STDC_VERSION__ >= 202311L && INTERNAL_AZOTH_CSTD_NATIVE_##keyword)
	#define INTERNAL_AZOTH_CSTD_NATIVE_bool					0
	#define INTERNAL_AZOTH_CSTD_NATIVE_true					0
	#define INTERNAL_AZOTH_CSTD_NATIVE_false				0
	#define INTERNAL_AZOTH_CSTD_NATIVE_alignas				0
	#define INTERNAL_AZOTH_CSTD_NATIVE_alignof				0
	#define INTERNAL_AZOTH_CSTD_NATIVE_thread_local			(_MSC_VER >= 1938)
	#define INTERNAL_AZOTH_CSTD_NATIVE_static_assert		(_MSC_VER >= 1928)
	#define INTERNAL_AZOTH_CSTD_NATIVE_nullptr				0
	#define INTERNAL_AZOTH_CSTD_NATIVE_constexpr			0
	#define INTERNAL_AZOTH_CSTD_NATIVE_typeof				(_MSC_FULL_VER >= 193933428)
	#define INTERNAL_AZOTH_CSTD_NATIVE_typeof_unqual		(_MSC_FULL_VER >= 193933428)
#elif __STDC_VERSION__ >= 202311L || (defined(__GNUC__) && __GNUC__ >= 13 && __STDC_VERSION__ > 201710L)
	#define INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(keyword) 1
#else
	#define INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(keyword) 0
#endif

#if defined(__cplusplus) || INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(bool)
	#define AZOTH_CC_HAS_NATIVE_BOOL 1
#else
	#define AZOTH_CC_HAS_NATIVE_BOOL 0
#endif

#if defined(__cplusplus) || INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(nullptr)
	#define AZOTH_CC_HAS_NULLPTR 1
#else
	#define AZOTH_CC_HAS_NULLPTR 0
#endif

#if defined(__cplusplus) || INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(constexpr)
	#define AZOTH_CC_HAS_CONSTEXPR 1
#else
	#define AZOTH_CC_HAS_CONSTEXPR 0
#endif

#if defined(__cplusplus) || (__STDC_VERSION__ >= 202311L && (!defined(_MSC_VER) || defined(__clang__)))
	#define AZOTH_CC_HAS_AUTO 1
#else
	#define AZOTH_CC_HAS_AUTO 0
#endif

#if !defined(__cplusplus) && __STDC_VERSION__ >= 202000L && defined(__BITINT_MAXWIDTH__)
	#define AZOTH_CC_HAS_BITINT 1
#else
	#define AZOTH_CC_HAS_BITINT 0
#endif

#if defined(_MSC_VER) && !defined(__clang__) && !defined(__cplusplus) && _MSC_VER < 1938 && defined(AZOTH_CONFIG_NO_EXTENSIONS)
	#define AZOTH_CC_HAS_THREAD_LOCAL 0
#else
	#define AZOTH_CC_HAS_THREAD_LOCAL 1
#endif

#ifdef __cplusplus
	#define AZOTH_CC_HAS_TYPEOF 0
#elif INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(typeof)
	#define AZOTH_CC_HAS_TYPEOF 1
#elif !defined(AZOTH_CONFIG_NO_EXTENSIONS) && (defined(__GNUC__) || defined(__clang__) || (defined(_MSC_FULL_VER) && _MSC_FULL_VER >= 193933428))
	#define AZOTH_CC_HAS_TYPEOF 1
#else
	#define AZOTH_CC_HAS_TYPEOF 0
#endif

#ifdef __cplusplus
	#define AZOTH_CC_HAS_TYPEOF_UNQUAL 0
#elif INTERNAL_AZOTH_CSTD_HAS_NATIVE_KEYWORD(typeof_unqual)
	#define AZOTH_CC_HAS_TYPEOF_UNQUAL 1
#elif !defined(AZOTH_CONFIG_NO_EXTENSIONS) && defined(__clang__)
	#if !__is_identifier(__typeof_unqual__)
		#define AZOTH_CC_HAS_TYPEOF_UNQUAL 1
	#else
		#define AZOTH_CC_HAS_TYPEOF_UNQUAL 0
	#endif
#elif !defined(AZOTH_CONFIG_NO_EXTENSIONS) && ((defined(__GNUC__) && __GNUC__ >= 13) || (defined(_MSC_FULL_VER) && _MSC_FULL_VER >= 193933428))
	#define AZOTH_CC_HAS_TYPEOF_UNQUAL 1
#else
	#define AZOTH_CC_HAS_TYPEOF_UNQUAL 0
#endif
