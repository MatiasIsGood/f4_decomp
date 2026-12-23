// src/f4staging/f4blk_140cd0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140cdd010
namespace f4m_140cdd010 {
struct SaveLoadControlFlags
{
    unsigned char suppressChanges : 1;

    bool CanRecordChanges() const { return !suppressChanges; }
};

extern __declspec(thread) SaveLoadControlFlags DAT_146a8c8bc;

class BGSChangeFlags
{
    unsigned int flags;
};

class TESForm
{
public:
    virtual ~TESForm();

    struct RecordFlags
    {
        unsigned int reserved : 14;
        unsigned int temporary : 1;
    };

    bool IsTemporary() const { return formFlags.temporary; }

    unsigned char formBaseState[8];
    RecordFlags formFlags;
    unsigned int formID;
};

class BGSSaveLoadChangesMap
{
public:
    bool RemoveChangeFlags(unsigned int formID, BGSChangeFlags changeFlags);
};

class BGSSaveLoadGame
{
public:
    void RemoveChange(TESForm* form, BGSChangeFlags changeFlags);

private:
    unsigned char saveLoadState[0x350];
    BGSSaveLoadChangesMap* changes;
    unsigned char formMapState[8];
    SaveLoadControlFlags flags;
};

// src: PC_PDB_2019 0x140cdd010
void BGSSaveLoadGame::RemoveChange(TESForm* form, BGSChangeFlags changeFlags)
{
    if (DAT_146a8c8bc.CanRecordChanges() && flags.CanRecordChanges() && !form->IsTemporary()) {
        changes->RemoveChangeFlags(form->formID, changeFlags);
    }
}
}   // namespace f4m_140cdd010

// @f4 0x140cdd160
namespace f4m_140cdd160 {
void FUN_140cd8810(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cdd160(char* arg0, uint32_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x350));
    FUN_140cd8810(value1, arg1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x358));
    if (value3 != 0) {
        FUN_140cd8810(value3, arg1);
    }
}
}   // namespace f4m_140cdd160

// @f4 0x140cdd1c0
namespace f4m_140cdd1c0 {
uint64_t FUN_140cfcd50(uint64_t);
uint64_t FUN_140ce5810(uint8_t);
uint64_t FUN_140cdbd30(uint64_t, uint32_t, uint32_t);
uint64_t FUN_140ce0370(uint64_t);
uint64_t FUN_140d1e520(uint64_t);

extern uint64_t DAT_1458d0ac0;

uint64_t FUN_140cdd1c0(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x360) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x360) | 2);
    FUN_140cfcd50((arg1 + 0xe0));
    FUN_140ce5810(1);
    FUN_140cdbd30(arg1, 0, 0);
    FUN_140ce0370(arg1);
    const uint64_t value6 = DAT_1458d0ac0;
    const uint64_t callResult5 = FUN_140d1e520(value6);
    *reinterpret_cast<uint32_t*>(arg1 + 0x360) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x360) & 0xfffffffdu);
    return callResult5;
}
}   // namespace f4m_140cdd1c0

// @f4 0x140cddf50
namespace f4m_140cddf50 {
struct Object;

struct Object
{
    uint8_t pad0[0x228];
    unsigned char m228; // +0x228
};

void FUN_140d07b50(void*);

void FUN_140cddf50(Object* apArg1)
{
    FUN_140d07b50(&apArg1->m228);
}
}   // namespace f4m_140cddf50

// @f4 0x140cddf70
namespace f4m_140cddf70 {
void SaveGameWarning(const char* apFormat, ...);
extern const char DAT_142d36f30[];   // "FORMS: Form %08X with form type %i %s was re-numbered by BGSSaveLoadGame::ClearForm()"
extern const char DAT_142c4bb83[];   // ""

struct FORM_ENUM_STRING {
    const char* pFormString;
    uint64_t unk08;
    uint64_t unk10;
};
extern FORM_ENUM_STRING DAT_1436d67d8[];   // TESForm::FormEnumString

class TESForm {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void VUnk060();
    virtual void VUnk061();
    virtual void VUnk062();
    virtual void VUnk063();
    virtual void VUnk064();
    virtual void SetFormID(uint32_t auiID, bool abUpdateFile);

    uint8_t GetFormType() const { return cFormType; }
    uint32_t GetFormID() const { return iFormID; }
    static const char* GetFormTypeString(int aeType) { return aeType < 0x9f ? DAT_1436d67d8[aeType].pFormString : DAT_142c4bb83; }
    uint64_t unk08;
    uint32_t unk10;
    uint32_t iFormID;    // 14
    uint16_t unk18;
    uint8_t cFormType;   // 1a
};

class TESDataHandler {
public:
    uint32_t GetNextID();
};
extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

class BGSSaveLoadGame {
public:
    void ClearForm(TESForm* apForm);
    void DeleteForm(TESForm* apForm);
};

// src: PC_PDB_2019 0x140cddf70
void BGSSaveLoadGame::ClearForm(TESForm* apForm) {
    if (!apForm)
        return;
    const int eType = apForm->GetFormType();
    switch (eType) {
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 125:
        DeleteForm(apForm);
        break;
    case 9:
    case 22:
    case 23:
    case 45:
    case 63:
    case 75:
    case 76:
    case 82:
        apForm->SetFormID(DAT_1458cf080->GetNextID(), true);
        break;
    default:
        SaveGameWarning(DAT_142d36f30, apForm->GetFormID(), eType, TESForm::GetFormTypeString(eType));
        apForm->SetFormID(DAT_1458cf080->GetNextID(), true);
        break;
    }
}
}   // namespace f4m_140cddf70
