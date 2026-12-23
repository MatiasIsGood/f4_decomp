// src/f4staging/f4blk_1404a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1404af410
namespace f4m_1404af410 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void FUN_140151e30(TESForm*);
extern void FUN_140152130(TESForm*);
class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class __declspec(novtable) BGSPreloadable {
public:
    virtual void QueueModels();
};

extern const char DAT_1436ef0d8;
class BGSMaterialType;
class BGSImpactData;
template<class Key, class Value> class BSTHashMap {
    struct Entry;
    void* hashPolicy;
    unsigned allocatorState;
    unsigned capacity, freeCount, freeOffset;
    const void* sentinel;
    void* allocator;
    Entry* entries;
public:
    BSTHashMap() : capacity(0), freeCount(0), freeOffset(0),
                   sentinel(&DAT_1436ef0d8), entries(nullptr) {}
};
class BGSImpactDataSet : public TESForm, public BGSPreloadable {
    BSTHashMap<const BGSMaterialType*, BGSImpactData*> ImpactMap;
public:
    virtual ~BGSImpactDataSet();
    virtual void QueueModels();
    BGSImpactDataSet() {
        cFormType = 104;
        FUN_140152130(this);
    }
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x1404af410
TESForm* ConcreteFormFactory<BGSImpactDataSet, 104>::Create() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSImpactDataSet), 0, false);
    return new (storage) BGSImpactDataSet;
}
}   // namespace f4m_1404af410
