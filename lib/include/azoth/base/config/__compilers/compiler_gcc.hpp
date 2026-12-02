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

// IWYU pragma: private, include "azoth/base/config/platform.hpp"

#ifndef __GNUC__
	#error This file should only be included on GCC.
#endif

#define AZOTH_COMPILER_GCC	   1
#define AZOTH_COMPILER_VERSION ((__GNUC__ * 100) + (__GNUC_MINOR__ * 10))

#if defined(__cplusplus) && __cplusplus < 202302L
	#error Azoth requires C++23.
#endif

#ifdef __EXCEPTIONS
	#define AZOTH_COMPILER_EXCEPTIONS 1
#else
	#define AZOTH_COMPILER_EXCEPTIONS 0
#endif
#ifdef __GXX_RTTI
	#define AZOTH_COMPILER_RTTI 1
#else
	#define AZOTH_COMPILER_RTTI 0
#endif
