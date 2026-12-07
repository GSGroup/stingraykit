#ifndef STINGRAYKIT_STRING_HEXREPRESENTABLEVALUE_H
#define STINGRAYKIT_STRING_HEXREPRESENTABLEVALUE_H

// Copyright (c) 2011 - 2025, GS Group, https://github.com/GSGroup
// Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted,
// provided that the above copyright notice and this permission notice appear in all copies.
// THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS.
// IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
// WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

#include <stingraykit/string/Hex.h>

namespace stingray
{

	template < typename ValueType >
	class HexRepresentableValue
	{
		static_assert(std::is_integral<ValueType>::value && std::is_unsigned<ValueType>::value, "ValueType must be unsigned integer");

	private:
		ValueType	_value;

	public:
		HexRepresentableValue()
			: _value()
		{ }

		explicit HexRepresentableValue(ValueType value)
			: _value(value)
		{ }

		static HexRepresentableValue FromString(string_view str)
		{ return HexRepresentableValue(FromHex<ValueType>(str)); }

		std::string ToString() const
		{ return ToHex(_value, sizeof(ValueType) * 2); }

		explicit operator ValueType () const
		{ return Get(); }

		ValueType Get() const
		{ return _value; }

		bool operator < (const HexRepresentableValue& other) const
		{ return _value < other._value; }
		STINGRAYKIT_GENERATE_RELATIONAL_OPERATORS_FROM_LESS(HexRepresentableValue);
	};

}

#endif
