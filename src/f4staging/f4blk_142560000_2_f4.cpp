// src/f4staging/f4blk_142560000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1425622d0
namespace f4m_1425622d0 {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

void FUN_141b10fd0(void* member);
void FUN_141b10d00(void* member);

// Pathing data source.  src: PC_PDB_2019 (class name)
class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04(uint32_t& value);
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10fd0(static_cast<Allocator*>(this));
        FUN_141b10d00(static_cast<BSTArrayBase*>(this));
    }
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    BSTArrayRefCounted() : refCount(0) {}

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();

    long refCount;
};

// src: PC_PDB_2019 (class name)
class BSPathingAvoidNode {
public:
    // src: PC_PDB_2019 0x1425196a0
    void Read(BSPathingStreamRead& stream);

private:
    // The fields are not identified yet.
    NiPoint3 unk00;
    NiPoint3 unk0C;
    NiPoint3 unk18;
};

// src: PC_PDB_2019 (class name)
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
    // src: PC_PDB_2019 0x140f56600
    bool SetSize(uint32_t count);
};

// src: PC_PDB_2019 (class name from callee symbols)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (template from callee symbols)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* object)
    {
        T* old = ptr;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            ptr = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return ptr; }

    T* ptr;
};

// src: PC_PDB_2019 (class name)
class BSPathingSearchAreaRestrictions {
public:
    // src: PC_PDB_2019 0x14256bcc0
    void Read(BSPathingStreamRead& stream);
};

// src: PC_PDB_2019 (class name)
class BSPathingRestrictions {
public:
    void Read(BSPathingStreamRead& stream);

    BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodes;
    BSPathingSearchAreaRestrictions searchArea;
};

// src: PC_PDB_2019 0x1425622d0
void BSPathingRestrictions::Read(BSPathingStreamRead& stream)
{
    uint32_t count = 0;
    stream.Unk04(count);
    if (count) {
        avoidNodes = new (MemoryManager::Instance().Allocate(sizeof(BSPathingAvoidNodeArray), 0, false)) BSPathingAvoidNodeArray();
        avoidNodes->SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            static_cast<BSPathingAvoidNode*>(avoidNodes->data)[i].Read(stream);
        }
    }
    searchArea.Read(stream);
}
}   // namespace f4m_1425622d0
