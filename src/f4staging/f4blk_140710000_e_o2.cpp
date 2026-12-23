// src/f4staging/f4blk_140710000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14071e420
namespace f4m_14071e420 {
struct InventoryForm;
struct FormMethods {
  void *preceding[113];
  bool (*isSpecial)(InventoryForm *);
};
struct InventoryForm {
  FormMethods *methods;
  char recordHeader[0x12];
  unsigned char type;
};
struct LinkedForm : InventoryForm {
  char recordData[0xc8 - sizeof(InventoryForm)];
  void *payload;
};
struct WeaponForm : InventoryForm {
  char weaponData[0x2cf - sizeof(InventoryForm)];
  signed char weaponType;
  bool isCategory19() const {
    return static_cast<unsigned>(weaponType + 1) <= 7;
  }
  bool isCategory20() const {
    switch (weaponType) {
    case 7:
    case 8:
    case 9:
      return true;
    default:
      return false;
    }
  }
};

extern bool FUN_140154ee0(InventoryForm *form);

unsigned FUN_14071e420(InventoryForm *form) {
  unsigned category = 0;
  if (form) {
    switch (form->type) {
    case 27:
      category = 1;
      break;
    case 30:
      category = 3;
      break;
    case 31:
      category = 4;
      break;
    case 32:
      category = 5;
      break;
    case 34:
      category = 7;
      break;
    case 35:
    case 143:
      category = 8;
      break;
    case 40:
      if (static_cast<LinkedForm *>(form)->payload)
        category = 9;
      break;
    case 41:
      category = 9;
      break;
    case 42:
    case 55:
      category = 10;
      break;
    case 45:
      category = 25;
      break;
    case 47:
      category = 13;
      break;
    case 48:
      category = form->methods->isSpecial(form) ? 15 : 14;
      break;
    case 33:
      category = form->methods->isSpecial(form) ? 15 : 6;
      break;
    case 29:
      category = 2;
      break;
    case 43: {
      const WeaponForm *weapon = static_cast<const WeaponForm *>(form);
      category = 11;
      if (weapon->isCategory19())
        category = 19;
      else if (weapon->isCategory20())
        category = 20;
    } break;
    case 44:
      category = 12;
      break;
    case 123:
      category = 28;
      break;
    default:
      if (FUN_140154ee0(form))
        category = 21;
    }
  }
  return category;
}
}   // namespace f4m_14071e420

// @f4 0x14071e670
namespace f4m_14071e670 {
// The name of the package's type, from the table of package type names.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern const char* DAT_143742e80[];   // the package type names

// PACKAGE_DATA after CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESPackage); data after CommonLibF4 TESPackages.h
class TESPackage
{
public:
    virtual ~TESPackage();
    const char* FUN_14071e670() const;

    unsigned char unknown008[0x18];
    PACKAGE_DATA data;   // 020
};

const char* TESPackage::FUN_14071e670() const
{
    return DAT_143742e80[data.packType];
}
}   // namespace f4m_14071e670

// @f4 0x14071e690
namespace f4m_14071e690 {
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1a();
    virtual void vf1b();
    virtual void vf1c();
    virtual void vf1d();
    virtual bool vf1e() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;      // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: reasoned name (a base object the packages give the default radius, compared by pointer)
extern TESForm* DAT_1459d6f18;

// src: symbol map (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    bool IsFurniture() const;
    // src: symbol map (TESObjectREFR::GetModelBoundXYSize)
    float FUN_140408390();

    uint8_t pad20[0xe0 - 0x20];
    TESForm* pObjectReference;  // e0
};

// src: PC_PDB_2019 (SIT_SLEEP_STATE)
enum SIT_SLEEP_STATE
{
};

// src: symbol map (ActorState)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void vs01();
    virtual void vs02();
    virtual void vs03();
    virtual void vs04();
    virtual void vs05();
    virtual void vs06();
    virtual void vs07();
    virtual void vs08();
    virtual void vs09();
    virtual void vs0a();
    virtual void vs0b();
    virtual void vs0c();
    virtual void vs0d();
    virtual void vs0e();
    virtual void vs0f();
    virtual void vs10();
    virtual void vs11();
    virtual void vs12();
    virtual void vs13();
    virtual void vs14();
    virtual void vs15();
    virtual void vs16();
    virtual void vs17();
    virtual void vs18();
    virtual void vs19();
    virtual void vs1a();
    virtual void vs1b();
    virtual void vs1c();
    virtual void vs1d();
    virtual void vs1e();
    virtual void vs1f();
    virtual void vs20();
    virtual void vs21();
    virtual void vs22();
    virtual void vs23();

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;   // slot 36
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pade8[0x128 - 0xe8];
    ActorState actorState;  // 128
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetRunningPackageLocReference(Actor* apActor);

private:
    uint32_t GetRadius() const;

    friend class TESPackage;
};

class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSecondLocation();
    float GetPackageRadiusActorToLocation(Actor* apMobileObject, bool abSecondLoc);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;  // 38
};

// src: PC_PDB_2019 0x14071e690
float TESPackage::GetPackageRadiusActorToLocation(Actor* apMobileObject, bool abSecondLoc)
{
    PackageLocation* pLoc;
    if (abSecondLoc)
        pLoc = GetPackageSecondLocation();
    else
        pLoc = pPackLoc;
    if (pLoc) {
        float fRadius = (float)pLoc->GetRadius();
        int iRadius = pLoc->GetRadius();
        if (!iRadius) {
            TESObjectREFR* pRef = pLoc->GetRunningPackageLocReference(apMobileObject);
            if (pRef) {
                Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                if (pRef->IsFurniture())
                    iRadius = 10;
                else if (pActor) {
                    if (pActor->actorState.GetSitSleepState() == 7)
                        iRadius = 90;
                    else
                        iRadius = (int)pRef->FUN_140408390() + 20;
                } else if (pRef->pObjectReference->vf1e() || pRef->pObjectReference == DAT_1459d6f18)
                    iRadius = 20;
                else
                    iRadius = (int)pRef->FUN_140408390() + 20;
                if (iRadius < 0)
                    iRadius = 0;
            } else if (pLoc->GetLocType() == 3) {
                iRadius = 10;
            }
        }
        if (iRadius)
            fRadius = (float)iRadius;
        else
            fRadius = 100.0f;
        return fRadius;
    }
    return 0.0f;
}
}   // namespace f4m_14071e690

// @f4 0x14071e7e0
namespace f4m_14071e7e0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf1a(); virtual void vf1b(); virtual void vf1c(); virtual void vf1d();
    virtual bool vf1e() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: reasoned name (a base object the packages give the default radius, compared by pointer)
extern TESForm* DAT_1459d6f18;

class TESPackage;
class PackageTarget;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESPackage* GetPackageExtra() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void vr1f();
    virtual void vr20();
    virtual void vr21();
    virtual void vr22();
    virtual void vr23();
    virtual void vr24();
    virtual void vr25();
    virtual void vr26();
    virtual void vr27();
    virtual void vr28();
    virtual void vr29();
    virtual void vr2a();
    virtual void vr2b();
    virtual void vr2c();
    virtual void vr2d();
    virtual void vr2e();
    virtual void vr2f();
    virtual void vr30();
    virtual void vr31();
    virtual void vr32();
    virtual void vr33();
    virtual void vr34();
    virtual void vr35();
    virtual void vr36();
    virtual void vr37();
    virtual void vr38();
    virtual void vr39();
    virtual void vr3a();
    virtual void vr3b();
    virtual void vr3c();
    virtual void vr3d();
    virtual void vr3e();
    virtual void vr3f();
    virtual void vr40();
    virtual void vr41();
    virtual void vr42();
    virtual void vr43();
    virtual void vr44();
    virtual void vr45();
    virtual void vr46();
    virtual void vr47();
    virtual void vr48();
    virtual void vr49();
    virtual void vr4a();
    virtual void vr4b();
    virtual void vr4c();
    virtual void vr4d();
    virtual void vr4e();
    virtual void vr4f();
    virtual void vr50();
    virtual void vr51();
    virtual void vr52();
    virtual void vr53();
    virtual void vr54();
    virtual void vr55();
    virtual void vr56();
    virtual void vr57();
    virtual void vr58();
    virtual void vr59();
    virtual void vr5a();
    virtual void vr5b();
    virtual void vr5c();
    virtual void vr5d();
    virtual void vr5e();
    virtual void vr5f();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr6a();
    virtual void vr6b();
    virtual void vr6c();
    virtual void vr6d();
    virtual void vr6e();
    virtual void vr6f();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr7a();
    virtual void vr7b();
    virtual void vr7c();
    virtual void vr7d();
    virtual void vr7e();
    virtual void vr7f();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr8a();
    virtual void vr8b();
    virtual void vr8c();
    virtual void vr8d();
    virtual void vr8e();
    virtual void vr8f();
    virtual void vr90();
    virtual void vr91();
    virtual void vr92();
    virtual void vr93();
    // src: reasoned name (slot 148, the top corner of the reference's bound box)
    virtual NiPoint3 GetBoundMax() const;

    bool IsFurniture() const;
    // src: symbol map (TESObjectREFR::GetModelBoundXYSize)
    float FUN_140408390();

    uint8_t pad30[0xc0 - 0x30];
    NiPoint3 angle;             // c0
    uint8_t padcc[0xd0 - 0xcc];
    NiPoint3 location;          // d0
    uint8_t paddc[0xe0 - 0xdc];
    TESForm* pObjectReference;  // e0
    uint8_t pade8[0x100 - 0xe8];
    ExtraDataList* pExtraList;  // 100
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentTarget();
    float GetReach() const;
    float GetEyeLevel() const;
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    FUN_14000ac90(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    int GetTargValue() const;
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    uint8_t pad05[0x10 - 0x05];
};

class TESPackage : public TESForm
{
public:
    float GetPackageRadiusActorToRefTarget(Actor* apMobileObject, bool);

    PACKAGE_DATA PackData;              // 20
    uint8_t pad30[0x40 - 0x30];
    PackageTarget* pPackTarg;           // 40
    uint8_t pad48[0xc0 - 0x48];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071e7e0
float TESPackage::GetPackageRadiusActorToRefTarget(Actor* apMobileObject, bool)
{
    Actor* pActor = apMobileObject->cFormType == 0x41 ? apMobileObject : 0;
    NiPointer<TESObjectREFR> sptargref = GetRefFromHandle(apMobileObject->GetCurrentTarget());
    NiPointer<TESObjectREFR> spref = sptargref;
    int iRadius = 0;
    if (spref.m_pObject) {
        if (spref.m_pObject->IsFurniture()) {
            iRadius = 10;
        } else if (spref.m_pObject->pObjectReference->vf1e() || spref.m_pObject->pObjectReference == DAT_1459d6f18) {
            iRadius = 20;
        } else {
            TESPackage* pPackage = pActor->pExtraList->GetPackageExtra();
            if (PackData.cPackType == 0x1c && pPackage && pPackage->pPackTarg)
                iRadius = pPackage->pPackTarg->GetTargValue();
            else if (pPackTarg && ePROCEDURE_TYPE != 0x18)
                iRadius = pPackTarg->GetTargValue();
            if (!iRadius) {
                Actor* pTargActor = spref.m_pObject->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
                if (!pTargActor) {
                    iRadius = (int)spref.m_pObject->FUN_140408390();
                    const int type = spref.m_pObject->pObjectReference->cFormType;
                    if (type != 0x1b && type != 0x1f && type != 0x24 && type != 0x25) {
                        float fReach = pActor->GetReach();
                        iRadius += (int)fReach;
                        float fHeight = pActor->GetEyeLevel() + pActor->location.z - fReach;
                        if (fHeight > spref.m_pObject->location.z) {
                            fHeight -= spref.m_pObject->location.z;
                            if (!(fHeight >= apMobileObject->GetBoundMax().z * 0.5f))
                                iRadius += (int)(apMobileObject->GetBoundMax().z * 0.5f);
                        }
                    }
                }
            }
        }
    }
    float fRadius;
    if (iRadius)
        fRadius = (float)iRadius;
    else
        fRadius = 100.0f;
    if (spref.m_pObject)
        spref.m_pObject->DecRefHandle();
    return fRadius;
}
}   // namespace f4m_14071e7e0

// @f4 0x14071ea00
namespace f4m_14071ea00 {
struct TypedValueSource_140718120;

extern float DAT_14371b438;
uint32_t FUN_14071a940(TypedValueSource_140718120*);
void* FUN_140717ee0(void* subject);
void* FUN_140728190(void* value, void* arg);
bool FUN_14047c9a0(void* value);
float FUN_140408390(void* value);

struct Subject_14071ea00 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    void* unk38;                    
};

float FUN_14071ea00(Subject_14071ea00* subject, void* arg, bool flag)
{
    int value = FUN_14071a940((TypedValueSource_140718120*)subject);
    if (value == 0) {
        void* current;
        if (flag)
            current = FUN_140717ee0(subject);
        else
            current = subject->unk38;

        if (current == 0)
            return DAT_14371b438;

        current = FUN_140728190(current, arg);
        if (current == 0)
            return DAT_14371b438;

        if (FUN_14047c9a0(current)) {
            __m128i ten = _mm_cvtsi32_si128(10);
            return _mm_cvtss_f32(_mm_cvtepi32_ps(ten));
        }

        value = (int)FUN_140408390(current);
    }

    if (value > 0)
        return (float)value;

    return DAT_14371b438;
}
}   // namespace f4m_14071ea00

// @f4 0x14071eac0
namespace f4m_14071eac0 {
struct Record_14071eac0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8;
    int state;
};
extern void FUN_14071c830(Record_14071eac0* record, void* context);

// src: reasoned - invokes initialization when the cached state has the uninitialized sentinel.
void InitializeStateIfNeeded(Record_14071eac0* record, void* context)
{
    if (record->state == -1)
        FUN_14071c830(record, context);
}
}   // namespace f4m_14071eac0

// @f4 0x14071eae0
namespace f4m_14071eae0 {
void* FUN_140717ee0(void);
void FUN_1407289b0(void*);

void FUN_14071eae0(void)
{
    void* result = FUN_140717ee0();
    if (result != 0)
    {
        FUN_1407289b0(result);
    }
}
}   // namespace f4m_14071eae0

// @f4 0x14071eb10
namespace f4m_14071eb10 {
uint64_t FUN_14071e0c0(uint64_t, uint32_t);
uint64_t FUN_1401a61d0(uint64_t);

uint32_t FUN_14071eb10(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = FUN_14071e0c0(value2, value1);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
        const uint64_t callResult2 = FUN_1401a61d0(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(callResult2);
        return 0;
    }
    return 1;
}
}   // namespace f4m_14071eb10

// @f4 0x14071eb80
namespace f4m_14071eb80 {
void FUN_140011500(void* target);

int32_t FUN_14071eb80(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_14071eb80

// @f4 0x14071ebb0
namespace f4m_14071ebb0 {
void FUN_1400115b0(void* target);

int32_t FUN_14071ebb0(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_14071ebb0

// @f4 0x14071ebd0
namespace f4m_14071ebd0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14071ebd0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14071ebd0

// @f4 0x14071ec00
namespace f4m_14071ec00 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_14071ec00(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14071ec00

// @f4 0x14071ec80
namespace f4m_14071ec80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14071ec80(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14071ec80

// @f4 0x14071ec90
namespace f4m_14071ec90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14071ec90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14071ec90

// @f4 0x14071ed10
namespace f4m_14071ed10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14071ed10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14071ed10

// @f4 0x14071ed90
namespace f4m_14071ed90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14071ed90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14071ed90

// @f4 0x14071ee40
namespace f4m_14071ee40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14071ee40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14071ee40

// @f4 0x14071ee60
namespace f4m_14071ee60 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14071ee60(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14071ee60

// @f4 0x14071ee90
namespace f4m_14071ee90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14071ee90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14071ee90

// @f4 0x14071eee0
namespace f4m_14071eee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14071eee0(ManagedObject* const& object)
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
}   // namespace f4m_14071eee0

// @f4 0x14071efa0
namespace f4m_14071efa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14071efa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14071efa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14071efa0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14071efa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14071efa0(void* context, Entry14071efa0** item)
{
    EntryManager14071efa0* manager = DAT_1438ccfd0;
    Entry14071efa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14071efa0

// @f4 0x14071eff0
namespace f4m_14071eff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14071eff0(ManagedObject* const& object)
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
}   // namespace f4m_14071eff0
