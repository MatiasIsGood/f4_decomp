// src/f4staging/f4blk_1403b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403bb610
namespace f4m_1403bb610 {
struct Arg1;

struct Arg1
{
	char pad00[0x98];
	unsigned __int64 u98;
};

extern unsigned __int64 DAT_1458d4660;
void FUN_140180860(unsigned __int64, Arg1*, unsigned __int64, unsigned int);

void FUN_1403bb610(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	if (!apArg1->u98)
	{
	apArg1->u98 = auiArg0;
	}
	FUN_140180860(DAT_1458d4660, apArg1, auiArg2, 0);
}
}   // namespace f4m_1403bb610

// @f4 0x1403bb640
namespace f4m_1403bb640 {
// Reasoned: sets the object at 0xc8 unless flag 1 (at 0x40) is set.
struct FUN_1403bb640_Object
{
    void FUN_1403bb640(void* object);

    uint8_t unk00[0x40];
    uint8_t flags;  // 0x40
    uint8_t unk41[0x87];
    void*   object; // 0xc8
};

void FUN_1403bb640_Object::FUN_1403bb640(void* value)
{
    if (!(flags & 1))
        object = value;
}
}   // namespace f4m_1403bb640

// @f4 0x1403bb8f0
namespace f4m_1403bb8f0 {
// addr: 0x1403bb8f0
// src: public PC_PDB_2019 0x1403bb8f0

class TESObjectCELL_1403bb8f0;

class TESFile_1403bb8f0
{
public:
    TESFile_1403bb8f0* FUN_140132360();
    uint32_t FUN_14012f470(TESObjectCELL_1403bb8f0* apCell) const;
};

class TESForm_1403bb8f0
{
public:
    TESFile_1403bb8f0* FUN_140153690(int32_t aiIndex);
};

class TESObjectCELL_1403bb8f0 : public TESForm_1403bb8f0
{
public:
    uint32_t FUN_1403bb8f0(TESFile_1403bb8f0* apFile);

    char pad00[0x40];
    uint8_t cellFlags;       // +0x40
    char pad41[0xc8 - 0x41];
    uint32_t tempDataOffset; // +0xc8
};

// TESObjectCELL::GetTempDataOffset
uint32_t TESObjectCELL_1403bb8f0::FUN_1403bb8f0(TESFile_1403bb8f0* apFile)
{
    uint32_t result = 0;
    if (cellFlags & 1)
    {
        TESFile_1403bb8f0* parent = apFile->FUN_140132360();
        TESFile_1403bb8f0* file = FUN_140153690(0);
        if ((parent ? parent : apFile) == file)
        {
            result = tempDataOffset;
        }
        else
        {
            result = apFile->FUN_14012f470(this);
        }
    }
    return result;
}
}   // namespace f4m_1403bb8f0

// @f4 0x1403bb970
namespace f4m_1403bb970 {
struct TESFile;

struct Target {
    uint8_t data[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    uint32_t value;
};

extern "C" TESFile* FUN_140132360(void* p);
extern "C" TESFile* FUN_140153690(void* form, int idx);
extern "C" void FUN_14012f530(void* a, void* b, uint32_t c);

void FUN_1403bb970(Target* obj, void* file, uint32_t val)
{
    if (obj->flags & 1)
    {
        TESFile* over = FUN_140132360(file);
        TESFile* f = FUN_140153690(obj, 0);
        TESFile* cmp = over ? over : (TESFile*)file;
        if (cmp == f)
        {
            obj->value = val;
            return;
        }
        FUN_14012f530(file, obj, val);
    }
}
}   // namespace f4m_1403bb970

// @f4 0x1403bba00
namespace f4m_1403bba00 {
// addr: 0x1403bba00
// src: public PC_PDB_2019 0x1403bba00

class TESObjectCELL_1403bba00;

struct InteriorData_1403bba00
{
    char pad00[0x88];
    uint32_t offset;
};

class TESFile_1403bba00
{
public:
    TESFile_1403bba00* FUN_140132360();
    uint32_t FUN_14012f4d0(TESObjectCELL_1403bba00* apCell) const;
};

class TESForm_1403bba00
{
public:
    TESFile_1403bba00* FUN_140153690(int32_t aiIndex);
};

class TESObjectCELL_1403bba00 : public TESForm_1403bba00
{
public:
    uint32_t FUN_1403bba00(TESFile_1403bba00* apFile);

    char pad00[0x40];
    uint8_t cellFlags;
    char pad41[0x50 - 0x41];
    InteriorData_1403bba00* data;
};

uint32_t TESObjectCELL_1403bba00::FUN_1403bba00(TESFile_1403bba00* apFile)
{
    uint32_t result = 0;
    if (cellFlags & 1)
    {
        TESFile_1403bba00* parent = apFile->FUN_140132360();
        TESFile_1403bba00* file = FUN_140153690(0);
        if ((parent ? parent : apFile) == file)
        {
            if ((cellFlags & 1) && data)
                result = data->offset;
        }
        else
        {
            result = apFile->FUN_14012f4d0(this);
        }
    }
    return result;
}
}   // namespace f4m_1403bba00

// @f4 0x1403bba90
namespace f4m_1403bba90 {
// When the object is active: if the reference (or its base object) is the object's own owner, stores the value in the
// owner's extra data; otherwise forwards the value to the reference.

struct OwnerExtra
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;     // 40
	uint64_t unk48;     // 48
	uint64_t unk50;     // 50
	uint64_t unk58;     // 58
	uint64_t unk60;     // 60
	uint64_t unk68;     // 68
	uint64_t unk70;     // 70
	uint64_t unk78;     // 78
	uint64_t unk80;     // 80
	uint32_t value;     // 88
};

struct ValueTarget;

struct ValueOwner
{
	ValueTarget* FUN_140153690(uint32_t a_index);  // owner
	void FUN_1403bba90(ValueTarget* a_target, uint32_t a_value);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint8_t flags;        // 40
	uint8_t unk41;        // 41
	uint16_t unk42;       // 42
	uint32_t unk44;       // 44
	uint64_t unk48;       // 48
	OwnerExtra* extra;    // 50
};

struct ValueTarget
{
	ValueTarget* FUN_140132360();                               // base object
	void FUN_14012f600(ValueOwner* a_owner, uint32_t a_value);  // set value
};

void ValueOwner::FUN_1403bba90(ValueTarget* a_target, uint32_t a_value)
{
	if (!(flags & 1))
		return;
	ValueTarget* base = a_target->FUN_140132360();
	ValueTarget* owner = FUN_140153690(0);
	if ((base ? base : a_target) == owner) {
		if ((flags & 1) && extra)
			extra->value = a_value;
	} else {
		a_target->FUN_14012f600(this, a_value);
	}
}
}   // namespace f4m_1403bba90
