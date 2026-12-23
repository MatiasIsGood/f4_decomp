// src/f4staging/f4blk_140570000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14057b100
namespace f4m_14057b100 {
// src: PDB 1.10.155
class TESQuest;
class TESObjectCELL;
class TESPackage;
class TESFaction;
class SpellItem;
class BGSMessage;
class TESCondition;
class BGSLocation;
class BGSStoryEvent;
class BSFixedStringCS;
class BSExtraData;
class BGSRefAlias;
class Actor;

class AIProcess {
public:
    bool QTalkingtoPC() const;
    bool IsRunningRunOnce() const;
    void SetProcedureEvalTimer(float elapsed);
};

class Calendar {
public:
    unsigned GetHoursPassed() const;
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool includeBuffered);
};

template<class T, class Allocator> class BSTArray;

template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned handle;
};

template<class T, class Handle>
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    unsigned uiAliasID;
    unsigned uiFlags;
    unsigned short eFillType;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    struct GenericFillData {
        uint64_t iData1;
        uint64_t iData2;
        uint64_t iData3;
    } FillData;
    TESCondition* pConditions;
    void ApplyToRef(RefHandle ahRef, bool abRecalc) const;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};

struct BaseExtraList {
    bool HasExtra(unsigned char type) const;
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned owningThread;
    unsigned lockState;
};

class ExtraDataList {
public:
    bool IsInAlias(const BGSRefAlias* alias) const;
    class ExtraTextDisplayData* GetTextData() const;

    unsigned refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool HasNonStartsEnabledAlias() const;
    bool GetRefRespawns() const;
    void AddQuestAlias(TESQuest*, const BGSRefAlias*, const BSTArray<TESPackage*, BSTArrayHeapAllocator>*);
    void AddAliasContainerToInventory(class TESContainer*, TESQuest*, unsigned);
    void SetTextData(BGSMessage*, TESQuest*, unsigned);
    void UpdateCachedAttractFormFlag();
    bool HasRadioExtra() const;
    Actor* AsActor();

    char referenceComponents[0x88];
    TESObjectCELL* pParentCell;
    char referenceData[0x40];
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class Actor : public TESObjectREFR {
public:
    bool ShouldReset(unsigned hours, bool checkRespawn) const;
    void HandleActorReset(bool recalc);
    void SetFactionRank(TESFaction*, char);
    bool AddSpell(SpellItem*);
    void EndInterruptPackage(bool evaluate);
    void EvaluatePackage(bool force, bool reset);

    char actorComponents[0x1f0];
    AIProcess* pCurrentProcess;
    char processData[0x134];
    unsigned uiFlags;
    unsigned uiMoreFlags;
    char actorRuntimeData[0x34];
    unsigned iLastSeenTime;
};

inline Actor* TESObjectREFR::AsActor() {
    const unsigned characterFormType = 65;
    return cFormType == characterFormType ? static_cast<Actor*>(this) : nullptr;
}

class TESQuest : public TESForm {
public:
    unsigned GetNextInstanceID() const {
        return pStartEventData ? uiCurrentInstanceID + 1 : uiCurrentInstanceID;
    }

    char questComponents[0x30];
    unsigned uiCurrentInstanceID;
    char questData[0x27c];
    const BGSStoryEvent* pStartEventData;
};

class TESContainer : public BaseFormComponent {
public:
    void** pContainerObjects;
    unsigned uiNumContainerObjects;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

class BSFixedStringCS {
public:
    unsigned QLength() const;
    BSStringPool::Entry* pData;
};

class ExtraTextDisplayData : public BSExtraData {
public:
    bool CanReplace(const TESQuest* quest, unsigned instance) const {
        if (pOwnerQuest && (pOwnerQuest != quest || uiOwnerInstance == instance))
            return false;
        return !(usFlags & 1) || !DisplayName.QLength();
    }

    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    unsigned uiOwnerInstance;
};

template<class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    T* m_pObject;
};

class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(RefHandle& handle, NiPointer<T>& result);
    typedef T Object;
};

template<class Manager>
class BSPointerHandleSmartPointer : public NiPointer<typename Manager::Object> {
public:
    explicit BSPointerHandleSmartPointer(RefHandle& handle) {
        Manager::GetSmartPointer(handle, *this);
    }
};

class AliasReference {
public:
    // Own the reference acquired by the handle lookup.
    explicit AliasReference(NiPointer<TESObjectREFR>& source) : object(source.m_pObject) {}
    ~AliasReference() {
        if (object)
            object->DecRefCount();
    }

    operator TESObjectREFR*() const { return object; }
    TESObjectREFR* operator->() const { return object; }

private:
    TESObjectREFR* object;
};

namespace RadioManager {
    void RegisterRadioTransmitter(TESObjectREFR& ref, unsigned formID, TESObjectREFR* parent);
}

template<unsigned Bit>
inline bool TestFlag(unsigned flags) {
    return (flags >> Bit) & 1;
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
};

template<class T>
struct AliasMap {
    struct Entry {
        const BGSRefAlias* Key;
        T* Value;
        Entry* pNext;
    };

    static Entry* Find(const BGSRefAlias* alias, Entry* const& pTable, const unsigned& uiSize,
                       Entry* const& pTerminator) {
        if (!pTable)
            return nullptr;
        unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(alias) >> 3);
        Entry* entry = pTable + (hash & (uiSize - 1));
        if (!entry || !entry->pNext)
            return nullptr;
        const Entry* end = pTerminator;
        Entry* result = nullptr;
        do {
            if (entry->Key == alias) {
                result = entry;
                break;
            }
            entry = entry->pNext;
        } while (entry && entry != end);
        return result;
    }

    static bool Get(const BGSRefAlias* alias, Entry* const& table, const unsigned& size,
                    Entry* const& end, T*& value) {
        const Entry* found = Find(alias, table, size, end);
        if (!found)
            return false;
        value = found->Value;
        return true;
    }
};

typedef AliasMap<TESContainer> Containers;
typedef AliasMap<BSTArray<SpellItem*, BSTArrayHeapAllocator> > Spells;
typedef AliasMap<BSTArray<TESFaction*, BSTArrayHeapAllocator> > Factions;
typedef AliasMap<const BSTArray<TESPackage*, BSTArrayHeapAllocator> > Packages;
typedef AliasMap<BGSMessage> DisplayNames;

extern unsigned DAT_14371419c, DAT_1437141cc, DAT_1437141fc, DAT_14371422c, DAT_14371428c;
extern Containers::Entry *DAT_1437141b8, *DAT_1437141a8;
extern Spells::Entry *DAT_1437141e8, *DAT_1437141d8;
extern Factions::Entry *DAT_143714218, *DAT_143714208;
extern Packages::Entry *DAT_143714248, *DAT_143714238;
extern DisplayNames::Entry *DAT_1437142a8, *DAT_143714298;
extern Calendar* DAT_1458d0ac0;
extern TESObjectREFR* DAT_1459d6fd0;
extern TES* DAT_145aa4288;
enum MEM_CONTEXT { MC_GAME_QUESTS = 108 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

bool FUN_140153cc0(const TESForm*);

struct AutoMemContext {
    explicit AutoMemContext(MEM_CONTEXT context) : iOldMemContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }
    const MEM_CONTEXT iOldMemContext;
};

template<class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

inline bool TESObjectREFR::HasRadioExtra() const {
    const unsigned char radioExtraType = 0x64;
    ExtraDataList* extra = spExtraList;
    BSAutoReadLock lock(extra->ExtraRWLock);
    return extra->ExtraData.HasExtra(radioExtraType);
}

// src: PC_PDB_2019 0x14057b100
void BGSRefAlias::ApplyToRef(RefHandle ahRef, bool abRecalc) const {
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
    BGSMessage* displayName = nullptr;
    AutoMemContext memoryContext(MC_GAME_QUESTS);
    BSPointerHandleSmartPointer<RefManager> spref(ahRef);
    AliasReference ref(spref);
    if (ref && !ref->spExtraList->IsInAlias(this)) {
        Actor* actor = ref->AsActor();
        TESObjectCELL* parentCell;
        if (abRecalc && actor && !actor->HasNonStartsEnabledAlias() &&
            !TestFlag<12>(actor->uiMoreFlags) && !FUN_140153cc0(actor) &&
            (TestFlag<11>(actor->iFormFlags) || !(parentCell = actor->pParentCell) ||
             !DAT_145aa4288->IsCellLoaded(parentCell, false)) &&
            actor != DAT_1459d6fd0) {
            if (!actor->iLastSeenTime ||
                (actor->GetRefRespawns() && actor->ShouldReset(DAT_1458d0ac0->GetHoursPassed(), true)))
                actor->HandleActorReset(true);
        }

        const BSTArray<TESPackage*, BSTArrayHeapAllocator>* packages = nullptr;
        Packages::Get(this, DAT_143714248, DAT_14371422c, DAT_143714238, packages);
        ref->AddQuestAlias(pOwningQuest, this, packages);
        if (actor) {
            BSTArray<TESFaction*, BSTArrayHeapAllocator>* factions;
            if (Factions::Get(this, DAT_143714218, DAT_1437141fc, DAT_143714208, factions) && factions)
                for (unsigned index = 0; index < factions->size; ++index)
                    actor->SetFactionRank((*factions)[index], 0);

            BSTArray<SpellItem*, BSTArrayHeapAllocator>* spells;
            if (Spells::Get(this, DAT_1437141e8, DAT_1437141cc, DAT_1437141d8, spells) && spells)
                for (unsigned index = 0; index < spells->size; ++index)
                    actor->AddSpell((*spells)[index]);
            if (actor->pCurrentProcess && !actor->pCurrentProcess->QTalkingtoPC()) {
                if (actor != DAT_1459d6fd0 || !actor->pCurrentProcess->IsRunningRunOnce()) {
                    if (!TestFlag<4>(actor->uiFlags))
                        actor->EndInterruptPackage(false);
                    actor->EvaluatePackage(false, false);
                }
                actor->pCurrentProcess->SetProcedureEvalTimer(0.0f);
            }
        }

        TESContainer* container;
        if (Containers::Get(this, DAT_1437141b8, DAT_14371419c, DAT_1437141a8, container) &&
            container && container->uiNumContainerObjects)
            ref->AddAliasContainerToInventory(container, pOwningQuest, uiAliasID);

        DisplayNames::Get(this, DAT_1437142a8, DAT_14371428c, DAT_143714298, displayName);

        if (displayName || TestFlag<14>(uiFlags)) {
            unsigned instance = pOwningQuest->GetNextInstanceID();
            const ExtraTextDisplayData* text = ref->spExtraList->GetTextData();
            if (!text || text->CanReplace(pOwningQuest, instance))
                ref->SetTextData(displayName, pOwningQuest, instance);
        }

        if (pOwningQuest && ref->HasRadioExtra())
            RadioManager::RegisterRadioTransmitter(*ref, pOwningQuest->iFormID, nullptr);
        ref->UpdateCachedAttractFormFlag();
    }
}
}   // namespace f4m_14057b100

// @f4 0x14057b600
#pragma push_macro("AllDisplayNamesMap")
#pragma push_macro("AllFactionArraysMap")
#pragma push_macro("AllSpellArraysMap")
namespace f4m_14057b600 {
class TESQuest : public TESForm {};
class TESFaction;
class SpellItem;
class BGSMessage;
class TESBoundObject;
class BGSRefAlias;
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned state[2];
};
struct BSReadLockGuard {
  BSReadWriteLock *pLock;
  explicit BSReadLockGuard(BSReadWriteLock *lock) : pLock(lock) {
    lock->LockForRead();
  }
  ~BSReadLockGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
class BaseExtraList {
public:
  bool HasExtra(unsigned char) const;
  char entries[24];
};
class ExtraDataList {
public:
  unsigned __int64 refCount;
  BaseExtraList data;
  BSReadWriteLock lock;
  bool IsInAlias(const BGSRefAlias *) const;
  void ClearMatchingTextData(BGSMessage *, TESQuest *, TESBoundObject *);
  bool HasExtra(unsigned char type) {
    BSReadLockGuard guard(&lock);
    return data.HasExtra(type);
  }
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xe0 - 0x30];
  TESBoundObject *pObjectReference;
  char extraState[24];
  ExtraDataList *extraList;
  void RemoveQuestAlias(const BGSRefAlias *);
  void UpdateCachedAttractFormFlag();
};
class Actor : public TESObjectREFR {
public:
  void EvaluatePackage(bool, bool);
  void SetFactionRank(TESFaction *, char);
  bool RemoveSpell(SpellItem *);
};
namespace RadioManager {
void UnregisterRadioTransmitter(TESObjectREFR &, unsigned);
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 108; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *operator[](unsigned i) const { return static_cast<T **>(data)[i]; }
};
template <class T> struct AliasEntry {
  const BGSRefAlias *key;
  T *value;
  AliasEntry *next;
};
template <class T> class AliasTable {
public:
  unsigned flags, capacity, freeCount, freePosition;
  AliasEntry<T> *sentinel;
  void *allocator;
  AliasEntry<T> *entries;
  AliasEntry<T> *Locate(const BGSRefAlias *const &alias) const {
    AliasEntry<T> *found = 0;
    if (entries) {
      unsigned hash =
          static_cast<unsigned>(reinterpret_cast<size_t>(alias) >> 3);
      AliasEntry<T> *entry = entries + (size_t(hash) & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == alias) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool Lookup(const BGSRefAlias *const &alias, T *&result) const {
    AliasEntry<T> *found = Locate(alias);
    bool hit = found != 0;
    if (hit)
      result = found->value;
    return hit;
  }
};
typedef AliasArray<TESFaction> Factions;
typedef AliasArray<SpellItem> Spells;
#define AllFactionArraysMap DAT_1437141f8
#define AllSpellArraysMap DAT_1437141c8
#define AllDisplayNamesMap DAT_143714288
extern AliasTable<Factions> AllFactionArraysMap;
extern AliasTable<Spells> AllSpellArraysMap;
extern AliasTable<BGSMessage> AllDisplayNamesMap;
class BGSBaseAlias {
public:
  virtual ~BGSBaseAlias();
  BSFixedString AliasName;
  TESQuest *pOwningQuest;
  unsigned uiAliasID, uiFlags;
  unsigned short eFillType;
  bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
class BGSRefAlias : public BGSBaseAlias {
public:
  void RemoveFromRef(ObjectRefHandle ahRef) const;
};
// src: PC_PDB_2019 0x14057b600
void BGSRefAlias::RemoveFromRef(ObjectRefHandle ahRef) const {
  MemoryContext context;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(ahRef, spref);
  if (spref) {
    if (spref->extraList->IsInAlias(this)) {
      Actor *actor =
          spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
      if (actor) {
        actor->EvaluatePackage(false, false);
        Factions *factions = 0;
        AllFactionArraysMap.Lookup(this, factions);
        if (factions)
          for (unsigned i = 0; i < factions->size; ++i)
            actor->SetFactionRank((*factions)[i], -1);
        Spells *spells = 0;
        AllSpellArraysMap.Lookup(this, spells);
        if (spells)
          for (unsigned i = 0; i < spells->size; ++i)
            actor->RemoveSpell((*spells)[i]);
      }
      BGSMessage *message = 0;
      AllDisplayNamesMap.Lookup(this, message);
      if (TestFlag(17))
        spref->extraList->ClearMatchingTextData(message, pOwningQuest,
                                                spref->pObjectReference);
      if (pOwningQuest && spref->extraList->HasExtra(100))
        RadioManager::UnregisterRadioTransmitter(*spref, pOwningQuest->iFormID);
      spref->RemoveQuestAlias(this);
      spref->UpdateCachedAttractFormFlag();
    }
  }
}
}   // namespace f4m_14057b600
#pragma pop_macro("AllDisplayNamesMap")
#pragma pop_macro("AllFactionArraysMap")
#pragma pop_macro("AllSpellArraysMap")
