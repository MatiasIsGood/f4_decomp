// src/f4staging/f4blk_140710000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14071f070
namespace f4m_14071f070 {
// src: modding community (TESForm_14071f070, formType at 0x1A)
struct TESForm_14071f070
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_14071f070* const& form);

struct FormTypeFilter_14071f070
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_14071f070(const FormTypeFilter_14071f070* filter, TESForm_14071f070* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_14071f070

// @f4 0x14071f0b0
namespace f4m_14071f0b0 {
void FUN_1400115b0(void* apArg1);

int FUN_14071f0b0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14071f0b0

// @f4 0x14071f0f0
namespace f4m_14071f0f0 {
struct Form_14071f0f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14071f0f0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_14071f0f0** form);

struct Functor_14071f0f0
{
    const uint8_t* formType;
    Collector_14071f0f0** collector;

    uint32_t operator()(Form_14071f0f0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_14071f0f0(Functor_14071f0f0* self, Form_14071f0f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_14071f0f0

// @f4 0x14071f130
namespace f4m_14071f130 {
// src: PC_PDB_2019 0x14071f130 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TESPackage
{
protected:
    TESPackage();
    virtual ~TESPackage();
    uint8_t pad08[0xc0];
};

struct BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d
{
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_1da9
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_1da9() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D0
{
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D0() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D4
{
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D4() : unk00(0) {}

    uint32_t unk00;   // 00
};

class DialoguePackage : public TESPackage
{
public:
    DialoguePackage();

    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d hTalkingActor;   // C8 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_1da9 hGenericSecondLoc;   // CC BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D0 hActor;   // D0 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D4 hTargetActor;   // D4 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    bool bActorHeadTrack;   // D8
    bool bCreatedPack;   // D9
    float fEventWaitTimer;   // DC
    float fListenTimer;   // E0
    bool bSceneGenerated;   // E4
};

DialoguePackage::DialoguePackage()
    : TESPackage(), hTalkingActor(), hGenericSecondLoc(), hActor(), hTargetActor(), bActorHeadTrack(true), bCreatedPack(false), fEventWaitTimer(0.0f), fListenTimer(0.0f)
{
}
}   // namespace f4m_14071f130

// @f4 0x14071f190
namespace f4m_14071f190 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142cfbf08[];

uint64_t FUN_14071f190(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfbf08);
    FUN_140151bd0(0x52, arg1);
    return arg1;
}
}   // namespace f4m_14071f190

// @f4 0x14071f1c0
namespace f4m_14071f1c0 {
uint64_t FUN_140151c30(uint8_t);
uint64_t FUN_140151af0(uint64_t);

extern unsigned char DAT_142cfbf08[];

uint64_t FUN_14071f1c0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfbf08);
    FUN_140151c30(0x52);
    return FUN_140151af0(arg1);
}
}   // namespace f4m_14071f1c0

// @f4 0x14071f1f0
namespace f4m_14071f1f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f52aa0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14071f1f0(void* apArg1, int apArg2)
{
    FUN_140f52aa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14071f1f0

// @f4 0x14071f250
namespace f4m_14071f250 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cfbf08[];
extern unsigned char DAT_1438cc980[];
void* FUN_140151af0(void*);
void* FUN_140151c30(unsigned char, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14071f250(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfbf08;
    FUN_140151c30(0x52, apArg2);
    FUN_140151af0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14071f250

// @f4 0x14071f2c0
namespace f4m_14071f2c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140717890(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14071f2c0(void* apArg1, int apArg2)
{
    FUN_140717890(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14071f2c0

// @f4 0x14071f330
namespace f4m_14071f330 {
class MemoryManager;
class TESPackage;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESPackage* FUN_140717820(void* storage);

class PackageCreator {
public:
    virtual ~PackageCreator();
    virtual TESPackage* Create();
};

// src: RTTI identifies PackageCreator and TESPackage. Create describes the guarded construction.
TESPackage* PackageCreator::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xc8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140717820(storage);
    }
    return nullptr;
}
}   // namespace f4m_14071f330

// @f4 0x14071f4c0
namespace f4m_14071f4c0 {
// src: RTTI .?AVPackageCreator@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class PackageCreator {
public:
    virtual uint32_t FUN_14071f4c0();  // vtable slot 3
    virtual uint32_t FUN_14071f510();  // vtable slot 5
    virtual uint32_t FUN_14071f4f0();  // vtable slot 6
};

// Returns the constant 82 for this class.
uint32_t PackageCreator::FUN_14071f4c0()
{
    return 82;
}
}   // namespace f4m_14071f4c0

// @f4 0x14071f4d0
namespace f4m_14071f4d0 {
class PackageCreator {
public:
    virtual const char* GetFormName() const;
};

// src: RTTI identifies the factory. The form factory interface defines the name accessor.
const char* PackageCreator::GetFormName() const
{
    return "Package";
}
}   // namespace f4m_14071f4d0

// @f4 0x14071f4e0
namespace f4m_14071f4e0 {
struct Record_14071f4e0
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned int flags;
};

// src: reasoned - returns the inverse of flag bit twenty-eight.
unsigned char IsFlagTwentyEightClear(const Record_14071f4e0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 28);
    return static_cast<unsigned char>(static_cast<unsigned char>(~bits) & 1ULL);
}
}   // namespace f4m_14071f4e0

// @f4 0x14071f4f0
namespace f4m_14071f4f0 {
// src: RTTI .?AVPackageCreator@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class PackageCreator {
public:
    virtual uint32_t FUN_14071f4c0();  // vtable slot 3
    virtual uint32_t FUN_14071f510();  // vtable slot 5
    virtual uint32_t FUN_14071f4f0();  // vtable slot 6
};

// Returns the constant 5 for this class.
uint32_t PackageCreator::FUN_14071f4f0()
{
    return 5;
}
}   // namespace f4m_14071f4f0

// @f4 0x14071f500
namespace f4m_14071f500 {
class PackageCreator {
public:
    virtual const char* GetObjectName() const;
};

// src: RTTI identifies the factory. The form factory interface defines the name accessor.
const char* PackageCreator::GetObjectName() const
{
    return "Package";
}
}   // namespace f4m_14071f500

// @f4 0x14071f510
namespace f4m_14071f510 {
// src: RTTI .?AVPackageCreator@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class PackageCreator {
public:
    virtual uint32_t FUN_14071f4c0();  // vtable slot 3
    virtual uint32_t FUN_14071f510();  // vtable slot 5
    virtual uint32_t FUN_14071f4f0();  // vtable slot 6
};

// Returns the constant 47 for this class.
uint32_t PackageCreator::FUN_14071f510()
{
    return 47;
}
}   // namespace f4m_14071f510

// @f4 0x14071f520
namespace f4m_14071f520 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
};

void* FUN_14071f520(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_14071f520

// @f4 0x14071f530
namespace f4m_14071f530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_14071f530(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_14071f530

// @f4 0x14071f540
namespace f4m_14071f540 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_14071f540(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14071f540

// @f4 0x14071f550
namespace f4m_14071f550 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    unsigned char padc0;
    unsigned char padc1;
    unsigned char padc2;
    unsigned char padc3;
    unsigned int unkc4;
};

unsigned int FUN_14071f550(C* self)
{
    return self->unkc4;
}
}   // namespace f4m_14071f550

// @f4 0x14071f560
namespace f4m_14071f560 {
struct UnkObject {
    uint16_t unk00;
    uint8_t unk02;
};

unsigned int FUN_14071f560(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_14071f560

// @f4 0x14071f570
namespace f4m_14071f570 {
struct UnkObject {
    uint8_t unk00;
    int8_t unk01;
};

int FUN_14071f570(UnkObject* self) {
    return self->unk01;
}
}   // namespace f4m_14071f570

// @f4 0x14071f580
namespace f4m_14071f580 {
// src: reasoned name: reads a signed byte and widens it to int.
int ReadSignedByte(const signed char *value) { return *value; }
}   // namespace f4m_14071f580

// @f4 0x14071f590
namespace f4m_14071f590 {
struct Record_14071f590
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char FUN_14071f590(const Record_14071f590* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14071f590

// @f4 0x14071f5a0
namespace f4m_14071f5a0 {
struct Record_14071f5a0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char FUN_14071f5a0(const Record_14071f5a0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 29);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14071f5a0

// @f4 0x14071f5b0
namespace f4m_14071f5b0 {
struct Flags
{
	char pad00[0x2a];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_14071f5b0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14071f5b0

// @f4 0x14071f5c0
namespace f4m_14071f5c0 {
// Reasoned: bit 3 of the flags at 0x43c.
struct FUN_14071f5c0_Object
{
    bool FUN_14071f5c0() const;
    bool IsBit() const { return bit3 ? true : false; }

    uint8_t  unk00[0x43c];
    uint32_t unkLow : 3; // 0x43c
    uint32_t bit3 : 1;
    uint32_t unkHigh : 28;
};

bool FUN_14071f5c0_Object::FUN_14071f5c0() const
{
    return IsBit();
}
}   // namespace f4m_14071f5c0

// @f4 0x14071f5d0
namespace f4m_14071f5d0 {
class TESPackage;

bool FUN_14071f5d0(const TESPackage*)
{
    return true;
}
}   // namespace f4m_14071f5d0

// @f4 0x14071f5e0
namespace f4m_14071f5e0 {
// FUN_14071f5e0: whether the 32-bit value at +0x0C is not zero.
// src: reasoned (name unknown)
struct Object_14071f5e0 {
    uint64_t unk00;  // 00
    uint32_t unk08;  // 08
    uint32_t value;  // 0C

    bool FUN_14071f5e0();
};

bool Object_14071f5e0::FUN_14071f5e0()
{
    return value != 0;
}
}   // namespace f4m_14071f5e0

// @f4 0x14071f5f0
namespace f4m_14071f5f0 {
struct Record_14071f5f0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char FUN_14071f5f0(const Record_14071f5f0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 20);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14071f5f0

// @f4 0x14071f600
namespace f4m_14071f600 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
};

void* FUN_14071f600(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_14071f600

// @f4 0x14071f610
namespace f4m_14071f610 {
// Stand-in for the object whose 32-bit field at 0x10 is read.
struct UnkObject_14071f610 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

uint32_t FUN_14071f610(UnkObject_14071f610* self)
{
    return self->unk10;
}
}   // namespace f4m_14071f610

// @f4 0x14071f620
namespace f4m_14071f620 {
struct UnkObject {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
};

unsigned int FUN_14071f620(UnkObject* self) {
    return self->unk03;
}
}   // namespace f4m_14071f620

// @f4 0x14071f630
namespace f4m_14071f630 {
struct Flags
{
	char pad00[0x2a];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
};

bool FUN_14071f630(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14071f630

// @f4 0x14071f640
namespace f4m_14071f640 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void FUN_14071f640(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xfffb;
	return;
	}
	apThis->u2a = apThis->u2a | 4;
}
}   // namespace f4m_14071f640

// @f4 0x14071f660
namespace f4m_14071f660 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void FUN_14071f660(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xfffe;
	return;
	}
	apThis->u2a = apThis->u2a | 1;
}
}   // namespace f4m_14071f660

// @f4 0x14071f680
namespace f4m_14071f680 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void FUN_14071f680(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xffef;
	return;
	}
	apThis->u2a = apThis->u2a | 0x10;
}
}   // namespace f4m_14071f680

// @f4 0x14071f6a0
namespace f4m_14071f6a0 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void FUN_14071f6a0(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xfff7;
	return;
	}
	apThis->u2a = apThis->u2a | 8;
}
}   // namespace f4m_14071f6a0

// @f4 0x14071f6c0
namespace f4m_14071f6c0 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void FUN_14071f6c0(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xfffd;
	return;
	}
	apThis->u2a = apThis->u2a | 2;
}
}   // namespace f4m_14071f6c0

// @f4 0x14071f6e0
namespace f4m_14071f6e0 {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned short u2a;
};



void FUN_14071f6e0(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u2a = apThis->u2a & 0xffdf;
	return;
	}
	apThis->u2a = apThis->u2a | 0x20;
}
}   // namespace f4m_14071f6e0

// @f4 0x14071f700
namespace f4m_14071f700 {
// FUN_14071f700: sets or clears flag 0x40 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct Object_14071f700 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t unk28;  // 28
    uint16_t flags;  // 2A

    void FUN_14071f700(bool a_set);
};

void Object_14071f700::FUN_14071f700(bool a_set)
{
    if (a_set) {
        flags |= 0x40;
    } else {
        flags &= ~0x40;
    }
}
}   // namespace f4m_14071f700

// @f4 0x14071f720
namespace f4m_14071f720 {
// FUN_14071f720: sets or clears flag 0x80000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f720 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_14071f720(bool a_set);
};

void Object_14071f720::FUN_14071f720(bool a_set)
{
    if (a_set) {
        flags |= 0x80000;
    } else {
        flags &= ~0x80000u;
    }
}
}   // namespace f4m_14071f720

// @f4 0x14071f740
namespace f4m_14071f740 {
// FUN_14071f740: sets or clears flag 0x40000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_14071f740(bool a_set);
};

void Object_14071f740::FUN_14071f740(bool a_set)
{
    if (a_set) {
        flags |= 0x40000;
    } else {
        flags &= ~0x40000u;
    }
}
}   // namespace f4m_14071f740

// @f4 0x14071f760
namespace f4m_14071f760 {
// FUN_14071f760: sets or clears flag 0x20000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f760 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_14071f760(bool a_set);
};

void Object_14071f760::FUN_14071f760(bool a_set)
{
    if (a_set) {
        flags |= 0x20000;
    } else {
        flags &= ~0x20000u;
    }
}
}   // namespace f4m_14071f760

// @f4 0x14071f780
namespace f4m_14071f780 {
struct TargetData
{
    uint8_t unknown000[0x20];
    uint32_t flags;
};

void FUN_14071f780(TargetData* object, bool enabled)
{
    if (!enabled)
        object->flags |= 0x8000000;
    else
        object->flags &= 0xf7ffffff;
}
}   // namespace f4m_14071f780

// @f4 0x14071f7a0
namespace f4m_14071f7a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void FUN_14071f7a0(UnkObject* self, void* value) {
    self->unk68 = value;
}
}   // namespace f4m_14071f7a0

// @f4 0x14071f7b0
namespace f4m_14071f7b0 {
// FUN_14071f7b0: sets or clears flag 0x4000000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f7b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_14071f7b0(bool a_set);
};

void Object_14071f7b0::FUN_14071f7b0(bool a_set)
{
    if (a_set) {
        flags |= 0x4000000;
    } else {
        flags &= ~0x4000000u;
    }
}
}   // namespace f4m_14071f7b0

// @f4 0x14071f7d0
namespace f4m_14071f7d0 {
// FUN_14071f7d0: sets or clears flag 0x400000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f7d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_14071f7d0(bool a_set);
};

void Object_14071f7d0::FUN_14071f7d0(bool a_set)
{
    if (a_set) {
        flags |= 0x400000;
    } else {
        flags &= ~0x400000u;
    }
}
}   // namespace f4m_14071f7d0

// @f4 0x14071f7f0
namespace f4m_14071f7f0 {
// FUN_14071f7f0: sets or clears flag 0x800000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f7f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_14071f7f0(bool a_set);
};

void Object_14071f7f0::FUN_14071f7f0(bool a_set)
{
    if (a_set) {
        flags |= 0x800000;
    } else {
        flags &= ~0x800000u;
    }
}
}   // namespace f4m_14071f7f0

// @f4 0x14071f810
namespace f4m_14071f810 {
// FUN_14071f810: sets or clears flag 0x40 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f810 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_14071f810(bool a_set);
};

void Object_14071f810::FUN_14071f810(bool a_set)
{
    if (a_set) {
        flags |= 0x40;
    } else {
        flags &= ~0x40;
    }
}
}   // namespace f4m_14071f810

// @f4 0x14071f830
namespace f4m_14071f830 {
// FUN_14071f830: sets or clears flag 0x100 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f830 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_14071f830(bool a_set);
};

void Object_14071f830::FUN_14071f830(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace f4m_14071f830

// @f4 0x14071f850
namespace f4m_14071f850 {
// FUN_14071f850: sets or clears flag 0x20 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f850 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_14071f850(bool a_set);
};

void Object_14071f850::FUN_14071f850(bool a_set)
{
    if (a_set) {
        flags |= 0x20;
    } else {
        flags &= ~0x20;
    }
}
}   // namespace f4m_14071f850

// @f4 0x14071f870
namespace f4m_14071f870 {
// FUN_14071f870: sets or clears flag 0x8 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f870 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_14071f870(bool a_set);
};

void Object_14071f870::FUN_14071f870(bool a_set)
{
    if (a_set) {
        flags |= 0x8;
    } else {
        flags &= ~0x8;
    }
}
}   // namespace f4m_14071f870

// @f4 0x14071f890
namespace f4m_14071f890 {
void FUN_14071f890(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}
}   // namespace f4m_14071f890

// @f4 0x14071f8b0
namespace f4m_14071f8b0 {
// FUN_14071f8b0: sets or clears flag 0x80 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f8b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_14071f8b0(bool a_set);
};

void Object_14071f8b0::FUN_14071f8b0(bool a_set)
{
    if (a_set) {
        flags |= 0x80;
    } else {
        flags &= ~0x80;
    }
}
}   // namespace f4m_14071f8b0

// @f4 0x14071f8d0
namespace f4m_14071f8d0 {
struct Obj_FUN_14071f8d0 {
    char pad[0x28];
    uint16_t flags;
};

void FUN_14071f8d0(Obj_FUN_14071f8d0* self, bool set) {
    if (set)
        self->flags |= 0x400;
    else
        self->flags &= ~0x400;
}
}   // namespace f4m_14071f8d0

// @f4 0x14071f8f0
namespace f4m_14071f8f0 {
// FUN_14071f8f0: sets or clears flag 0x4 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f8f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_14071f8f0(bool a_set);
};

void Object_14071f8f0::FUN_14071f8f0(bool a_set)
{
    if (a_set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}
}   // namespace f4m_14071f8f0

// @f4 0x14071f910
namespace f4m_14071f910 {
// FUN_14071f910: sets or clears flag 0x2 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_14071f910(bool a_set);
};

void Object_14071f910::FUN_14071f910(bool a_set)
{
    if (a_set) {
        flags |= 0x2;
    } else {
        flags &= ~0x2;
    }
}
}   // namespace f4m_14071f910

// @f4 0x14071f930
namespace f4m_14071f930 {
// FUN_14071f930: sets or clears flag 0x10 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f930 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_14071f930(bool a_set);
};

void Object_14071f930::FUN_14071f930(bool a_set)
{
    if (a_set) {
        flags |= 0x10;
    } else {
        flags &= ~0x10;
    }
}
}   // namespace f4m_14071f930

// @f4 0x14071f950
namespace f4m_14071f950 {
// FUN_14071f950: sets or clears flag 0x200 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object_14071f950 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void FUN_14071f950(bool a_set);
};

void Object_14071f950::FUN_14071f950(bool a_set)
{
    if (a_set) {
        flags |= 0x200;
    } else {
        flags &= ~0x200;
    }
}
}   // namespace f4m_14071f950

// @f4 0x14071f970
namespace f4m_14071f970 {
// FUN_14071f970: sets or clears flag 0x200000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f970 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_14071f970(bool a_set);
};

void Object_14071f970::FUN_14071f970(bool a_set)
{
    if (a_set) {
        flags |= 0x200000;
    } else {
        flags &= ~0x200000u;
    }
}
}   // namespace f4m_14071f970

// @f4 0x14071f990
namespace f4m_14071f990 {
struct TargetData
{
    uint8_t unknown000[0x20];
    uint32_t flags;
};

void FUN_14071f990(TargetData* object, uint8_t enabled)
{
    if (!enabled)
        object->flags |= 0x10000000;
    else
        object->flags &= 0xefffffff;
}
}   // namespace f4m_14071f990

// @f4 0x14071f9b0
namespace f4m_14071f9b0 {
// FUN_14071f9b0: sets or clears flag 0x100000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071f9b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_14071f9b0(bool a_set);
};

void Object_14071f9b0::FUN_14071f9b0(bool a_set)
{
    if (a_set) {
        flags |= 0x100000;
    } else {
        flags &= ~0x100000u;
    }
}
}   // namespace f4m_14071f9b0

// @f4 0x14071f9d0
namespace f4m_14071f9d0 {
// Stand-in for the object whose 32-bit field at 0x8 is written.
struct UnkObject_14071f9d0 {
    uint64_t unk00;
    uint32_t unk08;
};

void FUN_14071f9d0(UnkObject_14071f9d0* self, uint32_t value)
{
    self->unk08 = value;
}
}   // namespace f4m_14071f9d0

// @f4 0x14071f9e0
namespace f4m_14071f9e0 {
struct Object_14071f9e0
{
    void FUN_14071f9e0(bool set);

    uint8_t  unk00[0x20];
    uint32_t flags; // 0x20
};

// Sets or clears flag 0x2000.
void Object_14071f9e0::FUN_14071f9e0(bool set)
{
    if (set)
    {
        flags |= 0x2000;
    }
    else
    {
        flags &= ~0x2000u;
    }
}
}   // namespace f4m_14071f9e0

// @f4 0x14071fa00
namespace f4m_14071fa00 {
// FUN_14071fa00: sets or clears flag 0x20000000 of the flags at +0x20.
// src: reasoned (name unknown)
struct Object_14071fa00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t flags;  // 20

    void FUN_14071fa00(bool a_set);
};

void Object_14071fa00::FUN_14071fa00(bool a_set)
{
    if (a_set) {
        flags |= 0x20000000;
    } else {
        flags &= ~0x20000000u;
    }
}
}   // namespace f4m_14071fa00

// @f4 0x14071fa20
namespace f4m_14071fa20 {
extern void* DAT_142cfc080[];

void** FUN_14071fa20(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142cfc080;
	return apThis;
}
}   // namespace f4m_14071fa20

// @f4 0x14071fa80
namespace f4m_14071fa80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_143743128[];
extern unsigned char DAT_143743150[];
extern unsigned char DAT_1438cc980[];
void* FUN_1407264f0(void*);
void* FUN_140726960(void*, void*, int);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
Object3* FUN_142936c62(void*, int, void*, void*, int);

void FUN_14071fa80(Object* apArg1, void* apArg2)
{
    Object3* result = (Object3*)(FUN_142936c62(apArg2, 0, DAT_143743128, DAT_143743150, 0));
    void* value9 = 0;
    if (result != 0)
    {
        if (apArg1->m8 != 0)
        {
            apArg1->m8->vf0(0 + 1);
            apArg1->m8 = 0;
        }
        void* value8 = 0;
        if (result->m8 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0);
            void* value6 = 0;
            if (result4 != 0)
            {
                void* result5 = FUN_1407264f0(result4);
                value6 = result5;
            }
            apArg1->m8 = (Object2*)value6;
            FUN_140726960(value6, result->m8, 0);
            value8 = value6;
        }
        value9 = value8;
    }
}
}   // namespace f4m_14071fa80

// @f4 0x14071fb50
namespace f4m_14071fb50 {
// Compares this ambush package data with another package data: they differ when the other is not ambush data, when
// only one has data at +8, or when FUN_140726b70 says the two differ.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// The object at +8 of an ambush package data (its type is not named by an allowed source)
class AmbushPackageData008
{
public:
    bool FUN_140726b70(const AmbushPackageData008* other) const;   // whether the two differ
};

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESAmbushPackageData; TESPackageData first); its field is named by its offset
class TESAmbushPackageData : public TESPackageData
{
public:
    bool FUN_14071fb50(TESPackageData* other);   // TESPackageData slot 02 of the symbol map's TESAmbushPackageData vtable

    AmbushPackageData008* unknown008;   // 08
};

bool TESAmbushPackageData::FUN_14071fb50(TESPackageData* other)
{
    TESAmbushPackageData* ambush = dynamic_cast<TESAmbushPackageData*>(other);
    if (!ambush)
        return true;
    if (unknown008)
    {
        if (unknown008->FUN_140726b70(ambush->unknown008))
            return true;
    }
    else if (ambush->unknown008)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_14071fb50

// @f4 0x14071fbc0
namespace f4m_14071fbc0 {
// src: RTTI .?AVTESAmbushPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESAmbushPackageData {
public:
    virtual void FUN_14071fbc0();  // vtable slot 3
};

// Does nothing in this class.
void TESAmbushPackageData::FUN_14071fbc0()
{
}
}   // namespace f4m_14071fbc0

// @f4 0x14071fbd0
namespace f4m_14071fbd0 {
class TESForm;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Copy(TESPackageData* apSource, TESForm* apOwner);
    virtual bool Compare(TESPackageData* apOther);
    virtual void InitItem(TESForm* apForm);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESAmbushPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pAmbushLocation;
};

// src: PC_PDB_2019 0x14071fbd0
void TESAmbushPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pAmbushLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pAmbushLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_14071fbd0

// @f4 0x14071fc50
namespace f4m_14071fc50 {
extern "C" void FUN_140d06e20(void* source, void* destination, uint32_t size, uint32_t count);
extern "C" void* FUN_1407264f0(void* object);
extern "C" void FUN_140728860(void* object, void* source);
extern "C" void FUN_141b0f450(void* manager, void* state);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The object receiving the new element.  src: reasoned name
struct Holder
{
    uint8_t m_auGap00[8];
    void* m_pField08;  // 0x08
};

// src: reasoned name — creates the element when the source byte is set.
void FUN_14071fc50(Holder* self, void* source)
{
    uint8_t value = 0;
    FUN_140d06e20(source, &value, 1, 1);

    if (value == 0)
        return;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* object = ((MemoryManager*)DAT_1438cc980)->Allocate(0x20, 0, false);
    if (object)
        object = FUN_1407264f0(object);

    self->m_pField08 = object;
    FUN_140728860(object, source);
}
}   // namespace f4m_14071fc50

// @f4 0x14071fd00
namespace f4m_14071fd00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Polymorphic object owned by the package data.
class OwnedData
{
public:
    virtual ~OwnedData();
};

// Base of package data blocks.
class TESPackageData
{
public:
    virtual ~TESPackageData() {}
};

// Ambush package data; owns one data object.
class TESAmbushPackageData : public TESPackageData
{
public:
    ~TESAmbushPackageData() throw() { delete data; }

    TESAmbushPackageData* FUN_14071fd00(uint32_t flags);

    OwnedData* data;  // 0x08
};

// Deleting destructor: destroys the object and frees it when asked to.
TESAmbushPackageData* TESAmbushPackageData::FUN_14071fd00(uint32_t flags)
{
    this->TESAmbushPackageData::~TESAmbushPackageData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14071fd00

// @f4 0x14071fd80
namespace f4m_14071fd80 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Base of package data blocks.
class TESPackageData
{
public:
    virtual ~TESPackageData() {}

    TESPackageData* FUN_14071fd80(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
TESPackageData* TESPackageData::FUN_14071fd80(uint32_t flags)
{
    this->TESPackageData::~TESPackageData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14071fd80

// @f4 0x14071fdd0
namespace f4m_14071fdd0 {
class TESPackageData;

bool FUN_14071fdd0(const TESPackageData*)
{
    return true;
}
}   // namespace f4m_14071fdd0

// @f4 0x14071fde0
namespace f4m_14071fde0 {
// Does nothing (an empty override or callback).
void FUN_14071fde0()
{
}
}   // namespace f4m_14071fde0

// @f4 0x14071fdf0
namespace f4m_14071fdf0 {
// Does nothing (an empty override or callback).
void FUN_14071fdf0()
{
}
}   // namespace f4m_14071fdf0

// @f4 0x14071fe00
namespace f4m_14071fe00 {
// src: RTTI .?AVTESPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESPackageData {
public:
    virtual void FUN_14071fe10();  // vtable slot 4
    virtual void FUN_14071fe00();  // vtable slot 5
};

// Does nothing in this class.
void TESPackageData::FUN_14071fe00()
{
}
}   // namespace f4m_14071fe00

// @f4 0x14071fe10
namespace f4m_14071fe10 {
// src: RTTI .?AVTESPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESPackageData {
public:
    virtual void FUN_14071fe10();  // vtable slot 4
    virtual void FUN_14071fe00();  // vtable slot 5
};

// Does nothing in this class.
void TESPackageData::FUN_14071fe10()
{
}
}   // namespace f4m_14071fe10

// @f4 0x14071fe20
namespace f4m_14071fe20 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14071fe20(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14071fe20

// @f4 0x14071fe40
namespace f4m_14071fe40 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14071fe40(void **item);
};

bool HolderStub::FUN_14071fe40(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14071fe40

// @f4 0x14071fe80
namespace f4m_14071fe80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14071fe80(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14071fe80

// @f4 0x14071fe90
namespace f4m_14071fe90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14071fe90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14071fe90

// @f4 0x14071fee0
namespace f4m_14071fee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14071fee0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14071fee0

// @f4 0x14071ff40
namespace f4m_14071ff40 {
void FUN_140011500(void* target);

int32_t FUN_14071ff40(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_14071ff40

// @f4 0x14071ff70
namespace f4m_14071ff70 {
void FUN_1400115b0(void* target);

int32_t FUN_14071ff70(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_14071ff70

// @f4 0x14071fff0
namespace f4m_14071fff0 {
class TESFile;
class TESPackage;
class TESForm;
class IProcedureTreeItem;

void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The form type being loaded, per thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's current form type and remembers the previous one.  src: reasoned name
struct FormTypeScope {
    FormTypeScope(uint32_t auiFormType) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiFormType; }
    void Restore() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);               // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* apBase);                             // BSTArrayBase::BSTArrayBase

// src: modding community
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    // The inlined constructor.
    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019
class BGSPackageDataNameMap {
public:
    // src: PC_PDB_2019
    struct NameMapData {
        const char* pName;
        uint8_t uiUID;
    };

    // The inlined constructor, on allocated memory.
    BGSPackageDataNameMap* Construct()
    {
        uiRefCount = 0;
        NameMapDataArray.Initialize();
        return this;
    }
    void Load(TESFile* apFile);

    uint32_t uiRefCount;
    BSTArray<NameMapData> NameMapDataArray;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: modding community
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apPointer);

    T* pPointer;
};

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    BGSPackageDataList* FUN_1406a6b70();                               // constructor
    void Load(TESFile* apFile, uint32_t auiCount);

    void* pData[3];
};

// src: PC_PDB_2019
struct PACK_CUSTOM_DATA {
    uint32_t iPackageDataCount;
    uint32_t iTemplateParentFormID;
    uint32_t iVersion;
};

IProcedureTreeItem* LoadProcedureTreeItem(TESFile* apFile);

// src: PC_PDB_2019
class TESPackageData {
public:
    virtual void InitItem(TESForm* apOwner);
};

// src: PC_PDB_2019
class TESCustomPackageData : public TESPackageData {
public:
    TESCustomPackageData(TESFile* apFile, PACK_CUSTOM_DATA aCustomData);
    virtual void InitItem(TESForm* apOwner);

    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap> spNameMap;
    TESPackage* pTemplateParent;
    uint16_t iVersion;
    bool bAlwaysRecheckConditions;
};

// src: PC_PDB_2019 0x14071fff0
TESCustomPackageData::TESCustomPackageData(TESFile* apFile, PACK_CUSTOM_DATA aCustomData)
{
    Data.FUN_1406a6b70();
    pProcedureTree = 0;
    spNameMap.pPointer = 0;
    pTemplateParent = 0;
    bAlwaysRecheckConditions = false;

    FormTypeScope scope(0x70);
    iVersion = (uint16_t)aCustomData.iVersion;
    Data.Load(apFile, aCustomData.iPackageDataCount);
    pTemplateParent = (TESPackage*)(uintptr_t)aCustomData.iTemplateParentFormID;
    if (!aCustomData.iTemplateParentFormID) {
        pProcedureTree = LoadProcedureTreeItem(apFile);
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageDataNameMap), 0, false);
        spNameMap = pMemory ? ((BGSPackageDataNameMap*)pMemory)->Construct() : 0;
        spNameMap.pPointer->Load(apFile);
    }
    scope.Restore();
}
}   // namespace f4m_14071fff0
