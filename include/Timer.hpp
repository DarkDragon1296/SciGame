#pragma once

namespace timer
{

class Timer {
// TODO: add frame_counter, increase it every take_step()
    float delta_time = 1.0f / 60.0f;
    float previous_time = 0.0f;
    float current_time = 0.0f;
    float accumulator = 0.0f;

    public:
    Timer();

    void set_delta_time(float dt);
    float get_delta_time() const;
    void update_accumulator();
    bool can_step() const;
    void take_step();
};

} // namespace timer
