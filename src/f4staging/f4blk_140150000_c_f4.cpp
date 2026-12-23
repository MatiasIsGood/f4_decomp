// src/f4staging/f4blk_140150000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14015c690
namespace f4m_14015c690 {
// Removes the entries at the given indices from a leveled list, moving the kept entries into a new array.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class TESForm;
// Files the thread's allocations under another memory context while it lives.
struct ContextScope_14015c690 {
    ContextScope_14015c690(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_14015c690() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (ContainerItemExtra)
class ContainerItemExtra {
public:
    // src: PC_PDB_2019
    ~ContainerItemExtra();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};

// One entry of a leveled list.  src: PC_PDB_2019 (LEVELED_OBJECT)
struct LEVELED_OBJECT {
    LEVELED_OBJECT() : form(0), itemExtra(0), count(1), level(1), chanceNone(0) {}
    ~LEVELED_OBJECT()
    {
        ContextScope_14015c690 context(98);
        delete itemExtra;
    }

    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    static void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    TESForm* form;
    ContainerItemExtra* itemExtra;
    uint16_t count;
    uint16_t level;
    int8_t chanceNone;
};

// A BSTArray whose block comes from a scrap heap.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray {
public:
    enum { kNotFound = 0xFFFFFFFF };  // src: reasoned name

    uint32_t size() const { return base.size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(allocator.data)[index]; }

    // Returns the index of the first item equal to value, or kNotFound.
    uint32_t Find(const T& value) const
    {
        uint32_t found = kNotFound;
        for (uint32_t i = 0; i < size() && found == kNotFound; ++i) {
            if ((*this)[i] == value) {
                found = i;
            }
        }
        return found;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 (TESLeveledList)
class TESLeveledList {
public:
    void RemoveArrayIndices(const BSScrapArray<uint8_t>& indices);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LEVELED_OBJECT* leveledLists;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t baseListCount;
};

// src: PC_PDB_2019 0x14015c690
void TESLeveledList::RemoveArrayIndices(const BSScrapArray<uint8_t>& indices)
{
    uint8_t newCount = baseListCount - static_cast<uint8_t>(indices.size());
    if (newCount < baseListCount) {
        LEVELED_OBJECT* newLists = 0;
        if (newCount) {
            newLists = new LEVELED_OBJECT[newCount];
            uint32_t keptCount = 0;
            for (uint8_t i = 0; i < baseListCount; ++i) {
                if (indices.Find(i) == BSScrapArray<uint8_t>::kNotFound) {
                    LEVELED_OBJECT& kept = newLists[keptCount++];
                    LEVELED_OBJECT& old = leveledLists[i];
                    kept.form = old.form;
                    kept.count = old.count;
                    kept.level = old.level;
                    kept.chanceNone = old.chanceNone;
                    kept.itemExtra = old.itemExtra;
                    leveledLists[i].itemExtra = 0;
                }
            }
        }
        delete[] leveledLists;
        leveledLists = newLists;
        baseListCount = newCount;
    }
}
}   // namespace f4m_14015c690

// @f4 0x14015cc40
namespace f4m_14015cc40 {
class TESForm;
class TESGlobal;

// src: PC_PDB_2019 0x141b0f450
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x14007e920, field names describe the ownership and condition data.
class ContainerItemExtra {
public:
    ContainerItemExtra() throw();
    void Copy(const ContainerItemExtra* source);
    bool IsDefault() const;

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

private:
    TESForm* owner;
    union {
        TESGlobal* global;
        int rank;
    } ownership;
    float healthMult;
};

// src: PC_PDB_2019 0x14015b4d0, field names describe the leveled-list entry.
struct LEVELED_OBJECT {
    LEVELED_OBJECT() throw() : form(nullptr), extra(nullptr), count(1), level(1), chanceNone(0) {}
    ~LEVELED_OBJECT();

    static void* operator new[](size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    TESForm* form;
    ContainerItemExtra* extra;
    unsigned short count;
    unsigned short level;
    unsigned char chanceNone;
};

// src: PC_PDB_2019 0x14015cc40
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* form);
    virtual bool CompareComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, TESForm* form);
    virtual void CopyComponent(BaseFormComponent* component);
};

// src: PC_PDB_2019 0x14015cc40
class TESLeveledList : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual unsigned char GetChanceNone();
    virtual bool GetCalcForEachItemInCount();

    TESGlobal* GetSpecialGlobal() const;
    void SetSpecialGlobal(TESGlobal* global);
    void FreeLeveledList();

private:
    // src: reasoned from the list flags copied by the component.
    enum ListFlags {
        CalcFromAllLevels = 1,
        CalcForEachItemInCount = 2,
        UseAll = 4
    };

    TESGlobal* pChanceGlobal;
    // The keyword-chance array is managed separately from the base entry array.
    class KeywordChanceArray;
    KeywordChanceArray* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    LEVELED_OBJECT** pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

// src: PC_PDB_2019 0x1400078e0
enum MEM_CONTEXT {
    LeveledListContext = 98
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x14015cc40
void TESLeveledList::CopyComponent(BaseFormComponent* apCopyFC) {
    AutoMemContext memoryContext(LeveledListContext);

    TESLeveledList* source = dynamic_cast<TESLeveledList*>(apCopyFC);
    if (source) {
        FreeLeveledList();
        if ((ucBaseListCount = source->ucBaseListCount) != 0) {
            LEVELED_OBJECT* entries = new LEVELED_OBJECT[ucBaseListCount];
            pLeveledListA = entries;
            const LEVELED_OBJECT* sourceEntries = source->pLeveledListA;
            for (unsigned char index = 0; index < ucBaseListCount; ++index) {
                LEVELED_OBJECT& entry = entries[index];
                const LEVELED_OBJECT& sourceEntry = sourceEntries[index];
                entry.form = sourceEntry.form;
                entry.count = sourceEntry.count;
                entry.level = sourceEntry.level;
                entry.chanceNone = sourceEntry.chanceNone;
                entry.extra = sourceEntry.extra;
                if (sourceEntry.extra && !sourceEntry.extra->IsDefault()) {
                    entry.extra = new ContainerItemExtra;
                    entry.extra->Copy(sourceEntry.extra);
                } else {
                    entry.extra = nullptr;
                }
            }
        }

        pChanceGlobal = source->pChanceGlobal;
        cChanceNone = source->GetChanceNone();
        if (source->cLLFlags & CalcFromAllLevels) {
            cLLFlags |= CalcFromAllLevels;
        } else {
            cLLFlags &= ~CalcFromAllLevels;
        }
        if (source->GetCalcForEachItemInCount()) {
            cLLFlags |= CalcForEachItemInCount;
        } else {
            cLLFlags &= ~CalcForEachItemInCount;
        }
        if (source->cLLFlags & UseAll) {
            cLLFlags |= UseAll;
        } else {
            cLLFlags &= ~UseAll;
        }
        SetSpecialGlobal(source->GetSpecialGlobal());
        cMaxUseAllCount = source->cMaxUseAllCount;
    }
}
}   // namespace f4m_14015cc40
