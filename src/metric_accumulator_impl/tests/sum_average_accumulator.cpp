#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <random>
#include <vector>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(SumAverageAccumulatorTest, Empty) {
    SumAverageAccumulator accumulator;
    EXPECT_THROW(accumulator.Finalize(), std::runtime_error);
}

TEST(SumAverageAccumulatorTest, GetBeforeFinalize) {
    SumAverageAccumulator accumulator;
    accumulator.Accumulate({"", 1});
    EXPECT_THROW(accumulator.Get(), std::runtime_error);
}

TEST(SumAverageAccumulatorTest, AccumulateAfterFinalize) {
    SumAverageAccumulator accumulator;
    accumulator.Accumulate({"", 1});
    accumulator.Finalize();
    EXPECT_THROW(accumulator.Accumulate({"", 1}), std::runtime_error);
}

TEST(SumAverageAccumulatorTest, Reset) {
    SumAverageAccumulator accumulator;
    accumulator.Accumulate({"", 2});
    accumulator.Finalize();
    {
        auto [sum, average] = accumulator.Get();
        EXPECT_EQ(sum, 2);
        EXPECT_DOUBLE_EQ(average, 2.0);
    }
    accumulator.Reset();
    EXPECT_THROW(accumulator.Get(), std::runtime_error);
    EXPECT_THROW(accumulator.Finalize(), std::runtime_error);
    accumulator.Accumulate({"", 3});
    accumulator.Finalize();
    {
        auto [sum, average] = accumulator.Get();
        EXPECT_EQ(sum, 3);
        EXPECT_DOUBLE_EQ(average, 3.0);
    }
}

TEST(SumAverageAccumulatorTest, Random) {
    auto g = []() {
        static std::mt19937 gen(std::random_device{}());
        static std::uniform_int_distribution<> distrib(-10000, 10000);
        return distrib(gen);
    };

    std::vector<int> data(10000);
    std::generate(data.begin(), data.end(), g);

    int result_sum = std::reduce(data.begin(), data.end(), 0);
    double result_average = static_cast<double>(result_sum) / data.size();

    SumAverageAccumulator accumulator;
    std::ranges::for_each(data, [&accumulator](auto value) { accumulator.Accumulate({"", value}); });
    accumulator.Finalize();
    auto [sum, average] = accumulator.Get();
    EXPECT_EQ(sum, result_sum);
    EXPECT_DOUBLE_EQ(average, result_average);
}

namespace {
struct TestData {
    std::vector<analyzer::metric::MetricResult> values;
    std::pair<int, double> result;
};

}  // namespace

class SumAverageAccumulatorTest : public ::testing::TestWithParam<TestData> {
protected:
    void TearDown() override { accumulator.Reset(); }
    SumAverageAccumulator accumulator;
};

TEST_P(SumAverageAccumulatorTest, ValidSetTest) {
    // Достаём текущий набор параметров через GetParam()
    auto [values, expected] = GetParam();

    std::ranges::for_each(values, [this](auto value) { accumulator.Accumulate(value); });
    accumulator.Finalize();
    auto [sum, average] = accumulator.Get();
    EXPECT_EQ(sum, expected.first);
    EXPECT_DOUBLE_EQ(average, expected.second);
}

INSTANTIATE_TEST_SUITE_P(TestingData, SumAverageAccumulatorTest,
                         ::testing::Values(TestData{{{"", 0}, {"", 0}, {"", 0}, {"", 0}, {"", 0}, {"", 0}}, {0, 0.}},
                                           TestData{{{"", 1}, {"", 1}, {"", 1}, {"", -1}, {"", -1}, {"", -1}}, {0, 0.}},
                                           TestData{{{"", 2}, {"", 4}, {"", 8}, {"", 16}, {"", 32}, {"", 64}},
                                                    {126, 21.}}));

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
