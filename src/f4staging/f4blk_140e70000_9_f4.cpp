// src/f4staging/f4blk_140e70000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140e797c0
namespace f4m_140e797c0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class BGSPerkEntry {
public:
    enum PERK_ENTRY_TYPE { kQuest, kAbility, kEntryPoint };
    virtual bool CheckConditionFilters();
    virtual void GetFunctionData();
    virtual void SetFunctionData();
    virtual void SetRank();
    virtual PERK_ENTRY_TYPE GetType() const;
};

class BGSEntryPointPerkEntry : public BGSPerkEntry {
public:
    unsigned char GetEntryPoint() const { return entryPoint; }

private:
    char precedingFields[8];
    unsigned char entryPoint;
};

extern "C" bool FUN_141b10e10(BSTArrayBase&, const BSTArrayBase::IAllocatorFunctor&, void*, unsigned int,
                               unsigned int, unsigned int);
extern "C" int FUN_140571050(BGSPerkEntry*, BGSPerkEntry*);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase array;
};

template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>&, const Key&, Compare&);

class AIPerkData {
public:
    AIPerkData();
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    enum { kEntryPointCount = 158 };
    BSTArray<BGSPerkEntry*> entries[kEntryPointCount];
};

class MiddleLowProcessData {
public:
    char precedingFields[0x400];
    AIPerkData* perkData;
};

class AIProcess {
public:
    void AddPerkEntry(BGSPerkEntry* entry);

private:
    char precedingFields[8];
    MiddleLowProcessData* middleLow;
};

// src: PC_PDB_2019 0x140e797c0
void AIProcess::AddPerkEntry(BGSPerkEntry* entry)
{
    BGSPerkEntry* const perkEntry = entry;
    if (middleLow) {
        if (!middleLow->perkData)
            middleLow->perkData = new AIPerkData;
        if (perkEntry && perkEntry->GetType() == BGSPerkEntry::kEntryPoint) {
            const unsigned char point = static_cast<BGSEntryPointPerkEntry*>(perkEntry)->GetEntryPoint();
            if (point < AIPerkData::kEntryPointCount) {
                BSTArray<BGSPerkEntry*>& entries = middleLow->perkData->entries[point];
                const unsigned int index = FindFirstGreaterEqualSorted(entries, entry, FUN_140571050);
                if (index != static_cast<unsigned int>(-1)) {
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&entries.allocator);
                    if (FUN_141b10e10(entries.array, allocator, entries.allocator.data,
                                     entries.allocator.capacity, index, sizeof(perkEntry)))
                        new (static_cast<BGSPerkEntry**>(entries.allocator.data) + index) BGSPerkEntry*(perkEntry);
                }
            }
        }
    }
}
}   // namespace f4m_140e797c0
