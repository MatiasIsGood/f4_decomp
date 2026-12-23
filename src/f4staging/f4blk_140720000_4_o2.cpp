// src/f4staging/f4blk_140720000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140724020
namespace f4m_140724020 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_140724020(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140724020

// @f4 0x140724070
namespace f4m_140724070 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
};
extern void* DAT_142cfc3b8[];

Object* FUN_140724070(Object* apThis)
{
	apThis->u18 = 0x1010000;
	apThis->u1c = 0x10000;
	apThis->pVtable = DAT_142cfc3b8;
	apThis->u20 = 0x60001;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u30 = 0;
	apThis->u24 = 0x3f800000;
	apThis->u28 = 0x40000000;
	return apThis;
}
}   // namespace f4m_140724070

// @f4 0x1407240c0
namespace f4m_1407240c0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned char u18;
	unsigned char u19;
	unsigned char u1a;
	unsigned char u1b;
	unsigned char u1c;
	unsigned char u1d;
	unsigned short u1e;
	unsigned short u20;
	unsigned short u22;
	unsigned int u24;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	unsigned char u5;
	unsigned short u6;
	unsigned short u8;
	unsigned short ua;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};

extern void* DAT_142cfc3b8[];

Object* FUN_1407240c0(Object* apThis, Arg1* apArg1)
{
	apThis->pVtable = DAT_142cfc3b8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u30 = (unsigned __int64)apArg1->u14;
	apThis->u18 = (unsigned char)apArg1->u0;
	apThis->u19 = (unsigned char)apArg1->u1;
	apThis->u1a = (unsigned char)apArg1->u2;
	apThis->u1b = (unsigned char)apArg1->u3;
	apThis->u1c = (unsigned char)apArg1->u4;
	apThis->u1d = (unsigned char)apArg1->u5;
	apThis->u1e = (unsigned short)apArg1->u6;
	apThis->u20 = (unsigned short)apArg1->u8;
	apThis->u22 = (unsigned short)apArg1->ua;
	apThis->u24 = apArg1->uc;
	apThis->u28 = apArg1->u10;
	return apThis;
}
}   // namespace f4m_1407240c0

// @f4 0x140724140
namespace f4m_140724140 {
extern unsigned char DAT_142cfc3b8[];

uint64_t FUN_140724140(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfc3b8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    const uint8_t value241 = *reinterpret_cast<const uint8_t*>(arg2);
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(value241));
    const uint8_t value301 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x19) = static_cast<uint8_t>(static_cast<uint32_t>(value301));
    const uint8_t value371 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = static_cast<uint8_t>(static_cast<uint32_t>(value371));
    const uint8_t value441 = *reinterpret_cast<const uint8_t*>(arg2 + 0x3);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1b) = static_cast<uint8_t>(static_cast<uint32_t>(value441));
    const uint8_t value511 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value511));
    const uint16_t value581 = *reinterpret_cast<const uint16_t*>(arg2 + 0x6);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1d) = static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value511)) & 0xffffffffffffff00ULL) | static_cast<uint8_t>(value581 <= 0)));
    const uint16_t value691 = *reinterpret_cast<const uint16_t*>(arg2 + 0x6);
    *reinterpret_cast<uint16_t*>(arg1 + 0x1e) = static_cast<uint16_t>(static_cast<uint32_t>(value691));
    const uint16_t value771 = *reinterpret_cast<const uint16_t*>(arg2 + 0x8);
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(static_cast<uint32_t>(value771));
    const uint16_t value851 = *reinterpret_cast<const uint16_t*>(arg2 + 0xa);
    *reinterpret_cast<uint16_t*>(arg1 + 0x22) = static_cast<uint16_t>(static_cast<uint32_t>(value851));
    const uint32_t value931 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value931;
    const uint32_t value991 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value991;
    return arg1;
}
}   // namespace f4m_140724140

// @f4 0x140724250
namespace f4m_140724250 {
class TESPackageData{public:virtual ~TESPackageData();};extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;void* Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}struct Target{void* field0;void* field8;void* field10;void FUN_1407293e0();Target* FUN_140729200();void FUN_1407297d0(const Target*);};struct Location{virtual ~Location();void* field8;void* field10;void* field18;Location* FUN_1407264f0();void FUN_140726960(const Location*,bool);};class TESUseWeaponPackageData:public TESPackageData{public:Target* target;Location* location;unsigned char b18,b19,b1a,b1b,b1c,b1d;unsigned short s1e,s20,s22;float f24,f28;void* p30;void FUN_140724250(TESPackageData*);};void TESUseWeaponPackageData::FUN_140724250(TESPackageData* value){TESUseWeaponPackageData* other=dynamic_cast<TESUseWeaponPackageData*>(value);if(!other)return;{Target* old=target;if(old){old->FUN_1407293e0();Free(old);}}target=0;if(other->target){Target* p=(Target*)Allocate(sizeof(Target));target=p?p->FUN_140729200():0;target->FUN_1407297d0(other->target);}p30=other->p30;delete location;location=0;if(other->location){Location* p=(Location*)Allocate(sizeof(Location));location=p?p->FUN_1407264f0():0;location->FUN_140726960(other->location,false);}b18=other->b18;b19=other->b19;b1a=other->b1a;b1b=other->b1b;b1c=other->b1c;b1d=other->b1d;s1e=other->s1e;s20=other->s20;s22=other->s22;f24=other->f24;f28=other->f28;}
}   // namespace f4m_140724250

// @f4 0x140724570
namespace f4m_140724570 {
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_140729a00(uint64_t);

extern unsigned char DAT_1436d53f8[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_140724570(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
        const uint64_t callResult1 = FUN_140152c90(value2);
        const uint64_t callResult2 = FUN_142936c62(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d53f8), 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult2;
        return callResult2;
    }
    const uint64_t callResult1 = FUN_140729a00(value1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    const uint64_t callResult2 = FUN_140152c90(value3);
    const uint64_t callResult3 = FUN_142936c62(callResult2, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d53f8), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult3;
    return callResult3;
}
}   // namespace f4m_140724570

// @f4 0x1407245c0
namespace f4m_1407245c0 {
struct PackageTarget;

extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* buffer, unsigned* fence);
void* FUN_141b0efd0(unsigned char* buffer, unsigned size, unsigned arg3, bool arg4);
void FUN_141b0f2e0(unsigned char* buffer, void* ptr, bool arg3);
PackageTarget* FUN_140729200(PackageTarget* p);
void FUN_1407293e0(PackageTarget* p);
void FUN_1407297d0(PackageTarget* dst, PackageTarget* src);
}

struct TESUseWeaponPackageData
{
    char base[8];
    PackageTarget* pAttackTarget;

    void SetAttackTarget(PackageTarget* apTarg);
};

// src: PDB 1.10.155 - TESUseWeaponPackageData::SetAttackTarget
void TESUseWeaponPackageData::SetAttackTarget(PackageTarget* apTarg)
{
    if (apTarg != nullptr)
    {
        if (pAttackTarget == nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            PackageTarget* target = (PackageTarget*)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
            if (target != nullptr)
                target = FUN_140729200(target);
            pAttackTarget = target;
        }

        FUN_1407297d0(pAttackTarget, apTarg);
    }
    else
    {
        PackageTarget* target = pAttackTarget;
        if (target != nullptr)
        {
            FUN_1407293e0(target);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, target, false);
        }
        memset(&pAttackTarget, 0, sizeof(pAttackTarget));
    }
}
}   // namespace f4m_1407245c0

// @f4 0x140724690
namespace f4m_140724690 {
class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer*, unsigned);
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* data;
    unsigned capacity, position;
    void FUN_140d09eb0(const void* source, unsigned bytes, unsigned elementSize, unsigned flags);
    template<class T> void SaveData(const T* source, unsigned bytes, unsigned flags = 0) {
        if (bytes == sizeof(T)) {
            T value = *source;
            unsigned end = position + sizeof(T);
            if (end > capacity)
                FUN_140d0a110(this, end);
            *reinterpret_cast<T*>(data + position) = value;
            position = end;
        } else {
            FUN_140d09eb0(source, bytes, sizeof(T), flags);
        }
    }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct PackageTarget;
struct PackageLocation;
struct TESForm;
extern void FUN_140729fe0(PackageTarget*, BGSSaveFormBuffer*);
extern void FUN_1407286c0(PackageLocation*, BGSSaveFormBuffer*);
extern void FUN_140d09aa0(BGSSaveGameBuffer*, TESForm*, bool);

struct TESUseWeaponPackageData {
    virtual ~TESUseWeaponPackageData();
    PackageTarget* target;
    PackageLocation* location;
    bool flags[6];
    unsigned short burstCount, volleyMin, volleyMax;
    float waitMin, waitMax;
    TESForm* weapon;
    void SaveGame(BGSSaveFormBuffer* output);
};

// src: RTTI, save virtual and New Vegas use-weapon package counterpart
void TESUseWeaponPackageData::SaveGame(BGSSaveFormBuffer* output) {
    output->SaveData(&flags[0], sizeof(flags[0]));
    output->SaveData(&flags[1], sizeof(flags[1]));
    output->SaveData(&flags[2], sizeof(flags[2]));
    output->SaveData(&flags[3], sizeof(flags[3]));
    output->SaveData(&flags[4], sizeof(flags[4]));
    output->SaveData(&flags[5], sizeof(flags[5]));
    output->SaveData(&burstCount, sizeof(burstCount));
    output->SaveData(&volleyMin, sizeof(volleyMin));
    output->SaveData(&volleyMax, sizeof(volleyMax));
    output->SaveData(&waitMin, sizeof(waitMin));
    output->SaveData(&waitMax, sizeof(waitMax));
    FUN_140d09aa0(output, weapon, false);
    bool hasTarget = target != 0;
    output->SaveData(&hasTarget, sizeof(hasTarget));
    if (hasTarget)
        FUN_140729fe0(target, output);
    bool hasLocation = location != 0;
    output->SaveData(&hasLocation, sizeof(hasLocation));
    if (hasLocation)
        FUN_1407286c0(location, output);
}
}   // namespace f4m_140724690

// @f4 0x1407248f0
namespace f4m_1407248f0 {
// Loads a saved record from a save-game reader: a run of 1-, 2- and 4-byte fields, a weapon form, then two
// optional parts that are created and loaded only when their presence flag is set.

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);

// Allocates a block from the game heap.
inline void* HeapAllocate_1407248f0(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, 0);
}

// src: RTTI TESObjectWEAP
class TESObjectWEAP : public TESForm
{
public:
    virtual ~TESObjectWEAP();
};

struct Reader_1407248f0;

void FUN_140d06e20(Reader_1407248f0* reader, void* destination, uint32_t size, uint32_t align);
void FUN_140d06bc0(Reader_1407248f0* reader, uint32_t* value);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader_1407248f0* reader)
{
    uint32_t formID = 0;
    FUN_140d06bc0(reader, &formID);
    return FUN_140152c90(formID);
}

struct PartA_1407248f0;
struct PartB_1407248f0;

PartA_1407248f0* FUN_140729200(void* memory);
void FUN_14072a110(PartA_1407248f0* part, Reader_1407248f0* reader);
PartB_1407248f0* FUN_1407264f0(void* memory);
void FUN_140728860(PartB_1407248f0* part, Reader_1407248f0* reader);

struct Record_1407248f0
{
    void* unk00;            // 00
    PartA_1407248f0* partA; // 08
    PartB_1407248f0* partB; // 10
    uint8_t unk18;          // 18
    uint8_t unk19;          // 19
    uint8_t unk1a;          // 1A
    uint8_t unk1b;          // 1B
    uint8_t unk1c;          // 1C
    uint8_t unk1d;          // 1D
    uint16_t unk1e;         // 1E
    uint16_t unk20;         // 20
    uint16_t unk22;         // 22
    uint32_t unk24;         // 24
    uint32_t unk28;         // 28
    TESObjectWEAP* weapon;  // 30
};

void FUN_1407248f0(Record_1407248f0* record, Reader_1407248f0* reader)
{
    FUN_140d06e20(reader, &record->unk18, 1, 1);
    FUN_140d06e20(reader, &record->unk19, 1, 1);
    FUN_140d06e20(reader, &record->unk1a, 1, 1);
    FUN_140d06e20(reader, &record->unk1b, 1, 1);
    FUN_140d06e20(reader, &record->unk1c, 1, 1);
    FUN_140d06e20(reader, &record->unk1d, 1, 1);
    FUN_140d06e20(reader, &record->unk1e, 2, 2);
    FUN_140d06e20(reader, &record->unk20, 2, 2);
    FUN_140d06e20(reader, &record->unk22, 2, 2);
    FUN_140d06e20(reader, &record->unk24, 4, 4);
    FUN_140d06e20(reader, &record->unk28, 4, 4);
    record->weapon = dynamic_cast<TESObjectWEAP*>(ReadForm(reader));

    bool hasPartA = false;
    FUN_140d06e20(reader, &hasPartA, 1, 1);
    if (hasPartA) {
        void* memory = HeapAllocate_1407248f0(0x18);
        PartA_1407248f0* part = memory ? FUN_140729200(memory) : 0;
        record->partA = part;
        FUN_14072a110(part, reader);
    }

    bool hasPartB = false;
    FUN_140d06e20(reader, &hasPartB, 1, 1);
    if (hasPartB) {
        void* memory = HeapAllocate_1407248f0(0x20);
        PartB_1407248f0* part = memory ? FUN_1407264f0(memory) : 0;
        record->partB = part;
        FUN_140728860(part, reader);
    }
}
}   // namespace f4m_1407248f0

// @f4 0x140724b20
namespace f4m_140724b20 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int DAT_1438cce04;
extern void* DAT_142cfc448[];

Object* FUN_140724b20(Object* apThis)
{
	apThis->pVtable = DAT_142cfc448;
	apThis->u8 = DAT_1438cce04;
	return apThis;
}
}   // namespace f4m_140724b20

// @f4 0x140724b40
namespace f4m_140724b40 {
struct DispatchObject140724b40 { const void* dispatch; };
extern const char DAT_142cfc448[];
void FUN_140e228d0(DispatchObject140724b40* self);

void FUN_140724b40(DispatchObject140724b40* self)
{
    self->dispatch = DAT_142cfc448;
    FUN_140e228d0(self);
}
}   // namespace f4m_140724b40

// @f4 0x140724b60
namespace f4m_140724b60 {
// src: RTTI .?AVUseWeaponActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class UseWeaponActorPackageData {
public:
    virtual uint32_t FUN_1407250d0();  // vtable slot 1
    virtual void FUN_140724b70();  // vtable slot 5
    virtual void FUN_140724b60();  // vtable slot 9
};

// Does nothing in this class.
void UseWeaponActorPackageData::FUN_140724b60()
{
}
}   // namespace f4m_140724b60

// @f4 0x140724b70
namespace f4m_140724b70 {
// src: RTTI .?AVUseWeaponActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class UseWeaponActorPackageData {
public:
    virtual uint32_t FUN_1407250d0();  // vtable slot 1
    virtual void FUN_140724b70();  // vtable slot 5
    virtual void FUN_140724b60();  // vtable slot 9
};

// Does nothing in this class.
void UseWeaponActorPackageData::FUN_140724b70()
{
}
}   // namespace f4m_140724b70

// @f4 0x140724b80
namespace f4m_140724b80 {
extern int DAT_1438cce04;

// An object whose 32-bit value at +0x8 is reset from a global default.
struct DefaultedValue_140724b80
{
	void* unk00;   // 00
	int m_value;   // 08

	void FUN_140724b80();
};

// Copies the global default into the value at +0x8.
void DefaultedValue_140724b80::FUN_140724b80()
{
	m_value = DAT_1438cce04;
}
}   // namespace f4m_140724b80

// @f4 0x140724b90
namespace f4m_140724b90 {
extern int DAT_1438cce04;

// An object whose 32-bit value at +0x8 is reset from a global default.
struct DefaultedValue_140724b90
{
	void* unk00;   // 00
	int m_value;   // 08

	void FUN_140724b90();
};

// Copies the global default into the value at +0x8.
void DefaultedValue_140724b90::FUN_140724b90()
{
	m_value = DAT_1438cce04;
}
}   // namespace f4m_140724b90

// @f4 0x140724ba0
namespace f4m_140724ba0 {
struct PointerAtStart {
  void *pointer;
};

void *FUN_140724ba0(PointerAtStart *object, void *value) {
  object->pointer = value;
  return object;
}
}   // namespace f4m_140724ba0

// @f4 0x140724bb0
namespace f4m_140724bb0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140724bb0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140724bb0

// @f4 0x140724be0
namespace f4m_140724be0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140724be0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140724be0

// @f4 0x140724c10
namespace f4m_140724c10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140724c10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140724c10

// @f4 0x140724c90
namespace f4m_140724c90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140724c90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140724c90

// @f4 0x140724d40
namespace f4m_140724d40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140724d40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140724d40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140724d40* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140724d40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140724d40(void* context, Entry140724d40** item)
{
    EntryManager140724d40* manager = DAT_1438ccfd0;
    Entry140724d40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140724d40

// @f4 0x140724d90
namespace f4m_140724d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140724d90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140724d90

// @f4 0x140724e10
namespace f4m_140724e10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140724e10(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140724e10

// @f4 0x140724e30
namespace f4m_140724e30 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140724e30(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140724e30

// @f4 0x140724e80
namespace f4m_140724e80 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140724e80(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140724e80

// @f4 0x140724ec0
namespace f4m_140724ec0 {
void FUN_1400115b0(void* apArg1);

int FUN_140724ec0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140724ec0

// @f4 0x140724f00
namespace f4m_140724f00 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140724f00(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140724f00

// @f4 0x140724f30
namespace f4m_140724f30 {
// src: RTTI
class TESObjectWEAP : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESObjectWEAP; returns whether the read worked.
bool FUN_140724f30(Reader* reader, TESObjectWEAP** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESObjectWEAP*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140724f30

// @f4 0x140724fa0
namespace f4m_140724fa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140e228d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140724fa0(void* apArg1, int apArg2)
{
    FUN_140e228d0(apArg1, apArg2);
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
}   // namespace f4m_140724fa0
