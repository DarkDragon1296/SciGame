#pragma once

namespace addmath {

template <typename T>
bool is_zero(T value) {
    return fabs(value) < 1e-6;
}

}