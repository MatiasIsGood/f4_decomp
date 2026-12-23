// src/f4staging/f4blk_1405b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405b80d0
namespace f4m_1405b80d0 {
struct Source_1405b80d0 {
    uint8_t unk000[0x390];
    uint16_t* entries;      
    uint32_t count;         
};

struct Target_1405b80d0 {
    uint8_t unk000[0x1b8];
    Source_1405b80d0* source;   
    uint8_t unk1c0[0x68];
    uint8_t list228;            
};

void* FUN_140569070(int kind, uint16_t id);
void FUN_1405d24f0(void* list, void* item);
void FUN_1405ce410(void* list, void* item);

void FUN_1405b80d0(Target_1405b80d0* target, Source_1405b80d0* source)
{
    Source_1405b80d0* previous = target->source;
    if (previous == source)
        return;

    if (source != 0) {
        for (uint32_t i = 0; i < source->count; ++i) {
            void* item = FUN_140569070(2, source->entries[i]);
            FUN_1405d24f0(&target->list228, item);
        }
    }

    if (previous != 0) {
        for (uint32_t i = 0; i < previous->count; ++i) {
            void* item = FUN_140569070(2, previous->entries[i]);
            FUN_1405ce410(&target->list228, item);
        }
    }
}
}   // namespace f4m_1405b80d0

// @f4 0x1405b8d20
namespace f4m_1405b8d20 {
void FUN_1403235d0();

void FUN_1405b8d20(void)
{
    FUN_1403235d0();
    return;
}
}   // namespace f4m_1405b8d20

// @f4 0x1405b8d30
namespace f4m_1405b8d30 {
extern "C" void FUN_1405badf0(void* self);

struct Cls_1405b8d30 {
    void** vtable;
    uint8_t unk08[0x1b0];
    void* ptr1b8;
    uint8_t unk1c0[0x80];
    void* ptr240;
};

extern "C" void FUN_1405b8d30(Cls_1405b8d30* self)
{
    if (self->ptr1b8 == nullptr) {
        return;
    }
    if (self->ptr240 == nullptr) {
        return;
    }
    typedef bool (*Fn260)(Cls_1405b8d30*);
    if ((reinterpret_cast<Fn260>(self->vtable[0x260 / 8]))(self)) {
        FUN_1405badf0(self);
    }
    typedef void (*Fn68)(Cls_1405b8d30*, uint32_t);
    reinterpret_cast<Fn68>(self->vtable[0x68 / 8])(self, 0x208);
}
}   // namespace f4m_1405b8d30

// @f4 0x1405b8d90
namespace f4m_1405b8d90 {
class NiAVObject;
class BSFaceGenNiNode;
class TESForm;
class TESObjectARMO;
class TESRace {
public:
  char raceData[0x60];
  TESObjectARMO *pSkin;
};
enum SEX { SEX_MALE, SEX_FEMALE };
enum ENUM_FORM_ID { kNONE = 0, kALCH = 0x2b };
enum RESET_3D_FLAGS { RESET_3D_MODEL = 1, RESET_3D_HEAD = 0x800 };
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_TORSO, LIMB_HEAD1 };
}

struct BIPOBJECT {
  TESForm *parent;
  char objectData[0x50];
};
class BipedAnim {
public:
  char animHeader[0xf30];
  BIPOBJECT object[44];
  void InitNaked(TESRace *apRace, TESObjectARMO *apSkin, SEX aeSex);
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  T *pObject;
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedAnimPtr;

class DismemberedLimb;
class ExtraDismemberedLimbs {
public:
  char extraHeader[0x30];
  unsigned int uiLimbCount;
  DismemberedLimb *GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};
class ExtraDataList {
public:
  ExtraDismemberedLimbs *GetDismembermentExtra();
};

struct ProcessCachedValues {
  char cachedHeader[0x24];
  unsigned int uiFlags;
  bool IsNoWeapon() const { return (uiFlags >> 21) & 1; }
};
class AIProcess {
public:
  char processHeader[0x18];
  ProcessCachedValues *GetCachedValues() {
    return middleHigh ? reinterpret_cast<ProcessCachedValues *>(&cachedBase) : 0;
  }
  char cachedBase[8];
  void *middleHigh;
  void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
  bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char formData[0x12];
  unsigned char formType;
  char refrData[0x100 - 0x1b];
  ExtraDataList *extraList;
  char refrData2[0x300 - 0x108];
  virtual NiAVObject *Get3D() const;
  void InitDefaultWorn(bool abWeapon, bool abAllowChanges);
  void InitWorn(const BipedAnimPtr &aspBipedAnim);
  void InitFavorites(const BipedAnimPtr &aspBipedAnim, ENUM_FORM_ID aeFormType);
  void FixDisplayedHeadParts(BSFaceGenNiNode *apFaceNode, bool abAllowDismembered,
                             bool abEnableAllSegments);
};
class Actor : public TESObjectREFR {
public:
  AIProcess *currentProcess;
  AIProcess *GetCurrentProcess() const { return currentProcess; }
};
class PlayerCharacter {
public:
  virtual ~PlayerCharacter();
  virtual void vpad0();
  virtual void vpad1();
  virtual void vpad2();
  virtual void vpad3();
  virtual void vpad4();
  virtual void vpad5();
  virtual void vpad6();
  virtual void vpad7();
  virtual void vpad8();
  virtual void vpad9();
  virtual void vpad10();
  virtual void vpad11();
  virtual void vpad12();
  virtual void vpad13();
  virtual void vpad14();
  virtual void vpad15();
  virtual void vpad16();
  virtual void vpad17();
  virtual void vpad18();
  virtual void vpad19();
  virtual void vpad20();
  virtual void vpad21();
  virtual void vpad22();
  virtual void vpad23();
  virtual void vpad24();
  virtual void vpad25();
  virtual void vpad26();
  virtual void vpad27();
  virtual void vpad28();
  virtual void vpad29();
  virtual void vpad30();
  virtual void vpad31();
  virtual void vpad32();
  virtual void vpad33();
  virtual void vpad34();
  virtual void vpad35();
  virtual void vpad36();
  virtual void vpad37();
  virtual void vpad38();
  virtual void vpad39();
  virtual void vpad40();
  virtual void vpad41();
  virtual void vpad42();
  virtual void vpad43();
  virtual void vpad44();
  virtual void vpad45();
  virtual void vpad46();
  virtual void vpad47();
  virtual void vpad48();
  virtual void vpad49();
  virtual void vpad50();
  virtual void vpad51();
  virtual void vpad52();
  virtual void vpad53();
  virtual void vpad54();
  virtual void vpad55();
  virtual void vpad56();
  virtual void vpad57();
  virtual void vpad58();
  virtual void vpad59();
  virtual void vpad60();
  virtual void vpad61();
  virtual void vpad62();
  virtual void vpad63();
  virtual void vpad64();
  virtual void vpad65();
  virtual void vpad66();
  virtual void vpad67();
  virtual void vpad68();
  virtual void vpad69();
  virtual void vpad70();
  virtual void vpad71();
  virtual void vpad72();
  virtual void vpad73();
  virtual void vpad74();
  virtual void vpad75();
  virtual void vpad76();
  virtual void vpad77();
  virtual void vpad78();
  virtual void vpad79();
  virtual void vpad80();
  virtual void vpad81();
  virtual void vpad82();
  virtual void vpad83();
  virtual void vpad84();
  virtual void vpad85();
  virtual void vpad86();
  virtual void vpad87();
  virtual void vpad88();
  virtual void vpad89();
  virtual void vpad90();
  virtual void vpad91();
  virtual void vpad92();
  virtual void vpad93();
  virtual void vpad94();
  virtual void vpad95();
  virtual void vpad96();
  virtual void vpad97();
  virtual void vpad98();
  virtual void vpad99();
  virtual void vpad100();
  virtual void vpad101();
  virtual void vpad102();
  virtual void vpad103();
  virtual void vpad104();
  virtual void vpad105();
  virtual void vpad106();
  virtual void vpad107();
  virtual void vpad108();
  virtual void vpad109();
  virtual void vpad110();
  virtual void vpad111();
  virtual void vpad112();
  virtual void vpad113();
  virtual void vpad114();
  virtual void vpad115();
  virtual void vpad116();
  virtual void vpad117();
  virtual void vpad118();
  virtual void vpad119();
  virtual void vpad120();
  virtual void vpad121();
  virtual void vpad122();
  virtual void vpad123();
  virtual void vpad124();
  virtual void vpad125();
  virtual void vpad126();
  virtual void vpad127();
  virtual void vpad128();
  virtual void vpad129();
  virtual void vpad130();
  virtual void vpad131();
  virtual void vpad132();
  virtual void vpad133();
  virtual void vpad134();
  virtual void vpad135();
  virtual void vpad136();
  virtual void vpad137();
  virtual void vpad138();
  virtual void vpad139();
  virtual void vpad140();
  virtual void vpad141();
  virtual void vpad142();
  virtual void vpad143();
  virtual void vpad144();
  virtual void vpad145();
  virtual void vpad146();
  virtual void vpad147();
  virtual void vpad148();
  virtual void vpad149();
  virtual void vpad150();
  virtual void vpad151();
  virtual void vpad152();
  virtual void vpad153();
  virtual void vpad154();
  virtual void vpad155();
  virtual void vpad156();
  virtual void vpad157();
  virtual void vpad158();
  virtual void vpad159();
  virtual const BipedAnimPtr &GetBiped(bool abFirstPerson);
};
extern TESObjectREFR *DAT_1459d6fd0;
extern bool DAT_1437154d8;
extern PlayerCharacter *DAT_145aa4388;

class TESActorBase {
public:
  virtual ~TESActorBase();
  char actorBaseData[0x68];
  union { unsigned int uiActorFlags; struct { unsigned int bFemale : 1; } actorFlags; };
  char actorBaseData2[0x150 - 0x74];
  TESObjectARMO *pSkin;
  char actorBaseData3[0x1b8 - 0x158];
  TESRace *pRace;
  bool ShouldRunInitDefaultWorn(TESObjectREFR *apRef);
  bool IsFemale() const { return (uiActorFlags & 1) != 0; }
  SEX GetSex() const { return static_cast<SEX>(IsFemale()); }
};

class TESNPC : public TESActorBase {
public:
  TESObjectARMO *GetSkin() const {
    TESObjectARMO *pskin = pSkin;
    if (!pskin && pRace)
      pskin = pRace->pSkin;
    return pskin;
  }
  void InitParts(TESObjectREFR *apRef, const BipedAnimPtr &aspBipedAnim,
                 bool abForceInitDefaultWorn);
};

// src: PC_PDB_2019 0x1405b8d90
void TESNPC::InitParts(TESObjectREFR *apRef, const BipedAnimPtr &aspBipedAnim,
                       bool abForceInitDefaultWorn) {
  if (aspBipedAnim && !abForceInitDefaultWorn) {
    for (unsigned int i = 0; i < 44; ++i) {
      if (aspBipedAnim->object[i].parent)
        return;
    }
  }
  Actor *pactor = apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
  AIProcess *pprocess = pactor ? pactor->GetCurrentProcess() : 0;
  if (pprocess) {
    pprocess->Set3DUpdateFlag(RESET_3D_MODEL);
    if (pactor) {
      ExtraDismemberedLimbs *plimbs = pactor->extraList->GetDismembermentExtra();
      if (plimbs && plimbs->uiLimbCount > 0)
        pprocess->Set3DUpdateFlag(RESET_3D_HEAD);
    }
  }
  if ((!apRef->TESObjectREFR::Get3D() || abForceInitDefaultWorn) &&
      (ShouldRunInitDefaultWorn(apRef) || abForceInitDefaultWorn)) {
    bool bweapon = true;
    if (pprocess) {
      ProcessCachedValues *pcached = pprocess->GetCachedValues();
      if (pcached && pcached->IsNoWeapon())
        bweapon = false;
    }
    apRef->InitDefaultWorn(bweapon, false);
  }
  if (aspBipedAnim)
    aspBipedAnim->InitNaked(pRace, GetSkin(), GetSex());
  apRef->InitWorn(aspBipedAnim);
  if (apRef == DAT_1459d6fd0 && !DAT_1437154d8)
    apRef->InitFavorites(aspBipedAnim, kALCH);
  if (pprocess && pprocess->Get3DUpdateFlag(RESET_3D_HEAD)) {
    ExtraDismemberedLimbs *plimbs = pactor->extraList->GetDismembermentExtra();
    if (plimbs && plimbs->GetDismemberedLimb(BGSBodyPartDefs::LIMB_HEAD1))
      return;
  }
  if (aspBipedAnim.pObject != DAT_145aa4388->GetBiped(true).pObject)
    apRef->FixDisplayedHeadParts(0, false, true);
}
}   // namespace f4m_1405b8d90

// @f4 0x1405b8f90
namespace f4m_1405b8f90 {
struct TESFile;
struct TESForm;
struct TESNPC;

extern char DAT_142cbae18[];

TESFile* FUN_140153690(TESForm* form, int mode);
bool FUN_140131f80(TESFile* file);
int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);

struct TESNPC
{
    uint8_t pad0[0x14];
    uint32_t flags;
    uint8_t pad18[0x258];
    TESNPC* faceNPC;
    uint8_t pad278[0x30];

    bool GetFaceGenGeomFileName(char* apFileName) const;
};

// src: PC_PDB_2019 0x1405b8f90
bool TESNPC::GetFaceGenGeomFileName(char* apFileName) const
{
    const TESNPC* npc = this;
    while (npc->faceNPC != 0)
    {
        const TESNPC* next = npc;
        while (next->faceNPC != 0)
            next = next->faceNPC;
        npc = next;
    }

    TESFile* file = FUN_140153690((TESForm*)npc, 0);
    if (file == 0)
        return false;

    uint32_t flags = npc->flags;
    bool ok = FUN_140131f80(file);
    uint32_t mask = (ok ? 0xFFFu : 0xFFFFFFu) & flags;
    FUN_1400431d0(apFileName, 0x104, DAT_142cbae18, (char*)file + 0x70, mask);
    return true;
}
}   // namespace f4m_1405b8f90
