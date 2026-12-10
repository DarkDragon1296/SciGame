#include "Timer.hpp"
#include <GLFW/glfw3.h>
#include <algorithm>

namespace timer
{

Timer::Timer() {
    previous_time = static_cast<float>(glfwGetTime());
}

void Timer::set_delta_time(float dt) {
    delta_time = dt;
}

float Timer::get_delta_time() const {
    return delta_time;
}

void Timer::update_accumulator() {
    current_time = static_cast<float>(glfwGetTime());
    float frame_time = current_time - previous_time;
    previous_time = current_time;
    frame_time = std::min(frame_time, 0.25f);
    accumulator += frame_time;
}

bool Timer::can_step() const {
    return accumulator >= delta_time;
}

void Timer::take_step() {
    accumulator -= delta_time;
}

} // namespace timer
