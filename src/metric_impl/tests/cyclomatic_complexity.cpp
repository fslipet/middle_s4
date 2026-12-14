#include "metric_impl/cyclomatic_complexity.hpp"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

using namespace analyzer::function;

// здесь ваш код
TEST(CyclomaticTest, Empty) {
    CyclomaticComplexityMetric metric;
    Function func;
    EXPECT_THROW(metric.Calculate(func), std::runtime_error);
}

namespace {
struct TestData {
    std::string file_name;
    int result;
};

}  // namespace

class CyclomaticTest : public ::testing::TestWithParam<TestData> {

protected:
    void SetUp() override {
        const auto &[file_name, _] = GetParam();
        functions = extractor.Get(analyzer::file::File(path + file_name));
    }

    void TearDown() override { functions.clear(); }

    std::vector<Function> functions;
    CyclomaticComplexityMetric metric;
    FunctionExtractor extractor;
    const fs::path source_dir = fs::path(__FILE__).parent_path();
    const std::string path = source_dir / "files/";
};

TEST_P(CyclomaticTest, ValidSetTest) {
    // Достаём текущий набор параметров через GetParam()
    auto [file_name, expected] = GetParam();

    MetricResult result = metric.Calculate(functions.front());
    EXPECT_EQ(result.metric_name, "Cyclomatic Complexity");
    EXPECT_EQ(std::get<int>(result.value), expected);
}

INSTANTIATE_TEST_SUITE_P(TestingFiles, CyclomaticTest,
                         ::testing::Values(TestData{"comments.py", 1}, TestData{"exceptions.py", 4},
                                           TestData{"if.py", 2}, TestData{"loops.py", 4}, TestData{"many_lines.py", 2},
                                           TestData{"many_parameters.py", 2}, TestData{"match_case.py", 4},
                                           TestData{"nested_if.py", 4}, TestData{"simple.py", 2},
                                           TestData{"ternary.py", 3}));

}  // namespace analyzer::metric::metric_impl
