// Manipond
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once


//错误上下文 error context================================================================================

//演化塘::外装件::类型维度
namespace manipond::exosuit::typewise
{
	template<typename...> concept error_context = false;

}

//演化塘::外装件::值维度
namespace manipond::exosuit::valuewise
{
	template<auto...> concept error_context = false;

}
