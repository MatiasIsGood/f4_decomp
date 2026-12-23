// src/f4staging/f4blk_141bd0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bd07f0
namespace f4m_141bd07f0 {
// src: RTTI (.?AVNiBSPNode@@); compared fields from this function
class NiBSPNode {
public:
    virtual ~NiBSPNode();

    uint32_t unk8;
    uint32_t unkC;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5C;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6C;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7C;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8C;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9C;
    uint32_t unkA0;
    uint32_t unkA4;
    uint32_t unkA8;
    uint32_t unkAC;
    uint32_t unkB0;
    uint32_t unkB4;
    uint32_t unkB8;
    uint32_t unkBC;
    uint32_t unkC0;
    uint32_t unkC4;
    uint32_t unkC8;
    uint32_t unkCC;
    uint32_t unkD0;
    uint32_t unkD4;
    uint32_t unkD8;
    uint32_t unkDC;
    uint32_t unkE0;
    uint32_t unkE4;
    uint32_t unkE8;
    uint32_t unkEC;
    uint32_t unkF0;
    uint32_t unkF4;
    uint32_t unkF8;
    uint32_t unkFC;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10C;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13C;
    float value140;  // 140
    float value144;  // 144
    float value148;  // 148
    float value14C;  // 14C
};

bool FUN_141b98770(NiBSPNode* object, NiBSPNode* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBSPNode) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBSPNode* object, NiBSPNode* other)
{
    if (!FUN_141b98770(object, other)) {
        return false;
    }
    if (object->value140 != other->value140 ||
        object->value144 != other->value144 ||
        object->value148 != other->value148 ||
        object->value14C != other->value14C) {
        return false;
    }
    return true;
}
}   // namespace f4m_141bd07f0

// @f4 0x141bd0960
namespace f4m_141bd0960 {
struct Vector{float x,y,z;};struct Plane{Vector normal;float distance;int Classify(const Vector& v)const{float d=normal.x*v.x+normal.y*v.y+normal.z*v.z-distance;int side;if(d<0)side=2;else side=d>0;return side;}};
struct Data{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;Vector second;unsigned field7c;void* p80;void* p88;void* p90;void* p98;Vector first;};struct Input{void* p0;void* p8;void* p10;Data* data;};struct Child{void FUN_141ba4740(Input&);};struct Pair{Child* first;Child* second;};struct Object{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;Pair* children;void* p130;void* p138;void* p140;void* p148;Plane plane;void FUN_141bd0960(Input&);};void Object::FUN_141bd0960(Input& input){Data* data=input.data;int r=plane.Classify(data->first);if(r==0){Vector v;v.x=data->second.x;v.y=data->second.y;v.z=data->second.z;r=plane.Classify(v);}Pair* p=children;Child* a=p->first;Child* b=p->second;if(r==2){if(b)b->FUN_141ba4740(input);if(a)a->FUN_141ba4740(input);}else{if(a)a->FUN_141ba4740(input);if(b)b->FUN_141ba4740(input);}}
}   // namespace f4m_141bd0960

// @f4 0x141bd0d30
namespace f4m_141bd0d30 {
struct NiPlane
{
    NiPoint3 m_kNormal;
    float m_fConstant;

    // NiPlane::WhichSide  // src: PDB 1.10.155
    __int64 FUN_141bd0d30(const NiPoint3* point);
};

__int64 NiPlane::FUN_141bd0d30(const NiPoint3* point)
{
    float side = (point->y * m_kNormal.y + point->x * m_kNormal.x)
               + point->z * m_kNormal.z - m_fConstant;
    if (side < 0.0f)
        return 2;
    return side > 0.0f;
}
}   // namespace f4m_141bd0d30

// @f4 0x141bd0f60
namespace f4m_141bd0f60 {
struct TargetStruct
{
    uint8_t unk00[0x18];
    float field_18;
    float field_1c;
    float field_20;
    float field_24;
};

extern "C" bool FUN_141bd0f60(const TargetStruct* self, const TargetStruct* other)
{
    if (other != nullptr &&
        self->field_18 == other->field_18 &&
        self->field_1c == other->field_1c &&
        self->field_20 == other->field_20 &&
        self->field_24 == other->field_24)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141bd0f60
