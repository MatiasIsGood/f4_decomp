// src/f4staging/f4blk_1401a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401a7190
namespace f4m_1401a7190 {
// addr: 0x1401a7190
// src: reasoned; PC_PDB_2019 0x1401a7190
// BGSInventoryItem::GetQuickkeyIndex

struct ExtraDataList_1401a7190 {
    // ExtraDataList::GetQuickkeyIndex
    char FUN_14008a700() const;
};

struct Stack_1401a7190 {
    void* pad00;
    void* pad08;
    Stack_1401a7190* nextStack;
    ExtraDataList_1401a7190* spExtra;
};

struct BGSInventoryItem_1401a7190 {
    void* pObject;
    Stack_1401a7190* spStackData;

    char FUN_1401a7190(unsigned int auiStackID) const;
};

char BGSInventoryItem_1401a7190::FUN_1401a7190(unsigned int auiStackID) const
{
    char cIndex = (char)0xfe;
    if (auiStackID == 0xffffffff) {
        Stack_1401a7190* pStack = spStackData;
        while (pStack) {
            cIndex = pStack->spExtra->FUN_14008a700();
            pStack = pStack->nextStack;
            if (cIndex == (char)0xfe) continue;
            break;
        }
    } else {
        Stack_1401a7190* pStack = spStackData;
        while (pStack) {
            if (auiStackID-- == 0) break;
            pStack = pStack->nextStack;
        }
        if (pStack) cIndex = pStack->spExtra->FUN_14008a700();
    }
    return cIndex;
}
}   // namespace f4m_1401a7190

// @f4 0x1401a7210
namespace f4m_1401a7210 {
struct Node {
    void* vtbl;
    long refCount;              // +0x08
    Node* next;                 // +0x10
};
struct List {
    __int64 owner;              // +0x00
    Node* head;                 // +0x08
};

struct Visitor;
struct VisitorVtbl {
    bool (*Match)(Visitor*, Node*);
    bool (*Fallback)(Visitor*);
};
struct Visitor { const VisitorVtbl* vtbl; int id; };

struct Applier;
struct ApplierVtbl { void (*Apply)(Applier*, __int64, Node*); };
struct Applier {
    const ApplierVtbl* vtbl;
    bool done;                  // +0x08
    bool skipped;               // +0x09
    char pad[6];
    unsigned char arg;          // +0x10
};

struct Frame { Visitor vis; Applier ap; };

extern void (*g_142c17530)(void*);
extern void (*g_142c17538)(void*);
extern const VisitorVtbl g_142c5c928;
extern const ApplierVtbl g_142c5cb50;
extern int g_1438cce04;
extern unsigned char g_1458d49b0[];
extern __int64 g_145ac64f0;
__int64 FUN_1401a7ca0(List*);
void FUN_1401a8630(List*, Node**, Applier*);
__int64 FUN_140d60120(__int64, int*, __int64);

void FUN_1401a7210(List* self, int id, unsigned char arg)
{
    Frame f;
    f.ap.done = false;
    f.ap.skipped = false;
    f.ap.arg = arg;
    f.ap.vtbl = &g_142c5cb50;
    if (id == -1) {
        for (Node* n = self->head; n; n = n->next) {
            __int64 owner = self->owner;
            g_142c17538(g_1458d49b0);
            f.ap.vtbl->Apply(&f.ap, owner, n);
            g_142c17530(g_1458d49b0);
        }
        FUN_1401a7ca0(self);
        return;
    }
    Node* n = self->head;
    f.vis.id = id;
    f.vis.vtbl = &g_142c5c928;
    int stamp = g_1438cce04;
    for (; n; n = n->next) {
        if (f.vis.vtbl->Match(&f.vis, n))
            break;
    }
    if (!n) {
        if (f.vis.vtbl->Fallback(&f.vis))
            n = self->head;
        if (!n)
            return;
    }
    Node* held = n;
    if (held)
        _InterlockedIncrement(&held->refCount);
    FUN_1401a8630(self, &held, &f.ap);
    FUN_1401a7ca0(self);
    if (stamp != g_1438cce04)
        FUN_140d60120(g_145ac64f0, &stamp, self->owner);
}
}   // namespace f4m_1401a7210

// @f4 0x1401a7370
namespace f4m_1401a7370 {
class TESBoundObject;
class TESObjectREFR;

struct BSIntrusiveRefCounted {
  long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pPointer(0) {}
  BSTSmartPointer(T *apPointer) : pPointer(apPointer) {
    if (pPointer)
      _InterlockedIncrement(&pPointer->uiRefCount);
  }
  BSTSmartPointer(const BSTSmartPointer &arRhs) : pPointer(arRhs.pPointer) {
    if (pPointer)
      _InterlockedIncrement(&pPointer->uiRefCount);
  }
  ~BSTSmartPointer() {
    T *pOld = pPointer;
    if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
      delete pOld;
  }
  T *pPointer;
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : value(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : value(other.value) {}
  unsigned value;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) : H(other) {}
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

class TaskQueueInterface {
public:
  void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR> &ahOwner, TESBoundObject *apObject);
};
extern TaskQueueInterface *DAT_145ac64f0;

class BGSInventoryItem {
public:
  class Stack : public BSIntrusiveRefCounted {
  public:
    virtual ~Stack();
    BSTSmartPointer<Stack> spNextStack;
  };

  class StackDataCompareFunctor {
  public:
    virtual bool CompareData(const Stack &arStack) = 0;
    virtual bool UseDefaultStackIfNoMatch() const { return false; }
  };

  class CheckStackIDFunctor : public StackDataCompareFunctor {
  public:
    CheckStackIDFunctor(unsigned auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
    virtual bool CompareData(const Stack &) { return uiTargetIndex-- == 0; }
    unsigned uiTargetIndex;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;
    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  void ToggleFavorite(unsigned auiStackID);
  void MergeStacks();

protected:
  void WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spTargetStack,
                      StackDataWriteFunctor &arWriteFunc);

private:
  __forceinline bool ModifyStackData(StackDataCompareFunctor &arCompareFunc, StackDataWriteFunctor &arWriteFunc,
                                     bool abManualMerge, BSPointerHandle<TESObjectREFR> ahListOwner) {
    Stack *pStack = spStackData.pPointer;
    for (; pStack; pStack = pStack->spNextStack.pPointer) {
      if (arCompareFunc.CompareData(*pStack))
        break;
    }
    if (!pStack && arCompareFunc.UseDefaultStackIfNoMatch())
      pStack = spStackData.pPointer;
    if (!pStack)
      return false;
    WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>(pStack), arWriteFunc);
    if (!abManualMerge) {
      MergeStacks();
      if (ahListOwner.value != DAT_1438cce04.value)
        DAT_145ac64f0->QueueInventoryItemStackUpdated(ahListOwner, pObject);
    }
    return true;
  }

public:
  TESBoundObject *pObject;
  BSTSmartPointer<Stack> spStackData;
};

class IsFavoriteFunctor : public BGSInventoryItem::StackDataCompareFunctor {
public:
  IsFavoriteFunctor(unsigned auiStackID) : uiStackID(auiStackID) {}
  virtual bool CompareData(const BGSInventoryItem::Stack &arStack);
  unsigned uiStackID;
};

class RemoveFavoriteFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
  RemoveFavoriteFunctor() {
    bShouldSplitStacks = false;
    bTransferEquippedToSplitStack = false;
  }
  virtual void WriteDataImpl(TESBoundObject &arBaseObj, BGSInventoryItem::Stack &arStack);
};

class SetFavoriteFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
  SetFavoriteFunctor(unsigned char aucQuickkey) {
    bShouldSplitStacks = false;
    bTransferEquippedToSplitStack = false;
    ucQuickkey = aucQuickkey;
  }
  virtual void WriteDataImpl(TESBoundObject &arBaseObj, BGSInventoryItem::Stack &arStack);
  unsigned char ucQuickkey;
};

// src: PC_PDB_2019 0x1401a7370
void BGSInventoryItem::ToggleFavorite(unsigned auiStackID) {
  IsFavoriteFunctor comparitor(auiStackID);
  RemoveFavoriteFunctor writeControl;
  if (!ModifyStackData(comparitor, writeControl, false, DAT_1438cce04)) {
    CheckStackIDFunctor checkStack(auiStackID);
    SetFavoriteFunctor setQuickkey(0xff);
    ModifyStackData(checkStack, setQuickkey, false, DAT_1438cce04);
  }
}
}   // namespace f4m_1401a7370

// @f4 0x1401a74f0
namespace f4m_1401a74f0 {
int FUN_1401a8830(uint64_t, uint64_t);

static inline bool HasStack(uint64_t p, uint64_t q)
{
    return p != 0 && q != 0;
}

int FUN_1401a74f0(uint64_t* a1, uint8_t a2)
{
    uint64_t l2 = a1[1];
    uint8_t scale = a2;
    uint64_t* p = a1;
    int i3 = 0;
    while (HasStack(l2, l2))
    {
        int i1 = FUN_1401a8830(p[0], *(uint64_t*)(l2 + 0x18));
        if (scale != 0)
        {
            i1 = i1 * *(int32_t*)(l2 + 0x20);
        }
        l2 = *(uint64_t*)(l2 + 0x10);
        i3 = i3 + i1;
    }
    return i3;
}
}   // namespace f4m_1401a74f0

// @f4 0x1401a7550
namespace f4m_1401a7550 {
// src: PC_PDB_2019 0x1401a7550

class TESBoundObject;
class ExtraDataList;

namespace BGSInventoryItemUtils {
    int GetInventoryValue(TESBoundObject* pObject, const ExtraDataList& rExtraData);
}

class BGSInventoryItem {
public:
    class Stack {
    public:
        unsigned int uiFlags;         // 0x00
        unsigned int uiPad04;         // 0x04
        unsigned long long ullPad08;  // 0x08
        Stack* pNext;                 // 0x10
        ExtraDataList* pExtraData;    // 0x18
        unsigned int uiCount;         // 0x20
        unsigned int uiPad24;         // 0x24
    };

    TESBoundObject* pObject;  // 0x00
    Stack* pStackData;        // 0x08 (raw pointer held by spStackData)

    int GetInventoryValue(unsigned int auiStackID, bool abScale) const;
};

int BGSInventoryItem::GetInventoryValue(unsigned int auiStackID, bool abScale) const
{
    int iValue = 0;
    const Stack* pStack = pStackData;
    while (pStack && auiStackID--)
        pStack = pStack->pNext;
    if (pStack)
    {
        iValue = BGSInventoryItemUtils::GetInventoryValue(pObject, *pStack->pExtraData);
        if (abScale)
            iValue *= (int)pStack->uiCount;
    }
    return iValue;
}
}   // namespace f4m_1401a7550

// @f4 0x1401a75c0
namespace f4m_1401a75c0 {
struct Node {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    Node* next;
    unsigned __int64 payload;
};
struct Ctx { unsigned __int64 unk00; Node* head; };
extern "C" unsigned __int64 FUN_14008afa0(unsigned __int64 arg);

unsigned __int64 FUN_1401a75c0(Ctx* ctx) {
    Node* node = ctx->head;
    unsigned __int64 result = 0;
loop_head:
    if (!node) goto done;
    result = FUN_14008afa0(node->payload);
    node = node->next;
    if (!result) goto loop_head;
done:
    return result;
}
}   // namespace f4m_1401a75c0

// @f4 0x1401a7600
namespace f4m_1401a7600 {
class TESForm;
class TESBoundObject;

class ExtraDataList {
public:
    TESForm* GetOwner() const;
};

namespace BGSInventoryItemUtils {
    int GetInventoryValue(TESBoundObject* apObject, ExtraDataList const& arExtra);
}

class BGSInventoryItem {
public:
    struct Stack {
        uint64_t unk00;
        uint64_t unk08;
        Stack* pNextStack;
        ExtraDataList* pExtra;
        uint32_t uiCount;
    };

    unsigned int GetStealValue(TESForm* apOwner, unsigned int auiStackID, int aiAmountToTake, bool abDefaultStolen) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: PC_PDB_2019 0x1401a7600
unsigned int BGSInventoryItem::GetStealValue(TESForm* apOwner, unsigned int auiStackID, int aiAmountToTake, bool abDefaultStolen) const
{
    unsigned int uiValue = 0;
    Stack* pStack = spStackData;
    while (pStack && auiStackID-- != 0) {
        pStack = pStack->pNextStack;
    }
    if (pStack) {
        uiValue = BGSInventoryItemUtils::GetInventoryValue(pObject, *pStack->pExtra);
    }

    pStack = spStackData;
    int iRemaining = aiAmountToTake;
    unsigned int uiTotal = 0;
    do {
        if (!pStack) {
            break;
        }
        TESForm* pOwner = pStack->pExtra->GetOwner();
        bool bNullStolen = (!pOwner && abDefaultStolen);
        bNullStolen |= (pOwner && pOwner == apOwner);
        if (bNullStolen) {
            uiTotal += pStack->uiCount * uiValue;
        }
        iRemaining -= pStack->uiCount;
        pStack = pStack->pNextStack;
    } while (iRemaining > 0);

    if (abDefaultStolen) {
        return uiTotal + uiValue * aiAmountToTake;
    }
    return uiTotal;
}
}   // namespace f4m_1401a7600

// @f4 0x1401a76f0
namespace f4m_1401a76f0 {
// addr: 0x1401a76f0
// src: reasoned from the PC_PDB_2019 0x1401a76f0 names (BGSInventoryItem::Poison)

struct Stack_1401a76f0
{
    void** vtable;               // 00
    volatile long refCount;      // 08
    Stack_1401a76f0* nextStack;  // 10
};

struct Item_1401a76f0
{
    void* pObject;                  // 00
    Stack_1401a76f0* spStackData;   // 08
};

struct StackPtr_1401a76f0
{
    Stack_1401a76f0* pPtr;  // 00
};

struct CompareFunctor_1401a76f0;

typedef bool(__fastcall* CompareDataFn_1401a76f0)(CompareFunctor_1401a76f0*, Stack_1401a76f0*);
typedef bool(__fastcall* UseDefaultFn_1401a76f0)(CompareFunctor_1401a76f0*);

struct CompareVtable_1401a76f0
{
    CompareDataFn_1401a76f0 CompareData;           // 00
    UseDefaultFn_1401a76f0 UseDefaultStackIfNoMatch; // 08
};

// stack lookup functor that picks the stack with a given index
struct CompareFunctor_1401a76f0
{
    const CompareVtable_1401a76f0* vtable;  // 00
    unsigned int targetIndex;               // 08
};

// stack writer that stores a poison and its remaining uses
struct WriteFunctor_1401a76f0
{
    const void* vtable;                 // 00
    bool shouldSplitStacks;             // 08
    bool transferEquippedToSplitStack;  // 09
    void* pPoison;                      // 10
    unsigned int uiUses;                // 18
};

struct Handle_1401a76f0
{
    unsigned int iBits;  // 00
};

extern const CompareVtable_1401a76f0 DAT_142c5c928;  // stack index functor table
extern const void* const DAT_142c5cb70;              // poison writer table
extern unsigned int DAT_1438cce04;                   // null handle bits
extern void* DAT_145ac64f0;                          // task queue

void FUN_1401a8630(Item_1401a76f0* a_this, StackPtr_1401a76f0* a_stack, WriteFunctor_1401a76f0* a_writeFunc);
void FUN_1401a7ca0(Item_1401a76f0* a_this);
void FUN_140d60120(void* a_taskQueue, Handle_1401a76f0* a_handle, void* a_object);

void FUN_1401a76f0(Item_1401a76f0* self, void* apPoison, unsigned int auiUses)
{
    Stack_1401a76f0* pStack = self->spStackData;
    CompareFunctor_1401a76f0 useTopStack;
    useTopStack.vtable = &DAT_142c5c928;
    useTopStack.targetIndex = 0;
    WriteFunctor_1401a76f0 writeData;
    writeData.vtable = &DAT_142c5cb70;
    writeData.shouldSplitStacks = true;
    writeData.transferEquippedToSplitStack = false;
    writeData.pPoison = apPoison;
    writeData.uiUses = auiUses;
    Handle_1401a76f0 stackHandle;
    stackHandle.iBits = DAT_1438cce04;

    if (pStack != NULL) {
        do {
            if (useTopStack.vtable->CompareData(&useTopStack, pStack))
                break;
            pStack = pStack->nextStack;
        } while (pStack != NULL);
    }

    if (pStack == NULL && useTopStack.vtable->UseDefaultStackIfNoMatch(&useTopStack))
        pStack = self->spStackData;

    if (pStack != NULL) {
        StackPtr_1401a76f0 spStack;
        spStack.pPtr = pStack;
        if (spStack.pPtr != NULL)
            _InterlockedIncrement(&spStack.pPtr->refCount);
        FUN_1401a8630(self, &spStack, &writeData);
        FUN_1401a7ca0(self);
        if (stackHandle.iBits != DAT_1438cce04)
            FUN_140d60120(DAT_145ac64f0, &stackHandle, self->pObject);
    }
}
}   // namespace f4m_1401a76f0

// @f4 0x1401a77e0
namespace f4m_1401a77e0 {
struct EnchantmentItem;

struct BGSInventoryItem
{
    struct Stack
    {
        uint64_t data;
        volatile long refCount;
        Stack* next;
    };

    struct StackPointer
    {
        Stack* pPtr;
    };

    struct CheckStackIDFunctor
    {
        void* vtable;
        uint32_t uiTargetIndex;
    };

    void* pObject;
    StackPointer spStackData;

    void FUN_1401a77e0(EnchantmentItem* apEnch) const;
};

struct Item_1401a76f0
{
    void* pObject;
    BGSInventoryItem::StackPointer spStackData;
};

struct StackPtr_1401a76f0
{
    BGSInventoryItem::Stack* pPtr;
};

struct WriteFunctor_1401a76f0
{
    void* vtable;
    uint8_t bShouldSplitStacks;
    uint8_t bTransferEquippedToSplitStack;
};

struct SetEnchantmentFunctor : WriteFunctor_1401a76f0
{
    EnchantmentItem* pEnch;
    uint16_t usCharge;
};

struct Handle_1401a76f0
{
    uint32_t value;
};

struct CheckStackIDFunctorDispatch
{
    virtual bool CompareData(BGSInventoryItem::Stack*) = 0;
    virtual bool UseDefaultStackIfNoMatch() = 0;
};

extern uint64_t DAT_142c5c928;
extern uint64_t DAT_142c5cb80;
extern int DAT_1438cce04;
extern void* DAT_145ac64f0;

void FUN_1401a8630(Item_1401a76f0*, StackPtr_1401a76f0*, WriteFunctor_1401a76f0*);
void FUN_1401a7ca0(Item_1401a76f0*);
void FUN_140d60120(void*, Handle_1401a76f0*, void*);

void BGSInventoryItem::FUN_1401a77e0(EnchantmentItem* apEnch) const
{
    CheckStackIDFunctor useTopStack;
    SetEnchantmentFunctor writeData;
    Handle_1401a76f0 oldValue;

    void* checkVtable = &DAT_142c5c928;
    useTopStack.uiTargetIndex = 0;

    BGSInventoryItem::Stack* stack = (&spStackData.pPtr)[0];
    (&useTopStack.vtable)[0] = checkVtable;

    (&writeData.vtable)[0] = &DAT_142c5cb80;
    writeData.bShouldSplitStacks = 1;
    writeData.bTransferEquippedToSplitStack = 0;
    writeData.pEnch = apEnch;
    writeData.usCharge = 0;

    oldValue.value = static_cast<uint32_t>(DAT_1438cce04);

    while (stack)
    {
        CheckStackIDFunctorDispatch* check =
            reinterpret_cast<CheckStackIDFunctorDispatch*>(&useTopStack);
        if (check->CompareData(stack))
        {
            break;
        }
        stack = stack->next;
    }

    if (!stack)
    {
        CheckStackIDFunctorDispatch* check =
            reinterpret_cast<CheckStackIDFunctorDispatch*>(&useTopStack);
        if (check->UseDefaultStackIfNoMatch())
        {
            stack = spStackData.pPtr;
        }
    }

    if (stack)
    {
        StackPtr_1401a76f0 stackPtr;
        stackPtr.pPtr = stack;
        if (stackPtr.pPtr)
        {
            _InterlockedIncrement(&stackPtr.pPtr->refCount);
        }

        FUN_1401a8630(
            reinterpret_cast<Item_1401a76f0*>(const_cast<BGSInventoryItem*>(this)),
            &stackPtr,
            &writeData);
        FUN_1401a7ca0(
            reinterpret_cast<Item_1401a76f0*>(const_cast<BGSInventoryItem*>(this)));

        if (oldValue.value != static_cast<uint32_t>(DAT_1438cce04))
        {
            FUN_140d60120(
                DAT_145ac64f0,
                &oldValue,
                pObject);
        }
    }
}
}   // namespace f4m_1401a77e0

// @f4 0x1401a7af0
namespace f4m_1401a7af0 {
// src: PC_PDB_2019 0x1401a7af0

class TESObjectREFR;
class TESBoundObject;
class ExtraDataList;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->AddRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->AddRef();
    }

    T* m_pObject;
};

template <int Size, int Bits>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) { m_uiHandle = arOther.m_uiHandle; }
};

class TaskQueueInterface
{
public:
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arOwner,
                                        TESBoundObject* pObject);
};

extern unsigned int DAT_1438cce04;
extern TaskQueueInterface* DAT_145ac64f0;

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual void Destroy();

        void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

        unsigned int m_uiRefCount;                                              // 0x08
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> m_spNext;      // 0x10
        ExtraDataList* m_pExtraData;                                            // 0x18
        unsigned int m_uiCount;                                                 // 0x20
        unsigned short m_usFlags;                                               // 0x24
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool FUN_1401a7f80(Stack* pStack);
        virtual bool FUN_1401a5410();
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(unsigned int auiStackID) : m_uiStackID(auiStackID) {}

        unsigned int m_uiStackID;   // 0x08
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : m_bSplit(false), m_bMerge(false) {}

        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        void WriteData(TESBoundObject& arObject, Stack& arStack);

        bool m_bSplit;      // 0x08
        bool m_bMerge;      // 0x09
    };

    class ModCountFunctor : public StackDataWriteFunctor
    {
    public:
        int m_iCount;       // 0x10
    };

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abManualMerge,
                               BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner)
    {
        Stack* pStack = spStackData.m_pObject;
        while (pStack && !arCompare.FUN_1401a7f80(pStack))
            pStack = pStack->m_spNext.m_pObject;

        if (!pStack)
        {
            if (arCompare.FUN_1401a5410())
                pStack = spStackData.m_pObject;
        }

        if (!pStack)
            return false;

        WriteStackData(pStack, arWrite);

        if (!abManualMerge)
        {
            MergeStacks();

            if (ahListOwner.m_uiHandle != DAT_1438cce04)
                DAT_145ac64f0->QueueInventoryItemStackUpdated(ahListOwner, pObject);
        }

        return true;
    }

    unsigned int RemoveFromStack(unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge,
                                 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner);

protected:
    void WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStack, StackDataWriteFunctor& arWrite);

public:
    void MergeStacks();

private:
    TESBoundObject* pObject;                                                // 0x00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x08
};

unsigned int BGSInventoryItem::RemoveFromStack(unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge,
                                               BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner)
{
    CheckStackIDFunctor comparitor(auiStackID);
    ModCountFunctor writeControl;
    writeControl.m_iCount = -static_cast<int>(auiNumberToRemove);

    FindAndWriteStackData(comparitor, writeControl, abManualMerge, ahListOwner);

    return -writeControl.m_iCount;
}
}   // namespace f4m_1401a7af0

// @f4 0x1401a7c00
namespace f4m_1401a7c00 {
// src: reasoned (a linked list node with a 16-bit mask)
struct Node_1401a7c00
{
    uint8_t         unk00[0x10];
    Node_1401a7c00* next; // 0x10
    uint8_t         unk18[0xC];
    uint16_t        mask; // 0x24
};

// src: reasoned
struct List_1401a7c00
{
    bool FUN_1401a7c00(uint32_t bit) const;

    uint64_t        unk00;
    Node_1401a7c00* head; // 0x08
};

// Whether any node has the bit set in its mask.
bool List_1401a7c00::FUN_1401a7c00(uint32_t bit) const
{
    int32_t result = 1;
    Node_1401a7c00* node = head;
    do
    {
        if (!node)
            break;
        uint32_t mask = node->mask;
        node = node->next;
        result = (mask & (1 << bit)) ? 0 : result;
    } while (result == 1);
    return result == 0;
}
}   // namespace f4m_1401a7c00

// @f4 0x1401a7c40
namespace f4m_1401a7c40 {
struct FUN_1401a7c40_Base {
    uint64_t unk00;
    void* unk08;
};

struct FUN_1401a7c40_Node {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" uint32_t FUN_1401a7c40(FUN_1401a7c40_Base* self)
{
    uint32_t count = 0;
    FUN_1401a7c40_Node* node = reinterpret_cast<FUN_1401a7c40_Node*>(self->unk08);
    if (node != nullptr) {
        do {
            node = reinterpret_cast<FUN_1401a7c40_Node*>(node->unk10);
            ++count;
        } while (node != nullptr);
    }
    return count;
}
}   // namespace f4m_1401a7c40

// @f4 0x1401a7c70
namespace f4m_1401a7c70 {
struct FUN_1401a7c70_Node
{
    uint8_t             unk00[0x10];
    FUN_1401a7c70_Node* next; // 0x10
};

// Reasoned: the node at an index in the list (0x08), or none.
struct FUN_1401a7c70_List
{
    FUN_1401a7c70_Node* FUN_1401a7c70(uint32_t index) const;

    uint64_t            unk00;
    FUN_1401a7c70_Node* head; // 0x08
};

FUN_1401a7c70_Node* FUN_1401a7c70_List::FUN_1401a7c70(uint32_t index) const
{
    FUN_1401a7c70_Node* node = head;
    while (node && index-- != 0)
        node = node->next;
    return node;
}
}   // namespace f4m_1401a7c70

// @f4 0x1401a7ca0
namespace f4m_1401a7ca0 {
template <class T> struct StackOwner {
  T *ptr;
  StackOwner() : ptr(0) {}
  StackOwner(const StackOwner &other) : ptr(0) {
    T *value = other.ptr;
    if (value)
      value->retain();
    ptr = value;
  }
  ~StackOwner() {
    if (ptr)
      ptr->release();
  }
  void reset(T *value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        value->retain();
      ptr = value;
      if (old)
        old->release();
    }
  }
  StackOwner &operator=(const StackOwner &other) {
    reset(other.ptr);
    return *this;
  }
  T *operator->() const { return ptr; }
};
struct ExtraDataList {
  bool FUN_1400828b0(ExtraDataList *) throw();
  unsigned char FUN_14008a700() throw();
  void FUN_14008a5e0(unsigned char) throw();
};
struct BGSInventoryItem {
  struct Stack {
    virtual ~Stack() throw();
    void retain() { _InterlockedIncrement(&refs); }
    void release() {
      if (!_InterlockedDecrement(&refs))
        delete this;
    }
    long refs;
    StackOwner<Stack> nextStack;
    ExtraDataList *extra;
    unsigned count;
    unsigned short flags;
  };
  void *object;
  StackOwner<Stack> stackData;
  bool FUN_1401a78d0(Stack *) throw();
  static Stack *hold(Stack *ptr) {
    if (ptr)
      ptr->retain();
    return ptr;
  }
  static void drop(Stack *ptr) {
    if (ptr)
      ptr->release();
  }
  static void assign(Stack *&ptr, Stack *value) {
    if (value != ptr) {
      Stack *old = ptr;
      ptr = value;
      hold(value);
      drop(old);
    }
  }
  void FUN_1401a7ca0() throw();
};
void BGSInventoryItem::FUN_1401a7ca0() throw() {
  StackOwner<Stack> equipped;
  Stack *current = hold(stackData.ptr);
  while (current) {
    Stack *other = hold(current->nextStack.ptr);
    bool restart = false;
    if (!current->count) {
      restart = FUN_1401a78d0(current);
    } else {
      if (current->flags & 7)
        equipped.reset(current);
      while (other) {

        if (!((current->flags ^ other->flags) & ~0x17) &&
            !current->extra->FUN_1400828b0(other->extra)) {
          current->count += other->count;
          current->flags |= other->flags;
          unsigned char favorite = other->extra->FUN_14008a700();
          if (favorite != 0xfe)
            current->extra->FUN_14008a5e0(favorite);
          if (FUN_1401a78d0(other)) {
            restart = true;
            break;
          }
        }
        assign(other, other->nextStack.ptr);
      }
    }
    assign(current, (restart ? stackData : current->nextStack).ptr);
    drop(other);
  }
  if (equipped.ptr && stackData.ptr != equipped.ptr) {
    Stack *prev = hold(stackData.ptr);
    while (prev) {
      if (prev->nextStack.ptr == equipped.ptr) {
        prev->nextStack = equipped->nextStack;
        equipped->nextStack = stackData;
        stackData = equipped;
        break;
      }
      assign(prev, prev->nextStack.ptr);
    }
    drop(prev);
  }
}
}   // namespace f4m_1401a7ca0

// @f4 0x1401a7f80
namespace f4m_1401a7f80 {
// Reasoned: counts down; true when the count was already 0.
struct FUN_1401a7f80_Counter
{
    bool FUN_1401a7f80();

    uint64_t unk00;
    uint32_t count; // 0x08
};

bool FUN_1401a7f80_Counter::FUN_1401a7f80()
{
    return count-- == 0;
}
}   // namespace f4m_1401a7f80

// @f4 0x1401a7fa0
namespace f4m_1401a7fa0 {
struct FUN_1401a7fa0_Other
{
    uint8_t unk00[0x18];
    void*   key; // 0x18
};

// Reasoned: whether the other object has this one's key.
struct FUN_1401a7fa0_Object
{
    bool FUN_1401a7fa0(const FUN_1401a7fa0_Other* other) const;

    uint64_t unk00;
    void*    key; // 0x08
};

bool FUN_1401a7fa0_Object::FUN_1401a7fa0(const FUN_1401a7fa0_Other* other) const
{
    return key == other->key;
}
}   // namespace f4m_1401a7fa0

// @f4 0x1401a7fc0
namespace f4m_1401a7fc0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
};

unsigned char FUN_1400828b0(unsigned __int64, unsigned __int64);

unsigned char FUN_1401a7fc0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	if (v0)
	{
	unsigned char r0 = FUN_1400828b0(v0, apArg1->u18);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1401a7fc0

// @f4 0x1401a7ff0
namespace f4m_1401a7ff0 {
struct BSReadWriteLock_1401a7ff0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1401a7ff0
{
    explicit BSAutoWriteLock_1401a7ff0(BSReadWriteLock_1401a7ff0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1401a7ff0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1401a7ff0* lock;
};

struct Inner_1401a7ff0
{
    bool FUN_140080710(uint8_t id) throw();
};

struct Data_1401a7ff0
{
    char pad00[8];
    Inner_1401a7ff0 inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock_1401a7ff0 lock;   // 0x20
};

struct Stack_1401a7ff0
{
    char pad00[0x18];
    Data_1401a7ff0* data;             // 0x18
};

class BGSInventoryItem
{
public:
    class HasExtraDataFunctor
    {
    public:
        virtual bool FUN_1401a7ff0(Stack_1401a7ff0* stack);

        uint8_t type;                 // 0x08
    };
};

bool BGSInventoryItem::HasExtraDataFunctor::FUN_1401a7ff0(Stack_1401a7ff0* stack)
{
    Data_1401a7ff0* d = stack->data;
    uint8_t id = type;
    bool found;
    {
        BSAutoWriteLock_1401a7ff0 guard(&d->lock);
        found = d->inner.FUN_140080710(id);
    }
    return found;
}
}   // namespace f4m_1401a7ff0
