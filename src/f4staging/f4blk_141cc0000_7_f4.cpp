// src/f4staging/f4blk_141cc0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141cc7270
namespace f4m_141cc7270 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Clone;struct Vector {float x,y,z;};
struct __declspec(novtable) Base_FUN_141cc2c50 {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void SetCenter(const Vector*);void* field8;void* field10;Base_FUN_141cc2c50();};
// src: RTTI BSMultiBoundSphere in original vtable installation.
struct BSMultiBoundSphere:Base_FUN_141cc2c50 {Vector center;unsigned radius;BSMultiBoundSphere(){};void FUN_141cc2c20(BSMultiBoundSphere*,Clone*);BSMultiBoundSphere* FUN_141cc7270(Clone*);};
BSMultiBoundSphere* BSMultiBoundSphere::FUN_141cc7270(Clone* clone){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);void* storage=DAT_1438cc980.Allocate(sizeof(BSMultiBoundSphere),0,false);BSMultiBoundSphere* result=storage?new(storage)BSMultiBoundSphere:0;FUN_141cc2c20(result,clone);result->SetCenter(&center);result->radius=radius;return result;}
}   // namespace f4m_141cc7270

// @f4 0x141cc7bd0
namespace f4m_141cc7bd0 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
};

class NiPlane
{
public:
    NiPlane();
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class __declspec(align(16)) NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), uiUnknown64(0x3f) {}
    NiPlane m_akPlanes[6]; // One plane per frustum face.
    unsigned int m_uiActivePlanes; // Name inferred from DisablePlane.
    unsigned int uiUnknown64; // meaning unknown
};

class NiObject : public NiRefObject {};

class NiMatrix3
{
public:
    NiPoint3A rows[3]; // Aligned rotation axes.
};

class BSOcclusionShape : public NiObject
{
public:
    BSOcclusionShape();
    NiPoint3A position; // Name inferred from the shape constructors.
    NiMatrix3 rotation; // Name inferred from SetRotation.
    unsigned int uiUnknown50; // meaning unknown
    bool bUnknown54; // meaning unknown
};

class BSMultiBoundShape;

class BSOcclusionBox : public BSOcclusionShape
{
public:
    BSOcclusionBox();
    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape* pMBShape;
    bool bDisabledPlanes[12];
    int iSecondaryFacePlanes[6]; // One secondary plane index per face.
    unsigned int uiHullIndex[8]; // One index per possible hull vertex.
    unsigned int uiHullLength;
};

// src: PC_PDB_2019 0x141cc7bd0
BSOcclusionBox::BSOcclusionBox()
    : kHalfExtents(50.0f, 50.0f, 50.0f), pMBShape(0), uiHullLength(0)
{
    for (unsigned int i = 0; i < 6; ++i)
        iSecondaryFacePlanes[i] = -1;
}
}   // namespace f4m_141cc7bd0

// @f4 0x141cc7ca0
namespace f4m_141cc7ca0 {
class NiMatrix3 { public: float m[12]; };
class NiPoint3A { public: NiPoint3A() {} NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {} float x, y, z, w; };
class NiPlane { public: NiPlane(); float v[4]; };
class BSMultiBoundShape;

class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiOriginalActivePlanes(0x3f) {}
    NiPlane m_akPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiOriginalActivePlanes;
    unsigned int pad[2];
};

class BSOcclusionShape
{
public:
    BSOcclusionShape(const NiPoint3& arCenter, const NiMatrix3& arRotation);
    virtual ~BSOcclusionShape();
    char pad[0x58];
};

class BSOcclusionBox : public BSOcclusionShape
{
public:
    BSOcclusionBox(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arRotation);
    virtual ~BSOcclusionBox();

    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape* pMBShape;
    bool bDisabledPlanes[12];
    int iSecondaryFacePlanes[6];
    unsigned int uiHullIndex[8];
    unsigned int uiHullLength;
};

// src: PC_PDB_2019 0x141cc7ca0
BSOcclusionBox::BSOcclusionBox(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arRotation)
    : BSOcclusionShape(arCenter, arRotation), kHalfExtents(arHalfExtents)
{
    pMBShape = 0;
    uiHullLength = 0;
    for (int i = 0; i < 6; ++i)
        iSecondaryFacePlanes[i] = -1;
}
}   // namespace f4m_141cc7ca0
