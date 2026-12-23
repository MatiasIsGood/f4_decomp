// src/f4staging/f4blk_140160000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14016f080
namespace f4m_14016f080 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_14016f080(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_14016f080

// @f4 0x14016f0e0
namespace f4m_14016f0e0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14016f0e0 {
    void* data;
};

struct RefCounted_14016f0e0 {
    volatile long refCount;
};

struct Result_14016f0e0 {
    BSFixedString_14016f0e0 str;
    RefCounted_14016f0e0* ref;
    void* unk10;
};

extern "C" Result_14016f0e0* FUN_14016f0e0(Result_14016f0e0* self, void* param_rdx, const void* param_r8, RefCounted_14016f0e0** param_r9)
{
    FUN_141b41d70(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted_14016f0e0* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_14016f0e0

// @f4 0x14016f210
namespace f4m_14016f210 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();
    void* pData;
};

class BGSSoundDescriptorForm;

class BSSoundHandle
{
public:
    BSSoundHandle() throw() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

struct AnimSoundEntry_14016f210
{
    AnimSoundEntry_14016f210(const BGSSoundDescriptorForm* apSound, float aMaxDistSq, const BSFixedString& arNodeName, bool aActive, bool aIsLoop) throw();

    uint32_t uiCount;
    BSSoundHandle hSound;
    BSFixedString sNodeName;
    const BGSSoundDescriptorForm* pSound;
    float fMaxDistSq;
    bool bActive;
    bool bIsLoop;
};

// src: PC_PDB_2019 0x14016f210 (`anonymous namespace'::AnimSoundEntry::AnimSoundEntry)
AnimSoundEntry_14016f210::AnimSoundEntry_14016f210(const BGSSoundDescriptorForm* apSound, float aMaxDistSq, const BSFixedString& arNodeName, bool aActive, bool aIsLoop) throw()
    : uiCount(0), sNodeName(arNodeName), pSound(apSound), fMaxDistSq(aMaxDistSq), bActive(aActive), bIsLoop(aIsLoop)
{
}
}   // namespace f4m_14016f210

// @f4 0x14016f320
namespace f4m_14016f320 {
extern "C" void FUN_14016e550(void* self, void* a, bool b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_140170490;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14016f320 {
    uint8_t unk00[8];
    void* ptr08;
};

struct Node_14016f320 {
    uint8_t unk00[8];
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void FUN_14016f320(Cls_14016f320* self)
{
    Node_14016f320* node = static_cast<Node_14016f320*>(self->ptr08);
    if (node != nullptr) {
        if (_InterlockedDecrement(&node->refCount30) == 0) {
            FUN_14016e550(node->unk08, &DAT_140170490, true);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_14016f320

// @f4 0x14016f480
namespace f4m_14016f480 {
extern "C" void FUN_14016e550(void* self, void* a, bool b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_140170490;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14016f320 {
    uint8_t unk00[8];
    void* ptr08;
};

struct Node_14016f320 {
    uint8_t unk00[8];
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void FUN_14016f480(Cls_14016f320* self)
{
    Node_14016f320* node = static_cast<Node_14016f320*>(self->ptr08);
    if (node != nullptr) {
        if (_InterlockedDecrement(&node->refCount30) == 0) {
            FUN_14016e550(node->unk08, &DAT_140170490, true);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_14016f480

// @f4 0x14016f4f0
namespace f4m_14016f4f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_14016f4f0(void** self) {
    long* ref = static_cast<long*>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(ref) == 0) {
        FUN_141b41e60(reinterpret_cast<uint8_t*>(ref) + 0x10);
        HeapFree(ref);
    }
    FUN_141b41e60(self);
}
}   // namespace f4m_14016f4f0

// @f4 0x14016f560
namespace f4m_14016f560 {
struct MemoryManager;
struct BucketEntry;
struct BucketValue;

struct BucketTable
{
    uint32_t entryCount;
    uint32_t bucketCount;
    void* allocator;
    BucketEntry* freeEntries;
    BucketEntry* endEntries;
    BucketEntry* entries;
};

struct SharedTable
{
    void* allocator;
    BucketTable table;
    long references;
};

struct TableHandle
{
    void* allocator;
    SharedTable* shared;
    BucketEntry* current;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140170490(BucketEntry* entry, BucketValue* value);
void FUN_14016e550(BucketTable* table, void (*destroy)(BucketEntry*, BucketValue*), bool freeEntries);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_14016f560(TableHandle* handle)
{
    SharedTable* shared = handle->shared;
    handle->current = 0;

    if (shared && _InterlockedDecrement(&shared->references) == 0)
    {
        FUN_14016e550(&shared->table, FUN_140170490, true);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14016f560

// @f4 0x14016f5d0
namespace f4m_14016f5d0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14016f5d0 {
    uint8_t unk00[8];
    void* unk08;
    uint64_t unk10;
};

struct RefCounted_14016f5d0 {
    volatile long refCount;
};

extern "C" void FUN_14016f5d0(Cls_14016f5d0* self)
{
    RefCounted_14016f5d0* rbx = static_cast<RefCounted_14016f5d0*>(self->unk08);
    self->unk10 = 0;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(rbx) + 0x10);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
    FUN_141b41e60(self);
}
}   // namespace f4m_14016f5d0

// @f4 0x14016f660
namespace f4m_14016f660 {
// Does nothing (an empty override or callback).
void FUN_14016f660()
{
}
}   // namespace f4m_14016f660

// @f4 0x14016f670
namespace f4m_14016f670 {
// Does nothing (an empty override or callback).
void FUN_14016f670()
{
}
}   // namespace f4m_14016f670

// @f4 0x14016f680
namespace f4m_14016f680 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f680 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_14016f680(RefCounted_14016f680** self)
{
    RefCounted_14016f680* obj = *self;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_14016f680

// @f4 0x14016f6e0
namespace f4m_14016f6e0 {
extern "C" void FUN_14016e550(void* self, void* param, uint8_t flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_140170490;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f6e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
    uint32_t unk34;
};

extern "C" void FUN_14016f6e0(void** self)
{
    RefCounted_14016f6e0* obj = static_cast<RefCounted_14016f6e0*>(*self);
    if (obj == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    FUN_14016e550(reinterpret_cast<uint8_t*>(obj) + 8, &DAT_140170490, 1);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_14016f6e0

// @f4 0x14016f7b0
namespace f4m_14016f7b0 {
void FUN_14016f920(uint32_t*, uint32_t*);

void* FUN_14016f7b0(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    FUN_14016f920((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace f4m_14016f7b0

// @f4 0x14016f7f0
namespace f4m_14016f7f0 {
extern "C" void FUN_141b41ed0(void* self);
extern "C" void FUN_14016f830(void* self, void* other);

extern "C" void* FUN_14016f7f0(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    FUN_141b41ed0(self);
    FUN_14016f830(dst + 8, src + 8);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    return self;
}
}   // namespace f4m_14016f7f0

// @f4 0x14016f830
namespace f4m_14016f830 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f830 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" RefCounted_14016f830** FUN_14016f830(RefCounted_14016f830** self, RefCounted_14016f830** src)
{
    RefCounted_14016f830* incoming = *src;
    RefCounted_14016f830* current = *self;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                FUN_141b41e60(reinterpret_cast<uint8_t*>(current) + 0x10);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, current, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_14016f830

// @f4 0x14016f8b0
namespace f4m_14016f8b0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f8b0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" RefCounted_14016f8b0* FUN_14016f8b0(RefCounted_14016f8b0** self, RefCounted_14016f8b0* ptr)
{
    RefCounted_14016f8b0* old = *self;
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                FUN_141b41e60(reinterpret_cast<uint8_t*>(old) + 0x10);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, old, false);
            }
        }
    }
    return reinterpret_cast<RefCounted_14016f8b0*>(self);
}
}   // namespace f4m_14016f8b0

// @f4 0x14016f920
namespace f4m_14016f920 {
extern "C" void FUN_14016e550(void* self, void* a, bool b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_140170490;

struct RefCounted_14016f920 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_14016f920 {
    void* ptr;
};

extern "C" Cls_14016f920* FUN_14016f920(Cls_14016f920* self, void** other)
{
    void* rax = *other;
    void* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14016f920*>(rax)->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14016f920*>(rdi)->refCount) == 0) {
                FUN_14016e550(reinterpret_cast<uint8_t*>(rdi) + 8, &DAT_140170490, true);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_14016f920

// @f4 0x14016f9a0
namespace f4m_14016f9a0 {
extern "C" void FUN_14016e550(void* self, void* a, bool b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_140170490;

struct RefCounted_14016f9a0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_14016f9a0 {
    RefCounted_14016f9a0* ptr;
};

extern "C" Cls_14016f9a0* FUN_14016f9a0(Cls_14016f9a0* self, RefCounted_14016f9a0* other)
{
    RefCounted_14016f9a0* old = self->ptr;
    if (other != old) {
        if (other != nullptr) {
            _InterlockedIncrement(&other->refCount);
        }
        self->ptr = other;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                FUN_14016e550(reinterpret_cast<uint8_t*>(old) + 8, &DAT_140170490, true);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_14016f9a0

// @f4 0x14016fb60
namespace f4m_14016fb60 {
void FUN_14016f920(void*, void*);

bool FUN_14016fb60(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14016f920(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_14016fb60

// @f4 0x14016fb80
namespace f4m_14016fb80 {
void FUN_14016f830(void*, void*);

bool FUN_14016fb80(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14016f830(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_14016fb80

// @f4 0x14016fba0
namespace f4m_14016fba0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14016f560(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14016fba0(void* object, uint32_t flags)
{
    FUN_14016f560(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14016fba0

// @f4 0x14016fc00
namespace f4m_14016fc00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14016f5d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14016fc00(void* object, uint32_t flags)
{
    FUN_14016f5d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14016fc00

// @f4 0x14016fc60
namespace f4m_14016fc60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_14016fc60(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14016fc60

// @f4 0x14016fcc0
namespace f4m_14016fcc0 {
extern "C" {
void FUN_14016e550(void* p, const void* q, uint8_t flag);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
extern const uint8_t DAT_140170490[];
}

void* FUN_14016fcc0(void* self, uint32_t flags)
{
    FUN_14016e550(static_cast<uint8_t*>(self) + 8, DAT_140170490, 1);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14016fcc0

// @f4 0x14016fd50
namespace f4m_14016fd50 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14016fd50(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryAllocator::FUN_14016fd50(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_14016fd50

// @f4 0x14016fda0
namespace f4m_14016fda0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>>>
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14016fda0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator::FUN_14016fda0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_14016fda0

// @f4 0x14016ff50
namespace f4m_14016ff50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14016ff50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14016ff50

// @f4 0x14016ff90
namespace f4m_14016ff90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14016ff90(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14016ff90
