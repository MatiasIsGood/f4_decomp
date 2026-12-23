// src/f4staging/f4blk_140480000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404830a0
namespace f4m_1404830a0 {
// addr: 0x1404830a0

// A reference-counted header: vtable at +0x00, count at +0x08.
// src: reasoned name
class RefCounted_1404830a0
{
public:
    virtual void Slot0() throw();        // 0x00
    virtual void DeleteThis() throw();   // 0x08

    uint32_t m_uiRefCount;       // 0x08
};

// The object the lookup returns: reference header at +0x20, flags at +0x134,
// another pointer at +0x300.  src: reasoned name
struct LookupObject_1404830a0
{
    uint8_t pad000[0x20];
    RefCounted_1404830a0 m_kRef;      // +0x20
    uint8_t pad030[0x104];
    uint32_t field134;      // +0x134
    uint8_t pad138[0x1c8];
    void* field300;         // +0x300
};

// The holder whose byte at +0x08 accumulates the result.  src: reasoned name
struct Holder_1404830a0
{
    void* field00;          // +0x00
    bool  field08;          // +0x08
};

// src: reasoned name
extern "C" void* FUN_14047bd90(void* handle, uint32_t* outId, uint32_t a3, bool a4) throw();
extern "C" void FUN_140023870(void* handle, void** outObject) throw();
extern "C" bool FUN_140e38a80(void* object) throw();

struct Ptr1404830a0
{
    LookupObject_1404830a0* p;
    ~Ptr1404830a0() throw()
    {
        if (p)
        {
            RefCounted_1404830a0* ref = &p->m_kRef;
            if (((_InterlockedExchangeAdd((long*)&ref->m_uiRefCount, -1) - 1) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
};

// src: reasoned name
int32_t FUN_1404830a0(Holder_1404830a0* self, uint32_t a2) throw()
{
    uint32_t id;
    void* handle = FUN_14047bd90(self->field00, &id, a2, true);
    void* found = NULL;
    FUN_140023870(handle, &found);
    Ptr1404830a0 ptr;
    ptr.p = (LookupObject_1404830a0*)found;
    if (ptr.p)
    {
        LookupObject_1404830a0* object = ptr.p;
        bool matched = object->field300 != NULL
                    && !FUN_140e38a80(object->field300)
                    && (object->field134 & 0xc0000) == 0x80000;
        self->field08 &= matched;
        return 1;
    }
    self->field08 = false;
    return 0;
}
}   // namespace f4m_1404830a0

// @f4 0x140483290
namespace f4m_140483290 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
};

struct Object2
{
    uint8_t pad0[0xb8];
    Object3* mb8;
};

struct Object3
{
    uint8_t pad0[0x44];
    uint8_t m44;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern void* DAT_145ac64f0;
void FUN_140023740(void*, void*);
void FUN_14047bd90(void*, void*, int, unsigned char);
void FUN_140d5fcf0(void*, void*, unsigned char, int);

int FUN_140483290(Object* apArg1, int apArg2)
{
    int huser;
    Object2* spuser;
    int tmp;
    FUN_14047bd90(apArg1->m0, &huser, apArg2, 1);
    spuser = 0;
    FUN_140023740(&huser, &spuser);
    if (spuser != 0)
    {
        Object4* value6 = (Object4*)spuser;
        if (spuser->mb8 != 0)
        {
            uint8_t value5 = spuser->mb8->m44;
            if (((uint8_t)(value5 - 4) & 0xfb) == 0)
            {
                tmp = huser;
                FUN_140d5fcf0(DAT_145ac64f0, &tmp, 1, 0);
            }
        }
        Object5* sub = (Object5*)&value6->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return 1;
}
}   // namespace f4m_140483290

// @f4 0x140483340
namespace f4m_140483340 {
struct Arg2;
struct Object;
struct Type2_0;

struct Arg2
{
	Type2_0* p0;
};

struct Object
{
	unsigned __int64 u0;
};

struct Member8_Type2_0
{
	char data[0x8];
};

struct Type2_0
{
	char pad00[0x8];
	Member8_Type2_0 k8;
	unsigned int u10;
};

void FUN_14016ca60(unsigned __int64, unsigned __int64, void*, unsigned int);

unsigned int FUN_140483340(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	FUN_14016ca60(apThis->u0, auiArg1, &apArg2->p0->k8, apArg2->p0->u10);
	return 1;
}
}   // namespace f4m_140483340

// @f4 0x1404834a0
namespace f4m_1404834a0 {
class NiNode;
class BSGeometry;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;                    // 0x08
    unsigned short m_usMaxSize;    // 0x10
    unsigned short m_usSize;       // 0x12
    unsigned short m_usESize;      // 0x14
    unsigned short m_usGrowBy;     // 0x16

    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T& operator[](unsigned int uiIndex) const { return m_pBase[uiIndex]; }
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiAVObject : public NiObject
{
public:
    char pad_008[0x118];
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class NiProperty
{
public:
    char pad_000[0x30];
};

class BSShaderProperty : public NiProperty
{
public:
    unsigned __int64 m_uiFlags;    // 0x30
};

class BSGeometry : public NiAVObject
{
public:
    char pad_120[0x10];
    NiPointer<NiProperty> spEffectState;     // 0x130
    NiPointer<BSShaderProperty> spShaderProperty;   // 0x138
};

// src: PC_PDB_2019 0x1404834a0
bool FindEmittanceProperty(NiAVObject* apObj)
{
    bool bResult = false;
    if (apObj)
    {
        BSGeometry* pGeometry = apObj->IsGeometry();
        if (pGeometry)
        {
            BSShaderProperty* pShader = pGeometry->spShaderProperty.m_pObject;
            if (pShader && (pShader->m_uiFlags & 0x20000000) > 0)
                bResult = true;
        }
        else if (NiNode* pNode = apObj->IsNode())
        {
            unsigned int uiCount = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                if (FindEmittanceProperty(pNode->m_kChildren[i]))
                {
                    bResult = true;
                    break;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1404834a0

// @f4 0x140483570
namespace f4m_140483570 {
class NiAVObject;

enum COL_LAYER
{
    L_UNIDENTIFIED = 0
};

class CFilter
{
public:
    uint32_t GetSystemGroup() const { return filter >> 16; }

private:
    uint32_t filter;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

namespace bhkUtilFunctions
{
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
void SetLayerAndGroup(NiAVObject* object, COL_LAYER layer, uint32_t group);
}

struct MotionTypeFunctor
{
};

void FUN_1404859b0(NiAVObject* object, const MotionTypeFunctor& functor);

namespace TESObjectREFR_ExtraDataNS
{
void AttachToParentPhysics(NiAVObject* parent, NiAVObject* child);
}

// src: PC_PDB_2019 0x140483570
void TESObjectREFR_ExtraDataNS::AttachToParentPhysics(NiAVObject* parent, NiAVObject* child)
{
    if (bhkUtilFunctions::FindFirstCollisionObject(child)) {
        FUN_1404859b0(child, MotionTypeFunctor());
        bhkNPCollisionObject* parentCollision = bhkUtilFunctions::FindFirstCollisionObject(parent);
        if (parentCollision) {
            bhkUtilFunctions::SetLayerAndGroup(child, L_UNIDENTIFIED, parentCollision->GetCollisionFilterInfo().GetSystemGroup());
        }
    }
}
}   // namespace f4m_140483570

// @f4 0x1404835e0
namespace f4m_1404835e0 {
void FUN_141d7ebe0(void*, uint32_t);
uint8_t FUN_141d80a50(void*);

int FUN_1404835e0(void*, void* object)
{
    if (FUN_141d80a50(object) == 0) {
        FUN_141d7ebe0(object, 2);
    }
    return 0;
}
}   // namespace f4m_1404835e0

// @f4 0x140483610
namespace f4m_140483610 {
void FUN_141d7ebe0(void*, uint32_t);
uint8_t FUN_141d80a50(void*);

int FUN_140483610(void* object)
{
    if (FUN_141d80a50(object) == 0) {
        FUN_141d7ebe0(object, 2);
    }
    return 0;
}
}   // namespace f4m_140483610
