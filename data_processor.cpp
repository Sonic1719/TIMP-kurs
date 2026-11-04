#include "data_processor.h"
#include <limits>

float DataProcessor::calculate_product(const std::vector<float>& vec) {
    if (vec.empty()) return 0.0f;
    double product = 1.0;
    for (float val : vec) {
        product *= val;
    }
    if (product > std::numeric_limits<float>::max()) {
        return std::numeric_limits<float>::infinity();
    }
    if (product < -std::numeric_limits<float>::max()) {
        return -std::numeric_limits<float>::infinity();
    }
    return static_cast<float>(product);
}

