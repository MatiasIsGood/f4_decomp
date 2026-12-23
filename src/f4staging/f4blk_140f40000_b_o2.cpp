// src/f4staging/f4blk_140f40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f4b390
namespace f4m_140f4b390 {
// src: PC_PDB_2019 0x140f4b390

extern unsigned __int64 DAT_145aa4388;

struct AIProcess;
struct EquippedItems;

extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount);
extern "C" BSSpinLock* FUN_140e7ace0(AIProcess* process);
extern "C" EquippedItems* FUN_140e7ad00(AIProcess* process);

struct WeaponTest { bool found; };
struct EquippedItemVisitor {
    const unsigned char* aeFormType;
    WeaponTest** test;
};
extern "C" int FUN_140f470c0(EquippedItems* items, const EquippedItemVisitor* visitor);

struct PlayerObject {
    char pad[0x300];
    AIProcess* pCurrentProcess;
};

typedef volatile long InterlockedLong;

struct BSAutoLock140f4b390 {
    BSAutoLock140f4b390(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }
    ~BSAutoLock140f4b390()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t previous = count - 1;
            if (previous == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&lock->lockCount), previous, count);
            } else {
                _InterlockedDecrement(reinterpret_cast<InterlockedLong*>(&lock->lockCount));
            }
        }
    }
    BSSpinLock* lock;
};

class AttackBlockHandler {
public:
    bool IsPlayerThrowingWeapon();
};

bool AttackBlockHandler::IsPlayerThrowingWeapon() {
    PlayerObject* player = reinterpret_cast<PlayerObject*>(DAT_145aa4388);
    AIProcess* process = player->pCurrentProcess;
    bool result;

    if (process) {
        unsigned char formType = 0x2b;
        WeaponTest test = {};
        WeaponTest* capture = &test;
        int found;

        {
            BSAutoLock140f4b390 guard(FUN_140e7ace0(process));
            EquippedItems* items = FUN_140e7ad00(process);
            if (items) {
                EquippedItemVisitor visitor;
                visitor.aeFormType = &formType;
                visitor.test = &capture;
                found = FUN_140f470c0(items, &visitor);
            } else {
                found = 1;
            }
        }

        result = found == 0;
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140f4b390

// @f4 0x140f4b460
namespace f4m_140f4b460 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSpellAttack_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkSpellAttack_Event*));
}
}   // namespace f4m_140f4b460

// @f4 0x140f4b490
namespace f4m_140f4b490 {
struct HeldStateHandler;  // HeldStateHandler

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void HeldStateHandlerPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(HeldStateHandler*));
}
}   // namespace f4m_140f4b490

// @f4 0x140f4b4c0
namespace f4m_140f4b4c0 {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void PlayerInputHandlerPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(PlayerInputHandler*));
}
}   // namespace f4m_140f4b4c0

// @f4 0x140f4b4f0
namespace f4m_140f4b4f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f4b4f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140f4b4f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140f4b4f0;
class Unknown140f4b4f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140f4b4f0 {
public:
    virtual ~UnknownSink140f4b4f0();
    virtual int ProcessEvent(const UnknownEvent140f4b4f0* event, Unknown140f4b4f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140f4b4f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140f4b4f0*> sinks;
    BSTArray<UnknownSink140f4b4f0*> pendingRegisters;
    BSTArray<UnknownSink140f4b4f0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140f4b4f0(const UnknownEvent140f4b4f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140f4b4f0::FUN_140f4b4f0(const UnknownEvent140f4b4f0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140f4b4f0

// @f4 0x140f4b7f0
namespace f4m_140f4b7f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f4b7f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140f4b7f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140f4b7f0;
class Unknown140f4b7f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140f4b7f0 {
public:
    virtual ~UnknownSink140f4b7f0();
    virtual int ProcessEvent(const UnknownEvent140f4b7f0* event, Unknown140f4b7f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140f4b7f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140f4b7f0*> sinks;
    BSTArray<UnknownSink140f4b7f0*> pendingRegisters;
    BSTArray<UnknownSink140f4b7f0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140f4b7f0(const UnknownEvent140f4b7f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140f4b7f0::FUN_140f4b7f0(const UnknownEvent140f4b7f0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140f4b7f0

// @f4 0x140f4bcf0
namespace f4m_140f4bcf0 {
class PlayerInputHandler;

// src: RTTI (slot 9 of PlayerInputHandler's vtable, shared with 13 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f4bcf0(PlayerInputHandler* object)
{
}
}   // namespace f4m_140f4bcf0

// @f4 0x140f4bdd0
namespace f4m_140f4bdd0 {
extern int DAT_145ad42b8;
extern unsigned char DAT_145ad42b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be58c0();

void* FUN_140f4bdd0()
{
    if ((DAT_145ad42b8 & 1) == 0)
    {
        DAT_145ad42b8 = DAT_145ad42b8 | 1;
        FUN_141b41d40(DAT_145ad42b0, "AutoMove");
        FUN_142936bcc(FUN_142be58c0);
    }
    return DAT_145ad42b0;
}
}   // namespace f4m_140f4bdd0

// @f4 0x140f4be40
namespace f4m_140f4be40 {
struct FixedString140f4be40 {
    const char* data;
};

// The function-local static BSFixedString "DualAttack" and its guard bits.
extern FixedString140f4be40 DAT_145ad42c0;
extern uint32_t DAT_145ad42c8;
// BSFixedString constructor from a C string.
void FUN_141b41d40(FixedString140f4be40* string, const char* text);
// At-exit destructor of the static string.
void DAT_142be58d0();
int FUN_142936bcc(void (*function)());

// src: string "DualAttack" - the shared "DualAttack" fixed string, created on first use.
const FixedString140f4be40& FUN_140f4be40()
{
    if ((DAT_145ad42c8 & 1) == 0)
    {
        DAT_145ad42c8 |= 1;
        FUN_141b41d40(&DAT_145ad42c0, "DualAttack");
        FUN_142936bcc(DAT_142be58d0);
    }
    return DAT_145ad42c0;
}
}   // namespace f4m_140f4be40

// @f4 0x140f4bea0
namespace f4m_140f4bea0 {
extern int DAT_145ad42d8;
extern unsigned char DAT_145ad42d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be5920();

void* FUN_140f4bea0()
{
    if ((DAT_145ad42d8 & 1) == 0)
    {
        DAT_145ad42d8 = DAT_145ad42d8 | 1;
        FUN_141b41d40(DAT_145ad42d0, "ForceRelease");
        FUN_142936bcc(FUN_142be5920);
    }
    return DAT_145ad42d0;
}
}   // namespace f4m_140f4bea0

// @f4 0x140f4bf30
namespace f4m_140f4bf30 {
extern int DAT_145ad42e8;
extern unsigned char DAT_145ad42e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be5970();

void* FUN_140f4bf30()
{
    if ((DAT_145ad42e8 & 1) == 0)
    {
        DAT_145ad42e8 = DAT_145ad42e8 | 1;
        FUN_141b41d40(DAT_145ad42e0, "Melee");
        FUN_142936bcc(FUN_142be5970);
    }
    return DAT_145ad42e0;
}
}   // namespace f4m_140f4bf30

// @f4 0x140f4bf90
namespace f4m_140f4bf90 {
extern int DAT_145ad42f8;
extern unsigned char DAT_145ad42f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be5980();

void* FUN_140f4bf90()
{
    if ((DAT_145ad42f8 & 1) == 0)
    {
        DAT_145ad42f8 = DAT_145ad42f8 | 1;
        FUN_141b41d40(DAT_145ad42f0, "PrimaryAttack");
        FUN_142936bcc(FUN_142be5980);
    }
    return DAT_145ad42f0;
}
}   // namespace f4m_140f4bf90
