// src/f4staging/f4blk_141470000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14147b100
#pragma push_macro("VSLOT")
namespace f4m_14147b100 {
// GameScript::DistanceEventHandler::DumpEventInformationToLog: builds the indented line prefix ("%s\t"), logs the
// handler line through a cached error message (severity kInfo), then under DistanceLock asks every distance event to
// dump itself if it matches the object/script, passing the VM.
// No exception frame in the game: builds without /EHsc. Port of the matched LOSEventHandler twin 0x141330eb0.
// Q14: CachedErrorMessageImpl<lambda_6706071d475a9d1117345e8a9240351a>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern DAT_142db5f70 as the vptr (user OK 2026-12-03).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char,64,FixedLengthMemoryManagementPol>: 64-byte buffer, pString +0x40, length/max +0x48)
template <class T, int SIZE, class Pol>
class BSStringT {
public:
    BSStringT() : pString(0), uiLength(0), uiMaxLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : ""; }

    T Buffer[SIZE];
    T* pString;
    unsigned short uiLength;
    unsigned short uiMaxLength;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    operator bool() const { return ptr != 0; }
};

template <class T>
class BSTArrayConstIterator {
    const T* current;
public:
    explicit BSTArrayConstIterator(const T* p) : current(p) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IObjectHandlePolicy;

class IVirtualMachine {
public:
#define VSLOT(n) virtual void VirtualSlot##n();
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50)
#undef VSLOT
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;   // +0x198
};
}

extern const void* const DAT_142db5f70[];   // vtable of CachedErrorMessageImpl<lambda_6706071d475a9d1117345e8a9240351a>

namespace GameScript {
namespace Internal {
class DistanceEventData {
public:
    void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                            const BSScript::IVirtualMachine& arVM) const;
};
}

class DistanceEventHandler {
public:
    virtual ~DistanceEventHandler();
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock DistanceLock;
    BSTArray<BSTSmartPointer<Internal::DistanceEventData> > DistanceEventA;
};

// the log lambda's closure: [apLinePrefix]
struct DumpEventInformationClosure_14147b100 {
    const char* apLinePrefix;
    static const void* const* Vtable() { return DAT_142db5f70; }
};
}

// src: PC_PDB_2019 0x14147b100
void GameScript::DistanceEventHandler::DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const {
    BSStringT<char, 64, FixedLengthMemoryManagementPol> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);
    DumpEventInformationClosure_14147b100 kFunctor = { apLinePrefix };
    arLogger.PostError(kFunctor, BSScript::ErrorLogger::kInfo);
    BSAutoLock<BSSpinLock> kLocker(DistanceLock);
    for (auto& spEvent : DistanceEventA) {
        if (spEvent)
            spEvent->DumpToLogIfMatches(indentedPrefix.c_str(), aObject, aScriptName, *pVM);
    }
}
}   // namespace f4m_14147b100
#pragma pop_macro("VSLOT")

// @f4 0x14147b260
namespace f4m_14147b260 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs)
    {
        if (this != &aRhs)
            pEntry = aRhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* operator->() const { return pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            RefManager<T>::Acquire(aOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* pPtr;
};

namespace BSScript {
class IVirtualMachine;

class Object {
public:
    ~Object();

    static void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

    void IncRef();
    uint32_t DecRef();
};
}

namespace GameScript {
namespace Internal {

class DistanceEventData {
public:
    enum EventType {};

    DistanceEventData(const BSTSmartPointer<BSScript::Object>& apObject, uint64_t ahObj1, uint64_t ahObj2, EventType aeType, float afDistance)
        : uiRefCount(0), spObject(apObject), hObj1(ahObj1), hObj2(ahObj2), fDistanceSquared(afDistance * afDistance), eType(aeType)
    {
    }
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;                              // guess
    BSTSmartPointer<BSScript::Object> spObject;   // guess
    uint64_t hObj1;                               // guess
    uint64_t hObj2;                               // guess
    float fDistanceSquared;                       // guess
    EventType eType;                              // guess
};

}

template <class T>
struct BSTSingletonSDMOpStaticBuffer;

template <class T, template <class> class Policy>
struct BSTSingletonSDM {
    uint8_t cUnknown;   // meaning unknown
};

class DistanceEventHandler : public BSTSingletonSDM<DistanceEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~DistanceEventHandler();

private:
    void RegisterForDistanceEventImpl(const BSTSmartPointer<BSScript::Object>& apObject, uint64_t ahObj1, uint64_t ahObj2, uint8_t aeType, float afDistance);

    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    BSSpinLock DistanceLock;
    BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator> DistanceEventA;
};

// src: PC_PDB_2019 0x14147b260
void DistanceEventHandler::RegisterForDistanceEventImpl(const BSTSmartPointer<BSScript::Object>& apObject, uint64_t ahObj1, uint64_t ahObj2, uint8_t aeType, float afDistance)
{
    if (aeType < 2) {
        Internal::DistanceEventData::EventType eType = static_cast<Internal::DistanceEventData::EventType>(aeType);
        BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator>& rEvents = DistanceEventA;
        BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator>::iterator it(0);
        it = rEvents.begin();
        BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator>::iterator itEnd = rEvents.end();
        for (; it != itEnd; ++it) {
            Internal::DistanceEventData* pData = it->pPtr;
            if (pData && pData->spObject.pPtr == apObject.pPtr
                && ((ahObj1 == pData->hObj1 && ahObj2 == pData->hObj2) || (ahObj1 == pData->hObj2 && ahObj2 == pData->hObj1))
                && pData->eType == eType) {
                pData->fDistanceSquared = afDistance * afDistance;
                return;
            }
        }
        BSTSmartPointer<Internal::DistanceEventData> spData(new Internal::DistanceEventData(apObject, ahObj1, ahObj2, eType, afDistance));
        DistanceEventA.Add(spData);
    }
}

}
}   // namespace f4m_14147b260

// @f4 0x14147b6c0
namespace f4m_14147b6c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void *FUN_14147e820(void *, unsigned);
class BSFixedString {
  void *entry;

public:
  BSFixedString();
  ~BSFixedString();
};
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const;
  virtual size_t GetPosition() const;
  virtual unsigned Seek(size_t, unsigned) const;
  virtual unsigned Read(size_t, void *) const;
  template <class T> bool read(T &value) const {
    T local;
    if (Read(sizeof(T), &local))
      return false;
    value = local;
    return true;
  }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->count);
  }
  ~BSTSmartPointer() {
    if (ptr)
      ptr->Release();
  }
  void operator=(T *rhs) {
    if (rhs != ptr) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->count);
      ptr = rhs;
      if (old)
        old->Release();
    }
  }
  T *operator->() const { return ptr; }
};
namespace BSScript {
struct IHandleReaderWriter {
  struct Methods {
    void *previous[3];
    bool (*read)(const IHandleReaderWriter *, const BSStorage &,
                 unsigned __int64 &);
  } *methods;
};
class IVMSaveLoadInterface {
public:
  struct Methods {
    void *previous[11];
    bool (*resolve)(const IVMSaveLoadInterface *, unsigned __int64, void *);
  } *methods;
};
class IVirtualMachine {
public:
  struct Methods {
    void *previous[61];
    void (*post)(IVirtualMachine *, const void *, unsigned);
  } *methods;
};
} // namespace BSScript
extern const char DAT_142db5d40[];
extern char DAT_142d8dce0[], DAT_142db5f28[];
extern void FUN_14270a120(void *);
extern void FUN_14270a140(void *);
struct CachedError {
  struct Header {
    void *table;
    const void *payload;
    Header(void *vt, const void *data) {
      FUN_14270a120(this);
      table = vt;
      payload = data;
    }
    ~Header() { FUN_14270a140(this); }
  } header;
  BSFixedString text;
  CachedError(void *vt, const void *data) : header(vt, data) {}
};
namespace GameScript {
namespace Internal {
class DistanceEventData {
public:
  volatile long count;
  void *pObject;
  unsigned __int64 hObj1, hObj2;
  float fDistanceSq;
  unsigned eEventType;
  DistanceEventData()
      : count(0), pObject(0), hObj1(0), hObj2(0), fDistanceSq(0),
        eEventType(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
  void Release() {
    if (!_InterlockedDecrement(&count))
      FUN_14147e820(this, 1);
  }
  static bool LoadAndCreate(const BSStorage &,
                            const BSScript::IVMSaveLoadInterface &,
                            const BSScript::IHandleReaderWriter &,
                            BSScript::IVirtualMachine &,
                            BSTSmartPointer<DistanceEventData> &);
};
// src: PC_PDB_2019 0x14147b6c0
bool DistanceEventData::LoadAndCreate(
    const BSStorage &aStorage,
    const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
    const BSScript::IHandleReaderWriter &aHandleReaderWriter,
    BSScript::IVirtualMachine &arVM,
    BSTSmartPointer<DistanceEventData> &arNewData) {
  BSTSmartPointer<DistanceEventData> data(new DistanceEventData);
  unsigned __int64 uiobjectID = 0;
  struct StoredEventType {
    unsigned char value;
  } storedEventType;
  bool loaded =
      aStorage.read(uiobjectID) &&
      aHandleReaderWriter.methods->read(&aHandleReaderWriter, aStorage,
                                        data->hObj1) &&
      aHandleReaderWriter.methods->read(&aHandleReaderWriter, aStorage,
                                        data->hObj2) &&
      (aStorage.Read(sizeof(storedEventType), &storedEventType) == 0) &&
      storedEventType.value < 2;
  if (loaded) {
    data->eEventType = storedEventType.value;
    loaded = aStorage.read(data->fDistanceSq);
  }
  if (data->fDistanceSq < 0) {
    {
      CachedError message(DAT_142d8dce0, DAT_142db5d40);
      arVM.methods->post(&arVM, &message, 1);
    }
    data->fDistanceSq = -data->fDistanceSq;
  }
  if (loaded) {
    if (aSaveLoadInterface.methods->resolve(&aSaveLoadInterface, uiobjectID,
                                            &data->pObject))
      arNewData = data.ptr;
    else {
      arNewData = 0;
      const unsigned __int64 *id = &uiobjectID;
      CachedError message(DAT_142db5f28, &id);
      arVM.methods->post(&arVM, &message, 2);
    }
  } else
    arNewData = 0;
  return loaded;
}
} // namespace Internal
} // namespace GameScript
}   // namespace f4m_14147b6c0

// @f4 0x14147bbd0
namespace f4m_14147bbd0 {
class HandleManager;
class TESBoundObject;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

namespace BGSInventoryListEvent {
    class Event;
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1 & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> kSinks;
    BSTArray<BSTEventSink<T>*> kPendingRegisters;
    BSTArray<BSTEventSink<T>*> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder() {}
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    void* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObj = 0) : m_pObject(apObj) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    TESQuest* GetOwningQuest() const { return pOwningQuest; }

    void* aliasName;
    TESQuest* pOwningQuest;
    uint32_t aliasID;
};

class BGSRefAlias : public BGSBaseAlias {
};

namespace BSScript {
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 ahObj) const;
};
}

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& arHandle) {
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    return spRef;
}

namespace GameScript {
namespace Internal {
class DistanceEventData {
    static bool GetObjectA(unsigned __int64 ahObj, const BSScript::IObjectHandlePolicy& aHandlePolicy, TESObjectREFR*& arpReference);
};

// src: PC_PDB_2019 0x14147bbd0
bool DistanceEventData::GetObjectA(unsigned __int64 ahObj, const BSScript::IObjectHandlePolicy& aHandlePolicy, TESObjectREFR*& arpReference)
{
    arpReference = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(0x40, ahObj));
    if (!arpReference) {
        BGSRefAlias* paliasedObj = static_cast<BGSRefAlias*>(aHandlePolicy.GetObjectForHandle(0xa1, ahObj));
        TESQuest* pQuest = paliasedObj ? paliasedObj->GetOwningQuest() : 0;
        if (pQuest) {
            NiPointer<TESObjectREFR> spRef = LookupRefByHandle(pQuest->GetAliasedRef(paliasedObj->aliasID));
            arpReference = spRef;
            return arpReference != 0;
        }
    }
    return true;
}
}
}
}   // namespace f4m_14147bbd0

// @f4 0x14147bf20
namespace f4m_14147bf20 {
// FUN_14147bf20 (Game/Script/EventHandlers/BGSGameScriptDistanceEventHandler.cpp): the DistanceEventHandler lambda
// that sends a script its OnDistanceLessThan / OnDistanceGreaterThan event, with a functor that fills in the two
// references and the distance as the event's arguments.

class ScrapHeap
{
public:
    void* Allocate(size_t size, size_t alignment);
};

// src: PC_PDB_2019 (MemoryManager, only what the scrap allocator uses)
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    template <class T> friend struct BSTThreadScrapSTLAllocator;
};

extern unsigned int DAT_1438cce00;   // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;  // MemoryManager singleton

// src: RTTI (BSTThreadScrapSTLAllocator<T>: STL allocator over the thread's scrap heap)
template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return static_cast<T*>(DAT_1438cc980.GetThreadScrapHeap()->Allocate(count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};

class TESObjectREFR;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class Variable;
    class Object;

    // src: PC_PDB_2019 (reference counted callback; the count is at +8)
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        volatile long uiRefCount;   // 08
    };
}

template <class T> class BSScrapArray;
class BSFixedString;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// The functor that fills in the event's arguments: it captures the references, the handler lambda and the distance.
// src: RTTI (lambda_a3690e09...)
struct DistanceArgumentsFunctor
{
    TESObjectREFR** ppObj1;
    const void* pOwner;
    TESObjectREFR** ppObj2;
    float* pfDistance;
};

extern const void* DAT_142db5fc8;   // the _Func_impl vtable of that lambda

// std::_Callable_base / _Callable_obj: hold the stored functor.
struct CallableBase
{
    template <class T> CallableBase(T&& aVal) : object(aVal) {}
    DistanceArgumentsFunctor object;
};
struct Callable : CallableBase
{
    template <class T> Callable(T&& aVal) : CallableBase(aVal) {}
};

// std::_Func_base: the implementation's vtable.
struct FuncImplBase
{
    FuncImplBase(const void* apVtable) : vftable(apVtable) {}

    const void* vftable;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>
struct DistanceArgumentsFuncImpl : FuncImplBase
{
    DistanceArgumentsFuncImpl(const DistanceArgumentsFunctor& func,
        const BSTThreadScrapSTLAllocator<DistanceArgumentsFuncImpl>& al = BSTThreadScrapSTLAllocator<DistanceArgumentsFuncImpl>())
        : FuncImplBase(&DAT_142db5fc8), callee(func), allocator(al)
    {
    }

    Callable callee;
    BSTThreadScrapSTLAllocator<DistanceArgumentsFuncImpl> allocator;
};

// std::function over the thread scrap heap.  src: PC_PDB_2019
template <class Sig>
class BSTThreadScrapFunction
{
public:
    struct Impl
    {
        virtual void* Copy(void* apWhere) const = 0;
        virtual void* Move(void* apWhere) = 0;
        virtual bool Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
        virtual const void* Target_type() const = 0;
        virtual void Delete_this(bool abDeallocate) = 0;
    };

    BSTThreadScrapFunction(const DistanceArgumentsFunctor& func)
    {
        BSTThreadScrapSTLAllocator<DistanceArgumentsFuncImpl> al;
        void* pWhere = al.allocate(1);
        DistanceArgumentsFuncImpl* ptr = ::new (pWhere) DistanceArgumentsFuncImpl(func);
        pImpl = reinterpret_cast<Impl*>(ptr);
    }
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->Delete_this(pImpl != reinterpret_cast<Impl*>(this));
    }

    void* space[3];   // small-object storage
    Impl* pImpl;      // 18
};

namespace BSScript
{
    // src: PC_PDB_2019 (IVirtualMachine, reduced: slots 1-44 only keep the slot numbers)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void VirtualSlot12();
        virtual void VirtualSlot13();
        virtual void VirtualSlot14();
        virtual void VirtualSlot15();
        virtual void VirtualSlot16();
        virtual void VirtualSlot17();
        virtual void VirtualSlot18();
        virtual void VirtualSlot19();
        virtual void VirtualSlot20();
        virtual void VirtualSlot21();
        virtual void VirtualSlot22();
        virtual void VirtualSlot23();
        virtual void VirtualSlot24();
        virtual void VirtualSlot25();
        virtual void VirtualSlot26();
        virtual void VirtualSlot27();
        virtual void VirtualSlot28();
        virtual void VirtualSlot29();
        virtual void VirtualSlot30();
        virtual void VirtualSlot31();
        virtual void VirtualSlot32();
        virtual void VirtualSlot33();
        virtual void VirtualSlot34();
        virtual void VirtualSlot35();
        virtual void VirtualSlot36();
        virtual void VirtualSlot37();
        virtual void VirtualSlot38();
        virtual void VirtualSlot39();
        virtual void VirtualSlot40();
        virtual void VirtualSlot41();
        virtual void VirtualSlot42();
        virtual void VirtualSlot43();
        virtual void VirtualSlot44();
        virtual void SendEvent(const BSTSmartPointer<Object>& arspObject, const BSFixedString& arEventName,
            const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs,
            const BSTSmartPointer<IStackCallbackFunctor>& arspCallback);   // 168
    };
}

namespace GameScript
{
    namespace Internal
    {
        namespace DistanceEventData
        {
            // src: PC_PDB_2019
            enum EventType
            {
                kLessThan = 0,
                kGreaterThan = 1
            };
        }
    }

    // src: PC_PDB_2019 (DistanceEventHandler, reduced)
    class DistanceEventHandler
    {
    public:
        virtual ~DistanceEventHandler();

        void* pSingletonBase;                    // 08
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 10
    };
}

extern BSFixedString DAT_145adf6f8;   // "OnDistanceLessThan"
extern BSFixedString DAT_145adf700;   // "OnDistanceGreaterThan"

// The handler's lambda: captures the handler.
struct DistanceEventSender
{
    void FUN_14147bf20(const BSTSmartPointer<BSScript::Object>& arspObject, TESObjectREFR* apObj1, TESObjectREFR* apObj2,
        float afDistance, GameScript::Internal::DistanceEventData::EventType aeType) const;

    GameScript::DistanceEventHandler* pHandler;
};

void DistanceEventSender::FUN_14147bf20(const BSTSmartPointer<BSScript::Object>& arspObject, TESObjectREFR* apObj1,
    TESObjectREFR* apObj2, float afDistance, GameScript::Internal::DistanceEventData::EventType aeType) const
{
    DistanceArgumentsFunctor functor = { &apObj1, this, &apObj2, &afDistance };
    BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> argFunctor(functor);
    pHandler->spVM->SendEvent(arspObject,
        aeType == GameScript::Internal::DistanceEventData::kLessThan ? DAT_145adf6f8 : DAT_145adf700, argFunctor,
        BSTSmartPointer<BSScript::IStackCallbackFunctor>());
}
}   // namespace f4m_14147bf20
