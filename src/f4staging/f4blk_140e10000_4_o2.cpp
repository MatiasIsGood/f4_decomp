// src/f4staging/f4blk_140e10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140e14010
namespace f4m_140e14010 {
struct Actor;

struct Frame {
    void* vtable;
    uint8_t pad8[0x20];
    void* bsFixed1;
    void* bsFixed2;
    uint32_t f38;
    uint8_t pad3c[0x4];
    uint8_t xmm[16];
    uint32_t f50;
    uint8_t pad54[0x4];
    uint32_t f58;
};

extern uint64_t DAT_142c4a270;
extern uint64_t DAT_142c4a2a8;

void* FUN_14006b2a0(void);
void* FUN_14016a990(void*, uint32_t, void*, void*, void*, uint32_t);
void FUN_14016a880(void*);
void FUN_140f1e880(void*);
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);

void FUN_140e14010(Actor* this_)
{
    void* mgr = FUN_14006b2a0();
    void* r9 = *(void**)((uint8_t*)mgr + 0x1c0);
    if (r9 == 0) return;
    Frame frame;
    float zero = 0.0f;
    (*(float*)((uint8_t*)&frame + 0xa8)) = zero;
    uint32_t eax = *(uint32_t*)((uint8_t*)&frame + 0xa8);
    FUN_14016a990(&frame, 2, this_, r9, 0, eax);
    FUN_141b41ca0(&frame.bsFixed1);
    FUN_141b41ca0(&frame.bsFixed2);
    __m128i z = _mm_setzero_si128();
    *(__m128i*)frame.xmm = z;
    frame.vtable = (void*)&DAT_142c4a2a8;
    frame.f38 = 0;
    frame.f50 = 0;
    frame.f58 = 0;
    FUN_140f1e880(&frame);
    frame.vtable = (void*)&DAT_142c4a270;
    FUN_141b41e60(&frame.bsFixed2);
    FUN_141b41e60(&frame.bsFixed1);
    FUN_14016a880(&frame);
}
}   // namespace f4m_140e14010

// @f4 0x140e144b0
namespace f4m_140e144b0 {
extern "C" void FUN_140c54400(void* item, void* argument);

// The object keeps four notification slots starting at +0x3c8.
// src: reasoned name
struct Notifier {
    char pad0[0x3c8];
    void* slots[4];  // +0x3c8
};

// Forwards the argument to every installed slot.
// src: reasoned name
void NotifyAll(Notifier* self, void* argument)
{
    void** slot = self->slots;
    uint64_t remaining = 4;
    do {
        if (*slot)
            FUN_140c54400(*slot, argument);
        ++slot;
    } while (--remaining);
}
}   // namespace f4m_140e144b0

// @f4 0x140e14500
namespace f4m_140e14500 {
class Actor;
class AIProcess;
class SpellItem;

struct SpellData {
  SpellItem **spells;
  void *leveledSpells;
  void *shouts;
  unsigned numSpells;
  SpellItem *GetSpell(unsigned i) const {
    return i < numSpells ? spells[i] : 0;
  }
};
class TESSpellList {
public:
  void *vtable;
  SpellData *pSpellData;
  int GetSpellCount() const {
    return pSpellData ? pSpellData->numSpells : 0;
  }
  SpellItem *GetSpell(unsigned i) const {
    return pSpellData ? pSpellData->GetSpell(i) : 0;
  }
};
class TESActorBase { public: char components[0xe8]; TESSpellList spellList; };
class TESRace { public: char components[0x48]; TESSpellList spellList; };
template <class T> struct SmallSpellArray {
  unsigned capacity;
  union {
    T *heap;
    T local;
  };
  unsigned size;
  T *entries() { return capacity & 0x80000000 ? &local : heap; }
  T &operator[](unsigned i) { return entries()[i]; }
};

class AIProcess {
public:
  BSSimpleList<SpellItem *> *GetLeveledSpells(Actor *apActor,
                                              bool abIncludeDiseases) throw();
};

class Actor {
public:
  class ForEachSpellVisitor {
  public:
    virtual ~ForEachSpellVisitor();
    virtual int Visit(SpellItem *apSpell) throw();
  };
  char referenceData[0x300];
  AIProcess *pCurrentProcess;
  char actorData[0x3b0 - 0x308];
  SmallSpellArray<SpellItem *> AddedSpellsA;
  char magicData[0x418 - 0x3c8];
  TESRace *pRace;

  TESActorBase *GetActorBase() const throw();
  void ForEachSpell(ForEachSpellVisitor &arVisitor);
};
extern Actor *DAT_1459d6fd0;

// src: PC_PDB_2019 0x140e14500
void Actor::ForEachSpell(ForEachSpellVisitor &arVisitor) {
  int eResult = 1;
  for (unsigned i = 0; i < AddedSpellsA.size && eResult == 1; ++i)
    eResult = arVisitor.Visit(AddedSpellsA[i]);
  TESActorBase *pbase = GetActorBase();
  int iCount = pbase->spellList.GetSpellCount();
  for (int i = 0; i < iCount && eResult == 1; ++i) {
    SpellItem *pspell = pbase->spellList.GetSpell(i);
    if (pspell)
      eResult = arVisitor.Visit(pspell);
  }
  TESRace *prace = pRace;
  if (prace) {
    int iCount = prace->spellList.GetSpellCount();
    for (int i = 0; i < iCount && eResult == 1; ++i) {
      SpellItem *pspell = prace->spellList.GetSpell(i);
      if (pspell)
        eResult = arVisitor.Visit(pspell);
    }
  }
  if (pCurrentProcess && this != DAT_1459d6fd0) {
    BSSimpleList<SpellItem *> *plist =
        pCurrentProcess->GetLeveledSpells(this, true);
    for (; plist && (plist->m_pkNext || plist->m_item) && eResult == 1;
         plist = plist->m_pkNext) {
      if (plist->m_item)
        eResult = arVisitor.Visit(plist->m_item);
    }
  }
}
}   // namespace f4m_140e14500

// @f4 0x140e146b0
namespace f4m_140e146b0 {
extern "C" void FUN_140e14500(void* self, void* visitor);

// src: RTTI (class key)
struct HasSpellVisitor
{
    void* m_pArg;     // 0x08
    bool  m_bResult;  // 0x10

    HasSpellVisitor(void* arg) : m_pArg(arg), m_bResult(false) {}

    virtual void Visit();
};

// src: reasoned name
bool FUN_140e146b0(void* self, void* arg2)
{
    HasSpellVisitor visitor(arg2);
    FUN_140e14500(self, &visitor);
    return visitor.m_bResult;
}
}   // namespace f4m_140e146b0

// @f4 0x140e146f0
namespace f4m_140e146f0 {
extern "C" void* FUN_140078040(void* self);
extern "C" void FUN_140c53880(void* self, void* arg);
extern "C" void FUN_140c66a70(void* self, void* arg);
extern "C" void FUN_140c538b0(void* self);
extern "C" void FUN_140c53940(void* self, uint8_t arg);
extern "C" void* FUN_140c668d0(void* self, void* arg);
extern "C" void FUN_141ac8110(void* self);

struct Cls_140e146f0 {
    uint8_t unk00[0xb8];
    void* unk_b8;
    uint8_t unk_c0[0x328];
    void* unk_3e8;
};

extern "C" void FUN_140e146f0(Cls_140e146f0* self, int index, uint8_t flag1, uint8_t flag2)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
    if (r == nullptr) {
        return;
    }
    if (self->unk_b8 == nullptr) {
        return;
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* rbx = reinterpret_cast<void*(*)(void*, int)>(vtbl2[0x7c])(self, index);
    if (rbx == nullptr) {
        return;
    }
    if (flag1 != 0) {
        void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3e8 + static_cast<int64_t>(index) * 8);
        if (rdi == nullptr) {
            return;
        }
        if (flag2 != 0) {
            void* rax = FUN_140078040(rdi);
            if (rax != nullptr) {
                void* rax2 = FUN_140078040(rdi);
                FUN_140c53880(rbx, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax2) + 0x100));
            }
            FUN_140c66a70(rbx, nullptr);
        } else {
            FUN_140c538b0(rbx);
        }
    } else {
        FUN_140c53940(rbx, 1);
        void* rax = FUN_140c668d0(rbx, nullptr);
        FUN_141ac8110(rax);
    }
}
}   // namespace f4m_140e146f0

// @f4 0x140e149e0
namespace f4m_140e149e0 {
class TESBoundObject : public TESForm {};
template<int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};
template<class T, class H> class BSPointerHandle : public H {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ObjectRefHandle;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ObjectRefHandle GetHandle();
    char referenceComponents[0xe0-0x30];
    TESBoundObject* pObjectReference;
    char loadedReferenceData[0x28];
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};
extern bool FUN_14000ac90(const ObjectRefHandle&, NiPointer<TESObjectREFR>&);
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const ObjectRefHandle& handle) { FUN_14000ac90(handle, *this); }
};
class EffectSetting : public TESForm {
public:
    char settingComponents[0x50];
    struct EffectSettingData {
        unsigned iFlags;
        char effectParameters[0x6c];
        TESForm* pProjectileBase;
        bool IsFlagSet(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    } data;
};
class EffectItem {
public:
    bool IsHostile();
    char data[0x10];
    EffectSetting* pEffectSetting;
};
class MagicItem : public TESForm {
public:
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual unsigned GetSpellType() const;
    char magicComponents[0x90];
    int iHostileCount;
};
class Actor;
class MagicTarget {
public:
    struct AddTargetData {
        Actor* pCaster;
        MagicItem* pSpell;
        EffectItem* pEffectItem;
        TESBoundObject* pSource;
        void* pCallback;
        void* pResultsCollector;
        NiPoint3 ExplosionLocation;
        float fMagnitude;
        int eCastingSource;
        bool bAreaTarget, bDualCast;
    };
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData&);
};
class Actor : public TESObjectREFR, public MagicTarget {
public:
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void slot172();
    virtual void slot173();
    virtual void slot174();
    virtual void slot175();
    virtual void slot176();
    virtual void slot177();
    virtual void slot178();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
    virtual void slot183();
    virtual void slot184();
    virtual void slot185();
    virtual void slot186();
    virtual void slot187();
    virtual void slot188();
    virtual void slot189();
    virtual void slot190();
    virtual void slot191();
    virtual void slot192();
    virtual void slot193();
    virtual void slot194();
    virtual void slot195();
    virtual void slot196();
    virtual void slot197();
    virtual void slot198();
    virtual void slot199();
    virtual void slot200();
    virtual void slot201();
    virtual void slot202();
    virtual void slot203();
    virtual void slot204();
    virtual void slot205();
    virtual void slot206();
    virtual void slot207();
    virtual void slot208();
    virtual void slot209();
    virtual void slot210();
    virtual void slot211();
    virtual void slot212();
    virtual void slot213();
    virtual void slot214();
    virtual void slot215();
    virtual void slot216();
    virtual void slot217();
    virtual void slot218();
    virtual void slot219();
    virtual void slot220();
    virtual void slot221();
    virtual void slot222();
    virtual void slot223();
    virtual void slot224();
    virtual void slot225();
    virtual void slot226();
    virtual void slot227();
    virtual void slot228();
    virtual void slot229();
    virtual void slot230();
    virtual void slot231();
    virtual void slot232();
    virtual void slot233();
    virtual void slot234();
    virtual void slot235();
    virtual void slot236();
    virtual void slot237();
    virtual void slot238();
    virtual void slot239();
    virtual void slot240();
    virtual void slot241();
    virtual void slot242();
    virtual void slot243();
    virtual bool CheckValidTarget(TESObjectREFR&) const;
    virtual bool AddTarget(AddTargetData& arData) throw();
};
class EnchantmentItem : public MagicItem {
public:
    bool IsValidEnchantmentForWeapon() const;
};
extern bool FUN_140e16810(Actor&, MagicItem&);
extern const BSFixedString& FUN_140158810();
namespace TESObjectREFR_Events {
    void SendHit(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&, unsigned, unsigned, const BSFixedString&);
}
class TaskQueueInterface;
extern TaskQueueInterface* DAT_145ac64f0;
extern void FUN_140d5f700(TaskQueueInterface*,Actor&,Actor&,const void*,EffectItem*);

// src: PC_PDB_2019 0x140e149e0
bool Actor::AddTarget(AddTargetData& arData) throw() {
    bool result = true;
    if (FUN_140e16810(*this, *arData.pSpell)) result = false;
    else if (arData.pCaster && this != arData.pCaster && arData.pEffectItem->IsHostile() && !arData.pCaster->CheckValidTarget(*this)) result = false;
    if (result) {
        result = MagicTarget::AddTarget(arData);
        if (result) {
            unsigned type = arData.pSpell->GetSpellType();
            if (type != 1 && type != 4 && type != 10 && arData.pCaster && arData.pCaster->pObjectReference != pObjectReference &&
                arData.pEffectItem && !arData.pEffectItem->pEffectSetting->data.IsFlagSet(4)) {
                TESBoundObject* weapon = arData.pSource;
                if (!weapon || weapon->cFormType != 0x2b) weapon = 0;
                BSPointerHandleSmartPointer htarget(GetHandle());
                BSPointerHandleSmartPointer hcause(arData.pCaster->GetHandle());
                TESForm* projectile = arData.pEffectItem->pEffectSetting->data.pProjectileBase;
                unsigned projectileID = projectile ? projectile->iFormID : 0;
                unsigned sourceID = weapon ? weapon->iFormID : arData.pSpell->iFormID;
                TESObjectREFR_Events::SendHit(htarget,hcause,sourceID,projectileID,FUN_140158810());
                if (arData.pSpell->iHostileCount > 0 &&
                    (arData.pSpell->GetSpellType() != 6 || !static_cast<EnchantmentItem*>(arData.pSpell)->IsValidEnchantmentForWeapon() ||
                     (arData.pSource && arData.pSource->cFormType == 0x2c && arData.bAreaTarget)) &&
                    arData.pSpell->GetSpellType() != 7)
                    FUN_140d5f700(DAT_145ac64f0,*this,*arData.pCaster,0,arData.pEffectItem);
            }
        }
    }
    return result;
}
}   // namespace f4m_140e149e0

// @f4 0x140e14c30
namespace f4m_140e14c30 {
struct Part;
int FUN_140e79630(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int FUN_140e14c30();
};

// Hands the part on when there is one.
int Owner::FUN_140e14c30()
{
    if (part)
        return FUN_140e79630(part);
    return 0;
}
}   // namespace f4m_140e14c30

// @f4 0x140e14c50
namespace f4m_140e14c50 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e79610(Part* part);

// Passes the part on when there is one.
void FUN_140e14c50(Owner* owner)
{
    if (owner->part)
        FUN_140e79610(owner->part);
}
}   // namespace f4m_140e14c50

// @f4 0x140e14c70
namespace f4m_140e14c70 {
// A game object whose pointer at offset 0x300 selects an alternate value.
struct SelectableObject {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    void* unk300;
};

// Returns the selected float when the pointer is valid. src: reasoned from tail-call target
extern "C" float FUN_140e79650(void* selector);

// Returns the selector's value, or -1.0 when there is no selector.
float FUN_140e14c70(SelectableObject* object) {
    void* selector = object->unk300;
    if (selector != nullptr)
        return FUN_140e79650(selector);
    return -1.0f;
}
}   // namespace f4m_140e14c70

// @f4 0x140e14c90
namespace f4m_140e14c90 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e79680(Part* part);

// Passes the part on when there is one.
void FUN_140e14c90(Owner* owner)
{
    if (owner->part)
        FUN_140e79680(owner->part);
}
}   // namespace f4m_140e14c90

// @f4 0x140e14cb0
namespace f4m_140e14cb0 {
// MagicTarget subobject of Actor  // src: PDB 1.10.155
struct MagicTarget
{
    char placeholder;
};

// Actor  // src: PDB 1.10.155
struct ActorForMagicTarget
{
    char pad[0x110];
    MagicTarget magicTarget;
};

// Actor::GetMagicTarget  // src: PDB 1.10.155
MagicTarget* FUN_140e14cb0(ActorForMagicTarget* thisActor)
{
    if (thisActor != nullptr)
        return &thisActor->magicTarget;
    return nullptr;
}
}   // namespace f4m_140e14cb0

// @f4 0x140e14cd0
namespace f4m_140e14cd0 {
extern "C" int32_t FUN_140db8920(void* self);

extern "C" bool FUN_140e14cd0(void* self)
{
    uintptr_t base = reinterpret_cast<uintptr_t>(self) - 0x110;
    void* obj = reinterpret_cast<void*>(base);
    if (FUN_140db8920(obj) != 0) {
        if (FUN_140db8920(obj) != 1) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140e14cd0

// @f4 0x140e14d10
namespace f4m_140e14d10 {
struct Target_140e14d10;
void* FUN_140e73950(Target_140e14d10* t);

struct Actor_140e14d10 {
    char pad[0x1f0];
    Target_140e14d10* target;
};

void* FUN_140e14d10(Actor_140e14d10* self)
{
    Target_140e14d10* t = self->target;
    if (t)
        return FUN_140e73950(t);
    return 0;
}
}   // namespace f4m_140e14d10

// @f4 0x140e14d30
namespace f4m_140e14d30 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class ActionInput
{
public:
    virtual ~ActionInput();
};

class BGSAction;

struct ActionPriority
{
    float value;
};

struct ActionDefaults
{
    BGSAction* GetDefaultAction() const { return *reinterpret_cast<BGSAction* const*>(reinterpret_cast<const uint8_t*>(this) + 0x2B0); }
};

// Stack image of a TESActionData (ActionInput, then the BGSActionData strings, then TESActionData fields).
struct ActionDataImage
{
    const void* const* vtable;
    void* source;
    void* target;
    BGSAction* action;
    uint32_t type;
    uint32_t priority;
    const char* animEvent;
    const char* targetEvent;
    uint32_t unk38;
    uint32_t unk3C;
    void* unk40;
    void* unk48;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5C;
};

extern const void* const DAT_142c4a2a8[];
extern const void* const DAT_142c4a270[];
extern void* DAT_145aa4710;

void FUN_140e78160(void* controller, bool enable);
ActionDefaults* FUN_14006b2a0();
void FUN_14016a990(ActionDataImage* self, uint32_t type, void* source, BGSAction* action, void* target, ActionPriority priority);
void FUN_141b41ca0(const char** str);
bool FUN_140e20fb0(void* processor, ActionDataImage* action);

class ActionOwner
{
public:
    void* GetController() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(this) + 0x300); }

    void FUN_140e14d30();
    void FUN_140e14e30();
};

// Queues the default action for this actor; falls back when it cannot be processed.
void ActionOwner::FUN_140e14d30()
{
    void* controller = GetController();
    if (controller)
    {
        FUN_140e78160(controller, true);
        ActionDataImage data;
        BGSAction* action = FUN_14006b2a0()->GetDefaultAction();
        ActionPriority priority = { 0.0f };
        FUN_14016a990(&data, 2, this, action, 0, priority);
        FUN_141b41ca0(&data.animEvent);
        FUN_141b41ca0(&data.targetEvent);
        data.vtable = DAT_142c4a2a8;
        data.unk40 = 0;
        data.unk48 = 0;
        data.unk38 = 0;
        data.unk50 = 0;
        data.unk58 = 0;
        if (!FUN_140e20fb0(DAT_145aa4710, &data))
            FUN_140e14e30();
        data.vtable = DAT_142c4a270;
        reinterpret_cast<BSFixedString*>(&data.targetEvent)->~BSFixedString();
        reinterpret_cast<BSFixedString*>(&data.animEvent)->~BSFixedString();
        reinterpret_cast<ActionInput*>(&data)->ActionInput::~ActionInput();
    }
}
}   // namespace f4m_140e14d30

// @f4 0x140e14e30
namespace f4m_140e14e30 {
struct RefPart {
    void** vtable;
    uint32_t refCount;
};

struct Entry {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    RefPart part;
};

struct Lookup;
struct Source;

struct Owner {
    void* field000;
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0a0;
    void* field0a8;
    void* field0b0;
    void* field0b8;
    void* field0c0;
    void* field0c8;
    void* field0d0;
    void* field0d8;
    void* field0e0;
    void* field0e8;
    void* field0f0;
    void* field0f8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1a0;
    void* field1a8;
    void* field1b0;
    void* field1b8;
    void* field1c0;
    void* field1c8;
    void* field1d0;
    void* field1d8;
    void* field1e0;
    void* field1e8;
    void* field1f0;
    void* field1f8;
    void* field200;
    void* field208;
    void* field210;
    void* field218;
    void* field220;
    void* field228;
    void* field230;
    void* field238;
    void* field240;
    void* field248;
    void* field250;
    void* field258;
    void* field260;
    void* field268;
    void* field270;
    void* field278;
    void* field280;
    void* field288;
    void* field290;
    void* field298;
    void* field2a0;
    void* field2a8;
    void* field2b0;
    void* field2b8;
    void* field2c0;
    void* field2c8;
    void* field2d0;
    void* field2d8;
    void* field2e0;
    void* field2e8;
    void* field2f0;
    void* field2f8;
    Source* source;
};

Lookup* FUN_140e77d60(Source* source, uint32_t* scratch);
void FUN_140023870(Lookup* lookup, Entry** result);
void FUN_140e14eb0(Owner* owner, Entry* entry, uint32_t mode);

void FUN_140e14e30(Owner* self)
{
    uint32_t scratch;
    Lookup* lookup = FUN_140e77d60(self->source, &scratch);
    Entry* entry = 0;
    FUN_140023870(lookup, &entry);
    Entry* current = entry;
    if (current) {
        FUN_140e14eb0(self, current, 0);
        RefPart* part = &current->part;
        if (((uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1 & 0x3ff) == 0)
            ((void (*)(RefPart*))part->vtable[1])(part);
    }
}
}   // namespace f4m_140e14e30

// @f4 0x140e14eb0
namespace f4m_140e14eb0 {
class ActiveEffect;
class Actor;
class TESPackage;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    enum { kSpell = 0x19 };

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class SpellItem : public TESForm {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetRefCount() const { return refCount & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    explicit BSUntypedPointerHandle(uint32_t rawValue) : value(rawValue) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    explicit BSPointerHandle(uint32_t rawValue) : handle(rawValue) {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

typedef BSPointerHandle<Actor> ActorHandle;
extern const uint32_t DAT_1438cce04;
extern Actor* DAT_1459d6fd0;

class AIProcess {
public:
    void SetCommandingActor(ActorHandle commander, Actor* commanded, ActiveEffect* commandEffect);
    const TESPackage* FUN_140e2a710() const;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    char precedingObjects[0xb8];
    TESForm* commandedActorSpell;
};

class Actor : public TESObjectREFR {
public:
    void InitCommandedActor(Actor* commander, ActiveEffect* commandEffect);
    bool AddSpell(SpellItem* spell);
    void InitiateSummonCreatureDefendPackage(Actor* commander);

private:
    enum { kMiddleHigh = 1 };
    int FUN_140db8920() const;
    ActorHandle GetCommandingHandle()
    {
        if (GetRefCount() == 0)
            return ActorHandle(DAT_1438cce04);
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    bool IsInCombat() const
    {
        typedef bool (*IsInCombatFn)(const Actor*);
        return (*reinterpret_cast<const IsInCombatFn* const*>(this))[0x7f0 / sizeof(void*)](this);
    }

    char beforeProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140e14eb0
void Actor::InitCommandedActor(Actor* commander, ActiveEffect* commandEffect)
{
    if (!currentProcess || !commander || FUN_140db8920() > kMiddleHigh)
        return;

    currentProcess->SetCommandingActor(commander->GetCommandingHandle(), this, commandEffect);

    TESForm* spell = BGSDefaultObjectManager::QInstance().commandedActorSpell;
    if (spell && spell->cFormType == TESForm::kSpell)
        AddSpell(static_cast<SpellItem*>(spell));

    if (commander == DAT_1459d6fd0 || !commander->currentProcess ||
        !commander->currentProcess->FUN_140e2a710() || commander->IsInCombat())
        InitiateSummonCreatureDefendPackage(commander);
}
}   // namespace f4m_140e14eb0
