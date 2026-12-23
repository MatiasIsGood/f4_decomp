// src/f4staging/f4blk_140720000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407201d0
namespace f4m_1407201d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() throw() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned alignment, bool alignmentRequired) throw();
    void Deallocate(void* mem, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* storage, unsigned* state) throw();
};

class BSFixedString;
class TESForm {
public:
    virtual ~TESForm();
    char formFields[0x8];
    unsigned formFlags;
    bool GetFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
};

class BGSPackageDataList {
public:
    void Copy(const BGSPackageDataList& apSource) throw();
    void* data[3];
};

class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
    virtual void Copy(IProcedureTreeItem* apSource, TESForm* apOwner);
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void ResolveData(BGSPackageDataList* apData, bool abOwner);
    virtual const BSFixedString& GetTypeName() const;
};

template <class T> struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create() const;
};

extern void* FUN_1406bf210() throw();
extern const IBSTCreator<IProcedureTreeItem>* FUN_140708f40(void* self, const BSFixedString& arName) throw();

class BGSPackageDataNameMap {
public:
    BGSPackageDataNameMap() throw();
    ~BGSPackageDataNameMap() throw();
    void Copy(BGSPackageDataNameMap& arOtherMap) throw();
    static void* operator new(size_t size) throw() {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* mem) throw() {
        MemoryManager::GetSingleton().Deallocate(mem, false);
    }
    volatile long refCount;
    char mapData[0x1c];
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) throw();
    const BSTSmartPointer& operator=(T* apRhs) throw();
    __forceinline void reset() throw() {
        T* p = ptr;
        if (p) {
            ptr = 0;
            if (_InterlockedDecrement(&p->refCount) == 0)
                delete p;
        }
    }
    T* ptr;
};

class TESPackage;
class TESPackageData {
public:
    virtual ~TESPackageData();
};

class TESCustomPackageData : public TESPackageData {
public:
    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> spNameMap;
    TESPackage* pTemplateParent;
    unsigned short iVersion;
    bool bAlwaysRecheckConditions;
    virtual void Copy(TESPackageData* apCopy, TESForm* apOwner);
};

// src: PC_PDB_2019 0x1407201d0
void TESCustomPackageData::Copy(TESPackageData* apCopy, TESForm* apOwner)
{
    ScopedMemoryContext context(0x70);
    if (apCopy) {
        TESCustomPackageData* pCopy = static_cast<TESCustomPackageData*>(apCopy);
        pTemplateParent = pCopy->pTemplateParent;
        Data.Copy(pCopy->Data);
        if (pCopy->pProcedureTree) {
            pCopy->pProcedureTree->ResolveData(&pCopy->Data, false);
            if (pProcedureTree)
                delete pProcedureTree;
            const BSFixedString& name = pCopy->pProcedureTree->GetTypeName();
            IProcedureTreeItem* pItem = 0;
            const IBSTCreator<IProcedureTreeItem>* pCreator = FUN_140708f40(FUN_1406bf210(), name);
            if (pCreator)
                pItem = pCreator->Create();
            pProcedureTree = pItem;
            pItem->Copy(pCopy->pProcedureTree, apOwner);
        }
        if (pTemplateParent)
            spNameMap = pCopy->spNameMap;
        else {
            spNameMap.reset();
            if (pCopy->spNameMap.ptr) {
                spNameMap = new BGSPackageDataNameMap;
                spNameMap.ptr->Copy(*pCopy->spNameMap.ptr);
            }
        }
        iVersion = pCopy->iVersion;
        if (apOwner && apOwner->GetFlag(14) && pProcedureTree)
            pProcedureTree->ResolveData(&Data, true);
    }
}
}   // namespace f4m_1407201d0
