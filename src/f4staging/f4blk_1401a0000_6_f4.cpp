// src/f4staging/f4blk_1401a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401a6dc0
namespace f4m_1401a6dc0 {
enum EXTRA_DATA_TYPE
{
};

class TESBoundObject;

// src: modding community (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void FUN_141b10930();   // LockForRead
    void FUN_141b10bf0();   // UnlockForRead
};

// src: modding community (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock* lock;
};

// src: modding community (BaseExtraList)
class BaseExtraList
{
public:
    bool FUN_140080710(uint8_t type) const;   // HasType

    void* head;      // 00
    void* tail;      // 08
    void* flags;     // 10
};

// src: modding community (ExtraDataList)
class ExtraDataList
{
public:
    bool HasType(EXTRA_DATA_TYPE type) const
    {
        BSAutoReadLock locker(&extraRWLock);
        return baseExtras.FUN_140080710((uint8_t)type);
    }

    void* vtable;                           // 00
    BaseExtraList baseExtras;               // 08
    mutable BSReadWriteLock extraRWLock;    // 20
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

class BGSInventoryItem
{
public:
    // src: PDB (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        void* vtable;                             // 00
        uint32_t refCount;                        // 08
        BSTSmartPointer<Stack> spNextStack;       // 10
        BSTSmartPointer<ExtraDataList> spExtra;   // 18
    };

    bool HasExtra(unsigned int auiStackID, EXTRA_DATA_TYPE aeExtra) const;

    TESBoundObject* pObject;               // 00
    BSTSmartPointer<Stack> spStackData;    // 08
};

// src: PC_PDB_2019 0x1401a6dc0
bool BGSInventoryItem::HasExtra(unsigned int auiStackID, EXTRA_DATA_TYPE aeExtra) const
{
    Stack* stack = spStackData.get();
    while (stack && auiStackID-- != 0)
        stack = stack->spNextStack.get();
    if (stack && stack->spExtra->HasType(aeExtra))
        return true;
    return false;
}
}   // namespace f4m_1401a6dc0

// @f4 0x1401a6fd0
namespace f4m_1401a6fd0 {
void* AllocateDefaultAlignedBytes(size_t size);

// A reference count kept inside the object.  src: modding community (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;
};

// A counted reference to an intrusively counted object.  src: modding community (BSTSmartPointer)
template <class T>
struct BSTSmartPointer {
    BSTSmartPointer() : pointer(0) {}
    explicit BSTSmartPointer(T* object) : pointer(object)
    {
        if (pointer) {
            pointer->IncRef();
        }
    }

    BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object) {
                object->IncRef();
            }
            pointer = object;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* pointer;
};

// The extra data of one stack.  src: RTTI (ExtraDataList)
struct ExtraDataList : BSIntrusiveRefCounted {
};

// Instance data shared by items.  src: RTTI (TBO_InstanceData)
struct TBO_InstanceData {
    virtual ~TBO_InstanceData();

    BSIntrusiveRefCounted counter;
};

struct TESBoundObject;

// An object with its instance data; only released here.  src: modding community (BGSObjectInstance)
struct BGSObjectInstance {
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->counter.DecRef() == 0) {
            delete data;
        }
    }

    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};

BGSObjectInstance* FUN_1402f7b50(BGSObjectInstance* instance, TESBoundObject* object, TBO_InstanceData* data);
TBO_InstanceData* FUN_14008a430(ExtraDataList* extra);
uint32_t FUN_14013f710(BGSObjectInstance* instance, void* actor);
bool FUN_1400828b0(ExtraDataList* extra, ExtraDataList* other);

// An item in an inventory.  src: RTTI (BGSInventoryItem)
struct BGSInventoryItem {
    // A run of identical items sharing extra data.  src: RTTI (BGSInventoryItem::Stack)
    struct Stack : BSIntrusiveRefCounted {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }

        Stack(ExtraDataList* extraList, uint32_t stackCount, uint16_t stackFlags) :
            extra(extraList),
            count(stackCount),
            flags(stackFlags)
        {
        }
        virtual ~Stack();

        bool GetFlag(uint32_t bit) const { return (flags >> bit) & 1; }

        BSTSmartPointer<Stack> next;
        BSTSmartPointer<ExtraDataList> extra;
        uint32_t count;
        uint16_t flags;
    };

    Stack* FindStack(ExtraDataList* extra) const
    {
        Stack* stack = stacks;
        while (extra && stack && FUN_1400828b0(extra, stack->extra.pointer)) {
            stack = stack->next.pointer;
        }
        return stack;
    }

    void FUN_1401a6fd0(bool set, ExtraDataList* extra, void* actor, uint32_t count, bool marked, bool force);

    TESBoundObject* object;
    Stack* stacks;
};

void FUN_1401a7ca0(BGSInventoryItem* item);

// Sets or clears the slot bit on the stack that holds extra; when setting it on part of a stack, splits off the rest.
void BGSInventoryItem::FUN_1401a6fd0(bool set, ExtraDataList* extra, void* actor, uint32_t count, bool marked, bool force)
{
    Stack* stack = FindStack(extra);
    if (!stack) {
        return;
    }
    if (!force && stack->GetFlag(3)) {
        return;
    }
    uint16_t oldFlags = stack->flags;
    uint32_t slot;
    {
        BGSObjectInstance instance;
        slot = FUN_14013f710(FUN_1402f7b50(&instance, object, FUN_14008a430(stack->extra.pointer)), actor);
    }
    if (slot >= 3) {
        slot = 0;
    }
    uint16_t bit = static_cast<uint16_t>(1 << slot);
    if (set) {
        stack->flags |= bit;
    } else {
        stack->flags &= ~bit;
    }
    if (marked) {
        stack->flags |= 8;
    } else {
        stack->flags &= ~8;
    }
    if (set) {
        uint32_t total = stack->count;
        if (count < total) {
            uint32_t rest = total - count;
            stack->count = count;
            while (stack->next.pointer) {
                stack = stack->next.pointer;
            }
            stack->next = new Stack(extra, rest, oldFlags);
        }
    }
    FUN_1401a7ca0(this);
}
}   // namespace f4m_1401a6fd0
