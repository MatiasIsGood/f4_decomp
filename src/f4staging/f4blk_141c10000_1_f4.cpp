// src/f4staging/f4blk_141c10000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141c11b10
namespace f4m_141c11b10 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiControllerSequence : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x141c11b10
template <>
void NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<NiControllerSequence>(0)) {
                base[i] = NiPointer<NiControllerSequence>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<NiControllerSequence>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<NiControllerSequence> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<NiControllerSequence>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<NiControllerSequence> >::Deallocate(saved);
}
}   // namespace f4m_141c11b10

// @f4 0x141c11d00
namespace f4m_141c11d00 {
// MemoryManager::UpdateInitState (protected static).
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext {
    uint32_t value;
};

class NiCloningProcess;

class NiObject {
public:
    virtual ~NiObject();
};

class NiControllerSequence : public NiObject {
protected:
    NiControllerSequence();

public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiControllerSequence* pkDest, NiCloningProcess& kCloning);

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* memory);

    uint8_t unk08[0xb8 - 8];
};

// src: PC_PDB_2019 0x141c11d00
NiObject* NiControllerSequence::CreateClone(NiCloningProcess& kCloning)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x74;
    NiControllerSequence* pkClone = new NiControllerSequence;
    CopyMembers(pkClone, kCloning);
    DAT_146a8c9c0 = saved.value;
    return pkClone;
}
}   // namespace f4m_141c11d00
