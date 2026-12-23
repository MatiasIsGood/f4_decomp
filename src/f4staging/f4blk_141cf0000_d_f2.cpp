// src/f4staging/f4blk_141cf0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x141cfd260
namespace f4m_141cfd260 {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSMultiBoundCapsule@@); compared fields from this function
class BSMultiBoundCapsule {
public:
    virtual ~BSMultiBoundCapsule();

    uint32_t unk8;
    uint32_t unkC;
    uint32_t unk10;
    uint32_t unk14;
    NiPoint3 pointA;  // 18
    NiPoint3 pointB;  // 24
    float radius;  // 30
};

bool FUN_141cc2c00(BSMultiBoundCapsule* bound, BSMultiBoundCapsule* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSMultiBoundCapsule) and RTTI. Equal when the base part is
// equal and the bound's geometry matches.
bool IsEqual(BSMultiBoundCapsule* bound, BSMultiBoundCapsule* other)
{
    bool equal = FUN_141cc2c00(bound, other);
    if (equal) {
        equal = SamePoint(bound->pointA, other->pointA);
        equal &= SamePoint(bound->pointB, other->pointB);
        equal &= bound->radius == other->radius;
    }
    return equal;
}
}   // namespace f4m_141cfd260

// @f4 0x141cfd730
namespace f4m_141cfd730 {
// src: PC_PDB_2019 0x141cfd730
// Strip-update particle modifier equality: the base modifier comparison must
// pass, then the update delta times must be equal.

class NiObject : public NiRefObject
{
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    char pad10[0x20];            // 0x10 .. 0x30
};

class BSPSysStripUpdateModifier : public NiPSysModifier
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    float fUpdateDeltaTime;      // 0x30
};

bool BSPSysStripUpdateModifier::IsEqual(NiObject* pkObject)
{
    BSPSysStripUpdateModifier* pkOther = static_cast<BSPSysStripUpdateModifier*>(pkObject);
    return NiPSysModifier::IsEqual(pkObject) && pkOther->fUpdateDeltaTime == fUpdateDeltaTime;
}
}   // namespace f4m_141cfd730

// @f4 0x141cfddb0
namespace f4m_141cfddb0 {
// src: RTTI (.?AVBSPSysSubTexModifier@@); fields from this function, names from the modding community (nif format)
class BSPSysSubTexModifier {
public:
    virtual ~BSPSysSubTexModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float startFrame;  // 30
    float startFrameFudge;  // 34
    float endFrame;  // 38
    float loopStartFrame;  // 3C
    float loopStartFrameFudge;  // 40
    float frameCount;  // 44
    float frameCountFudge;  // 48
};

bool FUN_141c64ff0(BSPSysSubTexModifier* modifier, BSPSysSubTexModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysSubTexModifier) and RTTI. Equal when the
// modifier base is equal and all sub-texture frame settings match.
bool IsEqual(BSPSysSubTexModifier* modifier, BSPSysSubTexModifier* other)
{
    if (!FUN_141c64ff0(modifier, other)) {
        return false;
    }
    if (other->startFrame != modifier->startFrame ||
        other->startFrameFudge != modifier->startFrameFudge ||
        other->endFrame != modifier->endFrame ||
        other->loopStartFrame != modifier->loopStartFrame ||
        other->loopStartFrameFudge != modifier->loopStartFrameFudge ||
        other->frameCount != modifier->frameCount ||
        other->frameCountFudge != modifier->frameCountFudge) {
        return false;
    }
    return true;
}
}   // namespace f4m_141cfddb0

// @f4 0x141cfdfa0
namespace f4m_141cfdfa0 {
struct Elem141cf {
    char pad0[0xc];
    float m0c;
    float m10;
    char pad14[8];
    short m1c;
    unsigned short m1e;
};
float FUN_141b12e50(float, float);

unsigned char FUN_141cfdfa0(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1004;
    int v1012;
    __int64 v1013;
    Elem141cf* v1014;
    unsigned int v1015;
    float v1016;
    float v1017;
    float v1025;
    float v1031;
    int v1032;
    unsigned int v1033;
    float v1034;
    float v1035;
    float v1039;
    float v1040;
    float v1048;
    float v1054;
    unsigned int v1055;
    float v1058;
    float v1059;
    float v1067;
    float v1073;
    unsigned char v1074;
    unsigned char v1079;
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 112));
    v1010 = (__int64)((__int64)(a2));
    v1011 = (__int64)((__int64)(a0));
    if (v1009 != (__int64)0) {
        v1004 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a2)) + 20));
        if ((unsigned int)(v1004) != (unsigned int)0) {
            v1012 = (unsigned int)((unsigned int)0);
            v1013 = (unsigned int)((unsigned int)(v1004));
            do {
                v1014 = *(Elem141cf**)((char*)(v1010) + 144);
                v1015 = (unsigned int)(v1014[v1012].m1c);
                if (v1015 == (unsigned int)(-1)) {
                    v1016 = (float)(*(float*)((char*)(v1011) + 72));
                    v1017 = (float)((float)0);
                    v1025 = (float)FUN_141b12e50((float)(v1017), (float)(v1016));
                    v1031 = (float)(v1025 + (float)*(float*)((char*)(v1011) + 68));
                    v1032 = (int)(v1031);
                    v1014[v1012].m1e = (unsigned short)((unsigned short)(v1032));
                }
                v1033 = (unsigned int)(v1014[v1012].m1e);
                v1034 = (float)(v1014[v1012].m0c);
                v1035 = (float)(v1034 / (float)v1014[v1012].m10);
                v1004 = (__int64)((float)(int)v1033 * v1035);
                if ((int)((unsigned int)(v1004)) > (int)(v1015)) {
                    v1014[v1012].m1c = (unsigned short)((unsigned short)(v1004));
                    if (v1015 == (unsigned int)(-1)) {
                        v1039 = (float)(*(float*)((char*)(v1011) + 52));
                        v1040 = (float)((float)0);
                        v1048 = (float)FUN_141b12e50((float)(v1040), (float)(v1039));
                        v1054 = (float)(v1048 + (float)*(float*)((char*)(v1011) + 48));
                        v1004 = (__int64)(v1054);
                        *(unsigned char*)((char*)(v1009)) = (unsigned char)((unsigned char)(v1004));
                        goto L141cfe08e;
                    }
                    v1055 = (unsigned int)(*(unsigned char*)((char*)(v1009)));
                    v1004 = (unsigned int)(v1055 + (unsigned int)1);
                    if (!((float)(int)v1004 <= (float)*(float*)((char*)(v1011) + 56))) {
                        v1058 = (float)(*(float*)((char*)(v1011) + 64));
                        v1059 = (float)((float)0);
                        v1067 = (float)FUN_141b12e50((float)(v1059), (float)(v1058));
                        v1073 = (float)(v1067 + (float)*(float*)((char*)(v1011) + 60));
                        v1004 = (__int64)(v1073);
                        *(unsigned char*)((char*)(v1009)) = (unsigned char)((unsigned char)(v1004));
                        goto L141cfe08e;
                    }
                    v1074 = (unsigned char)((unsigned char)(v1055) + (unsigned char)1);
                    *(unsigned char*)((char*)(v1009)) = (unsigned char)(v1074);
                }
                L141cfe08e:;
                v1012 = (int)(v1012 + 1);
                v1009 = (__int64)(v1009 + (__int64)1);
                v1013 = (__int64)(v1013 - (__int64)1);
            } while (v1013 != (__int64)0);
        }
    }
    v1079 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1079);
}

}   // namespace f4m_141cfdfa0
