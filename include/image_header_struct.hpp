#pragma once

#include <vector>
#include <cstdint>

struct __attribute__((packed)) BmpFileHeader
{
    unsigned char file_type[2] = {0x42, 0x4D};
    unsigned char file_size[4];
    unsigned char reserved1[2] = {0, 0};
    unsigned char reserved2[2] = {0, 0};
    unsigned char offset_of_image_data[4] = {
        0x36,
        0x00,
        0x00,
        0x00,
    };

    void set_file_size(uint32_t filesize)
    {
        for (int i = 0; i < 4; ++i)
        {
            file_size[i] = (filesize >> 8 * i) & 0xFF;
        }
    }
};

struct __attribute__((packed)) DibHeader
{
    unsigned char size_of_this_header[4] = {0x28, 0x00, 0x00, 0x00};
    unsigned char bitmap_width[4];
    unsigned char bitmap_height[4];
    unsigned char number_of_color_planes[2] = {0x01, 0x00};
    unsigned char number_of_bits_per_pixel[2] = {0x20, 0x00};
    unsigned char compression_method[4] = {0x00, 0x00, 0x00, 0x00};
    unsigned char raw_image_data_size[4];
    unsigned char horizontal_resolution[4];
    unsigned char vertical_resolution[4];
    unsigned char number_of_colors_in_color_palette[4] = {0xff, 0xff, 0xff, 0xff};
    unsigned char number_of_important_colors_used[4] = {0x00, 0x00, 0x00, 0x00};

    DibHeader(uint32_t width, uint32_t height)
    {
        for (int i = 0; i < 4; ++i)
        {
            bitmap_width[i] = (width >> 8 * i) & 0xFF;
            bitmap_height[i] = (height >> 8 * i) & 0xFF;

            horizontal_resolution[i] = (width >> 8 * i) & 0xFF;
            vertical_resolution[i] = (height >> 8 * i) & 0xFF;

            raw_image_data_size[i] = (static_cast<uint32_t>(height * width) >> 8 * i) & 0xFF;
        }
    }
};
