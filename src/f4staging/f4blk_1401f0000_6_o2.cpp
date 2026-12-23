// src/f4staging/f4blk_1401f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"

// @f4 0x1401f6170
namespace f4m_1401f6170 {
// Lock guarding an extra-data list; its count is volatile in the engine.  src: PDB 1.10.155
struct BSReadWriteLock
{
    unsigned int writerThread;
    volatile unsigned int lock;
};

// Base of every extra-data record.  src: PDB 1.10.155
struct BSExtraData
{
    void* vtable;
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// The head/tail of an extra-data chain.  src: PDB 1.10.155
struct BaseExtraList
{
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// Reference-counted list of extras attached to a reference.  src: PDB 1.10.155
struct ExtraDataList
{
    unsigned int refCount;
    BaseExtraList extraData;
    BSReadWriteLock extraRWLock;
};

struct TESObjectREFR
{
    char pad[0x100];
    ExtraDataList* spExtraList;
};

// A power grid records the capacity available to it and the load on it.  src: PDB 1.10.155
struct PowerGrid
{
    char pad[0x68];
    float fCapacity;
    float fLoad;
};

struct GridCursor
{
    PowerGrid** pCurrent;
};

struct PowerGridArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

namespace Workshop
{

struct ExtraData : BSExtraData
{
    void* pCurrentPowerGrid;
    PowerGridArray PowerGridA;
    PowerGridArray DeletedItemA;
    int PowerRating;
    bool OffGridItems;
};

// Captures the two values the linked-ref visitor writes back.  src: PDB 1.10.155
struct PowerRatingVisitor
{
    bool* allReceiversPowered;
    ExtraData** pworkbenchExtra;
};

} // namespace Workshop

extern "C" void FUN_141b10930(BSReadWriteLock* lock);
extern "C" void FUN_141b10bf0(BSReadWriteLock* lock);
extern "C" Workshop::ExtraData* FUN_140080680(BaseExtraList* list, unsigned char type);
extern "C" void FUN_140225f70(ExtraDataList* list, Workshop::PowerRatingVisitor* visitor, unsigned __int64 keyword);

extern unsigned __int64 DAT_1458dff40;

// Holds the extra-data lock for the duration of the lookup.
struct ReadGuard
{
    BSReadWriteLock* pLock;
    explicit ReadGuard(BSReadWriteLock* lock) : pLock(lock) { FUN_141b10930(pLock); }
    ~ReadGuard() { if (pLock != nullptr) FUN_141b10bf0(pLock); }
};

namespace Workshop
{

// Recomputes a workshop's power rating from the grids linked to its workbench.  // src: PC_PDB_2019 0x1401f6170
void CalculatePowerRating(const TESObjectREFR& arWorkshop)
{
    ExtraDataList* pExtra = arWorkshop.spExtraList;
    BSReadWriteLock* pLock = &pExtra->extraRWLock;
    bool allReceiversPowered = true;
    float gridExcessOrOverload = 0.0f;
    ExtraData* pExtraData;
    ExtraData* pworkbenchExtra;
    {
        ReadGuard guard(pLock);
        pExtraData = FUN_140080680(&pExtra->extraData, 0xBF);
    }
    pworkbenchExtra = pExtraData;
    if (pExtraData != nullptr)
    {
        PowerGrid** end = nullptr;
        GridCursor begin = { nullptr };
        if (pExtraData->PowerGridA.size == 0)
            begin.pCurrent = nullptr;
        else
            begin.pCurrent = static_cast<PowerGrid**>(pExtraData->PowerGridA.data);
        if (pExtraData->PowerGridA.size == 0)
            end = nullptr;
        else
            end = static_cast<PowerGrid**>(pExtraData->PowerGridA.data) + pExtraData->PowerGridA.size;
        PowerGrid* grid;
        if (begin.pCurrent != end)
        {
            do
            {
                grid = *begin.pCurrent;
                if (grid != nullptr)
                    gridExcessOrOverload += grid->fCapacity - grid->fLoad;
                if (!(gridExcessOrOverload > 0.0f))
                    break;
                ++begin.pCurrent;
            } while (begin.pCurrent != end);
        }
        if (gridExcessOrOverload >= 0.0f)
        {
            PowerRatingVisitor visitor;
            visitor.allReceiversPowered = &allReceiversPowered;
            visitor.pworkbenchExtra = &pworkbenchExtra;
            FUN_140225f70(arWorkshop.spExtraList, &visitor, DAT_1458dff40);
            pExtraData = pworkbenchExtra;
        }
        pExtraData->PowerRating = static_cast<int>(gridExcessOrOverload);
        pworkbenchExtra->OffGridItems = !allReceiversPowered;
    }
}

} // namespace Workshop
}   // namespace f4m_1401f6170

// @f4 0x1401f6510
namespace f4m_1401f6510 {
class TESForm;
class BGSConstructibleObject {
public:
    TESForm* GetCreatedItem() const {
        return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
extern TESForm* DAT_1459d6fb0;
namespace Workshop {
// src: PC_PDB_2019 0x1401f6510
bool CheckWire(BGSConstructibleObject* object) {
    TESForm* createdItem = object ? object->GetCreatedItem() : 0;
    return createdItem && createdItem == DAT_1459d6fb0;
}
}
}   // namespace f4m_1401f6510

// @f4 0x1401f6540
namespace f4m_1401f6540 {
extern void *DAT_1458df870;
// src: reasoned — dispatches an optional object's embedded observer interface.
bool DispatchOptionalObjectObserver(void *object) {
  if (object) {
    void *component = static_cast<uint8_t *>(object) + 0x70;
    typedef bool (*Dispatch)(void *, void *, uint32_t);
    Dispatch *methods = *static_cast<Dispatch **>(component);
    return methods[1](component, DAT_1458df870, 0);
  }
  return false;
}
}   // namespace f4m_1401f6540

// @f4 0x1401f6570
namespace f4m_1401f6570 {
extern void* DAT_1458dff40;

void* FUN_1401f6570()
{
    return DAT_1458dff40;
}
}   // namespace f4m_1401f6570

// @f4 0x1401f6580
namespace f4m_1401f6580 {
extern "C" bool FUN_140153cc0(void* self);
extern "C" void* FUN_140411410(void* self, void* out);
extern "C" void FUN_14021f080(void* a, void* b);
extern "C" void* DAT_1458dfde8;
extern "C" char DAT_1458e09b0;

struct Cls_1401f6580 {
    uint8_t unk00[0x50];
    void* vtable50;
};

extern "C" void FUN_1401f6580(Cls_1401f6580* self)
{
    if (FUN_140153cc0(self)) {
        return;
    }
    void* p = DAT_1458dfde8;
    if (p == nullptr) {
        return;
    }
    void* vt = self->vtable50;
    if (!reinterpret_cast<bool(__fastcall*)(void*, void*, uint32_t)>(reinterpret_cast<void**>(vt)[1])(&self->vtable50, p, 0)) {
        return;
    }
    uint8_t buf[8];
    void* r = FUN_140411410(self, buf);
    FUN_14021f080(&DAT_1458e09b0, r);
}
}   // namespace f4m_1401f6580

// @f4 0x1401f65e0
namespace f4m_1401f65e0 {
// src: reasoned name

extern unsigned char DAT_1458e09b0[];

void* FUN_1401f65e0()
{
    return DAT_1458e09b0;
}
}   // namespace f4m_1401f65e0

// @f4 0x1401f65f0
namespace f4m_1401f65f0 {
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
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();

    void* pHead;
    void* ppTail;
    void* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList: the base list at 0x8, its lock at 0x20)
class ExtraDataList
{
public:
    virtual ~ExtraDataList();

    BaseExtraList kList;                    // 0x08
    mutable BSReadWriteLock kExtraRWLock;   // 0x20
};

// src: PC_PDB_2019 (TESObjectREFR: the handle reference object at 0x20, the extra data at 0x100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // The extra data of a type, read under the list's lock.
    BSExtraData* GetExtraDataLocked(unsigned char aucType) const
    {
        ExtraDataList* pList = pExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        return pList->kList.GetExtraData(aucType);
    }

    char cRefData30[0x100 - 0x30];
    ExtraDataList* pExtraList;   // 0x100
};

// src: modding community (BSTArray of pointers: data at 0x00, size at 0x10)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : data + size); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor) const
    {
        const_iterator it = begin();
        const_iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (const_iterator itEnd = end(); rit != itEnd; ++rit)
        {
            if (arFunctor(*rit) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    T* data;                  // 0x00
    unsigned int capacity;    // 0x08
    unsigned int pad0C;       // 0x0c
    unsigned int size;        // 0x10
};

namespace Workshop
{
    // A stored (scrapped) item: its form and how many are stored.
    struct DeletedItemInfo
    {
        unsigned int uiFormID;   // 0x00
        unsigned int uiCount;    // 0x04
    };

    // src: PC_PDB_2019 (Workshop::ExtraData: the stored items at 0x38)
    class ExtraData
    {
    public:
        enum { EXTRA_TYPE = 0xbf };

        char cData00[0x38];
        BSTArray<DeletedItemInfo*> kDeletedItems;   // 0x38
    };

    unsigned int GetStoredItemCount(const TESForm& arForm);
}

extern BSPointerHandle<TESObjectREFR> DAT_1458dfdbc;   // the current workshop
extern TESForm* DAT_1459d6fb0;
extern TESForm* DAT_1458e0480;

// How many of the form the current workshop has stored.
// src: PC_PDB_2019 0x1401f65f0
unsigned int Workshop::GetStoredItemCount(const TESForm& arForm)
{
    unsigned int uiCount = 0;
    {
        NiPointer<TESObjectREFR> spWorkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spWorkshop);
        if (spWorkshop)
        {
            const ExtraData* pExtra = reinterpret_cast<const ExtraData*>(spWorkshop->GetExtraDataLocked(ExtraData::EXTRA_TYPE));
            if (pExtra)
            {
                const TESForm* pForm = &arForm == DAT_1459d6fb0 ? DAT_1458e0480 : &arForm;
                unsigned int uiFormID = pForm ? pForm->iFormID : arForm.iFormID;
                pExtra->kDeletedItems.ForEach([&](DeletedItemInfo* const& arpItem) -> BSContainer::ForEachResult
                {
                    if (arpItem && arpItem->uiFormID == uiFormID)
                    {
                        uiCount = arpItem->uiCount;
                        if (uiCount != 0)
                            return BSContainer::Stop;
                    }
                    return BSContainer::Continue;
                });
            }
        }
    }
    return uiCount;
}
}   // namespace f4m_1401f65f0

// @f4 0x1401f6720
namespace f4m_1401f6720 {
void* AllocateDefaultAlignedBytes(size_t size);

struct ExtraEntry;
struct ExtraDataList;

// Component at 0x50 of a reference; slot 1 answers a keyword-style query.
class ReferenceQuery
{
public:
    virtual void Slot00();
    virtual bool Matches(void* key, void* context);
};

struct Reference
{
    uint8_t unk00[0x50];
    ReferenceQuery query;      // 0x50
    uint8_t unk58[0xa8];
    ExtraDataList* extraList;  // 0x100
};

struct CountedForm
{
    uint8_t unk00[0x14];
    uint32_t formID;  // 0x14
};

extern void* DAT_1458dfde8;

ExtraEntry* FUN_140045ee0(Reference* reference, uint8_t type);
ExtraEntry* FUN_1400a9190(void* memory);
void FUN_140042fa0(ExtraDataList* list, ExtraEntry* entry);
void FUN_1401f7bf0(ExtraEntry* entry, uint32_t formID, uint32_t count);

// Records count (at least 1) of form in the reference's 0xbf extra data, creating the entry when missing.
void FUN_1401f6720(Reference* reference, CountedForm* form, uint32_t count)
{
    if (reference && DAT_1458dfde8 && reference->query.Matches(DAT_1458dfde8, 0) && form) {
        ExtraEntry* entry = FUN_140045ee0(reference, 0xbf);
        if (!entry) {
            void* memory = AllocateDefaultAlignedBytes(0x58);
            entry = memory ? FUN_1400a9190(memory) : 0;
            FUN_140042fa0(reference->extraList, entry);
        }
        FUN_1401f7bf0(entry, form->formID, count < 1 ? 1 : count);
    }
}
}   // namespace f4m_1401f6720

// @f4 0x1401f67e0
namespace f4m_1401f67e0 {
// addr: 0x1401f67e0
// src: reasoned teardown of an extra-data object through member destructors.

extern void FUN_14021f580(void *p, bool b);
extern void FUN_14021f4c0(void *p, bool b);
extern void FUN_141b10fc0(void *p);
extern void FUN_141b11250(void *p);

struct ExtraDataRoot_1401f67e0 {};

class BSExtraData : public ExtraDataRoot_1401f67e0 {
public:
  virtual ~BSExtraData() {}
protected:
  void *next;
  uint16_t flags;
  uint8_t type;
};

struct ArrayStorage_1401f67e0 {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
  ~ArrayStorage_1401f67e0() {
    if (allocator.data) {
      allocator.Deallocate();
      elements.size = 0;
    }
    FUN_141b10fc0(&elements);
    FUN_141b11250(&allocator);
  }
};

namespace Workshop {
class ExtraData final : public BSExtraData {
public:
  __forceinline ~ExtraData() throw() {
    FUN_14021f580(&grids, true);
    FUN_14021f4c0(&deleted, true);
  }
private:
  uint8_t pad18[8];
  ArrayStorage_1401f67e0 grids;
  ArrayStorage_1401f67e0 deleted;
};

}

void FUN_1401f67e0(Workshop::ExtraData *object) {
  object->Workshop::ExtraData::~ExtraData();
}
}   // namespace f4m_1401f67e0
