// src/f4staging/f4blk_141280000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include <float.h>

// @f4 0x14128d350
namespace f4m_14128d350 {
enum ENUM_FORM_ID
{
};

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

    void* __vftable;
    uint64_t pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iFormFlags2;
    uint8_t cFormType;
};

class TESBoundObject;
class TESObjectREFR;

class TESBoundObject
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
    virtual void UnClone3D(TESObjectREFR* apRequester);
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer();

    T* pObject;
};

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
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void SetObjectReference(TESBoundObject* apObject);

    void SetExtra(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        uint32_t uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class NiNode;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& aspObject);
};

class Main
{
public:
    static void ForceUpgradeTextures(NiAVObject* apObject, bool abForce, bool abWait);
};

class VatsEffectControl
{
public:
    static void ClearTargets();
};

struct BaseLoadedInventoryModel
{
    TESForm* pItem;
    uint64_t unk08;
    NiPointer<NiAVObject> spModel;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// stand-in for the BSTInterpolator member at +0x40
struct LocationRotationInterpStandIn
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
    LocationRotationInterpStandIn LocationRotationInterp;
    NiNode* pLightOffsetNode;
    uint64_t ItemHash;
    void* pRenderCamera;
};

struct NiPoint2 { float x, y; };
struct NiMatrix3 { float entry[3][4]; };
struct NiQuaternion { float w, x, y, z; };

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class Inventory3DManager : public BSInputEventUser
{
protected:
    void UnloadModel(LoadedInventoryModel& aLoadedModel);
    TESBoundObject* GetBoundObj(TESForm* apForm) const;

public:

    uint8_t ucFlags;
    NiPoint3 ModelPosition;
    float ModelScale;
    uint32_t unk24;
    uint64_t unk28;
    void* LoadedModelsA_pBuffer;
    uint32_t LoadedModelsA_uiCapacity;
    uint32_t unk3c;
    uint32_t LoadedModelsA_uiSize;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    void* spLoadTask;
    TESObjectREFR* pTempRef;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spOriginalExtra;
};

static_assert(offsetof(Inventory3DManager, pTempRef) == 0xb0, "layout");
static_assert(offsetof(Inventory3DManager, spOriginalExtra) == 0xb8, "layout");
static_assert(offsetof(LoadedInventoryModel, pLightOffsetNode) == 0x88, "layout");
static_assert(sizeof(LoadedInventoryModel) == 0xa0, "layout");

// src: PC_PDB_2019 0x14128d350
void Inventory3DManager::UnloadModel(LoadedInventoryModel& aLoadedModel)
{
    TESBoundObject* pObj = GetBoundObj(aLoadedModel.pItem);
    if (pObj) {
        ENUM_FORM_ID eType = aLoadedModel.pItem->GetFormType();
        if (eType == ENUM_FORM_ID(0x19) || eType == ENUM_FORM_ID(0x7b) || eType == ENUM_FORM_ID(0x15)) {
            pObj->UnClone3D(0);
        } else if (eType != ENUM_FORM_ID(0x1e)) {
            pTempRef->SetObjectReference(pObj);
            TESObjectREFR** ppRef = &pTempRef;
            (*ppRef)->SetExtra(spOriginalExtra);
            pObj->UnClone3D(pTempRef);
        }
    }
    if (pTempRef)
        VatsEffectControl::ClearTargets();
    Main::ForceUpgradeTextures(aLoadedModel.spModel, true, false);
    NiObjectGarbage::Add(NiPointer<NiRefObject>(aLoadedModel.spModel));
    aLoadedModel.spModel = 0;
    aLoadedModel.pLightOffsetNode = 0;
}
}   // namespace f4m_14128d350

// @f4 0x14128d460
namespace f4m_14128d460 {
class NiNode;
class NiUpdateData;
class NiAVObject {
public:
  struct Methods {
    void *other[4];
    NiNode *(*IsNode)(NiAVObject *);
    void *slots[46];
    void *nodeSlots[7];
    void (*AttachChild)(NiNode *, NiAVObject *, bool);
    void *remaining[2];
    void (*DetachChild)(NiNode *, NiAVObject *);
  };
  Methods *methods;
  void Update(NiUpdateData &);
};
class NiNode : public NiAVObject {
public:
};

class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

class ScrapHeap;
class MemoryManager {
  friend MemoryManager &GetMemoryManager();

protected:
  static void UpdateInitState(char *apInstanceBuffer,
                              unsigned int *apuiInitFence);

public:
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

struct Entry {
  NiAVObject *key;
  NiNode *value;
  Entry *next;
};
extern Entry DAT_143808004;
extern void FUN_141293590(void *table);

struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  ~ScatterBase() { FUN_141293590(this); }
};
struct ScatterTable {
  void *pad00;
  ScatterBase table;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Closure {
  ScatterTable &objsToIgnore;
};

class TESForm;
struct LoadedInventoryModel {
  TESForm *spItemBase;
  void *pModelObj;
  NiAVObject *spModel;
  char renderState[136];
};
struct LoadedModels : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned GetSize() const { return size; }
  LoadedInventoryModel &operator[](unsigned i) const {
    return static_cast<LoadedInventoryModel *>(data)[i];
  }
  LoadedInventoryModel &back() const { return (*this)[GetSize() - 1]; }
};
class Inventory3DManager {
  char displayState[48];
  LoadedModels LoadedModelsA;

protected:
  void SetupItemForDisplay(TESForm *apItemBase);
};
struct BoundsVisitor {
  float &horizontalBoundSqr, &minZ, &maxZ;
};
extern void FUN_141292730(NiAVObject *, Closure &);
extern void FUN_1412928d0(NiAVObject *, BoundsVisitor &);

// src: PC_PDB_2019 0x14128d460
void Inventory3DManager::SetupItemForDisplay(TESForm *apItemBase) {
  if (LoadedModelsA.size <= 0)
    return;
  NiAVObject *model = LoadedModelsA.back().spModel;
  if (model && apItemBase) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.capacity = 0;
    objsToIgnore.table.freeList = 0;
    objsToIgnore.table.freeCount = 0;
    objsToIgnore.table.sentinel = &DAT_143808004;
    objsToIgnore.table.allocator = GetMemoryManager().GetThreadScrapHeap();
    objsToIgnore.table.entries = 0;
    ScatterBase &t = objsToIgnore.table;
    if (model->methods->IsNode(model)) {
      Closure fn = {objsToIgnore};
      FUN_141292730(model, fn);
      Entry *first = 0, *bound = 0;
      if (t.entries) {
        bound = t.entries + t.capacity;
        first = Seek(t.entries, bound);
      }
      Cursor iter;
      iter.p = first;
      iter.limit = bound;
      Entry *limit = iter.limit;
      Entry *end = t.entries ? t.entries + t.capacity : 0;
      for (; iter.p != end;) {
        iter.p->value->methods->DetachChild(iter.p->value, iter.p->key);
        do {
          ++iter.p;
        } while (IsEmpty(iter.p, limit));
      }
    }
    NiUpdateData updateData;
    model->Update(updateData);
    float horizontalBoundSqr = 0, minZ = FLT_MAX, maxZ = -FLT_MAX;
    BoundsVisitor visitor = {horizontalBoundSqr, minZ, maxZ};
    FUN_1412928d0(model, visitor);
    Entry *first2 = 0, *bound2 = 0;
    if (t.entries) {
      bound2 = t.entries + t.capacity;
      first2 = Seek(t.entries, bound2);
    }
    Cursor iter2;
    iter2.p = first2;
    iter2.limit = bound2;
    Entry *limit2 = iter2.limit;
    Entry *end2 = t.entries ? t.entries + t.capacity : 0;
    for (; iter2.p != end2;) {
      iter2.p->value->methods->AttachChild(iter2.p->value, iter2.p->key, true);
      do {
        ++iter2.p;
      } while (IsEmpty(iter2.p, limit2));
    }
    model->Update(updateData);
  }
}
}   // namespace f4m_14128d460
