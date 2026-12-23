// src/f4staging/f4blk_1403e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"

// @f4 0x1403eb0c0
namespace f4m_1403eb0c0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403eb0c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403eb0c0

// @f4 0x1403eb110
namespace f4m_1403eb110 {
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

bool FUN_1403eb110(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403eb110

// @f4 0x1403eb180
namespace f4m_1403eb180 {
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

int FUN_1403eb180(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_1403eb180

// @f4 0x1403eb1e0
namespace f4m_1403eb1e0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_1403eb1e0(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1403eb1e0

// @f4 0x1403eb220
#pragma push_macro("F4_V")
#pragma push_macro("F4_V10")
namespace f4m_1403eb220 {
class TESWorldSpace
{
public:
    enum PARENT_USE_FLAG { PU_LAND = 0 };
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeUseFlag) const;
};

// src: PC_PDB_2019 (TESObjectCELL; only the members used here)
class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    // src: PC_PDB_2019 (TESObjectCELL::GetWorldSpace; this body compiles to its kept copy 0x140008880)
    TESWorldSpace* GetWorldSpace() const
    {
        return IsInterior() ? 0 : pWorldSpace;
    }

    unsigned char pad0[0x40];
    unsigned char cCellFlags;      // 0x40
    unsigned char pad41[0x87];
    TESWorldSpace* pWorldSpace;    // 0xc8
};

#define F4_V(n) virtual void vf##n() = 0;
#define F4_V10(a) F4_V(a##0) F4_V(a##1) F4_V(a##2) F4_V(a##3) F4_V(a##4) F4_V(a##5) F4_V(a##6) F4_V(a##7) F4_V(a##8) F4_V(a##9)

// src: PC_PDB_2019 (TESObjectREFR; only the parent cell and the virtual at slot 190 are used here)
class TESObjectREFR
{
public:
    F4_V10(0) F4_V10(1) F4_V10(2) F4_V10(3) F4_V10(4) F4_V10(5) F4_V10(6) F4_V10(7) F4_V10(8) F4_V10(9)
    F4_V10(10) F4_V10(11) F4_V10(12) F4_V10(13) F4_V10(14) F4_V10(15) F4_V10(16) F4_V10(17)
    F4_V(180) F4_V(181) F4_V(182) F4_V(183) F4_V(184) F4_V(185) F4_V(186) F4_V(187) F4_V(188) F4_V(189)
    virtual TESObjectCELL* GetSaveParentCell() const = 0;   // slot 190 (+0x5f0)

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    // src: PC_PDB_2019 (TESObjectREFR::GetWorldspace; this body compiles to its kept copy 0x14040f290, which the map
    // lists without const; it is declared const here so the const references can use it)
    TESWorldSpace* GetWorldspace() const
    {
        TESWorldSpace* pWorld = 0;
        TESObjectCELL* pCell = pParentCell;
        if (!pCell)
            pCell = GetSaveParentCell();
        if (pCell)
            pWorld = pCell->GetWorldSpace();
        return pWorld;
    }

    unsigned char pad[0xb0];
    TESObjectCELL* pParentCell;    // 0xb8
};

class TESObjectREFR_Util
{
public:
    static bool ExistInSameSpace(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2, bool abSameIfSameLandData);
};

// src: PC_PDB_2019 0x1403eb220
// True when both references are in the same interior cell, or in the same worldspace (with abSameIfSameLandData,
// also when the worldspaces share their land parent).
bool TESObjectREFR_Util::ExistInSameSpace(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2, bool abSameIfSameLandData)
{
    TESObjectCELL* pCell1 = apRef1->GetParentCell();
    TESObjectCELL* pCell2 = apRef2->GetParentCell();
    bool bResult;
    if ((pCell1 && pCell1->IsInterior()) || (pCell2 && pCell2->IsInterior()))
        bResult = pCell1 == pCell2;
    else
    {
        TESWorldSpace* pWorld1 = pCell1 ? pCell1->GetWorldSpace() : apRef1->GetWorldspace();
        TESWorldSpace* pWorld2 = pCell2 ? pCell2->GetWorldSpace() : apRef2->GetWorldspace();
        // Q14: one exit, and the same-worldspace case written last (its mov al,1 block sits at the end of the game code)
        if (pWorld1 != pWorld2)
        {
            if (abSameIfSameLandData && pWorld1 && pWorld2)
            {
                TESWorldSpace* pParent = pWorld1->GetParentWorld(TESWorldSpace::PU_LAND);
                if (pParent)
                    pWorld1 = pParent;
                pParent = pWorld2->GetParentWorld(TESWorldSpace::PU_LAND);
                if (pParent)
                    pWorld2 = pParent;
                bResult = pWorld1 == pWorld2;
            }
            else
                bResult = false;
        }
        else
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1403eb220
#pragma pop_macro("F4_V")
#pragma pop_macro("F4_V10")

// @f4 0x1403eb360
namespace f4m_1403eb360 {
extern "C" unsigned long long FUN_14042ccb0(unsigned long long a, unsigned long long b, unsigned long long c, unsigned long long d);
extern "C" unsigned long long FUN_14042def0(unsigned long long a);

unsigned long long FUN_1403eb360(unsigned long long a, unsigned long long b, unsigned long long c, unsigned long long d)
{
    return FUN_14042def0(FUN_14042ccb0(a, b, c, d));
}
}   // namespace f4m_1403eb360

// @f4 0x1403eb380
namespace f4m_1403eb380 {
struct Object;
struct Owner;
Owner* FUN_1404150e0(Object* object);
void FUN_14042d7f0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1403eb380(Object* object)
{
    FUN_14042d7f0(FUN_1404150e0(object), object);
}
}   // namespace f4m_1403eb380

// @f4 0x1403eb3b0
namespace f4m_1403eb3b0 {
struct Object;
struct Owner;
Owner* FUN_1404150e0(Object* object);
void FUN_14042f2e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1403eb3b0(Object* object)
{
    FUN_14042f2e0(FUN_1404150e0(object), object);
}
}   // namespace f4m_1403eb3b0

// @f4 0x1403eb410
namespace f4m_1403eb410 {
struct TESObjectREFR;
struct Object2;

struct TESObjectREFR
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t m10;
    uint32_t m14;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    uint32_t m28;
    uint8_t pad2c[0x4];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    unsigned char m60;
    uint8_t pad61[0x7f];
    void* me0;
    uint8_t pade8[0x18];
    Object2* m100;
    uint8_t pad108[0x3];
    unsigned char m10b;
};

struct Object2
{
    int m0;
};

extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142c879f0[];
extern unsigned char DAT_142c87a38[];
extern unsigned char DAT_142c87a98[];
extern unsigned char DAT_142c87ab0[];
extern unsigned char DAT_142c87ae8[];
extern unsigned char DAT_142c88120[];
extern unsigned char DAT_142c88138[];
extern unsigned char DAT_142c88150[];
extern unsigned char DAT_142c88168[];
extern unsigned char DAT_142c88188[];
extern unsigned char DAT_142c88260[];
extern unsigned char DAT_142c88288[];
extern unsigned char DAT_1438cc980[];
void* FUN_140080790(void*);
void* FUN_140140ee0(void*);
void FUN_140152030(void*);
void* FUN_1403eb950(void*);
void* FUN_140412240(void*);
void* FUN_140426830(void*);
void* FUN_140435e20(uint32_t);
void* FUN_140480de0(void*);
void* FUN_14081d480(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void FUN_1403eb410(TESObjectREFR* apThis)
{
    apThis->m0 = DAT_142c87ae8;
    apThis->m20 = DAT_142c88120;
    apThis->m30 = DAT_142c88138;
    apThis->m38 = DAT_142c88150;
    apThis->m40 = DAT_142c88168;
    apThis->m48 = DAT_142c88188;
    apThis->m50 = DAT_142c88260;
    apThis->m58 = DAT_142c88288;
    if (((uint8_t)(apThis->m10 >> 0xe) & 1) == 0 && (apThis->m18 & 1) != 0)
    {
        FUN_140435e20(apThis->m14);
    }
    FUN_140480de0(apThis);
    if (apThis->m10b == 0 && apThis->me0 != 0)
    {
        FUN_1403eb950(apThis);
    }
    FUN_140412240(apThis);
    Object2* value9 = apThis->m100;
    if (value9 != 0)
    {
        if (_InterlockedDecrement((long*)&value9->m0) == 0)
        {
            FUN_140080790(value9);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value9, 0);
        }
    }
    FUN_140426830(&apThis->m60);
    apThis->m58 = DAT_142c87a38;
    FUN_140140ee0(&apThis->m50);
    FUN_14081d480(&apThis->m48);
    (&apThis->m40)[0] = DAT_142c87ab0;
    (&apThis->m38)[0] = DAT_142c879f0;
    (&apThis->m30)[0] = DAT_142c87a98;
    apThis->m28 &= 0x3ff;
    apThis->m20 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    FUN_140152030(apThis);
}
}   // namespace f4m_1403eb410

// @f4 0x1403eb590
namespace f4m_1403eb590 {
extern long DAT_145c08e70;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
extern void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
extern void FUN_141b10d00(BSTArrayBase*) throw();

class TESForm {
public:
  TESForm() throw();
  virtual ~TESForm();
  void* pSourceFiles;
  unsigned int flags, formID;
  unsigned short inGameFormFlags;
  unsigned char cFormType;
};
class NiRefObject {
public:
  NiRefObject() throw() : refs(0) { _InterlockedIncrement(&DAT_145c08e70); }
  virtual ~NiRefObject();
  long refs;
};
class BSHandleRefObject : public NiRefObject {
public:
  BSHandleRefObject() throw() { refs &= 0x3ff; }
  virtual ~BSHandleRefObject();
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
protected:
  IAnimationGraphManagerHolder() throw();
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner() {}
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  void Initialize() throw() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
  }
};
namespace ActorValueEvents { struct ActorValueChangedEvent; }
template <class Event> class BSTEventSource {
  BSSpinLock lock;
  BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
  unsigned char notifying;
public:
  BSTEventSource() throw() {
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock;
    sinks.Initialize();
    pendingRegisters.Initialize();
    pendingUnregisters.Initialize();
    notifying = 0;
  }
  ~BSTEventSource();
};
extern void FUN_140080790(class ExtraDataList* self) throw();
class ExtraDataList {
public:
  ExtraDataList() throw();
  long refCount;
  char listData[0x28 - 4];
  static void* operator new(unsigned __int64 aSize) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), aSize, 0, false);
  }
  ~ExtraDataList() throw() { FUN_140080790(this); }
  static void operator delete(void* memory) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), memory, false);
  }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  BSTSmartPointer(T* apObject) throw() : ptr(apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T* object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
  T* ptr;
};
template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw();
};
class HandleManager;
class TESObjectREFR;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr) throw();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
  class TESObjectCELL* pParentCell;
  struct { char anglesAndLocation[32]; TESForm* pObjectReference; char scale[8]; } data;
  class LOADED_REF_DATA* pLoadedData;
  class BGSInventoryList* pInventoryList;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;

public:
  TESObjectREFR();
  virtual void InitializeData() throw();
protected:
  virtual ~TESObjectREFR();
};

// src: PC_PDB_2019 0x1403eb590
TESObjectREFR::TESObjectREFR()
    : pParentCell(0), pLoadedData(0), pInventoryList(0), spExtraList(new ExtraDataList), eModelState(0), bPredestroyed(false)
{
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
  cFormType = 0x40;
  InitializeData();
  data.pObjectReference = 0;
}
}   // namespace f4m_1403eb590

// @f4 0x1403eb770
namespace f4m_1403eb770 {
extern long DAT_145c08e70;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
extern void FUN_141b10d00(BSTArrayBase*) throw();

class TESForm {
public:
  TESForm() throw();
  virtual ~TESForm();
  void* pSourceFiles;
  unsigned int flags, formID;
  unsigned short inGameFormFlags;
  unsigned char cFormType;
};
class NiRefObject {
public:
  NiRefObject() throw() : refs(0) { _InterlockedIncrement(&DAT_145c08e70); }
  virtual ~NiRefObject();
  long refs;
};
class BSHandleRefObject : public NiRefObject {
public:
  BSHandleRefObject() throw() { refs &= 0x3ff; }
  virtual ~BSHandleRefObject();
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
protected:
  IAnimationGraphManagerHolder() throw();
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner() {}
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  void Initialize() throw() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
  }
};
namespace ActorValueEvents { struct ActorValueChangedEvent; }
template <class Event> class BSTEventSource {
  BSSpinLock lock;
  BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
  unsigned char notifying;
public:
  BSTEventSource() throw() {
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock;
    sinks.Initialize();
    pendingRegisters.Initialize();
    pendingUnregisters.Initialize();
    notifying = 0;
  }
  ~BSTEventSource();
};
extern void FUN_140080790(class ExtraDataList* self) throw();
class ExtraDataList {
public:
  long refCount;
  ~ExtraDataList() throw() { FUN_140080790(this); }
  static void operator delete(void* memory) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), memory, false);
  }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T* object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
  T* ptr;
};
template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw();
};
class HandleManager;
class TESObjectREFR;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr) throw();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
  class TESObjectCELL* pParentCell;
  struct { char anglesAndLocation[32]; TESForm* pObjectReference; char scale[8]; } data;
  class LOADED_REF_DATA* pLoadedData;
  class BGSInventoryList* pInventoryList;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;

public:
  TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
  virtual void InitializeData() throw();
protected:
  virtual ~TESObjectREFR();
};

// src: PC_PDB_2019 0x1403eb770
TESObjectREFR::TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra)
    : pParentCell(0), pLoadedData(0), pInventoryList(0), spExtraList(aspExtra), eModelState(0), bPredestroyed(false)
{
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
  cFormType = 0x40;
  InitializeData();
  data.pObjectReference = 0;
}
}   // namespace f4m_1403eb770

// @f4 0x1403ebd00
namespace f4m_1403ebd00 {
// Does nothing (an empty override or callback).
void FUN_1403ebd00()
{
}
}   // namespace f4m_1403ebd00

// @f4 0x1403ebd10
namespace f4m_1403ebd10 {
extern void* DAT_145a73360;
extern __declspec(thread) uint32_t DAT_146a8c8bc;

struct LOADED_REF_DATA {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    float unk18;
};

struct OBJ_REFR {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class TESObjectREFR {
public:
    virtual void InitializeData();

protected:
    void FreeLoadedData();

public:
    uint64_t unk08[23];
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint16_t usRefScale;
};

// src: PC_PDB_2019 0x1403ebd10
void TESObjectREFR::InitializeData() {
    uint64_t saved = data.unk20;
    memset(&data, 0, sizeof(data));
    data.unk20 = saved;
    usRefScale = 100;
    if (pLoadedData) {
        pLoadedData->unk10 = 0;
        pLoadedData->unk18 = -3.4028234663852886e+38f;
    }
    if (!DAT_145a73360 || ((static_cast<uint8_t>(DAT_146a8c8bc >> 2) & 1) == 0)) {
        FreeLoadedData();
    }
}
}   // namespace f4m_1403ebd10

// @f4 0x1403ebdb0
namespace f4m_1403ebdb0 {
class TESObjectCELL;
class TESActorBase;
class BSExtraData;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};
class BaseExtraList {
public:
  BSExtraData *pHead, **ppTail;
  unsigned char *pFlags;
  bool HasExtra(unsigned char) const throw();
  BSExtraData *UnlinkExtra(unsigned char) throw();
  BSExtraData *AddExtra(BSExtraData *) throw();
  void RemoveExtra(BSExtraData *, bool) throw();
  void RemoveAllDefault(bool) throw();
  void RemoveAll(bool) throw();
};
class BSReadWriteLock {
public:
  unsigned uiWriterThread, uiLock;
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
template <class T> struct WritePolicy {
  static void Lock(T &lock) { lock.LockForWrite(); }
  static void Unlock(T &lock) { lock.UnlockWrite(); }
};
class ExtraDataList {
public:
  unsigned refCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  TESActorBase *GetLevCreaOriginalBase() const;
  TESObjectCELL *GetPersistentCell() const;
  void SetPersistentCell(TESObjectCELL *);
  BSExtraData *Detach(unsigned char type) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    return ExtraData.HasExtra(type) ? ExtraData.UnlinkExtra(type) : 0;
  }
  void Add(BSExtraData *extra) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    ExtraData.AddExtra(extra);
  }
  void Remove(BSExtraData *extra) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    ExtraData.RemoveExtra(extra, true);
  }
  void Clear(bool defaults) {
    BSAutoLock<BSReadWriteLock, WritePolicy> lock(ExtraRWLock);
    if (defaults)
      ExtraData.RemoveAllDefault(true);
    else
      ExtraData.RemoveAll(true);
  }
};
class TESDataHandler {
public:
  bool IsFormIDCreated(unsigned);
};
class TESObjectCELL {
public:
  void ClearPortalGraph();
};
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *, bool);
};
extern TESDataHandler *DAT_1458cf080;
extern TES *DAT_145aa4288;
extern void *DAT_145a73360;
extern __declspec(thread) unsigned DAT_146a8c8bc;
extern __declspec(thread) bool DAT_146a8c6f8;
class NiAVObject;
struct OBJ_REFR {
  float Angle[4], Location[4];
  TESBoundObject *pObjectReference;
  unsigned char alignment[8];
};
class TESObjectREFR : public TESForm {
public:
  char referenceBases[0xb8 - sizeof(TESForm)];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  void *pLoadedData, *pInventoryList;
  ExtraDataList *spExtraList;
  struct Methods {
    void *formAndReferenceMethods[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
    void *modelMethods[3];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *inventoryMethods[27];
    void (*DestroyInventoryList)(TESObjectREFR *);
  };
  Methods *methods() const { return *reinterpret_cast<Methods *const *>(this); }
  bool IsLeveledCreature() const;
  void RemoveLight(bool);
  virtual void ClearData();
};
static inline bool IsReverting() { return ((DAT_146a8c8bc >> 2) & 1) != 0; }
// src: PC_PDB_2019 0x1403ebdb0
void TESObjectREFR::ClearData() {
  if ((!DAT_145a73360 || !IsReverting()) && data.pObjectReference &&
      DAT_1458cf080 &&
      DAT_1458cf080->IsFormIDCreated(data.pObjectReference->iFormID) &&
      IsLeveledCreature()) {
    delete data.pObjectReference;
    data.pObjectReference = spExtraList->GetLevCreaOriginalBase();
  }
  if (DAT_146a8c6f8 && methods()->Get3D(this)) {
    unsigned id = data.pObjectReference->iFormID;
    if ((id == 0x15 || id == 0x1f || id == 0x20) &&
        DAT_145aa4288->IsCellLoaded(pParentCell, false))
      pParentCell->ClearPortalGraph();
  }
  if (!IsReverting())
    RemoveLight(false);
  TESObjectCELL *persistentCell = spExtraList->GetPersistentCell();
  bool defaults = false;
  if (IsReverting())
    defaults = true;
  BSExtraData *saved3D = 0, *savedAnimation = 0;
  if (methods()->Get3D(this)) {
    saved3D = spExtraList->Detach(0x58);
    savedAnimation = spExtraList->Detach(0x6d);
  }
  spExtraList->Clear(defaults);
  if (saved3D)
    spExtraList->Add(saved3D);
  if (savedAnimation)
    spExtraList->Add(savedAnimation);
  if (persistentCell)
    spExtraList->SetPersistentCell(persistentCell);
  if (!IsReverting())
    methods()->Set3D(this, 0, true);
  if (saved3D)
    spExtraList->Remove(saved3D);
  methods()->DestroyInventoryList(this);
}
}   // namespace f4m_1403ebdb0
