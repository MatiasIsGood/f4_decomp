// src/f4staging/f4blk_1424e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1424ee480
namespace f4m_1424ee480 {
class Target_1424ee480 {
public:
    virtual void Destroy(uint32_t flags) throw();
    long count;
};

bool FUN_1424ef1e0(Target_1424ee480* t, void* key) throw();

struct Array_1424ee480 {
    uint32_t capacityAndFlags;      // 0x10
    uint32_t pad14;
    uint64_t* data;                 // 0x18
    uint8_t pad20[8];
    uint32_t size;                  // 0x28

    uint64_t* Base() {
        if (capacityAndFlags & 0x80000000)
            return (uint64_t*)&data;
        return data;
    }
};

struct Owner_1424ee480 {
    uint8_t pad00[0x10];
    Array_1424ee480 array;

    bool FUN_1424ee480(void* key, Target_1424ee480** out);
};

bool Owner_1424ee480::FUN_1424ee480(void* key, Target_1424ee480** out)
{
    uint32_t n = array.size;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < n && found == 0xffffffff; ++i) {
        if (FUN_1424ef1e0((Target_1424ee480*)(array.Base()[i] & ~1ULL), key))
            found = i;
    }
    bool ok = found != 0xffffffff;
    if (ok) {
        Target_1424ee480* newVal = (Target_1424ee480*)(array.Base()[found] & ~1ULL);
        Target_1424ee480* old = *out;
        if (newVal != old) {
            if (newVal)
                _InterlockedIncrement(&newVal->count);
            *out = newVal;
            if (old && _InterlockedDecrement(&old->count) == 0)
                old->Destroy(1);
        }
    }
    return ok;
}
}   // namespace f4m_1424ee480

// @f4 0x1424ee570
namespace f4m_1424ee570 {
// An entry held by counted reference: the count follows the vtable and the first virtual function destroys it.
class CountedEntry {
public:
    virtual void Destroy(uint32_t flags);

    volatile long refCount;
};

bool FUN_1424ef1a0(CountedEntry* entry, void* key);

// A counted reference to an entry.
struct CountedEntryPointer {
    CountedEntryPointer& operator=(CountedEntry* newEntry)
    {
        CountedEntry* oldEntry = entry;
        if (newEntry != oldEntry) {
            if (newEntry) {
                _InterlockedIncrement(&newEntry->refCount);
            }
            entry = newEntry;
            if (oldEntry && _InterlockedDecrement(&oldEntry->refCount) == 0) {
                oldEntry->Destroy(1);
            }
        }
        return *this;
    }

    CountedEntry* entry;
};

// A small array of tagged entry pointers (bit 0 is a flag) that lives in place until it outgrows its inline slot.
struct TaggedEntryArray {
    uintptr_t* Data() { return (capacity & 0x80000000) ? reinterpret_cast<uintptr_t*>(&heapData) : heapData; }
    CountedEntry* operator[](uint32_t index)
    {
        return reinterpret_cast<CountedEntry*>(Data()[index] & ~static_cast<uintptr_t>(1));
    }

    uint32_t capacity;
    uint32_t unk04;
    uintptr_t* heapData;
    uint64_t unk10;
    uint32_t size;
};

struct EntryOwner {
    bool FUN_1424ee570(void* key, CountedEntryPointer* result);

    uint64_t unk00;
    uint64_t unk08;
    TaggedEntryArray entries;
};

// Finds the first entry that matches the key and, when there is one, stores a counted reference to it in `result`.
// Returns whether an entry matched.
bool EntryOwner::FUN_1424ee570(void* key, CountedEntryPointer* result)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = entries.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (FUN_1424ef1a0(entries[i], key)) {
            found = i;
        }
    }
    bool matched = found != 0xFFFFFFFF;
    if (matched) {
        *result = entries[found];
    }
    return matched;
}
}   // namespace f4m_1424ee570

// @f4 0x1424ee660
namespace f4m_1424ee660 {
class BSStringPool {
public:
    class Entry;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    uint32_t flags;
    union {
        T inlineItems[N];
        T* heapItems;
    };
    uint32_t count;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
};

class BSIntrusiveRefCounted {
public:
    long refCount;
};

extern "C" bool FUN_1424ef220(MovementAgent* agent, BSFixedString const& name);

class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted {
public:
    struct ActiveArbiterSmartPtr {
        uintptr_t tagged;
    };
    struct ActiveAgentSmartPtr {
        uintptr_t tagged;
    };

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;

    bool GetMovementAgent(BSFixedString const& arAgentIdentifier,
                          BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arRetAgent) const;
};

// src: PC_PDB_2019 0x1424ee660
bool MovementControllerAI::GetMovementAgent(BSFixedString const& arAgentIdentifier,
                                            BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arRetAgent) const
{
    uint32_t foundIndex = 0xffffffffu;
    uint32_t i = 0;
    const uint32_t count = this->spAgentsA.count;
    for (; i < count; ++i) {
        if (foundIndex != 0xffffffffu) {
            break;
        }
        const ActiveAgentSmartPtr* items = (this->spAgentsA.flags & 0x80000000) ? this->spAgentsA.inlineItems : this->spAgentsA.heapItems;
        MovementAgent* agent = reinterpret_cast<MovementAgent*>(items[i].tagged & ~static_cast<uintptr_t>(1));
        if (FUN_1424ef220(agent, arAgentIdentifier)) {
            foundIndex = i;
        }
    }

    const bool found = foundIndex != 0xffffffffu;
    if (found) {
        const ActiveAgentSmartPtr* items = (this->spAgentsA.flags & 0x80000000) ? this->spAgentsA.inlineItems : this->spAgentsA.heapItems;
        MovementAgent* newAgent = reinterpret_cast<MovementAgent*>(items[foundIndex].tagged & ~static_cast<uintptr_t>(1));
        MovementAgent* oldAgent = arRetAgent.pPtr;
        if (newAgent != oldAgent) {
            if (newAgent) {
                _InterlockedIncrement(&newAgent->refCount);
            }
            arRetAgent.pPtr = newAgent;
            if (oldAgent && _InterlockedDecrement(&oldAgent->refCount) == 0) {
                delete oldAgent;
            }
        }
    }
    return found;
}
}   // namespace f4m_1424ee660

// @f4 0x1424ee750
namespace f4m_1424ee750 {
class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
};

class IMovementArbiter : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementArbiter();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10(); // +0x50
    virtual void VFunc11(); // +0x58
    virtual void VFunc12(); // +0x60
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17(); // +0x88
};

class IMovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementAgent();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08(); // +0x40
    virtual void VFunc09(); // +0x48
    virtual void VFunc10(); // +0x50
};

template <class T>
class ActiveSmartPtr {
public:
    ~ActiveSmartPtr() {
        uiRaw &= ~static_cast<uintptr_t>(1);
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->uiRefCount) == 0) {
                delete p;
            }
        }
    }

    T* GetPointer() const {
        return reinterpret_cast<T*>(uiRaw & ~static_cast<uintptr_t>(1));
    }

    T* operator->() const {
        return GetPointer();
    }

    union {
        T* pObject;
        uintptr_t uiRaw;
    };
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetData() {
        return bLocal ? static_cast<void*>(kData.aLocal) : kData.pHeap;
    }

    union {
        void* pHeap;
        char aLocal[LocalSize];
    } kData;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T& operator[](uint32_t index) {
        return static_cast<T*>(this->GetData())[index];
    }

    void Clear() {
        if (this->GetData()) {
            uint32_t uiCount = size;
            T* pData = static_cast<T*>(this->GetData());
            for (uint32_t i = 0; i < uiCount; ++i) {
                pData[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted {
public:
    typedef ActiveSmartPtr<IMovementArbiter> ActiveArbiterSmartPtr;
    typedef ActiveSmartPtr<IMovementAgent> ActiveAgentSmartPtr;

private:
    void DestroyAllAgents();

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
};

// src: PC_PDB_2019 0x1424ee750
void MovementControllerAI::DestroyAllAgents() {
    for (uint32_t i = 0; i < spArbitersA.size; ++i) {
        spArbitersA[i]->VFunc17();
        spArbitersA[i]->VFunc10();
        spArbitersA[i]->VFunc11();
        spArbitersA[i]->VFunc12();
    }
    spArbitersA.Clear();

    for (uint32_t i = 0; i < spAgentsA.size; ++i) {
        spAgentsA[i]->VFunc08();
        spAgentsA[i]->VFunc09();
        spAgentsA[i]->VFunc10();
    }
    spAgentsA.Clear();
}
}   // namespace f4m_1424ee750

// @f4 0x1424ee970
namespace f4m_1424ee970 {
class MovementControllerAI;

void FUN_1424ee970(MovementControllerAI*)
{
}
}   // namespace f4m_1424ee970

// @f4 0x1424ee980
namespace f4m_1424ee980 {
class MovementControllerAI;

void FUN_1424ee980(MovementControllerAI*)
{
}
}   // namespace f4m_1424ee980
