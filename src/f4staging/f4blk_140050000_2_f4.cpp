// src/f4staging/f4blk_140050000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140052af0
namespace f4m_140052af0 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BGSLocalizedString {
public:
    // BGSLocalizedString::SetString(char*)  // src: modding community (Buffout 4 PDB)
    void FUN_1401b2e60(char* value);
};

// src: RTTI (class key)
class TESFullName {
public:
    void SetFullName(char* value);

    uint8_t pad00[0x8];
    BGSLocalizedString bGSLocalizedString;
};

// Forwards to the bGSLocalizedString in memory context 98.  src: modding community (Buffout 4 PDB)
void TESFullName::SetFullName(char* value)
{
    MemoryContextScope context(98);
    bGSLocalizedString.FUN_1401b2e60(value);
}
}   // namespace f4m_140052af0

// @f4 0x140052f20
namespace f4m_140052f20 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AutoMemContext
{
    int32_t previous;

    AutoMemContext(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previous;
    }
};

// src: RTTI
class BGSMaterialSwap;

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
};

// src: PC_PDB_2019 TESModel
class TESModel : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 BGSModelMaterialSwap
class BGSModelMaterialSwap : public TESModel
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

// src: PC_PDB_2019 0x140052f20
void BGSModelMaterialSwap::CopyComponent(BaseFormComponent* apCopyFC)
{
    AutoMemContext context(0x62);
    TESModel::CopyComponent(apCopyFC);
    BGSModelMaterialSwap* pOther = dynamic_cast<BGSModelMaterialSwap*>(apCopyFC);
    if (pOther) {
        fColorRemappingIndex = pOther->fColorRemappingIndex;
    }
}
}   // namespace f4m_140052f20
