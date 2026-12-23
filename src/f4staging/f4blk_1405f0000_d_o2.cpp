// src/f4staging/f4blk_1405f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405fd050
namespace f4m_1405fd050 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405fd050(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405fd050

// @f4 0x1405fd0a0
namespace f4m_1405fd0a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1405fd0a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405fd0a0

// @f4 0x1405fd110
namespace f4m_1405fd110 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1405fd110(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1405fd110

// @f4 0x1405fd170
namespace f4m_1405fd170 {
// FUN_1405fd170: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1405fd170;

class Checker_1405fd170 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1405fd170* a_item);  // 20
};

struct Callback_1405fd170 {
    bool*              result;   // 00
    Checker_1405fd170* checker;  // 08

    uint32_t FUN_1405fd170(void* a_key, Item_1405fd170* a_item);
};

uint32_t Callback_1405fd170::FUN_1405fd170(void* a_key, Item_1405fd170* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1405fd170

// @f4 0x1405fd1b0
namespace f4m_1405fd1b0 {
struct SavedRecordReader
{
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;
    uint16_t version;

    inline void ReadBytes(void* buffer, uint32_t size)
    {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }

    void ReadFormID(uint32_t& formID)
    {
        ReadBytes(&formID, sizeof(formID));
    }
};

struct SavedRecord
{
    unsigned char header[8];
    unsigned char extendedHeader[24];
    unsigned char coreData[24];
    unsigned char extendedFlags[4];
    unsigned char coreTail[8];
    unsigned char attributes[64];
    unsigned char attributeFlags[2];
    uint64_t additionalForms[3];
    unsigned char additionalFlags[6];
    uint64_t baseForms[3];
    unsigned char baseFlags[6];
    uint64_t extraForm;
    uint64_t neighboringForms[2];
    unsigned char trailingFlags[6];
    uint64_t finalForm;
    unsigned char extension[4];
    unsigned char finalExtension[4];

    void FUN_1405fd1b0(SavedRecordReader* reader);
};

void SavedRecord::FUN_1405fd1b0(SavedRecordReader* reader)
{
    reader->ReadBytes(header, 4);
    reader->ReadBytes(header + 4, 4);
    if (reader->version < 109) {
        reader->cursor += 8;
    } else {
        reader->ReadBytes(extendedHeader, 4);
        reader->ReadBytes(extendedHeader + 4, 4);
        reader->ReadBytes(extendedHeader + 8, 4);
        reader->ReadBytes(extendedHeader + 12, 4);
        reader->ReadBytes(extendedHeader + 16, 4);
        reader->ReadBytes(extendedHeader + 20, 4);
    }

    reader->ReadBytes(coreData, 4);
    reader->ReadBytes(coreData + 4, 4);
    reader->ReadBytes(coreData + 8, 4);
    reader->ReadBytes(coreData + 12, 4);
    reader->ReadBytes(coreData + 16, 4);
    reader->ReadBytes(coreData + 20, 4);
    reader->ReadBytes(coreTail, 4);
    reader->ReadBytes(coreTail + 4, 4);
    if (reader->version >= 124)
        reader->ReadBytes(extendedFlags, 4);
    if (reader->version < 89)
        reader->cursor += 12;
    reader->ReadBytes(attributes, 4);
    reader->ReadBytes(attributes + 4, 4);
    reader->ReadBytes(attributes + 8, 4);
    reader->ReadBytes(attributes + 12, 4);
    reader->ReadBytes(attributes + 16, 4);
    reader->ReadBytes(attributes + 20, 4);
    reader->ReadBytes(attributes + 24, 4);
    reader->ReadBytes(attributes + 28, 4);
    reader->ReadBytes(attributes + 32, 4);
    reader->ReadBytes(attributes + 36, 4);
    reader->ReadBytes(attributes + 40, 4);
    reader->ReadBytes(attributes + 44, 4);
    reader->ReadBytes(attributes + 48, 4);
    reader->ReadBytes(attributes + 52, 4);
    reader->ReadBytes(attributes + 56, 4);
    reader->ReadBytes(attributes + 60, 4);
    reader->ReadBytes(attributeFlags, 2);

    if (reader->version >= 83) {
        reader->ReadBytes(baseFlags, 4);
        reader->ReadBytes(baseFlags + 4, 1);
        reader->ReadBytes(baseFlags + 5, 1);
        reader->ReadBytes(trailingFlags, 4);
        reader->ReadBytes(trailingFlags + 4, 1);
        reader->ReadBytes(trailingFlags + 5, 1);
        uint32_t baseID1, baseID2, baseID3, extraID, neighborID1, neighborID2;
        reader->ReadFormID(baseID1);
        reader->ReadFormID(baseID2);
        reader->ReadFormID(baseID3);
        reader->ReadFormID(extraID);
        reader->ReadFormID(neighborID1);
        reader->ReadFormID(neighborID2);
        baseForms[0] = baseID1;
        baseForms[1] = baseID2;
        baseForms[2] = baseID3;
        extraForm = extraID;
        neighboringForms[0] = neighborID1;
        neighboringForms[1] = neighborID2;
    }

    if (reader->version >= 96) {
        reader->ReadBytes(additionalFlags, 4);
        reader->ReadBytes(additionalFlags + 4, 1);
        reader->ReadBytes(additionalFlags + 5, 1);
        uint32_t additionalID1, additionalID2, additionalID3;
        reader->ReadFormID(additionalID1);
        reader->ReadFormID(additionalID2);
        reader->ReadFormID(additionalID3);
        additionalForms[0] = additionalID1;
        additionalForms[1] = additionalID2;
        additionalForms[2] = additionalID3;
    }

    if (reader->version >= 118) {
        uint32_t formID;
        reader->ReadFormID(formID);
        finalForm = formID;
    }
    if (reader->version >= 98)
        reader->ReadBytes(extension, 4);
    if (reader->version >= 101)
        reader->ReadBytes(finalExtension, 4);
}
}   // namespace f4m_1405fd1b0

// @f4 0x1405fde60
namespace f4m_1405fde60 {
// TESRace and its component bases are named by their RTTI vtables.
class TESForm;
class TESDescription;
class TESSpellList;
class BGSSkinForm;
class BGSBipedObjectForm;
class BaseFormComponent;
class BGSAttackDataForm;
class BSFixedString;

void FUN_140151e30(TESForm*) throw();
void FUN_14014fa00(TESDescription*) throw();
void FUN_1401667d0(TESSpellList*) throw();
void FUN_1401471d0(BGSSkinForm*) throw();
void FUN_1401389d0(BGSBipedObjectForm*) throw();
void FUN_140140f00(BaseFormComponent*) throw();
void FUN_1401380f0(BGSAttackDataForm*) throw();
void FUN_1401b2cf0(BSFixedString*) throw();
void FUN_141b41ca0(BSFixedString*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() throw() { FUN_140151e30(this); }
    virtual void InitializeForm() = 0;
protected:
    unsigned char formState[0x12];
    uint8_t formType;
    unsigned char formTail[5];
};

class BSFixedString {
public:
    BSFixedString() throw() { FUN_141b41ca0(this); }
    struct EmptyName {};
    BSFixedString(EmptyName) throw() { FUN_1401b2cf0(this); }
private:
    const char* data;
};

class TESFullName {
public:
    TESFullName() throw() : name(BSFixedString::EmptyName()) {}
    virtual const char* GetName();
private:
    BSFixedString name;
};

class __declspec(novtable) TESDescription {
public:
    TESDescription() throw() { FUN_14014fa00(this); }
    virtual void Describe() = 0;
private:
    unsigned char descriptionState[0x10];
};

class __declspec(novtable) TESSpellList {
public:
    TESSpellList() throw() { FUN_1401667d0(this); }
    virtual void InitializeSpells() = 0;
private:
    void* spells;
};

class __declspec(novtable) BGSSkinForm {
public:
    BGSSkinForm() throw() { FUN_1401471d0(this); }
    virtual void InitializeSkin() = 0;
private:
    void* skin;
};

class __declspec(novtable) BGSBipedObjectForm {
public:
    BGSBipedObjectForm() throw() { FUN_1401389d0(this); }
    virtual void InitializeBiped() = 0;
private:
    uint32_t bipedFlags;
};

class __declspec(novtable) IKeywordFormBase {
public:
    virtual bool HasKeyword(const void*) = 0;
private:
    unsigned char keywordState[0x10];
};

class __declspec(novtable) BaseFormComponent {
public:
    BaseFormComponent() throw() { FUN_140140f00(this); }
    virtual void InitializeKeywords() = 0;
};

class __declspec(novtable) BGSAttackDataForm {
public:
    BGSAttackDataForm() throw() { FUN_1401380f0(this); }
    virtual void InitializeAttacks() = 0;
private:
    void* attackData;
};

class __declspec(novtable) BGSPropertySheet {
public:
    BGSPropertySheet() throw() : properties(0) {}
    virtual void InitializeProperties() = 0;
private:
    void* properties;
};

class __declspec(novtable) BGSPreloadable {
public:
    virtual void Preload() = 0;
};

class __declspec(novtable) Model_FUN_14015fd20 {
public:
    Model_FUN_14015fd20() throw();
    virtual void LoadModel();
private:
    unsigned char modelState[0x28];
};

class BGSTextureModel : public Model_FUN_14015fd20 {
public:
    void LoadModel();
};

class BGSBehaviorGraphModel : public Model_FUN_14015fd20 {
public:
    void LoadModel();
};

class BGSSoundTagComponent {
public:
    BGSSoundTagComponent() throw();
private:
    void* soundTag;
};

class RaceData_FUN_140046dd0 {
public:
    RaceData_FUN_140046dd0() throw();
private:
    unsigned char raceData[0x18];
};

class RaceData_FUN_140169080 {
public:
    RaceData_FUN_140169080() throw();
private:
    unsigned char raceData[0x10];
};

class RaceArray {
    class Allocator_FUN_141b10fd0 : public BSTArrayHeapAllocator {
    public:
        Allocator_FUN_141b10fd0() throw();
    };
    class Count_FUN_141b10d00 : public BSTArrayBase {
    public:
        Count_FUN_141b10d00() throw();
    };

    Allocator_FUN_141b10fd0 allocator;
    Count_FUN_141b10d00 count;
};

extern const char DAT_143716084[];

#pragma pack(push, 4)
struct RaceBehaviorDefaults {
    uint32_t flags[3];
    const char* behaviorName;
    unsigned char behaviorState[8];
    void* resolvedBehavior;

    RaceBehaviorDefaults() throw()
    {
        behaviorName = DAT_143716084;
        flags[0] = 0;
        flags[1] = 0;
        flags[2] = 0;
        resolvedBehavior = 0;
    }
};
#pragma pack(pop)

// The keyword interface is represented as a separate base to preserve the RTTI subobject layout.
class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BaseFormComponent, public IKeywordFormBase,
                public BGSAttackDataForm, public BGSPropertySheet, public BGSPreloadable {
public:
    TESRace() throw();
    void InitializeForm();
    void Describe();
    void InitializeSpells();
    void InitializeSkin();
    void InitializeBiped();
    void InitializeKeywords();
    bool HasKeyword(const void*);
    void InitializeAttacks();
    void InitializeProperties();
    void Preload();

private:
    Model_FUN_14015fd20 skeletonModels[2];
    Model_FUN_14015fd20 bodyModels[2];
    unsigned char modelOverrides[0x108];
    BGSTextureModel textureModels[2];
    BGSBehaviorGraphModel behaviorGraphs[2];
    BSFixedString firstModelNames[2];

    BSFixedString secondModelNames[2];
    unsigned char secondModelState[0x18];
    BGSSoundTagComponent soundTag;
    RaceData_FUN_140046dd0 soundData;
    BSFixedString firstRaceName;
    unsigned char raceStateA[0x30];
    BSFixedString secondRaceNames[32];
    unsigned char raceStateB[0x100];
    RaceArray firstRaceArray;
    unsigned char raceStateC[0x28];
    RaceArray secondRaceArray;
    RaceArray thirdRaceArray;
    unsigned char raceStateD[0xc];
    RaceBehaviorDefaults behaviorDefaults;
    unsigned char raceStateF[0x40];
    RaceData_FUN_140169080 firstBehaviorData;
    RaceData_FUN_140169080 secondBehaviorData;
};

extern const char DAT_143716084[];
void FUN_1405fe4c0(TESRace*) throw();

// src: RTTI for the derived and component classes.
TESRace::TESRace() throw()

{
    enum { kRaceFormType = 0x11 };
    formType = kRaceFormType;
    FUN_1405fe4c0(this);
}
}   // namespace f4m_1405fde60
