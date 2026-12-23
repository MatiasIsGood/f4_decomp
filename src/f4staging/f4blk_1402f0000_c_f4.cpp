// src/f4staging/f4blk_1402f0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402fce40
namespace f4m_1402fce40 {
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

int FUN_1400431d0(char* apBuffer, size_t auiSize, const char* apFormat, ...);

class TESFile {
public:
    bool GetSmallFile() const;

    char pad00[0x70];
    char cFileName[0x104];
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

extern char DAT_1436e25e0[];

template <class Key, class Value>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    class iterator {
    public:
        iterator(Entry* apTable, uint32_t auiSize) : pCur(0), pEnd(0)
        {
            if (apTable) {
                pCur = apTable;
                pEnd = apTable + auiSize;
                while (pCur < pEnd ? !pCur->pNext : false)
                    ++pCur;
            }
        }
        iterator(Entry* apEnd) : pCur(apEnd), pEnd(0) {}
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        Entry* operator->() const { return pCur; }

        Entry* pCur;
        Entry* pEnd;
    };

    ~BSTScatterTableBase();
    BSTScatterTableBase() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator((Entry*)DAT_1436e25e0), pTable(0) {}

    iterator begin() { return iterator(pTable, uiSize); }
    iterator end() { return iterator(pTable ? pTable + uiSize : 0); }

    template <class F>
    __forceinline void ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator e = end();
        int result = 1;
        for (; it != e && result == 1; ++it)
            result = arFunctor(it->key, it->value);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk18;
    Entry* pTable;
};

template <class T>
class BSSimpleList;

class TESBoundObject;

template <class Key, class Value>
class BSTScatterTable_FUN_140302740 : public BSTScatterTableBase<Key, Value> {
public:
    ~BSTScatterTable_FUN_140302740();
};

template <class Key, class Value>
class BSTHashMap {
public:
    BSTHashMap() {}

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    uint64_t unk00;
    BSTScatterTable_FUN_140302740<Key, Value> table;
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    void FUN_140153d70(bool abInitialized);

    char pad08[0x08];
    uint32_t uiFormFlags;
    uint32_t uiFormID;
};

class BGSModelMaterialSwap {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void SetModel(const char* apModel);
};

class BGSStaticCollection;

inline bool TestBit(uint32_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }


class BGSStaticCollection : public TESForm {
public:
    struct REF_COL_DATA;
    typedef BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*> DataMap;

    struct CopyDataFunctor {
        __declspec(noalias) BSContainer::ForEachResult FUN_1402fe8f0(TESBoundObject* apObject, BSSimpleList<REF_COL_DATA>* apList);
        BSContainer::ForEachResult operator()(TESBoundObject* apObject, BSSimpleList<REF_COL_DATA>* apList) { return FUN_1402fe8f0(apObject, apList); }

        BGSStaticCollection* pThis;
    };

    virtual void InitItemImpl();

    char pad18[0x68 - 0x18];
    BGSModelMaterialSwap modelSwap;
    char pad70[0xa8 - 0x70];
    DataMap* pDataMap;
};

extern const char DAT_142c59088[];

// src: PC_PDB_2019 0x1402fce40
void BGSStaticCollection::InitItemImpl()
{
    MemoryContextScope context(0x62);
    if (TestBit(uiFormFlags, 3))
        return;
    char cid[0x104];
    TESFile* pFile = GetFile(0);
    const char* pFileName = pFile ? pFile->cFileName : "NONE";
    uint32_t uiMask = pFile && pFile->GetSmallFile() ? 0xfff : 0xffffff;
    FUN_1400431d0(cid, 0x104, "SCOL\\%s\\CM%08X.NIF", pFileName, uiFormID & uiMask);
    modelSwap.SetModel(cid);
    if (pDataMap) {
        DataMap* pOld = pDataMap;
        pDataMap = new DataMap;
        CopyDataFunctor func = { this };
        pOld->table.ForEach(func);
        delete pOld;
    }
    FUN_140153d70(true);
}
}   // namespace f4m_1402fce40
