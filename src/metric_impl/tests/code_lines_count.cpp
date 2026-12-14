#include "metric_impl/code_lines_count.hpp"

#include <algorithm>
#include <gtest/gtest.h>
#include <iterator>

namespace analyzer::metric::metric_impl {

using namespace analyzer::function;

// здесь ваш код
TEST(CodeLinesCountTest, Empty) {
    CodeLinesCountMetric metric;
    Function func;
    EXPECT_THROW(metric.Calculate(func), std::runtime_error);
}

namespace {
struct TestData {
    std::string file_name;
    int result;
};

}  // namespace

class CodeLinesCountTest : public ::testing::TestWithParam<TestData> {

protected:
    void SetUp() override {
        const auto &[file_name, _] = GetParam();
        functions = extractor.Get(analyzer::file::File(path + file_name));
    }

    void TearDown() override { functions.clear(); }

    std::vector<Function> functions;
    CodeLinesCountMetric metric;
    FunctionExtractor extractor;
    // const std::string path = "/workspaces/middle_s4/src/metric_impl/tests/files/";
    const fs::path source_dir = fs::path(__FILE__).parent_path();
    const std::string path = source_dir / "files/";
};

TEST_P(CodeLinesCountTest, ValidSetTest) {
    // Достаём текущий набор параметров через GetParam()
    auto [file_name, expected] = GetParam();

    MetricResult result = metric.Calculate(functions.front());
    EXPECT_EQ(result.metric_name, "Code lines count");
    EXPECT_EQ(std::get<int>(result.value), expected);
}

INSTANTIATE_TEST_SUITE_P(TestingFiles, CodeLinesCountTest,
                         ::testing::Values(TestData{"comments.py", 3}, TestData{"exceptions.py", 7},
                                           TestData{"if.py", 3}, TestData{"loops.py", 6}, TestData{"many_lines.py", 11},
                                           TestData{"many_parameters.py", 1}, TestData{"match_case.py", 7},
                                           TestData{"nested_if.py", 8}, TestData{"simple.py", 5},
                                           TestData{"ternary.py", 1}));

}  // namespace analyzer::metric::metric_impl
