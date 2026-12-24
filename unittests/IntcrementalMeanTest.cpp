// Copyright (c) 2011 - 2025, GS Group, https://github.com/GSGroup
// Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted,
// provided that the above copyright notice and this permission notice appear in all copies.
// THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS.
// IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
// WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

#include <stingraykit/string/ToString.h>
#include <stingraykit/IncrementalMean.h>

#include <gmock/gmock-matchers.h>

using ::testing::Property;

using namespace stingray;


#define ASSERT_INCREMENTAL_MEAN(IncrementalMean, MeanValue, RemainderValue, WeightValue) \
		ASSERT_THAT(IncrementalMean, AllOf( \
				Property(&decltype(IncrementalMean)::Mean, MeanValue), \
				Property(&decltype(IncrementalMean)::Remainder, RemainderValue), \
				Property(&decltype(IncrementalMean)::Weight, WeightValue)))


#define CHECK_INCREMENTAL_MEAN(IncrementalMean, Increment, MeanValue, RemainderValue, WeightValue) \
		IncrementalMean.Add(Increment); \
		ASSERT_INCREMENTAL_MEAN(IncrementalMean, MeanValue, RemainderValue, WeightValue)


TEST(IncrementalMeanTest, Positive)
{
	IncrementalMean<int> mean;
	ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);

	CHECK_INCREMENTAL_MEAN(mean, 10, 10, 0, 1);
	CHECK_INCREMENTAL_MEAN(mean, 1, 5, 1, 2);
	CHECK_INCREMENTAL_MEAN(mean, 3, 4, 2, 3);
	CHECK_INCREMENTAL_MEAN(mean, 2, 4, 0, 4);
	CHECK_INCREMENTAL_MEAN(mean, 1, 3, 2, 5);
	CHECK_INCREMENTAL_MEAN(mean, 2, 3, 1, 6);
	CHECK_INCREMENTAL_MEAN(mean, 3, 3, 1, 7);
	CHECK_INCREMENTAL_MEAN(mean, 4, 3, 2, 8);
}


TEST(IncrementalMeanTest, Negative)
{
	IncrementalMean<int> mean;
	ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);

	CHECK_INCREMENTAL_MEAN(mean, -10, -10, 0, 1);
	CHECK_INCREMENTAL_MEAN(mean, -1, -6, 1, 2);
	CHECK_INCREMENTAL_MEAN(mean, -3, -5, 1, 3);
	CHECK_INCREMENTAL_MEAN(mean, -2, -4, 0, 4);
	CHECK_INCREMENTAL_MEAN(mean, -1, -4, 3, 5);
	CHECK_INCREMENTAL_MEAN(mean, -2, -4, 5, 6);
	CHECK_INCREMENTAL_MEAN(mean, -3, -4, 6, 7);
	CHECK_INCREMENTAL_MEAN(mean, -4, -4, 6, 8);
}


TEST(IncrementalMeanTest, Mixed)
{
	IncrementalMean<int> mean;
	ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);

	CHECK_INCREMENTAL_MEAN(mean, -5, -5, 0, 1);
	CHECK_INCREMENTAL_MEAN(mean, 1, -2, 0, 2);
	CHECK_INCREMENTAL_MEAN(mean, -3, -3, 2, 3);
	CHECK_INCREMENTAL_MEAN(mean, 12, 1, 1, 4);
	CHECK_INCREMENTAL_MEAN(mean, -5, 0, 0, 5);
}


TEST(IncrementalMeanTest, BigNumbers)
{
	{
		IncrementalMean<s64> mean;
		ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);

		CHECK_INCREMENTAL_MEAN(mean, std::numeric_limits<s64>::max(), std::numeric_limits<s64>::max(), 0, 1);
		CHECK_INCREMENTAL_MEAN(mean, std::numeric_limits<s64>::max() - 1, std::numeric_limits<s64>::max() - 1, 1, 2);
	}

	{
		IncrementalMean<s64> mean;
		ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);

		CHECK_INCREMENTAL_MEAN(mean, std::numeric_limits<s64>::min(), std::numeric_limits<s64>::min(), 0, 1);
		CHECK_INCREMENTAL_MEAN(mean, std::numeric_limits<s64>::min() + 1, std::numeric_limits<s64>::min(), 1, 2);
	}
}


TEST(IncrementalMeanTest, PositiveWeighted)
{
	IncrementalMean<int> mean;
	ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);

	mean.Add(10, 2);
	ASSERT_INCREMENTAL_MEAN(mean, 10, 0, 2);
	mean.Add(20, 1);
	ASSERT_INCREMENTAL_MEAN(mean, 13, 1, 3);
	mean.Add(30, 3);
	ASSERT_INCREMENTAL_MEAN(mean, 21, 4, 6);
	mean.Add(40, 2);
	ASSERT_INCREMENTAL_MEAN(mean, 26, 2, 8);
}


TEST(IncrementalMeanTest, NegativeWeighted)
{
	IncrementalMean<int> mean;
	ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);

	mean.Add(-10, 2);
	ASSERT_INCREMENTAL_MEAN(mean, -10, 0, 2);
	mean.Add(-1, 1);
	ASSERT_INCREMENTAL_MEAN(mean, -7, 0, 3);
	mean.Add(-3, 3);
	ASSERT_INCREMENTAL_MEAN(mean, -5, 0, 6);
}


TEST(IncrementalMeanTest, MixedWeighted)
{
	IncrementalMean<int> mean;
	ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);

	mean.Add(-5, 2);
	ASSERT_INCREMENTAL_MEAN(mean, -5, 0, 2);
	mean.Add(15, 1);
	ASSERT_INCREMENTAL_MEAN(mean, 1, 2, 3);
	mean.Add(-3, 3);
	ASSERT_INCREMENTAL_MEAN(mean, -1, 2, 6);
	mean.Add(10, 2);
	ASSERT_INCREMENTAL_MEAN(mean, 2, 0, 8);
}


TEST(IncrementalMeanTest, LargeThenSmallWeight)
{
	IncrementalMean<int> mean;

	mean.Add(10, 1000000);
	ASSERT_INCREMENTAL_MEAN(mean, 10, 0, 1000000);

	mean.Add(20);
	ASSERT_INCREMENTAL_MEAN(mean, 10, 10, 1000001);
}


TEST(IncrementalMeanTest, ZeroWeight)
{
	IncrementalMean<int> mean;

	mean.Add(100, 0);
	ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);

	mean.Add(10);
	ASSERT_INCREMENTAL_MEAN(mean, 10, 0, 1);

	mean.Add(999, 0);
	ASSERT_INCREMENTAL_MEAN(mean, 10, 0, 1);

	mean.Reset();
	mean.Add(42, 0);
	ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);
}


TEST(IncrementalMeanTest, NegativeWeight)
{
	IncrementalMean<int> mean;

	ASSERT_THROW(mean.Add(1, -1), ArgumentException);
	ASSERT_THROW(mean.Add(1, -100), ArgumentException);
	ASSERT_INCREMENTAL_MEAN(mean, 0, 0, 0);
}


TEST(IncrementalMeanTest, MaxWeightBoundary)
{
	IncrementalMean<int> mean;

	mean.Add(1, std::numeric_limits<int>::max());
	ASSERT_INCREMENTAL_MEAN(mean, 1, 0, std::numeric_limits<int>::max());

	ASSERT_ANY_THROW(mean.Add(1, 1));
}


TEST(IncrementalMeanTest, BigNumbersWeighted)
{
	{
		IncrementalMean<s64> mean;
		mean.Add(1000000000000, 1000000);
		ASSERT_INCREMENTAL_MEAN(mean, 1000000000000, 0, 1000000);

		mean.Add(2000000000000, 1000000);
		ASSERT_INCREMENTAL_MEAN(mean, 1500000000000, 0, 2000000);
	}

	{
		IncrementalMean<s64> mean;
		mean.Add(-1000000000000, 1000000);
		ASSERT_INCREMENTAL_MEAN(mean, -1000000000000, 0, 1000000);

		mean.Add(-2000000000000, 1000000);
		ASSERT_INCREMENTAL_MEAN(mean, -1500000000000, 0, 2000000);
	}
}
