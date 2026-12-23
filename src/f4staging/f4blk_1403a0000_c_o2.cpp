// src/f4staging/f4blk_1403a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x1403ac050
namespace f4m_1403ac050 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_1403abf80(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1403ac050(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_1403abf80(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1403ac050

// @f4 0x1403ac1f0
namespace f4m_1403ac1f0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403ac1f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403ac1f0

// @f4 0x1403ac240
namespace f4m_1403ac240 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1403ac240(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403ac240

// @f4 0x1403ac2b0
namespace f4m_1403ac2b0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1403ac2b0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1403ac2b0

// @f4 0x1403ac310
namespace f4m_1403ac310 {
// Object that judges items one at a time.
class ItemTester
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(void* item);
};

// Whether a visit should go on to the next item.
enum VisitControl
{
    kVisitStop = 0,
    kVisitContinue = 1
};

// Visitor that ANDs the tester's verdict on every item into a shared flag.
struct AllItemsPassVisitor
{
    bool* allPass;        // 0x00
    ItemTester* tester;   // 0x08

    VisitControl FUN_1403ac310(void* context, void* item);
};

// Folds the verdict for one item into the flag and keeps visiting.
VisitControl AllItemsPassVisitor::FUN_1403ac310(void* context, void* item)
{
    if (item)
        *allPass &= tester->Test(item);
    return kVisitContinue;
}
}   // namespace f4m_1403ac310

// @f4 0x1403ac350
namespace f4m_1403ac350 {
// addr: 0x1403ac350
// src: reasoned

struct NiObject_1403ac350 {
    virtual ~NiObject_1403ac350();
    volatile long m_uiRefCount;
};

struct BSXFlags_1403ac350 {
    uint8_t pad00[0x18];
    uint32_t iFlags;
};

template <class T>
struct NiPointer_1403ac350 {
    T* m_pObject;
    NiPointer_1403ac350(T* p) : m_pObject(p) {
        if (m_pObject) {
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
        }
    }
};

struct BSPointerHandle_1403ac350 {
    uint32_t iBits;
    BSPointerHandle_1403ac350(const BSPointerHandle_1403ac350& other) : iBits(other.iBits) {}
};

BSXFlags_1403ac350* FUN_141cadef0(void* apObj);

struct AnimatedRefJobData_1403ac350 {
    NiPointer_1403ac350<NiObject_1403ac350> sp3D;
    BSPointerHandle_1403ac350 hRef;
    float fTime;
    uint32_t uiFlags;
    bool bAllowTransformUpdates;
    AnimatedRefJobData_1403ac350(float afTime, BSPointerHandle_1403ac350 aHandle, NiObject_1403ac350* ap3D, bool abAllowTransformUpdates);
};

AnimatedRefJobData_1403ac350::AnimatedRefJobData_1403ac350(
    float afTime,
    BSPointerHandle_1403ac350 aHandle,
    NiObject_1403ac350* ap3D,
    bool abAllowTransformUpdates)
    : sp3D(ap3D), hRef(aHandle), fTime(afTime), uiFlags(0), bAllowTransformUpdates(abAllowTransformUpdates)
{
    if (!bAllowTransformUpdates) {
        BSXFlags_1403ac350* pFlags = FUN_141cadef0(ap3D);
        bAllowTransformUpdates = pFlags && (bool)((pFlags->iFlags >> 8) & 1);
    }
}
}   // namespace f4m_1403ac350

// @f4 0x1403ac480
namespace f4m_1403ac480 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1459d6d38;
extern void* DAT_1459d6d28;
void FUN_141b111f0(void*);

void FUN_1403ac480(unsigned char apArg1)
{
    Object* value7 = (Object*)DAT_1459d6d28;
    if (DAT_1459d6d28 != 0)
    {
        Object* value6 = (Object*)DAT_1459d6d28;
        if (DAT_1459d6d38 != 0)
        {
            void* value = DAT_1459d6d28;
            int value2 = DAT_1459d6d38;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (apArg1 != 0)
        {
            FUN_141b111f0(&DAT_1459d6d28);
        }
        DAT_1459d6d38 = 0;
        value7 = value6;
    }
}
}   // namespace f4m_1403ac480

// @f4 0x1403acae0
namespace f4m_1403acae0 {
// One 24-byte entry of a dynamically allocated table.
struct TableEntry1403acae0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern TableEntry1403acae0* DAT_1459d6d28;

// Returns the table entry at the index.
TableEntry1403acae0* FUN_1403acae0(uint32_t index)
{
    return &DAT_1459d6d28[index];
}
}   // namespace f4m_1403acae0

// @f4 0x1403acb00
namespace f4m_1403acb00 {
struct Source
{
    int32_t unknown000;
    int32_t unknown004;
    uint8_t unknown008;
};

struct Destination
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008[0x14];
    float unknown01c;
    float unknown020;
    uint8_t unknown024;
};

Destination* FUN_1403acb00(Destination* object, const Source* source)
{
    object->unknown000 = source->unknown000;
    object->unknown004 = source->unknown004;
    object->unknown01c = (float)(source->unknown000 << 0xc);
    object->unknown020 = (float)(source->unknown004 << 0xc);
    object->unknown024 = source->unknown008;
    return object;
}
}   // namespace f4m_1403acb00

// @f4 0x1403acb40
namespace f4m_1403acb40 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_1407cb250(uint64_t);

void FUN_1403acb40(int64_t argument1)

{
  uint64_t value1;
  int64_t value2;
  
  value1 = *(uint64_t *)(argument1 + 8);
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  value2 = *(int64_t *)(argument1 + 0x10);
  if (value2 != 0) {
    FUN_1407cb250((uint64_t)(value2));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
  }
  return;
}
}   // namespace f4m_1403acb40

// @f4 0x1403acbd0
namespace f4m_1403acbd0 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_1436e9e0c[];
void FUN_141b0f450(void* mgr, unsigned int* fence) throw();
void* FUN_141b0efd0(void* mgr, unsigned long long size, unsigned int align, bool aligned) throw();
void FUN_141b10fd0(BSTArrayHeapAllocator* self) throw();
void FUN_141b10d00(BSTArrayBase* self) throw();

class TESForm {
public:
    TESForm() throw();
    virtual ~TESForm();
    virtual void Unk01();
    void SetInitialized(bool abValue) throw();
    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1B[5];
};

class BGSLocalizedString {
public:
    BGSLocalizedString() throw();
    uint32_t uiID;
    uint32_t uiPad;
};

class TESFullName {
public:
    TESFullName() {}
    virtual ~TESFullName();
    BGSLocalizedString kFullName;
};

class ExtraDataList {
public:
    ExtraDataList() throw();
    static void* operator new(size_t aiSize) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, aiSize, 0, false);
    }
    static void operator delete(void*) {}
    volatile long uiRefCount;
    uint8_t pad[0x24];
};

template <class T> struct SmartPtr {
    T* ptr;
    SmartPtr() throw() : ptr(0) {}
    SmartPtr(T* p) throw() : ptr(p) { if (p) _InterlockedIncrement(&p->uiRefCount); }
};

struct CellSpinLock {
    BSSpinLock lock;
    CellSpinLock() throw()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
        lock;
    }
};

struct CellRefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    CellRefArray() throw()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

struct CellWaterSet {
    uint64_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    uint32_t uiPad1;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    CellWaterSet() throw() : uiFreeCount(0), uiFreeIdx(0), uiPad1(0), pSentinel(DAT_1436e9e0c), pEntries(0) {}
};

struct CellVisHandle {
    void* pEntry;
    CellVisHandle() throw() : pEntry(0) {}
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESObjectCELL() throw();

    CellSpinLock GrassCreateLock;
    CellSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    SmartPtr<ExtraDataList> spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    CellRefArray ReferencesA;
    SmartPtr<ExtraDataList> spAutoWater;
    CellWaterSet WaterSet;
    CellSpinLock kSpinLock;
    void* pWorldSpace;
    void* pLoadedData;
    void* pLightingTemplate;
    CellVisHandle hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

// src: PC_PDB_2019 0x1403acbd0
TESObjectCELL::TESObjectCELL() throw()
    : spExtraList(new ExtraDataList())
{
    sCellFlags = 0;
    sCellGameFlags = 0;
    cCellState = 0;
    bAutoWaterLoaded = false;
    pLightingTemplate = 0;
    pCellData = 0;
    pCellLand = 0;
    fWaterHeight = FLT_MAX;
    pNavMeshes = 0;
    cFormType = 0x3f;
    pWorldSpace = 0;
    usVisCalcDate = 0;
    usPreCombineDate = 0;
    RootVisibilityCellID = 0xffffffff;
    pLoadedData = 0;
    bCellDetached = false;
    SetInitialized(true);
}
}   // namespace f4m_1403acbd0
