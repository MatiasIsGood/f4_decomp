// src/f4staging/f4blk_140cc0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "MemoryManager.h"

// @f4 0x140ccf240
namespace f4m_140ccf240 {
// src: PC_PDB_2019 0x140ccf240
// `anonymous namespace'::StaticObjectCache<RangeInfo,256>::~StaticObjectCache()

extern unsigned char DAT_1438cc980[];  // src: PDB 1.10.155 (the memory manager's block buffer)
extern int DAT_1438cce00;              // src: PDB 1.10.155 (uiinitFence)

extern "C" void FUN_14000df10(void* items, uint32_t first, uint32_t count);
extern "C" void FUN_141b0f2e0(void* heap, void* block, bool align);
extern "C" void FUN_141b0f450(void* buffer, int* fence);
extern "C" void FUN_141b10fc0(BSTArrayBase* base);
extern "C" void FUN_141b11be0(void* allocator);

// src: PDB 1.10.155
struct RangeInfo;

// src: PDB 1.10.155: storage of a small array, a heap block or the buffer below
template <unsigned int InlineSize>
struct BSTSmallArrayHeapAllocator
{
    int32_t status;  // 0x00: negative while the items live in the buffer below
    union
    {
        void* data;  // 0x08: heap block, when status is not negative
        char buffer[InlineSize];
    };
};

// src: PDB 1.10.155: BSTArray<RangeInfo, BSTSmallArrayHeapAllocator<24>>
struct RangeInfoArray
{
    BSTSmallArrayHeapAllocator<24> allocator;  // 0x00
    BSTArrayBase base;                         // 0x20: element count
};

// The cached object: its reference count followed by its list of ranges.
struct CachedRangeInfo
{
    volatile long refCount;  // 0x00
    RangeInfoArray ranges;   // 0x08
};

// One slot of the cache's fixed table.
struct ObjectStatus
{
    CachedRangeInfo* object;  // 0x00
    uint8_t reserved[0x38];
};

template <class T, unsigned int N>
struct StaticObjectCache
{
    uint8_t reserved[0x18];
    ObjectStatus status[N];
};

void FUN_140ccf240(StaticObjectCache<RangeInfo, 256>* cache)
{
    int i = 255;
    ObjectStatus* slot = cache->status + 256;
    do
    {
        CachedRangeInfo* object = (--slot)->object;
        if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
        {
            RangeInfoArray* ranges = &object->ranges;
            void* items = (ranges->allocator.status & 0x80000000) != 0
                              ? (void*)ranges->allocator.buffer
                              : ranges->allocator.data;
            if (items != nullptr)
            {
                FUN_14000df10(ranges, 0, ranges->base.size);
                FUN_141b11be0(ranges);
                ranges->base.size = 0;
            }
            FUN_141b10fc0(&ranges->base);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, object, false);
        }
    } while (--i >= 0);
}
}   // namespace f4m_140ccf240

// @f4 0x140ccf310
namespace f4m_140ccf310 {
extern "C" void FUN_140cc4400(void* self);
extern "C" void FUN_140ccec90(void* self);

extern "C" void FUN_140ccf310(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x1800;
    for (int i = 0x3F; i >= 0; --i) {
        p -= 0x60;
        FUN_140cc4400(p);
        FUN_140ccec90(p + 8);
    }
}
}   // namespace f4m_140ccf310

// @f4 0x140ccf360
namespace f4m_140ccf360 {
extern "C" void FUN_140c2c9e0(void* self);

extern "C" void FUN_140ccf360(void* self)
{
    int32_t count = 0xF;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x308;
    do {
        p -= 0x30;
        FUN_140c2c9e0(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_140ccf360

// @f4 0x140ccf3a0
namespace f4m_140ccf3a0 {
// Stand-ins for the game types used by this destructor.
struct BSSoundHandle {
    uint32_t soundId;
    uint32_t reserved;
};

struct SoundPair {
    BSSoundHandle first;
    BSSoundHandle second;
};

struct SceneChannelEntry {
    uint32_t key;
    SoundPair handles;
    uint32_t reserved;
    void* channel;
};

struct SceneChannelTable {
    uint32_t count;
    uint32_t dataLo;
    uint32_t dataHi;
    uint8_t reserved1[0x10];
    uint8_t entryBytes[8];
    uint8_t reserved2[0x1c];
};

bool FUN_141ac81f0(BSSoundHandle* handle);
bool FUN_141ac88c0(BSSoundHandle* handle, bool b);
void FUN_141b0f2e0(void* manager, void* p, bool b);
void FUN_141b0f450(char* p, unsigned int* fence);
void FUN_140ccefd0(SceneChannelTable* table);

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct StaticObjectCache {
    uint8_t reserved[0xc];
    SceneChannelTable tables[32];

    ~StaticObjectCache();
};

// src: PC_PDB_2019 0x140ccf3a0
StaticObjectCache::~StaticObjectCache() {
        int i = 31;
        SceneChannelTable* p = tables + 32;
        for (; i >= 0; --i) {
            --p;
            SceneChannelEntry* e = *reinterpret_cast<SceneChannelEntry**>(p->entryBytes);
            if (e) {
                uint32_t n = p->count;
                while (n--) {
                    if (e->channel) {
                        __declspec(align(16)) BSSoundHandle sounds[2];
                        memcpy(sounds, &e->handles, sizeof(sounds));
                        if (FUN_141ac81f0(&sounds[1]))
                            FUN_141ac88c0(&sounds[1], false);
                        if (FUN_141ac81f0(&sounds[0]))
                            FUN_141ac88c0(&sounds[0], false);
                        e->channel = 0;
                    }
                    ++e;
                }
                void* storedEntries = *reinterpret_cast<void**>(p->entryBytes);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, storedEntries, false);
                *reinterpret_cast<void**>(p->entryBytes) = 0;
            }
            p->count = 0;
            *reinterpret_cast<uint64_t*>(&p->dataLo) = 0;
            FUN_140ccefd0(reinterpret_cast<SceneChannelTable*>(reinterpret_cast<uint8_t*>(p) - 4));
        }
}
}   // namespace f4m_140ccf3a0

// @f4 0x140ccf4b0
namespace f4m_140ccf4b0 {
typedef uint8_t SlotStorage40[0x40];
extern void FUN_140cc3800(SlotStorage40*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy64SlotsInReverse(SlotStorage40* slots) {
    SlotStorage40* end = slots + 64;
    for (int remaining = 63; remaining >= 0; --remaining) {
        FUN_140cc3800(--end);
    }
}
}   // namespace f4m_140ccf4b0

// @f4 0x140ccf5b0
namespace f4m_140ccf5b0 {
extern "C" {
    void FUN_140cc4400(void* param);
    void FUN_140ccec90(void* param2);
}

void FUN_140ccf5b0(void* param) {
    FUN_140cc4400(param);
    FUN_140ccec90((uint8_t*)param + 8);
}
}   // namespace f4m_140ccf5b0

// @f4 0x140ccf9b0
namespace f4m_140ccf9b0 {
void FUN_140cd5d00(void* apThis, void* apA, void* apB);

int FUN_140ccf9b0(char** apThis, void* apA)
{
	FUN_140cd5d00(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_140ccf9b0

// @f4 0x140ccf9d0
namespace f4m_140ccf9d0 {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void FUN_140cd5d00(uint8_t* field, void* source, void* other);

int FUN_140ccf9d0(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    FUN_140cd5d00(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace f4m_140ccf9d0

// @f4 0x140ccf9f0
namespace f4m_140ccf9f0 {
void FUN_140cc7a80(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140ccf9f0(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    out1 = value1;
    FUN_140cc7a80(value2, &out1);
}
}   // namespace f4m_140ccf9f0

// @f4 0x140ccfa10
namespace f4m_140ccfa10 {
extern "C" void FUN_14000ab60(void* a, void* b);
extern "C" void FUN_140cc7010(void* self, uint32_t a, void* b, uint32_t c);

struct Cls_140ccfa10 {
    void* unk00;
};

struct RefCounted_140ccfa10 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_140ccfa10(Cls_140ccfa10* self, uint32_t* key)
{
    void* rdi = self->unk00;
    uint32_t eax = *key;
    uint32_t local30 = eax;
    void* local38 = nullptr;
    FUN_14000ab60(&local30, &local38);
    void* rbx = local38;
    if (rbx != nullptr) {
        void* r8 = *reinterpret_cast<void**>(rdi);
        FUN_140cc7010(rbx, 0, r8, 0);
        RefCounted_140ccfa10* rc = reinterpret_cast<RefCounted_140ccfa10*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140ccfa10

// @f4 0x140ccfa80
namespace f4m_140ccfa80 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

struct BSPointerHandle
{
    unsigned int handle;
};

struct TransmitterData
{
    char pad00[0x3e];
    char isActive;
};

struct ShimContext
{
    unsigned char* found;
    unsigned int* currentKey;
    TransmitterData** data;
};

extern unsigned char DAT_1437895d8;

bool FUN_140cd1d70(void* table, unsigned int* key, TransmitterData** data);

// src: PC_PDB_2019 0x140ccfa80
BSContainer::ForEachResult FUN_140ccfa80(ShimContext* const* pContext, const BSPointerHandle& akKey, const BSPointerHandle&)
{
    BSPointerHandle key = akKey;
    ShimContext* context = *pContext;
    unsigned int* currentKey = context->currentKey;
    BSPointerHandle lookupKey = key;
    *context->found = key.handle != *currentKey &&
        FUN_140cd1d70(&DAT_1437895d8, &lookupKey.handle, context->data) &&
        (*context->data)->isActive ? 1 : 0;

    return static_cast<BSContainer::ForEachResult>(*context->found == false);
}
}   // namespace f4m_140ccfa80

// @f4 0x140ccfaf0
namespace f4m_140ccfaf0 {
void FUN_140cc6ca0(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140ccfaf0(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    out1 = value1;
    FUN_140cc6ca0(value2, &out1);
}
}   // namespace f4m_140ccfaf0

// @f4 0x140ccfb10
namespace f4m_140ccfb10 {
// src: PC_PDB_2019 0x140ccfb10 (callee: BGSSaveGameBuffer::ExpandBuffer(unsigned int); the buffer keeps its data
//      pointer at +08, capacity at +10 and write position at +14)

// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t version);

    void SaveData(const float* data, uint32_t size, uint32_t version)
    {
        if (size == sizeof(float)) {
            float value = *data;
            uint32_t newSize = m_size + size;
            if (newSize > m_capacity) {
                ExpandBuffer(newSize);
            }
            *(float*)(m_data + m_size) = value;
            m_size = newSize;
        } else {
            SaveDataEndian(data, size, sizeof(float), version);
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

    uint8_t* m_data;      // 08
    uint32_t m_capacity;  // 10
    uint32_t m_size;      // 14
};

struct SaveStorage140ccfb10
{
    BGSSaveGameBuffer* buffer;
};

struct SaveContext140ccfb10
{
    SaveStorage140ccfb10* storage;
};

struct SaveWriter140ccfb10
{
    SaveContext140ccfb10* context;
};

uint32_t FUN_140ccfb10(SaveWriter140ccfb10* writer, const float* value)
{
    float data = *value;
    writer->context->storage->buffer->SaveData(&data, sizeof(data), 0);
    return 1;
}
}   // namespace f4m_140ccfb10

// @f4 0x140ccfbd0
namespace f4m_140ccfbd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemDestroyedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemDestroyedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemDestroyedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemDestroyedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemDestroyedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ccfbd0

// @f4 0x140ccfc20
namespace f4m_140ccfc20 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140ccfc20(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140ccfc20

// @f4 0x140ccfc70
namespace f4m_140ccfc70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ccfc70(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ccfc70

// @f4 0x140ccfcc0
namespace f4m_140ccfcc0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Object140ccfcc0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140ccfcc0* FUN_140ccfcc0(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140ccfcc0* Object140ccfcc0::FUN_140ccfcc0(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140ccfcc0

// @f4 0x140ccfd10
namespace f4m_140ccfd10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ccfd10(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ccfd10

// @f4 0x140ccfd60
namespace f4m_140ccfd60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ccfd60(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ccfd60

// @f4 0x140ccfdb0
namespace f4m_140ccfdb0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Object140ccfdb0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140ccfdb0* FUN_140ccfdb0(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140ccfdb0* Object140ccfdb0::FUN_140ccfdb0(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140ccfdb0

// @f4 0x140ccfe00
namespace f4m_140ccfe00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_140ccfe00(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_140ccfe00

// @f4 0x140ccfe50
namespace f4m_140ccfe50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MainStatus {
    struct StageEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
template <>
class BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVInitialLoadListener@?A0x1850241f@@; in an anonymous namespace in the original)
class InitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~InitialLoadListener() {}
};

// src: RTTI (slot 0 of InitialLoadListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InitialLoadListener* object, unsigned int flags)
{
    object->InitialLoadListener::~InitialLoadListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ccfe50

// @f4 0x140ccfea0
namespace f4m_140ccfea0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESLoadGameEvent;

// src: RTTI (BSTEventSink<TESLoadGameEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ccfea0(unsigned int flags);
};

template <>
void* BSTEventSink<TESLoadGameEvent>::FUN_140ccfea0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ccfea0

// @f4 0x140ccfef0
namespace f4m_140ccfef0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BGSActorCellEvent;

// src: RTTI (BSTEventSink<BGSActorCellEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ccfef0(unsigned int flags);
};

template <>
void* BSTEventSink<BGSActorCellEvent>::FUN_140ccfef0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ccfef0

// @f4 0x140ccff40
namespace f4m_140ccff40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14000da30(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ccff40(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m0) == 0)
        {
            FUN_14000da30(value, 1);
        }
    }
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
}   // namespace f4m_140ccff40

// @f4 0x140ccffb0
namespace f4m_140ccffb0 {
// Deletes an object that holds two small containers, the first at offset 0 and
// the second at 8; the deleting destructor destroys both and returns the block
// to the engine heap when the low flag bit is set.  src: reasoned name
struct Container { void* pad; };

struct Composite
{
    Container first;   // 0x00
    Container second;  // 0x08
};

extern "C" void FUN_140cc4400(Container* container);
extern "C" void FUN_140ccec90(Container* container);
extern "C" void FUN_141b0f450(MemoryManager* manager, int* state);
extern "C" MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

extern "C" void* FUN_140ccffb0(Composite* self, unsigned int flags)
{
    FUN_140cc4400(&self->first);
    FUN_140ccec90(&self->second);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_140ccffb0
