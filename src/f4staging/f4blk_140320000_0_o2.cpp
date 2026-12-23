// src/f4staging/f4blk_140320000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140320470
namespace f4m_140320470 {
// src: PC_PDB_2019 0x140320470
// TESObjectLIGH::InitItemImpl

class TESFile {};

class TESForm {
public:
    virtual ~TESForm() {}
    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& id, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int id);
    void SetInitialized(bool b);

    char pad0[0x10 - 0x8];
    unsigned int flags;
    unsigned int pad1;
};

class BGSSoundDescriptorForm {};
namespace BGSAudio {
BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int id);
}

class BGSLensFlare : public TESForm {
public:
    virtual ~BGSLensFlare() {}
};

class BGSGodRays : public TESForm {
public:
    virtual ~BGSGodRays() {}
};

class TESObjectLIGH : public TESForm {
public:
    virtual void InitItemImpl();

    char pad2[0x188 - 0x18];
    BGSSoundDescriptorForm* pSound;
    char pad3[0x1b0 - 0x190];
    BGSLensFlare* pLensFlare;
    BGSGodRays* pGodRays;
};

void TESObjectLIGH::InitItemImpl()
{
    if ((bool)((flags >> 3) & 1))
        return;

    unsigned int tempint = (unsigned int)pSound;
    if (tempint) {
        TESFile* file = GetFile(-1);
        AddCompileIndex(tempint, file);
        pSound = BGSAudio::GetSoundDescriptor(tempint);
    }

    tempint = (unsigned int)pLensFlare;
    if (tempint) {
        TESFile* file = GetFile(-1);
        AddCompileIndex(tempint, file);
        pLensFlare = dynamic_cast<BGSLensFlare*>(TESForm::GetFormByNumericID(tempint));
    }

    tempint = (unsigned int)pGodRays;
    if (tempint) {
        TESFile* file = GetFile(-1);
        AddCompileIndex(tempint, file);
        pGodRays = dynamic_cast<BGSGodRays*>(TESForm::GetFormByNumericID(tempint));
    }

    SetInitialized(true);
}
}   // namespace f4m_140320470

// @f4 0x140320970
namespace f4m_140320970 {
struct Form_140320970
{
    uint8_t unk00[0x1a];          
    uint8_t formType;             
};

struct Object_140320970
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void* unk460();

    uint8_t unk08Data[0xd8];      
    Form_140320970* form;         
};

extern "C" void* DAT_145ac64f0;

bool FUN_140143720(void* object, bool flag, int zero);
bool FUN_1403f8b40(void* object);
void FUN_140d5f8f0(void* manager, void* object, bool mode, int zero);

void FUN_140320970(Object_140320970* object, bool flag)
{
    if (object->form->formType != 0x22)
        return;

    if (FUN_140143720(object, flag, 0))
        return;

    if (flag && FUN_1403f8b40(object))
    {
        FUN_140d5f8f0(DAT_145ac64f0, object, false, 0);
        return;
    }

    if (object->unk460() == 0)
        return;
    if (FUN_1403f8b40(object))
        return;

    FUN_140d5f8f0(DAT_145ac64f0, object, true, 0);
}
}   // namespace f4m_140320970

// @f4 0x140320a00
namespace f4m_140320a00 {
void FUN_1403f9030(void* object, void* argument);

void FUN_140320a00(void* unused, void* object)
{
    if (object != NULL)
    {
        FUN_1403f9030(object, NULL);
    }
}
}   // namespace f4m_140320a00

// @f4 0x140320a20
namespace f4m_140320a20 {
extern "C" void FUN_1403f8eb0(void* object);

// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
typedef void* (*VFunc)(void* self);

// src: reasoned name
void FUN_140320a20(void* self, Object* object)
{
    if (!object)
        return;

    if (((VFunc*)*(void***)object)[140](object))
        FUN_1403f8eb0(object);
}
}   // namespace f4m_140320a20
