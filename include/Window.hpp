#pragma once

#include <GLFW/glfw3.h>
#include <memory>
#include <optional>

namespace render { // TODO: Rename to "namespace window"

enum class AspectRatio {
    AR_NONE,
    AR_16_9,
    AR_16_10,
    AR_21_9,
    AR_32_9,
    AR_3_2,
    AR_4_3
};

enum WindowProperties {
  WINDOW_INIT_HEIGHT = 600,
  WINDOW_INIT_WIDTH  = 800
};

class Window {
    struct WindowDeleter {
        void operator()(GLFWwindow *ptr) {
            if (ptr)
                glfwDestroyWindow(ptr);
        }
    };

    std::unique_ptr<GLFWwindow, WindowDeleter> handle; 
    AspectRatio aspect_ratio{AspectRatio::AR_NONE};

    public:
    /// Also calls glfwMakeContextCurrent 
    /// on the handle if successfully inited 
    static std::optional<Window> create(int width, int height,
                                        const char *name,
                                        AspectRatio aspect_ratio_);

    /// I trust that the programmer will use this function responsibly
    inline GLFWwindow *get() {
        return handle.get();
    }

    inline AspectRatio get_aspect_ratio() const {
        return aspect_ratio;
    }

    inline void set_aspect_ratio(AspectRatio aspect_ratio_) {
        aspect_ratio = aspect_ratio_;
    }

    private:
    Window(int width, int height, const char *name, AspectRatio aspect_ratio_);
};

} // namespace render