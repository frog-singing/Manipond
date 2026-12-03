// Manipond
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <manipond/exosuit/error/error_context.h>


//演化塘::外装件
namespace manipond::exosuit
{
	//前面的区域 area ahead================================================================================

	inline constexpr const char* work_in_progress_message =
		"[WIP] How about we explore the area ahead of us later? "
		"前面的区域以后再来探索吧？";

	template<typename... Type>
	struct area_ahead
	{
		static_assert(typewise::error_context<Type...>,
			"[WIP] How about we explore the area ahead of us later? "
			"前面的区域以后再来探索吧？");
	};

	template<typename... Type>
	consteval void explore_later()
	{
		static_assert(typewise::error_context<Type...>, 
			"[WIP] How about we explore the area ahead of us later? "
			"前面的区域以后再来探索吧？");
	}

}
