#pragma once

#include <glm/glm.hpp>
#include <type_traits>

namespace addmath {

template <typename T>
bool is_zero(T value) {
    const double epsilon = 1e-6;

    if constexpr (std::is_same_v<T, const glm::vec3> ||
        std::is_same_v<T, glm::vec3>)
    {
        return glm::length(value) < epsilon;
    }

    return fabs(value) < epsilon;
}

} // namespace addmath