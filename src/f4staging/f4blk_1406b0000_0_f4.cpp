// src/f4staging/f4blk_1406b0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1406b0470
namespace f4m_1406b0470 {
class BSFixedString { public: BSFixedString(); const char* data; };
class IAIWorldLocationHandle { public: virtual ~IAIWorldLocationHandle(); };
class IPackageData { public: virtual ~IPackageData(); };
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
template<class Base> class BGSNamedPackageData : public Base {
public:
    uint64_t NameAndFlags;
    __forceinline BGSNamedPackageData() : NameAndFlags(1) { new(&NameAndFlags) BSFixedString; }
};
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
struct ObjectListArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ObjectListArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget> {
public:
    void* IterInterface;
    ObjectListArray Array;
    float fRadius;
    BGSPackageDataObjectList();
};
// src: PC_PDB_2019 0x1406b0470
BGSPackageDataObjectList::BGSPackageDataObjectList() : fRadius(0) { IterInterface = this; }
}   // namespace f4m_1406b0470
