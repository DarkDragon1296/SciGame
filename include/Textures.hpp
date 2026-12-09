#pragma once

#include "glad.hpp"
#include <iostream>
#include <string>

class Texture { // TODO: Big V
    char *path;
    std::string file_name;
    GLuint id;

    void del();

    public:
    Texture(char *&&path_) {};

    const GLuint get() const;
    void set();
};