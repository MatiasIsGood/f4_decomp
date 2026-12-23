// src/f4staging/f4blk_142790000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"

// @f4 0x142791e50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142791e50 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult;
template <class T> struct ArrayElementDeleter {};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Visitor> BSContainer::ForEachResult ForEach(Visitor& visitor);

    void Clear(bool release) {
        if (this->QBuffer()) {
            if (release)
                this->Deallocate();
            size = 0;
        }
    }

    ~BSTArray() { Clear(true); }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& array, bool release) {
    BSContainer::ArrayElementDeleter<T> deleter;
    array.ForEach(deleter);
    array.Clear(release);
}

namespace BSScript { namespace UnlinkedTypes {
struct FunctionDebugInfo;
struct PropertyGroupInfo;
struct StructOrderInfo;

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct DebugInfo {
    int64_t SourceModificationTime;
    BSScrapArray<FunctionDebugInfo*> FunctionDebugInfoA;
    BSScrapArray<PropertyGroupInfo*> PropertyGroupInfoA;
    BSScrapArray<StructOrderInfo*> StructOrderInfoA;
    ~DebugInfo();
};

}}
using namespace BSScript::UnlinkedTypes;
template <> void ClearArray(BSTArray<PropertyGroupInfo*, BSScrapArrayAllocator>&, bool);
template <> void ClearArray(BSTArray<StructOrderInfo*, BSScrapArrayAllocator>&, bool);

// src: PC_PDB_2019 0x142791e50
DebugInfo::~DebugInfo() {
    ClearArray(FunctionDebugInfoA, true);
    ClearArray(PropertyGroupInfoA, true);
    ClearArray(StructOrderInfoA, true);
}
}   // namespace f4m_142791e50
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
