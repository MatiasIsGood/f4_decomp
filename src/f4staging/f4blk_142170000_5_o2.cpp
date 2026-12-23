// src/f4staging/f4blk_142170000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x142175070
namespace f4m_142175070 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {

// Whether the value is not a number.  src: PC_PDB_2019
inline bool IsNaN(double v)
{
    union {
        uint64_t i;
        double d;
    } u;
    u.d = v;
    return (u.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (u.i & 0x000FFFFFFFFFFFFFULL) != 0;
}

}  // namespace NumberUtil

namespace AS3 {
namespace Instances {
namespace fl {

// The base of script object instances.  src: PC_PDB_2019
class Object {
public:
    char pad00[0x40];
};

// A script Date object.  src: PC_PDB_2019
class Date : public Object {
public:
    void AS3getDay(double& result);
    int GetLocalTZA() const;

    int LocalTZA;      // 0x40
    bool UseDST;       // 0x44
    double TimeValue;  // 0x48
};

static const double msPerDay = 86400000.0;

// src: PC_PDB_2019 0x142175070
void Date::AS3getDay(double& result)
{
    if (NumberUtil::IsNaN(TimeValue)) {
        result = TimeValue;
        return;
    }
    int iDay = (int)fmod(floor((GetLocalTZA() + TimeValue) / msPerDay) + 4.0, 7.0);
    if (iDay < 0)
        iDay += 7;
    result = iDay;
}

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142175070

// @f4 0x142175120
namespace f4m_142175120 {
// src: PC_PDB_2019 0x142175120

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;
    static double YearFromTime(double time);

    void AS3getFullYear(double& result);
};

void Date::AS3getFullYear(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : YearFromTime(TimeValue + GetLocalTZA());
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142175120

// @f4 0x1421751a0
namespace f4m_1421751a0 {
// src: PC_PDB_2019 0x1421751a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static int DateFromTime(double time);
    int GetLocalTZA() const;

    void AS3getHours(double& result);
};

void Date::AS3getHours(double& result)
{
    union
    {
        double d;
        unsigned __int64 u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double hours = fmod(floor((static_cast<double>(GetLocalTZA()) + TimeValue) / 3600000.0), 24.0);
    if (0 > hours)
        hours += 24.0;
    result = hours;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421751a0

// @f4 0x142175250
namespace f4m_142175250 {
// src: PC_PDB_2019 0x142175250

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Object
{
public:
    unsigned char m_internals[0x40];
};

extern double DAT_142ec3ac8;
extern double DAT_142ec3a88;
extern double DAT_142c68010;

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    static int MonthFromTime(double time);

    void AS3getMilliseconds(double& result);
};

void Date::AS3getMilliseconds(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double value = fmod(TimeValue + GetLocalTZA(), DAT_142c68010);
    if (value < 0)
        value += DAT_142c68010;
    result = value;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142175250

// @f4 0x1421752f0
namespace f4m_1421752f0 {
// src: PC_PDB_2019 0x1421752f0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Object
{
public:
    unsigned char m_internals[0x40];
};

extern double DAT_142ec3ac8;
extern double DAT_142ec3a88;

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    static int MonthFromTime(double time);

    void AS3getMinutes(double& result);
};

void Date::AS3getMinutes(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double value = fmod(floor((TimeValue + GetLocalTZA()) / DAT_142ec3ac8), DAT_142ec3a88);
    if (value < 0)
        value += DAT_142ec3a88;
    result = value;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421752f0

// @f4 0x1421753a0
namespace f4m_1421753a0 {
// src: PC_PDB_2019 0x1421753a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Object
{
public:
    unsigned char m_internals[0x40];
};

extern double DAT_142ec3ac8;
extern double DAT_142ec3a88;

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    static int MonthFromTime(double time);

    void AS3getMonth(double& result);
};

void Date::AS3getMonth(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    result = MonthFromTime(TimeValue + GetLocalTZA());
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421753a0

// @f4 0x142175430
namespace f4m_142175430 {
// src: PC_PDB_2019 0x142175430

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Object
{
public:
    unsigned char m_internals[0x40];
};

extern double DAT_142c68010;
extern double DAT_142ec3a88;

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    static int MonthFromTime(double time);

    void AS3getSeconds(double& result);
};

void Date::AS3getSeconds(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double value = fmod(floor((TimeValue + GetLocalTZA()) / DAT_142c68010), DAT_142ec3a88);
    if (value < 0)
        value += DAT_142ec3a88;
    result = value;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142175430

// @f4 0x1421754e0
namespace f4m_1421754e0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl {

class Date
{
public:
    void getTime(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    double timeValue;
};

// src: STRING "getTime" (method of the ActionScript class Date)
void Date::getTime(double& result)
{
    result = timeValue;
}

}
}
}
}
}
}   // namespace f4m_1421754e0

// @f4 0x1421754f0
namespace f4m_1421754f0 {
// src: PC_PDB_2019 0x1421754f0

// Milliseconds per minute.
extern const double DAT_142ec3ac8;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    int GetLocalTZA() const;

    void AS3getTimezoneOffset(double& result);
};

void Date::AS3getTimezoneOffset(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    const double localTime = TimeValue + GetLocalTZA();
    result = (TimeValue - localTime) / DAT_142ec3ac8;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421754f0

// @f4 0x142175570
namespace f4m_142175570 {
// src: PC_PDB_2019 0x142175570

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static int DateFromTime(double time);

    void AS3getUTCDate(double& result);
};

void Date::AS3getUTCDate(double& result)
{
    union
    {
        double d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : (double)DateFromTime(TimeValue);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142175570

// @f4 0x1421755d0
namespace f4m_1421755d0 {
// src: PC_PDB_2019 0x1421755d0

extern "C" double __cdecl floor(double v);
extern "C" double __cdecl fmod(double x, double y);

// Milliseconds per day, days per week, and the weekday of day zero.
extern const double DAT_142ec3ad8;
extern const double DAT_142ec3a70;
extern const double DAT_142d264e0;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    void AS3getUTCDay(double& result);
};

void Date::AS3getUTCDay(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    int day = (int)::fmod(::floor(TimeValue / DAT_142ec3ad8) + DAT_142d264e0, DAT_142ec3a70);
    if (day < 0)
        day += 7;
    result = day;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421755d0

// @f4 0x142175650
namespace f4m_142175650 {
// src: PC_PDB_2019 0x142175650

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    static double YearFromTime(double time);

    void AS3getUTCFullYear(double& result);
};

void Date::AS3getUTCFullYear(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    result = isNaN ? TimeValue : YearFromTime(TimeValue);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142175650

// @f4 0x1421756a0
namespace f4m_1421756a0 {
// src: PC_PDB_2019 0x1421756a0

extern "C" double __cdecl floor(double v);
extern "C" double __cdecl fmod(double x, double y);

// Milliseconds per hour, and hours per day.
extern const double DAT_142ec3ad0;
extern const double DAT_142ec3a80;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    void AS3getUTCHours(double& result);
};

void Date::AS3getUTCHours(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double hours = ::floor(TimeValue / DAT_142ec3ad0);
    hours = ::fmod(hours, DAT_142ec3a80);
    if (hours < 0)
        hours += DAT_142ec3a80;
    result = hours;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421756a0

// @f4 0x142175720
namespace f4m_142175720 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern double DAT_142c68010;

double FUN_142937ac2(double value, double modulus);

class Date
{
public:
    void FUN_142175720(double& result);

    uint8_t unknown000[0x48];
    double unknown048;
};

void Date::FUN_142175720(double& result)
{
    double value = unknown048;
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (bits & 0xfffffffffffffULL) != 0)
    {
        result = value;
        return;
    }
    value = FUN_142937ac2(value, DAT_142c68010);
    if (0.0 > value)
        value += DAT_142c68010;
    result = value;
}
}   // namespace f4m_142175720

// @f4 0x142175790
namespace f4m_142175790 {
// src: PC_PDB_2019 0x142175790

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    void AS3getUTCMinutes(double& result);
};

void Date::AS3getUTCMinutes(double& result)
{
    union
    {
        double d;
        unsigned __int64 u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double minutes = fmod(floor(TimeValue / 60000.0), 60.0);
    if (0 > minutes)
        minutes += 60.0;
    result = minutes;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142175790

// @f4 0x142175810
namespace f4m_142175810 {
struct FloatHolder_142175810
{
    uint8_t unk00[0x48];
    double value;
};

uint32_t FUN_142199200();

void FUN_142175810(const FloatHolder_142175810* holder, double* out)
{
    double value = holder->value;
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));

    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
        (bits & 0xfffffffffffffULL) != 0)
        *out = value;
    else
        *out = (double)(int32_t)FUN_142199200();
}
}   // namespace f4m_142175810

// @f4 0x142175870
namespace f4m_142175870 {
// src: PC_PDB_2019 0x142175870

extern "C" double __cdecl floor(double v);
extern "C" double __cdecl fmod(double x, double y);

// Milliseconds per second, and seconds per minute.
extern const double DAT_142c68010;
extern const double DAT_142ec3a88;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

// fl::Object is 0x40 bytes of AS3 object internals that this getter does not touch.
class Object
{
public:
    unsigned char m_internals[0x40];
};

class Date : public Object
{
public:
    int LocalTZA;       // 0x40
    bool UseDST;        // 0x44
    double TimeValue;   // 0x48

    void AS3getUTCSeconds(double& result);
};

void Date::AS3getUTCSeconds(double& result)
{
    union
    {
        double   d;
        uint64_t u;
    } bits;
    bits.d = TimeValue;

    const bool isNaN = (bits.u & 0x7ff0000000000000ull) == 0x7ff0000000000000ull &&
                       (bits.u & 0x000fffffffffffffull) != 0;
    if (isNaN)
    {
        result = TimeValue;
        return;
    }

    double seconds = ::floor(TimeValue / DAT_142c68010);
    seconds = ::fmod(seconds, DAT_142ec3a88);
    if (seconds < 0)
        seconds += DAT_142ec3a88;
    result = seconds;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142175870

// @f4 0x1421758f0
namespace f4m_1421758f0 {
typedef uint64_t (*Callback0R)(void);

void FUN_1421758f0(int64_t *argument1,uint64_t argument2)
{
  char value1;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*argument1 + 0xe0)))());
  *(bool *)argument2 = value1 == '\0';
  return;
}
}   // namespace f4m_1421758f0

// @f4 0x142175910
namespace f4m_142175910 {
extern void FUN_142175b60(void);

void FUN_142175910(uint64_t argument1,char *argument2)
{
  FUN_142175b60();
  *argument2 = *argument2 == '\0';
  return;
}
}   // namespace f4m_142175910

// @f4 0x142175b20
namespace f4m_142175b20 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual unsigned char vf29(void*, void*);
};

struct Object2
{
    unsigned char m0; // +0x0
};


void FUN_142175b20(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = apArg1->vf29(apArg3, apArg3);
}
}   // namespace f4m_142175b20

// @f4 0x142175b40
namespace f4m_142175b40 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual unsigned char vf28(void*);
};

struct Object2
{
    unsigned char m0; // +0x0
};


void FUN_142175b40(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf28(apArg2);
}
}   // namespace f4m_142175b40

// @f4 0x142175b60
namespace f4m_142175b60 {
class XML
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual int GetKind();           // slot 26
    virtual void v27();
    virtual bool HasSimpleContent(); // slot 28
};

struct XMLListArray
{
    XML** pData;   // 0x58
    unsigned __int64 Size;  // 0x60
};

class XMLList
{
public:
    void AS3hasSimpleContent(bool& result);
    char pad00[0x58];
    XMLListArray List;
};

// src: PC_PDB_2019 0x142175b60
void XMLList::AS3hasSimpleContent(bool& result)
{
    unsigned __int64 size = List.Size;
    switch (size)
    {
    case 0:
        result = true;
        return;
    case 1:
        result = List.pData[0]->HasSimpleContent();
        return;
    default:
        break;
    }
    result = true;
    for (unsigned __int64 i = 0; i < size; ++i)
    {
        if (List.pData[i]->GetKind() == 1)
        {
            result = false;
            break;
        }
    }
}
}   // namespace f4m_142175b60

// @f4 0x142175c10
namespace f4m_142175c10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142175c30(void*, Object*);

void* FUN_142175c10(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142175c30(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142175c10
