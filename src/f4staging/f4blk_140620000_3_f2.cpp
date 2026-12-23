// src/f4staging/f4blk_140620000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140623580
namespace f4m_140623580 {
class TESTopicInfo;
class PlayerCharacter;

extern "C" PlayerCharacter* DAT_145aa4388;

class PlayerCharacter
{
public:
    void AddSayOnceTopicInfo(const TESTopicInfo* apInfo);
};

struct TESTopic
{
    uint8_t pad00[0x30];
    uint8_t flags;
};

class TESTopicInfo
{
public:
    virtual ~TESTopicInfo();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void SetChangeFlag(uint32_t auiFlag);

    uint8_t pad08[0x18];
    TESTopic* pParentTopic;
    void* pSharedInfo;
    uint8_t pad30[0x13];
    uint8_t cSaidOnce;
    union
    {
        uint16_t usFlags;
        struct
        {
            uint8_t ucFlagsLow;
            uint8_t ucFlagsHigh;
        };
    };
    uint16_t usResetHours;

    TESTopicInfo* GetParentInfoGroup() const;
    void SetChildInfoSaid(const TESTopicInfo& arChild);
    void SetAllSaidTrackingData();
};

// src: PC_PDB_2019 0x140623580
void TESTopicInfo::SetAllSaidTrackingData()
{
    if (pParentTopic->flags & 1) {
        usFlags |= 0x8000;
    }

    if ((static_cast<uint8_t>(usFlags >> 4) & 1) == 0) {
        cSaidOnce = 1;
        SetChangeFlag(0x80000000);
    }

    if (static_cast<float>(usResetHours) * (1.0f / 65535.0f) != 0.0f || pSharedInfo != 0) {
        DAT_145aa4388->AddSayOnceTopicInfo(this);
    }

    TESTopicInfo* pParent = GetParentInfoGroup();
    if (pParent) {
        if ((static_cast<uint8_t>(~(pParent->usFlags >> 11)) & 1) != 0) {
            pParent->SetChildInfoSaid(*this);
        }
        if ((pParent->ucFlagsHigh & 1) != 0) {
            pParent->SetAllSaidTrackingData();
        }
    }
}
}   // namespace f4m_140623580
