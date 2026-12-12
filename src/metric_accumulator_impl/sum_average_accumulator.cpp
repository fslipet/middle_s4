#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <unistd.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

namespace analyzer::metric_accumulator::metric_accumulator_impl {

void SumAverageAccumulator::Accumulate(const metric::MetricResult &metric_result) {
    if (is_finalized) {
        throw std::runtime_error("SumAverageAccumulator::Accumulate() called after Finalize()");
    }
    sum += std::get<int>(metric_result.value);
    count++;
}
void SumAverageAccumulator::Finalize() {
    if (count == 0) {
        throw std::runtime_error("Divide by zero");
    }
    average = static_cast<double>(sum) / count;
    is_finalized = true;
}

void SumAverageAccumulator::Reset() {
    is_finalized = false;
    sum = 0;
    count = 0;
    average = 0;
}

SumAverageAccumulator::SumAverage SumAverageAccumulator::Get() const {
    if (!is_finalized) {
        throw std::runtime_error("SumAverageAccumulator::Get() called before Finalize()");
    }
    return {sum, average};
}
}  // namespace analyzer::metric_accumulator::metric_accumulator_impl
