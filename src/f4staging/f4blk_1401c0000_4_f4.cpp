// src/f4staging/f4blk_1401c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1401c4840
namespace f4m_1401c4840 {
// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct Ref_1401c4840
{
    uint8_t unk000[0x10];
    uint8_t name[0x130]; // 0x10
    void*   unk140;      // 0x140
};

BSFixedString FUN_1401c4740(const void* name);
void          FUN_141b97820(Ref_1401c4840* ref, const BSFixedString& name);

struct Object_1401c4840
{
    int FUN_1401c4840(Ref_1401c4840* ref);
};

int Object_1401c4840::FUN_1401c4840(Ref_1401c4840* ref)
{
    if (ref && ref->unk140)
    {
        FUN_141b97820(ref, FUN_1401c4740(ref->name));
    }
    return 0;
}
}   // namespace f4m_1401c4840

// @f4 0x1401c4890
namespace f4m_1401c4890 {
// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct Ref_1401c4890
{
    uint8_t unk000[0x10];
    uint8_t name[0x130]; // 0x10
    void*   unk140;      // 0x140
};

BSFixedString FUN_1401c4740(const void* name);
void          FUN_141b97820(Ref_1401c4890* ref, const BSFixedString& name);

int FUN_1401c4890(Ref_1401c4890* ref)
{
    if (ref && ref->unk140)
    {
        FUN_141b97820(ref, FUN_1401c4740(ref->name));
    }
    return 0;
}
}   // namespace f4m_1401c4890

// @f4 0x1401c4cd0
namespace f4m_1401c4cd0 {
enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };
enum ENUM_FORM_ID { kNONE = 0 };

class NiAVObject;
class NiNode;
class bhkWorld;
class BGSInventoryInterface;
class BGSInventoryItem;
class TESObjectREFR;
struct BSModelDB {
  struct DBTraits {
    struct ArgsType;
  };
  class HandleListHead;
};

class TESBoundObject {
public:
  virtual ~TESBoundObject();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual void Unk09();
  virtual void Unk0A();
  virtual void Unk0B();
  virtual void Unk0C();
  virtual void Unk0D();
  virtual void Unk0E();
  virtual void Unk0F();
  virtual void Unk10();
  virtual void Unk11();
  virtual void Unk12();
  virtual void Unk13();
  virtual void Unk14();
  virtual void Unk15();
  virtual void Unk16();
  virtual void Unk17();
  virtual void Unk18();
  virtual void Unk19();
  virtual void Unk1A();
  virtual void Unk1B();
  virtual void Unk1C();
  virtual void Unk1D();
  virtual void Unk1E();
  virtual void Unk1F();
  virtual void Unk20();
  virtual void Unk21();
  virtual void Unk22();
  virtual void Unk23();
  virtual void Unk24();
  virtual void Unk25();
  virtual void Unk26();
  virtual void Unk27();
  virtual void Unk28();
  virtual void Unk29();
  virtual void Unk2A();
  virtual void Unk2B();
  virtual void Unk2C();
  virtual void Unk2D();
  virtual bool IsBoundObject() const;
  bool IsBound() const throw() { return IsBoundObject(); }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual void Unk09();
  virtual void Unk0A();
  virtual void Unk0B();
  virtual void Unk0C();
  virtual void Unk0D();
  virtual void Unk0E();
  virtual void Unk0F();
  virtual void Unk10();
  virtual void PostAttach3D(NiAVObject *apObj3D, TESObjectREFR *apRef) const;
  void PostAttach(NiAVObject *apObj3D, TESObjectREFR *apRef) const throw() { PostAttach3D(apObj3D, apRef); }
  long refCount;
};

class BGSObjectInstance {
public:
  TESBoundObject *object;
  TBO_InstanceData *instanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};

class BGSObjectInstanceExtra;
class FindEquippedExtraDataFunctor {
public:
  const BGSObjectInstanceExtra *found;
  unsigned index;
  unsigned char type;
};

class TESObjectCELL;
extern bhkWorld *FUN_1403b49a0(TESObjectCELL const *self) throw();
extern unsigned int FUN_14003bc90(BGSObjectInstanceExtra const *self, NiNode *apParent, BSModelDB::DBTraits::ArgsType const &arArgs, TESObjectREFR *apOwnerRef, BSModelDB::HandleListHead *apHandleList, bool abFirstPerson, TBO_InstanceData const *apOverrideInstanceData, bool aForceHiResLOD) throw();
extern void FUN_140402d50(bhkWorld *apWorld, NiAVObject *apRoot, BGSObjectInstanceExtra const *apExtra, bool) throw();
extern BGSInventoryItem const *FUN_1401a3650(BGSInventoryInterface const *self, unsigned int const &arHandleID) throw();
extern int FUN_1401c66a0(BGSInventoryItem const *self, FindEquippedExtraDataFunctor &arFunctor) throw();
extern TBO_InstanceData *FUN_1401a61f0(BGSInventoryItem const *self, unsigned int auiStackID) throw();

class RefHandle {
public:
  unsigned id;
  RefHandle(const RefHandle &r) throw() : id(r.id) {}
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  BGSObjectInstance FUN_1403fe2f0(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const throw();
  RefHandle FUN_140411410() throw();
};
class Actor : public TESObjectREFR {};

class InventoryHandle;
extern void FUN_1401a33e0(InventoryHandle *, const RefHandle &, TESBoundObject *) throw();
extern void FUN_1401a3530(InventoryHandle *) throw();
class InventoryHandle {
public:
  unsigned id;
  InventoryHandle(const RefHandle &actor, TESBoundObject *item) throw() { FUN_1401a33e0(this, actor, item); }
  ~InventoryHandle() throw() { FUN_1401a3530(this); }
};

extern BGSInventoryInterface *DAT_1458d4980;
extern __declspec(thread) TESObjectREFR *DAT_146a8c720;

// src: PC_PDB_2019 0x1401c4cd0
const BGSObjectInstanceExtra *AttachModsForBipedObject(BIPED_OBJECT aePart, Actor &arActor, NiNode *apAttachNode, const BSModelDB::DBTraits::ArgsType &arArgs, bool abFirstPerson, const BGSObjectInstance &arObjectInstance, BSModelDB::HandleListHead *apHandleList) {
  const BGSObjectInstanceExtra *result = 0;
  if (apAttachNode) {
    TESBoundObject *object = arObjectInstance.object && arObjectInstance.object->IsBound()
                                 ? arObjectInstance.object
                                 : arActor.FUN_1403fe2f0(aePart, kNONE).object;
    InventoryHandle hitem(arActor.FUN_140411410(), object);
    const BGSInventoryItem *item = FUN_1401a3650(DAT_1458d4980, hitem.id);
    if (item) {
      FindEquippedExtraDataFunctor findExtra = {0, 0, 0x35};
      FUN_1401c66a0(item, findExtra);
      const BGSObjectInstanceExtra *extra = findExtra.found;
      if (extra) {
        result = extra;
        TBO_InstanceData *instance = arObjectInstance.instanceData;
        if (!instance)
          instance = FUN_1401a61f0(item, findExtra.index);
        FUN_14003bc90(extra, apAttachNode, arArgs, &arActor, apHandleList, abFirstPerson, instance, false);
        if (instance)
          instance->PostAttach((NiAVObject *)apAttachNode, &arActor);
        if (&arActor != DAT_146a8c720) {
          bhkWorld *world = 0;
          if (arActor.parentCell)
            world = FUN_1403b49a0(arActor.parentCell);
          FUN_140402d50(world, (NiAVObject *)apAttachNode, extra, false);
        }
      }
    }
  }
  return result;
}
}   // namespace f4m_1401c4cd0

// @f4 0x1401c4fc0
namespace f4m_1401c4fc0 {
// FUN_1401c4fc0: per-bone callback that resolves an attach bone by name in the flattened bone tree and records
// its object and world transform; a missing bone is reported to the root.

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

extern const NiTransform DAT_145c08db0;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = NULL) : m_pObject(apObject) {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject) m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;
    void* m_spControllers;
    void* m_spExtra;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void HandleMissingAttachBone(NiAVObject* apBone, bool abWarn);

    void* m_pkParent;
    NiTransform m_local;
    NiTransform m_world;
    NiBound m_kWorldBound;
    NiTransform m_previousWorld;
    void* m_spCollisionObject;
    unsigned long long m_flags;
};

class NiNode : public NiAVObject {
public:
    void* m_pChildrenVTable;
    void* m_pChildrenBase;
    unsigned short m_usChildrenSize;
    unsigned short m_usChildrenESize;
    unsigned short m_usChildrenTSize;
    unsigned short m_usChildrenGrowBy;
    void* m_pExtraNodeData128;
    void* m_pExtraNodeData130;
    void* m_pExtraNodeData138;
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct BoneEntry {
        NiTransform m_local;
        NiTransform m_world;
        short m_sParentIndex;
        short m_sChildIndex;
        short m_sNextIndex;
        short m_sFlags;
        NiPointer<NiAVObject> m_spNode;
        BSFixedString m_name;
        void* m_pUserData;
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, class BSFlattenedBoneRef& arFoundBone);

    unsigned int m_uiNumBones;
    unsigned int m_uiBonePad;
    BoneEntry* m_pBones;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : spTree(NULL), iBoneIndex(-1) {}

    const NiTransform& GetWorldTransform() const {
        const NiTransform* pTransform = &DAT_145c08db0;
        if (spTree) {
            if (iBoneIndex >= 0) {
                const BSFlattenedBoneTree::BoneEntry& rEntry = spTree->m_pBones[iBoneIndex];
                pTransform = rEntry.m_spNode ? &rEntry.m_spNode->m_world : &rEntry.m_world;
            } else {
                pTransform = &spTree->m_world;
            }
        }
        return *pTransform;
    }

    NiPointer<BSFlattenedBoneTree> spTree;
    int iBoneIndex;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

struct BoneAttachData {
    void* m_pUnk00;
    void* m_pUnk08;
    BSTArray<NiAVObject*> m_kBoneObjects;
    BSTArray<const NiTransform*> m_kTransforms;
};

// The object the bones are looked up under (only its root is used here).
struct AttachBoneOwner {
    void* m_pUnk00;
    NiAVObject* m_pRoot;
};

struct AttachBoneClosure {
    AttachBoneOwner* m_pOwner;
    BoneAttachData** m_ppData;
    uint32_t* m_pIndex;
};

inline void SetBoneEntry(BoneAttachData* pData, uint32_t uiIndex, NiAVObject* pObj) {
    pData->m_kBoneObjects[uiIndex] = pObj;
    pData->m_kTransforms[uiIndex] = pObj ? &pObj->m_world : NULL;
}

// src: PC_PDB_2019 0x1401c4fc0
BSContainer::ForEachResult FUN_1401c4fc0(AttachBoneClosure* pThis, const NiPointer<NiAVObject>& apBone) {
    BSFlattenedBoneRef foundBone;
    if (BSFlattenedBoneTree::GetBoneByName(pThis->m_pOwner->m_pRoot, apBone->m_name, foundBone)) {
        if (foundBone.iBoneIndex < 0) {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, foundBone.spTree);
        } else {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, NULL);
            (*pThis->m_ppData)->m_kTransforms[*pThis->m_pIndex] = &foundBone.GetWorldTransform();
        }
    } else {
        if (NiAVObject* pRoot = pThis->m_pOwner->m_pRoot)
            pRoot->HandleMissingAttachBone(apBone, true);
    }
    ++(*pThis->m_pIndex);
    return BSContainer::CONTINUE;
}
}   // namespace f4m_1401c4fc0
