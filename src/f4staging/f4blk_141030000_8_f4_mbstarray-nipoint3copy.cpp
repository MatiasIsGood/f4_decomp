// src/f4staging/f4blk_141030000_8_f4_mbstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <float.h>

// @f4 0x1410387a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1410387a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;

extern long DAT_145c08e70;          // NiRefObject::ms_uiObjects
extern volatile int DAT_145a5cfcc;
extern NiPoint3 DAT_145c08da0;
class Vector4 {
public:
    __m128 m_quad;   // 0x0
};
extern Vector4 DAT_143848810;
extern __m128 DAT_143848820;
extern __m128 DAT_143848830;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;   // 0x8
};

class CombatObject : public NiRefObject {
public:
};

namespace CombatMathUtilities {
    class Box {
    public:
        Box()
        {
            cUnk02 = static_cast<char>(DAT_145a5cfcc);
            usUnk00 = 0;
            cUnk03 = 0;
            const Vector4 kTemp = DAT_143848810;
            kRow0 = kTemp.m_quad;
            kRow1 = DAT_143848820;
            kRow2 = DAT_143848830;
            kCenter = DAT_145c08da0;
            kExtents = DAT_145c08da0;
        }

        unsigned short usUnk00;   // 0x0
        char cUnk02;              // 0x2
        char cUnk03;              // 0x3
        __m128 kRow0;             // 0x10
        __m128 kRow1;             // 0x20
        __m128 kRow2;             // 0x30
        NiPoint3 kCenter;         // 0x40
        NiPoint3 kExtents;        // 0x4c
    };
}

class CombatCluster : public CombatObject {
public:
    CombatCluster();
    virtual ~CombatCluster();

    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MemberArray;   // 0x10
    CombatMathUtilities::Box Box;   // 0x30
    float fHeading;                 // 0x90
};

// src: PC_PDB_2019 0x1410387a0
CombatCluster::CombatCluster()
{
    fHeading = FLT_MAX;
}
}   // namespace f4m_1410387a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
