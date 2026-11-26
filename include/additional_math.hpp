#pragma once

namespace addmath {

// TODO: add checking is vector zero
template <typename T>
bool is_zero(T value) {
    return fabs(value) < 1e-6;
}

}