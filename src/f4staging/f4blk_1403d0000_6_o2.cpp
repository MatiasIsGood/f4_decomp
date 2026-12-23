// src/f4staging/f4blk_1403d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1403d6090
namespace f4m_1403d6090 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

void FUN_141d6d8f0(unsigned __int64);
void FUN_141d6d8b0(unsigned __int64);

Object* FUN_1403d6090(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0 != apArg1->u0)
	{
	if (v0)
	{
	if (!apThis->u8)
	{
	FUN_141d6d8f0(v0);
	}
	else
	{
	FUN_141d6d8b0(v0);
	}
	apThis->u0 = 0;
	apThis->u8 = 2;
	}
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apArg1->u0 = 0;
	apArg1->u8 = 2;
	}
	return apThis;
}
}   // namespace f4m_1403d6090

// @f4 0x1403d67f0
namespace f4m_1403d67f0 {
// src: RTTI
class BGSLightingTemplate : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSLightingTemplate.
BGSLightingTemplate* FUN_1403d67f0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSLightingTemplate*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1403d67f0

// @f4 0x1403d6820
namespace f4m_1403d6820 {
struct FUN_1403d6820_Target;
void FUN_1407d7a00(FUN_1403d6820_Target* target, uint8_t value);

// Reasoned: applies the referenced byte value to the target; continues.
struct FUN_1403d6820_Functor
{
    int32_t FUN_1403d6820(FUN_1403d6820_Target** target);

    const uint8_t* value; // 0x00
};

int32_t FUN_1403d6820_Functor::FUN_1403d6820(FUN_1403d6820_Target** target)
{
    FUN_1407d7a00(*target, *value);
    return 1;
}
}   // namespace f4m_1403d6820

// @f4 0x1403d6840
namespace f4m_1403d6840 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_14012ad40();
void FUN_1401b9080(unsigned __int64, unsigned __int64);

unsigned int FUN_1403d6840(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	unsigned __int64 r0 = FUN_14012ad40();
	FUN_1401b9080(r0, v0);
	return 1;
}
}   // namespace f4m_1403d6840

// @f4 0x1403d6870
namespace f4m_1403d6870 {
uint64_t FUN_1403df920(uint64_t, uint64_t, uint32_t);

uint32_t FUN_1403d6870(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xb8);
    if (value2 == 0) {
        return 1;
    }
    FUN_1403df920(value2, value1, 0);
    return 1;
}
}   // namespace f4m_1403d6870

// @f4 0x1403d68a0
namespace f4m_1403d68a0 {
uint64_t FUN_1403dd760(uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint32_t FUN_1403d68a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t callResult151 = FUN_1403dd760(value121);
    if (!(callResult151 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult151) = value91;
        if (!(value91 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value91)->value);
        }
    }
    return 1;
}
}   // namespace f4m_1403d68a0

// @f4 0x1403d68e0
namespace f4m_1403d68e0 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_14012ad40();
void FUN_1401b8c10(unsigned __int64, unsigned __int64);

unsigned int FUN_1403d68e0(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	unsigned __int64 r0 = FUN_14012ad40();
	FUN_1401b8c10(r0, v0);
	return 1;
}
}   // namespace f4m_1403d68e0

// @f4 0x1403d6910
namespace f4m_1403d6910 {
uint64_t FUN_140152bc0(uint64_t);

uint32_t FUN_1403d6910(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if ((static_cast<uint8_t>((value2 >> 3)) & 1) != 0) {
        return 1;
    }
    FUN_140152bc0(value1);
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = (*reinterpret_cast<const uint32_t*>(value1 + 0x10) & 0xffdfffffu);
    return 1;
}
}   // namespace f4m_1403d6910

// @f4 0x1403d6c50
namespace f4m_1403d6c50 {
struct BaseForm {
    void* vtable;
    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t type;
};

struct Object {
    void* vtable;
    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint64_t unk18;
    uint64_t unk20;
    volatile long refCount;
    uint32_t unk2c;
    void* unk30[22];
    BaseForm* form;

    bool GetFlag5() const { return ((flags >> 5) & 1) != 0; }
    bool GetFlag11() const { return ((flags >> 11) & 1) != 0; }
    bool GetFlag23() const { return ((flags >> 23) & 1) != 0; }
};

struct Context {
    void* arg0;
    void* list;
};

bool FUN_14033ef30(BaseForm* form);
bool FUN_14033ef50(BaseForm* form, void* arg);
void* FUN_14047fc20(Object* obj);
void FUN_1403cd480(void* list, Object** obj);

int FUN_1403d6c50(Context* ctx, Object** item)
{
    Object* obj = *item;
    if (obj) {
        if (obj->form->type == 0x20 &&
            !obj->GetFlag5() &&
            !obj->GetFlag11() &&
            !obj->GetFlag23())
        {
            BaseForm* form = obj->form;
            if (form &&
                FUN_14033ef30(form) &&
                FUN_14033ef50(form, ctx->arg0) &&
                !FUN_14047fc20(*item))
            {
                Object* raw = *item;
                if (raw) {
                    _InterlockedIncrement(&raw->refCount);
                }
                Object* p = raw;
                FUN_1403cd480(ctx->list, &p);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403d6c50

// @f4 0x1403d6d10
namespace f4m_1403d6d10 {
struct Ref;
struct Cell;

struct VTable {
    uint64_t pad[0x460 / 8];
    Cell* (*getCell)(Ref*);
};

struct Ref {
    VTable* vt;
    uint8_t pad8[0xc8];
    float x;
    float y;
    float z;
};

struct Cell {
    VTable* vt;
    uint8_t pad8[0xa8];
    float x;
    float y;
    float z;
};

struct TestData {
    int64_t a;
    uint64_t b;
    uint8_t result;
};

extern "C" bool FUN_1403bef30(int64_t a, uint64_t b, uint64_t c);

struct TestRef {
    int64_t a;
    uint64_t b;
    uint8_t result;

    uint64_t operator()(Ref*& aspRef) const;
};

uint64_t TestRef::operator()(Ref*& aspRef) const
{
    float testpos[3];
    Ref* __restrict ref = aspRef;
    if (nullptr != ref)
    {
        testpos[0] = (&ref->x)[0];
        *(1 + testpos) = (&ref->y)[0];
        *(2 + testpos) = (&ref->z)[0];
        Cell* __restrict cell = (&ref->vt)[0]->getCell(ref);
        if (cell != 0)
        {
            cell = (&aspRef->vt)[0]->getCell(aspRef);
            testpos[0] = (&cell->x)[0];
            testpos[1] = (&cell->y)[0];
            *(2 + testpos) = (&cell->z)[0];
        }
        if (!FUN_1403bef30(a, (uint64_t)testpos, b))
        {
            const_cast<uint8_t&>(result) = 0;
        }
    }
    return 1u;
}
}   // namespace f4m_1403d6d10

// @f4 0x1403d6f80
namespace f4m_1403d6f80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c87340;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1403d6f80(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c87340;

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
}   // namespace f4m_1403d6f80

// @f4 0x1403d6fd0
namespace f4m_1403d6fd0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    void* key;
    uint32_t value;
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* FUN_1403d6fd0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSMultiBoundNodeBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry::FUN_1403d6fd0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1403d6fd0
