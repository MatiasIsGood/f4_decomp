// src/f4staging/f4blk_140400000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140409cf0
namespace f4m_140409cf0 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    __forceinline static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer);
    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager<T>::Release(pObject);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        T* pNew = arPointer.pObject;
        if (pNew != pObject) {
            T* pOld = pObject;
            pObject = pNew;
            if (pNew) {
                RefManager<T>::Acquire(pNew);
            }
            if (pOld) {
                RefManager<T>::Release(pOld);
            }
        }
        return *this;
    }

    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESObjectLIGH;
class NiAVObject;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    void AttachBipedTorch(TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex);
};

namespace TESAudio
{
void LockAcousticSpace(bool abLock);
}

struct LOADED_REF_DATA
{
    char pad00[0x8];
    NiAVObject* data3D;  // 08
};

class TESObjectREFR;

extern __declspec(thread) NiAVObject* DAT_146a8c718;
extern __declspec(thread) TESObjectREFR* DAT_146a8c720;
extern TESObjectREFR* DAT_1459d6fd0;

class TESObjectREFR
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;  // A1
    virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const;           // A2

    NiAVObject* Get3D() const
    {
        if (this == DAT_146a8c720) {
            return DAT_146a8c718;
        }
        return loadedData ? loadedData->data3D : 0;
    }

    void AttachTorch(TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex);

    char pad08[0x1A - 0x08];
    uint8_t formType;  // 1A
    char pad1B[0xF0 - 0x1B];
    LOADED_REF_DATA* loadedData;  // F0
};

class Actor;

class AIProcess
{
public:
    void StartTorchSound(Actor* apActor);
};

class ActorState
{
public:
    bool IsSwimming() const { return DoGetMoveModeBits(0x400); }

protected:
    bool DoGetMoveModeBits(uint16_t auiBits) const;
};

class Actor : public TESObjectREFR
{
public:
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void Unk_AA();
    virtual void Unk_AB();
    virtual void Unk_AC();
    virtual void Unk_AD();
    virtual void Unk_AE();
    virtual void Unk_AF();
    virtual void Unk_B0();
    virtual void Unk_B1();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void Unk_B7();
    virtual void Unk_B8();
    virtual void Unk_B9();
    virtual void Unk_BA();
    virtual void Unk_BB();
    virtual void Unk_BC();
    virtual void Unk_BD();
    virtual void Unk_BE();
    virtual void Unk_BF();
    virtual void Unk_C0();
    virtual void Unk_C1();
    virtual void Unk_C2();
    virtual void Unk_C3();
    virtual void Unk_C4();
    virtual void Unk_C5();
    virtual void Unk_C6();
    virtual void Unk_C7();
    virtual void Unk_C8();
    virtual void Unk_C9();
    virtual void Unk_CA();
    virtual void Unk_CB();
    virtual void Unk_CC();
    virtual void Unk_CD();
    virtual void Unk_CE();
    virtual void Unk_CF();
    virtual void Unk_D0();
    virtual void Unk_D1();
    virtual void Unk_D2();
    virtual void Unk_D3();
    virtual void Unk_D4();
    virtual void Unk_D5();
    virtual void Unk_D6();
    virtual void Unk_D7();
    virtual void Unk_D8();
    virtual void Unk_D9();
    virtual void Unk_DA();
    virtual void Unk_DB();
    virtual void Unk_DC();
    virtual void Unk_DD();
    virtual void Unk_DE();
    virtual void Unk_DF();
    virtual void Unk_E0();
    virtual void Unk_E1();
    virtual void Unk_E2();
    virtual void Unk_E3();
    virtual void Unk_E4();
    virtual void Unk_E5();
    virtual void Unk_E6();
    virtual void Unk_E7();
    virtual void Unk_E8();
    virtual void Unk_E9();
    virtual void Unk_EA();
    virtual void Unk_EB();
    virtual void Unk_EC();
    virtual void Unk_ED();
    virtual void Unk_EE();
    virtual void Unk_EF();
    virtual void Unk_F0();
    virtual void Unk_F1();
    virtual void Unk_F2();
    virtual void Unk_F3();
    virtual void Unk_F4();
    virtual void Unk_F5();
    virtual void Unk_F6();
    virtual void Unk_F7();
    virtual void Unk_F8();
    virtual void Unk_F9();
    virtual void Unk_FA();
    virtual void Unk_FB();

    void InitLightingPropertyPtr(NiAVObject* apObject);

    char padF8[0x128 - 0xF8];
    ActorState actorState;  // 128
    char pad129[0x300 - 0x129];
    AIProcess* currentProcess;  // 300
};

// src: PC_PDB_2019 0x140409cf0
void TESObjectREFR::AttachTorch(TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex)
{
    if (!Get3D()) {
        return;
    }
    BSTSmartPointer<BipedAnim> spBiped;
    TESAudio::LockAcousticSpace(true);
    Actor* pActor = formType == 0x41 ? static_cast<Actor*>(this) : 0;
    if (!pActor || !pActor->actorState.IsSwimming()) {
        if (this == DAT_1459d6fd0) {
            spBiped = GetBiped(true);
            if (spBiped.get()) {
                spBiped->AttachBipedTorch(apTorch, aEquipIndex);
            }
            spBiped = GetBiped(false);
        } else {
            spBiped = GetCurrentBiped();
        }
        if (spBiped.get()) {
            spBiped->AttachBipedTorch(apTorch, aEquipIndex);
        }
        if (pActor) {
            pActor->currentProcess->StartTorchSound(pActor);
            pActor->InitLightingPropertyPtr(Get3D());
            pActor->Unk_FB();
        }
    }
    TESAudio::LockAcousticSpace(false);
}
}   // namespace f4m_140409cf0

// @f4 0x140409f20
namespace f4m_140409f20 {
class TESAmmo;
class NiAVObject;
class NiNode;
class Actor;
class TESObjectREFR;
class BGSEquipIndex {
  unsigned uiIndex;
};
namespace TESAudio {
void LockAcousticSpace(bool);
}
class BipedAnim {
  long refCount;

public:
  ~BipedAnim();
  void AttachBipedAmmo(TESAmmo *);
  void AddRef() { _InterlockedIncrement(&refCount); }
  void Release() {
    if (!_InterlockedDecrement(&refCount)) {
      this->~BipedAnim();
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static T *Acquire(T *p) {
    if (p)
      p->AddRef();
    return p;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    if (ptr)
      ptr->Release();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &other) {
    T *const &value = other.ptr;
    if (value != ptr) {
      T *old = ptr;
      ptr = Policy::Acquire(value);
      if (old)
        old->Release();
    }
    return *this;
  }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
struct ReferenceMethods {
  void *baseMethods[161];
  const BipedPtr &(*GetBipedForView)(TESObjectREFR *, bool);
  const BipedPtr &(*GetCurrentBiped)(TESObjectREFR *);
  void *actorMethods[88];
  void (*RefreshEquipment)(Actor *);
};
struct LoadedRefData {
  void *handle;
  NiAVObject *root;
};
extern __declspec(thread) TESObjectREFR *DAT_146a8c720;
extern __declspec(thread) NiAVObject *DAT_146a8c718;
extern Actor *DAT_1459d6fd0;
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char formRecord[18];
  unsigned char formType;
  char components[213];
  LoadedRefData *pLoadedData;
  NiAVObject *Get3D() const {
    if (this == DAT_146a8c720)
      return DAT_146a8c718;
    return pLoadedData ? pLoadedData->root : 0;
  }
  void AttachAmmo(TESAmmo *, BGSEquipIndex);
};
class Actor : public TESObjectREFR {
public:
  void AdjustArrowsInQuiver(const BipedPtr &, BGSEquipIndex, NiNode *);
  void InitLightingPropertyPtr(NiAVObject *);
};
// src: PC_PDB_2019 0x140409f20
void TESObjectREFR::AttachAmmo(TESAmmo *apAmmo, BGSEquipIndex aEquipIndex) {
  if (!Get3D())
    return;
  BipedPtr spbiped;
  TESAudio::LockAcousticSpace(true);
  Actor *actor = formType == 65 ? static_cast<Actor *>(this) : 0;
  if (this == DAT_1459d6fd0) {
    spbiped = methods->GetBipedForView(this, true);
    if (spbiped.ptr)
      spbiped.ptr->AttachBipedAmmo(apAmmo);
    spbiped = methods->GetBipedForView(this, false);
  } else {
    spbiped = methods->GetCurrentBiped(this);
  }
  if (spbiped.ptr)
    spbiped.ptr->AttachBipedAmmo(apAmmo);
  if (actor) {
    actor->AdjustArrowsInQuiver(spbiped, aEquipIndex, 0);
    actor->InitLightingPropertyPtr(Get3D());
    actor->methods->RefreshEquipment(actor);
  }
  TESAudio::LockAcousticSpace(false);
}
}   // namespace f4m_140409f20
