// src/f4staging/f4blk_140ce0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140ce0480
namespace f4m_140ce0480 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x1403ee090
    bool MoveToEditorLocation(TESForm* apParentForm, bool abForce);
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator begin()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // src: reasoned name (frees the block and empties the array; the elements need no destruction)
    void clear()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

class TESFile;
class Actor;

// src: PC_PDB_2019 (TESFileCollection; 0x30 bytes)
struct TESFileCollection
{
    BSTArray<TESFile*> files;        // 00
    BSTArray<TESFile*> smallFiles;   // 18
};

// src: PC_PDB_2019 (BSTScatterTableBase, at 08 in the hash map)
// src: modding-community layout (the BSTScatterTable members)
struct BSTScatterTable
{
    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    void* pEntries;             // 20
};

// src: PC_PDB_2019 (BSTHashMap<Key,Value,BSTDefaultScatterTable>; 0x30 bytes)
// src: modding-community layout (eight bytes ahead of the scatter table)
template <class Key, class Value>
struct BSTHashMap
{
    void* pHashPolicyPad;       // 00
    BSTScatterTable Table;      // 08
};

// src: PC_PDB_2019 (BGSSaveLoadFormIDMap; 0x68 bytes)
struct BGSSaveLoadFormIDMap
{
    BSTHashMap<uint32_t, uint32_t> formToIndex;   // 00
    BSTHashMap<uint32_t, uint32_t> indexToForm;   // 30
    uint32_t uiCount;                             // 60
};

// src: PC_PDB_2019 (BGSSaveLoadGame; 0x370 bytes, only the members up to the one used here)
class BGSSaveLoadGame
{
public:
    TESFileCollection SavedFiles;                                                 // 00
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;                                     // 30
    BSTHashMap<uint32_t, BSPointerHandle<Actor> > QueuedInitPackageLocationsActorMap;   // 98
    BSTArray<BSPointerHandle<TESObjectREFR> > QueuedMoveToEditorLocationArray;    // c8

protected:
    void PerformQueuedMoveToEditorLocations();
};

// src: PC_PDB_2019 0x140ce0480
// Moves every queued reference that still exists back to its editor location, then empties the queue.
void BGSSaveLoadGame::PerformQueuedMoveToEditorLocations()
{
    // Walk the queue of reference handles.
    for (auto it = QueuedMoveToEditorLocationArray.begin(), itEnd = QueuedMoveToEditorLocationArray.end();
         it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<TESObjectREFR> >::iterator& itCurrent = it;
        BSPointerHandle<TESObjectREFR> href = *itCurrent;

        // Look the reference up by its handle.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps the pointer on the stack and gives other registers their roles.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(href));
        if (spref)
        {
            // Put it back where the editor placed it; the holder drops the reference afterwards.
            spref->MoveToEditorLocation(0, true);
        }
    }

    // Empty the queue and free its block.
    QueuedMoveToEditorLocationArray.clear();
}
}   // namespace f4m_140ce0480

// @f4 0x140ce0ed0
namespace f4m_140ce0ed0 {
class TESForm;
class TESObjectREFR;
struct TESFormVTable {
    void (*formMethods[0x33])();
    TESObjectREFR* (*IsReference)(TESForm*);
};
class TESForm {
public:
    const TESFormVTable* vtable;
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSFormChanges {
public:
    unsigned iChangeFlags;
    void* pUnloadedFormBuffer;
};

extern TESForm* FUN_140152c90(unsigned aiFormID);

namespace {
    struct SaveForm {
        int sortOrder;
        unsigned formID;

        SaveForm(unsigned aiFormID, const BGSFormChanges& arChanges) : formID(aiFormID) {
            TESForm* form = arChanges.pUnloadedFormBuffer ? nullptr : FUN_140152c90(aiFormID);
            int order;
            if (form) {
                int type = form->cFormType;
                order = type + (form->vtable->IsReference(form) ? 159 : 0);
            } else {
                order = -1;
            }
            sortOrder = order;
        }
    };
}

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1> void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x140ce0ed0
void BSTArray<SaveForm, BSScrapArrayAllocator>::ConstructItems<unsigned, BGSFormChanges>(
    unsigned aiStartIndex, unsigned aiCount, unsigned aP0, BGSFormChanges aP1)
{
    SaveForm* item = static_cast<SaveForm*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        new (item) SaveForm(aP0, aP1);
}
}   // namespace f4m_140ce0ed0
