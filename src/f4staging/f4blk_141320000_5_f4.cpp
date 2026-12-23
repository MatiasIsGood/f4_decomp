// src/f4staging/f4blk_141320000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141325100
namespace f4m_141325100 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
struct BSIntrusiveRefCounted { long refCount; };
namespace BSScript {
class BoundScript;
}
extern void FUN_1426ff320(BSScript::BoundScript*);
namespace BSScript {
class BoundScript : public BSIntrusiveRefCounted {
    BSFixedString sType;
    unsigned eDiffType : 3;
    unsigned uiPropertyCount : 29;
public:
    ~BoundScript() { FUN_1426ff320(this); }
    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(ptr, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;
template<>
// src: PC_PDB_2019 0x141325100
void BSTArray<BoundScriptPtr, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BoundScriptPtr* first = static_cast<BoundScriptPtr*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BoundScriptPtr();
}
}   // namespace f4m_141325100
