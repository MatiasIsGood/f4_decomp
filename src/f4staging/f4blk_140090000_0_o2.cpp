// src/f4staging/f4blk_140090000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140090080
namespace f4m_140090080 {
class BSExtraData;
class ExtraDataList;
uint8_t * FUN_140090080(uint8_t *self, uint8_t *a1);
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
};

extern uint32_t DAT_1438cce04;

uint8_t * FUN_140090080(uint8_t *self, uint8_t *a1)
{
    struct { uint32_t v; } w_v1;
    uint8_t *v2;

    w_v1.v = DAT_1438cce04;
    v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0xbc)));
    if (v2 != (uint8_t *)0x0) {
        *(uint32_t *)a1 = *(uint32_t *)(v2 + 0x18);
        return a1;
    }
    *(uint32_t *)a1 = w_v1.v;
    return a1;
}
}   // namespace f4m_140090080

// @f4 0x1400901c0
namespace f4m_1400901c0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_1400901c0(void* a)
{
    void* r = FUN_1400436a0(a, 0x70);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_1400901c0

// @f4 0x140090360
namespace f4m_140090360 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140090360(void* a)
{
    void* r = FUN_1400436a0(a, 0x89);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140090360

// @f4 0x140090470
namespace f4m_140090470 {
void* FUN_1400436a0(void*, uint8_t);

void* FUN_140090470(void* arg)
{
    void* p = FUN_1400436a0(arg, 0xe);
    if (p)
        return *(void**)((char*)p + 0x30);
    return 0;
}
}   // namespace f4m_140090470

// @f4 0x1400905d0
namespace f4m_1400905d0 {
void* FUN_1400436a0(void*, uint8_t);

void* FUN_1400905d0(void* arg)
{
    void* p = FUN_1400436a0(arg, 0x63);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_1400905d0

// @f4 0x140090600
namespace f4m_140090600 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* FUN_1400436a0(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_140090600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_140090600* FUN_1400bc6d0(void* memory);
void FUN_140042fa0(void* owner, TagEntry_140090600* entry);
void FUN_140043ea0(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_140090600 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_140090600(void* owner, void* payload)
{
    AllocationContext_140090600 scope;
    scope.Enter(0x5e);
    if (payload) {
        TagEntry_140090600* entry = (TagEntry_140090600*)FUN_1400436a0(owner, 0x63);
        if (entry) {
            entry->payload = payload;
        } else {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_140090600* created = memory ? FUN_1400bc6d0(memory) : 0;
            created->payload = payload;
            FUN_140042fa0(owner, created);
        }
    } else {
        FUN_140043ea0(owner, 0x63);
    }
    scope.Leave();
}
}   // namespace f4m_140090600

// @f4 0x1400906e0
namespace f4m_1400906e0 {
void* FUN_1400436a0(void*, uint8_t);

void* FUN_1400906e0(void* arg)
{
    void* p = FUN_1400436a0(arg, 0x60);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_1400906e0

// @f4 0x140090710
namespace f4m_140090710 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);

struct BSExtraData
{
    void* vtable;
    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
};

class TESObjectREFR;

// src: RTTI
struct ExtraMultiBoundRef : BSExtraData
{
    TESObjectREFR* multiBoundRef;

    ExtraMultiBoundRef* FUN_1400bc800();
};

struct SavedContext
{
    uint32_t value;
};

class ExtraDataList
{
public:
    BSExtraData* FUN_1400436a0(uint8_t type);
    void FUN_140042fa0(BSExtraData* data);
    void FUN_140043ea0(uint8_t type);

    void FUN_140090710(TESObjectREFR* ref);
};

// Sets the multibound reference extra data, creating it when missing; a null reference removes it.
void ExtraDataList::FUN_140090710(TESObjectREFR* ref)
{
    SavedContext saved = {DAT_146a8c9c0};
    DAT_146a8c9c0 = 0x5e;
    if (ref)
    {
        ExtraMultiBoundRef* extra = static_cast<ExtraMultiBoundRef*>(FUN_1400436a0(0x60));
        if (extra)
        {
            extra->multiBoundRef = ref;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = DAT_1438cc980.Allocate(sizeof(ExtraMultiBoundRef), 0, false);
            extra = memory ? static_cast<ExtraMultiBoundRef*>(memory)->FUN_1400bc800() : 0;
            extra->multiBoundRef = ref;
            FUN_140042fa0(extra);
        }
    }
    else
    {
        FUN_140043ea0(0x60);
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_140090710

// @f4 0x1400907f0
namespace f4m_1400907f0 {
void* FUN_1400436a0(void*, uint8_t);

void* FUN_1400907f0(void* arg)
{
    void* p = FUN_1400436a0(arg, 0x5f);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_1400907f0

// @f4 0x140090820
namespace f4m_140090820 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void FreeDefaultAlignedAllocation(void* p) throw();

struct ScopedMemoryContext_140090820
{
    explicit ScopedMemoryContext_140090820(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140090820() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    char pad00[0x18];
    void* value;            // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void FUN_140042fa0(BSExtraData* node) throw();
    void FUN_140043ea0(uint8_t key) throw();

    void FUN_140090820(void* value) throw();
};

BSExtraData* FUN_1400bc740(void* self) throw();

void ExtraDataList::FUN_140090820(void* value) throw()
{
    ScopedMemoryContext_140090820 scope(0x5e);
    if (value != 0)
    {
        BSExtraData* extra = GetByType(0x5f);
        if (extra)
        {
            if (extra->value)
                FreeDefaultAlignedAllocation(extra->value);
            extra->value = value;
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            BSExtraData* node = memory ? FUN_1400bc740(memory) : 0;
            node->value = value;
            FUN_140042fa0(node);
        }
    }
    else
    {
        FUN_140043ea0(0x5f);
    }
}
}   // namespace f4m_140090820

// @f4 0x140090b10
namespace f4m_140090b10 {
void* FUN_1400436a0(void*, uint8_t);

void* FUN_140090b10(void* arg)
{
    void* p = FUN_1400436a0(arg, 0x6d);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_140090b10
