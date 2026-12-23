// src/f4staging/f4blk_140d10000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140d12410
namespace f4m_140d12410 {
// src: PC_PDB_2019 0x140d12410

void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);
bool FUN_141b10d50(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCount, uint32_t auiItemSize);

extern const void* const DAT_142c496c8[];   // BSTArrayBase::IAllocatorFunctor vtable
extern const void* const DAT_142c49db8[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable

// Hands out array blocks from the thread's scrap heap.
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// The scrap allocator's functor as the array code builds it: the destructor puts the base vtable back.
struct ScrapAllocatorFunctorBase {
    ScrapAllocatorFunctorBase(BSScrapArrayAllocator* apAllocator) : pVTable(DAT_142c49db8), allocator(apAllocator) {}

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSScrapArrayAllocator* allocator;
};

struct ScrapAllocatorFunctor : ScrapAllocatorFunctorBase {
    ScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator) : ScrapAllocatorFunctorBase(apAllocator) {}
    ~ScrapAllocatorFunctor() { pVTable = DAT_142c496c8; }
};

// The count part of a BSTArray, with its out-of-line constructor and destructor.
struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

// An array on the scrap heap.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBasePart {
public:
    explicit BSScrapArray(uint32_t auiCount) { FUN_141b10d50(this, ScrapAllocatorFunctorBase(this), auiCount, sizeof(T)); }
    ~BSScrapArray()
    {
        if (this->data) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    void push_back(T aItem)
    {
        uint32_t index = AddUninitialized(ScrapAllocatorFunctor(this), this->capacity, sizeof(T));
        new (&static_cast<T*>(this->data)[index]) T(aItem);
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T* data() { return (this->uiAllocSize & 0x80000000) ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
    class iterator {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    iterator begin() { return iterator(!size ? 0 : data()); }
    iterator end() { return iterator(!size ? 0 : data() + size); }
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESForm {
public:
    char pad00[0x20];
};

class TESObjectREFR : public TESForm {
public:
    BSHandleRefObject handleRefObject;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRefObject.DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

class BGSSaveGameBuffer {
public:
    void SaveVariableSizedValue(uint32_t auiValue);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);

    void* vtable;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

inline NiPointer<TESObjectREFR> GetRefSmartPointer(ObjectRefHandle& ahHandle)
{
    TESObjectREFR* pRef = 0;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, *reinterpret_cast<NiPointer<TESObjectREFR>*>(&pRef));
    NiPointer<TESObjectREFR> result;
    result.m_pObject = pRef;
    return result;
}

struct AcousticSpaceEntry {
    ObjectRefHandle hRef;
    uint8_t ucSpace;
};

extern BSTSmallArray<AcousticSpaceEntry, 8> DAT_14378a750;   // SpaceStack
extern BSSpinLock DAT_145a73a60;                             // SpaceDataLock

namespace BGSAcousticSpaceListener {
void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
}

void BGSAcousticSpaceListener::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSAutoLock<BSSpinLock> lock(DAT_145a73a60);
    BSScrapArray<ObjectRefHandle> refsToSave(DAT_14378a750.size);
    for (AcousticSpaceEntry& entry : DAT_14378a750) {
        if (entry.ucSpace == 0xff)
            refsToSave.push_back(entry.hRef);
    }
    uint32_t count = refsToSave.size;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        ObjectRefHandle handle(refsToSave[i]);
        NiPointer<TESObjectREFR> spRef = GetRefSmartPointer(handle);
        apSaveGameBuffer->SaveFormID(spRef, 0);
    }
}
}   // namespace f4m_140d12410

// @f4 0x140d12630
namespace f4m_140d12630 {
// src: PC_PDB_2019 0x140d12630

class HandleManager;

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

template <class T, class M = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aOut) throw();
};

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class TESObjectREFR {
public:
    uint8_t pad[0x20];
    BSHandleRefObject m_refObject;
};

extern "C" void FUN_140d12950(TESObjectREFR* aRef);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10fc0(void* self);

class BGSSaveLoadScrapBuffer { uint8_t m_data[24]; };

class TESForm;
template <class T> class BSFixedString;
template <class T> class BSTSmartPointer;
class TESObjectREFR;

template <class T, class U>
class BSUntypedPointerHandleX {};

template <class T, class H>
class BSPointerHandleSmartPointer {};


class BGSLoadGameBuffer {
public:
    virtual void Unk0() = 0;
    virtual uint8_t GetSaveVersion() = 0;
    BGSSaveLoadScrapBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    uint32_t LoadVariableSizedValue() throw();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& aHandle) throw();
};

extern "C" BSSpinLock DAT_145a73a60;
extern "C" uint32_t DAT_145a73a64;

struct SpaceStackEntry { BSPointerHandleSmartPointer<TESObjectREFR, int> sp; };
struct AcousticSpaceStack;

class BSScrapArrayAllocator {
public:
    void* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
    uint32_t m_uiPad;
    BSScrapArrayAllocator() : m_pHeap(0), m_pData(0), m_uiCapacity(0) {}
    void Deallocate() throw();
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00((BSTArrayBase*)this); }
    ~BSTArray() {
        if (m_pData) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0((BSTArrayBase*)this);
    }
    bool SetSize(uint32_t aCount) throw();
    T& operator[](uint32_t aIndex) const {
        return ((T*)m_pData)[aIndex];
    }
    T* begin() const {
        T* p = (T*)m_pData;
        uint32_t n = size;
        if (!n) p = 0;
        return p;
    }
    T* end() const {
        uint32_t n = size;
        T* p = 0;
        if (n) p = (T*)m_pData + n;
        return p;
    }
};

static inline void releaseRef(TESObjectREFR* pRef) throw() {
    BSHandleRefObject* rc = &pRef->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

namespace BGSAcousticSpaceListener {
    // src: PC_PDB_2019 0x140d12630
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
}

void BGSAcousticSpaceListener::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetSaveVersion() < 0x3a)
        return;

    BSTArray<RefHandle, BSScrapArrayAllocator> loadedRefs;
    DAT_145a73a60.Lock();

    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    loadedRefs.SetSize(count);
    for (uint32_t i = 0; i < count; ++i)
        apLoadGameBuffer->LoadFormID(loadedRefs[i]);

    struct HandleIter { RefHandle* p; };
    HandleIter it = { loadedRefs.begin() }, *pit = &it;
    HandleIter itEnd = { loadedRefs.end() };
    for (; pit->p != itEnd.p; ++pit->p) {
        RefHandle handle = *pit->p;
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
        if (TESObjectREFR* pRef = spref) {
            FUN_140d12950(pRef);
            releaseRef(pRef);
        }
    }

    DAT_145a73a60.Unlock();
}
}   // namespace f4m_140d12630

// @f4 0x140d127a0
namespace f4m_140d127a0 {
// src: PC_PDB_2019 0x140d127a0

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        long count = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if ((count & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class TESObjectREFR {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject kRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->kRefCount.DecRefCount();
        }
    }

    NiPointer& operator=(T* apObj) {
        if (m_pObject != apObj) {
            if (apObj) {
                apObj->kRefCount.IncRefCount();
            }
            if (m_pObject) {
                m_pObject->kRefCount.DecRefCount();
            }
            m_pObject = apObj;
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

template <int N1, int N2>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

struct HandleEntry {
    void* pObject;
    uint32_t uiFlags;
    uint32_t pad0C;
};

extern HandleEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOutPtr) {
        uint32_t uiRaw = arHandle.uiHandle;
        if (!uiRaw) {
            arOutPtr = 0;
            return false;
        }
        uint32_t uiIndex = uiRaw & 0x1fffffu;
        uint32_t uiAge = uiRaw & 0x3e00000u;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        T* pObj = static_cast<T*>(rEntry.pObject);
        arOutPtr = pObj;
        if (pObj) {
            uint32_t uiCurFlags = rEntry.uiFlags;
            if ((uiCurFlags & 0x3e00000u) != uiAge || (uiCurFlags & 0x4000000u) == 0) {
                arOutPtr = 0;
                return false;
            }
            return true;
        }
        return false;
    }
};

namespace TESAudio {
    void ExitAcousticSpaceBound(TESObjectREFR& arRef);
}

struct SpaceStackEntry {
    BSPointerHandle<TESObjectREFR> hRef;
    uint32_t uiData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t m_capacity : 31;
    uint32_t m_bLocal : 1;
    uint32_t pad04;
    union {
        SpaceStackEntry* pHeap;
        SpaceStackEntry kLocal[8];
    };

    void Deallocate();

    SpaceStackEntry* GetData() { return m_bLocal ? kLocal : pHeap; }
};

class SpaceStackArray {
public:
    struct iterator {
        SpaceStackEntry* pCur;

        explicit iterator(SpaceStackEntry* apCur) : pCur(apCur) {}
        SpaceStackEntry& operator*() const { return *pCur; }
        void operator++() { ++pCur; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    BSTSmallArrayHeapAllocatorCore m_alloc;
    uint32_t m_size;

    iterator begin() { return iterator(m_size == 0 ? 0 : m_alloc.GetData()); }
    iterator end() { return iterator(m_size == 0 ? 0 : m_alloc.GetData() + m_size); }

    void Clear() {
        if (m_alloc.m_bLocal || m_alloc.pHeap != 0) {
            m_alloc.Deallocate();
            m_size = 0;
        }
    }
};

extern SpaceStackArray DAT_14378a750;
extern BSSpinLock DAT_145a73a60;

namespace BGSAcousticSpaceListener {
    void ClearStack() {
        BSAutoLock<BSSpinLock> lock(DAT_145a73a60);

        SpaceStackArray::iterator it = DAT_14378a750.begin();
        SpaceStackArray::iterator end = DAT_14378a750.end();
        for (; it != end; ++it) {
            SpaceStackArray::iterator& cursor = it;
            SpaceStackEntry& entry = *cursor;
            BSPointerHandle<TESObjectREFR> handle = entry.hRef;
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
            if (spref) {
                TESAudio::ExitAcousticSpaceBound(*spref);
            }
        }

        DAT_14378a750.Clear();
    }
}
}   // namespace f4m_140d127a0
