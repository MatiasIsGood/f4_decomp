// src/f4staging/f4blk_140400000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x14040ec60
namespace f4m_14040ec60 {
// False when FUN_140153cc0 holds; otherwise asks the base object (+0xe0) by its form type: type 0x1f answers with
// bit 1 of its byte at +0x149, type 0x2d with bit 3 of +0x70, anything else is true unless bit 30 of this
// reference's flags (+0x10) is set. Real names unknown.

struct BaseObject14040ec60
{
    uint32_t GetFormType() const { return formType; }
    bool IsFlag70Bit3() const { return (flags70 >> 3) & 1; }
    bool IsFlag149Bit1() const { return ((uint32_t)flags149 >> 1) & 1; }

    char unk000[0x1a];
    uint8_t formType;     // 1a
    char unk01b[0x70 - 0x1b];
    uint32_t flags70;     // 70
    char unk074[0x149 - 0x74];
    int8_t flags149;      // 149
};

struct Reference14040ec60
{
    bool FUN_14040ec60();
    bool FUN_140153cc0();
    bool IsFlagBit30() const { return (formFlags >> 30) & 1; }

    char unk000[0x10];
    uint32_t formFlags;          // 10
    char unk014[0xe0 - 0x14];
    BaseObject14040ec60* base;   // e0
};

bool Reference14040ec60::FUN_14040ec60()
{
    if (!FUN_140153cc0()) {
        BaseObject14040ec60* object = base;
        bool result;
        switch (object->GetFormType()) {
        case 0x1f:
            result = object->IsFlag149Bit1();
            break;
        case 0x2d:
            result = object->IsFlag70Bit3();
            break;
        default:
            result = !IsFlagBit30();
            break;
        }
        return result;
    }
    return false;
}
}   // namespace f4m_14040ec60

// @f4 0x14040ee00
namespace f4m_14040ee00 {
struct Vtbl_14040ee00 {
    uint8_t unk00[0x140];
    void (__fastcall *fn140)(void* self, bool flag);
    void (__fastcall *fn148)(void* self, bool flag);
    uint8_t unk150[0x440 - 0x150];
    void (__fastcall *fn440)(void* self, int a, bool b);
};

struct Cls_14040ee00 {
    Vtbl_14040ee00* vtable;
};

extern "C" void FUN_14040ee00(Cls_14040ee00* self)
{
    self->vtable->fn140(self, true);
    self->vtable->fn148(self, true);
    self->vtable->fn440(self, 0, true);
}
}   // namespace f4m_14040ee00

// @f4 0x14040ee40
namespace f4m_14040ee40 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual bool Check() = 0;  // vtable +0x280
};

// An object with an optional part at +0xe0.  src: reasoned name
struct Owner {
    char unknown000[0xe0];
    Part* part;

    bool FUN_14040ee40() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_14040ee40() const
{
    return part && part->Check();
}
}   // namespace f4m_14040ee40

// @f4 0x14040ee80
namespace f4m_14040ee80 {
struct FormTypeData_14040ee80 {
    char pad00[0x1a];
    uint8_t formType; 
};

struct ContainerObject_14040ee80 {
    char pad00[0xe0];
    FormTypeData_14040ee80* pFormTypeData;
};

void* FUN_14040ee80(ContainerObject_14040ee80* pContainer) {
    FormTypeData_14040ee80* pFormTypeData = pContainer->pFormTypeData;
    void* result = 0;
    if (pFormTypeData != NULL) {
        if (pFormTypeData->formType == 0x34)
            result = pContainer;
    }
    return result;
}
}   // namespace f4m_14040ee80

// @f4 0x14040eea0
namespace f4m_14040eea0 {
struct FormTypeData {
    char pad00[0x1a];
    uint8_t formType; 
};

struct ContainerObject {
    char pad00[0xe0];
    FormTypeData* pFormTypeData;
};

void* FUN_14040eea0(ContainerObject* pContainer) {
    FormTypeData* pFormTypeData = pContainer->pFormTypeData;
    void* result = 0;
    if (pFormTypeData != NULL) {
        if (pFormTypeData->formType == 0x34)
            result = pContainer;
    }
    return result;
}
}   // namespace f4m_14040eea0

// @f4 0x14040eec0
namespace f4m_14040eec0 {
class TESObjectREFR;

bool FUN_14040eec0(const TESObjectREFR*)
{
    return true;
}
}   // namespace f4m_14040eec0

// @f4 0x14040eed0
namespace f4m_14040eed0 {
void* FUN_14047fee0(void*);
void FUN_14047ffe0(void*);

void FUN_14040eed0(void* object)
{
    if (FUN_14047fee0(object) != 0) {
        FUN_14047ffe0(object);
    }
}
}   // namespace f4m_14040eed0

// @f4 0x14040eff0
namespace f4m_14040eff0 {
// The location a reference is in: the player's current location for the player; otherwise the location of its
// parent cell, or, for an exterior cell found through slot BE, the world space's location at the reference's
// position, or else the location its extra data holds.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 (TESObjectREFRs.h, TESForms.h,
// PlayerCharacter.h); virtual slots CommonLibF4 does not name here are named by their offsets.
class BGSLocation;     // src: RTTI
class ExtraDataList;   // src: RTTI
class TESWorldSpace;   // src: RTTI

// src: CommonLibF4 NiPoint3.h (a NiPoint3 aligned to 16 bytes)
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

class TESBoundObject;   // src: RTTI

// src: CommonLibF4 TESObjectREFRs.h
struct OBJ_REFR
{
    NiPoint3A angle;                   // 00
    NiPoint3A location;                // 10
    TESBoundObject* objectReference;   // 20
};

// src: RTTI (TESObjectCELL); fields after CommonLibF4 TESForms.h
class TESObjectCELL
{
public:
    uint8_t unknown000[0x40];
    uint16_t cellFlags;          // 40 (bit 0: interior)
    uint8_t unknown042[0x86];
    TESWorldSpace* worldSpace;   // C8
};

// src: RTTI (PlayerCharacter); currentLocation after CommonLibF4 PlayerCharacter.h
class PlayerCharacter
{
public:
    uint8_t unknown000[0xCC8];
    BGSLocation* currentLocation;   // CC8
};

// PlayerCharacter::singleton (src: CommonLibF4 PlayerCharacter.h id 303410; F4SE 0.6.23 g_player)
extern PlayerCharacter* DAT_145aa4388;

// src: RTTI (TESObjectREFR); fields and slot BE after CommonLibF4 TESObjectREFRs.h and TESForms.h (TESForm formID)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknownVirtual018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknownVirtual0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual TESObjectCELL* GetSaveParentCell() const;   // BE

    BGSLocation* FUN_14040eff0() const;

    uint8_t unknown008[0xC];
    uint32_t formID;                // 14
    uint8_t unknown018[0xA0];
    TESObjectCELL* parentCell;      // B8
    OBJ_REFR data;                  // C0
    uint8_t unknown0F0[0x10];
    ExtraDataList* extraList;       // 100 (a BSTSmartPointer in CommonLibF4)
};

BGSLocation* FUN_1403af4d0(TESObjectCELL* cell);                                   // the cell's location
BGSLocation* FUN_140496360(TESWorldSpace* worldSpace, const NiPoint3& position);   // the location at a position
BGSLocation* FUN_140090360(ExtraDataList* extraList);                              // the location the extra data holds

BGSLocation* TESObjectREFR::FUN_14040eff0() const
{
    if (formID == 0x14) {
        return DAT_145aa4388->currentLocation;
    }
    if (parentCell) {
        return FUN_1403af4d0(parentCell);
    }
    TESObjectCELL* cell = GetSaveParentCell();
    if (cell && !(cell->cellFlags & 1) && cell->worldSpace) {
        return FUN_140496360(cell->worldSpace, data.location);
    }
    return FUN_140090360(extraList);
}
}   // namespace f4m_14040eff0
