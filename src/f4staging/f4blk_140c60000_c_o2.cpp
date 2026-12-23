// src/f4staging/f4blk_140c60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140c6c020
namespace f4m_140c6c020 {
class EffectSetting;

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
};

template <class T>
struct BSTSmartPointer
{
    T* pObject;
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect> > DataA;
    unsigned char ucIterating;
};

class MagicTarget
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    float GetEffectMagnitude(const EffectSetting* apSetting);
};

// src: PC_PDB_2019 0x140c6c020
float MagicTarget::GetEffectMagnitude(const EffectSetting* apSetting)
{
    float fMagnitude = 0.0f;
    ActiveEffectList* list = GetActiveEffectList();
    if (list)
    {
        ++list->ucIterating;
        BSTSmartPointer<ActiveEffect>* it = list->DataA.begin();
        BSTSmartPointer<ActiveEffect>* last = list->DataA.end();
        for (; it != last; ++it)
        {
            if (it->get() && it->get()->QEffectSetting() == apSetting)
            {
                fMagnitude = it->get()->GetMagnitude();
                break;
            }
        }
        --list->ucIterating;
    }
    return fMagnitude;
}
}   // namespace f4m_140c6c020

// @f4 0x140c6c0c0
namespace f4m_140c6c0c0 {
// addr: 0x140c6c0c0
// src: reasoned; PC_PDB_2019 0x140c6c0c0 (MagicTarget GetUsageMonitorEffectMagnitude, param apSpell)

class MagicItem_140c6c0c0;

void* FUN_140079000(void* apSpell);

class ActiveEffect_140c6c0c0 {
public:
    float FUN_140c4eb90() const;
    uint8_t pad00[0x50];
    void* pSource;
};

template <class T>
class EffectArray_140c6c0c0 {
public:
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

class ActiveEffectList_140c6c0c0 {
public:
    EffectArray_140c6c0c0<ActiveEffect_140c6c0c0*> effects;
    uint8_t cIterating;
};

class MagicTarget_140c6c0c0 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual ActiveEffectList_140c6c0c0* GetActiveEffectList();
    bool FUN_140c6b9b0(MagicItem_140c6c0c0* apSpell);
    float FUN_140c6c0c0(MagicItem_140c6c0c0* apSpell);
};

float MagicTarget_140c6c0c0::FUN_140c6c0c0(MagicItem_140c6c0c0* apSpell)
{
    float fMagnitude = 0.0f;
    if (apSpell) {
        void* pIdentity = FUN_140079000(apSpell);
        if (pIdentity && FUN_140c6b9b0(apSpell)) {
            ActiveEffectList_140c6c0c0* pList = GetActiveEffectList();
            if (pList) {
                ++pList->cIterating;
                ActiveEffect_140c6c0c0** pIt = pList->effects.uiSize == 0 ? 0 : pList->effects.pData;
                ActiveEffect_140c6c0c0** pEnd = pList->effects.uiSize == 0 ? 0 : pList->effects.pData + pList->effects.uiSize;
                for (; pIt != pEnd; ++pIt) {
                    ActiveEffect_140c6c0c0* pEffect = *pIt;
                    if (pEffect && pEffect->pSource == pIdentity) {
                        fMagnitude += pEffect->FUN_140c4eb90();
                    }
                }
                --pList->cIterating;
            }
        }
    }
    return fMagnitude;
}
}   // namespace f4m_140c6c0c0

// @f4 0x140c6c1a0
namespace f4m_140c6c1a0 {
// addr: 0x140c6c1a0
// src: public name MagicTarget::HandleAddActiveEffect, PC_PDB_2019 0x140c6c1a0

struct MagicTarget_140c6c1a0;

struct ActiveEffect_140c6c1a0 {
    virtual void V00();
    virtual void V01();
    virtual void SetTarget(MagicTarget_140c6c1a0* apTarget);
};

struct ActiveEffectList_140c6c1a0 {
    ActiveEffect_140c6c1a0** pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

struct ActiveEffectPtr_140c6c1a0 {
    ActiveEffect_140c6c1a0* p;
};

struct MagicTarget_140c6c1a0 {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual ActiveEffectList_140c6c1a0* GetActiveEffectList();
    virtual void V08();
    virtual void OnEffectAdded(ActiveEffect_140c6c1a0* apEffect);
};

// ActiveEffectList::Insert
extern void FUN_140c6ac60(ActiveEffectList_140c6c1a0* apList, ActiveEffect_140c6c1a0& arEffect);

void FUN_140c6c1a0(MagicTarget_140c6c1a0* self, ActiveEffectPtr_140c6c1a0& arspEffect) {
    if (arspEffect.p) {
        arspEffect.p->SetTarget(self);
        ActiveEffectList_140c6c1a0* pList = self->GetActiveEffectList();
        if (pList) {
            ActiveEffect_140c6c1a0* pEffect = arspEffect.p;
            unsigned int uiIndex = 0xFFFFFFFF;
            for (unsigned int i = 0; i < pList->uiSize && uiIndex == 0xFFFFFFFF; ++i) {
                if (pList->pData[i] == pEffect) {
                    uiIndex = i;
                }
            }
            if (!(uiIndex < pList->uiSize)) {
                FUN_140c6ac60(pList, *pEffect);
            }
        }
        self->OnEffectAdded(arspEffect.p);
    }
}
}   // namespace f4m_140c6c1a0

// @f4 0x140c6c230
namespace f4m_140c6c230 {
struct ActiveEffectList;
class MagicTarget;

// Active effect: virtual slots through OnRemove (slot 3).  src: PDB 1.10.155
class ActiveEffect
{
public:
    virtual ~ActiveEffect() = 0;
    virtual void AdjustForPerks(void* apTarget, MagicTarget* apMagicTarget) = 0;
    virtual void OnAdd(MagicTarget* apTarget) = 0;
    virtual void OnRemove() = 0;
};

// Magic target interface; virtual slots through EffectRemoved (slot 10).  src: PDB 1.10.155
class MagicTarget
{
public:
    struct AddTargetData;

    virtual ~MagicTarget() = 0;
    virtual bool AddTarget(AddTargetData* apData) = 0;
    virtual void* GetTargetStatsObject() = 0;
    virtual bool MagicTargetIsActor() = 0;
    virtual bool IsInvulnerable() = 0;
    virtual void InvalidateCommandedActorEffect(ActiveEffect* apEffect) = 0;
    virtual bool CanAddActiveEffect() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
    virtual float CheckResistance(const void* apSpell, void* apEffect, void* apSource) = 0;
    virtual void EffectAdded(ActiveEffect* apEffect) = 0;
    virtual void EffectRemoved(ActiveEffect* apEffect) = 0;
};

// Intrusive smart pointer holding the raw effect pointer.  src: PDB 1.10.155
struct ActiveEffectSmartPointer
{
    ActiveEffect* pPtr;
};

// ActiveEffectList::Remove
void FUN_140c6ad80(ActiveEffectList* apList, ActiveEffect* apEffect);

// MagicTarget::HandleRemoveActiveEffect  src: PDB 1.10.155
void FUN_140c6c230(MagicTarget* apTarget, const ActiveEffectSmartPointer* arspEffect)
{
    ActiveEffect* pEffect = arspEffect->pPtr;
    if (pEffect != nullptr)
    {
        ActiveEffectList* pEffectList = apTarget->GetActiveEffectList();
        if (pEffectList != nullptr)
        {
            apTarget->EffectRemoved(pEffect);
            pEffect->OnRemove();
            FUN_140c6ad80(pEffectList, pEffect);
        }
    }
}
}   // namespace f4m_140c6c230

// @f4 0x140c6c290
namespace f4m_140c6c290 {
extern "C" void FUN_140c6ac60(void* self, void* arg);
extern "C" void FUN_140c6ad80(void* self, void* arg);

struct Cls_140c6c290 {
    void* vtable;
};

struct Cls_140c6c290_b {
    void* vtable;
};

struct Cls_140c6c290_c {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x24];
    uint32_t unk84;
};

extern "C" void FUN_140c6c290(Cls_140c6c290* self, Cls_140c6c290_b** a2, Cls_140c6c290_b* a3)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = reinterpret_cast<void*(*)(Cls_140c6c290*)>(vtbl[7])(self);
    void** vtbl2 = *reinterpret_cast<void***>(a3);
    void* rax = reinterpret_cast<void*(*)(Cls_140c6c290_b*)>(vtbl2[7])(a3);
    Cls_140c6c290_c* rbx = *reinterpret_cast<Cls_140c6c290_c**>(a2);
    if (rsi != nullptr && rax != nullptr && rbx != nullptr) {
        rbx->unk84 &= 0xbfffffffU;
        FUN_140c6ac60(rax, rbx);
        FUN_140c6ad80(rsi, rbx);
        rbx->unk58 = a3;
    }
}
}   // namespace f4m_140c6c290

// @f4 0x140c6c310
namespace f4m_140c6c310 {
// The destructor of MagicTarget::IPostCreationModification: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace MagicTarget {
// src: RTTI
class IPostCreationModification {
public:
    virtual ~IPostCreationModification();
};
}

MagicTarget::IPostCreationModification::~IPostCreationModification()
{
}
}   // namespace f4m_140c6c310

// @f4 0x140c6c330
namespace f4m_140c6c330 {
// src: PC_PDB_2019 0x140c6c330
class Actor;
class TESForm;
class MagicItem;
class MagicTarget;

class TESObjectREFR {
public:
    char pad[0xe0];
    TESForm* baseForm;                 // +0xe0
    char const* GetBaseFullName() const;  // ?GetBaseFullName@TESObjectREFR@@QEBAPEBDXZ
};

class Actor : public TESObjectREFR {
};

class TESFullName {
public:
    static unsigned int GetFullNameLength(TESForm* form);  // ?GetFullNameLength@TESFullName@@SAIPEAVTESForm@@@Z
};

namespace SendHUDMessage {
    void ShowHUDMessage(char const* a1, char const* a2, bool a3, bool a4);  // ?ShowHUDMessage@SendHUDMessage@@YAXPEBD0_N1@Z
}
using SendHUDMessage::ShowHUDMessage;

int FormatTextBuffer(char* buffer, unsigned __int64 size, char const* format, ...);  // ?FormatTextBuffer@@YAHPEAD_KPEBDZZ

extern "C" {
    extern Actor* DAT_1459d6fd0;
    extern char const* DAT_143732128;
}

class SpellExt {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual int Check();
    virtual char const* GetName();
};

class MagicItem {
public:
    virtual void unused000();
    virtual void unused001();
    virtual void unused002();
    virtual void unused003();
    virtual void unused004();
    virtual void unused005();
    virtual void unused006();
    virtual void unused007();
    virtual void unused008();
    virtual void unused009();
    virtual void unused010();
    virtual void unused011();
    virtual void unused012();
    virtual void unused013();
    virtual void unused014();
    virtual void unused015();
    virtual void unused016();
    virtual void unused017();
    virtual void unused018();
    virtual void unused019();
    virtual void unused020();
    virtual void unused021();
    virtual void unused022();
    virtual void unused023();
    virtual void unused024();
    virtual void unused025();
    virtual void unused026();
    virtual void unused027();
    virtual void unused028();
    virtual void unused029();
    virtual void unused030();
    virtual void unused031();
    virtual void unused032();
    virtual void unused033();
    virtual void unused034();
    virtual void unused035();
    virtual void unused036();
    virtual void unused037();
    virtual void unused038();
    virtual void unused039();
    virtual void unused040();
    virtual void unused041();
    virtual void unused042();
    virtual void unused043();
    virtual void unused044();
    virtual void unused045();
    virtual void unused046();
    virtual void unused047();
    virtual void unused048();
    virtual void unused049();
    virtual void unused050();
    virtual void unused051();
    virtual void unused052();
    virtual void unused053();
    virtual void unused054();
    virtual void unused055();
    virtual void unused056();
    virtual void unused057();
    virtual void unused058();
    virtual void unused059();
    virtual void unused060();
    virtual void unused061();
    virtual void unused062();
    virtual void unused063();
    virtual void unused064();
    virtual void unused065();
    virtual void unused066();
    virtual void unused067();
    virtual void unused068();
    virtual void unused069();
    virtual void unused070();
    virtual void unused071();
    virtual void unused072();
    virtual void unused073();
    virtual void unused074();
    virtual void unused075();
    virtual void unused076();
    virtual void unused077();
    virtual void unused078();
    virtual void unused079();
    virtual void unused080();
    virtual void unused081();
    virtual void unused082();
    virtual void unused083();
    virtual void unused084();
    virtual void unused085();
    virtual void unused086();
    virtual void unused087();
    virtual void unused088();
    virtual void unused089();
    virtual void unused090();
    virtual void unused091();
    virtual void unused092();
    virtual void unused093();
    virtual void unused094();
    virtual void unused095();
    virtual void unused096();
    virtual void unused097();
    virtual void unused098();
    virtual void unused099();
    virtual void unused100();
    virtual void unused101();
    virtual void unused102();
    virtual int NeedCheck();
    virtual void unused104();
    virtual void unused105();
    virtual void unused106();
    virtual int GetStatus();
    char pad[0x60];                    // +8 .. +0x67
    SpellExt ext;                      // +0x68
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();         // ?GetTargetAsActor@MagicTarget@@QEAAPEAVActor@@XZ

    class ResultsCollector {
    public:
        MagicTarget* pTarget;          // +0
        Actor* pCaster;                // +8
        MagicItem* pSpell;             // +0x10
        unsigned short usImmunities;   // +0x18
        unsigned short usNonTrivials;  // +0x1a

        void ReportResults();
    };
};

void MagicTarget::ResultsCollector::ReportResults()
{
    if (!pCaster) return;
    if (!pTarget) return;
    if (!pSpell) return;
    if (pCaster != DAT_1459d6fd0) return;

    if (!pSpell->ext.Check()) return;
    if (pSpell->NeedCheck() == 0) {
        if (pSpell->GetStatus() == 1) return;
    }

    if (usImmunities == 0) return;
    if (usImmunities != usNonTrivials) return;

    Actor* actor = pTarget->GetTargetAsActor();
    if (!actor) return;
    if (TESFullName::GetFullNameLength(actor->baseForm) == 0) return;

    char msg[0x400];
    msg[0] = 0;
    MagicItem* spell = pSpell;
    SpellExt* ext = &spell->ext;
    char const* format = DAT_143732128;
    char const* spellName = ext->GetName();
    char const* name = actor->GetBaseFullName();
    FormatTextBuffer(msg, 0x400, format, name, spellName);
    if (msg[0] == 0) return;
    ShowHUDMessage(msg, 0, true, true);
}
}   // namespace f4m_140c6c330

// @f4 0x140c6c470
namespace f4m_140c6c470 {
// src: PDB 1.10.155

class ActorValueInfo;
class TESObjectREFR;
class EffectItem;
class EffectSetting;

class EffectSetting
{
public:
    bool CheckConditions(TESObjectREFR* caster, TESObjectREFR* target);
    const ActorValueInfo* GetResistanceVariable() const;

    unsigned char unk_000[0x1A8];
    void* unk_1A8;
};

class TESObjectREFR
{
public:
    unsigned char unk_000[0x43C];
    unsigned int flags;
};

class EffectItem
{
public:
    virtual void unk_00();
    virtual void unk_08();
    virtual TESObjectREFR* GetCaster();
    virtual void unk_18();
    virtual bool IsHostile();
};

class Effect : public EffectItem
{
public:
    unsigned int GetHostileFlag() const;

    unsigned char unk_008[0x8];
    EffectSetting* effectSetting;
};

namespace ActiveEffectFactory
{
struct CheckTargetArgs
{
    EffectItem* item;
    TESObjectREFR* target;
    unsigned char unk_010[0x18];
    unsigned char unk_028;
};

bool CheckTargetOverride(EffectItem* item, CheckTargetArgs& args);
}  // namespace ActiveEffectFactory

float GetAdjustedNonnegativeAmount(const void* effect, void* target);

extern TESObjectREFR* DAT_1459d6fd0;  // PlayerCharacter::Singleton

struct AddTargetCounter
{
    unsigned char unk_000[0x18];
    unsigned short unk_018;
    unsigned short unk_01A;
};

class MagicTarget
{
public:
    struct AddTargetData
    {
        unsigned char unk_000[0x10];
        Effect* effect;
        unsigned char unk_018[0x10];
        AddTargetCounter* counter;

        bool CheckAddEffect(ActiveEffectFactory::CheckTargetArgs& args, float magnitude);
    };
};

bool MagicTarget::AddTargetData::CheckAddEffect(ActiveEffectFactory::CheckTargetArgs& args, float magnitude)
{
    TESObjectREFR* caster = args.item->GetCaster();
    bool magnitudePositive = magnitude > 0.0f;

    if (args.target)
    {
        if (args.unk_028)
            args.target->flags |= 0x40000000;
        else
            args.target->flags &= 0xBFFFFFFF;
    }

    bool conditionsMet = !this->effect->effectSetting->unk_1A8
        || this->effect->effectSetting->CheckConditions(caster, args.target);

    if (args.target)
        args.target->flags &= 0xBFFFFFFF;

    if (this->counter)
    {
        if (GetAdjustedNonnegativeAmount(this->effect, args.target) > 0.0f)
        {
            if (!conditionsMet && caster != DAT_1459d6fd0)
            {
                ++this->counter->unk_018;
            }
            else if (!magnitudePositive)
            {
                Effect* effect = this->effect;
                EffectSetting* setting = effect->effectSetting;

                if (setting->GetResistanceVariable())
                    ++this->counter->unk_018;
            }

            ++this->counter->unk_01A;
        }
    }

    if (magnitudePositive)
    {
        if (!args.item->IsHostile() || !(unsigned char)this->effect->GetHostileFlag())
        {
            if (conditionsMet && ActiveEffectFactory::CheckTargetOverride(this->effect, args))
                return true;
        }
    }

    return false;
}
}   // namespace f4m_140c6c470

// @f4 0x140c6c5e0
namespace f4m_140c6c5e0 {
extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
  BSPointerHandle() {}
  BSPointerHandle(const H &aHandle) : H(aHandle) {}
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
};
class ActorValueInfo;
class MagicItem;
class EffectItem;
class Actor : public TESObjectREFR {
public:
  virtual void UnkA001();
  virtual void UnkA002();
  virtual void UnkA003();
  virtual void UnkA004();
  virtual void UnkA005();
  virtual void UnkA006();
  virtual void UnkA007();
  virtual void UnkA008();
  virtual void UnkA009();
  virtual void UnkA00a();
  virtual void UnkA00b();
  virtual void UnkA00c();
  virtual void UnkA00d();
  virtual void UnkA00e();
  virtual void UnkA00f();
  virtual void UnkA010();
  virtual void UnkA011();
  virtual void UnkA012();
  virtual void UnkA013();
  virtual void UnkA014();
  virtual void UnkA015();
  virtual void UnkA016();
  virtual void UnkA017();
  virtual void UnkA018();
  virtual void UnkA019();
  virtual void UnkA01a();
  virtual void UnkA01b();
  virtual void UnkA01c();
  virtual void UnkA01d();
  virtual void UnkA01e();
  virtual void UnkA01f();
  virtual void UnkA020();
  virtual void UnkA021();
  virtual void UnkA022();
  virtual void UnkA023();
  virtual void UnkA024();
  virtual void UnkA025();
  virtual void UnkA026();
  virtual void UnkA027();
  virtual void UnkA028();
  virtual void UnkA029();
  virtual void UnkA02a();
  virtual void UnkA02b();
  virtual void UnkA02c();
  virtual void UnkA02d();
  virtual void UnkA02e();
  virtual void UnkA02f();
  virtual void UnkA030();
  virtual void UnkA031();
  virtual void UnkA032();
  virtual void UnkA033();
  virtual void UnkA034();
  virtual void UnkA035();
  virtual void UnkA036();
  virtual void UnkA037();
  virtual void UnkA038();
  virtual void UnkA039();
  virtual void UnkA03a();
  virtual void UnkA03b();
  virtual void UnkA03c();
  virtual void UnkA03d();
  virtual void UnkA03e();
  virtual void UnkA03f();
  virtual void UnkA040();
  virtual void UnkA041();
  virtual void UnkA042();
  virtual void UnkA043();
  virtual void UnkA044();
  virtual void UnkA045();
  virtual void UnkA046();
  virtual void UnkA047();
  virtual void UnkA048();
  virtual void UnkA049();
  virtual void UnkA04a();
  virtual void UnkA04b();
  virtual void UnkA04c();
  virtual void UnkA04d();
  virtual void UnkA04e();
  virtual void UnkA04f();
  virtual void UnkA050();
  virtual void UnkA051();
  virtual void UnkA052();
  virtual void UnkA053();
  virtual void UnkA054();
  virtual void UnkA055();
  virtual void UnkA056();
  virtual void UnkA057();
  virtual void UnkA058();
  virtual void UnkA059();
  virtual void UnkA05a();
  virtual void UnkA05b();
  virtual void UnkA05c();
  virtual void UnkA05d();
  virtual void UnkA05e();
  virtual void UnkA05f();
  virtual void UnkA060();
  virtual void UnkA061();
  virtual void UnkA062();
  virtual void UnkA063();
  virtual void UnkA064();
  virtual void UnkA065();
  virtual void UnkA066();
  virtual void UnkA067();
  virtual void UnkA068();
  virtual void UnkA069();
  virtual void UnkA06a();
  virtual void UnkA06b();
  virtual void UnkA06c();
  virtual void UnkA06d();
  virtual void UnkA06e();
  virtual void UnkA06f();
  virtual void UnkA070();
  virtual void UnkA071();
  virtual void UnkA072();
  virtual void UnkA073();
  virtual void UnkA074();
  virtual void UnkA075();
  virtual void UnkA076();
  virtual void UnkA077();
  virtual void UnkA078();
  virtual void UnkA079();
  virtual void UnkA07a();
  virtual void UnkA07b();
  virtual void UnkA07c();
  virtual void UnkA07d();
  virtual void UnkA07e();
  virtual void UnkA07f();
  virtual void UnkA080();
  virtual void UnkA081();
  virtual void UnkA082();
  virtual void UnkA083();
  virtual void UnkA084();
  virtual void UnkA085();
  virtual void UnkA086();
  virtual void UnkA087();
  virtual void UnkA088();
  virtual void UnkA089();
  virtual void UnkA08a();
  virtual void UnkA08b();
  virtual void UnkA08c();
  virtual void UnkA08d();
  virtual void UnkA08e();
  virtual void UnkA08f();
  virtual void UnkA090();
  virtual void UnkA091();
  virtual void UnkA092();
  virtual void UnkA093();
  virtual void UnkA094();
  virtual void UnkA095();
  virtual void UnkA096();
  virtual void UnkA097();
  virtual void UnkA098();
  virtual void UnkA099();
  virtual void UnkA09a();
  virtual void UnkA09b();
  virtual void UnkA09c();
  virtual void UnkA09d();
  virtual void UnkA09e();
  virtual void UnkA09f();
  virtual void UnkA0a0();
  virtual void UnkA0a1();
  virtual void UnkA0a2();
  virtual void UnkA0a3();
  virtual void UnkA0a4();
  virtual void UnkA0a5();
  virtual void UnkA0a6();
  virtual void UnkA0a7();
  virtual void UnkA0a8();
  virtual void UnkA0a9();
  virtual void UnkA0aa();
  virtual void UnkA0ab();
  virtual void UnkA0ac();
  virtual void UnkA0ad();
  virtual void UnkA0ae();
  virtual void UnkA0af();
  virtual void UnkA0b0();
  virtual void UnkA0b1();
  virtual void UnkA0b2();
  virtual void UnkA0b3();
  virtual void UnkA0b4();
  virtual void UnkA0b5();
  virtual void UnkA0b6();
  virtual void UnkA0b7();
  virtual void UnkA0b8();
  virtual void UnkA0b9();
  virtual void UnkA0ba();
  virtual void UnkA0bb();
  virtual void UnkA0bc();
  virtual void UnkA0bd();
  virtual void UnkA0be();
  virtual void UnkA0bf();
  virtual void UnkA0c0();
  virtual void UnkA0c1();
  virtual void UnkA0c2();
  virtual void UnkA0c3();
  virtual void UnkA0c4();
  virtual void UnkA0c5();
  virtual void UnkA0c6();
  virtual void UnkA0c7();
  virtual void UnkA0c8();
  virtual void UnkA0c9();
  virtual void UnkA0ca();
  virtual void UnkA0cb();
  virtual void UnkA0cc();
  virtual void UnkA0cd();
  virtual void UnkA0ce();
  virtual void UnkA0cf();
  virtual void UnkA0d0();
  virtual void UnkA0d1();
  virtual void UnkA0d2();
  virtual void UnkA0d3();
  virtual void UnkA0d4();
  virtual void UnkA0d5();
  virtual void UnkA0d6();
  virtual void UnkA0d7();
  virtual void UnkA0d8();
  virtual void UnkA0d9();
  virtual void UnkA0da();
  virtual void UnkA0db();
  virtual void UnkA0dc();
  virtual void UnkA0dd();
  virtual void UnkA0de();
  virtual void UnkA0df();
  virtual void UnkA0e0();
  virtual void UnkA0e1();
  virtual void UnkA0e2();
  virtual void UnkA0e3();
  virtual void UnkA0e4();
  virtual void UnkA0e5();
  virtual void UnkA0e6();
  virtual void UnkA0e7();
  virtual void UnkA0e8();
  virtual void UnkA0e9();
  virtual void UnkA0ea();
  virtual void UnkA0eb();
  virtual void UnkA0ec();
  virtual void UnkA0ed();
  virtual void UnkA0ee();
  virtual void UnkA0ef();
  virtual void UnkA0f0();
  virtual void UnkA0f1();
  virtual void UnkA0f2();
  virtual void UnkA0f3();
  virtual void UnkA0f4();
  virtual void UnkA0f5();
  virtual void UnkA0f6();
  virtual void UnkA0f7();
  virtual void UnkA0f8();
  virtual void UnkA0f9();
  virtual void UnkA0fa();
  virtual void UnkA0fb();
  virtual void UnkA0fc();
  virtual void UnkA0fd();
  virtual void UnkA0fe();
  virtual void UnkA0ff();
  virtual void UnkA100();
  virtual void UnkA101();
  virtual void UnkA102();
  virtual void UnkA103();
  virtual void UnkA104();
  virtual void UnkA105();
  virtual void UnkA106();
  virtual void UnkA107();
  virtual void UseSkill(ActorValueInfo *apSkill, float afAmount, TESForm *apSource);
};
namespace MagicSystem {
enum CastingType { kConstantEffect, kFireAndForget, kConcentration };
enum Delivery { kSelf };
}
class EffectSetting : public TESForm {
public:
  char settingData[0xf4 - sizeof(TESForm)];
  MagicSystem::Delivery eDelivery;
};
class EffectItem {
public:
  char itemData[0x10];
  EffectSetting *pEffectSetting;
};
class MagicItem : public TESForm {
public:
  struct SkillUsageData {
    EffectItem *pEffect;
    ActorValueInfo *pSkill;
    float fMagnitude;
    bool bCustom;
  };
  virtual void Unk001();
  virtual void Unk002();
  virtual void Unk003();
  virtual void Unk004();
  virtual void Unk005();
  virtual void Unk006();
  virtual void Unk007();
  virtual void Unk008();
  virtual void Unk009();
  virtual void Unk00a();
  virtual void Unk00b();
  virtual void Unk00c();
  virtual void Unk00d();
  virtual void Unk00e();
  virtual void Unk00f();
  virtual void Unk010();
  virtual void Unk011();
  virtual void Unk012();
  virtual void Unk013();
  virtual void Unk014();
  virtual void Unk015();
  virtual void Unk016();
  virtual void Unk017();
  virtual void Unk018();
  virtual void Unk019();
  virtual void Unk01a();
  virtual void Unk01b();
  virtual void Unk01c();
  virtual void Unk01d();
  virtual void Unk01e();
  virtual void Unk01f();
  virtual void Unk020();
  virtual void Unk021();
  virtual void Unk022();
  virtual void Unk023();
  virtual void Unk024();
  virtual void Unk025();
  virtual void Unk026();
  virtual void Unk027();
  virtual void Unk028();
  virtual void Unk029();
  virtual void Unk02a();
  virtual void Unk02b();
  virtual void Unk02c();
  virtual void Unk02d();
  virtual void Unk02e();
  virtual void Unk02f();
  virtual void Unk030();
  virtual void Unk031();
  virtual void Unk032();
  virtual void Unk033();
  virtual void Unk034();
  virtual void Unk035();
  virtual void Unk036();
  virtual void Unk037();
  virtual void Unk038();
  virtual void Unk039();
  virtual void Unk03a();
  virtual void Unk03b();
  virtual void Unk03c();
  virtual void Unk03d();
  virtual void Unk03e();
  virtual void Unk03f();
  virtual void Unk040();
  virtual void Unk041();
  virtual void Unk042();
  virtual void Unk043();
  virtual void Unk044();
  virtual void Unk045();
  virtual void Unk046();
  virtual void Unk047();
  virtual void Unk048();
  virtual void Unk049();
  virtual void Unk04a();
  virtual void Unk04b();
  virtual void Unk04c();
  virtual void Unk04d();
  virtual void Unk04e();
  virtual void Unk04f();
  virtual void Unk050();
  virtual void Unk051();
  virtual void Unk052();
  virtual void Unk053();
  virtual void Unk054();
  virtual void Unk055();
  virtual void Unk056();
  virtual void Unk057();
  virtual void Unk058();
  virtual void Unk059();
  virtual void Unk05a();
  virtual void Unk05b();
  virtual void Unk05c();
  virtual void Unk05d();
  virtual void Unk05e();
  virtual void Unk05f();
  virtual void Unk060();
  virtual void Unk061();
  virtual void Unk062();
  virtual void Unk063();
  virtual void Unk064();
  virtual void Unk065();
  virtual void Unk066();
  virtual void Unk067();
  virtual void Unk068();
  virtual MagicSystem::CastingType GetCastingType() const;
  virtual void Unk06a();
  virtual void Unk06b();
  virtual void Unk06c();
  virtual void Unk06d();
  virtual void Unk06e();
  virtual bool IgnoreResistance() const;
  virtual void Unk070();
  virtual void Unk071();
  virtual bool GetNoAbsorb() const;
  virtual void Unk073();
  virtual bool GetSkillUsageData(SkillUsageData &arData) const;
};
namespace TESObjectREFR_Events {
void SendMagicEffectApply(const NiPointer<TESObjectREFR> &ahTarget,
                          const NiPointer<TESObjectREFR> &ahCaster,
                          unsigned int auiMagicEffectFormID) throw();
}

class MagicTarget {
public:
  struct AddTargetData {
    Actor *pCaster;
    MagicItem *pMagicItem;
    EffectItem *pEffect;
  };
  struct SpellDispelData;
  virtual ~MagicTarget();
  virtual bool AddTarget(AddTargetData &arData);
  virtual TESObjectREFR *GetTargetStatsObject();
  virtual bool MagicTargetIsActor();
  virtual bool IsInvulnerable() const;
  virtual void InvalidateCommandedActorEffect(void *apEffect);
  virtual bool CanAddActiveEffect() const = 0;
  virtual void *GetActiveEffectList() = 0;
  virtual float CheckResistance(MagicItem *, EffectItem *, void *) const;
  virtual void EffectAdded(void *);
  virtual void EffectRemoved(void *);
  virtual void EffectActiveStatusChanged(void *);
  virtual bool CheckAbsorb(Actor *apCaster, MagicItem *apSpell,
                           const EffectItem *apEffectItem);
  SpellDispelData *pPostUpdateDispelList;
  unsigned char ucFlags;

private:
  bool CheckAddEffect(const AddTargetData &arData) throw();
};

// src: PC_PDB_2019 0x140c6c5e0
bool MagicTarget::AddTarget(AddTargetData &arData) {
  EffectSetting *setting = arData.pEffect->pEffectSetting;
  if ((!setting || setting->eDelivery != MagicSystem::kSelf) &&
      !arData.pMagicItem->IgnoreResistance() &&
      !arData.pMagicItem->GetNoAbsorb() &&
      CheckAbsorb(arData.pCaster, arData.pMagicItem, arData.pEffect))
    return false;
  TESObjectREFR *target = GetTargetStatsObject();
  if (target) {
    EffectSetting *effectSetting = arData.pEffect->pEffectSetting;
    BSPointerHandleSmartPointer<TESObjectREFR> htarget(target->GetHandle());
    BSPointerHandleSmartPointer<TESObjectREFR> hcaster(
        arData.pCaster ? arData.pCaster->GetHandle()
                       : BSUntypedPointerHandle<21, 5>());
    TESObjectREFR_Events::SendMagicEffectApply(
        htarget, hcaster, effectSetting ? effectSetting->formID : 0);
  }
  bool result = CheckAddEffect(arData);
  if (result && arData.pCaster &&
      arData.pMagicItem->GetCastingType() == MagicSystem::kFireAndForget) {
    MagicItem::SkillUsageData skillData;
    skillData.pEffect = arData.pEffect;
    skillData.pSkill = 0;
    skillData.fMagnitude = 0.0f;
    skillData.bCustom = false;
    if (arData.pMagicItem->GetSkillUsageData(skillData) && !skillData.bCustom)
      arData.pCaster->UseSkill(skillData.pSkill, skillData.fMagnitude,
                               arData.pMagicItem);
  }
  return result;
}
}   // namespace f4m_140c6c5e0

// @f4 0x140c6cc60
namespace f4m_140c6cc60 {
class DispatchInterface140c6cc60_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_140c6cc60(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140c6cc60_c*>(arg1)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        return arg1 - 0x110;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140c6cc60

// @f4 0x140c6cc90
namespace f4m_140c6cc90 {
// One entry in a notification list. The class interface is only known up to the
// slot that this unit calls.
class Entry {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual void Slot7(float value, bool visible);
};

// The list that owns the entries, together with its reentrancy counter.
struct EntryList {
    Entry** data;
    uint32_t capacity;
    uint32_t unused0C;
    uint32_t size;
    uint32_t unused14;
    uint8_t updating;

    Entry** begin() { return size == 0 ? 0 : data; }
    Entry** end() { return size == 0 ? 0 : data + size; }
};

// The object that hands out the list through a virtual slot.
class ListProvider {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual EntryList* Slot7();
};

// Calls a virtual slot with 0.0f and true on every entry of the provider's list while marking the list as updating.
void FUN_140c6cc90(ListProvider* provider)
{
    EntryList* list = provider->Slot7();
    if (!list)
        return;

    ++list->updating;

    Entry** it = list->begin();
    Entry** last = list->end();
    for (; it != last; ++it)
    {
        Entry* entry = *it;
        if (entry)
            entry->Slot7(0.0f, true);
    }

    --list->updating;
}
}   // namespace f4m_140c6cc90

// @f4 0x140c6cff0
namespace f4m_140c6cff0 {
class MagicItem;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void SetElapsedTime(float afTime, bool abForce);

    char pad08[0x48 - 0x08];
    MagicItem* pSpell;
    char pad50[0x70 - 0x50];
    MagicItem* pDisplacementSpell;
};

template <class T>
struct EffectIter
{
    T* p;
    bool operator!=(T* o) const { return p != o; }
    void operator++() { ++p; }
    T& operator*() const { return *p; }
};

struct ActiveEffectList
{
    ActiveEffect** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    char cIterating;

    EffectIter<ActiveEffect*> begin() { EffectIter<ActiveEffect*> it; it.p = !uiSize ? 0 : pData; return it; }
    ActiveEffect** end() { return !uiSize ? 0 : pData + uiSize; }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual ActiveEffectList* GetActiveEffectList();

    void SetDisplacementSpell(MagicItem* apDisplacementSpell, MagicItem* apDisplacedSpell);
};

// src: PC_PDB_2019 0x140c6cff0
void MagicTarget::SetDisplacementSpell(MagicItem* apDisplacementSpell, MagicItem* apDisplacedSpell)
{
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->cIterating;
        EffectIter<ActiveEffect*> it = pList->begin();
        ActiveEffect** const e = pList->end();
        for (; it != e; ++it)
        {
            ActiveEffect* pEffect = *it;
            if (pEffect && pEffect->pSpell == apDisplacedSpell)
            {
                pEffect->pDisplacementSpell = apDisplacementSpell;
                pEffect->SetElapsedTime(0.0f, true);
            }
        }
        --pList->cIterating;
    }
}
}   // namespace f4m_140c6cff0
