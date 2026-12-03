// Manipond
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <manipond/exosuit/error/error_context.h>
#include <manipond/meta/constraint/container.h>
#include <cstddef> //用于 std::size_t
#include <utility> //用于 std::forward


//算法::获取元素 algorithm::get element================================================================================

//演化塘::元工具::容器::获取元素细节
namespace manipond::meta::container::get_element_detail
{
    template <std::size_t> void get() = delete; //避免外层 get 遮蔽 ADL

    template <std::size_t Index, typename TupleType>
    constexpr decltype(auto) get_element(TupleType&& tuple)
    {
        if constexpr (has_member_get<TupleType, Index>)
        {
            return std::forward<TupleType>(tuple).template get<Index>();
        }
        else if constexpr (has_adl_get<TupleType, Index>)
        {
            return get<Index>(std::forward<TupleType>(tuple));
        }
        else
        {
            static_assert(exosuit::typewise::error_context<TupleType>,
                "[manipond::meta] Requires member or ADL get<I>.");
        }
    }

    template <typename TupleType>
    inline constexpr auto element_getter =
        [] <std::size_t Index>(TupleType&& tuple) -> decltype(auto)
    {
        if constexpr        ( has_member_get<TupleType>                                     )
                            { return std::forward<TupleType>(tuple).template get<Index>();  }

		else if constexpr   ( has_adl_get<TupleType>                                        )
		                    { return get<Index>(std::forward<TupleType>(tuple));            }

		else
		{
            static_assert(exosuit::typewise::error_context<TupleType>,
                "[manipond::meta] Requires member or ADL get<I>.");

			return false;
		}
    };

}


//演化塘::元工具::容器
namespace manipond::meta::container
{
    using get_element_detail::get_element;
    using get_element_detail::element_getter;

}
