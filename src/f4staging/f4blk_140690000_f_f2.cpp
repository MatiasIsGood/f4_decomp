// src/f4staging/f4blk_140690000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14069f6a0
namespace f4m_14069f6a0 {
class ActorValueInfo
{
public:
    float ClampActorValue(float afValue) const;
private:
    unsigned char unk00[0x16c];
    unsigned int uFlags;
    bool HasFlag(unsigned int bit) const { return ((uFlags >> bit) & 1u) != 0; }
};

template<class T> inline T Smaller(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline T Larger(const T& a, const T& b) { return a < b ? b : a; }
inline float ClampRange(float value, float low, float high)
{
    return Larger(Smaller(value, high), low);
}

// src: PC_PDB_2019 0x14069f6a0
float ActorValueInfo::ClampActorValue(float afValue) const
{
    if (HasFlag(22))
        return ClampRange(afValue, 0.0f, 100.0f);

    if (HasFlag(21))
    {
        const float low = HasFlag(20) ? 1.0f : 0.0f;
        const float value = Smaller(afValue, 10.0f);
        if (low > value)
            return low;
        return value;
    }

    if (HasFlag(20) && afValue < 1.0f)
        return 1.0f;
    return afValue;
}

}   // namespace f4m_14069f6a0
