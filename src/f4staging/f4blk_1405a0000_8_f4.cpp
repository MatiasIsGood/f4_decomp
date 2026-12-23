// src/f4staging/f4blk_1405a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405a8de0
namespace f4m_1405a8de0 {
class IDLE_ANIM_ROOT;
class NiFormArray;
class TESForm;
class TESIdleForm;
class TESIdleManager;
extern class NiFormArray * FUN_1405aaf80(TESIdleManager const *self, class TESForm * apForm);
extern class IDLE_ANIM_ROOT * FUN_1405aaac0(TESIdleManager *self, class TESIdleForm * apForm);
extern void FUN_1401e1fd0(NiFormArray *self, unsigned int aiIndex, class TESForm * apForm);
extern class NiFormArray * FUN_1405a9ce0(TESIdleForm *self);
extern unsigned int FUN_1401e21a0(NiFormArray const *self, class TESForm * apForm);
extern void FUN_1405a8f40(TESIdleForm *self, class NiFormArray * apArray);
extern class TESForm * FUN_1401e21e0(NiFormArray const *self, unsigned int aiIndex);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

extern TESIdleManager* DAT_1458d0aa0;
class TESForm {
public:
    char formBase[16];
    unsigned formFlags;
    char formIDAndType[12];
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};
class NiFormArray {
public:
    char arrayStorage[20];
    unsigned size;
};
struct IDLE_DATA {
    unsigned char loopMin, loopMax, flags;
};
class TESIdleForm : public TESForm {
public:
    void* Conditions;
    IDLE_DATA data;
    NiFormArray* pChildIdles;
    TESIdleForm* pParentIdle;
    TESIdleForm* pPrevIdle;
    bool InitParents(bool abForcePrevOnNext);
};

// src: PC_PDB_2019 0x1405a8de0
bool TESIdleForm::InitParents(bool abForcePrevOnNext)
{
    MemoryContextScope context(0x62);
    bool success = true;
    TESIdleForm* parent = pParentIdle;
    TESIdleForm* previous = pPrevIdle;
    if (data.flags & 1) {
        NiFormArray* loose = FUN_1405aaf80(DAT_1458d0aa0, this);
        if (!loose) {
            FUN_1405aaac0(DAT_1458d0aa0, this);
            loose = FUN_1405aaf80(DAT_1458d0aa0, this);
        }
        if (loose)
            FUN_1401e1fd0(loose, loose->size, this);
        else
            success = false;
        return success;
    }
    unsigned index = 0;
    if (parent) {
        NiFormArray* array = FUN_1405a9ce0(parent);
        if (array) {
            if (previous) {
                unsigned previousIndex = FUN_1401e21a0(array, previous);
                if (previousIndex != unsigned(-1))
                    ++previousIndex;
                index = previousIndex;
            }
            if (index == unsigned(-1) || IsDeleted())
                index = array->size + 1;
            FUN_1401e1fd0(array, index, this);
            FUN_1405a8f40(this, array);
            if (abForcePrevOnNext) {
                TESIdleForm* next = static_cast<TESIdleForm*>(FUN_1401e21e0(array, index + 1));
                if (next)
                    next->pPrevIdle = this;
            }
        }
    }
    return true;
}
}   // namespace f4m_1405a8de0
