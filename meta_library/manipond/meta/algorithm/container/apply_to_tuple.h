// Manipond
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <manipond/meta/constraint/container.h>
#include "get_element.h"
#include <cstddef> //用于 std::size_t
#include <type_traits> //用于 std::remove_cvref_t (C++20)
#include <functional> //用于 std::invoke
#include <utility> //用于 std::index_sequence, std::make_index_sequence, std::forward
#include <tuple> //用于 std::tuple_size_v


//演化塘::元工具::容器
namespace manipond::meta::container
{
	//算法::应用于元组 algorithm::apply to tuple================================================================================

	template<typename IndexSequence> struct apply_to_tuple_impl;
	template<std::size_t... I> struct apply_to_tuple_impl<std::index_sequence<I...>>
	{
		template<typename InvocableType, typename TupleType>
		static constexpr decltype(auto) apply_to_tuple(InvocableType&& invocable, TupleType&& tuple)
			noexcept(noexcept(
				std::invoke(
					std::forward<InvocableType>(invocable),
					get_element<I>(std::forward<TupleType>(tuple))...
				)
			))
		{
			return std::invoke(
				std::forward<InvocableType>(invocable),
				get_element<I>(std::forward<TupleType>(tuple))...
			);
		}
	};

	template<typename InvocableType, TupleLike TupleType>
	constexpr decltype(auto) apply_to_tuple(InvocableType&& invocable, TupleType&& tuple)
		noexcept(noexcept(
			apply_to_tuple_impl<std::make_index_sequence<
				std::tuple_size_v<std::remove_cvref_t<TupleType>>
			>>
			::apply_to_tuple(
				std::forward<InvocableType>(invocable),
				std::forward<TupleType>(tuple)
			)
		))
	{
		return apply_to_tuple_impl<std::make_index_sequence<
				std::tuple_size_v<std::remove_cvref_t<TupleType>>
			>>
			::apply_to_tuple(
				std::forward<InvocableType>(invocable),
				std::forward<TupleType>(tuple)
			);
	}

}
