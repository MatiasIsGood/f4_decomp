// src/f4staging/f4blk_140180000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x140183860
namespace f4m_140183860 {
// src: PC_PDB_2019 0x140183860

class TaskQueueInterface
{
public:
    void QueueRemoveDecal(unsigned int uiDecal, bool abPermanent);
};

// The engine's dynamic array: the allocator's block, then the element count.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    // Frees the element block and forgets the contents.
    void Release()
    {
        if (this->data)
        {
            BSTArrayHeapAllocator::Deallocate();
            this->size = 0;
        }
    }
};

struct DECAL_CREATION_DATA;

class BGSDecalGroup
{
public:
    void RemoveAllDecals();

private:
    bool bPermanentGroup;   // +0x00
    bool bManualSaveLoad;   // +0x01
    char m_pad02[0x06];     // +0x02

    BSTArray<unsigned int, BSTArrayHeapAllocator> kDecalGroupA;                 // +0x08
    BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator> PendingDecalsA;       // +0x20
};

extern "C" void* DAT_1458d4660;
extern "C" TaskQueueInterface* DAT_145ac64f0;

// Queues every decal of this group for removal and frees the group's list.
void BGSDecalGroup::RemoveAllDecals()
{
    if (DAT_1458d4660 != 0)
    {
        for (unsigned int i = 0; i < kDecalGroupA.size; ++i)
            DAT_145ac64f0->QueueRemoveDecal(((unsigned int*)kDecalGroupA.data)[i],
                bPermanentGroup);
    }

    kDecalGroupA.Release();
}
}   // namespace f4m_140183860

// @f4 0x1401838d0
namespace f4m_1401838d0 {
// Does nothing (an empty override or callback).
void FUN_1401838d0()
{
}
}   // namespace f4m_1401838d0

// @f4 0x1401838e0
namespace f4m_1401838e0 {
// Does nothing (an empty override or callback).
void FUN_1401838e0()
{
}
}   // namespace f4m_1401838e0

// @f4 0x1401838f0
namespace f4m_1401838f0 {
struct UpdateVisitor;
struct UpdateOwner;
struct UpdateEvent;

struct UpdateState
{
    uint8_t updateScratch[0xe8];
    UpdateEvent* pendingEvent;
};
struct UpdateEvent
{
    int32_t remainingUpdates;
    bool completed;
    UpdateOwner* owner;
    UpdateState* state;
};

void FUN_140182e10(UpdateEvent* event);
void FUN_140186b90(UpdateEvent* event, uint32_t flags);

int FUN_1401838f0(UpdateVisitor* visitor, UpdateEvent** event, bool* removed)
{
    if (*event)
    {
        FUN_140182e10(*event);
        if ((*event)->completed)
        {
            (*event)->state->pendingEvent = 0;
            if (*event)
                FUN_140186b90(*event, 1);
            *removed = true;
        }
    }
    return 1;
}
}   // namespace f4m_1401838f0

// @f4 0x140183950
namespace f4m_140183950 {
extern "C" void FUN_140182e10(void* self);
extern "C" void FUN_140186b90(void* self, int flag);

struct Cls_140183950 {
    void* ptr;
};

extern "C" int FUN_140183950(Cls_140183950* self, uint8_t* out)
{
    void* p = self->ptr;
    if (p != nullptr) {
        FUN_140182e10(p);
        void* q = self->ptr;
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(q) + 4) != 0) {
            void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(r) + 0xe8) = 0;
            void* s = self->ptr;
            if (s != nullptr) {
                FUN_140186b90(s, 1);
            }
            *out = 1;
        }
    }
    return 1;
}
}   // namespace f4m_140183950

// @f4 0x1401839e0
namespace f4m_1401839e0 {
struct C_1401839e0
{
    char pad0[0xa0];
    __m128 pos;         // 0xa0
    float radiusA;      // 0xb0
    float radiusB;      // 0xb4
    char pad1[0xc4 - 0xb8];
    uint16_t count;     // 0xc4
};

struct B_1401839e0
{
    char pad[0x38];
    C_1401839e0* target;
};

struct A_1401839e0
{
    char pad0[0x30];
    __m128 pos;         // 0x30
    char pad1[0x8c - 0x40];
    float rA;           // 0x8c
    float rB;           // 0x90
    char pad2[0xb8 - 0x94];
    float divisor;      // 0xb8
    char pad3[0xe0 - 0xbc];
    uint8_t flag;       // 0xe0
};

struct Closure_1401839e0
{
    A_1401839e0* a;
    bool* result;

    int FUN_1401839e0(B_1401839e0* b);
};

static float Max_(float a, float b) { return a > b ? a : b; }
int Closure_1401839e0::FUN_1401839e0(B_1401839e0* b)
{
    C_1401839e0* c = b->target;
    if (c)
    {
        A_1401839e0* self = a;
        if ((c->count > 0) == self->flag)
        {
            float r1 = Max_(c->radiusA, c->radiusB);
            __m128 d = _mm_sub_ps(self->pos, c->pos);
            d = _mm_mul_ps(d, d);
            float r2 = Max_(self->rA, self->rB);
            float lim = (r2 + r1) * (r2 + r1) / self->divisor;
            float dist = d.m128_f32[0] + d.m128_f32[1] + d.m128_f32[2];
            if (!(dist > lim)) { *result = 0; return 0; }
        }
    }
    return 1;
}
}   // namespace f4m_1401839e0

// @f4 0x140183ac0
namespace f4m_140183ac0 {
extern uint8_t DAT_146721908;

class ShaderProperty_140183ac0
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual const void* GetRTTI() const;

    uint8_t pad08[0xE2 - 0x08];
    uint16_t count;
};

struct Leaf_1401850e0
{
    uint8_t pad000[0x138];
    ShaderProperty_140183ac0* shaderProperty;
};

struct Captures_140183ac0
{
    uint16_t* count;
    uint32_t* last;
};

// src: PC_PDB_2019 0x140183ac0
int FUN_140183ac0(void* self, Leaf_1401850e0* apGeometry)
{
    Captures_140183ac0* captures = (Captures_140183ac0*)self;
    ShaderProperty_140183ac0* property = apGeometry->shaderProperty;
    bool sameType = false;
    if (property)
    {
        sameType = property->GetRTTI() == &DAT_146721908;
    }
    if (sameType && property->count > 1)
    {
        *captures->count = property->count;
        *captures->last = (*captures->count >> 1) - 1;
        return 1;
    }
    return 0;
}
}   // namespace f4m_140183ac0

// @f4 0x140183b50
namespace f4m_140183b50 {
struct NiRTTI;

extern NiRTTI DAT_146721908;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

class RenderPassTarget : public NiObject
{
public:
    uint8_t unk08[0xda];
    uint16_t passIndex;
};

struct VisitedObject
{
    uint8_t unk000[0x138];
    RenderPassTarget* target;
};

void FUN_1427cf860(RenderPassTarget* target, uint16_t passIndex);

inline bool IsExactKindOf(const NiRTTI& rtti, const NiObject* object)
{
    bool result = false;
    if (object)
        result = object->GetRTTI() == &rtti;
    return result;
}

struct SetPassIndexVisitor
{
    const uint16_t* passIndex;

    int FUN_140183b50(VisitedObject* object);
};

int SetPassIndexVisitor::FUN_140183b50(VisitedObject* object)
{
    RenderPassTarget* target = object->target;
    if (IsExactKindOf(DAT_146721908, target) && target->passIndex != *passIndex)
    {
        target->passIndex = *passIndex;
        FUN_1427cf860(target, *passIndex);
    }
    return 0;
}
}   // namespace f4m_140183b50

// @f4 0x140183d80
namespace f4m_140183d80 {
extern "C" void* DAT_1458d45f0;

struct FUN_140183d80_Obj {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct FUN_140183d80_Src {
    void** vtable;
};

extern "C" int32_t FUN_140183d80(FUN_140183d80_Src* self, FUN_140183d80_Obj* obj, uint8_t* out)
{
    if (obj != nullptr) {
        void** vtable = obj->vtable;
        typedef void* (*GetTypeFn)(void*);
        void* type = reinterpret_cast<GetTypeFn>(vtable[2])(obj);
        if (type == &DAT_1458d45f0) {
            void** srcVtable = self->vtable;
            void* expected = srcVtable[0];
            if (obj->unk18 == expected) {
                *out = 1;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140183d80

// @f4 0x140183e00
namespace f4m_140183e00 {
extern "C" void* DAT_1458d45f0;

struct FUN_140183d80_Obj {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct FUN_140183d80_Src {
    void** vtable;
};

extern "C" int32_t FUN_140183e00(FUN_140183d80_Src* self, FUN_140183d80_Obj* obj, uint8_t* out)
{
    if (obj != nullptr) {
        void** vtable = obj->vtable;
        typedef void* (*GetTypeFn)(void*);
        void* type = reinterpret_cast<GetTypeFn>(vtable[2])(obj);
        if (type == &DAT_1458d45f0) {
            void** srcVtable = self->vtable;
            void* expected = srcVtable[0];
            if (obj->unk18 == expected) {
                *out = 1;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140183e00

// @f4 0x140183e80
namespace f4m_140183e80 {
extern "C" void FUN_140186b90(void* self, int flag);

struct Cls_140183e80 {
    void* unk00;
    uint8_t unk08[0x08];
    void* unk10;
    uint8_t unk18[0xd0];
    uint64_t unkE8;
};

extern "C" int FUN_140183e80(void** self, Cls_140183e80* a2, uint8_t* a3)
{
    Cls_140183e80* r10 = a2;
    if (a2 != nullptr) {
        void* r9 = a2->unk10;
        if (r9 != nullptr) {
            void* v = *self;
            void* v2 = *static_cast<void**>(v);
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r9) + 0x18) == v2) {
                *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(r9) + 0xe8) = 0;
                FUN_140186b90(r10, 1);
                *a3 = 1;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140183e80

// @f4 0x140183ef0
namespace f4m_140183ef0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140183ef0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140183ef0

// @f4 0x140183f70
namespace f4m_140183f70 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140183f70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140183f70
