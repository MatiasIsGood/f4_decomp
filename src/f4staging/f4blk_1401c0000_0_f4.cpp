// src/f4staging/f4blk_1401c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1401c0640
namespace f4m_1401c0640 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }
    float x, y, z;
};

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

extern const NiPoint3 DAT_145c08da0;   // all-zero point
extern const NiMatrix3 DAT_143848810;  // identity rotation

struct hknpMotionPropertiesId
{
    enum Preset
    {
        kPresetHeldStill = 2   // reasoned name: the part is held still, not simulated
    };
};

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class bhkNPCollisionObject;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    // Name is a guess: null in NiCollisionObject, returns this in bhkNPCollisionObject.
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
};

class NiCollisionObject : public NiObject
{
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint64_t uiUnknownB0;   // meaning unknown (world bound, previous world transform)
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    NiPointer<NiCollisionObject> m_spCollisionObject;
};

class TESFile;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

int FUN_1403f5f00(TESObjectREFR*); // TESObjectREFR::GetPipboyObject

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TBO_InstanceData;
class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
class BGSObjectInstanceExtra;
struct BIPOBJECT
{
    BGSObjectInstance item;
    BGSObjectInstanceExtra* pInstanceExtra; // name is a guess
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    NiPointer<NiAVObject> spPart3D; // name is a guess: the 3D of the equipped part
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    unsigned char uiUnknown50; // meaning unknown
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void ClearDroppedWeapons();
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR> hActorRef;
};

// src: PC_PDB_2019 0x1401c0640
void BipedAnim::ClearDroppedWeapons()
{
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (spactorRef)
    {
        int iPipboy = FUN_1403f5f00(spactorRef);
        if (iPipboy != -1 && iPipboy <= 32 && object[iPipboy].spPart3D)
        {
            NiCollisionObject* pCollision = object[iPipboy].spPart3D->m_spCollisionObject;
            if (pCollision)
            {
                bhkNPCollisionObject* pNPCollision = pCollision->IsbhkNPCollisionObject();
                if (pNPCollision)
                    pNPCollision->SetMotionType(hknpMotionPropertiesId::kPresetHeldStill);
            }
            object[iPipboy].spPart3D->m_kLocal.m_Translate = DAT_145c08da0;
            object[iPipboy].spPart3D->m_kLocal.m_Rotate = DAT_143848810;
        }
    }
    for (int i = 32; i < 40; ++i)
    {
        if (object[i].spPart3D)
        {
            NiCollisionObject* pCollision = object[i].spPart3D->m_spCollisionObject;
            if (pCollision)
            {
                bhkNPCollisionObject* pNPCollision = pCollision->IsbhkNPCollisionObject();
                if (pNPCollision)
                    pNPCollision->SetMotionType(hknpMotionPropertiesId::kPresetHeldStill);
            }
            object[i].spPart3D->m_kLocal.m_Translate = DAT_145c08da0;
            object[i].spPart3D->m_kLocal.m_Rotate = DAT_143848810;
        }
    }
}
}   // namespace f4m_1401c0640

// @f4 0x1401c0960
namespace f4m_1401c0960 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class TESForm;
class TESObjectREFR;

// src: PC_PDB_2019 (TBO_InstanceData: reference counted at 0x08)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count kept in the object)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld)
            RefManager::Release(pOld);
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance: a form and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                  // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 0x08
};

class TESModel;

// src: PC_PDB_2019 (BIPOBJECT, 88 bytes: the part's object at 0x00 and its model at 0x20)
struct BIPOBJECT
{
    BGSObjectInstance parent;   // 0x00
    char cData10[0x20 - 0x10];
    TESModel* pPart;            // 0x20: part
    char cData28[0x58 - 0x28];
};

// src: PC_PDB_2019 (ExtraDataList::GetInstanceData)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the extra data at 0x100)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100: spExtraList
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

class BGSKeyword;

// src: PC_PDB_2019 (TESModel, BGSModelMaterialSwap: 64 bytes)
class TESModel
{
public:
    virtual ~TESModel();

    char cModelData[0x40 - 8];
};

class BGSModelMaterialSwap : public TESModel
{
};

// src: PC_PDB_2019 (BGSKeywordForm: slot 1 tests a keyword for an instance)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;   // slot 1

    char cKeywordData[0x20 - 8];
};

// src: PC_PDB_2019 (TESAmmo, 432 bytes: form type 0x2c; its BGSModelMaterialSwap base at 0x78, BGSKeywordForm base at 0x138)
class TESAmmo
{
public:
    char cFormData[0x1a];
    unsigned char cFormType;                      // 0x1a
    char cAmmoData1B[0x78 - 0x1b];
    BGSModelMaterialSwap kModelMaterialSwap;      // 0x78
    char cAmmoDataB8[0x138 - 0xb8];
    BGSKeywordForm kKeywordForm;                  // 0x138
};

extern bool DAT_1459d6ee1;
extern BGSKeyword* DAT_1458d4b58;   // the keyword the ammo needs to show on the biped

enum BIPED_OBJECT
{
    BIPED_OBJECT_AMMO = 40
};

class NiNode;

// src: PC_PDB_2019 (BipedAnim, 7768 bytes)
class BipedAnim
{
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
    void RemovePart(BIPOBJECT* apPart, bool abQueue) throw();

    unsigned int uiRefCount;                    // 0x00: BSIntrusiveRefCounted
    NiNode* pRoot;                              // 0x08
    BIPOBJECT object[44];                       // 0x10
    BIPOBJECT bufferedObjects[44];              // 0xf30
    BSPointerHandle<TESObjectREFR> hActorRef;   // 0x1e50
};

// Puts the ammo on the biped's ammo slot when the actor's weapon instance has the ammo keyword.
// src: PC_PDB_2019 0x1401c0960
void BipedAnim::SetBipedAmmo(TESAmmo* apAmmo)
{
    if (apAmmo && apAmmo->cFormType == 0x2c)
    {
        if (!DAT_1459d6ee1)
            RemovePart(&object[BIPED_OBJECT_AMMO], true);
        NiPointer<TESObjectREFR> spActor;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spActor);
        BGSKeyword* pKeyword = DAT_1458d4b58;
        if (pKeyword && spActor)
        {
            TBO_InstanceData* pInstanceData = spActor->pExtraList->GetInstanceData();
            if (apAmmo->kKeywordForm.HasKeyword(pKeyword, pInstanceData))
            {
                {
                    const BGSObjectInstance kAmmo(reinterpret_cast<TESForm*>(apAmmo), 0);
                    object[BIPED_OBJECT_AMMO].parent = kAmmo;
                }
                object[BIPED_OBJECT_AMMO].pPart = &apAmmo->kModelMaterialSwap;
            }
        }
    }
}
}   // namespace f4m_1401c0960

// @f4 0x1401c0d00
namespace f4m_1401c0d00 {
class TESModel {
public:
  char modelData[0x20];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[2];
  unsigned char formType;
  char formPad[5];
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}


class TESObjectLIGH : public TESForm {
public:
  char lightState[0x68 - 0x20];
  TESModel model;
  char weaponState[0x2cf - 0x88];
  signed char animationType;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  BGSObjectInstance &operator=(const BGSObjectInstance &arCopy);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
  TESForm *object;
  TBO_InstanceData *instanceData;
};
class BGSEquipIndex {
public:
  unsigned index;
};
struct BIPOBJECT {
  BGSObjectInstance parent;
  void *modExtra;
  void *armorAddon;
  TESModel *part;
  void *skinTexture;
  char partData[0x28];
};
class BipedAnim {
public:
  long refCount;
  void *pRoot;
  BIPOBJECT object[44], bufferedObjects[44];
  BSPointerHandle<TESObjectREFR> hActorRef;
  void RemovePart(BIPOBJECT *apObj, bool abQueue3DTasks);
  void SetBipedTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex);
};
extern int FUN_1403f5f00(TESObjectREFR *self);
extern int DAT_1436e5538[];
extern bool DAT_1459d6ee1;

// src: PC_PDB_2019 0x1401c0d00
void BipedAnim::SetBipedTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex) {
  if (!apTorch || apTorch->formType != 34)
    return;
  NiPointer<TESObjectREFR> spactorRef;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
  if (!spactorRef)
    return;
  int slot;
  if (apTorch->formType != 43)
    slot = aEquipIndex.index > 0 ? FUN_1403f5f00(spactorRef) : 32;
  else
    slot = aEquipIndex.index > 0 ? FUN_1403f5f00(spactorRef) : DAT_1436e5538[apTorch->animationType];
  if (slot == -1)
    return;
  if (!DAT_1459d6ee1)
    RemovePart(&object[slot], true);
  {
    BGSObjectInstance instance(apTorch, 0);
    object[slot].parent = instance;
  }
  object[slot].part = &apTorch->model;
}
}   // namespace f4m_1401c0d00
