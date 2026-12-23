// src/f4staging/f4blk_140650000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140657890
namespace f4m_140657890 {
extern "C" float powf(float, float);

struct LabColor {
    float lightness, a, b;
};

struct RGBColor {
    float red, green, blue;
};

// src: REASONED from the CIELAB inverse transfer, D65 white point and sRGB transfer
void ConvertLabToRGB(const LabColor& lab, RGBColor& rgb) {
    float y = (lab.lightness + 16.0f) / 116.0f;
    float x = lab.a / 500.0f + y;
    float z = y - lab.b / 200.0f;

    y = y * y * y > 0.008856f ? y * y * y : (y - 16.0f / 116.0f) / 7.787f;
    x = x * x * x > 0.008856 ? x * x * x : (x - 16.0f / 116.0f) / 7.787f;
    z = z * z * z > 0.008856 ? z * z * z : (z - 16.0f / 116.0f) / 7.787f;
    x = 95.047f * x / 100.0f;
    y = 100.0f * y / 100.0f;
    z = 108.883f * z / 100.0f;

    float r = x * 3.2406f - y * 1.5372f - z * 0.4986f;
    float g = y * 1.8758f - x * 0.9689f + z * 0.0415f;
    float b = x * 0.0557f - y * 0.2040f + z * 1.0570f;

    r = r > 0.0031308f ? 1.055f * powf(r, 1.0f / 2.4f) - 0.055f : 12.92f * r;
    g = g > 0.0031308f ? 1.055f * powf(g, 1.0f / 2.4f) - 0.055f : 12.92f * g;
    b = b > 0.0031308f ? 1.055f * powf(b, 1.0f / 2.4f) - 0.055f : 12.92f * b;
    rgb.red = r;
    rgb.green = g;
    rgb.blue = b;
}
}   // namespace f4m_140657890

// @f4 0x140657ad0
namespace f4m_140657ad0 {
extern "C" float powf(float, float);

struct ColorRGB {
    float red, green, blue;
};

struct ColorLab {
    float lightness, a, b;
};

void FUN_140657ad0(const ColorRGB& rgb, ColorLab& lab) {
    float r = rgb.red;
    float g = rgb.green;
    float b = rgb.blue;
    r = r > 0.04045f ? powf((r + 0.055f) / 1.055f, 2.4f) : r / 12.92f;
    g = g > 0.04045f ? powf((g + 0.055f) / 1.055f, 2.4f) : g / 12.92f;
    b = b > 0.04045f ? powf((b + 0.055f) / 1.055f, 2.4f) : b / 12.92f;
    r *= 100.0f;
    g *= 100.0f;
    b *= 100.0f;

    float x = (r * 0.4124f + g * 0.3576f + b * 0.1805f) / 95.047f;
    float y = (r * 0.2126f + g * 0.7152f + b * 0.0722f) / 100.0f;
    float z = (r * 0.0193f + g * 0.1192f + b * 0.9505f) / 108.883f;
    x = x > 0.008856f ? powf(x, 1.0f / 3.0f) : 7.787f * x + 16.0f / 116.0f;
    y = y > 0.008856f ? powf(y, 1.0f / 3.0f) : 7.787f * y + 16.0f / 116.0f;
    z = z > 0.008856f ? powf(z, 1.0f / 3.0f) : 7.787f * z + 16.0f / 116.0f;
    lab.lightness = 116.0f * y - 16.0f;
    lab.a = 500.0f * (x - y);
    lab.b = 200.0f * (y - z);
}
}   // namespace f4m_140657ad0
