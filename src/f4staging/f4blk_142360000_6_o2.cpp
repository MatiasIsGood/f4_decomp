// src/f4staging/f4blk_142360000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>

// @f4 0x142366160
namespace f4m_142366160 {
// src: PC_PDB_2019 0x142366160 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, the local enum, helpers)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members, channel accessors, GetRGB)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }

            void GetRGB(unsigned char* red, unsigned char* green, unsigned char* blue) const
            {
                *red = GetRed();
                *green = GetGreen();
                *blue = GetBlue();
            }

            void GetHSV(int* ph, int* ps, int* pv) const;

            Rgb32 Channels;
        };

        void Color::GetHSV(int* ph, int* ps, int* pv) const
        {
            unsigned char red;
            unsigned char green;
            unsigned char blue;
            GetRGB(&red, &green, &blue);
            int r = red;
            int g = green;
            int b = blue;

            // Which channel is the brightest decides the sector of the hue.
            enum ColorType
            {
                CT_Red,
                CT_Green,
                CT_Blue
            };
            unsigned int largest = r;
            ColorType largestType = CT_Red;
            if (static_cast<unsigned int>(g) > largest)
            {
                largest = g;
                largestType = CT_Green;
            }
            if (static_cast<unsigned int>(b) > largest)
            {
                largest = b;
                largestType = CT_Blue;
            }

            unsigned int smallest = r;
            if (static_cast<unsigned int>(g) < smallest)
            {
                smallest = g;
            }
            if (static_cast<unsigned int>(b) < smallest)
            {
                smallest = b;
            }

            int range = largest - smallest;

            *pv = largest;
            *ps = largest ? (510 * range + largest) / (2 * largest) : 0;

            if (*ps == 0)
            {
                *ph = 0;
            }
            else
            {
                switch (largestType)
                {
                case CT_Red:
                    if (g >= b)
                    {
                        *ph = (120 * (g - b) + range) / (2 * range);
                    }
                    else
                    {
                        *ph = (120 * (g - b + range) + range) / (2 * range) + 300;
                    }
                    break;
                case CT_Green:
                    if (b > r)
                    {
                        *ph = 120 + (120 * (b - r) + range) / (2 * range);
                    }
                    else
                    {
                        *ph = 60 + (120 * (b - r + range) + range) / (2 * range);
                    }
                    break;
                case CT_Blue:
                    if (r > g)
                    {
                        *ph = 240 + (120 * (r - g) + range) / (2 * range);
                    }
                    else
                    {
                        *ph = 180 + (120 * (r - g + range) + range) / (2 * range);
                    }
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_142366160

// @f4 0x1423662b0
namespace f4m_1423662b0 {
// src: PC_PDB_2019 0x1423662b0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min)
        template <class T>
        inline T Min(T a, T b)
        {
            return (a < b) ? a : b;
        }

        // src: PDB 1.10.155 (Max)
        template <class T>
        inline T Max(T a, T b)
        {
            return (a > b) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (members, GetRed, GetGreen, GetBlue, GetRGBFloat, GetHSV)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }

            // each channel scaled to 0..1
            void GetRGBFloat(float* pr, float* pg, float* pb) const
            {
                *pr = GetRed() == 0 ? 0 : GetRed() / 255.0f;
                *pg = GetGreen() == 0 ? 0 : GetGreen() / 255.0f;
                *pb = GetBlue() == 0 ? 0 : GetBlue() / 255.0f;
            }

            void GetHSV(float* ph, float* ps, float* pv) const;

            union
            {
                Rgb32 Channels;
                uint8_t unknown000[0x4];
            };
        };

        // hue, saturation and value, each in 0..1
        void Color::GetHSV(float* ph, float* ps, float* pv) const
        {
            float red, green, blue;
            GetRGBFloat(&red, &green, &blue);

            float lowest = Alg::Min(red, Alg::Min(green, blue));
            float highest = Alg::Max(red, Alg::Max(green, blue));
            float range = highest - lowest;

            *pv = highest;
            if (highest == 0)
            {
                // black: no saturation, no hue
                *ps = 0.0f;
                *ph = 0.0f;
                return;
            }
            *ps = range / highest;

            if (*ps == 0.0f)
            {
                *ph = 0.0f;
                return;
            }

            if (red == highest)
            {
                *ph = (green - blue) / range;
            }
            else if (green == highest)
            {
                *ph = 2 + (blue - red) / range;
            }
            else
            {
                *ph = 4 + (red - green) / range;
            }

            // sixths of the circle to a 0..1 turn
            *ph /= 6.0;
            if (*ph < 0.0)
            {
                *ph += 1.0;
            }
            if (*ph > 1.0)
            {
                *ph -= 1.0;
            }
        }
    }
}
}   // namespace f4m_1423662b0

// @f4 0x142366480
namespace f4m_142366480 {
struct ColorByte_142366480 { uint8_t b, g, r; };
extern float DAT_142c75d78;
void FUN_142365bf0(double a, double b, double c, double* o1, double* o2, double* o3);
void FUN_142366480(ColorByte_142366480* self, float h, float s, float v)
{
    double r, g, b;
    FUN_142365bf0(h, s, v, &r, &g, &b);
    self->r = (uint8_t)((float)r * 255.0f);
    self->g = (uint8_t)((float)g * 255.0f);
    self->b = (uint8_t)((float)b * 255.0f);
}
}   // namespace f4m_142366480

// @f4 0x142366520
namespace f4m_142366520 {
// src: PC_PDB_2019 0x142366520 (function name, class name)
// src: PDB 1.10.155 (members, parameter and helper names, layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (Rgb32, Channels, SetRed, SetGreen, SetBlue, SetRGB, SetHSV)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            void SetRed(unsigned char r) { Channels.Red = r; }
            void SetGreen(unsigned char g) { Channels.Green = g; }
            void SetBlue(unsigned char b) { Channels.Blue = b; }

            void SetRGB(unsigned char r, unsigned char g, unsigned char b)
            {
                SetRed(r);
                SetGreen(g);
                SetBlue(b);
            }

            void SetHSV(int h, int s, int v);

            // the PDB's union: the channels used here, and a gap at the union's size with the raw word's alignment
            union
            {
                Rgb32 Channels;
                uint32_t unknown000[0x1];
            };
        };

        // hue in degrees, saturation and value 0..255; a grey (no saturation, or a negative hue) keeps all three
        // channels at the value. Otherwise the hue's sixth picks which channel is the value, which the floor and
        // which the rising or falling ramp, all rounded to the nearest step.
        void Color::SetHSV(int h, int s, int v)
        {
            int red = v;
            int green = v;
            int blue = v;

            if (s != 0 && h > -1)
            {
                if (h >= 360)
                {
                    h %= 360;
                }
                unsigned int within = h % 60;
                h /= 60;

                unsigned int low = (unsigned int)(2 * v * (255 - s) + 255) / 510;
                if (h & 1)
                {
                    unsigned int falling = (unsigned int)(2 * v * (15300 - s * within) + 15300) / 30600;
                    switch (h)
                    {
                    case 1:
                        red = (int)falling;
                        green = v;
                        blue = (int)low;
                        break;
                    case 3:
                        red = (int)low;
                        green = (int)falling;
                        blue = v;
                        break;
                    case 5:
                        red = v;
                        green = (int)low;
                        blue = (int)falling;
                        break;
                    }
                }
                else
                {
                    unsigned int rising = (unsigned int)(2 * v * (15300 - s * (60 - within)) + 15300) / 30600;
                    switch (h)
                    {
                    case 0:
                        red = v;
                        green = (int)rising;
                        blue = (int)low;
                        break;
                    case 2:
                        red = (int)low;
                        green = v;
                        blue = (int)rising;
                        break;
                    case 4:
                        red = (int)rising;
                        green = (int)low;
                        blue = v;
                        break;
                    }
                }
            }

            SetRGB((unsigned char)red, (unsigned char)green, (unsigned char)blue);
        }
    }
}
}   // namespace f4m_142366520

// @f4 0x142366670
namespace f4m_142366670 {
namespace Scaleform {
namespace Render {

class Color
{
public:
    struct Rgb32
    {
        unsigned char Blue;
        unsigned char Green;
        unsigned char Red;
        unsigned char Alpha;
    };

    union
    {
        Rgb32 Channels;
        unsigned long Raw;
    };

    inline void SetRGBFloat(float r, float g, float b)
    {
        Channels.Red = (unsigned char)(r * 255);
        Channels.Green = (unsigned char)(g * 255);
        Channels.Blue = (unsigned char)(b * 255);
    }

    // src: PC_PDB_2019 0x142366670
    void SetHSV(float h, float s, float v);
};

void Color::SetHSV(float h, float s, float v)
{
    float r, g, b;
    float f, p, q, t;

    if (s == 0)
    {
        // achromatic (gray)
        r = g = b = v;
        goto convert_rgb;
    }
    // sector 0 to 5
    if (h == 1.0)
        h = 0.0;
    else
        h *= 6.0;
    // factorial part of hue
    f = h - (int)h;
    p = v * (1.0f - s);
    q = v * (1.0f - s * f);
    t = v * (1.0f - s * (1.0f - f));
    switch ((int)h)
    {
    case 0:
        r = v;
        g = t;
        b = p;
        break;
    case 1:
        r = q;
        g = v;
        b = p;
        break;
    case 2:
        r = p;
        g = v;
        b = t;
        break;
    case 3:
        r = p;
        g = q;
        b = v;
        break;
    case 4:
        r = t;
        g = p;
        b = v;
        break;
    default:
        r = v;
        g = p;
        b = q;
        break;
    }
convert_rgb:
    SetRGBFloat(r, g, b);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142366670

// @f4 0x142366790
namespace f4m_142366790 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142366790(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_142366790(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_142366790

// @f4 0x142366830
namespace f4m_142366830 {
extern "C" char DAT_142d274a0;
extern "C" char DAT_142f00338;

namespace Scaleform {
namespace Render {

struct GradientRecord;

enum GradientType {
    GRADIENT_Linear,
    GRADIENT_Radial
};

struct RefCountImplCore {
    void* volatile vtable;
    unsigned int refCount;
};

class GradientData : public RefCountImplCore {
public:
    GradientData(GradientType type, unsigned short recordCount, bool linearRgb);
    bool SetRecordCount(unsigned short recordCount, bool);

    bool LinearRGB;
    unsigned char Type;
    unsigned short RecordCount;
    GradientRecord* pRecords;
    float FocalRatio;
    const GradientData* pMorphTo;
};

// src: PC_PDB_2019 0x142366830
GradientData::GradientData(GradientType type, unsigned short recordCount, bool linearRgb)
{
    this->vtable = &DAT_142d274a0;
    this->vtable = &DAT_142f00338;
    this->Type = static_cast<unsigned char>(type);
    this->RecordCount = 0;
    this->pRecords = nullptr;
    this->FocalRatio = 0.0f;
    this->pMorphTo = nullptr;
    this->refCount = 1;
    this->LinearRGB = linearRgb;
    this->SetRecordCount(recordCount, false);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142366830

// @f4 0x142366960
namespace f4m_142366960 {
namespace Scaleform {
namespace Render {

union Color {
  unsigned Raw;
  struct {
    unsigned char Blue, Green, Red, Alpha;
  } Channels;
};

class GradientRecord {
public:
  unsigned char Ratio;
  Color ColorV;
};

class GradientRamp {
  unsigned char Ramp[1024];

public:
  GradientRamp(const GradientRecord *records, unsigned recordCount,
               float gamma);
};

struct RampColor {
  unsigned char red, green, blue, alpha;
};

struct LinearColor {
  unsigned short red, green, blue, alpha;

  static inline unsigned short linear(unsigned char channel, float gamma) {
    return (unsigned short)floorf(powf(channel / 255.0f, gamma) * 65535.0f +
                                  0.5f);
  }
  inline void set(const Color &color, float gamma) {
    unsigned short a = color.Channels.Alpha;
    red = linear(color.Channels.Red, gamma);
    green = linear(color.Channels.Green, gamma);
    blue = linear(color.Channels.Blue, gamma);
    alpha = (a << 8) | a;
  }
  static __forceinline int interpolate(unsigned short low, unsigned short high,
                                       int step, unsigned range,
                                       bool eightBit) {
    const int divisor = int(eightBit ? (range << 8) | range : range);
    return low + (high - low) * step / divisor;
  }
  static inline unsigned char encode(unsigned short channel,
                                     float inverseGamma) {
    return (unsigned char)floorf(
        powf(channel / 65535.0f, inverseGamma) * 255.0f + 0.5f);
  }
};

// src: PC_PDB_2019 0x142366960
GradientRamp::GradientRamp(const GradientRecord *records, unsigned recordCount,
                           float gamma) {
  GradientRecord fakeColor;
  if (!recordCount || !records) {
    fakeColor.Ratio = 0;
    fakeColor.ColorV.Raw = 0xff000000;
    recordCount = 1;
    records = &fakeColor;
  }
  RampColor c;
  c.red = records->ColorV.Channels.Red;
  c.green = records->ColorV.Channels.Green;
  c.blue = records->ColorV.Channels.Blue;
  c.alpha = records->ColorV.Channels.Alpha;
  if (recordCount > 1) {
    float inverseGamma = 1.0f / gamma;
    unsigned start = records->Ratio;
    unsigned end = 0;
    {
      RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[0]);
      for (unsigned n = start; n; --n)
        *dst++ = c;
    }
    for (unsigned record = 1; record < recordCount; ++record) {
      const GradientRecord &from = records[record - 1];
      const GradientRecord &to = records[record];
      end = to.Ratio;
      if (end < start)
        end = start;
      LinearColor c1, c2;
      c1.set(from.ColorV, gamma);
      c2.set(to.ColorV, gamma);
      unsigned span = end - start;
      if (gamma == 1.0f) {
        for (unsigned firstPixel = start; start < end; ++start) {
          c.red = LinearColor::interpolate(
              c1.red, c2.red, int(start - firstPixel + 1), span, true);
          c.green = LinearColor::interpolate(
              c1.green, c2.green, int(start - firstPixel + 1), span, true);
          c.blue = LinearColor::interpolate(
              c1.blue, c2.blue, int(start - firstPixel + 1), span, true);
          c.alpha = LinearColor::interpolate(
              c1.alpha, c2.alpha, int(start - firstPixel + 1), span, true);
          *reinterpret_cast<RampColor *>(&Ramp[start * 4]) = c;
        }
      } else {
        for (unsigned firstPixel = start; start < end; ++start) {
          c.red = LinearColor::encode(
              LinearColor::interpolate(
                  c1.red, c2.red, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.green = LinearColor::encode(
              LinearColor::interpolate(
                  c1.green, c2.green, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.blue = LinearColor::encode(
              LinearColor::interpolate(
                  c1.blue, c2.blue, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.alpha = LinearColor::interpolate(
              c1.alpha, c2.alpha, int(start - firstPixel + 1), span, true);
          *reinterpret_cast<RampColor *>(&Ramp[start * 4]) = c;
        }
      }
      c.red = c2.red >> 8;
      c.green = c2.green >> 8;
      c.blue = c2.blue >> 8;
      c.alpha = c2.alpha >> 8;
    }
    if (end < 256) {
      RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[end * 4]);
      for (; end < 256; ++end)
        *dst++ = c;
    }
  } else {
    RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[0]);
    for (unsigned n = 256; n; --n)
      *dst++ = c;
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142366960

// @f4 0x142366f80
namespace f4m_142366f80 {
uint64_t FUN_14210ead0(uint64_t);
class DispatchInterface142366f80_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142f00338[];
extern uint64_t DAT_146577eb0;

uint64_t FUN_142366f80(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f00338);
    if (!(value61 == 0)) {
        const uint64_t value281 = DAT_146577eb0;
        const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value281);
        reinterpret_cast<DispatchInterface142366f80_26*>(value281)->Invoke(value61);
    }
    return FUN_14210ead0(arg1);
}
}   // namespace f4m_142366f80

// @f4 0x142366fc0
namespace f4m_142366fc0 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

extern char DAT_142f00340[];
void FUN_14232efc0(unsigned __int64, Object*);
void FUN_14210ec90(unsigned __int64);
void FUN_142137e00(Object*);

void FUN_142366fc0(Object* apThis)
{
	apThis->p0 = DAT_142f00340;
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	FUN_14232efc0(v0, apThis);
	}
	unsigned __int64 v1 = apThis->u30;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	FUN_142137e00(apThis);
}
}   // namespace f4m_142366fc0
