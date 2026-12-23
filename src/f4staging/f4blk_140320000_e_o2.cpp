// src/f4staging/f4blk_140320000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x14032e080
namespace f4m_14032e080 {
class TESRace;
class BGSTextureSet;
class BGSListForm;
class BGSFootstepSet;
class BGSArtObject;
class BSScaleModifierMap;

// Field names are guesses; this function only clears the whole record.
struct OBJ_ARMA {
    uint8_t ucMalePriority;
    uint8_t ucFemalePriority;
    uint8_t ucMaleWeaponAdjust;
    uint8_t ucFemaleWeaponAdjust;
    uint16_t usDetectionSoundValue;
    uint8_t ucFlags;
    uint8_t ucPad07;
    float fWeaponAdjust;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void clear() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
    virtual void Unused08();
    virtual void InitializeData();

    char pad08[0x38];
};

class TESObjectARMA {
public:
    virtual ~TESObjectARMA();
    void InitializeData();

    char pad08[0x38];                                    // TESObject, TESRaceForm and BGSBipedObjectForm bases
    OBJ_ARMA data;                                       // 0x40
    BGSModelMaterialSwap bipedModel[2];                  // 0x50
    BGSModelMaterialSwap bipedModelFacebones[2];         // 0xd0
    BGSModelMaterialSwap bipedModel1stPerson[2];         // 0x150
    BGSTextureSet* pSkinTexturesA[2];                    // 0x1d0
    BGSListForm* pSkinTextureSwapListsA[2];              // 0x1e0
    BSTArray<TESRace*, BSTArrayHeapAllocator> AdditionalRaces;   // 0x1f0
    BGSFootstepSet* pFootstepSet;                        // 0x208
    BGSArtObject* pArtObject;                            // 0x210
    BSScaleModifierMap* pScaleModifiers[2];              // 0x218
};

// src: PC_PDB_2019 0x14032e080
void TESObjectARMA::InitializeData()
{
    memset(&data, 0, sizeof(data));
    bipedModel[0].InitializeData();
    bipedModel[1].InitializeData();
    bipedModelFacebones[0].InitializeData();
    bipedModelFacebones[1].InitializeData();
    bipedModel1stPerson[0].InitializeData();
    bipedModel1stPerson[1].InitializeData();
    pSkinTexturesA[0] = 0;
    pSkinTexturesA[1] = 0;
    pSkinTextureSwapListsA[0] = 0;
    pSkinTextureSwapListsA[1] = 0;
    pScaleModifiers[1] = 0;
    pScaleModifiers[0] = 0;
    AdditionalRaces.clear();
    pFootstepSet = 0;
    pArtObject = 0;
}
}   // namespace f4m_14032e080

// @f4 0x14032e160
namespace f4m_14032e160 {
typedef uint64_t (*MemberCallback14032e160_11)(uint64_t);
class DispatchInterface14032e160_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14032e160_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14032e160_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14032e160_45 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14032e160_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_14032e160(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    (*reinterpret_cast<const MemberCallback14032e160_11*>(value61 + 0x18))((arg1 + 0x50));
    reinterpret_cast<DispatchInterface14032e160_1e*>(arg1 + 0x90)->Invoke();
    reinterpret_cast<DispatchInterface14032e160_2b*>(arg1 + 0xd0)->Invoke();
    reinterpret_cast<DispatchInterface14032e160_38*>(arg1 + 0x110)->Invoke();
    reinterpret_cast<DispatchInterface14032e160_45*>(arg1 + 0x150)->Invoke();
    return reinterpret_cast<DispatchInterface14032e160_57*>(arg1 + 0x190)->Invoke();
}
}   // namespace f4m_14032e160

// @f4 0x14032eb00
namespace f4m_14032eb00 {
class TESRace {
public:
    unsigned char pad00[0x608];
    TESRace* pArmorParentRace;
};

struct RaceArray14032eb00 {
    TESRace** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

class TESObjectARMA {
public:
    unsigned char pad00[0x28];
    TESRace* pRace;
    unsigned char pad30[0x1c0];
    RaceArray14032eb00 AdditionalRaces;
    bool UseModel(TESRace* apRace);
};

// src: PC_PDB_2019 0x14032eb00
bool TESObjectARMA::UseModel(TESRace* apRace)
{
    if (pRace == apRace)
        return true;

    uint32_t index = 0;
    if (AdditionalRaces.size != 0) {
        TESRace** race = AdditionalRaces.data;
        do {
            if (*race == apRace)
                return true;
            ++index;
            ++race;
        } while (index < AdditionalRaces.size);
    }

    bool result = false;
    if (apRace && apRace->pArmorParentRace)
        result = UseModel(apRace->pArmorParentRace);
    return result;
}
}   // namespace f4m_14032eb00

// @f4 0x14032eb60
namespace f4m_14032eb60 {
class TESFile;
class TESForm {
public:
  virtual void InitItemImpl();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((formFlags >> 3) & 1) != 0; }
  TESFile *GetFile(int);
  static void AddCompileIndex(unsigned &, TESFile *);
};
class TESRace : public TESForm {};
class BGSTextureSet : public TESForm {};
class BGSListForm : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSFootstepSet : public TESForm {};
extern TESForm *FUN_140152c90(unsigned);
extern void SetDwordBitAt10Mask8(unsigned *, bool);

struct BGSModelMaterialSwap {
  virtual void Destroy();
  virtual void Initialize();
  virtual void Clear();
  virtual void Copy(const BGSModelMaterialSwap *);
  virtual void InitItem(TESForm *);
  char modelData[56];
};
struct RaceArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESRace **items() { return static_cast<TESRace **>(data); }
  void removeAt(unsigned index) {
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(data, index, size - moved, moved, sizeof(TESRace *));
    --size;
  }
};
class TESObjectARMA : public TESForm {
public:
  void *raceComponent[2], *bipedComponent[2];
  char data[16];
  BGSModelMaterialSwap bipedModel[2], bipedModelFacebones[2],
      bipedModel1stPerson[2];
  BGSTextureSet *pSkinTexturesA[2];
  BGSListForm *pSkinTextureSwapListsA[2];
  RaceArray AdditionalRaces;
  BGSFootstepSet *pFootstepSet;
  BGSArtObject *pArtObject;
  virtual void InitItemImpl();
};

// src: PC_PDB_2019 0x14032eb60
void TESObjectARMA::InitItemImpl() {
  unsigned uiID;
  if (initialized())
    return;
  for (unsigned i = 0; i < 2; ++i) {
    bipedModel[i].InitItem(this);
    bipedModel1stPerson[i].InitItem(this);
    {
      unsigned uiid =
          static_cast<unsigned>(reinterpret_cast<uintptr_t>(pSkinTexturesA[i]));
      if (uiid) {
        AddCompileIndex(uiid, GetFile(-1));
        pSkinTexturesA[i] = dynamic_cast<BGSTextureSet *>(FUN_140152c90(uiid));
      }
    }
    {
      unsigned uiid = static_cast<unsigned>(
          reinterpret_cast<uintptr_t>(pSkinTextureSwapListsA[i]));
      if (uiid) {
        AddCompileIndex(uiid, GetFile(-1));
        pSkinTextureSwapListsA[i] =
            dynamic_cast<BGSListForm *>(FUN_140152c90(uiid));
      }
    }
  }
  for (unsigned i = 0; i < AdditionalRaces.size; ++i) {
    unsigned uitempint = static_cast<unsigned>(
        reinterpret_cast<uintptr_t>(AdditionalRaces.items()[i]));
    AddCompileIndex(uitempint, GetFile(-1));
    TESForm *race = FUN_140152c90(uitempint);
    if (race && race->formType == 0x11)
      AdditionalRaces.items()[i] = static_cast<TESRace *>(race);
    else
      AdditionalRaces.removeAt(i--);
  }
  if (pFootstepSet) {
    unsigned itmpID =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(pFootstepSet));
    AddCompileIndex(itmpID, GetFile(-1));
    TESForm *set = FUN_140152c90(itmpID);
    if (set && set->formType == 0x73)
      pFootstepSet = static_cast<BGSFootstepSet *>(set);
  }
  {
    uiID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pArtObject));
    if (uiID) {
      AddCompileIndex(uiID, GetFile(-1));
      pArtObject = dynamic_cast<BGSArtObject *>(FUN_140152c90(uiID));
    }
  }
  SetDwordBitAt10Mask8(reinterpret_cast<unsigned *>(this), true);
}
}   // namespace f4m_14032eb60

// @f4 0x14032ee10
namespace f4m_14032ee10 {
enum SEX { MALE, FEMALE };

class BSFixedString {
public:
    unsigned int QLength() const throw();
    const char *pString;
};

class TESForm {
public:
    virtual ~TESForm() throw();
    void *sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BGSTextureSet;

class TESModel {
public:
    virtual ~TESModel() throw();
    BSFixedString model;
    char modelData[0x38 - 0x10];
};

class BGSModelMaterialSwap : public TESModel {
public:
    char swapData[0x40 - 0x38];
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    Actor *AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
    char refrData[0x440 - 0x30];
};

class Actor : public TESObjectREFR {
public:
    bool GetFlag5() const throw() { return ((uiFlags440 >> 5) & 1) != 0; }
    unsigned int uiFlags440;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) throw() : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T> class BGSObjectInstanceT;
class TESObjectARMO;
class TESObjectARMA;

class BipedAnim {
public:
    void SetBipedPart(const BGSObjectInstanceT<TESObjectARMO> &arArmor, TESObjectARMA *apArma, TESModel *apModel, BGSTextureSet *apSkinTexture) throw();
    char bipedData[0x1e50];
    ObjectRefHandle ActorRef;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T *operator->() const throw() { return pObject; }
    T *get() const throw() { return pObject; }
    bool operator==(const BSTSmartPointer &arRhs) const throw() { return pObject == arRhs.pObject; }
    T *pObject;
};

class PlayerCharacter {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
    virtual void Unk07() throw();
    virtual void Unk08() throw();
    virtual void Unk09() throw();
    virtual void Unk0A() throw();
    virtual void Unk0B() throw();
    virtual void Unk0C() throw();
    virtual void Unk0D() throw();
    virtual void Unk0E() throw();
    virtual void Unk0F() throw();
    virtual void Unk10() throw();
    virtual void Unk11() throw();
    virtual void Unk12() throw();
    virtual void Unk13() throw();
    virtual void Unk14() throw();
    virtual void Unk15() throw();
    virtual void Unk16() throw();
    virtual void Unk17() throw();
    virtual void Unk18() throw();
    virtual void Unk19() throw();
    virtual void Unk1A() throw();
    virtual void Unk1B() throw();
    virtual void Unk1C() throw();
    virtual void Unk1D() throw();
    virtual void Unk1E() throw();
    virtual void Unk1F() throw();
    virtual void Unk20() throw();
    virtual void Unk21() throw();
    virtual void Unk22() throw();
    virtual void Unk23() throw();
    virtual void Unk24() throw();
    virtual void Unk25() throw();
    virtual void Unk26() throw();
    virtual void Unk27() throw();
    virtual void Unk28() throw();
    virtual void Unk29() throw();
    virtual void Unk2A() throw();
    virtual void Unk2B() throw();
    virtual void Unk2C() throw();
    virtual void Unk2D() throw();
    virtual void Unk2E() throw();
    virtual void Unk2F() throw();
    virtual void Unk30() throw();
    virtual void Unk31() throw();
    virtual void Unk32() throw();
    virtual void Unk33() throw();
    virtual void Unk34() throw();
    virtual void Unk35() throw();
    virtual void Unk36() throw();
    virtual void Unk37() throw();
    virtual void Unk38() throw();
    virtual void Unk39() throw();
    virtual void Unk3A() throw();
    virtual void Unk3B() throw();
    virtual void Unk3C() throw();
    virtual void Unk3D() throw();
    virtual void Unk3E() throw();
    virtual void Unk3F() throw();
    virtual void Unk40() throw();
    virtual void Unk41() throw();
    virtual void Unk42() throw();
    virtual void Unk43() throw();
    virtual void Unk44() throw();
    virtual void Unk45() throw();
    virtual void Unk46() throw();
    virtual void Unk47() throw();
    virtual void Unk48() throw();
    virtual void Unk49() throw();
    virtual void Unk4A() throw();
    virtual void Unk4B() throw();
    virtual void Unk4C() throw();
    virtual void Unk4D() throw();
    virtual void Unk4E() throw();
    virtual void Unk4F() throw();
    virtual void Unk50() throw();
    virtual void Unk51() throw();
    virtual void Unk52() throw();
    virtual void Unk53() throw();
    virtual void Unk54() throw();
    virtual void Unk55() throw();
    virtual void Unk56() throw();
    virtual void Unk57() throw();
    virtual void Unk58() throw();
    virtual void Unk59() throw();
    virtual void Unk5A() throw();
    virtual void Unk5B() throw();
    virtual void Unk5C() throw();
    virtual void Unk5D() throw();
    virtual void Unk5E() throw();
    virtual void Unk5F() throw();
    virtual void Unk60() throw();
    virtual void Unk61() throw();
    virtual void Unk62() throw();
    virtual void Unk63() throw();
    virtual void Unk64() throw();
    virtual void Unk65() throw();
    virtual void Unk66() throw();
    virtual void Unk67() throw();
    virtual void Unk68() throw();
    virtual void Unk69() throw();
    virtual void Unk6A() throw();
    virtual void Unk6B() throw();
    virtual void Unk6C() throw();
    virtual void Unk6D() throw();
    virtual void Unk6E() throw();
    virtual void Unk6F() throw();
    virtual void Unk70() throw();
    virtual void Unk71() throw();
    virtual void Unk72() throw();
    virtual void Unk73() throw();
    virtual void Unk74() throw();
    virtual void Unk75() throw();
    virtual void Unk76() throw();
    virtual void Unk77() throw();
    virtual void Unk78() throw();
    virtual void Unk79() throw();
    virtual void Unk7A() throw();
    virtual void Unk7B() throw();
    virtual void Unk7C() throw();
    virtual void Unk7D() throw();
    virtual void Unk7E() throw();
    virtual void Unk7F() throw();
    virtual void Unk80() throw();
    virtual void Unk81() throw();
    virtual void Unk82() throw();
    virtual void Unk83() throw();
    virtual void Unk84() throw();
    virtual void Unk85() throw();
    virtual void Unk86() throw();
    virtual void Unk87() throw();
    virtual void Unk88() throw();
    virtual void Unk89() throw();
    virtual void Unk8A() throw();
    virtual void Unk8B() throw();
    virtual void Unk8C() throw();
    virtual void Unk8D() throw();
    virtual void Unk8E() throw();
    virtual void Unk8F() throw();
    virtual void Unk90() throw();
    virtual void Unk91() throw();
    virtual void Unk92() throw();
    virtual void Unk93() throw();
    virtual void Unk94() throw();
    virtual void Unk95() throw();
    virtual void Unk96() throw();
    virtual void Unk97() throw();
    virtual void Unk98() throw();
    virtual void Unk99() throw();
    virtual void Unk9A() throw();
    virtual void Unk9B() throw();
    virtual void Unk9C() throw();
    virtual void Unk9D() throw();
    virtual void Unk9E() throw();
    virtual void Unk9F() throw();
    virtual void UnkA0() throw();
    virtual const BSTSmartPointer<BipedAnim> &GetBiped(bool abFirstPerson) throw();
};
extern PlayerCharacter *DAT_145aa4388;

class TESObjectARMA : public TESForm {
public:
    void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor, const BSTSmartPointer<BipedAnim> &aspBiped, SEX aeSex);

    void *raceComponent[2];
    void *bipedComponent[2];
    char data[0x10];
    BGSModelMaterialSwap bipedModel[2];
    BGSModelMaterialSwap bipedModelFacebones[2];
    BGSModelMaterialSwap bipedModel1stPerson[2];
    BGSTextureSet *pSkinTexturesA[2];
};

// src: PC_PDB_2019 0x14032ee10
void TESObjectARMA::AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor, const BSTSmartPointer<BipedAnim> &aspBiped, SEX aeSex) {
    bool bFirstPerson = aspBiped == DAT_145aa4388->GetBiped(true);
    if (aeSex == FEMALE) {
        if (bFirstPerson && !bipedModel1stPerson[FEMALE].model.QLength()) {
            if (bipedModel1stPerson[MALE].model.QLength())
                aeSex = MALE;
            else
                bFirstPerson = false;
        }
        if (!bFirstPerson && !bipedModel[FEMALE].model.QLength())
            aeSex = MALE;
    }
    if (bFirstPerson && aeSex == MALE && !bipedModel1stPerson[MALE].model.QLength())
        bFirstPerson = false;

    bool bFacebones = false;
    BGSTextureSet *pSkinTexture = pSkinTexturesA[aeSex];
    TESModel *pModel;
    if (!bFirstPerson) {
        {
            ObjectRefHandle hrequester = aspBiped->ActorRef;
            NiPointer<TESObjectREFR> sprequester;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrequester, sprequester);
            if (sprequester) {
                if (sprequester->AsActor())
                    bFacebones = static_cast<Actor *>(sprequester.m_pObject)->GetFlag5() && bipedModelFacebones[aeSex].model.QLength();
            }
        }
        if (bFacebones)
            pModel = &bipedModelFacebones[aeSex];
        else
            pModel = &bipedModel[aeSex];
    } else {
        pModel = &bipedModel1stPerson[aeSex];
    }
    aspBiped->SetBipedPart(arArmor, this, pModel, pSkinTexture);
}
}   // namespace f4m_14032ee10

// @f4 0x14032efa0
namespace f4m_14032efa0 {
class TESModel {
public:
    virtual ~TESModel();
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    uint32_t* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
    uint8_t ucPad2D[3];
};

class BGSModelMaterialSwap : public TESModel {
public:
    void* pSwapForm;
    float fColorRemappingIndex;
    uint32_t uiPad3C;
};

class TESObjectREFR : public TESForm {
public:
    uint8_t ucRefrData[0x420];
    uint32_t uiFlagsLow : 5;
    uint32_t bFacebones : 1;
    uint32_t uiFlagsHigh : 26;

    bool IsFacebones() const {
        return bFacebones != 0;
    }
};

class TESNPC;

TESNPC* FUN_14047ed60(TESObjectREFR* apRef);
int32_t FUN_1405a2560(TESNPC* apNPC);
uint32_t FUN_141b42170(BSFixedString* apStr);

// src: PC_PDB_2019 0x14032efa0
class TESObjectARMA : public TESForm {
public:
    uint8_t ucArmaBase[0x30];
    BGSModelMaterialSwap bipedModel[2];

    static TESModel* GetBipedTESModel(TESForm* apObj, TESObjectREFR* apRef);
};

TESModel* FUN_14032f190(TESObjectARMA* apArma, int32_t aeSex);

TESModel* TESObjectARMA::GetBipedTESModel(TESForm* apObj, TESObjectREFR* apRef) {
    TESObjectARMA* pArma = dynamic_cast<TESObjectARMA*>(apObj);
    if (!pArma) {
        return 0;
    }

    if (!apRef) {
        return &pArma->bipedModel[0];
    }

    TESNPC* pNPC = FUN_14047ed60(apRef);
    int32_t eSex = pNPC ? FUN_1405a2560(pNPC) : 0;

    TESObjectREFR* pActor = (apRef->cFormType == 0x41) ? apRef : 0;
    if (pActor && apRef->IsFacebones()) {
        TESModel* pModel = FUN_14032f190(pArma, eSex);
        if (pModel) {
            return pModel;
        }
    }

    if (eSex == 1 && !FUN_141b42170(&pArma->bipedModel[1].cModel)) {
        eSex = 0;
    }

    return &pArma->bipedModel[eSex];
}
}   // namespace f4m_14032efa0
