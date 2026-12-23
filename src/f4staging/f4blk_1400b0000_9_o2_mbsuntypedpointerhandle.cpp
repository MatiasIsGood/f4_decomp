// src/f4staging/f4blk_1400b0000_9_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"

// @f4 0x1400b9330
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_1400b9330 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class Actor;

struct BSPointerHandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pPointer;
};

extern BSPointerHandleEntry DAT_1438cd030[];

struct MarkerUsedData {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned int uiMarkerID;
    AITimeStamp TimeStamp;
};

class ExtraUsedMarkers : public BSExtraData {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerUser(unsigned int auiMarkerIndex) const;

    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> UsedMarkerArray;
};

static inline bool IsValidActorHandle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aHandle) {
    bool bValid = false;
    uint32_t uiIndex = aHandle.iBits & 0x1FFFFFu;
    const BSPointerHandleEntry& kEntry = DAT_1438cd030[uiIndex];
    if ((kEntry.uiFlags & 0x04000000u) != 0 &&
        (kEntry.uiFlags & 0x03E00000u) == (aHandle.iBits & 0x03E00000u)) {
        bValid = (kEntry.pPointer->m_uiRefCount >> 11) == uiIndex;
    }
    return bValid;
}

// src: PC_PDB_2019 0x1400b9330
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ExtraUsedMarkers::GetMarkerUser(unsigned int auiMarkerIndex) const {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hReturn;
    for (uint32_t i = 0; i < UsedMarkerArray.size; ++i) {
        const MarkerUsedData& rEntry = static_cast<const MarkerUsedData*>(UsedMarkerArray.data)[i];
        if (auiMarkerIndex == rEntry.uiMarkerID) {
            if (IsValidActorHandle(rEntry.hActor)) {
                hReturn = rEntry.hActor;
            }
            break;
        }
    }
    return hReturn;
}
}   // namespace f4m_1400b9330
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
