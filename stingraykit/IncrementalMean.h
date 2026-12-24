#ifndef STINGRAYKIT_INCREMENTALMEAN_H
#define STINGRAYKIT_INCREMENTALMEAN_H

// Copyright (c) 2011 - 2025, GS Group, https://github.com/GSGroup
// Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted,
// provided that the above copyright notice and this permission notice appear in all copies.
// THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS.
// IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
// WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

#include <stingraykit/Exception.h>

namespace stingray
{

	template < typename T >
	class IncrementalMean
	{
		static_assert(std::is_integral<T>::value && std::is_signed<T>::value, "T must be signed integer");

	private:
		T		_mean;
		T		_remainder;
		T		_weight;

	public:
		IncrementalMean() : _mean(0), _remainder(0), _weight(0) { }

		void Add(T value, T weight = 1)
		{
			STINGRAYKIT_CHECK(weight >= 0, ArgumentException("weight", weight));

			if (weight == 0)
				return;

			STINGRAYKIT_CHECK(_weight <= std::numeric_limits<T>::max() - weight, IntegerOverflowException(_weight, weight));

			_weight += weight;

			const T delta = (value - _mean) * weight + _remainder;
			_mean += delta / _weight;
			_remainder = delta % _weight;

			if (_remainder < 0)
			{
				--_mean;
				_remainder += _weight;
			}
		}

		T Mean() const { return _mean; }
		T Remainder() const { return _remainder; }
		T Weight() const { return _weight; }

		void Reset()
		{
			_mean = 0;
			_remainder = 0;
			_weight = 0;
		}
	};

}

#endif
