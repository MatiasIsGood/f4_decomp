// src/f4staging/f4blk_1412e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1412e37c0
namespace f4m_1412e37c0 {
class TESObjectREFR;

class TESForm
{
public:
    virtual ~TESForm();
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
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual TESObjectREFR* AsReference();
};

class ObjectRefHandle
{
public:
    uint32_t handle;
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}
};

extern ObjectRefHandle DAT_1438cce04;

class ExtraDataList
{
public:
    ObjectRefHandle FUN_14008b660();
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
    uint8_t pad30[0xb0];
    TESForm* baseObject;        // +0xe0
    uint8_t padE8[0x18];
    ExtraDataList* extraList;   // +0x100
};

struct RawRefPtr
{
    TESObjectREFR* object;
    RawRefPtr() : object(0) {}
};

struct ReferencePointer
{
    TESObjectREFR* object;
    ReferencePointer(TESObjectREFR* p = 0) : object(p) {}
    ~ReferencePointer() { if (object) object->handleRef.DecRef(); }
};

class InventoryItem;
struct FindStackFunctor
{
    TESObjectREFR* reference;
    uint32_t unk08;
    uint16_t stackID;
    FindStackFunctor(TESObjectREFR* r) : reference(r), unk08(1), stackID(0) {}
};

TESForm* FUN_140152c90(uint32_t formID);
void FUN_14000ac90(const ObjectRefHandle& handle, RawRefPtr& reference);
InventoryItem* FUN_1403fdf70(TESObjectREFR* container, TESForm* object);
void FUN_1412e6140(InventoryItem* item, FindStackFunctor& functor);

static inline TESObjectREFR* ResolveHandle(const ObjectRefHandle& handle)
{
    RawRefPtr tmp;
    FUN_14000ac90(handle, tmp);
    return tmp.object;
}

namespace GameScript
{
class HandlePolicy
{
public:
    virtual ~HandlePolicy();
    virtual bool HandleIsType(uint32_t type, uint64_t handle);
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
    virtual TESForm* GetObjectForHandle(uint32_t type, uint64_t handle);

    void GetInventoryObjOrFormFromHandle(uint64_t ahCObj, TESObjectREFR*& arpContainer, uint16_t& arusUniqueID, TESForm*& arpForm);
};
}

// src: PC_PDB_2019 0x1412e37c0
void GameScript::HandlePolicy::GetInventoryObjOrFormFromHandle(uint64_t ahCObj, TESObjectREFR*& arpContainer, uint16_t& arusUniqueID, TESForm*& arpForm)
{
        arpContainer = 0;
    arusUniqueID = 0;
    arpForm = 0;
    if (!HandleIsType(0, ahCObj))
        return;
    if (static_cast<uint32_t>(ahCObj >> 48) == 1)
    {
        uint16_t index = static_cast<uint16_t>(ahCObj >> 32);
        TESForm* found = FUN_140152c90(static_cast<uint32_t>(ahCObj));
        TESObjectREFR* reference = found ? found->AsReference() : 0;
        arpContainer = reference;
        if (reference)
            arusUniqueID = index;
        return;
    }
    TESForm* handleObject = GetObjectForHandle(0, ahCObj);
    arpForm = handleObject;
    TESObjectREFR* reference = handleObject ? handleObject->AsReference() : 0;
    ObjectRefHandle ownerHandle = reference ? ObjectRefHandle(reference->extraList->FUN_14008b660()) : DAT_1438cce04;
    ReferencePointer spcontainer(ResolveHandle(ownerHandle));
    if (spcontainer.object && reference)
    {
        InventoryItem* item = FUN_1403fdf70(spcontainer.object, reference->baseObject);
        if (item)
        {
            FindStackFunctor findFunctor(reference);
            FUN_1412e6140(item, findFunctor);
            arusUniqueID = findFunctor.stackID;
            if (findFunctor.stackID)
            {
                arpContainer = spcontainer.object;
                arpForm = 0;
            }
        }
    }
}
}   // namespace f4m_1412e37c0

// @f4 0x1412e3960
namespace f4m_1412e3960 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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

class TESContainer;

class TESFile;
class TESBoundObject;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class TBO_InstanceData;
class TESObjectREFR;
template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;

// src: PC_PDB_2019 (TESForm, 0x20 bytes; its virtual functions up to IsReference, named as in the shared TESForm.h.
// Overloaded virtual functions are laid out in reverse order, so the non-const IsReference is declared first to sit at +0x198)
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * __formal);
    virtual bool LoadPartial(TESFile * __formal);
    virtual bool LoadEdit(TESFile * apFile);
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *,TESForm *,BSTDefaultScatterTable> * apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer * __formal) const;
    virtual void unresolved_vfunc_16();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * __formal);
    virtual void Revert(BGSLoadFormBuffer * __formal);
    virtual void InitItemImpl();
    virtual TESFile * GetRevertFile() const;
    virtual TESFile * GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(TBO_InstanceData const * __formal) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile * __formal);
    virtual void SavePreviewTransform(CHUNK_ID __formal);
    virtual void LoadPreviewTransform(TESFile * __formal);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();   // +0x198
    virtual const TESObjectREFR* IsReference() const;   // +0x190

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char pad_001b[0x5];
};

TESForm* FUN_140152c90(unsigned int auiFormID);   // TESForm::GetFormByNumericID

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

namespace GameScript
{
    namespace
    {
        struct FindUniqueIDVisitor;
    }
}

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, its base object at 0xe0, its extra data at 0x100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* apObject) const;
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    char cData030[0xb0];
    TESBoundObject* pObjectReference;   // 0xe0
    char cData0E8[0x18];
    ExtraDataList* pExtraList;          // 0x100
};

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    FUN_14000ac90(arHandle, spRefr);
    return spRefr;
}   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

namespace GameScript
{
    namespace
    {
        // Finds the unique ID of the inventory stack that holds a reference.
        struct FindUniqueIDVisitor
        {
            TESObjectREFR* pRefr;
            BSContainer::ForEachResult eResult;
            unsigned short usUniqueID;
        };

        TESObjectREFR* GetInventoryObjectRefr(unsigned short ausInventoryID, unsigned int auiContainerID);
    }

    // src: PC_PDB_2019 (GameScript::HandlePolicy; its virtual functions up to GetObjectForHandle)
    class HandlePolicy
    {
    public:
        virtual ~HandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahCObj) const;
        virtual void unresolved_vfunc_02();
        virtual void unresolved_vfunc_03();
        virtual void unresolved_vfunc_04();
        virtual void unresolved_vfunc_05();
        virtual void unresolved_vfunc_06();
        virtual void unresolved_vfunc_07();
        virtual void unresolved_vfunc_08();
        virtual void unresolved_vfunc_09();
        virtual void unresolved_vfunc_10();
        virtual void unresolved_vfunc_11();
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 ahCObj) const;

        void GetInventoryObjFromHandle(unsigned __int64 ahCObj, TESObjectREFR*& arpContainer, unsigned short& arusUniqueID, TESObjectREFR*& arpInWorldREFR);
    };

    // The container, inventory ID and reference of an inventory object's script handle: an inventory handle (type
    // 1 in its top 16 bits) holds the container's form ID and the inventory ID; any other names the reference itself.
    // src: PC_PDB_2019 0x1412e3960
    void HandlePolicy::GetInventoryObjFromHandle(unsigned __int64 ahCObj, TESObjectREFR*& arpContainer, unsigned short& arusUniqueID, TESObjectREFR*& arpInWorldREFR)
    {
        arpContainer = 0;
        arusUniqueID = 0;
        arpInWorldREFR = 0;
        if (HandleIsType(0x40, ahCObj))
        {
            if ((unsigned int)(ahCObj >> 48) == 1)
            {
                const unsigned int uiContainerID = (unsigned int)ahCObj;
                const unsigned short usInventoryID = (unsigned short)(ahCObj >> 32);
                TESForm* pForm = FUN_140152c90(uiContainerID);
                arpContainer = pForm ? pForm->IsReference() : 0;
                if (arpContainer)
                {
                    arusUniqueID = usInventoryID;
                    arpInWorldREFR = GetInventoryObjectRefr(usInventoryID, uiContainerID);
                }
            }
            else
            {
                arpInWorldREFR = static_cast<TESObjectREFR*>(GetObjectForHandle(0x40, ahCObj));
                if (arpInWorldREFR)
                {
                    NiPointer<TESObjectREFR> spContainer(GetSmartPointer(arpInWorldREFR->pExtraList->GetContainerReferenceHandle()));
                    if (spContainer)
                    {
                        const BGSInventoryItem* pItem = spContainer->GetInventoryItem(arpInWorldREFR->GetObjectReference());
                        if (pItem)
                        {
                            FindUniqueIDVisitor kVisitor = { arpInWorldREFR, BSContainer::Continue, 0 };
                            pItem->ForEachExtraList(kVisitor);
                            arusUniqueID = kVisitor.usUniqueID;
                            if (arusUniqueID)
                                arpContainer = spContainer;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1412e3960

// @f4 0x1412e3ad0
namespace f4m_1412e3ad0 {
typedef unsigned __int64 Handle;
struct Overwrite {};
extern void FUN_141b10830(unsigned *, Handle, unsigned);
extern __declspec(thread) unsigned DAT_146a8c9c0;
template <class V> struct Record {
  Handle key;
  V value;
  Record *next;
};
template <class V> struct RegistryMap {
  typedef Record<V> Entry;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  unsigned hash(Handle key) const {
    unsigned code;
    FUN_141b10830(&code, key, 0);
    return code;
  }
  bool lookup(Handle key, V &value) const {
    unsigned code = hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (code & (capacity - 1));
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
typedef RegistryMap<unsigned> Counts;
typedef RegistryMap<bool> Flags;
extern bool FUN_1412e6640(Counts *, Counts::Entry *, unsigned, const Handle &,
                          const unsigned &, const Overwrite &);
extern void FUN_1412e7e40(Counts *);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};
struct ScopedLock {
  BSSpinLock *guard;
  explicit ScopedLock(BSSpinLock &lock) : guard(&lock) { lock.Lock(); }
  ~ScopedLock() {
    if (guard)
      guard->Unlock();
  }
};
template <class T> struct HandleMap {
  void *policy;
  T table;
};
extern void FUN_1412e4f60(Handle);
namespace GameScript {
class HandlePolicy {
public:
  virtual ~HandlePolicy();
  virtual bool HandleIsType(unsigned, Handle) const;
  BSSpinLock kPersistLock;
  HandleMap<Counts> kPersistRefCount;
  HandleMap<Flags> kQueuedPromotes;
  void TemporaryPersistHandle(Handle);
};
} // namespace GameScript
// src: PC_PDB_2019 0x1412e3ad0
void GameScript::HandlePolicy::TemporaryPersistHandle(Handle auiHandle) {
  const Handle handle = auiHandle;
  if (!HandleIsType(64, handle) && !HandleIsType(164, handle))
    return;
  MemoryContext context(18);
  {
    ScopedLock guard(kPersistLock);
    unsigned foundCount = 0;
    unsigned uirefCount = 0;
    Counts &counts = kPersistRefCount.table;
    if (!counts.lookup(handle, foundCount) || (uirefCount = foundCount) == 0) {
      Flags &flags = kQueuedPromotes.table;
      bool queued;
      if (flags.lookup(handle, queued)) {
        unsigned code = flags.hash(handle);
        if (flags.entries) {
          Flags::Entry *e = flags.entries + (code & (flags.capacity - 1));
          if (e->next) {
            Flags::Entry *previous = 0;
            do {
              if (e->key == handle) {
                Flags::Entry *next = e->next;
                if (next == flags.sentinel) {
                  if (previous)
                    previous->next = flags.sentinel;
                  e->next = 0;
                } else {
                  e->next = 0;
                  memcpy_s(e, sizeof(*e), next, sizeof(*next));
                  next->next = 0;
                }
                ++flags.freeCount;
                break;
              }
              previous = e;
              e = e->next;
            } while (e != flags.sentinel);
          }
        }
      }
    }
    if (!foundCount) {
      uirefCount = ~0u;
      unsigned hash = counts.hash(handle);
      Overwrite overwrite;
      while (!FUN_1412e6640(&counts, counts.entries, hash, auiHandle,
                            uirefCount, overwrite))
        FUN_1412e7e40(&counts);
      FUN_1412e4f60(handle);
    }
  }
  context.restore();
}
}   // namespace f4m_1412e3ad0

// @f4 0x1412e3de0
namespace f4m_1412e3de0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// src: PC_PDB_2019 (the thread's memory context, saved and set for the scope)
class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern char DAT_14380b2ac;   // the end-of-chain marker of an empty scatter table

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() : entries(0) {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

// src: PC_PDB_2019 (BSTScatterTableKernel: the chained table itself)
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;

    BSTScatterTableKernel() : size(0), freeCount(0), lastFree(0), sentinel(reinterpret_cast<Entry*>(&DAT_14380b2ac)) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// src: PC_PDB_2019 (BSTScatterTableBase)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef typename Traits::Entry Entry;

    bool empty() const { return this->size - this->freeCount == 0; }

    template <class T>
    static void SwapValues(T& a, T& b)
    {
        T t = a;
        a = b;
        b = t;
    }
    void Swap(BSTScatterTableBase* apOther)
    {
        SwapValues(apOther->size, this->size);
        SwapValues(apOther->freeCount, this->freeCount);
        SwapValues(apOther->lastFree, this->lastFree);
        SwapValues(apOther->sentinel, this->sentinel);
        SwapValues(apOther->entries, this->entries);
    }

    template <class F>
    __forceinline void Clear(F& arFunctor)
    {
        Entry* pentry = this->entries;
        if (pentry) {
            uint32_t uiCount = this->size;
            while (uiCount) {
                --uiCount;
                if (pentry->next) {
                    arFunctor(pentry->first, pentry->second);
                    pentry->next = 0;
                }
                ++pentry;
            }
        } else {
            this->size = 0;
        }
        this->freeCount = this->size;
        this->lastFree = this->size;
    }

protected:
    ~BSTScatterTableBase();   // 0x1412e6d20

    template <class F>
    void ConditionalRemoveImpl(F& arFunctor);
};

struct BSTHashMapBase {
    uint64_t unk00;
};

// src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable>)
template <class K, class V>
class BSTHashMap : public BSTHashMapBase,
                   public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    void Swap(BSTHashMap& arOther) { BSTScatterTableBase::Swap(&arOther); }

    template <class F>
    void ConditionalRemove(F& arFunctor) { this->ConditionalRemoveImpl(arFunctor); }
};

namespace BSScript {
// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
};
}

namespace GameScript {
namespace {
bool PersistObject(unsigned __int64 auiHandle);
bool ReleaseObject(unsigned __int64 auiHandle);

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::HandlePromoteFunctor)
class HandlePromoteFunctor {
public:
    bool operator()(const unsigned __int64& akHandle, const bool& abValue) { return abValue ? PersistObject(akHandle) : ReleaseObject(akHandle); }
};

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::MergeHandlePromoteFunctor; operator() is 0x1412e7130)
class MergeHandlePromoteFunctor {
public:
    MergeHandlePromoteFunctor(BSTHashMap<unsigned __int64, bool>& arQueuedPromotes) : rQueuedPromotes(arQueuedPromotes) {}
    BSContainer::ForEachResult operator()(unsigned __int64 auiHandle, bool abPromote);

    BSTHashMap<unsigned __int64, bool>& rQueuedPromotes;
};
}

}


void FUN_1412e7d30(unsigned __int64* apKey, bool* apValue);   // unnamed: destroys one key/value pair

// @f4-second-body 0x1412e6d20
template <class Traits>
BSTScatterTableBase<Traits>::~BSTScatterTableBase()
{
    Entry* pentry = this->entries;
    if (pentry) {
        uint32_t uiCount = this->size;
        while (uiCount) {
            --uiCount;
            if (pentry->next) {
                FUN_1412e7d30(&pentry->first, &pentry->second);
                pentry->next = 0;
            }
            ++pentry;
        }
        MemoryManager::Instance().Deallocate(this->entries, false);
        this->size = 0;
        this->freeCount = 0;
        this->entries = 0;
        this->lastFree = 0;
    } else {
        this->size = 0;
        this->freeCount = 0;
        this->lastFree = 0;
    }
}

// @f4-second-body 0x1412e5940
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ConditionalRemoveImpl(F& arFunctor)
{
    Entry* pentry = 0;
    Entry* plast = 0;
    Entry* ptable = this->entries;
    if (ptable) {
        pentry = ptable;
        plast = ptable + this->size;
        while (pentry < plast && !pentry->next)
            ++pentry;
    }
    Entry* pend = ptable ? ptable + this->size : 0;
    while (pentry != pend) {
        if (arFunctor(pentry->first, pentry->second)) {
            Entry* pnext = pentry->next;
            if (pnext) {
                Entry* pvictim;
                if (pnext == this->sentinel) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pentry->first, 0);
                    Entry* phome = this->entries + (uiHash & (this->size - 1));
                    if (phome != pentry) {
                        while (phome->next != pentry)
                            phome = phome->next;
                        phome->next = this->sentinel;
                    }
                    pvictim = pentry;
                    ++pentry;
                } else {
                    pentry->first = pnext->first;
                    pentry->second = pnext->second;
                    pentry->next = pnext->next;
                    pvictim = pnext;
                    if (pvictim < pentry)
                        ++pentry;
                }
                pvictim->next = 0;
                ++this->freeCount;
            }
        } else {
            ++pentry;
        }
        while (pentry < plast && !pentry->next)
            ++pentry;
    }
}

namespace GameScript {
// src: PC_PDB_2019 (GameScript::HandlePolicy, 0xa8 bytes)
class HandlePolicy : public BSScript::IObjectHandlePolicy {
public:
    void UpdatePersistence();

    BSSpinLock kPersistLock;                                   // 0x08
    BSTHashMap<unsigned __int64, unsigned int> kPersistRefCount;   // 0x10
    BSTHashMap<unsigned __int64, bool> kQueuedPromotes;        // 0x40
    BSSpinLock RemapLock;                                      // 0x70
    BSTHashMap<unsigned int, unsigned int> ChangedFormIDs;     // 0x78
};
}

// src: PC_PDB_2019 0x1412e3de0
void GameScript::HandlePolicy::UpdatePersistence()
{
    AutoMemContext kmemContext(0x12);
    BSTHashMap<unsigned __int64, bool> kprocessingPromotes;
    {
        BSAutoLock<BSSpinLock> klock(kPersistLock);
        kQueuedPromotes.Swap(kprocessingPromotes);
    }

    HandlePromoteFunctor promoteFunctor;
    kprocessingPromotes.ConditionalRemove(promoteFunctor);

    if (!kprocessingPromotes.empty())
    {
        BSAutoLock<BSSpinLock> klock(kPersistLock);
        if (kQueuedPromotes.empty())
        {
            kprocessingPromotes.Swap(kQueuedPromotes);
        }
        else
        {
            MergeHandlePromoteFunctor mergePromoteFunctor(kQueuedPromotes);
            kprocessingPromotes.Clear(mergePromoteFunctor);
        }
    }
}
}   // namespace f4m_1412e3de0

// @f4 0x1412e3fc0
namespace f4m_1412e3fc0 {
typedef unsigned __int64 Handle;
extern __declspec(thread) unsigned DAT_146a8c9c0;

class BSInputEnableLayer;
extern unsigned int FUN_141b22460(BSInputEnableLayer *self) throw();
struct MemoryManager {
  void FUN_141b0f450(unsigned *) throw();
  void FUN_141b0f2e0(void *, bool) throw();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

template <class V> struct Record {
  Handle key;
  V value;
  Record *next;
};
template <class V> struct RegistryMap {
  typedef Record<V> Entry;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  template <class F> void Clear(F aFunctor) {
    if (entries) {
      Entry *e = entries;
      unsigned n = capacity;
      while (n--) {
        if (e->next) {
          aFunctor(e->key, e->value);
          e->next = 0;
        }
        ++e;
      }
    } else {
      capacity = 0;
    }
    freeCount = capacity;
    lastFree = capacity;
  }
};
extern void FUN_1412e7d30(const Handle &, const bool &) throw();
extern void FUN_1412e7d20(const Handle &, const unsigned &) throw();

template <class T> struct HandleMap {
  void *policy;
  T table;
};
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && !FUN_141b22460(p)) {
      if (DAT_1438cce00 != 2)
        DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
      DAT_1438cc980.FUN_141b0f2e0(p, false);
    }
  }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Clear() {
    if (data) {
      T *items = static_cast<T *>(data);
      unsigned n = size;
      for (unsigned i = 0; i < n; ++i)
        items[i].~T();
      Deallocate();
      size = 0;
    }
  }
};
extern BSTArray<BSTSmartPointer<BSInputEnableLayer> > DAT_145adcab0;

namespace GameScript {
class HandlePolicy {
public:
  virtual ~HandlePolicy();
  BSSpinLock kPersistLock;
  HandleMap<RegistryMap<unsigned> > kPersistRefCount;
  HandleMap<RegistryMap<bool> > kQueuedPromotes;
  void DropAllPersistenceData();
};
} // namespace GameScript

// src: PC_PDB_2019 0x1412e3fc0
void GameScript::HandlePolicy::DropAllPersistenceData() {
  MemoryContext context(18);
  {
    BSAutoLock<BSSpinLock> lock(kPersistLock);
    kPersistRefCount.table.Clear(FUN_1412e7d20);
    kQueuedPromotes.table.Clear(FUN_1412e7d30);
    DAT_145adcab0.Clear();
  }
  context.restore();
}
}   // namespace f4m_1412e3fc0
