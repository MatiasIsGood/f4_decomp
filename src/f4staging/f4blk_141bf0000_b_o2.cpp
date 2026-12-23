// src/f4staging/f4blk_141bf0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141bfb430
namespace f4m_141bfb430 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt) { return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z); }

    float x;
    float y;
    float z;
};

class NiBox
{
public:
    void GetPoint(NiPoint3& result, float fP0, float fP1, float fP2) const;

    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// The point at box coordinates (fP0, fP1, fP2) along the box axes from its center.
// src: PC_PDB_2019 0x141bfb430
void NiBox::GetPoint(NiPoint3& result, float fP0, float fP1, float fP2) const
{
    result = m_kCenter;
    result += fP0 * m_akAxis[0];
    result += fP1 * m_akAxis[1];
    result += fP2 * m_akAxis[2];
}
}   // namespace f4m_141bfb430

// @f4 0x141bfb570
namespace f4m_141bfb570 {
unsigned char FUN_141bfb4f0();

bool FUN_141bfb570()
{
    unsigned char result = FUN_141bfb4f0();
    return result == 0;
}
}   // namespace f4m_141bfb570

// @f4 0x141bfbb10
namespace f4m_141bfbb10 {
extern "C" void FUN_141b8f960(void* self, void* src);

struct Target_141bfbb10 {
    uint8_t unk00[0x30];
    uint64_t unk30;
};

struct Sub_141bfbb10 {
    void** vtable;
    uint64_t unk08;
};

extern "C" void FUN_141bfbb10(Target_141bfbb10* self, void* src)
{
    FUN_141b8f960(self, src);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xc;
    for (int i = 0; i < 3; ++i) {
        FUN_141b8f960(p, src);
        p += 0xc;
    }
    Sub_141bfbb10* sub = *reinterpret_cast<Sub_141bfbb10**>(reinterpret_cast<uint8_t*>(src) + 0x398);
    uint64_t result = reinterpret_cast<uint64_t (*)(Sub_141bfbb10*, void*, uint32_t)>(sub->vtable[5])(sub, reinterpret_cast<uint8_t*>(self) + 0x30, 0xc);
    sub->unk08 += result;
}
}   // namespace f4m_141bfbb10

// @f4 0x141bfbb90
namespace f4m_141bfbb90 {
// src: FNV NiBox vector stream traversal; target write direction and underlying stream offset0x3a0.
struct Stream;struct Point{float x,y,z;void FUN_141b8f9f0(Stream*);};
struct BinaryStream{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual unsigned __int64 Write(const void*,unsigned __int64);unsigned __int64 position;void BinaryWrite(const void* data,unsigned __int64 count){position+=Write(data,count);}};
struct Stream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;void* field398;BinaryStream* input;};
struct Box{Point first;Point axes[3];Point extra;void FUN_141bfbb90(Stream*);};
void Box::FUN_141bfbb90(Stream* stream){first.FUN_141b8f9f0(stream);Point* point=axes;unsigned __int64 remaining=3;do{point->FUN_141b8f9f0(stream);++point;--remaining;}while(remaining);stream->input->BinaryWrite(&extra,12);}
}   // namespace f4m_141bfbb90

// @f4 0x141bfbc10
namespace f4m_141bfbc10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
};

extern unsigned char DAT_142e1c1b8[];

Object* FUN_141bfbc10(Object* apArg1, float apArg2, float apArg3, float apArg4, int apArg5)
{
    apArg1->m0 = DAT_142e1c1b8;
    (&apArg1->m24)[0] = 0x7f7fffff;
    apArg1->m28 = 0x7f7fffff;
    apArg1->m2c = 0x7f7fffff;
    apArg1->m30 = 0x7f7fffff;
    apArg1->m34 = 0x7f7fffff;
    apArg1->m38 = 0x7f7fffff;
    (&apArg1->m18)[0] = apArg5;
    apArg1->m10 = 1.0f / apArg3;
    apArg1->m8 = apArg2;
    apArg1->mc = apArg3;
    apArg1->m1c = 0;
    apArg1->m20 = 0x7f7fffff;
    apArg1->m14 = apArg4;
    return apArg1;
}
}   // namespace f4m_141bfbc10

// @f4 0x141bfbc90
namespace f4m_141bfbc90 {
// The destructor of NiIntersector: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class NiIntersector {
public:
    virtual ~NiIntersector();
};

NiIntersector::~NiIntersector()
{
}
}   // namespace f4m_141bfbc90

// @f4 0x141bfbcb0
namespace f4m_141bfbcb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void FUN_141bfbcb0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_141bfbcb0

// @f4 0x141bfbf10
namespace f4m_141bfbf10 {
struct Object_141bfbf10
{
    uint8_t unk00[0x1C];
    uint32_t value; // 0x1C
};

// Returns the 32-bit field at offset 0x1C.
uint32_t FUN_141bfbf10(const Object_141bfbf10* object)
{
    return object->value;
}
}   // namespace f4m_141bfbf10

// @f4 0x141bfbf20
namespace f4m_141bfbf20 {
struct Self141bfbf20 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float FUN_141bfbf20(Self141bfbf20* self)
{
    return self->value;
}
}   // namespace f4m_141bfbf20

// @f4 0x141bfbf30
namespace f4m_141bfbf30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void* FUN_141bfbf30(UnkObject* self) {
    return &self->unk24;
}
}   // namespace f4m_141bfbf30

// @f4 0x141bfbf40
namespace f4m_141bfbf40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_141bfbf40(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_141bfbf40

// @f4 0x141bfbf50
namespace f4m_141bfbf50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiIntersector@@)
class NiIntersector {
public:
    virtual ~NiIntersector() {}
};

// src: RTTI (slot 0 of NiIntersector's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiIntersector* object, unsigned int flags)
{
    object->NiIntersector::~NiIntersector();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bfbf50

// @f4 0x141bfbfa0
namespace f4m_141bfbfa0 {
// src: PC_PDB_2019 0x141bfbfa0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiStream;
class NiTransform;

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// src: PDB 1.10.155 (members)
class NiSphere
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PDB 1.10.155 (virtual slots 0 to 9 and their names)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual ~NiBoundingVolume();
    virtual int Type() const;
    virtual unsigned WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&) = 0;
    virtual NiBoundingVolume* Create() const = 0;
    virtual NiBoundingVolume* Clone() const = 0;
    virtual void Copy(const NiBoundingVolume&) = 0;
    virtual bool operator==(const NiBoundingVolume&) const = 0;
};

// src: PDB 1.10.155 (base, member)
class NiBoxBV : public NiBoundingVolume
{
private:
    NiBox m_kBox;
};

// src: PDB 1.10.155 (base, member, GetRadius)
class NiSphereBV : public NiBoundingVolume
{
public:
    float GetRadius() const { return m_kSphere.m_fRadius; }

private:
    NiSphere m_kSphere;
};

// src: PDB 1.10.155 (constructor and its parameters, members, virtual slots 0 to 4 and their names)
class NiIntersector
{
public:
    enum IntersectionType
    {
        IT_INVALID = 0,
        IT_EMPTY = 1,
        IT_CONTACT = 2,
        IT_OVERLAP = 3
    };

    NiIntersector(float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3&, const NiPoint3&);
    virtual void Find(const NiPoint3&, const NiPoint3&);
    virtual float Pseudodistance(const NiPoint3&, const NiPoint3&, float) const = 0;
    virtual void ComputeContactInformation(const NiPoint3&, const NiPoint3&) = 0;

protected:
    float m_fMaxTime;
    float m_fDerivativeTimeStep;
    float m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    IntersectionType m_eIntersectionType;
    float m_fContactTime;
    NiPoint3 m_kContactPoint;
    NiPoint3 m_kContactNormal;
};

// src: PDB 1.10.155 (base, members, the constructor and its parameters, Pseudodistance, ComputeContactInformation)
class NiBoxSphereIntersector : public NiIntersector
{
public:
    NiBoxSphereIntersector(const NiBoxBV& kBox, const NiSphereBV& kSphere, float fMaxTime, float fDerivativeTimeStep,
                           float fPseudodistanceThreshold, int iMaxIterations);

    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiBoxBV& m_kBox;
    const NiSphereBV& m_kSphere;
    float m_fInvRadiusSqr;
    mutable float m_afParameter[3];
};

// An intersector of the box and the sphere: the sphere's inverse squared radius kept for the pseudodistance, and no
// closest point found yet.
NiBoxSphereIntersector::NiBoxSphereIntersector(const NiBoxBV& kBox, const NiSphereBV& kSphere, float fMaxTime,
                                               float fDerivativeTimeStep, float fPseudodistanceThreshold,
                                               int iMaxIterations)
    : NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, iMaxIterations),
      m_kBox(kBox),
      m_kSphere(kSphere)
{
    m_fInvRadiusSqr = 1.0f / (kSphere.GetRadius() * kSphere.GetRadius());

    for (int i = 0; i < 3; i++)
    {
        m_afParameter[i] = FLT_MAX;
    }
}
}   // namespace f4m_141bfbfa0
