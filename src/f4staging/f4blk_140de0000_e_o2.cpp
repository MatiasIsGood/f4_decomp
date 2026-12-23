// src/f4staging/f4blk_140de0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140dee080
namespace f4m_140dee080 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140dee080Functor {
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
        Unknown140dee080Functor functor;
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

class UnknownEvent140dee080;
class Unknown140dee080;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140dee080 {
public:
    virtual ~UnknownSink140dee080();
    virtual int ProcessEvent(const UnknownEvent140dee080* event, Unknown140dee080* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140dee080 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140dee080*> sinks;
    BSTArray<UnknownSink140dee080*> pendingRegisters;
    BSTArray<UnknownSink140dee080*> pendingUnregisters;
    int8_t notifying;

    void FUN_140dee080(const UnknownEvent140dee080* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140dee080::FUN_140dee080(const UnknownEvent140dee080* event)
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
}   // namespace f4m_140dee080

// @f4 0x140dee380
namespace f4m_140dee380 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140dee380Functor {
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
        Unknown140dee380Functor functor;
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

class UnknownEvent140dee380;
class Unknown140dee380;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140dee380 {
public:
    virtual ~UnknownSink140dee380();
    virtual int ProcessEvent(const UnknownEvent140dee380* event, Unknown140dee380* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140dee380 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140dee380*> sinks;
    BSTArray<UnknownSink140dee380*> pendingRegisters;
    BSTArray<UnknownSink140dee380*> pendingUnregisters;
    int8_t notifying;

    void FUN_140dee380(const UnknownEvent140dee380* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140dee380::FUN_140dee380(const UnknownEvent140dee380* event)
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
}   // namespace f4m_140dee380

// @f4 0x140dee680
namespace f4m_140dee680 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140dee680Functor {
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
        Unknown140dee680Functor functor;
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

class UnknownEvent140dee680;
class Unknown140dee680;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140dee680 {
public:
    virtual ~UnknownSink140dee680();
    virtual int ProcessEvent(const UnknownEvent140dee680* event, Unknown140dee680* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140dee680 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140dee680*> sinks;
    BSTArray<UnknownSink140dee680*> pendingRegisters;
    BSTArray<UnknownSink140dee680*> pendingUnregisters;
    int8_t notifying;

    void FUN_140dee680(const UnknownEvent140dee680* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140dee680::FUN_140dee680(const UnknownEvent140dee680* event)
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
}   // namespace f4m_140dee680

// @f4 0x140dee980
namespace f4m_140dee980 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140dee980Functor {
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
        Unknown140dee980Functor functor;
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

class UnknownEvent140dee980;
class Unknown140dee980;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140dee980 {
public:
    virtual ~UnknownSink140dee980();
    virtual int ProcessEvent(const UnknownEvent140dee980* event, Unknown140dee980* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140dee980 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140dee980*> sinks;
    BSTArray<UnknownSink140dee980*> pendingRegisters;
    BSTArray<UnknownSink140dee980*> pendingUnregisters;
    int8_t notifying;

    void FUN_140dee980(const UnknownEvent140dee980* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140dee980::FUN_140dee980(const UnknownEvent140dee980* event)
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
}   // namespace f4m_140dee980

// @f4 0x140deece0
namespace f4m_140deece0 {
class Actor;

// src: RTTI (slot 220 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140deece0(Actor* object)
{
}
}   // namespace f4m_140deece0

// @f4 0x140deecf0
namespace f4m_140deecf0 {
// External helper: reads a flag out of the object in the fourth argument.
void FUN_140f63240(void* a1, void* a2, bool a3, void* a4, int* out);

// The animation data channel layout this function needs: a pair of embedded objects, a cached
// result dword and an actor pointer.
struct Channel {
    void* unk00;
    void* unk08;
    void* unk10;
    int   result;
    void* actor;
};

int FUN_140deecf0(Channel* self, bool b)
{
    int value;
    FUN_140f63240(&self->actor, &self->unk10, b, self->actor, &value);
    return self->result = value;
}
}   // namespace f4m_140deecf0

// @f4 0x140deed30
namespace f4m_140deed30 {
extern "C" void FUN_140f633d0(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140deed30(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    FUN_140f633d0(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140deed30

// @f4 0x140deed80
namespace f4m_140deed80 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void FUN_140f62d20(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void FUN_140deed80(Object* object, uint8_t flag)
{
    float result;
    FUN_140f62d20(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace f4m_140deed80

// @f4 0x140deedd0
namespace f4m_140deedd0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void FUN_140f62fc0(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void FUN_140deedd0(Object* object, uint8_t flag)
{
    float result;
    FUN_140f62fc0(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace f4m_140deedd0

// @f4 0x140deee20
namespace f4m_140deee20 {
extern "C" void FUN_140f631e0(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140deee20(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    FUN_140f631e0(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140deee20

// @f4 0x140deee70
namespace f4m_140deee70 {
extern "C" void FUN_140f62ad0(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140deee70(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    FUN_140f62ad0(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140deee70

// @f4 0x140deeec0
namespace f4m_140deeec0 {
extern "C" void FUN_140f62cd0(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140deeec0(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    FUN_140f62cd0(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140deeec0

// @f4 0x140deef10
namespace f4m_140deef10 {
extern "C" void FUN_140f62b00(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void FUN_140deef10(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    FUN_140f62b00(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140deef10

// @f4 0x140deef60
namespace f4m_140deef60 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void FUN_140f627f0(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void FUN_140deef60(Object* object, uint8_t flag)
{
    float result;
    FUN_140f627f0(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace f4m_140deef60

// @f4 0x140deefb0
namespace f4m_140deefb0 {
struct Val { float v; };
struct Smoother_140deefb0
{
    char pad00[0x10];
    float state[2];         // 0x10
    Val val;          // 0x18
    char pad1c[4];
    char sub[0x28];         // 0x20
    void* source;           // 0x48
};

void FUN_140f63620(void* sub, void* state, uint8_t flag, void* source, float* result);

void FUN_140deefb0(Smoother_140deefb0* self, uint8_t flag)
{
    Val r;
    FUN_140f63620(self->sub, self->state, flag, self->source, &r.v);
    Val t; t.v = r.v;
    self->val = t;
}
}   // namespace f4m_140deefb0
