// src/f4staging/f4blk_142750000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14275cb80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14275cb80 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    const char* pData;
    ~BSFixedString();
};

extern void FUN_1427696e0(void* apObject);

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject) {
        FUN_1427696e0(apObject);
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;

    ~BSTSmartPointer() {
        RefCount<T>::Release(pObject);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t count = this->size;
            if (count) {
                uint64_t remaining = count;
                do {
                    p->~T();
                    ++p;
                } while (--remaining);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSScript {
namespace Internal {
namespace {

struct ScriptNode {
    uint32_t uiRefCount;
    BSFixedString Name;
    BSTArray<BSTSmartPointer<ScriptNode> > Children;

    ~ScriptNode();
};

// src: PC_PDB_2019 0x14275cb80
ScriptNode::~ScriptNode() {}

}
}
}
}   // namespace f4m_14275cb80
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
