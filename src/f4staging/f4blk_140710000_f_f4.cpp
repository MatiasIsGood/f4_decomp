// src/f4staging/f4blk_140710000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14071fa40
namespace f4m_14071fa40 {
// An object a package data owns and deletes through its virtual destructor.  src: reasoned
class PackageDataOwnedObject {
public:
    virtual ~PackageDataOwnedObject();
};

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESAmbushPackageData)
class TESAmbushPackageData : public TESPackageData {
public:
    virtual ~TESAmbushPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESAmbushPackageData vtable, then the TESPackageData base's)
TESAmbushPackageData::~TESAmbushPackageData()
{
    delete owned;
}
}   // namespace f4m_14071fa40

// @f4 0x14071ff90
namespace f4m_14071ff90 {
// The thread's current memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(NULL) {}

    T* pObject;
};

class BGSPackageDataNameMap;
class IProcedureTreeItem;
class TESPackage;

class BGSPackageDataList
{
public:
    BGSPackageDataList();

    char pad00[0x18];
};

class TESPackageData
{
public:
    virtual ~TESPackageData();
};

class TESCustomPackageData : public TESPackageData
{
public:
    TESCustomPackageData();
    virtual ~TESCustomPackageData();

    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap> spNameMap;
    TESPackage* pTemplateParent;
    uint16_t iVersion;
    bool bAlwaysRecheckConditions;
};

// src: PC_PDB_2019 0x14071ff90
TESCustomPackageData::TESCustomPackageData()
    : pProcedureTree(NULL), pTemplateParent(NULL), iVersion(0), bAlwaysRecheckConditions(false)
{
    MemoryContextScope kContext(0);
}
}   // namespace f4m_14071ff90
