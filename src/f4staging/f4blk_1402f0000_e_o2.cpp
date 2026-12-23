// src/f4staging/f4blk_1402f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1402fe850
namespace f4m_1402fe850 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int32_t fileType) throw();
};

class BGSStaticCollection : public TESForm
{
public:
    void BuildCreatedNIFName(char* apFilename, unsigned int aiMaxSize);

    uint8_t pad08[0x14];
    uint32_t formId;
};

extern "C" bool FUN_140131f80(TESFile* file) throw();
extern "C" int FUN_1400431d0(char* dst, size_t maxSize, const char* format, ...);

extern char DAT_142c59088[];
extern char DAT_142c734f8[];

// src: PC_PDB_2019 0x1402fe850
void BGSStaticCollection::BuildCreatedNIFName(char* apFilename, unsigned int aiMaxSize)
{
    TESFile* file = GetFile(0);
    const char* fileName;
    unsigned int mask;
    if (file) {
        fileName = (const char*)file + 0x70;
        if (FUN_140131f80(file)) {
            mask = 0xfff;
            goto format;
        }
    }
    else {
        fileName = &DAT_142c59088[0];
    }
    mask = 0xffffff;
format:
    FUN_1400431d0(apFilename, aiMaxSize, &DAT_142c734f8[0], fileName, formId & mask);
}
}   // namespace f4m_1402fe850

// @f4 0x1402fe8f0
namespace f4m_1402fe8f0 {
// Files one loaded static-collection entry list under its resolved base object;
// lists whose base object no longer exists are destroyed and freed.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uintptr_t>(kKey), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    template <class> friend class BSTScatterTableKernel;

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Out-of-line template body so same-TU IPA matches the game's BSTHashMap.h header.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex) const;
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESBoundObject : public TESForm
{
};

class BGSStaticCollection : public TESBoundObject
{
public:
    struct REF_COL_DATA
    {
        char cPad00[0x1c];
    };

    char cPad008[0xa0];
    BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*>* pDataMap;    // 0xa8
};

class RefColDataList : public BSSimpleList<BGSStaticCollection::REF_COL_DATA>
{
public:
    void FUN_140302120();   // ~BSSimpleList<BGSStaticCollection::REF_COL_DATA>
};

// src: reasoned (BGSStaticCollection::InitItem ForEach functor for loaded REF_COL_DATA lists)
struct LoadRefColDataFunctor
{
    BSContainer::ForEachResult operator()(TESBoundObject* apObjectKey, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList);

    BGSStaticCollection* pCollection;
};

BSContainer::ForEachResult LoadRefColDataFunctor::operator()(TESBoundObject* apObjectKey, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList)
{
    unsigned int uiFormID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apObjectKey));
    TESForm::AddCompileIndex(uiFormID, pCollection->GetFile(-1));
    TESBoundObject* pObject = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(uiFormID));
    if (pObject)
    {
        pCollection->pDataMap->SetAt(pObject, apList);
    }
    else if (apList)
    {
        static_cast<RefColDataList*>(apList)->FUN_140302120();
        MemoryManager::Instance().Deallocate(apList, false);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1402fe8f0

// @f4 0x1402fea50
namespace f4m_1402fea50 {
// A reference-counted object: the count at +0x08, the release slot at +0x08.
// src: reasoned name
class RefObject {
public:
    virtual void slot0();      // +0x00
    virtual void DeleteThis(); // +0x08
    long m_iRefCount;          // +0x08
};

// A raw pointer slot.  src: reasoned name
struct NiPointer {
    RefObject* m_pObject;   // +0x00
};

// The lookup source: the table at +0x00 and two bytes at +0x08/+0x09.
// src: reasoned name
struct LookupSource {
    void* m_pTable0;    // +0x00
    uint8_t m_uc8;      // +0x08
    uint8_t m_uc9;      // +0x09
};

// Looks the object up.  src: traced callee
extern "C" RefObject* FUN_1402fe090(void* pTable, uint8_t uc9, uint8_t uc8);

// Stores the looked-up object into the slot, keeping the reference counts.
// src: reasoned name
void FUN_1402fea50(LookupSource* self, NiPointer* pOut)
{
    RefObject* pNew = FUN_1402fe090(self->m_pTable0, self->m_uc9, self->m_uc8);

    RefObject* pOld = pOut->m_pObject;
    if (pOld != pNew)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->m_iRefCount);
        pOut->m_pObject = pNew;

        if (pOld != NULL &&
            _InterlockedDecrement(&pOld->m_iRefCount) == 0)
            pOld->DeleteThis();
    }
}
}   // namespace f4m_1402fea50

// @f4 0x1402fead0
namespace f4m_1402fead0 {
struct ModelCache;
struct ModelCacheOwner;

class TESBoundObject
{
public:
    virtual ~TESBoundObject();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint64_t reserved20[9];
};

class TESModel
{
public:
    virtual ~TESModel();

    const char* modelPath;
};

// Bound object of form type 0x24, which keeps its model right after the bound-object data.
class ModelledObject : public TESBoundObject
{
public:
    TESModel model;
};

ModelCache** FUN_1403032d0(ModelCacheOwner* owner);
void FUN_1401376b0(ModelCache* cache, TESModel* model, void* request);

// Visitor that queues the model of every visited object.
struct ModelVisitor
{
    ModelCacheOwner* owner;
    void* request;

    uint32_t FUN_1402fead0(TESBoundObject* object);
};

// Returns 1 so that the visit continues.
uint32_t ModelVisitor::FUN_1402fead0(TESBoundObject* object)
{
    TESModel* model;
    if (object->formType == 0x24)
    {
        model = &static_cast<ModelledObject*>(object)->model;
    }
    else
    {
        model = dynamic_cast<TESModel*>(object);
    }
    if (model)
    {
        FUN_1401376b0(*FUN_1403032d0(owner), model, request);
    }
    return 1;
}
}   // namespace f4m_1402fead0
