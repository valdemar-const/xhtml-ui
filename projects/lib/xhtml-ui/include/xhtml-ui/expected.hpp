#pragma once

#if __has_include(<expected>)
#include <expected>

namespace xhtml
{

template <class T, class E>
using expected = std::expected<T, E>;

} // namespace xhtml

#else

namespace xhtml
{

template <class T, class E>
class expected;

} // namespace xhtml

#endif
