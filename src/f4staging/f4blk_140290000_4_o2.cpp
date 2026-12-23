// src/f4staging/f4blk_140290000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x140294430
namespace f4m_140294430 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a440;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140294430(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a440;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140294430

// @f4 0x1402945a0
namespace f4m_1402945a0 {
// src: PC_PDB_2019 0x1402945a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_1402945a0(uint8_t*, uint8_t*, int32_t);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_142936d44(uint8_t*, uint64_t, int64_t);

struct Slot52 {
    uint8_t b[52];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

void FUN_1402945a0(uint8_t* self, uint8_t* a1, int32_t a2)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint32_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint32_t t3;
    int32_t t4;
    uint64_t t5;
    if (((uint64_t)a1 != (uint64_t)0)) {
        if ((*(uint32_t*)(a1 + 0x8) == *(uint32_t*)(a1 + 0xc))) {
            *(uint32_t*)(a1 + 0x10) = (*(uint32_t*)(a1 + 0x10) + 1);
            t0 = *(uint32_t*)(a1 + 0x10);
            t1 = *(uint64_t*)(a1);
            *(uint32_t*)(a1 + 0x8) = ((t0 + 1) << (uint8_t)0x8);
            r2 = (uint8_t*)new Slot52[((t0 + 1) << (uint8_t)0x8)];
            t3 = *(uint32_t*)(a1 + 0xc);
            *(uint64_t*)(a1) = (uint64_t)r2;
            FUN_142936d44(r2, t1, ((int64_t)t3 * (int64_t)0x34));
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t1, false);
        }
        t4 = *(int32_t*)(a1 + 0xc);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x4) = (uint16_t)a2;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1))) = *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x14);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x8) = *(uint32_t*)(self + 0x10);
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0xc) = (uint8_t)*(uint8_t*)(self + 0x14);
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0xd) = (uint8_t)*(uint8_t*)(self + 0x15);
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0xe) = (uint8_t)*(uint8_t*)(self + 0x16);
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0xf) = (uint8_t)*(uint8_t*)(self + 0x17);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x10) = (uint16_t)*(uint16_t*)(self + 0x18);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x12) = (uint16_t)*(uint16_t*)(self + 0x1a);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x14) = *(uint32_t*)(self + 0x1c);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x18) = *(uint32_t*)(self + 0x20);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x1c) = *(uint32_t*)(self + 0x24);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x20) = *(uint32_t*)(self + 0x28);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x24) = *(uint32_t*)(self + 0x2c);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x30) = *(uint32_t*)(self + 0x38);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x28) = (uint16_t)*(uint16_t*)(self + 0x30);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x2a) = (uint16_t)*(uint16_t*)(self + 0x32);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x2c) = (uint16_t)*(uint16_t*)(self + 0x34);
        *(uint32_t*)(a1 + 0xc) = (*(uint32_t*)(a1 + 0xc) + 1);
        t5 = *(uint64_t*)(self + 0x40);
        if ((t5 != (uint64_t)0)) {
            if (((t5 + (uint64_t)8) != (uint64_t)0)) {
                v0 = (t5 + (uint64_t)8);
                do {
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0) != (uint64_t)0)) {
                        FUN_1402945a0((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v0), a1, (int32_t)t4);
                    }
                    v0 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x8);
                } while ((v0 != (uint64_t)0));
                v1 = v0;
            } else {
                v1 = (t5 + (uint64_t)8);
            }
            v2 = v1;
        } else {
            v2 = (uint64_t)0;
        }
    }
}
}   // namespace f4m_1402945a0

// @f4 0x140294c00
namespace f4m_140294c00 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
	unsigned short u18;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned short u30;
	unsigned short u32;
	unsigned short u34;
	char pad36[0x2];
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
	unsigned short u18;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned short u30;
	unsigned short u32;
	unsigned short u34;
	char pad36[0x2];
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

extern void* DAT_142c6a470[];
unsigned __int64 FUN_140295fc0(unsigned __int64, unsigned int);

Object* FUN_140294c00(Object* apThis, Arg1* apArg1)
{
	apThis->pVtable = DAT_142c6a470;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned char)apArg1->u14;
	apThis->u15 = (unsigned char)apArg1->u15;
	apThis->u16 = (unsigned char)apArg1->u16;
	apThis->u18 = (unsigned short)apArg1->u18;
	apThis->u1a = (unsigned short)apArg1->u1a;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u17 = (unsigned char)apArg1->u17;
	apThis->u38 = apArg1->u38;
	apThis->u30 = (unsigned short)apArg1->u30;
	apThis->u32 = (unsigned short)apArg1->u32;
	apThis->u34 = (unsigned short)apArg1->u34;
	unsigned short v0 = apArg1->u34;
	unsigned __int64 r0 = FUN_140295fc0(apArg1->u40, 0);
	apThis->u40 = r0;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace f4m_140294c00

// @f4 0x140294cc0
namespace f4m_140294cc0 {
extern "C" void* DAT_142c6a470;
extern "C" void* DAT_142c6a3b0;

struct TESRegionObject_140294cc0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" void FUN_140294cc0(TESRegionObject_140294cc0* self)
{
    self->vtable = &DAT_142c6a470;
    void* p = self->unk40;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
    }
    self->vtable = &DAT_142c6a3b0;
}
}   // namespace f4m_140294cc0

// @f4 0x140294d40
namespace f4m_140294d40 {
uint64_t FUN_140295140();

uint8_t FUN_140294d40(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) > 0x64)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x14);
        if (!(static_cast<uint8_t>(arg2) == value1)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x14) = static_cast<uint8_t>(arg2);
            FUN_140295140();
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140294d40

// @f4 0x140294d70
namespace f4m_140294d70 {
// src: PC_PDB_2019 0x140294d70
// Shared/Regions/TESRegionObject.cpp

class TESForm;
class TESRegionObject;
class TESRegionObjectList;

class TESRegionObjectBase
{
public:
    virtual ~TESRegionObjectBase();
};

class TESRegionObjectList
{
public:
    virtual ~TESRegionObjectList();

    BSSimpleList<TESRegionObject*> m_list; // 0x08
    bool m_bCopyObjects;                   // 0x18
    uint32_t m_uiUnk1C;                    // 0x1C
};

class TESRegionObject : public TESRegionObjectBase
{
public:
    struct REGION_OBJECT_DATA
    {
        uint32_t unk10;     // 0x10
        uint8_t unk14;      // 0x14
        uint8_t ucMinSlope; // 0x15
        uint8_t ucMaxSlope; // 0x16
        uint8_t unk17;      // 0x17
        uint32_t unk18;     // 0x18
        uint32_t unk1C;     // 0x1C
        uint64_t unk20;     // 0x20
        uint64_t unk28;     // 0x28
        uint64_t unk30;     // 0x30
        uint64_t unk38;     // 0x38
    };

    bool SetMinSlopeDegrees(unsigned char acMinSlopeDegrees);
    void ConstrainData();

    TESForm* pForm;                  // 0x08
    REGION_OBJECT_DATA Data;         // 0x10
    TESRegionObjectList* pChildren;  // 0x40
    TESRegionObject* pParent;        // 0x48
};

bool TESRegionObject::SetMinSlopeDegrees(unsigned char acMinSlopeDegrees)
{
    TESRegionObject* pParentObject = pParent;

    if (pParentObject)
        acMinSlopeDegrees = pParentObject->Data.ucMinSlope > acMinSlopeDegrees
                                ? pParentObject->Data.ucMinSlope
                                : acMinSlopeDegrees;

    if (acMinSlopeDegrees > 90 ||
        acMinSlopeDegrees > Data.ucMaxSlope ||
        acMinSlopeDegrees == Data.ucMinSlope)
    {
        return false;
    }

    Data.ucMinSlope = acMinSlopeDegrees;

    TESRegionObjectList* pList = pChildren;
    BSSimpleList<TESRegionObject*>* pNode = pList ? &pList->m_list : 0;

    if (pParentObject)
    {
        if (Data.ucMinSlope < pParentObject->Data.ucMinSlope)
            Data.ucMinSlope = pParentObject->Data.ucMinSlope;
        if (Data.ucMaxSlope > pParentObject->Data.ucMaxSlope)
            Data.ucMaxSlope = pParentObject->Data.ucMaxSlope;
    }

    for (; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        pNode->m_item->ConstrainData();
    }

    return true;
}
}   // namespace f4m_140294d70

// @f4 0x140294e10
namespace f4m_140294e10 {
struct RangeNode;

struct RangeLink
{
    RangeNode* child;
    RangeLink* next;
};

struct RangeChildren
{
    void* owner;
    RangeLink first;
};

struct RangeNode
{
    const void* vtable;
    void* owner;
    uint32_t flags;
    uint8_t value;
    uint8_t lowerLimit;
    uint8_t upperLimit;
    void* payload;
    void* metadata;
    RangeNode* previous;
    RangeNode* next;
    void* context;
    RangeChildren* children;
    RangeNode* parent;
};

void FUN_140295140(RangeNode* node);

bool FUN_140294e10(RangeNode* node, uint8_t upperLimit)
{
    const RangeNode* parent = node->parent;
    if (parent)
    {
        upperLimit = parent->upperLimit < upperLimit ? parent->upperLimit : upperLimit;
    }
    if (upperLimit > 90 || upperLimit < node->lowerLimit || upperLimit == node->upperLimit)
    {
        return false;
    }

    node->upperLimit = upperLimit;
    RangeLink* link = node->children ? &node->children->first : nullptr;
    if (parent)
    {
        if (node->lowerLimit < parent->lowerLimit)
        {
            node->lowerLimit = parent->lowerLimit;
        }
        if (node->upperLimit > parent->upperLimit)
        {
            node->upperLimit = parent->upperLimit;
        }
    }
    while (link && link->child)
    {
        FUN_140295140(link->child);
        link = link->next;
    }
    return true;
}
}   // namespace f4m_140294e10

// @f4 0x140294eb0
namespace f4m_140294eb0 {
uint64_t FUN_140295140();

uint8_t FUN_140294eb0(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x1a);
    if (!(static_cast<uint16_t>(arg2) < value1)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x18);
        if (!(static_cast<uint16_t>(arg2) == value2)) {
            *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(arg2);
            FUN_140295140();
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140294eb0

// @f4 0x140294ee0
namespace f4m_140294ee0 {
uint64_t FUN_140295140();

uint8_t FUN_140294ee0(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x1a);
    if (!(static_cast<uint16_t>(arg2) == value1)) {
        *reinterpret_cast<uint16_t*>(arg1 + 0x1a) = static_cast<uint16_t>(arg2);
        FUN_140295140();
        return 1;
    }
    return 0;
}
}   // namespace f4m_140294ee0
