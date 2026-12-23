// src/f4staging/f4blk_1412b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412bb4a0
namespace f4m_1412bb4a0 {
// src: PC_PDB_2019 0x1412bb4a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class UIMessage
{
protected:
    UIMessage();
    virtual ~UIMessage();
    uint8_t pad08[0x10];
};

class IUIMessageData : public UIMessage
{
public:
    IUIMessageData() : UIMessage() {}


};

struct BSStringT_char_1_DynamicMemoryManagementPol
{
    BSStringT_char_1_DynamicMemoryManagementPol() : unk00(0), unk08(0) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    uint8_t data[0x8];
};

namespace DialogueMenuUtils {
class DialogueMessageData : public IUIMessageData
{
public:
    DialogueMessageData();

    unsigned char byButtonID;   // 18
    BSStringT_char_1_DynamicMemoryManagementPol strInfoText;   // 20 BSStringT<char,-1,DynamicMemoryManagementPol>
    BSFixedString strAction;   // 30
    unsigned char byChallengeDifficulty;   // 38
    bool bFlag;   // 39
};
}


DialogueMenuUtils::DialogueMessageData::DialogueMessageData()
    : IUIMessageData(), byButtonID(0), strInfoText(), strAction(), byChallengeDifficulty(0), bFlag(false)
{
}
}   // namespace f4m_1412bb4a0
