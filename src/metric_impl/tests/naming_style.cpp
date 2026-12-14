#include "metric_impl/naming_style.hpp"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

using namespace analyzer::function;

TEST(NamingStyleTest, Empty) {
    NamingStyleMetric metric;
    Function func;
    EXPECT_THROW(metric.Calculate(func), std::runtime_error);
}

namespace {
struct TestData {
    std::string file_name;
    std::string result;
};

}  // namespace

class NamingStyleTest : public ::testing::TestWithParam<TestData> {

protected:
    void SetUp() override {
        const auto &[file_name, _] = GetParam();
        functions = extractor.Get(analyzer::file::File(path + file_name));
    }

    void TearDown() override { functions.clear(); }

    std::vector<Function> functions;
    NamingStyleMetric metric;
    FunctionExtractor extractor;
    const fs::path source_dir = fs::path(__FILE__).parent_path();
    const std::string path = source_dir / "files/";
};

TEST_P(NamingStyleTest, ValidSetTest) {
    // Достаём текущий набор параметров через GetParam()
    auto [file_name, expected] = GetParam();

    MetricResult result = metric.Calculate(functions.front());
    EXPECT_EQ(result.metric_name, "Naming style");
    EXPECT_EQ(std::get<std::string>(result.value), expected);
}

INSTANTIATE_TEST_SUITE_P(TestingFiles, NamingStyleTest,
                         ::testing::Values(TestData{"comments.py", "Unknown"}, TestData{"exceptions.py", "Unknown"},
                                           TestData{"if.py", "Camel Case"}, TestData{"loops.py", "Pascal Case"},
                                           TestData{"many_lines.py", "Lower Case"},
                                           TestData{"many_parameters.py", "Snake Case"},
                                           TestData{"match_case.py", "Unknown"},
                                           TestData{"nested_if.py", "Pascal Case"}, TestData{"simple.py", "Snake Case"},
                                           TestData{"ternary.py", "Unknown"}));

}  // namespace analyzer::metric::metric_impl
