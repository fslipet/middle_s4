

#include "metric_accumulator_impl/categorical_accumulator.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(CategoricalAccumulatorTest, Empty) {
    CategoricalAccumulator accumulator;
    accumulator.Finalize();
    const auto result = accumulator.Get();
    EXPECT_TRUE(result.empty());
}

TEST(CategoricalAccumulatorTest, GetBeforeFinalize) {
    CategoricalAccumulator accumulator;
    accumulator.Accumulate({"", "A"});
    EXPECT_THROW(accumulator.Get(), std::runtime_error);
}

TEST(CategoricalAccumulatorTest, AccumulateAfterFinalize) {
    CategoricalAccumulator accumulator;
    accumulator.Accumulate({"", "A"});
    accumulator.Finalize();
    EXPECT_THROW(accumulator.Accumulate({"", "A"}), std::runtime_error);
}

TEST(CategoricalAccumulatorTest, Reset) {
    CategoricalAccumulator accumulator;
    accumulator.Accumulate({"", "A"});
    accumulator.Accumulate({"", "A"});
    accumulator.Accumulate({"", "B"});
    accumulator.Finalize();
    {
        const auto result = accumulator.Get();
        EXPECT_EQ(result.at("A"), 2);
        EXPECT_EQ(result.at("B"), 1);
    }
    accumulator.Reset();
    EXPECT_THROW(accumulator.Get(), std::runtime_error);
    accumulator.Finalize();
    const auto result = accumulator.Get();
    EXPECT_TRUE(result.empty());
}

namespace {
struct TestData {
    std::vector<analyzer::metric::MetricResult> values;
    std::vector<std::pair<std::string, int>> result;
};

}  // namespace

class CategoricalAccumulatorTest : public ::testing::TestWithParam<TestData> {
protected:
    void TearDown() override { accumulator.Reset(); }
    CategoricalAccumulator accumulator;
};

TEST_P(CategoricalAccumulatorTest, ValidSetTest) {
    // Достаём текущий набор параметров через GetParam()
    auto [values, expected] = GetParam();

    std::ranges::for_each(values, [this](auto value) { accumulator.Accumulate(value); });
    accumulator.Finalize();
    const auto result = accumulator.Get();
    EXPECT_EQ(result.size(), expected.size());
    for (auto &&[cat, res] : result) {
        EXPECT_EQ(result.at(cat), res);
    }
}

INSTANTIATE_TEST_SUITE_P(TestingData, CategoricalAccumulatorTest,
                         ::testing::Values(TestData{{{"", "A"}, {"", "A"}, {"", "A"}, {"", "A"}, {"", "A"}, {"", "A"}},
                                                    {{"A", 6}}},
                                           TestData{{{"", "B"}, {"", "B"}, {"", "B"}, {"", "A"}, {"", "A"}, {"", "A"}},
                                                    {{"B", 3}, {"A", 3}}},
                                           TestData{{{"", "C"}, {"", "C"}, {"", "B"}, {"", "B"}, {"", "A"}, {"", "A"}},
                                                    {{"C", 2}, {"B", 2}, {"A", 2}}}));

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
