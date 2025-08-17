#include <iostream>

#include <fstream>
#include <vector>
#include <cstdint>
#include <random>
#include <cstring>

#include <image_header_struct.hpp>

struct ImagePixelData
{
    std::vector<unsigned char> buffer;

    ImagePixelData(uint32_t width, uint32_t height)
    {
        generateSampleImageData(width, height);
    }

    void generateSampleImageData(uint32_t width, uint32_t height)
    {
        std::random_device rd;                        // Seed generator (non-deterministic)
        std::mt19937 gen(rd());                       // Mersenne Twister RNG engine
        std::uniform_int_distribution<> dist(0, 255); // Uniform distribution [0,255]

        for (int i = 0; i < width * height; ++i)
        {
            unsigned char blue = static_cast<unsigned char>(dist(gen));
            unsigned char green = static_cast<unsigned char>(dist(gen));
            unsigned char red = static_cast<unsigned char>(dist(gen));

            buffer.push_back(blue);
            buffer.push_back(green);
            buffer.push_back(red);
            buffer.push_back(0x00);
        }
    }
};

int main()
{
    const uint32_t IMG_WIDTH{64};
    const uint32_t IMG_HEIGHT{64};

    BmpFileHeader bmp_header;
    DibHeader dib_header(IMG_WIDTH, IMG_HEIGHT);
    ImagePixelData pixel_data(IMG_WIDTH, IMG_HEIGHT);

    // Total size = header(14) + DIB(40) + pixel data(IMG_WIDTH * IMG_HEIGHT * 4)
    uint32_t fileSize = sizeof(bmp_header) + sizeof(dib_header) + pixel_data.buffer.size();
    std::cout << "file size: " << fileSize << '\n';

    bmp_header.set_file_size(fileSize);

    // final image buffer
    std::vector<unsigned char> final_buffer;
    final_buffer.reserve(fileSize);

    final_buffer.insert(final_buffer.end(), reinterpret_cast<unsigned char *>(&bmp_header), reinterpret_cast<unsigned char *>(&bmp_header + 1));
    final_buffer.insert(final_buffer.end(), reinterpret_cast<unsigned char *>(&dib_header), reinterpret_cast<unsigned char *>(&dib_header + 1));
    final_buffer.insert(final_buffer.end(), pixel_data.buffer.begin(), pixel_data.buffer.end());

    // output BMP file
    std::ofstream file("output_file.bmp", std::ofstream::binary);
    file.write(reinterpret_cast<char *>(final_buffer.data()), final_buffer.size());

    return 0;
}
