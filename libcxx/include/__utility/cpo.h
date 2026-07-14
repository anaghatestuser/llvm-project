//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef _LIBCPP___UTILITY_CPO_H
#define _LIBCPP___UTILITY_CPO_H

#include <__config>
#include <__utility/forward.h>

#if !defined(_LIBCPP_HAS_NO_PRAGMA_SYSTEM_HEADER)
#  pragma GCC system_header
#endif

#if _LIBCPP_STD_VER >= 20

_LIBCPP_BEGIN_NAMESPACE_STD

template <auto __resolver>
struct _CPO {
  template <class... _Args>
  [[nodiscard]] static constexpr auto operator()(_Args&&... __args) noexcept(
      noexcept(__resolver.template operator()<_Args&&...>()(std::forward<_Args>(__args)...)))
      -> decltype(__resolver.template operator()<_Args&&...>()(std::forward<_Args>(__args)...)) {
    return __resolver.template operator()<_Args&&...>()(std::forward<_Args>(__args)...);
  }
};

_LIBCPP_END_NAMESPACE_STD

#endif

#endif // _LIBCPP___UTILITY_CPO_H
