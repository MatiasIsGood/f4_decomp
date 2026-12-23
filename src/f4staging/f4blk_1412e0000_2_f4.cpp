// src/f4staging/f4blk_1412e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <string.h>
#include <new>

// @f4 0x1412e2370
namespace f4m_1412e2370 {
class Actor;
class BGSInventoryItem;
class ExtraDataList;
class MagicTarget;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
extern bool FUN_14000ac90(void *aHandle, void *spSmartPointerOut);
extern class BGSInventoryItem const *
FUN_1403fdf70(TESObjectREFR const *self, class TESBoundObject const *apObject);
extern int FUN_1412e6140(void *self, void *arFunctor);
extern unsigned short FUN_1403fb740(TESObjectREFR const *self);
extern void FUN_1403fb430(TESObjectREFR *self, class TESBoundObject *apObject,
                          void *arCompareFunc, void *arWriteFunc,
                          void *apfObjCompFn, bool abAlwaysContinue);
extern void FUN_140153c60(TESForm *self, bool aVal);
extern class Actor *FUN_140c6cc60(MagicTarget *self);
extern unsigned DAT_1438cce04;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  NiPointer<T> get() const;
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) {
    this->iBits = aRhs.iBits;
  }
  template <class U>
  bool operator==(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits == aRhs.iBits;
  }
  template <class U>
  bool operator!=(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits != aRhs.iBits;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr) {
    if (apPtr && (apPtr->uiRefCount & 0x3ff) == 0) {
      HandleType hNull;
      hNull.iBits = DAT_1438cce04;
      return hNull;
    }
    return CreateHandle(apPtr);
  }
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.iBits = DAT_1438cce04;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class H> NiPointer<T> BSPointerHandle<T, H>::get() const {
  NiPointer<T> result;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this,
                                                                     result);
  return result;
}
class ExtraDataList {
public:
  ObjectRefHandle GetContainerReferenceHandle() const;
};
extern char DAT_142d8e408[], DAT_142d8e420[];
class BGSInventoryList {
public:
  static bool StandardObjectCompareCallbackFn(TESBoundObject *,
                                              TESBoundObject *);
};
class TESForm {
public:
  struct Methods {
    void *formMethods[50];
    TESObjectREFR *(*AsReference)(const TESForm *);
  };
  virtual ~TESForm();
  Methods *GetMethods() const {
    return *reinterpret_cast<Methods *const *>(this);
  }
  char flags[12];
  unsigned formID;
  char formType[8];
};
class Actor : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xe0 - 0x30];
  TESBoundObject *pObjectReference;
  char placement[0x100 - 0xe8];
  ExtraDataList *spExtraList;
};
class ActiveEffect {
public:
  char effectData[0x58];
  MagicTarget *pTarget;
  char timeAndFlags[0x8c - 0x60];
  unsigned short usUniqueID;
};
struct Alias {
  char aliasState[16];
  TESForm *owner;
  unsigned short id;
};
struct FindUniqueIDVisitor {
  TESObjectREFR *reference;
  enum Result { Stop, Continue };
  Result result;
  unsigned short id;
};
struct StackCompare {
  const void *methods;
};
struct StackWrite {
  const void *methods;
  bool bShouldSplitStack, bTransferEquippedToSplitStack;
};
struct AddUniqueIDVisitor : StackCompare, StackWrite {
  TESObjectREFR *reference;
  unsigned containerID;
  unsigned short id;
  bool wrote;
};
namespace GameScript {
class HandlePolicy {
public:
  virtual ~HandlePolicy();
  virtual bool HandleIsType(unsigned, unsigned __int64) const;
  virtual unsigned GetHandleType(unsigned __int64) const;
  virtual bool IsHandleLoaded(unsigned __int64) const;
  virtual bool IsHandleObjectAvailable(unsigned __int64) const;
  virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const;
  virtual unsigned __int64 EmptyHandle() const;
  virtual unsigned __int64 GetHandleForObject(unsigned auiType,
                                              const void *apObject) const;
};
static inline unsigned __int64 PackHandle(unsigned form, unsigned short id,
                                          unsigned type) {
  return (static_cast<unsigned __int64>(id) << 32) | form |
         (static_cast<unsigned __int64>(type) << 48);
}
// src: PC_PDB_2019 0x1412e2370
unsigned __int64 HandlePolicy::GetHandleForObject(unsigned auiType,
                                                  const void *apObject) const {
  unsigned __int64 handle = EmptyHandle();
  if (!(auiType >= 160 && auiType <= 162) && auiType != 165) {
    if (auiType != 163) {
      if (auiType != 164) {
        if (apObject) {
          const TESForm *form = static_cast<const TESForm *>(apObject);
          TESObjectREFR *reference = form->GetMethods()->AsReference(form);
          if (reference) {
            NiPointer<TESObjectREFR> spcontainer =
                reference->spExtraList->GetContainerReferenceHandle().get();
            TESObjectREFR *container = spcontainer.m_pObject;
            if (container) {
              const BGSInventoryItem *entry =
                  FUN_1403fdf70(container, reference->pObjectReference);
              if (entry) {
                FindUniqueIDVisitor kfindFunctor = {
                    reference, FindUniqueIDVisitor::Continue, 0};
                FUN_1412e6140(const_cast<BGSInventoryItem *>(entry),
                              &kfindFunctor);
                if (kfindFunctor.id)
                  handle = PackHandle(container->formID, kfindFunctor.id, 1);
                else {
                  unsigned short id = FUN_1403fb740(container);
                  unsigned containerID = container->formID;
                  AddUniqueIDVisitor kcompareAndWriteFunc;
                  kcompareAndWriteFunc.StackCompare::methods = DAT_142d8e408;
                  kcompareAndWriteFunc.StackWrite::methods = DAT_142d8e420;
                  kcompareAndWriteFunc.bShouldSplitStack = true;
                  kcompareAndWriteFunc.bTransferEquippedToSplitStack = false;
                  kcompareAndWriteFunc.reference = reference;
                  kcompareAndWriteFunc.containerID = containerID;
                  kcompareAndWriteFunc.id = id;
                  kcompareAndWriteFunc.wrote = false;
                  FUN_1403fb430(
                      container, reference->pObjectReference,
                      &kcompareAndWriteFunc,
                      static_cast<StackWrite *>(&kcompareAndWriteFunc),
                      reinterpret_cast<void *>(
                          &BGSInventoryList::StandardObjectCompareCallbackFn),
                      false);
                  if (kcompareAndWriteFunc.wrote) {
                    FUN_140153c60(reference, true);
                    handle = PackHandle(containerID, id, 1);
                  }
                }
              }
            }
          }
          if (handle == EmptyHandle())
            handle = PackHandle(form->formID, 0xffff, 0);
        }
      } else {
        if (apObject)
          handle = PackHandle(*static_cast<const unsigned *>(apObject), 0, 3);
      }
    } else {
      const ActiveEffect *effect = static_cast<const ActiveEffect *>(apObject);
      if (effect && effect->pTarget && effect->usUniqueID) {
        Actor *actor = FUN_140c6cc60(effect->pTarget);
        if (actor)
          handle = PackHandle(actor->formID, effect->usUniqueID, 2);
      }
    }
  } else {
    const Alias *alias = static_cast<const Alias *>(apObject);
    if (alias)
      handle = PackHandle(alias->owner->formID, alias->id, 0);
  }
  return handle;
}
} // namespace GameScript
}   // namespace f4m_1412e2370

// @f4 0x1412e27a0
namespace f4m_1412e27a0 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace GameScript {
    struct FormIDRemapEntry {
        unsigned int savedFormID;
        unsigned int loadedFormID;
        FormIDRemapEntry* next;
    };

    class FormIDRemapTable {
    public:
        bool GetAt(unsigned int savedFormID, unsigned int& loadedFormID) const
        {
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, savedFormID, 0);
            const FormIDRemapEntry* entry = FindEntry(entries, crc, savedFormID);
            const bool found = entry != nullptr;
            if (found)
                loadedFormID = entry->loadedFormID;
            return found;
        }

    private:
        const FormIDRemapEntry* FindEntry(const FormIDRemapEntry* table, unsigned int crc,
                                           const unsigned int& savedFormID) const
        {
            const FormIDRemapEntry* result = nullptr;
            if (table) {
                const FormIDRemapEntry* entry = &table[crc & (capacity - 1)];
                if (entry && entry->next) {
                    do {
                        if (entry->savedFormID == savedFormID) {
                            result = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != terminator);
                }
            }
            return result;
        }

        char precedingCapacity[0xc];
        unsigned int capacity;
        unsigned int freeEntries;
        unsigned int lastFree;
        FormIDRemapEntry* terminator;
        char precedingEntries[8];
        FormIDRemapEntry* entries;
    };

    class HandlePolicy {
    public:
        virtual ~HandlePolicy();
        virtual bool HandleIsType(unsigned int type, uint64_t handle) const;
        virtual bool GetHandleType(uint64_t handle, unsigned int& type) const;
        virtual bool IsHandleLoaded(uint64_t handle) const;
        virtual bool IsHandleObjectAvailable(uint64_t handle) const;
        virtual bool IsHandleValid(uint64_t handle) const;
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(unsigned int type, const void* object) const;
        virtual bool HasParentHandle(uint64_t handle) const;
        virtual uint64_t GetParentHandle(uint64_t handle) const;
        virtual uint64_t GetHandleForMovedObject(uint64_t handle) const;
        virtual uint64_t GetSaveRemappedHandle(uint64_t handle) const;

    private:
        char precedingSaveRemapLock[0x68];
        mutable BSSpinLock saveRemapLock;
        FormIDRemapTable saveRemap;
    };
}

// src: PC_PDB_2019 0x1412e27a0
uint64_t GameScript::HandlePolicy::GetSaveRemappedHandle(uint64_t handle) const
{
    uint64_t remappedHandle = EmptyHandle();
    if (static_cast<uint32_t>(handle >> 48) == 0) {
        unsigned int remappedFormID = 0;
        bool found;
        {
            BSAutoLock<BSSpinLock> guard(saveRemapLock);
            found = saveRemap.GetAt(static_cast<unsigned int>(handle), remappedFormID);
        }
        if (found)
            remappedHandle = (static_cast<uint64_t>(static_cast<uint16_t>(handle >> 32)) << 32) | remappedFormID;
    }
    return remappedHandle;
}
}   // namespace f4m_1412e27a0

// @f4 0x1412e28c0
namespace f4m_1412e28c0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (bssystem/bstsmartpointer.h)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
        {
            if (!_InterlockedDecrement(&pPtr->iRefCount))
                pPtr->DeleteThis(1);
        }
    }
    T* get() const { return pPtr; }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pobject = arOther.pPtr;
        T* pprevious = pPtr;
        if (pprevious != pobject)
        {
            if (pobject)
                _InterlockedIncrement(&pobject->iRefCount);
            pPtr = pobject;
            if (pprevious && !_InterlockedDecrement(&pprevious->iRefCount))
                pprevious->DeleteThis(1);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (ActiveEffect: BSIntrusiveRefCounted at +8, the unique id at +0x8c)
class ActiveEffect
{
public:
    virtual void* DeleteThis(unsigned int auiFlags);   // Q14: slot 0, the deleting destructor called by address

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }

    volatile long iRefCount;     // 0x08
    char cPad0C[0x8C - 0x0C];
    unsigned short usUniqueID;   // 0x8C
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor);
};

// @f4-second-body 0x1412e5b40
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& arFunctor)
{
    T* it = 0;
    if (size)
        it = static_cast<T*>(this->data);
    T* itEnd = 0;
    if (size)
        itEnd = static_cast<T*>(this->data) + size;
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (T*& iter = it; iter != itEnd; ++iter)
    {
        eResult = arFunctor(*iter);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 (GameScript::`anonymous namespace'::FindActiveEffectFunctor; operator() kept at 0x1412e6f30)
class FindActiveEffectFunctor
{
public:
    explicit FindActiveEffectFunctor(unsigned short ausUniqueID) : usUniqueID(ausUniqueID) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        if (arspEffect.pPtr && arspEffect.pPtr->usUniqueID == usUniqueID)
            spEffect = arspEffect;
        return spEffect.pPtr == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    unsigned short usUniqueID;              // 0x00
    BSTSmartPointer<ActiveEffect> spEffect; // 0x08
};
}
}

// src: reasoned layout (the active effect list a magic target hands out: the array, then an iteration count at +0x18)
struct ActiveEffectList
{
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> kArray;   // 0x00
    char cIterating;                                                         // 0x18
};

class TESObjectREFR;
class BGSBaseAlias;

// src: PC_PDB_2019 (TESForm, 0x20 bytes; the form type at +0x1a)
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;               // 0x08
    unsigned int iFormFlags;          // 0x10
    unsigned int iFormID;             // 0x14
    unsigned short sInGameFormFlags;  // 0x18
    unsigned char cFormType;          // 0x1a
};

TESForm* FUN_140152c90(unsigned int auiFormID);   // TESForm::GetFormByNumericID (a static member; the shared TESForm does not declare it)

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;   // 0x1405d98e0
};

// src: PC_PDB_2019 (MagicTarget; slot 7 hands out the active effect list)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    template <class F>
    void ForEachActiveEffect(F& arFunctor)
    {
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList)
        {
            ++pList->cIterating;
            pList->kArray.ForEach(arFunctor);
            --pList->cIterating;
        }
    }

    void* pPostUpdateDispelList;   // 0x08
    unsigned char ucFlags;         // 0x10
};

// src: PC_PDB_2019 (TESObjectREFR, 0x110 bytes)
class TESObjectREFR : public TESForm
{
public:
    unsigned char unk020[0x110 - 0x20];
};

// src: PC_PDB_2019 (Actor: TESObjectREFR, then MagicTarget at +0x110)
class Actor : public TESObjectREFR, public MagicTarget
{
};

// src: PC_PDB_2019 (BSInputEnableLayer: deleted through the memory manager when its count reaches zero)
class BSInputEnableLayer
{
public:
    unsigned int IncRef();
    unsigned int DecRef();   // 0x141b22460
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int uiRefCount;   // 0x00
};

// The layer's smart pointer: the layer's count is dropped out of line, and the layer is freed when it reaches zero.
template <>
class BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSInputEnableLayer* pLayer = pPtr;
        if (pLayer && pLayer->DecRef() == 0)
            delete pLayer;
    }
    BSInputEnableLayer* get() const { return pPtr; }

    BSInputEnableLayer* pPtr;
};

// src: PC_PDB_2019 (BSInputEnableManager)
class BSInputEnableManager
{
public:
    static BSInputEnableManager* GetSingleton();
    bool GetLayer(unsigned int auiLayerID, BSTSmartPointer<BSInputEnableLayer>& arpLayer);   // 0x141b20b70
};

extern BSInputEnableManager* DAT_1458d0780;   // BSInputEnableManager::pinstanceS
inline BSInputEnableManager* BSInputEnableManager::GetSingleton() { return DAT_1458d0780; }

namespace GameScript
{
namespace
{
TESObjectREFR* GetInventoryObjectRefr(unsigned short ausUniqueID, unsigned int auiContainerID);   // 0x1412e4cf0
}
}

inline Actor* AsActor(TESForm* apForm) { return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0; }

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
};
}

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::HandlePolicy)
class HandlePolicy : public BSScript::IObjectHandlePolicy
{
public:
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const;
};
}

// src: PC_PDB_2019 0x1412e28c0
void* GameScript::HandlePolicy::GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const
{
    void* pobject = 0;
    if (HandleIsType(auiType, auiHandle))
    {
        const unsigned short usHandleType = static_cast<unsigned short>(auiHandle >> 48);
        if (usHandleType == 0)
        {
            const unsigned int uiFormID = static_cast<unsigned int>(auiHandle);
            const unsigned short usAliasID = static_cast<unsigned short>(auiHandle >> 32);
            if ((auiType >= 0xa0 && auiType <= 0xa2) || auiType == 0xa5)
            {
                TESForm* pform = FUN_140152c90(uiFormID);
                if (pform && pform->cFormType == 0x50 && usAliasID != 0xffff)
                    pobject = static_cast<TESQuest*>(pform)->GetAlias(usAliasID);
            }
            else if (auiType != 0xa3 && auiType != 0xa4)
            {
                pobject = FUN_140152c90(uiFormID);
            }
        }
        else if (usHandleType == 1)
        {
            pobject = GetInventoryObjectRefr(static_cast<unsigned short>(auiHandle >> 32), static_cast<unsigned int>(auiHandle));
        }
        else if (usHandleType == 2)
        {
            const unsigned short usUniqueID = static_cast<unsigned short>(auiHandle >> 32);
            TESForm* pform = FUN_140152c90(static_cast<unsigned int>(auiHandle));
            Actor* pactor = 0;
            if (pform)
                pactor = pform->cFormType == 0x41 ? static_cast<Actor*>(pform) : 0;
            if (pactor)
            {
                FindActiveEffectFunctor kfunctor(usUniqueID);
                pactor->ForEachActiveEffect(kfunctor);
                pobject = kfunctor.spEffect.get();
            }
        }
        else if (usHandleType == 3)
        {
            BSTSmartPointer<BSInputEnableLayer> pinputLayer;
            if (BSInputEnableManager::GetSingleton()->GetLayer(static_cast<unsigned int>(auiHandle), pinputLayer))
                pobject = pinputLayer.get();
        }
    }
    return pobject;
}
}   // namespace f4m_1412e28c0

// @f4 0x1412e2a90
namespace f4m_1412e2a90 {
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TLookup& aKey, const TStored& aValue) : Key(aKey), Value(aValue) {}
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TKVStorage<TLookup, TStored>(aKey, aValue), pNext(apNext)
    {
    }
    TStored& QValue() { return this->Value; }
    const TLookup& QKey() const { return this->Key; }
    const TStored& QValue() const { return this->Value; }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) {}
    };

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    EntryType* GetNewEntry(EntryType* apTable);

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler);

    template <class TFunctor>
    __forceinline bool RemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TFunctor& arFunctor)
    {
        if (!apTable)
            return false;
        EntryType* pEntry = apTable + HashToIndex(auiHashValue);
        if (!pEntry->pNext)
            return false;
        EntryType* pPrev = 0;
        do
        {
            if (pEntry->QKey() == aKey)
            {
        arFunctor(pEntry->QValue());
        EntryType* pNext = pEntry->pNext;
        if (pNext == pTerminator)
        {
            if (pPrev)
                pPrev->pNext = pTerminator;
            pEntry->pNext = 0;
        }
        else
        {
            pEntry->pNext = 0;
            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
            pNext->pNext = 0;
        }
        ++uiFree;
        return true;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
        return false;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// @f4-second-body 0x1412e6640
template <class TTraits>
template <class TFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler)
{
    if (!apTable)
        return false;

    EntryType* pBucket = apTable + HashToIndex(auiHashValue);
    if (!pBucket->pNext)
    {
        new (pBucket) EntryType(aKey, aValue, pTerminator);
        --uiFree;
        return true;
    }

    EntryType* pCurr = pBucket;
    do
    {
        if (pCurr->QKey() == aKey)
        {
            arPreviousValueHandler(pCurr->QValue());
            pCurr->QValue() = aValue;
            return true;
        }
        pCurr = pCurr->pNext;
    } while (pCurr != pTerminator);

    EntryType* pFree = GetNewEntry(apTable);
    if (!pFree)
        return false;

    EntryType* pHome = apTable + HashToIndex(this->Hash(pBucket->QKey()));
    if (pBucket == pHome)
    {
        new (pFree) EntryType(aKey, aValue, pBucket->pNext);
        pBucket->pNext = pFree;
    }
    else
    {
        EntryType* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;

        memcpy_s(pFree, sizeof(EntryType), pBucket, sizeof(EntryType));
        pPrev->pNext = pFree;

        new (pBucket) EntryType(aKey, aValue, pTerminator);
    }
    return true;
}

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    template <class TFunctor>
    __forceinline bool RemoveAtImpl(const KeyType& aKey, TFunctor& arFunctor)
    {
        return KernelType::RemoveAt(pTable, this->Hash(aKey), aKey, arFunctor);
    }

private:
    void Rehash();

public:
    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                         TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                                       BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    __forceinline bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->SetAtImpl(aKey, aValue, functor);
    }
    __forceinline bool RemoveAt(const KeyType& aKey)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->RemoveAtImpl(aKey, functor);
    }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
    };
}

namespace GameScript
{
    class HandlePolicy : public BSScript::IObjectHandlePolicy
    {
    public:
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual void PersistHandle(unsigned __int64 auiHandle);

        BSSpinLock kPersistLock;                                                              // 0x08
        BSTHashMap<unsigned __int64, unsigned int, BSTDefaultScatterTable> kPersistRefCount;  // 0x10
        BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable> kQueuedPromotes;           // 0x40
        BSSpinLock RemapLock;                                                                 // 0x70
        BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ChangedFormIDs;        // 0x78
    };
}

// src: PC_PDB_2019 0x1412e2a90
void GameScript::HandlePolicy::PersistHandle(unsigned __int64 auiHandle)
{
    if (HandleIsType(0x40, auiHandle) || HandleIsType(0xa4, auiHandle))
    {
        MemoryContextScope kmemContext(0x12);
        BSAutoLock<BSSpinLock> klock(kPersistLock);
        unsigned int uirefCount = 0;
        if (!kPersistRefCount.GetAt(auiHandle, uirefCount) || uirefCount == 0)
        {
            bool bQueued;
            if (kQueuedPromotes.GetAt(auiHandle, bQueued) && !bQueued)
                kQueuedPromotes.RemoveAt(auiHandle);
            else
                kQueuedPromotes.SetAt(auiHandle, true);
        }
        if (uirefCount == 0xFFFFFFFF) uirefCount = 1; else ++uirefCount;
 kPersistRefCount.SetAt(auiHandle, uirefCount);
    }
}
}   // namespace f4m_1412e2a90
