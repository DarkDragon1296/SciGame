/* TODO: Rename HDTV to aspect ratio */

#pragma once

#include <GLFW/glfw3.h>
#include <memory>
#include <optional>

namespace render {

enum class HDTV { // TODO: rename it
    NONE,
    HDTV_16_9,
    HDTV_16_10,
    HDTV_21_9,
    HDTV_32_9,
    HDTV_3_2,
    HDTV_4_3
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
    HDTV hdtv{HDTV::NONE};

    public:
    /// Also calls glfwMakeContextCurrent 
    /// on the handle if successfully inited 
    static std::optional<Window> create(int width, int height,
                                        const char *name, HDTV hdtv_);

    /// I trust that the programmer will use this function responsibly
    inline GLFWwindow *get() {
        return handle.get();
    }

    inline HDTV get_hdtv() const {
        return hdtv;
    }

    inline void set_hdtv(HDTV hdtv_) {
        hdtv = hdtv_;
    }

    private:
    Window(int width, int height, const char *name, HDTV hdtv_);
};

}