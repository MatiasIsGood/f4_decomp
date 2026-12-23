// src/f4staging/f4blk_140e20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e20000
namespace f4m_140e20000 {
// src: RTTI
class BGSEquipSlot : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSEquipSlot; returns whether the read worked.
bool FUN_140e20000(Reader* reader, BGSEquipSlot** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSEquipSlot*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140e20000

// @f4 0x140e206e0
namespace f4m_140e206e0 {
void FUN_1402f7bf0(void* apThis);

void* FUN_140e206e0(void* apThis)
{
	FUN_1402f7bf0(apThis);
	return apThis;
}
}   // namespace f4m_140e206e0

// @f4 0x140e20700
namespace f4m_140e20700 {
void FUN_1402f7b50(void* apThis);

void* FUN_140e20700(void* apThis)
{
	FUN_1402f7b50(apThis);
	return apThis;
}
}   // namespace f4m_140e20700

// @f4 0x140e20a60
namespace f4m_140e20a60 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e20a60Functor {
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
        Unknown140e20a60Functor functor;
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

class UnknownEvent140e20a60;
class Unknown140e20a60;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140e20a60 {
public:
    virtual ~UnknownSink140e20a60();
    virtual int ProcessEvent(const UnknownEvent140e20a60* event, Unknown140e20a60* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140e20a60 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140e20a60*> sinks;
    BSTArray<UnknownSink140e20a60*> pendingRegisters;
    BSTArray<UnknownSink140e20a60*> pendingUnregisters;
    int8_t notifying;

    void FUN_140e20a60(const UnknownEvent140e20a60* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140e20a60::FUN_140e20a60(const UnknownEvent140e20a60* event)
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
}   // namespace f4m_140e20a60

// @f4 0x140e20ea0
namespace f4m_140e20ea0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140e20ea0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e20ea0

// @f4 0x140e20ef0
namespace f4m_140e20ef0 {
// Model database singleton pointer.
extern unsigned __int64 DAT_1458cd0a0;

// Force-loads a resource entry through the model database.  // src: PDB 1.10.155
extern void FUN_14000e040(void* database, void* entry);

struct ResourceEntryControl {
    volatile unsigned int Value;
};

struct ModelResourceEntry {
    char nameId[0xc];
    ResourceEntryControl Ctrl;
};

// Lambda closure that force-loads eligible model entries (ActorMediator).  // src: PDB 1.10.155
char FUN_140e20ef0(void* aHandle, ModelResourceEntry** aEntry)
{
    ModelResourceEntry* entry = *aEntry;
    unsigned __int64 instance = DAT_1458cd0a0;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        FUN_14000e040((void*)(instance + 0x100), entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace f4m_140e20ef0

// @f4 0x140e20f40
namespace f4m_140e20f40 {
extern const void* const DAT_142d41a18[];

// src: RTTI
struct ActorMediator
{
    const void* const* vtable; 
    uint64_t unk08;
    uint64_t unk10;
};

extern ActorMediator* DAT_145aa4710;

ActorMediator* FUN_140e20f40(ActorMediator* object)
{
    ActorMediator* self = (ActorMediator*)((uint8_t*)object + 8);
    if (self != 0)
        DAT_145aa4710 = (ActorMediator*)((uint8_t*)self - 8);
    else
        DAT_145aa4710 = 0;
    object->unk10 = 0;
    object->vtable = DAT_142d41a18;
    return object;
}
}   // namespace f4m_140e20f40

// @f4 0x140e20f90
namespace f4m_140e20f90 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145aa4710;
extern void* DAT_142c879f0[];

void FUN_140e20f90(Object* apThis)
{
	apThis->pVtable = DAT_142c879f0;
	DAT_145aa4710 = 0;
}
}   // namespace f4m_140e20f90

// @f4 0x140e20fb0
namespace f4m_140e20fb0 {
struct Context_140e20fb0;

struct ChildObject_140e20fb0
{
    uint8_t unk00[0x48];          
    uint8_t unk48;                
};

struct Record_140e20fb0
{
    void* unk00;                  
    ChildObject_140e20fb0* child; 
    uint8_t unk10[0x48];          
    uint32_t flags;               
};

bool FUN_14081cdb0(void* object);
bool FUN_140e21110(Context_140e20fb0* context, Record_140e20fb0* record);
bool FUN_140e211a0(Context_140e20fb0* context, Record_140e20fb0* record);
void FUN_140e24460(Record_140e20fb0* record);
void FUN_140e246e0(Record_140e20fb0* record, int flags);

bool FUN_140e20fb0(Context_140e20fb0* context, Record_140e20fb0* record)
{
    if (record->child != 0 && !FUN_14081cdb0(&record->child->unk48))
        return false;

    bool success = FUN_140e21110(context, record);
    if (success) {
        if ((record->flags & 1) != 0)
            record->flags = 2;
        else
            success = FUN_140e211a0(context, record);
    } else if ((record->flags & 1) == 0) {
        FUN_140e24460(record);
        FUN_140e246e0(record, 0);
    }

    return success;
}
}   // namespace f4m_140e20fb0
