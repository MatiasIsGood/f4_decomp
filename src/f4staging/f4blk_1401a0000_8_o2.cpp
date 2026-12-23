// src/f4staging/f4blk_1401a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1401a8050
namespace f4m_1401a8050 {
struct Record_1401a8050
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int unk20;
    unsigned char flags;
};

bool FUN_1401a8050(const void*, const Record_1401a8050* record)
{
    return (record->flags & 7) != 0;
}
}   // namespace f4m_1401a8050

// @f4 0x1401a8060
namespace f4m_1401a8060 {
// addr: 0x1401a8060
// src: reasoned name

extern "C" bool FUN_1400828d0(void* a1, void* a2);

struct Obj_1401a8060
{
    char pad000[0x18];
    void* m_p18;
    char pad020[4];
    uint16_t m_w24;
};

struct Self_1401a8060
{
    char pad000[8];
    Obj_1401a8060* m_p8;
};

bool FUN_1401a8060(Self_1401a8060* self, Obj_1401a8060* a2)
{
    Obj_1401a8060* p = self->m_p8;
    if (p != a2)
    {
        if ((p->m_w24 & ~0x17) != (a2->m_w24 & ~0x17))
            return false;
        if (!FUN_1400828d0(p->m_p18, a2->m_p18))
            return true;
    }
    return false;
}
}   // namespace f4m_1401a8060

// @f4 0x1401a80b0
namespace f4m_1401a80b0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void* DAT_142c17538;
extern "C" void* DAT_142c17530;
extern "C" char DAT_1458d49b0;

struct Cls_1401a80b0 {
    virtual void FUN_1401a80b0_0(void* a, void* b);
};

extern "C" void FUN_1401a80b0(Cls_1401a80b0* self, void* a, void* b)
{
    EnterCriticalSection(&DAT_1458d49b0);
    self->FUN_1401a80b0_0(a, b);
    LeaveCriticalSection(&DAT_1458d49b0);
}
}   // namespace f4m_1401a80b0

// @f4 0x1401a8110
namespace f4m_1401a8110 {
struct Arg2;

struct Arg2
{
	char pad00[0x24];
	unsigned short u24;
};



void FUN_1401a8110(void*, void*, Arg2* apArg2)
{
	apArg2->u24 = apArg2->u24 & 0xfff0;
}
}   // namespace f4m_1401a8110

// @f4 0x1401a8130
namespace f4m_1401a8130 {
struct FUN_1401a8130_Target
{
    uint8_t  unk00[0x24];
    uint16_t flags; // 0x24
};

// Reasoned: sets or clears the configured flag bit on the target.
struct FUN_1401a8130_Setter
{
    void FUN_1401a8130(void* unused, FUN_1401a8130_Target* target) const;

    uint8_t  unk00[0x10];
    uint32_t bit; // 0x10
    bool     set; // 0x14
};

void FUN_1401a8130_Setter::FUN_1401a8130(void* unused, FUN_1401a8130_Target* target) const
{
    uint32_t b = bit;
    if (set)
        target->flags |= (uint16_t)(1 << b);
    else
        target->flags &= ~(uint16_t)(1 << b);
}
}   // namespace f4m_1401a8130

// @f4 0x1401a8160
namespace f4m_1401a8160 {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

extern void FUN_140086ec0(ExtraDataList* extra, float timeLeft);

class SetTimeLeftFunctor : public StackDataWriteFunctor
{
public:
    void FUN_1401a8160(TESBoundObject&, InventoryStack& stack);
private:
    float timeLeft;
};

void SetTimeLeftFunctor::FUN_1401a8160(TESBoundObject&, InventoryStack& stack)
{
    FUN_140086ec0(stack.extra, timeLeft);
}
}   // namespace f4m_1401a8160

// @f4 0x1401a8180
namespace f4m_1401a8180 {
struct FUN_1401a8180_Other
{
    uint8_t unk00[0x20];
    int32_t amount; // 0x20
};

// Reasoned: moves the other's amount (0x20) into this balance (0x10), never letting the total go negative.
struct FUN_1401a8180_Object
{
    void FUN_1401a8180(void* unused, FUN_1401a8180_Other* other);

    uint8_t unk00[0x10];
    int32_t balance; // 0x10
};

void FUN_1401a8180_Object::FUN_1401a8180(void* unused, FUN_1401a8180_Other* other)
{
    int32_t b = balance;
    int32_t total = other->amount + b;
    if (total < 0)
    {
        balance = b - total;
        other->amount = 0;
    }
    else
    {
        other->amount = total;
    }
}
}   // namespace f4m_1401a8180

// @f4 0x1401a84b0
namespace f4m_1401a84b0 {
class BGSInventoryItem;
bool FUN_1401a84b0(uint8_t *self,int64_t *a1,uint64_t a2,char a3, uint8_t *a5);
class BGSInventoryItem {
public:
    void MergeStacks();
};

extern int DAT_1438cce04;
extern uint8_t * DAT_145ac64f0;

struct RefHandle {
    int64_t object;
    RefHandle(int64_t aObject) : object(aObject) {
        if (object != 0) {
            _InterlockedIncrement((long *)(object + 8));
        }
    }
    RefHandle(const RefHandle &aOther);
    ~RefHandle();
};
void FUN_1401a8630(uint8_t *, RefHandle, uint8_t *);
void FUN_140d60120(uint8_t *, uint8_t *, uint8_t *);

bool FUN_1401a84b0(uint8_t *self,int64_t *a1,uint64_t a2,char a3, uint8_t *a5)
{
    char v1;
    bool v2;
    int64_t v3;

    v3 = *(int64_t *)(self + 8);
    do {
        if (v3 == 0) {
LAB_1401a84ff:
            v1 = (*(char (**)(int64_t *))(*a1 + 8))(a1);
            if (v1 != '\0') {
                v3 = *(int64_t *)(self + 8);
            }
            if (v3 != 0) {
LAB_1401a8515:
                FUN_1401a8630(self,RefHandle(v3),(uint8_t *)(a2));
                if ((a3 == '\0') && (((BGSInventoryItem *)(self))->MergeStacks(), *(int *)a5 != DAT_1438cce04)) {
                    FUN_140d60120(DAT_145ac64f0,a5,*(uint8_t **)self);
                }
                v2 = true;
            }
            else {
                v2 = false;
            }
            return v2;
        }
        v1 = (*(char (**)(int64_t *, int64_t))*a1)(a1,v3);
        if (v1 != '\0') {
            if (v3 != 0) goto LAB_1401a8515;
            goto LAB_1401a84ff;
        }
        v3 = *(int64_t *)(v3 + 0x10);
    } while(true);
}
}   // namespace f4m_1401a84b0

// @f4 0x1401a8580
namespace f4m_1401a8580 {
class TESObjectREFR;
class TESBoundObject;

extern const uint32_t DAT_1438cce04;    // invalid handle

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->m_uiRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->m_uiRefCount) == 0)
            delete pPtr;
    }
    T* pPtr;
};

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() { this->iBits = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& o) { this->iBits = o.iBits; }
    bool IsValid() const { return this->iBits != DAT_1438cce04; }
};

class TaskQueueInterface
{
public:
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, TESBoundObject* apObject);
};
extern TaskQueueInterface* DAT_145ac64f0;

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();
        volatile long m_uiRefCount;     // 0x08
        Stack* pNext;                   // 0x10
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareStackData(Stack* apStack);
    };

    class StackDataWriteFunctor
    {
    public:
        virtual ~StackDataWriteFunctor();
        bool bShouldSplitStacks;                // 0x08
        bool bTransferEquippedToSplitStack;     // 0x09
    };

    void MergeStacks();
protected:
    void WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> aspStack, StackDataWriteFunctor& arWriteFunc);
public:
    void MassWriteStackData(StackDataCompareFunctor& arCompareFunc, StackDataWriteFunctor& arWriteFunc, bool abManualMerge, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner);

    TESBoundObject* pObject;        // 0x00
    Stack* spStackData;             // 0x08
};

// src: PC_PDB_2019 0x1401a8580
void BGSInventoryItem::MassWriteStackData(StackDataCompareFunctor& arCompareFunc, StackDataWriteFunctor& arWriteFunc, bool abManualMerge, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner)
{
    if (!arWriteFunc.bShouldSplitStacks) {
        for (Stack* stack = spStackData; stack; stack = stack->pNext) {
            if (arCompareFunc.CompareStackData(stack))
                WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>(stack), arWriteFunc);
        }
        if (!abManualMerge) {
            MergeStacks();
            if (ahListOwner.IsValid())
                DAT_145ac64f0->QueueInventoryItemStackUpdated(ahListOwner, pObject);
        }
    }
}
}   // namespace f4m_1401a8580

// @f4 0x1401a8630
namespace f4m_1401a8630 {
class TESBoundObject;

class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment,
                 bool abAlignmentRequired) throw();
};
extern void FUN_141b0f450(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline void *AllocateFromHeap(unsigned __int64 aSize) throw() {
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  }
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980)
      ->Allocate(aSize, 0, false);
}

struct BSIntrusiveRefCounted {
  BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
  long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pPointer(0) {}
  BSTSmartPointer(T *apPointer) throw() : pPointer(apPointer) {
    if (pPointer) {
      _InterlockedIncrement(&pPointer->uiRefCount);
    }
  }
  BSTSmartPointer(const BSTSmartPointer &arRhs) throw()
      : pPointer(arRhs.pPointer) {
    if (pPointer) {
      _InterlockedIncrement(&pPointer->uiRefCount);
    }
  }
  ~BSTSmartPointer() throw() {
    T *pOld = pPointer;
    if (pOld) {
      if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
        delete pOld;
      }
    }
  }

  BSTSmartPointer &operator=(const BSTSmartPointer &arRhs) throw() {
    T *pNew = arRhs.pPointer;
    T *pOld = pPointer;
    if (pNew != pOld) {
      if (pNew) {
        _InterlockedIncrement(&pNew->uiRefCount);
      }
      pPointer = pNew;
      if (pOld) {
        if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
          delete pOld;
        }
      }
    }
    return *this;
  }

  BSTSmartPointer &operator=(T *apPointer) throw() {
    T *pOld = pPointer;
    if (apPointer != pOld) {
      if (apPointer) {
        _InterlockedIncrement(&apPointer->uiRefCount);
      }
      pPointer = apPointer;
      if (pOld) {
        if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
          delete pOld;
        }
      }
    }
    return *this;
  }

  T *get() const { return pPointer; }
  operator T *() const { return pPointer; }
  T *operator->() const { return pPointer; }

  T *pPointer;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
  ExtraDataList() throw();
  void *operator new(size_t aSize) throw() { return AllocateFromHeap(aSize); }
  void operator delete(void *) throw();
  void CopyList(const ExtraDataList *apCopy) throw();

  void *pExtraData[3];
  unsigned int uiWriterThread;
  volatile unsigned int uiLock;
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *) throw();
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *) throw();
extern CRITICAL_SECTION DAT_1458d49b0;

class BSCriticalSectionLock {
public:
  explicit BSCriticalSectionLock(CRITICAL_SECTION &arSection) throw()
      : pSection(&arSection) {
    EnterCriticalSection(pSection);
  }
  ~BSCriticalSectionLock() throw() { LeaveCriticalSection(pSection); }

  CRITICAL_SECTION *pSection;
};

class BGSInventoryItem {
public:
  class Stack : public BSIntrusiveRefCounted {
  public:
    Stack(ExtraDataList *apExtra, unsigned int auiCount,
          unsigned short ausFlags) throw()
        : spNextStack(0), spExtra(apExtra), uiCount(auiCount),
          usFlags(ausFlags) {}
    virtual ~Stack();

    void *operator new(size_t aSize) throw() { return AllocateFromHeap(aSize); }
    void operator delete(void *) throw();

  protected:
    void InsertStack(Stack *apNewStack) throw();
    friend class BGSInventoryItem;

  public:
    BSTSmartPointer<Stack> spNextStack;
    BSTSmartPointer<ExtraDataList> spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;
    void WriteData(TESBoundObject &arBaseObj, Stack &arStack) throw() {
      BSCriticalSectionLock lock(DAT_1458d49b0);
      WriteDataImpl(arBaseObj, arStack);
    }

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

protected:
  void WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spTargetStack,
                      StackDataWriteFunctor &arWriteFunc);

public:
  TESBoundObject *pObject;
  BSTSmartPointer<Stack> spStackData;
};

// src: PC_PDB_2019 0x1401a8630
void BGSInventoryItem::WriteStackData(
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spTargetStack,
    StackDataWriteFunctor &arWriteFunc) {
  if (spTargetStack) {
    const unsigned int uiCount = spTargetStack->uiCount;
    if (uiCount != 1 && arWriteFunc.bShouldSplitStacks) {
      spTargetStack->uiCount = uiCount - 1;
      BSTSmartPointer<Stack> spNewStack;
      ExtraDataList *pExtra = new ExtraDataList;
      pExtra->CopyList(spTargetStack->spExtra.pPointer);
      spNewStack = new Stack(pExtra, 1, spTargetStack->usFlags);
      if (arWriteFunc.bTransferEquippedToSplitStack) {
        spNewStack->usFlags |= spTargetStack->usFlags & 0x17;
        spTargetStack->usFlags &= ~0x17;
      }
      spTargetStack->InsertStack(spNewStack);
      spTargetStack = spNewStack;
    }
    arWriteFunc.WriteData(*pObject, *spTargetStack);
  }
}
}   // namespace f4m_1401a8630

// @f4 0x1401a89c0
namespace f4m_1401a89c0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
};

struct Member4_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	Member4_Object k4;
};

void FUN_1401a3480(void*, unsigned __int64);
void FUN_1401a3530(unsigned __int64);

Object* FUN_1401a89c0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = apArg1->u0;
	FUN_1401a3480(&apThis->k4, auiArg2);
	FUN_1401a3530(auiArg2);
	return apThis;
}
}   // namespace f4m_1401a89c0

// @f4 0x1401a8a00
namespace f4m_1401a8a00 {
struct Object;
struct Owner;
Owner* FUN_1401a8d90(Object* object);
void FUN_1401aaa20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401a8a00(Object* object)
{
    FUN_1401aaa20(FUN_1401a8d90(object), object);
}
}   // namespace f4m_1401a8a00

// @f4 0x1401a8a30
namespace f4m_1401a8a30 {
struct Object;
struct Owner;
Owner* FUN_1401a8d90(Object* object);
void FUN_1401aacc0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1401a8a30(Object* object)
{
    FUN_1401aacc0(FUN_1401a8d90(object), object);
}
}   // namespace f4m_1401a8a30

// @f4 0x1401a8a60
namespace f4m_1401a8a60 {
struct BGSInventoryItemEvent
{
    int m0; // +0x0
};

struct TableId
{
    int m0; // +0x0
};

struct Event
{
    int m0; // +0x0
    TableId mTable; // +0x4
};

void* FUN_1401a3480(void*, void*);
void FUN_1401a3530(void*);
void* FUN_1401a8d90();
void* FUN_1401aa620(void*, void*);

void FUN_1401a8a60(BGSInventoryItemEvent* apThis, void* arOwner)
{
    {
        TableId table;
        void* result = FUN_1401a3480(&table, arOwner);
        Event event;
        event.m0 = apThis->m0;
        FUN_1401a3480(&event.mTable, result);
        FUN_1401a3530(result);
        void* result4 = FUN_1401a8d90();
        FUN_1401aa620(result4, &event);
        FUN_1401a3530(&event.mTable);
    }
    FUN_1401a3530(arOwner);
}
}   // namespace f4m_1401a8a60

// @f4 0x1401a8b40
namespace f4m_1401a8b40 {
// addr: 0x1401a8b40
// src: reasoned name, lambda operator from the PC_PDB_2019 listing at 0x1401a8b40

class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;
class ExtraDataList;

extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c496c8[];

struct AllocatorFunctor_1401a8b40 {
    void* vtbl;
    void* allocator;
};

struct InstanceData_1401a8b40 {
    virtual void DeleteThis(unsigned int aFlags);
    long refCount;
};

struct ObjectInstance_1401a8b40 {
    ~ObjectInstance_1401a8b40() throw() {
        InstanceData_1401a8b40* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->refCount) == 0)
                data->DeleteThis(1);
        }
    }
    TESForm* pObject;
    InstanceData_1401a8b40* spInstanceData;
};

extern "C" uint32_t FUN_141b10d80(void* base, AllocatorFunctor_1401a8b40& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" TBO_InstanceData* FUN_14008a430(const ExtraDataList* extra) throw();
extern "C" void FUN_1402f7b50(ObjectInstance_1401a8b40* instance, TESForm* form, TBO_InstanceData* data) throw();
extern "C" const BGSEquipSlot* FUN_14013f6b0(const ObjectInstance_1401a8b40& instance, unsigned int slotIndex) throw();

struct EquipSlotArray_1401a8b40 {
    void* heap;
    const BGSEquipSlot** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

struct Lambda_1401a8b40 {
    TESForm** item;
    EquipSlotArray_1401a8b40* slots;
};

struct SlotFlags_1401a8b40 {
    uint32_t value;
};

struct Stack_1401a8b40 {
    char pad00[0x18];
    ExtraDataList* extra;
    char pad20[4];
    uint16_t flags;
};

int FUN_1401a8b40(Lambda_1401a8b40* self, Stack_1401a8b40* arStack)
{
    if (!(arStack->flags & 7))
        goto done;
    {
        TESForm* form = *self->item;
        ObjectInstance_1401a8b40 instance;
        FUN_1402f7b50(&instance, form, FUN_14008a430(arStack->extra));
        EquipSlotArray_1401a8b40* array = self->slots;
        SlotFlags_1401a8b40 flags = { (arStack->flags & 7) };
        for (uint32_t i = 0; i < 3; ++i) {
            if ((flags.value & (1 << i)) != 0) {
                const BGSEquipSlot* slot = FUN_14013f6b0(instance, i);
                AllocatorFunctor_1401a8b40 functor;
                functor.vtbl = DAT_142c49db8;
                functor.allocator = array;
                uint32_t index = FUN_141b10d80(&array->size, functor, array->capacity, sizeof(const BGSEquipSlot*));
                functor.vtbl = DAT_142c496c8;
                new (array->data + index) const BGSEquipSlot*(slot);
            }
        }
    }
done:
    return 1;
}
}   // namespace f4m_1401a8b40

// @f4 0x1401a8c70
namespace f4m_1401a8c70 {
// addr: 0x1401a8c70
// src: reasoned name, lambda operator from the PC_PDB_2019 listing at 0x1401a8c70

class BSScrapArrayAllocator;
class BGSEquipSlot;
class BGSObjectInstance;

extern "C" const BGSEquipSlot* FUN_14013f6b0(const BGSObjectInstance& aInstance, unsigned int aSlotIndex);

struct EquipSlotArray_1401a8c70 {
    void* heap;
    const BGSEquipSlot** data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

struct Lambda_1401a8c70 {
    EquipSlotArray_1401a8c70& slots;
    const BGSObjectInstance& instance;

    uint32_t FUN_1401a8c70(unsigned int aSlotIndex) const;
};

uint32_t Lambda_1401a8c70::FUN_1401a8c70(unsigned int aSlotIndex) const
{
    const BGSEquipSlot* slot = FUN_14013f6b0(instance, aSlotIndex);
    EquipSlotArray_1401a8c70& array = slots;
    uint32_t index = array.base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(&array)),
        array.capacity, sizeof(const BGSEquipSlot*));
    new (array.data + index) const BGSEquipSlot*(slot);
    return 1;
}
}   // namespace f4m_1401a8c70

// @f4 0x1401a8cf0
namespace f4m_1401a8cf0 {
uint8_t FUN_14008a700(void* source);

// FUN_1401a8cf0: stores a converted byte through the pointer held by the first argument and tells whether it is 0xfe.  src: reasoned name (placeholder kept)
int FUN_1401a8cf0(uint8_t** destination, void* source)
{
    **destination = FUN_14008a700(source);
    return **destination == 0xfe;
}
}   // namespace f4m_1401a8cf0

// @f4 0x1401a8d40
namespace f4m_1401a8d40 {
extern "C" int FUN_1401a8830(void* self, void* param);

struct FUN_1401a8d40_Struct {
    void** unk00;
    uint8_t* unk08;
    int* unk10;
};

struct FUN_1401a8d40_Arg {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int unk20;
};

extern "C" int FUN_1401a8d40(FUN_1401a8d40_Struct* self, FUN_1401a8d40_Arg* arg)
{
    void* inner = *self->unk00;
    int result = FUN_1401a8830(inner, *(void**)((uint8_t*)arg + 0x18));
    uint8_t* flag = self->unk08;
    if (*flag != 0) {
        result *= arg->unk20;
    }
    *self->unk10 += result;
    return 1;
}
}   // namespace f4m_1401a8d40

// @f4 0x1401a8d90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1401a8d90 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458d4a00;
extern uint32_t DAT_1458d4a58;
extern void FUN_142b59670();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1401a8d90()
{
    const uint32_t initialized = 1;
    if ((DAT_1458d4a58 & initialized) == 0) {
        DAT_1458d4a58 |= initialized;
        DAT_1458d4a00.Initialize();
        FUN_142936bcc(&FUN_142b59670);
    }
    return &DAT_1458d4a00;
}
}   // namespace f4m_1401a8d90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401a8e40
namespace f4m_1401a8e40 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401a8e40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401a8e40

// @f4 0x1401a8ec0
namespace f4m_1401a8ec0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401a8ec0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401a8ec0

// @f4 0x1401a8f40
namespace f4m_1401a8f40 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401a8f40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401a8f40

// @f4 0x1401a8fd0
namespace f4m_1401a8fd0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401a8fd0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401a8fd0

// @f4 0x1401a8ff0
namespace f4m_1401a8ff0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401a8ff0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401a8ff0
