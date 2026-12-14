#ifndef __BITMAP_H__
#define __BITMAP_H__

#include "pixel.hpp"
#include "timing.h"

#include <spdlog/spdlog.h>
#include <spdlog/fmt/bundled/color.h>
#include <stb_image_write.h>


class bitmap {
public:
    const int width;
    const int height;

    Pixel* data;

    bitmap(int w, int h): width(w), height(h) {
        data = new Pixel[width * height];
    }

    ~bitmap() {
        delete data;
    }

    Pixel& pixel_at(int x, int y) {
        return data[(y * width) + x];
    }

    void write_to_file(std::string filename) {
        using namespace fmt;

        spdlog::info("Writing bitmap to file: {}", styled(filename, fg(color(color::aqua))));

        const int channels = 4;
        timer GetTime;

        auto img = stbi_write_png(filename.c_str(), width, height, channels, data, channels * width);
        if (!img) {
            spdlog::error("Failed to write file");
        } else {
            auto diff = GetTime.duration<timer::milliseconds>();
            spdlog::info("Write to file IsComplete. Took {}", format(fg(color::aqua), "{:.2f}ms", diff));
        }
    }

    void fill(Pixel col) {
        spdlog::info("Filling bitmap with color: ({}, {}, {}, {})", col.r, col.g, col.b, col.a);
        for (int y = 0; y < height; y += 1) {
            for (int x = 0; x < width; x += 1) {
                data[(width * y) + x] = col;
            }
        }
    }

    void clear() {
        spdlog::info("Clearing bitmap...");
        for (int y = 0; y < height; y += 1) {
            for (int x = 0; x < width; x += 1) {
                data[(width * y) + x] = Pixel { 0, 0, 0, 0 };
            }
        }
    }
};


#endif//__BITMAP_H__
