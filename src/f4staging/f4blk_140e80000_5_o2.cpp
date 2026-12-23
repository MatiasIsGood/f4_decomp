// src/f4staging/f4blk_140e80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140e85020
namespace f4m_140e85020 {
// src: PC_PDB_2019 0x140e85020

class IKeywordFormBase;
class TESObjectWEAP;

class BSScrapArrayAllocator {
public:
    void* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
    uint32_t m_uiPad;
    void Deallocate();
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
};

struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

class BGSObjectInstance {
public:
    void* pObject;
    BSTSmartPointer<void> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

struct MiddleHighProcessData {
    char pad000[0x280];
    BSSpinLock kEquippedLock;
    char kEquippedItems[0x18];
};

struct AIProcess {
    char pad00[0x8];
    MiddleHighProcessData* pMiddleHigh;
};

class Actor {
public:
    char pad000[0x300];
    AIProcess* pCurrentProcess;
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const throw();
};

struct LambdaCapture {
    BSScrapArray<IKeywordFormBase const*>* arKeywordBaseA;
};

extern "C" bool FUN_141b10f40(void* self, BSTArrayBase::IAllocatorFunctor const& allocator, uint32_t capacity, uint32_t minCount, uint32_t itemSize) throw();
extern "C" bool FUN_140e89470(void* equippedItems, LambdaCapture const& lambda) throw();

namespace MiddleHighUtil {
    void AddItemToTargetKeywords(BGSObjectInstance const& arItem, BSScrapArray<IKeywordFormBase const*>& arKeywordBaseA) throw();
    void AddActorWeaponsToTargetKeywords(Actor const& arActor, BSScrapArray<IKeywordFormBase const*>& arKeywordBaseA) throw();
}

// src: PC_PDB_2019 0x140e85020
void MiddleHighUtil::AddActorWeaponsToTargetKeywords(Actor const& arActor, BSScrapArray<IKeywordFormBase const*>& arKeywordBaseA) throw()
{
    uint32_t needed = arKeywordBaseA.size + 2;
    if (needed > arKeywordBaseA.m_uiCapacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)&arKeywordBaseA);
        FUN_141b10f40((BSTArrayBase*)&arKeywordBaseA, functor, arKeywordBaseA.m_uiCapacity, needed, 8);
    }

    AIProcess* process = arActor.pCurrentProcess;
    uint32_t oldSize = arKeywordBaseA.size;

    {
        MiddleHighProcessData* mid = process->pMiddleHigh;
        LambdaCapture cap = { &arKeywordBaseA };
        BSAutoLock<BSSpinLock> lock(mid ? &mid->kEquippedLock : 0);
        MiddleHighProcessData* mid2 = process->pMiddleHigh;
        void* items = mid2 ? &mid2->kEquippedItems : 0;
        if (items) {
            FUN_140e89470(items, cap);
        }
    }

    if (arKeywordBaseA.size == oldSize) {
        AddItemToTargetKeywords(arActor.GetUnarmedWeapon(), arKeywordBaseA);
    }
}
}   // namespace f4m_140e85020

// @f4 0x140e85150
namespace f4m_140e85150 {
struct Object;

struct Object
{
	char pad00[0x49b];
	unsigned char u49b;
};

unsigned __int64 FUN_140dafed0(unsigned __int64);

void FUN_140e85150(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_140dafed0(auiArg1);
	unsigned __int64 v0 = r0;
	apThis->u49b = 0;
}
}   // namespace f4m_140e85150

// @f4 0x140e85180
namespace f4m_140e85180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x230];
    void* m230;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object4* m8;
    Object3* m10;
    Object2* m18;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, int);

void FUN_140e85180(Object* apArg1)
{
    Object2* value = (Object2*)apArg1->m230;
    if (value != 0)
    {
        do
        {
            Object2* cur = value;
            value = cur->m18;
            if (cur->m10 != 0)
            {
                Object3* ptr = cur->m10;
                long count0 = _InterlockedDecrement((long*)&ptr->m8);
                if (count0 == 0)
                {
                    ptr->vf1();
                }
            }
            if (cur->m8 != 0)
            {
                Object4* ptr2 = cur->m8;
                if (_InterlockedDecrement((long*)&ptr2->m8) == 0)
                {
                    ptr2->vf1();
                }
            }
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, cur, 0);
        } while (value != 0);
        apArg1->m230 = value;
        return;
    }
    apArg1->m230 = 0;
}
}   // namespace f4m_140e85180

// @f4 0x140e85250
namespace f4m_140e85250 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t*, int*);
void FUN_141b0f2e0(uint64_t*, void*, int);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

struct Element_140e85250 {
    BSTArrayHeapAllocator allocator;   
    uint32_t unk10;                    
    uint32_t unk14;                    
};

struct Owner_140e85250 {
    uint8_t unk00[0x400];              
    Element_140e85250* elements;       
};

void FUN_140e85250(Owner_140e85250* owner)
{
    if (owner->elements == 0)
        return;

    for (uint32_t i = 0; i < 0x9e; ++i) {
        Element_140e85250* elem = &owner->elements[i];
        if (elem->allocator.data != 0) {
            elem->allocator.Deallocate();
            elem->unk10 = 0;
        }
    }

    Element_140e85250* base = owner->elements;
    if (base != 0) {
        Element_140e85250* elem = base + 0x9e;
        for (int i = 0x9d; i >= 0; --i) {
            --elem;
            if (elem->allocator.data != 0) {
                elem->allocator.Deallocate();
                elem->unk10 = 0;
            }
            FUN_141b10fc0(&elem->unk10);
            FUN_141b11250(elem);
        }

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, base, 0);
    }
    owner->elements = 0;
}
}   // namespace f4m_140e85250

// @f4 0x140e85350
namespace f4m_140e85350 {
// A BSTArray: the heap block first, then the element count.  src: modding community (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140e85350();
};

// Frees the array's block and empties it.
template <class T>
void BSTArray<T>::FUN_140e85350()
{
    if (data) {
        Deallocate();
        size = 0;
    }
}

struct Element;
template class BSTArray<Element*>;
}   // namespace f4m_140e85350

// @f4 0x140e85380
namespace f4m_140e85380 {
extern "C" void FUN_140d09aa0(void* self, void* a, uint32_t b);
extern "C" void FUN_140d0a110(void* self, uint32_t count);
extern "C" void FUN_140e1ba50(void* self, void* writer);

struct Cls_140e85380 {
    Cls_140e85380* next;
    void* unk08;
    uint32_t unk10;
    uint8_t unk14[0x24];
    uint8_t unk38;
};

struct Writer_140e85380 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" uint32_t FUN_140e85380(Cls_140e85380* self, Writer_140e85380* writer)
{
    uint32_t count = 0;
    if (self != nullptr) {
        do {
            FUN_140d09aa0(writer, self->unk08, 0);
            uint32_t edi = writer->unk14 + 4;
            uint32_t r15d = self->unk10;
            if (edi > writer->capacity) {
                FUN_140d0a110(writer, edi);
            }
            uint32_t ecx = writer->unk14;
            uint8_t* rax = writer->data;
            *reinterpret_cast<uint32_t*>(rax + ecx) = r15d;
            writer->unk14 = edi;
            uint8_t r15b = self->unk38;
            ++edi;
            if (edi > writer->capacity) {
                FUN_140d0a110(writer, edi);
            }
            uint32_t r8d = writer->unk14;
            uint8_t* rdx = writer->data;
            *reinterpret_cast<uint8_t*>(rdx + r8d) = r15b;
            writer->unk14 = edi;
            FUN_140e1ba50(&self->unk10, writer);
            self = self->next;
            ++count;
        } while (self != nullptr);
    }
    return count;
}
}   // namespace f4m_140e85380

// @f4 0x140e85440
namespace f4m_140e85440 {
class BGSLoadFormBuffer;

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int formID);
};
class TESBoundObject : public TESForm {};

class BGSLoadGameBuffer {
public:
    bool LoadFormID(unsigned int& formID);
    void LoadDataEndian(void* data, unsigned int size, unsigned int endian);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

class ObjectEquipParams {
public:
    void LoadGame(BGSLoadFormBuffer* buffer);
    unsigned int formID;    // +0x00 in params (item +0x10)
    unsigned int count;     // +0x04
    unsigned __int64 unk08; // +0x08
    unsigned __int64 unk10; // +0x10
    unsigned int unk18;     // +0x18
    unsigned short unk1c;   // +0x1c
    char pad1e[2];
};

class QueuedItem {
public:
    QueuedItem* pNext;              // +0x00
    TESBoundObject* pObject;        // +0x08
    ObjectEquipParams EquipParams;  // +0x10 (0x20 bytes)
    unsigned __int64 spQueuedFiles; // +0x30
    bool bEquip;                    // +0x38
};

extern "C" void FUN_141b0f450(char* manager, int* state);

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_1436cb140;
extern char DAT_1436cecb8;

class MiddleHighUtil {
public:
    static void LoadQueuedItems(QueuedItem*& arpItem, unsigned int auiCount, BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140e85440
void MiddleHighUtil::LoadQueuedItems(QueuedItem*& arpItem, unsigned int auiCount, BGSLoadFormBuffer* apLoadGameBuffer)
{
    QueuedItem* head = arpItem;
    QueuedItem* item = head;

    if (auiCount != 0)
    {
        unsigned int remaining = auiCount;
        BGSLoadFormBuffer* buf = apLoadGameBuffer;
        do
        {
            --remaining;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

            QueuedItem* p = static_cast<QueuedItem*>(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(0x40, 0, false));
            if (p)
            {
                p->pNext = 0;
                p->pObject = 0;
                p->EquipParams.formID = 0xffffffff;
                p->EquipParams.count = 1;
                p->EquipParams.unk08 = 0;
                p->EquipParams.unk10 = 0;
                p->EquipParams.unk18 = 0x10000;
                p->EquipParams.unk1c = 0;
                p->spQueuedFiles = 0;
                p->bEquip = 0;
                item = p;
            }
            else
                item = 0;

            unsigned int formID = 0;
            buf->LoadFormID(formID);
            TESForm* form = TESForm::GetFormByNumericID(formID);
            item->pObject = static_cast<TESBoundObject*>(__RTDynamicCast(form, 0,
                &DAT_1436cb140, &DAT_1436cecb8, 0));
            buf->LoadDataEndian(&item->EquipParams, 4, 4);
            buf->LoadDataEndian(&item->bEquip, 1, 1);
            item->EquipParams.LoadGame(buf);
            item->pNext = head;
            head = item;
        } while (remaining != 0);
    }

    arpItem = head;
}
}   // namespace f4m_140e85440

// @f4 0x140e855a0
namespace f4m_140e855a0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();

class Payload_140e855a0
{
public:
    virtual void Destroy(uint32_t flags);

    char pad08[0x28];
    volatile long refCount;             // 0x30
};

struct Node_140e855a0
{
    Node_140e855a0* next;               // 0x00
    uint64_t pending;                   // 0x08
    char pad10[0x20];
    Payload_140e855a0* payload;         // 0x30
};

struct Source_140e855a0
{
    char pad00[0x28];
    char target[8];                     // 0x28
};

void* FUN_140d064c0(void* target) throw();
void FUN_140e85c20(Node_140e855a0* node, void* value) throw();

void FUN_140e855a0(Node_140e855a0** link, Source_140e855a0* source)
{
    Node_140e855a0* node = *link;
    while (node)
    {
        if (node->pending == 0)
        {
            *link = node->next;
            Payload_140e855a0* payload = node->payload;
            if (payload && AtomicDecrement(&payload->refCount) == 0)
                payload->Destroy(1);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(node, false);
        }
        else
        {
            FUN_140e85c20(node, FUN_140d064c0(source->target));
            link = &node->next;
        }
        node = *link;
    }
}
}   // namespace f4m_140e855a0

// @f4 0x140e85b00
namespace f4m_140e85b00 {
struct BSTArrayAllocatorFunctor_140e85b00 {
    void* m_o0;
    void* m_o8;
};

struct S1_140e85b00 {
    void* m_o0;
    void* m_o8;
};

struct S2_140e85b00 {
    uint8_t m_o0[8];
    void** m_o8;
    uint32_t m_o10;
    uint8_t m_o14[4];
    uint8_t m_o18;
};

extern void* DAT_142c49db8;
extern void* FUN_1401414d0(void*);
extern void* FUN_1401412e0(void*, void*);
extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

void FUN_140e85b00(S1_140e85b00* a1, S2_140e85b00* a2) {
    void* v1 = FUN_1401414d0(a1->m_o0);
    if (v1) {
        void* v2 = FUN_1401412e0(v1, a1->m_o8);
        if (v2) {
            void* v3 = (char*)v2 + 8;
            if (v3) {
                BSTArrayAllocatorFunctor_140e85b00 functor;
                functor.m_o0 = &DAT_142c49db8;
                functor.m_o8 = a2;
                uint32_t idx = FUN_141b10d80(&a2->m_o18, &functor, a2->m_o10, 8);
                if (idx != (uint32_t)-1) {
                    void** slot = &a2->m_o8[idx];
                    if (slot) {
                        *slot = v3;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140e85b00

// @f4 0x140e85ba0
namespace f4m_140e85ba0 {
extern "C" void FUN_140e85b00(void* self, void* obj, uint32_t val);

struct FUN_140e85ba0_Param {
    uint8_t unk00[0x38];
    uint32_t flags;
};

struct FUN_140e85ba0_Obj {
    uint8_t unk00[0x10];
    FUN_140e85ba0_Param* param;
};

extern "C" int FUN_140e85ba0(void* self, FUN_140e85ba0_Obj* obj)
{
    FUN_140e85ba0_Param* param = obj->param;
    uint32_t val = param->flags >> 2;
    if ((val & 1) != 0) {
        void* rdx_val = *(void**)self;
        FUN_140e85b00(obj, rdx_val, val);
    }
    return 1;
}
}   // namespace f4m_140e85ba0

// @f4 0x140e85c20
namespace f4m_140e85c20 {
extern void *AllocateDefaultAlignedBytes(unsigned __int64 size) throw();

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY priority, QueuedFile *parent, bool queued) throw();
  virtual ~QueuedFile() throw();
  void QueueMe() throw();
  static void *operator new(unsigned __int64 size) { return AllocateDefaultAlignedBytes(size); }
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
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  T *operator->() const { return ptr; }
  BSTSmartPointer &operator=(T *next) {
    if (ptr != next) {
      T *old = ptr;
      if (next)
        _InterlockedIncrement(&next->refCount);
      ptr = next;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

class TESModel {
public:
  char data[8];
};

struct BSModelDB {
  struct DBTraits {
    struct ArgsType {
      int lod;
      unsigned loadLevel;
      unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1,
          createFadeNode : 1, loadTextures : 1;
      ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false,
               bool aErrorMarker = true, bool aProcess = true, bool aFade = false, bool aTextures = true)
          : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen),
            useErrorMarker(aErrorMarker), performProcess(aProcess), createFadeNode(aFade),
            loadTextures(aTextures) {}
    };
  };
};

namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {
public:
  void AddRequest(TESModel *apTESModel, const BSModelDB::DBTraits::ArgsType &arArgs) throw();
};
} // namespace TESModelDB

template <class T> class BSAutoQueuedResourceCollection {
public:
  explicit BSAutoQueuedResourceCollection(QueuedFile *aParent, unsigned priority)
      : spHandles(), parent(aParent), flags(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spHandles.ptr)
      spHandles.ptr->QueueMe();
  }
  T &operator*() throw();
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->() throw();
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spHandles;
  QueuedFile *parent;
  unsigned flags;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles {};
} // namespace AnimationSystemUtils
typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> ModelQueue;
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {};
class TESRace;
class Actor : public TESObjectREFR {
public:
  char actorData[0x418 - sizeof(TESForm)];
  TESRace *pRace;
};
class BGSObjectInstanceExtra;
class ExtraDataList;
class BGSInventoryItem;
class TESObjectARMA;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
struct RangedData {
  TESBoundObject *pOverrideProjectile;
};
class WeaponInstanceData : public TBO_InstanceData {
public:
  char weaponSettings[0x98 - sizeof(TBO_InstanceData)];
  RangedData *pRangedData;
};
class TESObjectWEAP : public TESBoundObject {
public:
  char weaponComponents[0x198 - sizeof(TESBoundObject)];
  TESBoundObject *GetOverrideProjectile(const WeaponInstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData->pOverrideProjectile;
    if (WeaponData.pRangedData)
      return WeaponData.pRangedData->pOverrideProjectile;
    return 0;
  }
  WeaponInstanceData WeaponData;
};
class TESAmmo : public TESBoundObject {
public:
  char ammoComponents[0x160 - sizeof(TESBoundObject)];
  TESBoundObject *pProjectile;
};
class TESObjectARMO : public TESBoundObject {
public:
  char armorComponents[0x2a8 - sizeof(TESBoundObject)];
  struct Addon {
    unsigned short index;
    TESObjectARMA *pArmorAddon;
  } *addons;
  unsigned capacity;
  unsigned allocationState;
  unsigned count;
};
namespace ModelLoader {
class BoundObjectInfo {
public:
  TESModel *model;
  int eLODFadeMult;
  bool bUseFirstPersonModelIfAvailable;
  BoundObjectInfo(TESBoundObject *, TESObjectREFR *, bool) throw();
};
} // namespace ModelLoader
extern Actor *DAT_1459d6fd0;
extern BGSInventoryItem const *FUN_1403fdf70(TESObjectREFR const *, TESBoundObject const *) throw();
extern ExtraDataList *FUN_1401a6e50(BGSInventoryItem const *, unsigned) throw();
extern BGSObjectInstanceExtra *FUN_1400436a0(ExtraDataList const *, unsigned char) throw();
extern TBO_InstanceData *FUN_14008a430(ExtraDataList const *) throw();
extern bool FUN_14032eb00(TESObjectARMA *, TESRace *) throw();
extern int FUN_140d74610(Actor const *) throw();
extern TESModel *FUN_14032f090(TESObjectARMA *, int) throw();
extern unsigned FUN_14003b9e0(BGSObjectInstanceExtra const *, TESModelDB::TESQueuedHandles &,
                              BSModelDB::DBTraits::ArgsType &, bool) throw();
class QueuedItem {
public:
  QueuedItem *pNext;
  TESBoundObject *pObject;
  struct {
    unsigned uiStackID;
    char equipState[28];
  } EquipParams;
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spQueuedFiles;
  bool bEquip;
  bool QueueFiles(Actor *) throw();
};
// src: PC_PDB_2019 0x140e85c20
bool QueuedItem::QueueFiles(Actor *apActor) throw() {
  if (!apActor || !pObject || !bEquip)
    return false;
  int type = pObject->cFormType;
  if (type != 29 && type != 34 && type != 43 && type != 44)
    return false;
  IO_TASK_PRIORITY priority = static_cast<IO_TASK_PRIORITY>(apActor != DAT_1459d6fd0);
  spQueuedFiles = new QueuedFile(priority, 0, true);
  ModelQueue queued(spQueuedFiles.ptr, priority);
  ModelLoader::BoundObjectInfo info(pObject, apActor, false);
  BSModelDB::DBTraits::ArgsType args(info.eLODFadeMult);
  const BGSInventoryItem *item = FUN_1403fdf70(apActor, pObject);
  BGSObjectInstanceExtra *extra = 0;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerGamebryoRefCount> instance;
  if (item) {
    ExtraDataList *list = FUN_1401a6e50(item, EquipParams.uiStackID);
    extra = list ? FUN_1400436a0(list, 0x35) : 0;
    if (list)
      instance = FUN_14008a430(list);
  }
  TESBoundObject *object = pObject;
  if (object->cFormType == 34) {
    queued->AddRequest(info.model, args);
  } else if (object->cFormType == 43) {
    args.createFadeNode = true;
    queued->AddRequest(info.model, args);
    TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(pObject);
    WeaponInstanceData *data = static_cast<WeaponInstanceData *>(instance.ptr);
    if (TESBoundObject *projectile = weapon->GetOverrideProjectile(data)) {
      ModelLoader::BoundObjectInfo projinfo(projectile, apActor, false);
      queued->AddRequest(info.model, args);
    }
  } else if (object->cFormType == 44) {
    queued->AddRequest(info.model, args);
    TESBoundObject *projectile = static_cast<TESAmmo *>(pObject)->pProjectile;
    if (projectile) {
      ModelLoader::BoundObjectInfo projinfo(projectile, apActor, false);
      queued->AddRequest(info.model, args);
    }
  } else {
    TESRace *race = apActor->pRace;
    BSModelDB::DBTraits::ArgsType armorargs(info.eLODFadeMult, 0, false);
    TESObjectARMO *armor = static_cast<TESObjectARMO *>(object);
    for (unsigned i = 0; i < armor->count; ++i) {
      TESObjectARMA *addon = armor->addons[i].pArmorAddon;
      if (FUN_14032eb00(addon, race))
        queued->AddRequest(FUN_14032f090(addon, FUN_140d74610(apActor)), armorargs);
    }
  }
  if (extra)
    FUN_14003b9e0(extra, *queued, args, apActor == DAT_1459d6fd0);
  return true;
}
}   // namespace f4m_140e85c20

// @f4 0x140e85fb0
namespace f4m_140e85fb0 {
struct Arg1;

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x28];
	Member28_Arg1 k28;
};

unsigned __int64 FUN_140d064c0(void*);
void FUN_140e85c20(unsigned __int64, unsigned __int64);

void FUN_140e85fb0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_140d064c0(&apArg1->k28);
	FUN_140e85c20(auiArg0, r0);
}
}   // namespace f4m_140e85fb0

// @f4 0x140e85fe0
namespace f4m_140e85fe0 {
// Grows the writer's buffer to hold at least the requested size.  src: reasoned name
extern "C" void FUN_140d0a110(void* writer, uint32_t size);

// Begins the nested value written from the object's pointer at 0x08.  src: reasoned name
extern "C" void FUN_140d09aa0(void* writer, void* value, void* unused);

// Finishes the value written from the object's dword at 0x10.  src: reasoned name
extern "C" void FUN_140e1ba50(void* value, void* writer);

// A byte buffer with a write cursor: data at 0x08, capacity at 0x10, position at 0x14.  src: reasoned name
struct Writer {
    char pad00[8];
    uint8_t* data;       // 0x08
    uint32_t capacity;   // 0x10
    uint32_t position;   // 0x14

    void AppendU32(uint32_t value)
    {
        uint32_t next = position + 4;
        if (next > capacity)
            FUN_140d0a110(this, next);
        *(uint32_t*)(data + position) = value;
        position = next;
    }

    void AppendU8(uint8_t value)
    {
        uint32_t next = position + 1;
        if (next > capacity)
            FUN_140d0a110(this, next);
        *(data + position) = value;
        position = next;
    }
};

// The serialized object: a pointer at 0x08, a dword at 0x10 and a byte at 0x38.  src: reasoned name
struct SerializedObject {
    char pad00[8];
    void* field08;       // 0x08
    uint32_t field10;    // 0x10
    char pad14[0x24];    // 0x14
    uint8_t field38;     // 0x38
};

// Writes the object's nested value, its dword and its byte into the writer.  src: reasoned name
void SerializeObject(SerializedObject* self, Writer* writer)
{
    FUN_140d09aa0(writer, self->field08, NULL);
    writer->AppendU32(self->field10);
    writer->AppendU8(self->field38);
    FUN_140e1ba50(&self->field10, writer);
}
}   // namespace f4m_140e85fe0
