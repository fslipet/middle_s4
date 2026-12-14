#include "metric_impl/parameters_count.hpp"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

using namespace analyzer::function;

TEST(CountParametersTest, Empty) {
    CountParametersMetric metric;
    Function func;
    EXPECT_THROW(metric.Calculate(func), std::runtime_error);
}

namespace {
struct TestData {
    std::string file_name;
    int result;
};

}  // namespace

class CountParametersTest : public ::testing::TestWithParam<TestData> {

protected:
    void SetUp() override {
        const auto &[file_name, _] = GetParam();
        functions = extractor.Get(analyzer::file::File(path + file_name));
    }

    void TearDown() override { functions.clear(); }

    std::vector<Function> functions;
    CountParametersMetric metric;
    FunctionExtractor extractor;
    const fs::path source_dir = fs::path(__FILE__).parent_path();
    const std::string path = source_dir / "files/";
};

TEST_P(CountParametersTest, ValidSetTest) {
    // Достаём текущий набор параметров через GetParam()
    auto [file_name, expected] = GetParam();

    MetricResult result = metric.Calculate(functions.front());
    EXPECT_EQ(result.metric_name, "Parameters count");
    EXPECT_EQ(std::get<int>(result.value), expected);
}

INSTANTIATE_TEST_SUITE_P(TestingFiles, CountParametersTest,
                         ::testing::Values(TestData{"comments.py", 3}, TestData{"exceptions.py", 0},
                                           TestData{"if.py", 1}, TestData{"loops.py", 1}, TestData{"many_lines.py", 0},
                                           TestData{"many_parameters.py", 5}, TestData{"match_case.py", 1},
                                           TestData{"nested_if.py", 2}, TestData{"simple.py", 0},
                                           TestData{"ternary.py", 1}));

}  // namespace analyzer::metric::metric_impl
