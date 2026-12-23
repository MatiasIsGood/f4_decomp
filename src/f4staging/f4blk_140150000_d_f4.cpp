// src/f4staging/f4blk_140150000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14015d1e0
namespace f4m_14015d1e0 {
class MemoryManager;
struct LEVELED_OBJECT;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern void *FUN_140042ca0(LEVELED_OBJECT *self, unsigned flags);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
inline MemoryManager *GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryScope {
    unsigned previous;
    MemoryScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x62; }
    ~MemoryScope() { DAT_146a8c9c0 = previous; }
};
class TESForm;
class ContainerItemExtra;
struct LEVELED_OBJECT {
    TESForm *pForm;
    ContainerItemExtra *pItemExtra;
    unsigned short sCount, sLevel;
    unsigned char cChanceNone;
    LEVELED_OBJECT() : pForm(0), pItemExtra(0), sCount(1), sLevel(1), cChanceNone(0) {}
    ~LEVELED_OBJECT();
    static void *operator new[](size_t size) throw() {
        return FUN_141b0efd0(GetMemoryManager(), size, 0, false);
    }

};
class TESLeveledList {
public:
    void *vtable, *pChanceGlobal, *pKeywordChanceA;
    LEVELED_OBJECT *pLeveledListA, **pScriptAddedListA;
    unsigned char ucScriptListCount, ucBaseListCount;
    void RemoveAllScriptAddedLeveledObjects();
};

// src: PC_PDB_2019 0x14015d1e0
void TESLeveledList::RemoveAllScriptAddedLeveledObjects() {
    MemoryScope context;
    unsigned char count = ucBaseListCount - ucScriptListCount;
    LEVELED_OBJECT *replacement = 0;
    if (count != ucBaseListCount) {
        if (count) {
            replacement = new LEVELED_OBJECT[count];
            LEVELED_OBJECT *dest = replacement;
            for (unsigned char i = 0; i < ucBaseListCount; ++i) {
                bool found = false;
                LEVELED_OBJECT *entry = &pLeveledListA[i];
                for (unsigned j = 0; j < ucScriptListCount && !found; ++j)
                    found = entry == pScriptAddedListA[j];
                if (!found) {
                    LEVELED_OBJECT &slot = *dest++;
                    slot.pForm = entry->pForm;
                    slot.sCount = entry->sCount;
                    slot.sLevel = entry->sLevel;
                    slot.cChanceNone = entry->cChanceNone;
                    slot.pItemExtra = entry->pItemExtra;
                    entry->pItemExtra = 0;
                }
            }
        }
        if (pLeveledListA)
            FUN_140042ca0(pLeveledListA, 3);
        pLeveledListA = replacement;
        ucBaseListCount = count;
    }
    ucScriptListCount = 0;
    LEVELED_OBJECT **scriptEntries = pScriptAddedListA;
    FUN_141b0f2e0(GetMemoryManager(), scriptEntries, false);
    pScriptAddedListA = 0;
}
}   // namespace f4m_14015d1e0

// @f4 0x14015d3d0
namespace f4m_14015d3d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoMemoryContext {
    uint32_t uiSavedContext;
    AutoMemoryContext(uint32_t auiContext) {
        uiSavedContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiContext;
    }
    ~AutoMemoryContext() {
        DAT_146a8c9c0 = uiSavedContext;
    }
};

struct LEVELED_OBJECT;
struct ContainerItemExtra;

struct BaseFormComponent {
    virtual ~BaseFormComponent() {}
};

struct TESForm : public BaseFormComponent {
    virtual void vfn1() {}
    virtual void vfn2() {}
    virtual void vfn3() {}
    virtual void vfn4() {}
    virtual void vfn5() {}
    virtual void vfn6() {}
    virtual void vfn7() {}
    virtual void vfn8() {}
    virtual void vfn9() {}
    virtual void vfn10() {}
    virtual void vfn11() {}
    virtual void vfn12() {}
    virtual void AddChange(uint32_t auiChangeFlags) {}
};

class TESLeveledList : public BaseFormComponent {
public:
    LEVELED_OBJECT* InsertLeveledEntry(uint16_t asLevel, uint16_t asCount, int8_t acChanceNone, TESForm* apForm, ContainerItemExtra* apExtra);
    void AppendPointerToScriptAddedList(LEVELED_OBJECT* apEntry);
    void AddScriptAddedLeveledObject(TESForm* apOwner, unsigned short asLevel, unsigned short asCount, TESForm* apForm);
};

// src: PC_PDB_2019 0x14015d3d0
void TESLeveledList::AddScriptAddedLeveledObject(TESForm* apOwner, unsigned short asLevel, unsigned short asCount, TESForm* apForm) {
    AutoMemoryContext guard(0x62);
    LEVELED_OBJECT* pEntry = InsertLeveledEntry(asLevel, asCount, 0, apForm, nullptr);
    if (pEntry) {
        AppendPointerToScriptAddedList(pEntry);
        apOwner->AddChange(0x80000000);
    }
}
}   // namespace f4m_14015d3d0
