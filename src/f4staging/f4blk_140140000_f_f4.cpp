// src/f4staging/f4blk_140140000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14014fa60
namespace f4m_14014fa60 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

class BaseFormComponent {
public:
    virtual void Slot0();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
};

// src: reasoned (stand-in layout)
class TESDescription : public BaseFormComponent {
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    uint32_t DescriptionText;
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
};

// src: PC_PDB_2019 0x14014fa60
void TESDescription::CopyComponent(BaseFormComponent* apCopyFC) {
    MemoryContextScope scope(0x62);
    TESDescription* pCopy = dynamic_cast<TESDescription*>(apCopyFC);
    if (pCopy) {
        DescriptionText = pCopy->DescriptionText;
        uiFileOffset = pCopy->uiFileOffset;
        uiChunkOffset = pCopy->uiChunkOffset;
    }
}
}   // namespace f4m_14014fa60
