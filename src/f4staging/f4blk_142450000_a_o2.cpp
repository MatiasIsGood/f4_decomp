// src/f4staging/f4blk_142450000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x14245a270
namespace f4m_14245a270 {
// png_muldiv: safe multiply-then-divide with overflow check // src: PDB 1.10.155

extern double FUN_142937abc(double a);

int png_muldiv(int *result, int a, int b, int c)
{
    if (c != 0)
    {
        if (a == 0 || b == 0)
        {
            *result = 0;
            return 1;
        }
        double v = FUN_142937abc((double)a * (double)b / (double)c + 0.5);
        if (v <= 2147483647.0 && v >= -2147483648.0)
        {
            *result = (int)v;
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_14245a270

// @f4 0x14245a300
namespace f4m_14245a300 {
uint8_t FUN_14245f8e0(uint64_t, char *);

int FUN_14245a300(uint64_t a1,int a2,int a3,int a4)
{
    double v1;

    if (a4 != 0) {
        if (a2 == 0) {
            return 0;
        }
        if (a3 == 0) {
            return 0;
        }
        v1 = (double)floor(((double)a2 * (double)a3) / (double)a4 + 0.5) ;
        if ((v1 <= 2147483647.0) && (-2147483648.0 <= v1)) {
            return (int)v1;
        }
    }
    FUN_14245f8e0(a1,"fixed point overflow ignored");
    return 0;
}
}   // namespace f4m_14245a300

// @f4 0x14245a3d0
namespace f4m_14245a3d0 {
extern "C" double FUN_142937abc(double x);
extern "C" double DAT_142c89528;
extern "C" double DAT_142c68000;
extern "C" double DAT_142db9700;
extern "C" double DAT_142db9708;

extern "C" int FUN_14245a3d0(int a, int b)
{
    double d = static_cast<double>(a) * DAT_142c89528 * static_cast<double>(b) + DAT_142c68000;
    d = FUN_142937abc(d);
    if (DAT_142db9700 >= d && d >= DAT_142db9708) {
        return static_cast<int>(d);
    }
    return 0;
}
}   // namespace f4m_14245a3d0

// @f4 0x14245a430
namespace f4m_14245a430 {
extern "C" double __cdecl floor(double);

int FUN_14245a430(int a, int b)
{
    double v = floor(1000000000000000.0 / a / b + 0.5);
    if (v <= 2147483647.0 && v >= -2147483648.0)
        return (int)v;
    return 0;
}
}   // namespace f4m_14245a430

// @f4 0x14245a6a0
namespace f4m_14245a6a0 {
// FUN_14245a6a0: 1 when the value lies outside the range 95000..105000.

unsigned int FUN_14245a6a0(unsigned int a_value)
{
    return a_value - 95000 > 10000;
}
}   // namespace f4m_14245a6a0

// @f4 0x14245ad30
namespace f4m_14245ad30 {
struct png_color_8 // src: libpng public type
{
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char gray;
    unsigned char alpha;
};

struct png_struct_def // src: libpng PNG state and gamma table layout
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint32_t unknown158;
    uint32_t transformations;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;
    uint64_t unknown210;
    uint64_t unknown218;
    uint64_t unknown220;
    uint64_t unknown228;
    uint64_t unknown230;
    uint64_t unknown238;
    uint64_t unknown240;
    uint64_t unknown248;
    uint64_t unknown250;
    uint64_t unknown258;
    uint64_t unknown260;
    uint32_t unknown268;
    unsigned char unknown26C;
    unsigned char unknown26D;
    unsigned char unknown26E;
    unsigned char color_type;
    uint64_t unknown270;
    uint64_t unknown278;
    uint64_t unknown280;
    uint64_t unknown288;
    uint64_t unknown290;
    uint64_t unknown298;
    uint64_t unknown2A0;
    uint64_t unknown2A8;
    int gamma_shift;
    int gamma;
    int screen_gamma;
    unsigned char* gamma_table;
    uint16_t** gamma_16_table;
    unsigned char* gamma_from_1;
    unsigned char* gamma_to_1;
    uint16_t** gamma_16_from_1;
    uint16_t** gamma_16_to_1;
    png_color_8 sig_bit;
};

// src: libpng transformation flags and fixed-point gamma representation
enum
{
    PNG_COLOR_MASK_COLOR = 2,
    PNG_COMPOSE = 0x80,
    PNG_RGB_TO_GRAY = 0x600000,
    PNG_16_TO_8 = 0x400,
    PNG_SCALE_16_TO_8 = 0x4000000,
    PNG_MAX_GAMMA_8 = 11,
    PNG_FP_1 = 100000
};

void FUN_14245f8e0(const png_struct_def* png_ptr, const char* warning);
void FUN_14245abb0(png_struct_def* png_ptr);
int FUN_14245a430(int gamma, int screen_gamma);
int png_reciprocal(int gamma); // src: shared symbol map
void FUN_14245aab0(png_struct_def* png_ptr, unsigned char** table, int gamma);
void FUN_14245a8a0(png_struct_def* png_ptr, uint16_t*** table, unsigned int shift, int gamma);
void FUN_14245a6c0(png_struct_def* png_ptr, uint16_t*** table, unsigned int shift, int gamma);

// src: libpng gamma lookup table construction
void FUN_14245ad30(png_struct_def* png_ptr, int bit_depth)
{
    if (png_ptr->gamma_table != NULL || png_ptr->gamma_16_table != NULL)
    {
        FUN_14245f8e0(png_ptr, "gamma table being rebuilt");
        FUN_14245abb0(png_ptr);
    }

    if (bit_depth <= 8)
    {
        FUN_14245aab0(png_ptr, &png_ptr->gamma_table,
            png_ptr->screen_gamma > 0 ? FUN_14245a430(png_ptr->gamma, png_ptr->screen_gamma) : PNG_FP_1);

        if ((png_ptr->transformations & (PNG_COMPOSE | PNG_RGB_TO_GRAY)) != 0)
        {
            double inverse = floor(1E10 / png_ptr->gamma + .5);
            int to_linear = inverse <= 2147483647. && inverse >= -2147483648. ? static_cast<int>(inverse) : 0;
            FUN_14245aab0(png_ptr, &png_ptr->gamma_to_1, to_linear);
            FUN_14245aab0(png_ptr, &png_ptr->gamma_from_1,
                png_ptr->screen_gamma > 0 ? png_reciprocal(png_ptr->screen_gamma) : png_ptr->gamma);
        }
    }
    else
    {
        unsigned char sig_bit;
        if ((png_ptr->color_type & PNG_COLOR_MASK_COLOR) != 0)
        {
            sig_bit = png_ptr->sig_bit.red;
            if (png_ptr->sig_bit.green > sig_bit)
                sig_bit = png_ptr->sig_bit.green;
            if (png_ptr->sig_bit.blue > sig_bit)
                sig_bit = png_ptr->sig_bit.blue;
        }
        else
            sig_bit = png_ptr->sig_bit.gray;

        unsigned char shift;
        if (sig_bit > 0 && sig_bit < 16)
            shift = static_cast<unsigned char>(16 - sig_bit);
        else
            shift = 0;

        if ((png_ptr->transformations & (PNG_16_TO_8 | PNG_SCALE_16_TO_8)) != 0 && shift < 16 - PNG_MAX_GAMMA_8)
            shift = 16 - PNG_MAX_GAMMA_8;
        if (shift > 8)
            shift = 8;

        png_ptr->gamma_shift = shift;
        if ((png_ptr->transformations & (PNG_16_TO_8 | PNG_SCALE_16_TO_8)) != 0)
        {
            int gamma;
            if (png_ptr->screen_gamma > 0)
            {
                double product = floor(png_ptr->gamma * 1E-5 * png_ptr->screen_gamma + .5);
                gamma = product <= 2147483647. && product >= -2147483648. ? static_cast<int>(product) : 0;
            }
            else
                gamma = PNG_FP_1;
            FUN_14245a8a0(png_ptr, &png_ptr->gamma_16_table, shift, gamma);
        }
        else
            FUN_14245a6c0(png_ptr, &png_ptr->gamma_16_table, shift,
                png_ptr->screen_gamma > 0 ? FUN_14245a430(png_ptr->gamma, png_ptr->screen_gamma) : PNG_FP_1);

        if ((png_ptr->transformations & (PNG_COMPOSE | PNG_RGB_TO_GRAY)) != 0)
        {
            double inverse = floor(1E10 / png_ptr->gamma + .5);
            int to_linear = inverse <= 2147483647. && inverse >= -2147483648. ? static_cast<int>(inverse) : 0;
            FUN_14245a6c0(png_ptr, &png_ptr->gamma_16_to_1, shift, to_linear);
            FUN_14245a6c0(png_ptr, &png_ptr->gamma_16_from_1, shift,
                png_ptr->screen_gamma > 0 ? png_reciprocal(png_ptr->screen_gamma) : png_ptr->gamma);
        }
    }
}
}   // namespace f4m_14245ad30
