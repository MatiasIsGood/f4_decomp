// src/f4staging/f4blk_140090000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140094520
namespace f4m_140094520 {
// The thread's current memory context.
extern __declspec(thread) int DAT_146a8c9c0;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextTracker() { DAT_146a8c9c0 = savedContext; }

    int savedContext;
};

class BSExtraData;

class MemoryManager {
    friend class BSExtraData;

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory manager's storage and its initialisation fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;


class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    BSExtraData() : pNext(0), usFlags(0), ucType(0) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The north rotation of an interior cell.
class ExtraNorthRotation : public BSExtraData {
public:
    ExtraNorthRotation();
    virtual ~ExtraNorthRotation();

    float fNorthRot;
};

class ExtraDataList {
public:
    enum { kNorthRotation = 0x42 };

    BSExtraData* FUN_1400436a0(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aucType);
    void SetNorthRotation(float afVal);
};

// Sets the north rotation extra, or removes it for zero.  src: PC_PDB_2019 0x140094520
void ExtraDataList::SetNorthRotation(float afVal)
{
    MemoryContextTracker tracker(0x5e);
    if (afVal != 0.0f) {
        ExtraNorthRotation* pExtra = static_cast<ExtraNorthRotation*>(FUN_1400436a0(kNorthRotation));
        if (pExtra) {
            pExtra->fNorthRot = afVal;
        } else {
            pExtra = new ExtraNorthRotation();
            pExtra->fNorthRot = afVal;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kNorthRotation);
    }
}
}   // namespace f4m_140094520
