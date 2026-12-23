// src/f4staging/f4blk_1403e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <new>

// @f4 0x1403e1000
namespace f4m_1403e1000 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern void* DAT_1459d6e70;


struct Node_1403e1000
{
    virtual void Slot0();
    virtual void Destroy() throw();
    long refCount;       // 0x08
    char pad0c[0x28 - 0xc];
    void* field28;
};
void FUN_1403e4090(void* manager, void* object) throw();
void FUN_1403e3fb0(void* manager, Node_1403e1000** parent, void* object, uint8_t flag) throw();

class Owner_1403e10d0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void* GetData();
};

struct Scope_1403e1000
{
    uint32_t saved;
    Scope_1403e1000(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~Scope_1403e1000() throw() { DAT_146a8c9c0 = saved; }
};

void FUN_1403e1000(Owner_1403e10d0* obj, Node_1403e1000* parent, uint8_t flag)
{
    Scope_1403e1000 scope(0x67);
    if (obj)
    {
        Node_1403e1000* data = (Node_1403e1000*)obj->GetData();
        if (data)
        {
            if (data->field28 == parent)
            {
                FUN_1403e4090(DAT_1459d6e70, obj);
            }
            else
            {
                Node_1403e1000* ref = parent;
                if (ref)
                    _InterlockedIncrement(&ref->refCount);
                FUN_1403e3fb0(DAT_1459d6e70, &ref, obj, flag);
                Node_1403e1000* p = ref;
                if (p && AtomicDecrement(&p->refCount) == 0)
                    p->Destroy();
            }
        }
    }
}
}   // namespace f4m_1403e1000

// @f4 0x1403e10d0
namespace f4m_1403e10d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern void* DAT_1459d6e70;

class Object_1403e10d0
{
public:
    virtual void Slot0();
};

void FUN_1403e4090(void* manager, void* object);

class Owner_1403e10d0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void* GetData();
};

struct Scope_1403e10d0
{
    uint32_t saved;
    Scope_1403e10d0(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~Scope_1403e10d0() throw() { DAT_146a8c9c0 = saved; }
};
void FUN_1403e10d0(Owner_1403e10d0* obj)
{
    Scope_1403e10d0 scope(0x67);
    if (obj && obj->GetData())
        FUN_1403e4090(DAT_1459d6e70, obj);
}
}   // namespace f4m_1403e10d0

// @f4 0x1403e1790
namespace f4m_1403e1790 {
// src: PC_PDB_2019 0x1403e1790

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) {}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](int aiIndex) { return static_cast<T*>(data)[aiIndex]; }
    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

class TESObjectREFR;

struct AnimatedRefEntry {
    BSPointerHandle<TESObjectREFR> hRef;
    uint32_t uiData;
};

struct LOADED_CELL_DATA {
    unsigned char pad000[0xf0];
    BSTArray<AnimatedRefEntry> AnimatedRefs;                  // 0xf0
    BSTArray<BSPointerHandle<TESObjectREFR> > AnimatedRefHandles;   // 0x108
};

bool FUN_1403e6010(BSTArray<BSPointerHandle<TESObjectREFR> >& arArray, const BSPointerHandle<TESObjectREFR>& arItem);

class TESObjectCELL {
public:
    void RemoveAnimatedRef(BSPointerHandle<TESObjectREFR> ahRef, TESObjectREFR& arRef, bool abCheckQueue);
    static void QueueAnimatedRefOperation(TESObjectREFR* apRef, bool abAdd);
    void KillRefVelocities(TESObjectREFR& arRef);

    unsigned char pad000[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
};

void TESObjectCELL::RemoveAnimatedRef(BSPointerHandle<TESObjectREFR> ahRef, TESObjectREFR& arRef, bool abCheckQueue)
{
    MemoryContextScope kContext(0x67);
    if (pLoadedData) {
        if (abCheckQueue)
            QueueAnimatedRefOperation(&arRef, false);
        BSTArray<AnimatedRefEntry>& kArray = pLoadedData->AnimatedRefs;
        BSPointerHandle<TESObjectREFR> hRef(ahRef);
        uint32_t uiIndex = 0xFFFFFFFF;
        uint32_t uiSize = kArray.GetSize();
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i) {
            if (kArray[i].hRef == hRef)
                uiIndex = i;
        }
        if (uiIndex != 0xFFFFFFFF)
            kArray.RemoveAt(uiIndex);
        bool bRemoved = FUN_1403e6010(pLoadedData->AnimatedRefHandles, ahRef);
        bRemoved |= uiIndex != 0xFFFFFFFF;
        if (bRemoved)
            KillRefVelocities(arRef);
    }
}
}   // namespace f4m_1403e1790

// @f4 0x1403e19d0
namespace f4m_1403e19d0 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
class NiAVObject {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction008();
    virtual void VirtualFunction010();
    virtual void VirtualFunction018();
    virtual NiAVObject* IsLight();
};

// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
class TESObjectREFR {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction008();
    virtual void VirtualFunction010();
    virtual void VirtualFunction018();
    virtual void VirtualFunction020();
    virtual void VirtualFunction028();
    virtual void VirtualFunction030();
    virtual void VirtualFunction038();
    virtual void VirtualFunction040();
    virtual void VirtualFunction048();
    virtual void VirtualFunction050();
    virtual void VirtualFunction058();
    virtual void VirtualFunction060();
    virtual void VirtualFunction068();
    virtual void VirtualFunction070();
    virtual void VirtualFunction078();
    virtual void VirtualFunction080();
    virtual void VirtualFunction088();
    virtual void VirtualFunction090();
    virtual void VirtualFunction098();
    virtual void VirtualFunction0A0();
    virtual void VirtualFunction0A8();
    virtual void VirtualFunction0B0();
    virtual void VirtualFunction0B8();
    virtual void VirtualFunction0C0();
    virtual void VirtualFunction0C8();
    virtual void VirtualFunction0D0();
    virtual void VirtualFunction0D8();
    virtual void VirtualFunction0E0();
    virtual void VirtualFunction0E8();
    virtual void VirtualFunction0F0();
    virtual void VirtualFunction0F8();
    virtual void VirtualFunction100();
    virtual void VirtualFunction108();
    virtual void VirtualFunction110();
    virtual void VirtualFunction118();
    virtual void VirtualFunction120();
    virtual void VirtualFunction128();
    virtual void VirtualFunction130();
    virtual void VirtualFunction138();
    virtual void VirtualFunction140();
    virtual void VirtualFunction148();
    virtual void VirtualFunction150();
    virtual void VirtualFunction158();
    virtual void VirtualFunction160();
    virtual void VirtualFunction168();
    virtual void VirtualFunction170();
    virtual void VirtualFunction178();
    virtual void VirtualFunction180();
    virtual void VirtualFunction188();
    virtual void VirtualFunction190();
    virtual void VirtualFunction198();
    virtual void VirtualFunction1A0();
    virtual void VirtualFunction1A8();
    virtual void VirtualFunction1B0();
    virtual void VirtualFunction1B8();
    virtual void VirtualFunction1C0();
    virtual void VirtualFunction1C8();
    virtual void VirtualFunction1D0();
    virtual void VirtualFunction1D8();
    virtual void VirtualFunction1E0();
    virtual void VirtualFunction1E8();
    virtual void VirtualFunction1F0();
    virtual void VirtualFunction1F8();
    virtual void VirtualFunction200();
    virtual void VirtualFunction208();
    virtual void VirtualFunction210();
    virtual void VirtualFunction218();
    virtual void VirtualFunction220();
    virtual void VirtualFunction228();
    virtual void VirtualFunction230();
    virtual void VirtualFunction238();
    virtual void VirtualFunction240();
    virtual void VirtualFunction248();
    virtual void VirtualFunction250();
    virtual void VirtualFunction258();
    virtual void VirtualFunction260();
    virtual void VirtualFunction268();
    virtual void VirtualFunction270();
    virtual void VirtualFunction278();
    virtual void VirtualFunction280();
    virtual void VirtualFunction288();
    virtual void VirtualFunction290();
    virtual void VirtualFunction298();
    virtual void VirtualFunction2A0();
    virtual void VirtualFunction2A8();
    virtual void VirtualFunction2B0();
    virtual void VirtualFunction2B8();
    virtual void VirtualFunction2C0();
    virtual void VirtualFunction2C8();
    virtual void VirtualFunction2D0();
    virtual void VirtualFunction2D8();
    virtual void VirtualFunction2E0();
    virtual void VirtualFunction2E8();
    virtual void VirtualFunction2F0();
    virtual void VirtualFunction2F8();
    virtual void VirtualFunction300();
    virtual void VirtualFunction308();
    virtual void VirtualFunction310();
    virtual void VirtualFunction318();
    virtual void VirtualFunction320();
    virtual void VirtualFunction328();
    virtual void VirtualFunction330();
    virtual void VirtualFunction338();
    virtual void VirtualFunction340();
    virtual void VirtualFunction348();
    virtual void VirtualFunction350();
    virtual void VirtualFunction358();
    virtual void VirtualFunction360();
    virtual void VirtualFunction368();
    virtual void VirtualFunction370();
    virtual void VirtualFunction378();
    virtual void VirtualFunction380();
    virtual void VirtualFunction388();
    virtual void VirtualFunction390();
    virtual void VirtualFunction398();
    virtual void VirtualFunction3A0();
    virtual void VirtualFunction3A8();
    virtual void VirtualFunction3B0();
    virtual void VirtualFunction3B8();
    virtual void VirtualFunction3C0();
    virtual void VirtualFunction3C8();
    virtual void VirtualFunction3D0();
    virtual void VirtualFunction3D8();
    virtual void VirtualFunction3E0();
    virtual void VirtualFunction3E8();
    virtual void VirtualFunction3F0();
    virtual void VirtualFunction3F8();
    virtual void VirtualFunction400();
    virtual void VirtualFunction408();
    virtual void VirtualFunction410();
    virtual void VirtualFunction418();
    virtual void VirtualFunction420();
    virtual void VirtualFunction428();
    virtual void VirtualFunction430();
    virtual void VirtualFunction438();
    virtual void VirtualFunction440();
    virtual void VirtualFunction448();
    virtual void VirtualFunction450();
    virtual void VirtualFunction458();
    virtual NiAVObject* Get3D() const;

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer (returns the reference with a count taken) and
// BSTArray<ObjectRefHandle>::Add (bound in the shared symbol map)
bool FUN_14000ab60(ObjectRefHandle& arHandle, TESObjectREFR*& arpRef);
struct ObjectRefHandleArray;
unsigned int FUN_1400296c0(ObjectRefHandleArray* apArray, const ObjectRefHandle& arHandle);

// The cell's loaded data.  Reasoned layout.
struct LOADED_CELL_DATA {
    uint8_t unk000[0x108];
    uint8_t FlickeringLights[0x18];   // BSTArray<ObjectRefHandle>
};

// src: PC_PDB_2019 (class name and member)
class TESObjectCELL {
public:
    void AddFlickeringLight(ObjectRefHandle ahRef);

    uint8_t unk000[0xd0];
    LOADED_CELL_DATA* pCellData;
};

// src: PC_PDB_2019 0x1403e19d0
void TESObjectCELL::AddFlickeringLight(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(103);
    TESObjectREFR* pLookup = nullptr;
    FUN_14000ab60(ahRef, pLookup);
    NiPointer<TESObjectREFR> spRef(pLookup, NiPointer<TESObjectREFR>::Adopt());
    if (pCellData && spRef && spRef->Get3D() && spRef->Get3D()->IsLight()) {
        FUN_1400296c0(reinterpret_cast<ObjectRefHandleArray*>(pCellData->FlickeringLights), ahRef);
    }
}
}   // namespace f4m_1403e19d0

// @f4 0x1403e1ae0
#pragma push_macro("FOUR_SLOTS")
#pragma push_macro("SIXTEEN_SLOTS")
namespace f4m_1403e1ae0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned int uiPrevious;
  explicit MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
  ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

class NiColor {
public:
  float r, g, b;
  NiColor() {}
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  void Set(T *apObject) {
    T *pold = m_pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long m_uiRefCount;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->uiHandle = other.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
struct BSHandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern BSHandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned int uiindex = aHandle.uiHandle & 0x1fffff;
      unsigned int uiage = aHandle.uiHandle & 0x3e00000;
      BSHandleEntry &entry = DAT_1438cd030[uiindex];
      spSmartPointerOut.Set(static_cast<T *>(entry.pObject));
      if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiage ||
          (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != uiindex) {
        spSmartPointerOut.Set(0);
        aHandle.uiHandle = 0;
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.m_pObject != 0;
  }
};

class NiAVObject;
class NiNode;
class TESObjectLIGH : public TESForm {
public:
    char lightData[0x180];
    NiColor EmittanceColor;
};
class TESRegion : public TESForm {
public:
    char regionData[0x20];
    NiColor EmittanceColor;
};
class Sky {
public:
    char skyState[0xa8];
    NiColor SkyColor[19];
    static Sky* GetInstance();
    void AddSkyStaticReference(ObjectRefHandle ahRef);
};
#define FOUR_SLOTS(n) virtual void n##A(); virtual void n##B(); virtual void n##C(); virtual void n##D();
#define SIXTEEN_SLOTS(n) FOUR_SLOTS(n##A) FOUR_SLOTS(n##B) FOUR_SLOTS(n##C) FOUR_SLOTS(n##D)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SIXTEEN_SLOTS(slot74) SIXTEEN_SLOTS(slot90) SIXTEEN_SLOTS(slot106) SIXTEEN_SLOTS(slot122)
    virtual void slot138(); virtual void slot139();
    virtual NiNode* Get3D();
    TESForm* GetEmittanceSource();
    bool IsSkyStaticRef() const;
    char refData[0xb0];
    TESForm* pObjectReference;
};
extern void FUN_1427d6160(NiNode* apObject, NiColor* apColor);
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
struct NoOpPreviousValueFunctor {};
template<class V> struct RefMap {
    char tableState[0x20];
    void* table;
    bool SetAt(void*, unsigned, const ObjectRefHandle&, V const&, NoOpPreviousValueFunctor&);
    void Rehash();
    static unsigned Hash(const ObjectRefHandle& handle) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, handle.uiHandle, 0);
        return crc;
    }
    __forceinline void Set(const ObjectRefHandle& handle, V const& value) {
        unsigned crc = Hash(handle);
        NoOpPreviousValueFunctor previous;
        while (!SetAt(table, crc, handle, value, previous))
            Rehash();
    }

};
extern bool FUN_1403e64e0(void*, void*, unsigned, const ObjectRefHandle&, NiNode* const&, NoOpPreviousValueFunctor&);
extern void FUN_1403e9950(void*);
template<> inline bool RefMap<NiNode*>::SetAt(void* entries, unsigned hash, const ObjectRefHandle& key, NiNode* const& value, NoOpPreviousValueFunctor& previous) {
    return FUN_1403e64e0(this, entries, hash, key, value, previous);
}
template<> inline void RefMap<NiNode*>::Rehash() { FUN_1403e9950(this); }
extern bool FUN_1403e6650(void*, void*, unsigned, const ObjectRefHandle&, TESForm* const&, NoOpPreviousValueFunctor&);
extern void FUN_1403e9a60(void*);
template<> inline bool RefMap<TESForm*>::SetAt(void* entries, unsigned hash, const ObjectRefHandle& key, TESForm* const& value, NoOpPreviousValueFunctor& previous) {
    return FUN_1403e6650(this, entries, hash, key, value, previous);
}
template<> inline void RefMap<TESForm*>::Rehash() { FUN_1403e9a60(this); }
template<class V> struct EmittanceRefMap {
    void* allocatorState;
    RefMap<V> kernel;
};
struct LOADED_CELL_DATA {
    EmittanceRefMap<TESForm*> EmittanceSourceRefMap;
    EmittanceRefMap<NiNode*> EmittanceLightRefMap;
};
class TESObjectCELL : public TESForm {
public:
    char cellState[0xb0];
    LOADED_CELL_DATA* pLoadedData;
    void AddEmittanceRef(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x1403e1ae0
void TESObjectCELL::AddEmittanceRef(ObjectRefHandle ahRef) {
    MemoryContextScope memoryContext(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (pLoadedData && spref && spref->Get3D()) {
        if (spref->pObjectReference->cFormType == 0x22) {
            pLoadedData->EmittanceLightRefMap.kernel.Set(ahRef, spref->Get3D());
        } else {
            TESForm* psource = spref->GetEmittanceSource();
            NiColor* color = 0;
            bool saveSource = true;
            if (psource) {
                int type = static_cast<int>(psource->cFormType);
                switch (type) {
                case 0x22: color = &static_cast<TESObjectLIGH*>(psource)->EmittanceColor; break;
                case 0x3d: color = &static_cast<TESRegion*>(psource)->EmittanceColor; break;
                }
            }
            if (spref->IsSkyStaticRef()) {
                color = &Sky::GetInstance()->SkyColor[13];
                saveSource = false;
                Sky::GetInstance()->AddSkyStaticReference(ahRef);
            }
            if (color) {
                FUN_1427d6160(spref->Get3D(), color);
                if (saveSource)
                    pLoadedData->EmittanceSourceRefMap.kernel.Set(ahRef, psource);
            }
        }
    }
}
}   // namespace f4m_1403e1ae0
#pragma pop_macro("FOUR_SLOTS")
#pragma pop_macro("SIXTEEN_SLOTS")

// @f4 0x1403e1d70
namespace f4m_1403e1d70 {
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
class NiNode;
class TESForm;

// src: PC_PDB_2019 (TESBoundObject: its form type at 0x1a)
class TESBoundObject
{
public:
    char cFormData[0x1a];
    unsigned char cFormType;   // 0x1a
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, the base object at 0xe0)
class TESObjectREFR
{
public:
    __declspec(noalias) bool IsSkyStaticRef() const throw();
    __declspec(noalias) TESForm* GetEmittanceSource() throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xe0 - 0x30];
    TESBoundObject* pObjectReference;     // 0xe0: data.objectReference
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Sky)
class Sky
{
public:
    static Sky* GetInstance() throw();
    __declspec(noalias) void RemoveSkyStaticReference(BSPointerHandle<TESObjectREFR> ahRef) throw();
};

// src: PC_PDB_2019 (BSTDefaultScatterTable, BSTHashMapTraits, BSTHashMapBase)
template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
};

template <class Traits>
class BSTHashMapBase
{
public:
    __declspec(noalias) bool Remove(const typename Traits::key_type& arKey) throw();

    char cTableData[0x30];
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTDefaultScatterTable<Key, Value> > >
{
};

// src: PC_PDB_2019 (LOADED_CELL_DATA: the emittance map at 0x00, the light node map at 0x30; field names assumed)
struct LOADED_CELL_DATA
{
    BSTHashMap<BSPointerHandle<TESObjectREFR>, TESForm*> EmittanceSourceRefMap;   // 0x00
    BSTHashMap<BSPointerHandle<TESObjectREFR>, NiNode*> EmittanceLightRefMap;     // 0x30
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's current work context

// Sets the thread's work context for the scope and puts the previous one back after.
class ScopedThreadContext
{
public:
    explicit ScopedThreadContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedThreadContext() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

// src: PC_PDB_2019 (TESObjectCELL, 240 bytes: pLoadedData at 0xd0)
class TESObjectCELL
{
public:
    void RemoveEmittanceRef(BSPointerHandle<TESObjectREFR> ahRef);

    char cCellData[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
};

// Takes a reference out of the cell's emittance bookkeeping (or the sky's statics).
// src: PC_PDB_2019 0x1403e1d70
void TESObjectCELL::RemoveEmittanceRef(BSPointerHandle<TESObjectREFR> ahRef)
{
    ScopedThreadContext kContext(0x67);
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
    if (pLoadedData && spRef)
    {
        if (spRef->IsSkyStaticRef())
            Sky::GetInstance()->RemoveSkyStaticReference(ahRef);
        else if (spRef->pObjectReference->cFormType == 0x22)
            pLoadedData->EmittanceLightRefMap.Remove(ahRef);
        else if (spRef->GetEmittanceSource())
            pLoadedData->EmittanceSourceRefMap.Remove(ahRef);
    }
}
}   // namespace f4m_1403e1d70

// @f4 0x1403e1fc0
namespace f4m_1403e1fc0 {
class MemoryManager;
extern bool FUN_14000ab60(void * aHandle, void * spSmartPointerOut);
extern void FUN_1403e80b0(void *self, void * item, void * apAllocateFn, void * apArg);
extern void FUN_141b0f450(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
struct TESObjectREFR;
struct ReferenceMethods {
    void *formMethods[13];
    void (*AddChange)(TESObjectREFR *, unsigned);
};
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff))
            DeleteThis();
    }
};
struct TESObjectREFR {
    ReferenceMethods *vtable;
    char formState[24];
    BSHandleRefObject handleRef;
};
struct ReferenceOwner {
    TESObjectREFR *ref;
    explicit ReferenceOwner(TESObjectREFR *p) : ref(p) {}
    ~ReferenceOwner() { if (ref) ref->handleRef.DecRefCount(); }
};
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template<class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSSimpleList<RefHandle> RefList;
struct RefNode : RefList {
    static void *operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size, 0, false);
    }
    static RefList MakeNode(const RefHandle &handle) {
        RefList value = { handle, 0 };
        return value;
    }
    RefNode(const RefHandle &handle) : RefList(MakeNode(handle)) {}
};
struct LOADED_CELL_DATA {
    char cellData[0x198];
    RefList ActivatingRefs;
};
struct TESObjectCELL {
    char cellState[0xd0];
    LOADED_CELL_DATA *pLoadedData;
    void AddActivatingRef(RefHandle ahRef);
};

// src: PC_PDB_2019 0x1403e1fc0
void TESObjectCELL::AddActivatingRef(RefHandle ahRef)
{
    MemoryContext context(103);
    if (!pLoadedData)
        return;
    RefList *list = &pLoadedData->ActivatingRefs;
    RefList *last = 0;
    for (; list; list = list->m_pkNext) {
        if (!(list->m_pkNext || list->m_item.iBits)) break;
        if (list->m_item.iBits == ahRef.iBits) return;
        last = list;
    }
    TESObjectREFR *resolved = 0;
    FUN_14000ab60(&ahRef, &resolved);
    ReferenceOwner spref(resolved);
    if (spref.ref)
        spref.ref->vtable->AddChange(spref.ref, 0x04000000);
    if (last) {
        FUN_1403e80b0(last, &ahRef, 0, 0);
    } else {
        last = &pLoadedData->ActivatingRefs;
        if (ahRef.iBits) {
            if (last->m_item.iBits) {
                RefList *node = new RefNode(last->m_item);
                node->m_pkNext = last->m_pkNext;
                last->m_pkNext = node;
                last->m_item = ahRef;
            } else {
                last->m_item = ahRef;
            }
        }
    }
}
}   // namespace f4m_1403e1fc0
