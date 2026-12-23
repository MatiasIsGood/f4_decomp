// src/f4staging/f4blk_142760000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142763ea0
namespace f4m_142763ea0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();

namespace BSScript { class Stack; }
extern void FUN_142703a20(BSScript::Stack*) throw();

namespace BSScript {
class Stack {
    long refCount;
public:
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~Stack() { FUN_142703a20(this); }
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
};

}

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

namespace BSScript {
namespace Internal {
class IFuncCallQuery {
public:
    virtual ~IFuncCallQuery();
    long refCount;
    long DecRef() { return _InterlockedDecrement(&refCount); }
};

struct FunctionMessage {
    enum Type : int;
    Type eType;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;
    BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;
};
}
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x142763ea0
void BSTArray<BSScript::Internal::FunctionMessage, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    using BSScript::Internal::FunctionMessage;
    FunctionMessage* item = static_cast<FunctionMessage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        item[i].~FunctionMessage();
}
}   // namespace f4m_142763ea0
