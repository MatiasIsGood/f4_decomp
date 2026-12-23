// src/f4staging/f4blk_140260000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1402695a0
namespace f4m_1402695a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402695a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402695a0

// @f4 0x140269620
namespace f4m_140269620 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140269620(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140269620

// @f4 0x1402696b0
namespace f4m_1402696b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402696b0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402696b0

// @f4 0x140269700
namespace f4m_140269700 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140269700(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140269700

// @f4 0x140269780
namespace f4m_140269780 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140269780(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140269780

// @f4 0x1402697a0
namespace f4m_1402697a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402697a0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402697a0

// @f4 0x140269810
namespace f4m_140269810 {
// src: PC_PDB_2019 0x140269810
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnCreatureEvent const&>
// (Shared/NVFlex/NVFlex.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESObjectCELL;

namespace NVFlex {
struct SpawnCreatureEvent {
    TESObjectCELL* cell;
    const char* creatureName;
    NiPoint3 origin;
    NiPoint3 velocity;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnCreatureEvent&>(unsigned int, unsigned int, const NVFlex::SpawnCreatureEvent&);
}   // namespace f4m_140269810

// @f4 0x1402699c0
namespace f4m_1402699c0 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString*, const BSFixedString&) throw();
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
private:
    const char* data;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

namespace NVFlex {
struct SpawnDebrisEvent {
    void* field00;
    unsigned field08;
    unsigned field0C;
    void* field10;
    BSFixedString name;
    void* field20;
    NiPoint3 point;
    float field34, field38, field3C;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1402699c0
void BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnDebrisEvent&>(
    unsigned aiStartIndex, unsigned aiCount, const NVFlex::SpawnDebrisEvent& aP0)
{
    NVFlex::SpawnDebrisEvent* next = static_cast<NVFlex::SpawnDebrisEvent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NVFlex::SpawnDebrisEvent(aP0);
}
}   // namespace f4m_1402699c0

// @f4 0x140269a70
namespace f4m_140269a70 {
// src: PC_PDB_2019 0x140269a70
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnExplosionEvent const&>
// (Shared/NVFlex/NVFlex.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESObjectCELL;

namespace NVFlex {
struct SpawnExplosionEvent {
    TESObjectCELL* cell;
    const char* weapName;
    NiPoint3 position;
    float radius;
    float strength;
    float bias;
    float lifetime;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnExplosionEvent&>(unsigned int, unsigned int, const NVFlex::SpawnExplosionEvent&);
}   // namespace f4m_140269a70

// @f4 0x140269c50
namespace f4m_140269c50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140269c50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140269c50

// @f4 0x140269c70
namespace f4m_140269c70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140269c70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140269c70

// @f4 0x140269c90
namespace f4m_140269c90 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140269c90(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140269c90

// @f4 0x140269cb0
namespace f4m_140269cb0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140269cb0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140269cb0

// @f4 0x140269d60
namespace f4m_140269d60 {
struct Semaphore
{
    HANDLE handle;
};

Semaphore* FUN_140269d60(Semaphore* semaphore)
{
    semaphore->handle = CreateSemaphoreA(nullptr, 0, 1, nullptr);
    return semaphore;
}
}   // namespace f4m_140269d60

// @f4 0x140269d90
namespace f4m_140269d90 {
// A counting semaphore.
struct Semaphore {
    HANDLE handle;
};

// Creates the semaphore with the given initial and maximum count.
Semaphore* FUN_140269d90(Semaphore* semaphore, LONG initialCount, LONG maximumCount) {
    semaphore->handle = CreateSemaphoreA(0, initialCount, maximumCount, 0);
    return semaphore;
}
}   // namespace f4m_140269d90

// @f4 0x140269db0
namespace f4m_140269db0 {
// The engine's thread base.  src: PC_PDB_2019
class BSThread
{
public:
    BSThread();
    virtual void Unknown00();
    char pad008[0x48];
};

namespace NVFlex
{
// The semaphore.  src: PC_PDB_2019
class BSSemaphore
{
public:
    BSSemaphore(long initialCount, long maxCount)
        : m_handle(CreateSemaphoreA(NULL, initialCount, maxCount, NULL)) {}
    void* m_handle;
};

class FlexThread : public BSThread
{
public:
    FlexThread();
    virtual void Unknown01();

    bool exit;          // 0x50
    bool workBegun;     // 0x51
    char pad052[6];
    BSSemaphore workReady;     // 0x58
    BSSemaphore workFinished;  // 0x60
};
}

extern "C" void FUN_141b15980(BSThread* a1);

NVFlex::FlexThread::FlexThread() : workReady(0, 1), workFinished(0, 1)
{
    exit = false;
    workBegun = false;
}
}   // namespace f4m_140269db0

// @f4 0x140269e60
namespace f4m_140269e60 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_140269e60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x10) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0xc) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>((arg2 + 0x18) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x8) = value7;
    FUN_141b41d70((arg1 + 0x18), (arg2 + 0x18));
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value22;
    return arg1;
}
}   // namespace f4m_140269e60

// @f4 0x140269ee0
namespace f4m_140269ee0 {
extern "C" {
void FUN_141b41ca0(void* obj);
}

// FUN_140269ee0: initialize the embedded object and return this.
void* FUN_140269ee0(void* self)
{
    FUN_141b41ca0((char*)self + 0x18);
    return self;
}
}   // namespace f4m_140269ee0

// @f4 0x140269f50
namespace f4m_140269f50 {
struct NVFlex_Simulation;  // NVFlex::Simulation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140269f50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SimulationPtrArray::FUN_140269f50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140269f50

// @f4 0x140269f90
namespace f4m_140269f90 {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140269f90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SpawnCreatureEventArray::FUN_140269f90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140269f90

// @f4 0x140269fd0
namespace f4m_140269fd0 {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class NVFlex
{
public:
    // An element of the array; its fields are not identified yet.
    struct SpawnDebrisEvent
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        BSFixedString unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140269fd0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_140269fd0
