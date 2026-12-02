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

#include "azoth/base/pp/has_attribute.hpp"

// MSVC needs its vendor attribute because the standard spelling keeps its old ABI layout.
#if defined(__cplusplus) && (AZOTH_HAS_ATTRIBUTE(msvc::no_unique_address) || (defined(__RESHARPER__) && defined(_MSC_VER)))
	#define AZO_ATTR_NO_UNIQUE_ADDRESS [[msvc::no_unique_address]]
#elif defined(__cplusplus) && AZOTH_HAS_ATTRIBUTE(no_unique_address)
	#define AZO_ATTR_NO_UNIQUE_ADDRESS [[no_unique_address]]
#else
	#define AZO_ATTR_NO_UNIQUE_ADDRESS
#endif
