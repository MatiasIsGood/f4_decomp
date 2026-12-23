#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <new>
#include <intrin.h>

class BGSSaveLoadStatsMap;
class BGSSaveLoadFormInfo;
class SavedFormData;
struct MiscSaveStat;

enum INITIAL_DATA_TYPE {};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

class BGSChangeFlags {
public:
    unsigned int iFlags;
};

class BGSUnloadedFormBuffer {
public:
    BGSUnloadedFormBuffer() {}
    BGSUnloadedFormBuffer(const BGSUnloadedFormBuffer& arOther) : pBuffer(0) { pBuffer = arOther.pBuffer; }
    BGSSaveLoadFormInfo* pBuffer;
};

class BGSFormChanges {
public:
    BGSFormChanges() {
        ChangeFlags.iFlags = 0;
        UnloadedFormBuffer.pBuffer = 0;
    }
    BGSChangeFlags ChangeFlags;
    BGSUnloadedFormBuffer UnloadedFormBuffer;
};

struct ReferenceInitialData {
    unsigned __int64 data[6];
};

class BGSSaveLoadBuffer {
public:
    char* pBuffer;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer();
    void SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion);
    unsigned int GetOverhead();
    unsigned int GetBufferSize() const { return iBufferPosition; }
    unsigned int iFormID;
    BGSChangeFlags ChangeFlags;
    unsigned char cVersion;
    TESForm* pForm;
};

struct FORM {
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
    unsigned int iVersionControl;
    unsigned short sFormVersion;
    unsigned short sVCVersion;
};

class TESFile {
public:
    TESFile* GetThreadSafeFile(unsigned int auiBufferSize);
    void TESRewind(bool getform);
    bool NextForm(bool abSkipIgnored);
    char header[0x29c];
    FORM m_currentform;
};

class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char aeType, unsigned int uiIndex);
    TESFile* GetCompiledFile(int index);
    bool ConstructObject(TESFile* pFile, bool abNoExistingForms, TESForm* apOldForm, bool abIgnoreMissingLastLoadedCell);
    bool IsFormIDCreated(unsigned int aiFormID);
};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apSaveGameBuffer, TESForm* apForm, BGSChangeFlags aiChangeFlags);
    static INITIAL_DATA_TYPE GetInitialDataType(unsigned int aiFormID, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags);
    static unsigned int LoadInitialDataStruct(const BGSUnloadedFormBuffer& arUnloadedFormBuffer, INITIAL_DATA_TYPE aeType, void* apInitialDataBuffer);
    static TESForm* CreateReference(unsigned int aiFormID, ReferenceInitialData* apReferenceInitialData, TESForm* apPreExistingForm);
};

class BGSSaveLoadGlobalData {
public:
    static bool SaveGlobalData(unsigned int auiGlobalDataType, BGSSaveGameBuffer* apSaveGameBuffer);
};

struct FORM_ENUM_STRING {
    ENUM_FORM_ID eFormID;
    const char* pFormString;
    unsigned int uiFormCode;
};

class ScrapHeap {
public:
    void* Allocate(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    void Deallocate(void* apMemory);
};

struct BSTScatterTableSentinel;
extern BSTScatterTableSentinel DAT_14378a010;

struct BSTScatterTableDefaultKVStorage {};

template <class K> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& aKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }
};

template <class K, class V, class S> struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& aKey, const V& aValue, BSTScatterTableEntry* apNext) : key(aKey), value(aValue), pNext(apNext) {}
    void Init(const K& aKey, const V& aValue, BSTScatterTableEntry* apNext) { new (this) BSTScatterTableEntry(aKey, aValue, apNext); }
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class T> class BSTScatterTableHeapAllocator {
public:
    unsigned __int64 uiPad;
    T* pEntries;
};

template <class T> class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}
    T* Allocate(unsigned int auiCount) { return static_cast<T*>(pHeap->Allocate(static_cast<unsigned __int64>(auiCount) * sizeof(T), 16)); }
    void Deallocate(T* apEntries) { pHeap->Deallocate(apEntries); }
    ScrapHeap* pHeap;
    T* pEntries;
};

template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {
    typedef K KeyType;
    typedef V ValueType;
    typedef H HashPolicy;
    typedef A AllocatorType;
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

template <class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;
    struct NoOpPreviousValueFunctor {};

    BSTScatterTableKernel() {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pEOL = reinterpret_cast<EntryType*>(&DAT_14378a010);
    }

    static unsigned int Hash(const KeyType& aKey) { return Traits::HashPolicy::Hash(aKey); }

    static void NoOpFunctor(const KeyType&, const ValueType&) {}

    template <class Functor>
    void DestroyEntries(EntryType* apTable, unsigned int auiSize, const Functor& arFunctor) {
        while (auiSize--) {
            if (apTable->pNext) {
                arFunctor(apTable->key, apTable->value);
                apTable->pNext = 0;
            }
            ++apTable;
        }
    }

    EntryType* GetNewEntry(EntryType* apTable) {
        EntryType* pEntry = 0;
        if (uiFree) {
            do {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                if (!apTable[uiLastFree].pNext)
                    pEntry = &apTable[uiLastFree];
            } while (!pEntry);
            --uiFree;
        }
        return pEntry;
    }

    template <class Functor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, Functor& arPreviousValueHandler) {
        if (!apTable)
            return false;
        EntryType* pTarget = &apTable[auiHashValue & (uiSize - 1)];
        if (!pTarget->pNext) {
            pTarget->Init(aKey, aValue, pEOL);
            --uiFree;
            return true;
        }
        for (EntryType* pEntry = pTarget; pEntry != pEOL; pEntry = pEntry->pNext) {
            if (pEntry->key == aKey) {
                pEntry->value = aValue;
                return true;
            }
        }
        EntryType* pNewEntry = GetNewEntry(apTable);
        if (!pNewEntry)
            return false;
        EntryType* pHome = &apTable[Hash(pTarget->key) & (uiSize - 1)];
        if (pHome == pTarget) {
            pNewEntry->Init(aKey, aValue, pTarget->pNext);
            pTarget->pNext = pNewEntry;
        } else {
            while (pHome->pNext != pTarget)
                pHome = pHome->pNext;
            memcpy_s(pNewEntry, sizeof(EntryType), pTarget, sizeof(EntryType));
            pHome->pNext = pNewEntry;
            pTarget->Init(aKey, aValue, pEOL);
        }
        return true;
    }

    bool SetAt(EntryType* apTable, unsigned int auiHashValue, EntryType* apSource) {
        if (!apTable)
            return false;
        EntryType* pTarget = &apTable[auiHashValue & (uiSize - 1)];
        if (!pTarget->pNext) {
            memcpy_s(pTarget, sizeof(EntryType), apSource, sizeof(EntryType));
            pTarget->pNext = pEOL;
            --uiFree;
            return true;
        }
        EntryType* pNewEntry = GetNewEntry(apTable);
        EntryType* pHome = &apTable[Hash(pTarget->key) & (uiSize - 1)];
        if (pHome == pTarget) {
            memcpy_s(pNewEntry, sizeof(EntryType), apSource, sizeof(EntryType));
            pNewEntry->pNext = pTarget->pNext;
            pTarget->pNext = pNewEntry;
        } else {
            while (pHome->pNext != pTarget)
                pHome = pHome->pNext;
            memcpy_s(pNewEntry, sizeof(EntryType), pTarget, sizeof(EntryType));
            pHome->pNext = pNewEntry;
            memcpy_s(pTarget, sizeof(EntryType), apSource, sizeof(EntryType));
            pTarget->pNext = pEOL;
        }
        return true;
    }

    unsigned int uiPolicy;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pEOL;
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    struct Iterator {
        Iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator++() {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        EntryType* pEntry;
        EntryType* pEnd;
    };

    __forceinline const EntryType* Find(const KeyType& aKey) const {
        unsigned int uiHash = Hash(aKey);
        const EntryType* pFound = 0;
        if (this->pEntries) {
            const EntryType* pEntry = &this->pEntries[uiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pEOL);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const KeyType& aKey, ValueType& arValue) const {
        const EntryType* pFound = Find(aKey);
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    __forceinline void SetAt(const KeyType& aKey, const ValueType& aValue) {
        unsigned int uiHash = Hash(aKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->pEntries, uiHash, aKey, aValue, functor))
            Rehash();
    }

    __forceinline void RemoveAt(const KeyType& aKey) {
        unsigned int uiHash = Hash(aKey);
        if (!this->pEntries)
            return;
        EntryType* pEntry = &this->pEntries[uiHash & (this->uiSize - 1)];
        if (!pEntry->pNext)
            return;
        EntryType* pPrevious = 0;
        do {
            if (pEntry->key == aKey) {
                EntryType* pNext = pEntry->pNext;
                if (pNext == this->pEOL) {
                    if (pPrevious)
                        pPrevious->pNext = this->pEOL;
                    pEntry->pNext = 0;
                } else {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                    pNext->pNext = 0;
                }
                ++this->uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != this->pEOL);
    }

    __forceinline Iterator begin() {
        EntryType* pFirst = 0;
        EntryType* pLast = 0;
        if (this->pEntries) {
            pFirst = this->pEntries;
            pLast = this->pEntries + this->uiSize;
            bool bFound = false;
            while (!bFound && pFirst < pLast) {
                if (pFirst->pNext)
                    bFound = true;
                else
                    ++pFirst;
            }
        }
        return Iterator(pFirst, pLast);
    }
    EntryType* end() { return this->pEntries ? this->pEntries + this->uiSize : 0; }

    template <class Functor>
    __forceinline void ForEach(Functor& arFunctor) {
        Iterator it = begin();
        EntryType* pEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it.pEntry != pEnd && eResult == BSContainer::kContinue) {
            eResult = arFunctor(it.pEntry->key, it.pEntry->value);
            ++it;
        }
    }

protected:
    BSTScatterTableBase() {}
    ~BSTScatterTableBase();

private:
    void Rehash() {
        unsigned int uiOldSize = this->uiSize;
        EntryType* pOldEntries = this->pEntries;
        unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
        EntryType* pNewEntries = this->Allocate(uiNewSize);
        this->uiSize = uiNewSize;
        this->uiFree = uiNewSize;
        this->pEntries = pNewEntries;
        this->uiLastFree = uiNewSize;
        if (pNewEntries) {
            for (unsigned int i = uiNewSize; i; --i, ++pNewEntries)
                pNewEntries->pNext = 0;
        }
        if (pOldEntries) {
            EntryType* pEntry = pOldEntries;
            for (unsigned int i = uiOldSize; i; --i, ++pEntry) {
                if (pEntry->pNext)
                    BSTScatterTableKernel<Traits>::SetAt(this->pEntries, Hash(pEntry->key), pEntry);
            }
            this->Deallocate(pOldEntries);
        }
    }
};

template <class Traits> BSTScatterTableBase<Traits>::~BSTScatterTableBase() {
    EntryType* pEntry = this->pEntries;
    if (pEntry) {
        this->DestroyEntries(pEntry, this->uiSize, &BSTScatterTableKernel<Traits>::NoOpFunctor);
        this->Deallocate(this->pEntries);
        this->uiSize = 0;
        this->uiFree = 0;
        this->pEntries = 0;
    } else {
        this->uiSize = 0;
        this->uiFree = 0;
    }
    this->uiLastFree = 0;
}

template <class Traits> class BSTScatterTable : public BSTScatterTableBase<Traits> {
public:
    BSTScatterTable() {}
    ~BSTScatterTable() {}
};

typedef BSTScatterTableEntry<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage> FormChangesEntry;
typedef BSTScatterTable<BSTScatterTableTraits<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                                              BSTScatterTableHeapAllocator<FormChangesEntry>, 8> >
    HeapFormChangesTable;
typedef BSTScatterTable<BSTScatterTableTraits<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                                              BSTScatterTableScrapAllocator<FormChangesEntry>, 8> >
    ScrapFormChangesTable;

struct ScrapFormChangesMap {
    unsigned __int64 uiHashPolicy;
    ScrapFormChangesTable table;
};

class BGSSaveLoadChangesMap {
public:
    unsigned __int64 uiHashPolicy;
    HeapFormChangesTable table;
};

class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* apForm);
    void InitForms(bool abLoadModels);
    char header[0x350];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    unsigned int iGlobalFlags;
};

template <class TKEY, class TVAL> class NiTMapItem;

template <class TKEY, class TVAL> class NiTMap {
public:
    virtual ~NiTMap();
    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
    unsigned int m_uiCount;
};

class BSFile;

class BGSSaveLoadStatsMap : public NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> {
protected:
    void BuildStatsMap();
    void AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges);
    void AddMiscSaveStat(const char* apName, unsigned int aiSize, unsigned int aiDebugOverhead);
    unsigned int GetCompressedSize(const BGSSaveFormBuffer& arSaveFormBuffer);
    void AddForm(unsigned int aiFormID, TESForm* apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags, unsigned int aiSize,
                 unsigned int auiCompressedSize, unsigned int aiOverhead, unsigned int aiDebugOverhead, unsigned char acVersion, bool abUnloaded);

public:
    bool QOutputUnloadedForms() const { return ((uiOutputStats >> 1) & 1) != 0; }

    BSSimpleList<MiscSaveStat*> MiscSaveStats;
    BSFile* pFile;
    unsigned int uiOutputStats;
};

namespace BGSSaveLoadGameUtil {
    struct BuildStatsFunctor {
        BuildStatsFunctor(BGSSaveLoadStatsMap* apStatsMap, BGSSaveFormBuffer* apSaveFormBuffer) : pStatsMap(apStatsMap), pSaveFormBuffer(apSaveFormBuffer) {}
        BSContainer::ForEachResult operator()(unsigned int aiFormID, const BGSFormChanges& arChanges) const;
        BGSSaveLoadStatsMap* pStatsMap;
        BGSSaveFormBuffer* pSaveFormBuffer;
    };

    struct UnloadedFormsFunctor {
        BSContainer::ForEachResult operator()(unsigned int aiFormID, const BGSFormChanges& arChanges) {
            if (arChanges.UnloadedFormBuffer.pBuffer)
                UnloadedForms.table.SetAt(aiFormID, arChanges);
            return BSContainer::kContinue;
        }
        ScrapFormChangesMap UnloadedForms;
    };
}

class TESObjectCELL;
class HandleManager;

class ExtraDataList {
public:
    void SetPersistentCell(TESObjectCELL* apCell);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long uiRefCount;
};

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static void Destroy(const BSPointerHandle<T>& aHandle);
};

template <class T> class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    char referenceData[0xd0];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetPersistentCell() const;
};

class BGSSaveLoadManager {
public:
    unsigned char GetMinorVersion();
};

extern void FUN_140154060(TESForm* self, bool abValue);
extern TESForm* FUN_140152c90(unsigned int aiSearchID);
extern void FUN_140152bc0(TESForm* self);

extern BGSSaveLoadGame* DAT_145a73360;
extern TESDataHandler* DAT_1458cf080;
extern TESForm* DAT_1458d3078;
extern FORM_ENUM_STRING DAT_1436d67d0[];
extern unsigned int DAT_143789f10[];
extern unsigned int DAT_145a73690;
extern const char* DAT_1437898c0[];
extern const char* DAT_143789920[];
extern const char* DAT_1437899b0[];
extern BGSSaveLoadManager* DAT_145a735c8;
extern __declspec(thread) bool DAT_146a8c6f9;

inline ENUM_FORM_ID GetSavedFormType(const BGSSaveLoadFormInfo* apFormInfo) {
    unsigned char cType = *reinterpret_cast<const unsigned char*>(apFormInfo) & 0x3f;
    return static_cast<ENUM_FORM_ID>(cType < DAT_145a73690 ? DAT_143789f10[cType] : 0);
}

inline const char* GetGlobalDataName(unsigned int auiGlobalDataType) {
    if (auiGlobalDataType >= 1000)
        return DAT_1437899b0[auiGlobalDataType - 1000];
    if (auiGlobalDataType >= 100)
        return DAT_143789920[auiGlobalDataType - 100];
    return DAT_1437898c0[auiGlobalDataType];
}

inline unsigned int GetFormID(const TESForm* apForm) { return apForm->iFormID; }
inline ENUM_FORM_ID GetFormType(const TESForm* apForm) { return static_cast<ENUM_FORM_ID>(apForm->cFormType); }

// Q14: this sibling from the same source file is written inline here only so that its body is visible to the caller.
inline void BGSSaveLoadStatsMap::AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges) {
    TESObjectREFR* pRef = apForm->IsReference();
    if (pRef) {
        FUN_140154060(pRef, true);
        pRef->spExtraList->SetPersistentCell(static_cast<TESWorldSpace*>(DAT_1458cf080->GetFormOfTypeAtIndex(0x4a, 0))->GetPersistentCell());
    }
    DAT_145a73360->LoadForm(apForm);
    DAT_145a73360->InitForms(false);
    BGSSaveFormBuffer saveFormBuffer;
    BGSChangeFlags changeFlags = arChanges.ChangeFlags;
    saveFormBuffer.iBufferPosition = 0;
    saveFormBuffer.SetHeader(GetFormID(apForm), changeFlags, GetFormType(apForm), DAT_145a735c8->GetMinorVersion());
    saveFormBuffer.pForm = apForm;
    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, apForm, changeFlags);
    apForm->SaveGame(&saveFormBuffer);
    unsigned int uiCompressedSize = GetCompressedSize(saveFormBuffer);
    AddForm(GetFormID(apForm), apForm, GetFormType(apForm), arChanges.ChangeFlags, saveFormBuffer.GetBufferSize(), uiCompressedSize,
            saveFormBuffer.GetOverhead(), 0, saveFormBuffer.cVersion, true);
    if (pRef) {
        pRef->IncRefCount();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pRef->GetHandle());
    }
}

// src: PC_PDB_2019 0x140d002c0
void BGSSaveLoadStatsMap::BuildStatsMap() {
    BGSSaveFormBuffer saveFormBuffer;

    if (uiOutputStats & 1) {
        BGSSaveLoadGameUtil::BuildStatsFunctor buildStatsFunctor(this, &saveFormBuffer);
        DAT_145a73360->pChangesMap->table.ForEach(buildStatsFunctor);
    }

    if (QOutputUnloadedForms()) {
        BGSSaveLoadGameUtil::UnloadedFormsFunctor unloadedFormsFunctor;
        DAT_145a73360->pChangesMap->table.ForEach(unloadedFormsFunctor);

        DAT_146a8c6f9 = true;
        TESFile* pMasterFile = DAT_1458cf080->GetCompiledFile(0)->GetThreadSafeFile(0x4000);
        pMasterFile->TESRewind(true);
        DAT_1458d3078 = 0;
        while (pMasterFile->NextForm(true)) {
            unsigned int iFormID = pMasterFile->m_currentform.iFormID;
            BGSFormChanges changes;
            if (unloadedFormsFunctor.UnloadedForms.table.GetAt(iFormID, changes)) {
                DAT_1458cf080->ConstructObject(pMasterFile, true, 0, true);
                TESForm* pForm = FUN_140152c90(iFormID);
                DAT_145a73360->iGlobalFlags |= 2;
                FUN_140152bc0(pForm);
                DAT_145a73360->iGlobalFlags &= ~2;
                AddUnloadedForm(pForm, changes);
                unloadedFormsFunctor.UnloadedForms.table.RemoveAt(iFormID);
            } else if (pMasterFile->m_currentform.form == DAT_1436d67d0[74].uiFormCode) {
                DAT_1458d3078 = FUN_140152c90(pMasterFile->m_currentform.iFormID);
            }
        }
        DAT_146a8c6f9 = false;

        for (ScrapFormChangesTable::Iterator it = unloadedFormsFunctor.UnloadedForms.table.begin(); it.pEntry != unloadedFormsFunctor.UnloadedForms.table.end(); ++it) {
            unsigned int iFormID = 0;
            BGSFormChanges changes;
            if (it.pEntry) {
                iFormID = it.pEntry->key;
                changes = it.pEntry->value;
            }
            if (DAT_1458cf080->IsFormIDCreated(iFormID)) {
                ReferenceInitialData refData;
                INITIAL_DATA_TYPE eType = BGSSaveLoadInitialData::GetInitialDataType(
                    iFormID, GetSavedFormType(changes.UnloadedFormBuffer.pBuffer), changes.ChangeFlags);
                BGSSaveLoadInitialData::LoadInitialDataStruct(changes.UnloadedFormBuffer, eType, &refData);
                TESForm* pForm = BGSSaveLoadInitialData::CreateReference(iFormID, &refData, 0);
                if (pForm)
                    AddUnloadedForm(pForm, changes);
            }
        }
    }

    for (unsigned int i = 0; i < 12; ++i) {
        saveFormBuffer.iBufferPosition = 0;
        if (BGSSaveLoadGlobalData::SaveGlobalData(i, &saveFormBuffer))
            AddMiscSaveStat(GetGlobalDataName(i), saveFormBuffer.iBufferPosition, 0);
    }
    for (unsigned int i = 1000; i < 1008; ++i) {
        saveFormBuffer.iBufferPosition = 0;
        if (BGSSaveLoadGlobalData::SaveGlobalData(i, &saveFormBuffer))
            AddMiscSaveStat(GetGlobalDataName(i), saveFormBuffer.iBufferPosition, 0);
    }
}
