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

#include "azoth/base/cc/attr/assume.h"
#include "azoth/base/cc/attr/deprecated.h"
#include "azoth/base/cc/attr/fallthrough.h"
#include "azoth/base/cc/attr/maybe_unused.h"
#include "azoth/base/cc/attr/nodiscard.h"
#include "azoth/base/cc/attr/noreturn.h"
#include "azoth/base/cc/pp/unreachable.h"

#include "azoth/base/attr/align_func.hpp"
#include "azoth/base/attr/cold.hpp"
#include "azoth/base/attr/export.hpp"
#include "azoth/base/attr/flag_enum.hpp"
#include "azoth/base/attr/flatten.hpp"
#include "azoth/base/attr/force_inline.hpp"
#include "azoth/base/attr/force_inline_lambda.hpp"
#include "azoth/base/attr/hot.hpp"
#include "azoth/base/attr/import.hpp"
#include "azoth/base/attr/indeterminate.hpp"
#include "azoth/base/attr/lifetime_bound.hpp"
#include "azoth/base/attr/no_inline.hpp"
#include "azoth/base/attr/no_unique_address.hpp"
#include "azoth/base/attr/nullability/nonnull.hpp"
#include "azoth/base/attr/nullability/nonnull_params.hpp"
#include "azoth/base/attr/nullability/null_unspecified.hpp"
#include "azoth/base/attr/nullability/nullable.hpp"
#include "azoth/base/attr/nullability/nullable_result.hpp"
#include "azoth/base/attr/nullability/returns_nonnull.hpp"
#include "azoth/base/attr/packed.hpp"
#include "azoth/base/attr/pure.hpp"
#include "azoth/base/attr/sanitizers/disable_sanitizer_instrumentation.hpp"
#include "azoth/base/attr/sanitizers/no_sanitize.hpp"
#include "azoth/base/attr/sanitizers/no_sanitize_address.hpp"
#include "azoth/base/attr/sanitizers/no_sanitize_coverage.hpp"
#include "azoth/base/attr/sanitizers/no_sanitize_memory.hpp"
#include "azoth/base/attr/sanitizers/no_sanitize_thread.hpp"
#include "azoth/base/attr/sanitizers/no_sanitize_undefined.hpp"
#include "azoth/base/pp/discard.hpp"
#include "azoth/base/pp/has_warning.hpp"
#include "azoth/base/pp/likely.hpp"
#include "azoth/base/pp/restrict.hpp"
#include "azoth/base/pp/unlikely.hpp"

#include <stdlib.h>

AZO_ATTR_NODISCARD AZO_ATTR_PURE AZO_ATTR_HOT AZO_ATTR_NONNULL_PARAMS() static int increment(const int * AZO_ATTR_NONNULL AZO_RESTRICT count)
{
	return *count + 1;
}

AZO_ATTR_DEPRECATED("Use increment") int old_increment(int count);

AZO_ATTR_NORETURN AZO_ATTR_COLD static void attribute_abort(void)
{
	abort();
}

AZO_ATTR_FLATTEN AZO_ATTR_NOINLINE AZO_ATTR_ALIGN_FUNC(32) AZO_ATTR_NO_SANITIZE_ADDRESS AZO_ATTR_NO_SANITIZE_UNDEFINED static int classify(int marker)
{
	switch (marker)
	{
	case 1:	 ++marker; AZO_ATTR_FALLTHROUGH;
	case 2:	 return marker;
	default: AZO_UNREACHABLE();
	}
}

#if AZOTH_HAS_WARNING("-Wassume")
	#pragma clang diagnostic push
	#pragma clang diagnostic ignored "-Wassume"
#endif

static int assumed_increment(int count)
{
	int evaluations = 0;
	AZO_ATTR_ASSUME(++evaluations == 1);
	AZO_ATTR_ASSUME(count >= 0);

	return count + 1 + evaluations;
}

#if AZOTH_HAS_WARNING("-Wassume")
	#pragma clang diagnostic pop
#endif

AZO_ATTR_NO_SANITIZE("address", "undefined")

AZO_ATTR_NO_SANITIZE_COVERAGE AZO_ATTR_NO_SANITIZE_MEMORY AZO_ATTR_NO_SANITIZE_THREAD AZO_ATTR_DISABLE_SANITIZER_INSTRUMENTATION static int sanitizer_increment(
	int count)
{
	return count + 1;
}

AZO_FORCE_INLINE static int inline_increment(int count)
{
	return count + 1;
}

AZO_ATTR_NONNULL_PARAMS(1) AZO_ATTR_RETURNS_NONNULL static const int * AZO_ATTR_NONNULL bound_count(const int * AZO_ATTR_NONNULL count AZO_ATTR_LIFETIME_BOUND)
{
	return count;
}

static const int * AZO_ATTR_NULLABLE_RESULT optional_count(const int * AZO_ATTR_NULLABLE count)
{
	return count;
}

static const int * AZO_ATTR_NULL_UNSPECIFIED unspecified_count(const int * AZO_ATTR_NULL_UNSPECIFIED count)
{
	return count;
}

enum AZO_ATTR_FLAG_ENUM MarkerFlags
{
	marker_first  = 1,
	marker_second = 2,
	marker_both	  = marker_first | marker_second
};

struct AZO_ATTR_PACKED PackedCounter
{
	unsigned char marker;
	unsigned int count;
};

int main(int argc, char * AZO_ATTR_NULLABLE * AZO_ATTR_NONNULL argv)
{
	if (argc < 1 || argv == NULL)
	{
		attribute_abort();
	}
#ifdef AZOTH_CONFIG_NO_EXTENSIONS
	if (argc > 1 && argv[1][0] == 'u')
	{
		return classify(0);
	}
#endif
	const int count								 = 7;
	AZO_ATTR_MAYBE_UNUSED int unused_count		 = count;
	AZO_ATTR_INDETERMINATE int initialized_count = count;
	int evaluations								 = 0;
	AZO_DISCARD(++evaluations);

	if (increment(&count) != 8 || inline_increment(count) != 8 || assumed_increment(count) != 8 || classify(1) != 2 || classify(2) != 2 ||
		bound_count(&count) != &count || initialized_count != 7 || unused_count != 7 || sanitizer_increment(count) != 8)
	{
		return 1;
	}

	if (!AZO_LIKELY(++evaluations == 2) || AZO_UNLIKELY(++evaluations != 3) || evaluations != 3 || marker_both != 3)
	{
		return 2;
	}

	if (optional_count(&count) != &count || optional_count(NULL) != NULL || unspecified_count(&count) != &count || unspecified_count(NULL) != NULL)
	{
		return 3;
	}

	return 0;
}
