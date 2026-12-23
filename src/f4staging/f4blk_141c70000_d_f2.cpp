// src/f4staging/f4blk_141c70000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c7d4b0
namespace f4m_141c7d4b0 {
// src: RTTI (.?AVBSStripPSysData@@); compared fields from this function
class BSStripPSysData {
public:
    virtual ~BSStripPSysData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    float startCapSize;      // B8
    float endCapSize;        // BC
    uint32_t unkC0;
    uint16_t maxPointCount;  // C4
    bool doZPrepass;         // C6
};

bool FUN_141c63fc0(BSStripPSysData* data, BSStripPSysData* other);  // NiPSysData::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSStripPSysData) and RTTI. Equal when the particle
// data base is equal and the strip settings match.
bool IsEqual(BSStripPSysData* data, BSStripPSysData* other)
{
    if (!FUN_141c63fc0(data, other)) {
        return false;
    }
    if (other->maxPointCount != data->maxPointCount || other->startCapSize != data->startCapSize ||
        other->endCapSize != data->endCapSize || other->doZPrepass != data->doZPrepass) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c7d4b0
