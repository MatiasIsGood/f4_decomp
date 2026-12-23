// src/f4staging/f4blk_1403b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1403b5070
namespace f4m_1403b5070 {
class TESWorldSpace
{
public:
    float GetDefaultWaterHeight();
};

inline bool AreClose(float a, float b, float eps)
{
    if (a > b)
        return !(a - b >= eps);
    return !(b - a >= eps);
}

class TESObjectCELL
{
public:
    char pad0[0x40];
    unsigned short sCellFlags;
    char pad1[0x60 - 0x42];
    float fWaterHeight;
    char pad2[0xc8 - 0x64];
    TESWorldSpace* pWorldSpace;
    void SetWaterHeight(float afWaterHeight);
};

// src: PC_PDB_2019 0x1403b5070
void TESObjectCELL::SetWaterHeight(float afWaterHeight)
{
    if (!(sCellFlags & 1) && pWorldSpace)
    {
        if (AreClose(pWorldSpace->GetDefaultWaterHeight(), afWaterHeight, 0.001f))
        {
            fWaterHeight = 3.402823466e+38f;
            return;
        }
    }
    fWaterHeight = afWaterHeight;
}
}   // namespace f4m_1403b5070

// @f4 0x1403b50f0
namespace f4m_1403b50f0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Unk28_3b50f0 {
    uint8_t unk00[0x28];
    void* unk28;
};

struct UnkD0_3b50f0 {
    uint8_t unk00[0x1f0];
    Unk28_3b50f0* unk1f0;
};

struct Global_3b50f0 {
    uint8_t unk00[0x50];
    void* unk50;
};

struct Obj_3b50f0 {
    uint8_t unk00[0x40];
    uint32_t flags40;
    uint32_t unk44;
    void* unk48;
    uint8_t unk50[0xc0 - 0x50];
    BSSpinLock lock;
    void* unkC8;
    UnkD0_3b50f0* unkD0;
};

extern Unk28_3b50f0* DAT_1459d6470;
extern Global_3b50f0* DAT_1458d3300;

extern "C" void* __fastcall FUN_140095400(void* p);
extern "C" Unk28_3b50f0* __fastcall FUN_1403b3420(Obj_3b50f0* self);
extern "C" void* __fastcall FUN_140090360(void* p);
extern "C" void* __fastcall FUN_140493890(void* p);
extern "C" void* __fastcall FUN_14037f3b0(void* p);
extern "C" void* __fastcall FUN_1404939d0(void* p);

void* __fastcall target_1403b50f0(Obj_3b50f0* self) {
    LockGuard guard(&self->lock);
    void* res = FUN_140095400(self->unk48);
    if (res) {
        return res;
    }
    Unk28_3b50f0* tmp = self->unkD0 ? self->unkD0->unk1f0 : FUN_1403b3420(self);
    void* p = 0;
    if (tmp && tmp != DAT_1459d6470) {
        p = tmp->unk28;
    }
    if (!p) {
        p = FUN_140090360(self->unk48);
    }
    if (!p) {
        if (!(self->flags40 & 1) && self->unkC8) {
            p = FUN_140493890(self->unkC8);
        }
    }
    if (p) {
        res = FUN_14037f3b0(p);
        if (res) {
            return res;
        }
    }
    if (!(self->flags40 & 1)) {
        res = DAT_1458d3300->unk50;
        if (res) {
            return res;
        }
        if (self->unkC8) {
            res = FUN_1404939d0(self->unkC8);
        }
    }
    return res;
}
}   // namespace f4m_1403b50f0

// @f4 0x1403b5230
namespace f4m_1403b5230 {
// FUN_1403b5230: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b5230 {
    uint64_t unk00;  // 00

    void FUN_140095510();
};

struct Object_1403b5230 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b5230* inner;  // 48

    void FUN_1403b5230();
};

void Object_1403b5230::FUN_1403b5230()
{
    inner->FUN_140095510();
}
}   // namespace f4m_1403b5230

// @f4 0x1403b5240
namespace f4m_1403b5240 {
void* FUN_140095620(void* object);

// Reasoned: FUN_140095620 of the object at 0x48 while flag 1 (at 0x40) is set, else NULL.
struct FUN_1403b5240_Object
{
    void* FUN_1403b5240() const;

    uint8_t unk00[0x40];
    uint8_t flags;  // 0x40
    uint8_t unk41[7];
    void*   object; // 0x48
};

void* FUN_1403b5240_Object::FUN_1403b5240() const
{
    if (flags & 1)
        return FUN_140095620(object);
    return NULL;
}
}   // namespace f4m_1403b5240

// @f4 0x1403b5260
namespace f4m_1403b5260 {
// FUN_1403b5260: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b5260 {
    uint64_t unk00;  // 00

    void FUN_140095730();
};

struct Object_1403b5260 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b5260* inner;  // 48

    void FUN_1403b5260();
};

void Object_1403b5260::FUN_1403b5260()
{
    inner->FUN_140095730();
}
}   // namespace f4m_1403b5260

// @f4 0x1403b5270
namespace f4m_1403b5270 {
// FUN_1403b5270: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b5270 {
    uint64_t unk00;  // 00

    void FUN_140095650();
};

struct Object_1403b5270 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b5270* inner;  // 48

    void FUN_1403b5270();
};

void Object_1403b5270::FUN_1403b5270()
{
    inner->FUN_140095650();
}
}   // namespace f4m_1403b5270

// @f4 0x1403b5280
namespace f4m_1403b5280 {
class TESForm {
public:
    virtual ~TESForm();
};

struct ImageSpaceData {
    uint64_t unk;
};

class TESImageSpace : public TESForm {
public:
    uint8_t pad[0x18];
    ImageSpaceData data;
};

extern ImageSpaceData DAT_1459d96b0;

struct Owner {
    uint8_t pad[0x190];
    void* resource;
};

struct Target {
    uint8_t pad0[0x40];
    uint8_t flagsA;
    uint8_t flagsB;
    uint8_t pad1[6];
    void* key;
    uint8_t pad2[0x78];
    Owner* owner;

    ImageSpaceData* FUN_1403b5280();
};

void* FUN_140095730(void* key);
TESForm* FUN_140152c90(uint32_t id);

ImageSpaceData* Target::FUN_1403b5280()
{
    if (!(flagsA & 1) || (flagsB & 1)) { if ((flagsA & 1) || !owner || !owner->resource) return &DAT_1459d96b0; }
    TESImageSpace* space = (TESImageSpace*)FUN_140095730(key);
    if (!space)
        space = dynamic_cast<TESImageSpace*>(FUN_140152c90(0x167));
    return &space->data;
}
}   // namespace f4m_1403b5280

// @f4 0x1403b5300
namespace f4m_1403b5300 {
struct TESObjectCELL;
struct Object2;

struct TESObjectCELL
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    unsigned char m41; // +0x41
    uint8_t pad42[0x6];
    void* m48; // +0x48
    uint8_t pad50[0x78];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x190];
    void* m190; // +0x190
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436d1318[];
extern unsigned char DAT_1459d9710[];
void* FUN_140095730(void*, void*);
void* FUN_140152c90(int);
void* FUN_140399d40(void*, void*);
void* FUN_142936c62(void*, int, void*, void*, int);

void* FUN_1403b5300(TESObjectCELL* apThis, void* apInteriorOut)
{
    void* result;
    void* value4;
    void* result2;
    void* result3;
    void* result4;
    if ((apThis->m40 & 1) == 0 || (apThis->m41 & 1) != 0)
    {
        if (!(((apThis->m40 & 1) == 0 && apThis->mc8 != 0) && apThis->mc8->m190 != 0))
        {
            goto L_7d;
        }
    }
    result = FUN_140095730(apThis->m48, apInteriorOut);
    value4 = result;
    if (result == 0)
    {
        result2 = FUN_140152c90(0x167);
        result3 = FUN_142936c62(result2, 0, DAT_1436cb140, DAT_1436d1318, 0);
        value4 = result3;
    }
    result4 = FUN_140399d40(value4, apInteriorOut);
    return apInteriorOut;
    L_7d: ;
    return DAT_1459d9710;
}
}   // namespace f4m_1403b5300

// @f4 0x1403b5390
namespace f4m_1403b5390 {
struct Object;
struct Type1_d8;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	char pad50[0x88];
	Type1_d8* pd8;
};

struct Type1_d8
{
	char pad00[0xb0];
	unsigned __int64 ub0;
};

unsigned __int64 FUN_140095840(unsigned __int64);

unsigned __int64 FUN_1403b5390(Object* apThis)
{
	unsigned __int64 r0 = FUN_140095840(apThis->u48);
	unsigned __int64 v2;
	v2 = r0;
	if (!r0)
	{
	Type1_d8* v0 = apThis->pd8;
	unsigned __int64 v1;
	v1 = r0;
	if (v0)
	{
	v1 = v0->ub0;
	}
	v2 = v1;
	}
	return v2;
}
}   // namespace f4m_1403b5390

// @f4 0x1403b53d0
namespace f4m_1403b53d0 {
extern "C" void* FUN_14008d320(void* self);
extern "C" void* FUN_140493910(void* self);
extern "C" void* DAT_1459d9690;

struct Cls_1403b53d0 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x7];
    void* ptr48;
    uint8_t unk50[0x78];
    void* ptrc8;
};

extern "C" void* FUN_1403b53d0(Cls_1403b53d0* self)
{
    void* result = FUN_14008d320(self->ptr48);
    if (result == nullptr) {
        if ((self->flags40 & 1) == 0) {
            void* p = self->ptrc8;
            if (p != nullptr) {
                result = FUN_140493910(p);
                if (result != nullptr) {
                    return result;
                }
            }
        }
        result = DAT_1459d9690;
    }
    return result;
}
}   // namespace f4m_1403b53d0

// @f4 0x1403b5420
namespace f4m_1403b5420 {
// The default target object.  src: reasoned name
extern "C" void* DAT_1459d9690;

// Resolves the secondary object.  src: traced callee
extern "C" void* FUN_140493910(void* object);

// Applies the resulting value to the target.  src: traced callee
extern "C" void FUN_14008d350(void* target, void* value);

// The owner object.  src: reasoned name
struct Owner {
    uint8_t pad00[0x40];  // 0x040
    uint8_t flags;        // 0x040
    uint8_t pad41[0x07];  // 0x041
    void* field48;        // 0x048
    uint8_t pad50[0x78];  // 0x050
    void* fieldC8;        // 0x0c8
};

// Selects the value for the target and applies it.
// src: reasoned name
void FUN_1403b5420(Owner* self, void* value)
{
    void* target = DAT_1459d9690;
    if (!(self->flags & 1)) {
        void* object = self->fieldC8;
        if (object != NULL)
            target = FUN_140493910(object);
    }
    if (value != target) {
        FUN_14008d350(self->field48, value);
        return;
    }
    FUN_14008d350(self->field48, NULL);
}
}   // namespace f4m_1403b5420

// @f4 0x1403b5480
namespace f4m_1403b5480 {
// addr: 0x1403b5480

// src: PC_PDB_2019 0x1403b5480
// void TESObjectCELL::CheckSkyCellActorsProcessLevel(): lets every actor the loaded
// cell lists check whether its process level should change for the sky cell.

// src: modding community (NiRefObject)
class NiRefObject_1403b5480
{
public:
    virtual ~NiRefObject_1403b5480();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject_1403b5480 : public NiRefObject_1403b5480
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESForm, reduced: only the vtable length matters here)
class TESForm_1403b5480
{
public:
    virtual ~TESForm_1403b5480();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (TESObjectREFR, reduced: BSHandleRefObject base at +0x20)
class TESObjectREFR_1403b5480 : public TESForm_1403b5480, public BSHandleRefObject_1403b5480
{
public:
    virtual bool TryChangeSkyCellActorsProcessLevel();   // slot 186 (Actor overrides it)
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<INDEX_BITS, AGE_BITS>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_1403b5480
{
public:
    unsigned int iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle_1403b5480<21, 5> >
class BSPointerHandle_1403b5480
{
public:
    Handle hUntyped;
};

// NiPointer<TESObjectREFR> as seen by the caller: the strong reference it receives is released by hand.
struct RefSmartPtr_1403b5480
{
    TESObjectREFR_1403b5480* m_pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool FUN_14000ab60(BSPointerHandle_1403b5480<TESObjectREFR_1403b5480>& arHandle, RefSmartPtr_1403b5480& arSmartPointer) throw();

inline RefSmartPtr_1403b5480 GetSmartPointer_1403b5480(BSPointerHandle_1403b5480<TESObjectREFR_1403b5480>& arHandle)
{
    RefSmartPtr_1403b5480 spResult;
    spResult.m_pObject = 0;
    FUN_14000ab60(arHandle, spResult);
    return spResult;
}

// src: PC_PDB_2019 (LOADED_CELL_DATA, reduced: the actor handles at +0x150)
struct ActorHandleArray_1403b5480 : BSTArrayHeapAllocator, BSTArrayBase
{
    BSPointerHandle_1403b5480<TESObjectREFR_1403b5480>& operator[](unsigned int uiIndex) const
    {
        return ((BSPointerHandle_1403b5480<TESObjectREFR_1403b5480>*)data)[uiIndex];
    }
};

struct LOADED_CELL_DATA_1403b5480
{
    char unk000[0x150];
    ActorHandleArray_1403b5480 ActorHandles;   // 150
};

// src: PC_PDB_2019 (TESObjectCELL, reduced)
class TESObjectCELL_1403b5480
{
public:
    void FUN_1403b5480() throw();   // CheckSkyCellActorsProcessLevel

    char unk00[0xD0];
    LOADED_CELL_DATA_1403b5480* pLoadedData;   // D0
};

void TESObjectCELL_1403b5480::FUN_1403b5480() throw()
{
    unsigned int uiCount = pLoadedData->ActorHandles.size;
    for (unsigned int i = 0; i < uiCount; ++i) {
        RefSmartPtr_1403b5480 spref = GetSmartPointer_1403b5480(pLoadedData->ActorHandles[i]);
        if (spref.m_pObject) {
            spref.m_pObject->TryChangeSkyCellActorsProcessLevel();
            spref.m_pObject->DecRefCount();
        }
    }
}
}   // namespace f4m_1403b5480

// @f4 0x1403b5540
namespace f4m_1403b5540 {
// An object with 16-bit flags at +0x40.  src: reasoned name
struct Flags {
    char unknown000[0x40];
    uint16_t bits;

    void FUN_1403b5540(bool on);
};

// Turns flag 0x1 on or off.
void Flags::FUN_1403b5540(bool on)
{
    if (on)
        bits |= 0x1;
    else
        bits &= ~0x1;
}
}   // namespace f4m_1403b5540

// @f4 0x1403b5560
namespace f4m_1403b5560 {
struct ObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068(int value);
};

struct Object : ObjectBase
{
    uint8_t unknown008[0x38];
    uint16_t flags;
};

void FUN_1403b5560(Object* object, bool enable)
{
    if (enable)
        object->flags |= 0x20;
    else
        object->flags &= 0xffdf;
    object->unknown068(2);
}
}   // namespace f4m_1403b5560

// @f4 0x1403b5590
namespace f4m_1403b5590 {
struct Object
{
    uint8_t unknown000[0x40];
    uint16_t flags;
};

struct VirtualTable
{
    uint8_t unknown000[0x68];
    void (*virtual0d0)(Object*, int);
};

void FUN_1403b5590(Object* object, bool enable)
{
    if (enable)
        object->flags |= 0x40;
    else
        object->flags &= 0xffbf;
    VirtualTable* table = *(VirtualTable**)object;
    table->virtual0d0(object, 2);
}
}   // namespace f4m_1403b5590

// @f4 0x1403b55c0
namespace f4m_1403b55c0 {
struct RecordFlags_1403b55c0
{
    bool IsFlag20() const { return flag20; }
    bool IsFlag40() const { return flag40; }
    uint16_t unk0 : 5;
    uint16_t flag20 : 1;
    uint16_t flag40 : 1;
    uint16_t unk7 : 9;
};
struct Record_1403b55c0
{
    bool FUN_1403b55c0() const;
    char pad00[0x40];
    RecordFlags_1403b55c0 flags;    // 0x40
};

bool Record_1403b55c0::FUN_1403b55c0() const
{
    if (flags.IsFlag20())
        return true;
    return flags.IsFlag40();
}
}   // namespace f4m_1403b55c0

// @f4 0x1403b55f0
namespace f4m_1403b55f0 {
class FlagOwner_1403b55f0
{
public:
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
    virtual void unk68(int mode);

    uint8_t field08[56];
    uint16_t flags;
};

void FUN_1403b55f0(FlagOwner_1403b55f0* owner, bool state)
{
    if (state)
        owner->flags |= 0x200;
    else
        owner->flags &= 0xfdff;
    owner->unk68(2);
}
}   // namespace f4m_1403b55f0

// @f4 0x1403b5630
namespace f4m_1403b5630 {
struct FUN_1403b5630_Obj {
    void* vtable;
    uint8_t unk08[0x3a];
    uint16_t flags;
};

extern "C" void FUN_1403b5630(FUN_1403b5630_Obj* self, uint8_t dl)
{
    if (dl != 0)
    {
        self->flags |= 1;
    }
    else
    {
        self->flags &= 0xFFFE;
    }

    void* vtable = self->vtable;
    typedef void (*VFn)(void*, uint32_t);
    VFn fn = *reinterpret_cast<VFn*>(reinterpret_cast<uint8_t*>(vtable) + 0x68);
    fn(self, 2);
}
}   // namespace f4m_1403b5630

// @f4 0x1403b5660
namespace f4m_1403b5660 {
// src: RTTI
class TESObjectCELL {
public:
    bool GetOffLimits();

    uint8_t pad00[0x10];
    uint32_t flags;
};

// Bit 17 of the flags at +0x10.  src: modding community (Buffout 4 PDB)
bool TESObjectCELL::GetOffLimits()
{
    return ((flags >> 17) & 1) ? true : false;
}
}   // namespace f4m_1403b5660

// @f4 0x1403b5670
namespace f4m_1403b5670 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask20000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x20000;
    } else {
        fields[4] &= ~0x20000;
    }
}
}   // namespace f4m_1403b5670

// @f4 0x1403b5690
namespace f4m_1403b5690 {
struct Source1403b5690;

struct Object1403b5690 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0x2c];
    uint8_t ownFlags;
    uint8_t unk41[0x87];
    Source1403b5690* source;
};

bool FUN_1404931a0(Source1403b5690* source);

// Reads flag 0x80000 from the object itself, or asks its source.
bool FUN_1403b5690(Object1403b5690* object)
{
    if (object->ownFlags & 1) {
        if (object->flags & 0x80000)
            return true;
    } else if (object->source) {
        return FUN_1404931a0(object->source);
    }
    return false;
}
}   // namespace f4m_1403b5690

// @f4 0x1403b56c0
namespace f4m_1403b56c0 {
extern "C" void FUN_1403b56c0(void* rcx, uint8_t r8)
{
    struct TargetStruct {
        uint8_t unk00[0x10];
        uint32_t value;
        uint8_t unk14[0x2c];
        uint32_t flags;
    };

    TargetStruct* target = (TargetStruct*)rcx;

    if ((target->flags & 1) != 0)
    {
        if (r8 != 0)
        {
            target->value |= 0x80000;
        }
        else
        {
            target->value &= 0xfff7ffff;
        }
    }
}
}   // namespace f4m_1403b56c0

// @f4 0x1403b56f0
namespace f4m_1403b56f0 {
struct ChildNode_1403b56f0;
bool FUN_140493160(ChildNode_1403b56f0* child);

struct FlaggedNode_1403b56f0
{
    enum { kInverted = 1, kSet = 4 };

    char pad00[0x40];
    uint32_t flags;             // 0x40
    char pad44[0xc8 - 0x44];
    ChildNode_1403b56f0* child; // 0xc8
};

// True when the set flag is on (the inverted flag flips it); otherwise, unless inverted, asks the child.
bool FUN_1403b56f0(FlaggedNode_1403b56f0* node)
{
    bool result = false;
    if ((node->flags & FlaggedNode_1403b56f0::kSet) != 0)
        result = true;
    bool inverted = (node->flags & FlaggedNode_1403b56f0::kInverted) != 0;
    if (inverted)
        result = !result;
    if (result)
        return true;
    if (!inverted && node->child)
        return FUN_140493160(node->child);
    return false;
}
}   // namespace f4m_1403b56f0

// @f4 0x1403b5740
namespace f4m_1403b5740 {
struct Self
{
    void**   m_pVt;
    uint8_t  m_auGap08[0x38];
    union
    {
        uint16_t m_wFlags40;
        struct
        {
            uint8_t m_bFlags40;
            uint8_t m_bFlags41;
        };
    };
};

typedef void (*VFunc)(Self* self, int arg);

void FUN_1403b5740(Self* self, bool arg)
{
    bool b = arg;
    if (self->m_bFlags40 & 1)
        b = !b;
    if (b)
        self->m_wFlags40 |= 4;
    else
        self->m_wFlags40 &= ~4;
    ((VFunc)self->m_pVt[13])(self, 2);
}
}   // namespace f4m_1403b5740

// @f4 0x1403b5780
namespace f4m_1403b5780 {
struct CellFlags
{
    uint16_t : 13;
    uint16_t followersCannotTravel : 1;
};

uint8_t FUN_1403b5780(const void* cell)
{
    const char* data = static_cast<const char*>(cell);
    const CellFlags* flags = reinterpret_cast<const CellFlags*>(data + 0x40);
    return flags->followersCannotTravel;
}
}   // namespace f4m_1403b5780

// @f4 0x1403b57a0
namespace f4m_1403b57a0 {
// FUN_1403b57a0: sets or clears flag 0x2000 of the 16-bit flags at +0x40.
// src: reasoned (name unknown)
struct Object_1403b57a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint16_t flags;  // 40

    void FUN_1403b57a0(bool a_set);
};

void Object_1403b57a0::FUN_1403b57a0(bool a_set)
{
    if (a_set) {
        flags |= 0x2000;
    } else {
        flags &= ~0x2000;
    }
}
}   // namespace f4m_1403b57a0

// @f4 0x1403b57c0
namespace f4m_1403b57c0 {
// addr: 0x1403b57c0
// src: reasoned

class RefState_1403b57c0 {
public:
    uint8_t gap_00[0x24];
    uint8_t bits;
};

class RefOwner_1403b57c0 {
public:
    uint8_t gap_00[0x40];
    uint8_t locked;
    uint8_t gap_41[0x0F];
    RefState_1403b57c0* state;
};

void FUN_1403b57c0(RefOwner_1403b57c0* owner, int index, int state)
{
    if (owner->locked & 1)
        return;

    RefState_1403b57c0* ref = owner->state;
    if (!ref)
        return;

    switch (state) {
    case 0: {
        uint8_t mask = (uint8_t)((1 << (index + 4)) | (1 << index));
        ref->bits &= (uint8_t)~mask;
        return;
    }
    case 1:
        ref->bits = (uint8_t)((ref->bits & (uint8_t)~(1 << (index + 4))) | (uint8_t)(1 << index));
        return;
    case 2: {
        uint8_t mask = (uint8_t)((1 << (index + 4)) | (1 << index));
        ref->bits |= mask;
        return;
    }
    default:
        return;
    }
}
}   // namespace f4m_1403b57c0

// @f4 0x1403b5840
namespace f4m_1403b5840 {
struct CellWorldSpace;
struct CellLandData
{
    char unk00[0x24];
    signed char cHideQuads;
};

bool FUN_1404932f0(CellWorldSpace* world);

struct CellHideLandView
{
    char unk00[0x40];
    unsigned short sCellFlags;
    char unk42[0x0e];
    CellLandData* pCellData;
    char unk58[0x70];
    CellWorldSpace* pWorldSpace;

    // Returns the hide state of one land quad: 0 visible, 1 or 2 hidden.
    int FUN_1403b5840(unsigned int aiQuad) const;
};

int CellHideLandView::FUN_1403b5840(unsigned int aiQuad) const
{
    unsigned int eState = 0;
    if (!(sCellFlags & 1) && pWorldSpace && FUN_1404932f0(pWorldSpace))
        eState += 2;
    else if (!(sCellFlags & 1) && pCellData)
    {
        int iData = pCellData->cHideQuads;
        if (iData & (1 << aiQuad))
        {
            bool bSet = (iData & (1 << (unsigned char)(aiQuad + 4))) != 0;
            eState = bSet + 1;
        }
    }
    return (int)eState;
}
}   // namespace f4m_1403b5840

// @f4 0x1403b5990
namespace f4m_1403b5990 {
struct KeywordBase_1403b5990
{
    virtual ~KeywordBase_1403b5990();
    virtual bool unk00(void* apKeyword, void* apInstance) const;
};

struct Ref_1403b5990
{
    void* vtbl;
    char pad08[8];
    uint32_t formFlags;
    uint32_t formID;
    char pad18[2];
    uint8_t formType;
    char pad1b[0x35];
    KeywordBase_1403b5990 keywordBase;
    char pad58[0x88];
    void* objectReference;
    char pade8[0x18];
    void* extraList;

    bool IsDisabled() const { return (formFlags >> 11) & 1; }
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

struct Mobile_1403b5990
{
    char pad0[0x378];
    int32_t lifeState;
};

struct Cell_1403b5990
{
    char pad0[0x10];
    uint32_t formFlags;

    bool IsFlag13() const { return (formFlags >> 13) & 1; }
};

struct DoorTeleport_1403b5990
{
    uint64_t linkedDoor;
};

bool FUN_140d74700(const Mobile_1403b5990* apActor);
bool FUN_14014f2a0(const void* apForm);
bool FUN_1403b34c0(const Cell_1403b5990* apCell, const Ref_1403b5990& arRef);
void* FUN_14008a430(const void* apExtra);
void* FUN_14008dc80(const void* apExtra, void* apKeyword, bool abFlag);
DoorTeleport_1403b5990* FUN_14047fc20(const Ref_1403b5990* apRef);

extern uint8_t* DAT_145aa4388;
extern void* DAT_1459d6c38;
extern void* DAT_1459d6c70;

// src: PC_PDB_2019 0x1403b5990
bool FUN_1403b5990(const Cell_1403b5990* apCell, const Ref_1403b5990* apRef)
{
    bool bWants = false;
    if (apRef && !apRef->IsDisabled() && !apRef->IsDeleted()) {
        const Mobile_1403b5990* pActor =
            apRef->formType == 0x41 ? (const Mobile_1403b5990*)apRef : 0;
        if (pActor) {
            bWants = !(apCell && apCell->IsFlag13() && FUN_140d74700(pActor));
            switch (pActor->lifeState) {
            case 2:
            case 4:
                bWants = false;
                break;
            }
        } else if (FUN_14014f2a0(apRef->objectReference)) {
            bWants = !((DAT_145aa4388[0xe00] >> 4) & 1);
        } else {
            bWants = !(apCell && FUN_1403b34c0(apCell, *apRef));
        }
        if (bWants && (DAT_145aa4388[0xe00] & 0x10)) {
            void* pInstance = FUN_14008a430(apRef->extraList);
            bWants = !(apRef->keywordBase.unk00(DAT_1459d6c38, pInstance)
                || FUN_14008dc80(apRef->extraList, DAT_1459d6c70, false)
                || (FUN_14047fc20(apRef) && FUN_14047fc20(apRef)->linkedDoor));
        }
    }
    return bWants;
}
}   // namespace f4m_1403b5990
