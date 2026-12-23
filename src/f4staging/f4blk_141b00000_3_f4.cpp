// src/f4staging/f4blk_141b00000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x141b03d50
namespace f4m_141b03d50 {
struct XAPO_REGISTRATION_PROPERTIES;

class CXAPOBase
{
public:
    CXAPOBase(const XAPO_REGISTRATION_PROPERTIES* pRegistrationProperties);
    virtual ~CXAPOBase();
    virtual void Process();

private:
    char m_Data[0x28];
};

extern XAPO_REGISTRATION_PROPERTIES DAT_143843480;

const float PI = 3.14159274f; // Q14: a named constant keeps pi out of a hoisted register

namespace {

class BSStateVariableFilter_XAPO : public CXAPOBase
{
public:
    BSStateVariableFilter_XAPO() :
        CXAPOBase(&DAT_143843480),
        fFrequency(0.0f),
        fQ(1.0f),
        fGain(0.0f),
        uiFilterType(0)
    {
        memset(fState, 0, sizeof(fState));
        fF = sinf(fFrequency * PI * (1.0f / 48000.0f)) * 2.0f;
    }

    virtual void Process();

    double fState[8]; // Q14: 8-byte elements make the 64-byte clear expand inline
    float fFrequency;
    float fF;
    float fQ;
    float fGain;
    unsigned int uiFilterType;
};

template <class T, int N>
class BSCXAPOCache
{
public:
    BSCXAPOCache();

    T Entries[N];
};

// src: PC_PDB_2019 0x141b03d50
template <>
BSCXAPOCache<BSStateVariableFilter_XAPO, 16>::BSCXAPOCache()
{
}

}
}   // namespace f4m_141b03d50
