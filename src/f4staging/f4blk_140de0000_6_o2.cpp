// src/f4staging/f4blk_140de0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140de61a0
namespace f4m_140de61a0 {
// addr: 0x140de61a0
// src: reasoned, PC_PDB_2019 0x140de61a0
// FindNPCActorInFactionFunctor::operator(), records the first NPC in the faction and stops on a unique actor in it

class TESFaction_140de61a0;
class TESNPC_140de61a0;

class TESActorBaseData_140de61a0 {
public:
    bool FUN_14014a1e0(const TESFaction_140de61a0* apFaction) const;
};

class Actor_140de61a0 {
public:
    virtual void Pad000();
    virtual void Pad001();
    virtual void Pad002();
    virtual void Pad003();
    virtual void Pad004();
    virtual void Pad005();
    virtual void Pad006();
    virtual void Pad007();
    virtual void Pad008();
    virtual void Pad009();
    virtual void Pad00a();
    virtual void Pad00b();
    virtual void Pad00c();
    virtual void Pad00d();
    virtual void Pad00e();
    virtual void Pad00f();
    virtual void Pad010();
    virtual void Pad011();
    virtual void Pad012();
    virtual void Pad013();
    virtual void Pad014();
    virtual void Pad015();
    virtual void Pad016();
    virtual void Pad017();
    virtual void Pad018();
    virtual void Pad019();
    virtual void Pad01a();
    virtual void Pad01b();
    virtual void Pad01c();
    virtual void Pad01d();
    virtual void Pad01e();
    virtual void Pad01f();
    virtual void Pad020();
    virtual void Pad021();
    virtual void Pad022();
    virtual void Pad023();
    virtual void Pad024();
    virtual void Pad025();
    virtual void Pad026();
    virtual void Pad027();
    virtual void Pad028();
    virtual void Pad029();
    virtual void Pad02a();
    virtual void Pad02b();
    virtual void Pad02c();
    virtual void Pad02d();
    virtual void Pad02e();
    virtual void Pad02f();
    virtual void Pad030();
    virtual void Pad031();
    virtual void Pad032();
    virtual void Pad033();
    virtual void Pad034();
    virtual void Pad035();
    virtual void Pad036();
    virtual void Pad037();
    virtual void Pad038();
    virtual void Pad039();
    virtual void Pad03a();
    virtual void Pad03b();
    virtual void Pad03c();
    virtual void Pad03d();
    virtual void Pad03e();
    virtual void Pad03f();
    virtual void Pad040();
    virtual void Pad041();
    virtual void Pad042();
    virtual void Pad043();
    virtual void Pad044();
    virtual void Pad045();
    virtual void Pad046();
    virtual void Pad047();
    virtual void Pad048();
    virtual void Pad049();
    virtual void Pad04a();
    virtual void Pad04b();
    virtual void Pad04c();
    virtual void Pad04d();
    virtual void Pad04e();
    virtual void Pad04f();
    virtual void Pad050();
    virtual void Pad051();
    virtual void Pad052();
    virtual void Pad053();
    virtual void Pad054();
    virtual void Pad055();
    virtual void Pad056();
    virtual void Pad057();
    virtual void Pad058();
    virtual void Pad059();
    virtual void Pad05a();
    virtual void Pad05b();
    virtual void Pad05c();
    virtual void Pad05d();
    virtual void Pad05e();
    virtual void Pad05f();
    virtual void Pad060();
    virtual void Pad061();
    virtual void Pad062();
    virtual void Pad063();
    virtual void Pad064();
    virtual void Pad065();
    virtual void Pad066();
    virtual void Pad067();
    virtual void Pad068();
    virtual void Pad069();
    virtual void Pad06a();
    virtual void Pad06b();
    virtual void Pad06c();
    virtual void Pad06d();
    virtual void Pad06e();
    virtual void Pad06f();
    virtual void Pad070();
    virtual void Pad071();
    virtual void Pad072();
    virtual void Pad073();
    virtual void Pad074();
    virtual void Pad075();
    virtual void Pad076();
    virtual void Pad077();
    virtual void Pad078();
    virtual void Pad079();
    virtual void Pad07a();
    virtual void Pad07b();
    virtual void Pad07c();
    virtual void Pad07d();
    virtual void Pad07e();
    virtual void Pad07f();
    virtual void Pad080();
    virtual void Pad081();
    virtual void Pad082();
    virtual void Pad083();
    virtual void Pad084();
    virtual void Pad085();
    virtual void Pad086();
    virtual void Pad087();
    virtual void Pad088();
    virtual void Pad089();
    virtual void Pad08a();
    virtual void Pad08b();
    virtual void Pad08c();
    virtual void Pad08d();
    virtual void Pad08e();
    virtual void Pad08f();
    virtual void Pad090();
    virtual void Pad091();
    virtual void Pad092();
    virtual void Pad093();
    virtual void Pad094();
    virtual void Pad095();
    virtual void Pad096();
    virtual void Pad097();
    virtual void Pad098();
    virtual void Pad099();
    virtual void Pad09a();
    virtual void Pad09b();
    virtual void Pad09c();
    virtual void Pad09d();
    virtual void Pad09e();
    virtual void Pad09f();
    virtual void Pad0a0();
    virtual void Pad0a1();
    virtual void Pad0a2();
    virtual void Pad0a3();
    virtual void Pad0a4();
    virtual void Pad0a5();
    virtual void Pad0a6();
    virtual void Pad0a7();
    virtual void Pad0a8();
    virtual void Pad0a9();
    virtual void Pad0aa();
    virtual void Pad0ab();
    virtual void Pad0ac();
    virtual void Pad0ad();
    virtual void Pad0ae();
    virtual void Pad0af();
    virtual void Pad0b0();
    virtual void Pad0b1();
    virtual void Pad0b2();
    virtual void Pad0b3();
    virtual void Pad0b4();
    virtual void Pad0b5();
    virtual void Pad0b6();
    virtual void Pad0b7();
    virtual void Pad0b8();
    virtual void Pad0b9();
    virtual void Pad0ba();
    virtual void Pad0bb();
    virtual void Pad0bc();
    virtual void Pad0bd();
    virtual void Pad0be();
    virtual void Pad0bf();
    virtual void Pad0c0();
    virtual void Pad0c1();
    virtual void Pad0c2();
    virtual void Pad0c3();
    virtual void Pad0c4();
    virtual void Pad0c5();
    virtual void Pad0c6();
    virtual void Pad0c7();
    virtual void Pad0c8();
    virtual void Pad0c9();
    virtual void Pad0ca();
    virtual void Pad0cb();
    virtual void Pad0cc();
    virtual void Pad0cd();
    virtual void Pad0ce();
    virtual void Pad0cf();
    virtual void Pad0d0();
    virtual void Pad0d1();
    virtual void Pad0d2();
    virtual void Pad0d3();
    virtual void Pad0d4();
    virtual void Pad0d5();
    virtual void Pad0d6();
    virtual void Pad0d7();
    virtual void Pad0d8();
    virtual void Pad0d9();
    virtual void Pad0da();
    virtual void Pad0db();
    virtual void Pad0dc();
    virtual void Pad0dd();
    virtual void Pad0de();
    virtual void Pad0df();
    virtual void Pad0e0();
    virtual void Pad0e1();
    virtual void Pad0e2();
    virtual void Pad0e3();
    virtual void Pad0e4();
    virtual void Pad0e5();
    virtual void Pad0e6();
    virtual void Pad0e7();
    virtual void Pad0e8();
    virtual void Pad0e9();
    virtual void Pad0ea();
    virtual void Pad0eb();
    virtual void Pad0ec();
    virtual void Pad0ed();
    virtual void Pad0ee();
    virtual void Pad0ef();
    virtual void Pad0f0();
    virtual void Pad0f1();
    virtual void Pad0f2();
    virtual void Pad0f3();
    virtual void Pad0f4();
    virtual void Pad0f5();
    virtual void Pad0f6();
    virtual void Pad0f7();
    virtual void Pad0f8();
    virtual void Pad0f9();
    virtual void Pad0fa();
    virtual void Pad0fb();
    virtual void Pad0fc();
    virtual void Pad0fd();
    virtual void Pad0fe();
    virtual void Pad0ff();
    virtual void Pad100();
    virtual void Pad101();
    virtual void Pad102();
    virtual void Pad103();
    virtual void Pad104();
    virtual void Pad105();
    virtual void Pad106();
    virtual void Pad107();
    virtual void Pad108();
    virtual void Pad109();
    virtual bool IsInFaction(TESFaction_140de61a0* apFaction);
};

class TESNPC_140de61a0 {
public:
    char pad00[0x1a];
    unsigned char cFormType;
    char pad1b[0x68 - 0x1b];
    TESActorBaseData_140de61a0 kActorBaseData;
    char pad69[0x70 - 0x69];
    unsigned int uiFlags;

    bool GetUniqueFlag() const { return (uiFlags >> 5) & 1; }
    static Actor_140de61a0* FUN_1405b4000(TESNPC_140de61a0* apNPC);
};

enum ForEachResult_140de61a0 {
    kStop_140de61a0 = 0,
    kContinue_140de61a0 = 1
};

struct FindNPCActorInFactionFunctor_140de61a0 {
    TESNPC_140de61a0* pNPC;
    Actor_140de61a0* pActor;
    TESFaction_140de61a0* pFaction;

    ForEachResult_140de61a0 operator()(TESNPC_140de61a0* apForm);
};

ForEachResult_140de61a0 FindNPCActorInFactionFunctor_140de61a0::operator()(TESNPC_140de61a0* apForm) {
    TESNPC_140de61a0* pForm = apForm->cFormType == 0x2d ? apForm : 0;
    if (pForm && pForm->GetUniqueFlag()) {
        if (!pNPC && pForm->kActorBaseData.FUN_14014a1e0(pFaction)) {
            pNPC = pForm;
        }
        pActor = TESNPC_140de61a0::FUN_1405b4000(pForm);
        if (pActor) {
            if (pActor->IsInFaction(pFaction)) {
                pNPC = pForm;
                return kStop_140de61a0;
            }
        }
        pActor = 0;
    }
    return kContinue_140de61a0;
}
}   // namespace f4m_140de61a0

// @f4 0x140de6230
namespace f4m_140de6230 {
extern "C" void FUN_140dd8b30(void* self, void* other);

struct FUN_140de6230_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

extern "C" bool FUN_140de6230(FUN_140de6230_Struct* self, FUN_140de6230_Struct* other)
{
    if (other->unk00 == self->unk00) {
        if (self->unk08 != 0) {
            FUN_140dd8b30(other, self);
        } else {
            self->unk0c = 1;
        }
    }
    return self->unk0c == 0;
}
}   // namespace f4m_140de6230

// @f4 0x140de6280
namespace f4m_140de6280 {
struct ExtraDataList;

struct NiRefObject
{
    void *__vftable;
    volatile long m_uiRefCount;
};

void __fastcall NiRefObject_DeleteThis(NiRefObject *pThis);

struct TESObjectREFR
{
    void *__vftable;          // +0x00 (TESForm vtable)
    char pad_08[0x0C];        // +0x08
    unsigned int iFormID;     // +0x14 (from TESForm)
    char pad_18[0x08];        // +0x18
    NiRefObject BSHandleRefObject;  // +0x20
};
struct BSUntypedPointerHandle_21_5
{
    unsigned int iBits;
};
struct BSPointerHandle_TESObjectREFR : BSUntypedPointerHandle_21_5
{
};
struct BSPointerHandleSmartPointer_TESObjectREFR
{
    TESObjectREFR *m_pObject;
};

extern unsigned int DAT_1438cce04;

void __fastcall FUN_14008b620(const ExtraDataList *arExtra, BSPointerHandle_TESObjectREFR *href);
void __fastcall FUN_14000ab60(
    const BSPointerHandle_TESObjectREFR *handle,
    BSPointerHandleSmartPointer_TESObjectREFR *spref);

struct FindObjRefIDFunctor
{
    void *pObject;
    unsigned int iID;
    bool bFound;
    unsigned int __fastcall FUN_140de6280(const ExtraDataList *arExtra);
};

unsigned int __fastcall FindObjRefIDFunctor::FUN_140de6280(
    const ExtraDataList *arExtra)
{
    BSPointerHandle_TESObjectREFR href;
    FUN_14008b620(arExtra, &href);
    unsigned int result = 0;
    if (href.iBits != DAT_1438cce04)
    {
        BSPointerHandleSmartPointer_TESObjectREFR spref;
        spref.m_pObject = nullptr;
        FUN_14000ab60(&href, &spref);
        if (spref.m_pObject != nullptr)
        {
            if (spref.m_pObject->iFormID == this->iID)
                this->bFound = true;
            NiRefObject *refObj = &spref.m_pObject->BSHandleRefObject;
            if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
            {
                void **vtable = (void **)refObj->__vftable;
                ((void(__fastcall *)(void *))vtable[1])(refObj);
            }
        }
    }
    result = !this->bFound;
    return result;
}
}   // namespace f4m_140de6280

// @f4 0x140de6310
namespace f4m_140de6310 {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void Unknown38();
  virtual void Unknown40();
  virtual void Unknown48();
  virtual void Unknown50();
  virtual void Unknown58();
  virtual void Unknown60();
  virtual void Unknown68();
  virtual void Unknown70();
  virtual void Unknown78();
  virtual void Unknown80();
  virtual void Unknown88();
  virtual void Unknown90();
  virtual void Unknown98();
  virtual void UnknownA0();
  virtual void UnknownA8();
  virtual void UnknownB0();
  virtual void UnknownB8();
  virtual void UnknownC0();
  virtual void UnknownC8();
  virtual void UnknownD0();
  virtual void SlotD8(void *value);
};

bool FUN_140de6310(void *holder, VirtualObject *object) {
  if (object) {
    void *value = *reinterpret_cast<void **>(holder);
    object->SlotD8(value);
  }
  return true;
}
}   // namespace f4m_140de6310

// @f4 0x140de6340
namespace f4m_140de6340 {
class Object_140de6340
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual int GetType();      // 0x178
    char pad08[0x118 - 0x8];
    uint32_t flags;             // 0x118
};

void* FUN_140c7c130(Object_140de6340* object);

struct Owner_140de6340
{
    void* key;
};

int FUN_140de6340(Owner_140de6340* self, Object_140de6340* object)
{
    if (object && object->GetType() == 10 && FUN_140c7c130(object) == self->key)
        object->flags |= 4;
    return 1;
}
}   // namespace f4m_140de6340

// @f4 0x140de63a0
namespace f4m_140de63a0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140de63a0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[48](value1);
        if (result3 != 0) {
            char* value4 = *reinterpret_cast<char**>(arg1);
            char* value5 = *reinterpret_cast<char**>(value4);
            uint8_t result6 = (*reinterpret_cast<uint8_t (***)(char*)>(value4))[113](value4);
            if (result6 != 0) {
                char* value7 = *reinterpret_cast<char**>(arg1);
                *reinterpret_cast<char**>(arg0) = value7;
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
}   // namespace f4m_140de63a0

// @f4 0x140de64e0
namespace f4m_140de64e0 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum PACKAGE_OBJECT_TYPE { PACKAGE_OBJECT_TYPE_NONE = 0 };

class TESForm;
class TESBoundObject;

class TESPackage
{
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm* apForm);
};

class AIProcess
{
public:
    void SetItemBeingUsed(TESBoundObject* apObject);
};

class BGSInventoryItem
{
public:
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;        // 0x00
    void* spStackData;              // 0x08
};

class HasObjectsFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESBoundObject* pObj;           // 0x00
    PACKAGE_OBJECT_TYPE eObjectType;    // 0x08
    int iNumber;                    // 0x0c
    AIProcess* pProcess;            // 0x10
    PACKAGE_OBJECT_TYPE eMatchID;   // 0x18
    int iAmount;                    // 0x1c
};

// src: PC_PDB_2019 0x140de64e0
BSContainer::ForEachResult HasObjectsFunctor::operator()(const BGSInventoryItem& arItem)
{
    if ((pObj && pObj == arItem.pObject) || (!pObj && eObjectType && TESPackage::FormMatchesPackageObjectType((TESForm*)arItem.pObject, eObjectType)))
    {
        iAmount += arItem.SumStackCounts();
        if (pProcess)
            pProcess->SetItemBeingUsed(arItem.pObject);
        eMatchID = TESPackage::GetObjectTypeFromForm((TESForm*)arItem.pObject);
    }
    return iAmount < iNumber ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_140de64e0

// @f4 0x140de6550
namespace f4m_140de6550 {
struct Cls_140de6550 {
    uint8_t unk00[8];
    void* obj08;
    uint8_t flags10;
};

extern "C" bool FUN_140de6550(Cls_140de6550* self, uint32_t bit)
{
    if ((self->flags10 & (1 << bit)) != 0) {
        void* p = self->obj08;
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn3e0)(void*);
        void* r = reinterpret_cast<Fn3e0>(vt[0x3e0 / 8])(p);
        void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
        void** vt2 = *reinterpret_cast<void***>(r);
        typedef void (__fastcall *Fnd0)(void*, void*);
        reinterpret_cast<Fnd0>(vt2[0xd0 / 8])(r, arg);
    }
    return true;
}
}   // namespace f4m_140de6550

// @f4 0x140de6a20
namespace f4m_140de6a20 {
// The global data passed to the form cleanup.  src: reasoned name
extern "C" void* DAT_145aa4710;

extern "C" void FUN_140433d30(void* object, void* data);
extern "C" void FUN_140df4150(void* object, void* target);
extern "C" void FUN_140df42f0(void* object, void* target);
extern "C" void FUN_14081bd00(void* object, void* target);

// The object whose form is registered.  src: reasoned name
struct FormOwner
{
    void* m_pForm;  // 0x00
};

// The object holding the shared reference target.  src: reasoned name
struct TargetOwner
{
    void* m_pTarget;  // 0x00
};

// src: reasoned name — rebinds the form's three target slots to the owned target.
void FUN_140de6a20(TargetOwner* self, FormOwner* owner)
{
    if (!owner->m_pForm)
        return;

    FUN_140433d30((char*)owner->m_pForm + 0x68, DAT_145aa4710);

    FUN_140df4150((char*)owner->m_pForm + 0xc0,
                  self->m_pTarget ? (char*)self->m_pTarget + 0x138 : NULL);
    FUN_140df42f0((char*)owner->m_pForm + 0x118,
                  self->m_pTarget ? (char*)self->m_pTarget + 0x148 : NULL);
    FUN_14081bd00((char*)owner->m_pForm + 0x170,
                  self->m_pTarget ? (char*)self->m_pTarget + 0x140 : NULL);
}
}   // namespace f4m_140de6a20

// @f4 0x140de6ad0
namespace f4m_140de6ad0 {
void FUN_140e13c90(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t FUN_140de6ad0(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    FUN_140e13c90(v1, p1, 0);
    return 1;
}
}   // namespace f4m_140de6ad0

// @f4 0x140de6af0
namespace f4m_140de6af0 {
extern "C" void* FUN_140e117f0(void* self);

struct Cls_140de6af0 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10;
    uint8_t unk11[7];
    void* unk18;
    uint8_t unk20;
};

extern "C" uint8_t FUN_140de6af0(Cls_140de6af0* self, int bit)
{
    if (self->unk20 != 0) {
        void* rax = FUN_140e117f0(self->unk08);
        if (rax == nullptr) {
            return 1;
        }
        uint32_t mask = 1U << bit;
        self->unk10 |= static_cast<uint8_t>(mask);
        return 1;
    }
    uint32_t mask = 1U << bit;
    if ((self->unk10 & mask) == 0) {
        return 1;
    }
    void* rax = FUN_140e117f0(self->unk08);
    void* rdx = self->unk18;
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0x19])(rax, rdx);
    return 1;
}
}   // namespace f4m_140de6af0

// @f4 0x140de6b70
namespace f4m_140de6b70 {
void FUN_14081edf0(void*, void*);

int FUN_140de6b70(void* apArg1, void* apArg2)
{
    FUN_14081edf0(apArg2, apArg1);
    return 1;
}
}   // namespace f4m_140de6b70

// @f4 0x140de6b90
namespace f4m_140de6b90 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1459d75c8;
void FUN_140e1c0b0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

void FUN_140de6b90(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_140e1c0b0(DAT_1459d75c8, apThis->u0, auiArg1, 1, auiArg2, 0xffffffff, 0, 0, 1, 0, 0);
}
}   // namespace f4m_140de6b90

// @f4 0x140de6cb0
namespace f4m_140de6cb0 {
void FUN_1402f7b50(void*, int, int);

void FUN_140de6cb0(void* apArg1)
{
    FUN_1402f7b50(apArg1, 0, 0);
}
}   // namespace f4m_140de6cb0

// @f4 0x140de6cc0
namespace f4m_140de6cc0 {
void FUN_141b41e60(void* member);
extern const void* const DAT_142d2d850[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTAnimationGraphDataChannelOfActor; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTAnimationGraphDataChannelOfActor(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d2d850;
    FUN_141b41e60(static_cast<unsigned char*>(object) + 0x10);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140de6cc0

// @f4 0x140de6d30
namespace f4m_140de6d30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de6d30(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de6d30

// @f4 0x140de6da0
namespace f4m_140de6da0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de6da0(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de6da0

// @f4 0x140de6e10
namespace f4m_140de6e10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de6e10(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de6e10

// @f4 0x140de6e80
namespace f4m_140de6e80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de6e80(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de6e80

// @f4 0x140de6ef0
namespace f4m_140de6ef0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de6ef0(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de6ef0

// @f4 0x140de6f60
namespace f4m_140de6f60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de6f60(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de6f60

// @f4 0x140de6fd0
namespace f4m_140de6fd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140de6fd0(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140de6fd0
