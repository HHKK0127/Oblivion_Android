// Decodes a DDS with the app's decoder and writes raw RGBA, for the
// cross-check against an independent implementation (dds_crosscheck.py).
//
//   g++ -std=c++17 -O2 -I app/src/main/cpp dds_crosscheck_dump.cpp -o dds_dump
//   ./dds_dump <in.dds> <out.raw>     # prints "<width> <height>"

#include "assets/dds_decode.h"

#include <cstdio>
#include <cstdint>
#include <vector>

int main(int argc, char** argv) {
    if (argc < 3) {
        return 2;
    }
    FILE* f = std::fopen(argv[1], "rb");
    if (f == nullptr) {
        return 3;
    }
    std::vector<uint8_t> data;
    uint8_t buf[65536];
    size_t n = 0;
    while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) {
        data.insert(data.end(), buf, buf + n);
    }
    std::fclose(f);
    oblivion::RgbaImage img;
    if (!oblivion::decodeDds(data.data(), data.size(), img)) {
        std::printf("FAIL\n");
        return 4;
    }
    FILE* o = std::fopen(argv[2], "wb");
    if (o == nullptr) {
        return 5;
    }
    std::fwrite(img.pixels.data(), 1, img.pixels.size(), o);
    std::fclose(o);
    std::printf("%u %u\n", img.width, img.height);
    return 0;
}
