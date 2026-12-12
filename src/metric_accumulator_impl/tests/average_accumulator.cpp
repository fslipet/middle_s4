#include "metric_accumulator_impl/average_accumulator.hpp"

#include <algorithm>
#include <gtest/gtest.h>

#include <cmath>
#include <numeric>
#include <random>
#include <vector>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

// здесь ваш код
TEST(AverageAccumulatorTest, Empty) {
    AverageAccumulator accumulator;
    EXPECT_THROW(accumulator.Finalize(), std::runtime_error);
}

TEST(AverageAccumulatorTest, GetBeforeFinalize) {
    AverageAccumulator accumulator;
    accumulator.Accumulate({"", 1});
    EXPECT_THROW(accumulator.Get(), std::runtime_error);
}

TEST(AverageAccumulatorTest, AccumulateAfterFinalize) {
    AverageAccumulator accumulator;
    accumulator.Accumulate({"", 1});
    accumulator.Finalize();
    EXPECT_THROW(accumulator.Accumulate({"", 1}), std::runtime_error);
}

TEST(AverageAccumulatorTest, Reset) {
    AverageAccumulator accumulator;
    accumulator.Accumulate({"", 2});
    accumulator.Finalize();
    EXPECT_DOUBLE_EQ(accumulator.Get(), 2.0);
    accumulator.Reset();
    EXPECT_THROW(accumulator.Get(), std::runtime_error);
    EXPECT_THROW(accumulator.Finalize(), std::runtime_error);
    accumulator.Accumulate({"", 3});
    accumulator.Finalize();
    EXPECT_DOUBLE_EQ(accumulator.Get(), 3.0);
}

TEST(AverageAccumulatorTest, Random) {
    auto g = []() {
        static std::mt19937 gen(std::random_device{}());
        static std::uniform_int_distribution<> distrib(-10000, 10000);
        return distrib(gen);
    };

    std::vector<int> data(10000);
    std::generate(data.begin(), data.end(), g);

    double result = std::reduce(data.begin(), data.end(), 0.) / data.size();

    AverageAccumulator accumulator;
    std::ranges::for_each(data, [&accumulator](auto value) { accumulator.Accumulate({"", value}); });
    accumulator.Finalize();
    EXPECT_DOUBLE_EQ(accumulator.Get(), result);
}

namespace {
struct TestData {
    std::vector<analyzer::metric::MetricResult> values;
    double result;
};

}  // namespace

class AverageAccumulatorTest : public ::testing::TestWithParam<TestData> {
protected:
    void TearDown() override { accumulator.Reset(); }
    AverageAccumulator accumulator;
};

TEST_P(AverageAccumulatorTest, ValidSetTest) {
    // Достаём текущий набор параметров через GetParam()
    auto [values, expected] = GetParam();

    std::ranges::for_each(values, [this](auto value) { accumulator.Accumulate(value); });
    accumulator.Finalize();
    EXPECT_DOUBLE_EQ(accumulator.Get(), expected);
}

INSTANTIATE_TEST_SUITE_P(TestingData, AverageAccumulatorTest,
                         ::testing::Values(TestData{{{"", 0}, {"", 0}, {"", 0}, {"", 0}, {"", 0}, {"", 0}}, 0.},
                                           TestData{{{"", 1}, {"", 1}, {"", 1}, {"", -1}, {"", -1}, {"", -1}}, 0.},
                                           TestData{{{"", 2}, {"", 4}, {"", 8}, {"", 16}, {"", 32}, {"", 64}}, 21.}));

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
