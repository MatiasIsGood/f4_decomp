// src/f4staging/f4blk_1401b0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401bfa40
namespace f4m_1401bfa40 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class QueuedFile {
public:
  virtual ~QueuedFile();
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

class TESModel {
public:
  char modelState[0x2c];
  unsigned char flags;
};

struct BSModelDB {
  struct DBTraits {
    struct ArgsType {
      int lod;
      unsigned loadLevel;
      unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1,
          performProcess : 1, createFadeNode : 1, loadTextures : 1;
      ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true,
               bool aFaceGen = false, bool aErrorMarker = true,
               bool aProcess = true, bool aFade = false, bool aTextures = true)
          : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare),
            faceGenModel(aFaceGen), useErrorMarker(aErrorMarker),
            performProcess(aProcess), createFadeNode(aFade),
            loadTextures(aTextures) {}
    };
  };
};

namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {
public:
  void AddRequest(TESModel *apTESModel,
                  const BSModelDB::DBTraits::ArgsType &arArgs);
};
} // namespace TESModelDB

namespace BSTextureDB {
class QueuedHandles : public QueuedFile {};
} // namespace BSTextureDB

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(QueuedFile *aParent, unsigned priority)
      : spHandles(), parent(aParent), flags(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spHandles.ptr)
      spHandles.ptr->QueueMe();
  }
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->();
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spHandles;
  QueuedFile *parent;
  unsigned flags;
};

class Actor;
class BGSInventoryInterface;
class BGSInventoryItem;
class BGSObjectInstance;
class BGSObjectInstanceExtra;
class FindEquippedExtraDataFunctor;
class QueuedFile;
class TESBipedModelForm;
class TESForm;
class TESModel;
class TESObjectARMA;
class TESObjectREFR;
struct QueueData;
extern bool FUN_14000ab60(void *aHandle, void *spSmartPointerOut);
extern void FUN_140160c40(TESModel const *self, void *arQueuedTask,
                          unsigned int auiLoadLevel);
extern int FUN_140d74610(Actor const *self);
extern class TESModel *FUN_14032f190(TESObjectARMA *self, int aSex);
extern class TESBipedModelForm *FUN_14014d840(class TESForm *apForm);
extern int FUN_141c8e510(void *self, char const *apNameText, void *arArgs);
extern class BGSInventoryItem const *
FUN_1401a3650(BGSInventoryInterface const *self,
              unsigned int const &arHandleID);
extern int FUN_1401c66a0(BGSInventoryItem const *self,
                         class FindEquippedExtraDataFunctor &arFunctor);
extern unsigned int FUN_14003ba30(BGSObjectInstanceExtra const *self,
                                  struct QueueData const &arData);
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
struct HandleRef {
  virtual ~HandleRef();
  virtual void DeleteThis();
  long refs;
};
class RefHandle {
public:
  unsigned id;
  RefHandle(const RefHandle &r) : id(r.id) {}
};
class TESObjectREFR {
public:
  char formData[0x1a];
  unsigned char formType;
  HandleRef handle;
  char refData[0xb0];
  TESForm *base;
  BGSObjectInstance FUN_1403fe2f0(int bodyPart, int formType) const;
  RefHandle FUN_140411410();
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x330];
  struct Race {
    char raceData[0x1d8];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
  } *race;
};
struct ActorPointer {
  TESObjectREFR *ptr;
  ActorPointer() : ptr(0) {}
  explicit ActorPointer(unsigned &handle) {
    ActorPointer resolved;
    FUN_14000ab60(&handle, &resolved);
    ptr = resolved.ptr;
    resolved.ptr = 0;
  }
  ~ActorPointer() {
    if (ptr) {
      HandleRef *handle = &ptr->handle;
      unsigned remaining = _InterlockedDecrement(&handle->refs);
      if (!(remaining & 0x3ff))
        handle->DeleteThis();
    }
  }
};
class TESObjectARMA {
public:
  char addonState[0x210];
  class BGSArtObjectBase {
    char boundObjectAndKeywords[0x88];
  };
  class BGSArtObject : public BGSArtObjectBase, public TESModel{} * artObject;
};
class TESBipedModelForm {
  struct Constraint;
  struct Methods {
    void *component[7];
    const char *(*GetPath)(Constraint *);
  };
  struct Constraint {
    Methods *methods;
  };

public:
  char bipedData[0xd8];
  Constraint constraint;
  const char *GetConstraint() {
    return constraint.methods->GetPath(&constraint);
  }
};
class InventoryHandle;
extern void FUN_1401a33e0(InventoryHandle *, const RefHandle &, TESForm *);
extern void FUN_1401a3530(InventoryHandle *);
class InventoryHandle {
public:
  unsigned id;
  InventoryHandle(const RefHandle &actor, TESForm *item) {
    FUN_1401a33e0(this, actor, item);
  }
  ~InventoryHandle() { FUN_1401a3530(this); }
};
class FindEquippedExtraDataFunctor {
public:
  BGSObjectInstanceExtra *found;
  unsigned index;
  unsigned char type;
};
struct QueueData {
  TESObjectREFR *actor;
  QueuedFile *parent;
  BSModelDB::DBTraits::ArgsType *args;
  unsigned index;
};
extern BGSInventoryInterface *DAT_1458d4980;
extern __declspec(thread) unsigned DAT_146a8c6d4;
class QueuedReference : public QueuedFile {};
struct BIPOBJECT {
  BGSObjectInstance parent;
  void *modExtra;
  TESObjectARMA *armorAddon;
  TESModel *part;
  char objectState[0x30];
};
class BipedAnim {
public:
  long refCount;
  void *pRoot;
  BIPOBJECT object[44], bufferedObjects[44];
  unsigned hActorRef;
  void QueueBipedParts(IO_TASK_PRIORITY aePriority, QueuedReference *apParent);
};

// src: PC_PDB_2019 0x1401bfa40
void BipedAnim::QueueBipedParts(IO_TASK_PRIORITY aePriority,
                                QueuedReference *apParent) {
  ActorPointer spactorRef(hActorRef);
  TESObjectREFR *const &reference = spactorRef.ptr;
  if (!reference || !reference->base)
    return;
  unsigned loadLevel = DAT_146a8c6d4;
  BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedtex(
      apParent, aePriority);
  BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queued(
      apParent, aePriority);
  for (int i = 0; i < 44; ++i) {
    BIPOBJECT &slot = object[i];
    TESModel *modelPart = slot.part;
    if (!modelPart || !slot.parent.object ||
        slot.parent.object->formType == 105 ||
        modelPart == reinterpret_cast<TESModel *>(-1LL))
      continue;
    bool face = (modelPart->flags & 1) != 0;
    FUN_140160c40(modelPart, &queuedtex, loadLevel);
    BSModelDB::DBTraits::ArgsType args(3, 0, false, face, true, true,
                                       slot.parent.object->formType == 43,
                                       true);
    queued->AddRequest(slot.part, args);
    Actor *actor =
        reference->formType == 65 ? static_cast<Actor *>(reference) : 0;
    if (face && actor->race->HasFlag(18) && slot.armorAddon) {
      TESModel *model = FUN_14032f190(slot.armorAddon, FUN_140d74610(actor));
      if (model)
        queued->AddRequest(model, args);
    }
    TESObjectARMA::BGSArtObject *art =
        slot.armorAddon ? slot.armorAddon->artObject : 0;
    if (art)
      queued->AddRequest(static_cast<TESModel *>(art), args);
    TESBipedModelForm *biped = FUN_14014d840(slot.parent.object);
    if (biped) {
      const char *path = biped->GetConstraint();
      if (*path)
        FUN_141c8e510(queued.operator->().ptr, path, &args);
    }
    InventoryHandle hitem(reference->FUN_140411410(),
                          reference->FUN_1403fe2f0(i, 0).object);
    const BGSInventoryItem *item = FUN_1401a3650(DAT_1458d4980, hitem.id);
    if (item) {
      FindEquippedExtraDataFunctor findExtra = {0, 0, 0x35};
      FUN_1401c66a0(item, findExtra);
      if (findExtra.found) {
        QueueData qd = {reference, apParent, &args, 0};
        FUN_14003ba30(findExtra.found, qd);
      }
    }
  }
}
}   // namespace f4m_1401bfa40

// @f4 0x1401bfdb0
namespace f4m_1401bfdb0 {
class BSIntrusiveRefCounted
{
public:
    long iRefCount;
};

class NiNode;

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint16_t unk1A;
    uint32_t unk1C;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long iRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <typename T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.pObject->iRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

enum BIPED_OBJECT
{
    kBipedObjectCount = 44
};

struct BIPOBJECT
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* pAnimGraphHolder;
    uint64_t unk48;
    uint64_t unk50;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    uint32_t uiPad04;
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR> hActorRef;

private:
    bool CreateAnimationGraphManagerHolder(BIPED_OBJECT aeSlot, TESObjectREFR& arRef);

public:
    void LoadBipedAnimationGraphs();
};

// src: PC_PDB_2019 0x1401bfdb0
void BipedAnim::LoadBipedAnimationGraphs()
{
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, sprefr);
    for (uint32_t i = 0; i < kBipedObjectCount; ++i)
    {
        if (!sprefr)
        {
            break;
        }
        if (!object[i].pAnimGraphHolder)
        {
            CreateAnimationGraphManagerHolder(static_cast<BIPED_OBJECT>(i), *sprefr);
        }
    }
    sprefr = 0;
}
}   // namespace f4m_1401bfdb0

// @f4 0x1401bfee0
namespace f4m_1401bfee0 {
class HandleManager;
class BipedAnim;
class NiAVObject;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (the handle index the object was registered under, kept above the count)
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData;

// src: PC_PDB_2019 (BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* pObject;                 // 00
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here)
class TESForm
{
public:
    virtual ~TESForm();         // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (TESBoundObject; 0x68 bytes)
class TESBoundObject : public TESForm
{
public:
    // src: PC_PDB_2019 (the bounds and the rest of TESBoundObject, 20 to 68)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
};

// src: PC_PDB_2019 (TESFullName; 0x10 bytes)
class TESFullName
{
public:
    virtual ~TESFullName();

    void* fullName;             // 08  BSFixedString
};

// src: PC_PDB_2019 (TESModel)
class TESModel
{
public:
    virtual ~TESModel();
};

// src: PC_PDB_2019 (TESObjectWEAP: TESBoundObject at 0, TESFullName at 68, BGSModelMaterialSwap at 78)
// src: modding-community layout (the animation type at 2cf, the first-person model at 2d0)
class TESObjectWEAP : public TESBoundObject, public TESFullName, public TESModel
{
public:
    // src: PC_PDB_2019 (the rest of BGSModelMaterialSwap, the other base sub-objects and the weapon data, 80 to 2c8)
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t unk118;                // 118
    uint64_t unk120;                // 120
    uint64_t unk128;                // 128
    uint64_t unk130;                // 130
    uint64_t unk138;                // 138
    uint64_t unk140;                // 140
    uint64_t unk148;                // 148
    uint64_t unk150;                // 150
    uint64_t unk158;                // 158
    uint64_t unk160;                // 160
    uint64_t unk168;                // 168
    uint64_t unk170;                // 170
    uint64_t unk178;                // 178
    uint64_t unk180;                // 180
    uint64_t unk188;                // 188
    uint64_t unk190;                // 190
    uint64_t unk198;                // 198
    uint64_t unk1a0;                // 1a0
    uint64_t unk1a8;                // 1a8
    uint64_t unk1b0;                // 1b0
    uint64_t unk1b8;                // 1b8
    uint64_t unk1c0;                // 1c0
    uint64_t unk1c8;                // 1c8
    uint64_t unk1d0;                // 1d0
    uint64_t unk1d8;                // 1d8
    uint64_t unk1e0;                // 1e0
    uint64_t unk1e8;                // 1e8
    uint64_t unk1f0;                // 1f0
    uint64_t unk1f8;                // 1f8
    uint64_t unk200;                // 200
    uint64_t unk208;                // 208
    uint64_t unk210;                // 210
    uint64_t unk218;                // 218
    uint64_t unk220;                // 220
    uint64_t unk228;                // 228
    uint64_t unk230;                // 230
    uint64_t unk238;                // 238
    uint64_t unk240;                // 240
    uint64_t unk248;                // 248
    uint64_t unk250;                // 250
    uint64_t unk258;                // 258
    uint64_t unk260;                // 260
    uint64_t unk268;                // 268
    uint64_t unk270;                // 270
    uint64_t unk278;                // 278
    uint64_t unk280;                // 280
    uint64_t unk288;                // 288
    uint64_t unk290;                // 290
    uint64_t unk298;                // 298
    uint64_t unk2a0;                // 2a0
    uint64_t unk2a8;                // 2a8
    uint64_t unk2b0;                // 2b0
    uint64_t unk2b8;                // 2b8
    uint64_t unk2c0;                // 2c0
    uint32_t unk2c8;                        // 2c8
    uint16_t unk2cc;                        // 2cc
    uint8_t unk2ce;                         // 2ce
    int8_t animationType;                   // 2cf
    TESModel* firstPersonModel;             // 2d0
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: reasoned name (virtual slot a1 returns the biped of the first- or third-person 3D, as the bound
// PlayerCharacter::GetBiped(bool) does)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;   // a1
};

// src: RTTI (PlayerCharacter, a TESObjectREFR through Actor)
class PlayerCharacter : public TESObjectREFR
{
};

// src: reasoned name (the player character)
extern PlayerCharacter* DAT_145aa4388;
// src: reasoned name (set while the biped keeps its current parts)
extern bool DAT_1459d6ee1;

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BGSObjectInstance: the object, then a counted pointer to its instance data)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7c20
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    TESForm* pObject;                       // 00
    TBO_InstanceData* spInstanceData;       // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019 (BIPOBJECT; 0x58 bytes)
// src: modding-community layout (the part's model at 20, the attached 3D at 30)
struct BIPOBJECT
{
    BGSObjectInstance parent;               // 00
    void* modExtra;                         // 10
    void* armorAddon;                       // 18
    TESModel* part;                         // 20
    void* skinTexture;                      // 28
    NiAVObject* partClone;                  // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;                       // 00
};

// src: PC_PDB_2019 (BIPED_OBJECT)
enum BIPED_OBJECT
{
    // src: reasoned name (no biped slot)
    BIPED_OBJECT_NONE = -1
};

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    // src: PC_PDB_2019 0x1401bdf50
    void RemovePart(BIPOBJECT* apObject, bool abQueueDetach);
    // src: PC_PDB_2019 0x1401c2dd0
    static BIPED_OBJECT GetBipedObject(TESObjectREFR* apRef, TESForm* apObject, BGSEquipIndex aEquipIndex);
    void SetBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    long refCount;                                  // 00  BSIntrusiveRefCounted
    void* pRoot;                                    // 08
    BIPOBJECT object[44];                           // 10
    BIPOBJECT bufferedObjects[44];                  // f30
    BSPointerHandle<TESObjectREFR> hActorRef;       // 1e50
};

// src: PC_PDB_2019 0x1401bfee0
void BipedAnim::SetBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
{
    // Only a weapon with an animation type is shown on the biped.
    if (arWeapon.pObject && arWeapon.pObject->formType == 0x2b &&
        static_cast<TESObjectWEAP*>(arWeapon.pObject)->animationType > -1) {
        // Find the actor that owns this biped.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor handed straight to the lookup compiles to different code.
        NiPointer<TESObjectREFR> splookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, splookup);
        BSScopedHandleRef<TESObjectREFR> spactorRef(splookup);
        if (spactorRef) {
            // The biped slot the weapon goes to for this equip index.
            BIPED_OBJECT eSlot = GetBipedObject(spactorRef, arWeapon.pObject, aEquipIndex);
            if (eSlot != BIPED_OBJECT_NONE) {
                // Nothing to do when the slot already shows this weapon instance with its 3D attached.
                // Q14: the slot's instance is named by a reference for the two compares; indexing the slot there, or
                // naming the whole slot by a reference, gives other register roles.
                BGSObjectInstance& rParent = object[eSlot].parent;
                if (rParent.pObject != arWeapon.pObject ||
                    rParent.spInstanceData != arWeapon.spInstanceData || !object[eSlot].partClone) {
                    // Take the old part off unless the biped keeps its parts.
                    if (!DAT_1459d6ee1)
                        RemovePart(&object[eSlot], true);
                    // The weapon's own model, or its first-person model on the player's bipeds.
                    TESModel* pModel = static_cast<TESObjectWEAP*>(arWeapon.pObject);
                    if (DAT_145aa4388->GetBiped(true).pObject == this ||
                        DAT_145aa4388->GetBiped(false).pObject == this) {
                        TESModel* pFirstPerson = static_cast<TESObjectWEAP*>(arWeapon.pObject)->firstPersonModel;
                        if (pFirstPerson)
                            pModel = pFirstPerson;
                    }
                    // Put the weapon into the slot.
                    object[eSlot].parent = arWeapon;
                    object[eSlot].part = pModel;
                }
            }
        }
    }
}
}   // namespace f4m_1401bfee0
