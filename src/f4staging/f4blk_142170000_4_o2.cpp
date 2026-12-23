// src/f4staging/f4blk_142170000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421740c0
namespace f4m_1421740c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1421740e0(void*, Object*);

void* FUN_1421740c0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1421740e0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1421740c0

// @f4 0x142174fe0
namespace f4m_142174fe0 {
// src: PC_PDB_2019 0x142174fe0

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

    void AS3getDate(double& result);
};

void Date::AS3getDate(double& result)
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

    const double localTime = static_cast<double>(GetLocalTZA()) + TimeValue;
    result = static_cast<double>(DateFromTime(localTime));
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142174fe0
