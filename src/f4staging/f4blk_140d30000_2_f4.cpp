// src/f4staging/f4blk_140d30000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140d32060
namespace f4m_140d32060 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};
class BSTempEffect : public NiRefObject {};

typedef QueueWithOverflow<NiPointer<BSTempEffect>, 2048> TargetQueue;

// src: PC_PDB_2019 0x140d32060
template <>
bool TargetQueue::Pop(NiPointer<BSTempEffect>& arOut)
{
    bool bPopped = false;
    NiPointer<BSTempEffect>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d32060

// @f4 0x140d321f0
namespace f4m_140d321f0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};
class NiAVObject : public NiRefObject {};

typedef QueueWithOverflow<NiPointer<NiAVObject>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d321f0
template <>
bool TargetQueue::Pop(NiPointer<NiAVObject>& arOut)
{
    bool bPopped = false;
    NiPointer<NiAVObject>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d321f0

// @f4 0x140d32380
namespace f4m_140d32380 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObjectVDel {
public:
    virtual ~NiRefObjectVDel();
    uint8_t unk08[0x28];
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};
class QueuedFile : public NiRefObjectVDel {};

typedef QueueWithOverflow<NiPointer<QueuedFile>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d32380
template <>
bool TargetQueue::Pop(NiPointer<QueuedFile>& arOut)
{
    bool bPopped = false;
    NiPointer<QueuedFile>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_140d32380

// @f4 0x140d32730
namespace f4m_140d32730 {
extern __declspec(thread) int DAT_146a8c9c0;

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);

struct MovieResource
{
    void* pTextureSet;
    uint32_t uiQueueFrame;
};

struct Container
{
};

struct Object
{
};

struct ContextScope
{
    int saved;
    ContextScope(int c) : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = c;
    }
    ~ContextScope()
    {
        DAT_146a8c9c0 = saved;
    }
};

uint8_t FUN_140d316a0(int64_t, MovieResource*);
MovieResource* FUN_140d30940(void*);
void FUN_140d2bde0(void*, MovieResource*);
Object* FUN_141b13790(Container*, uint32_t);

void FUN_140d32730(int64_t a0)
{
    ContextScope scope(0x46);
    MovieResource item;
    item.pTextureSet = 0;
    item.uiQueueFrame = 0;

    if (FUN_140d316a0(a0 + 0x700, &item) != 0)
    {
        do
        {
            MovieResource* slot = FUN_140d30940((uint8_t*)a0 + 0x380);
            if (slot != 0)
            {
                *slot = item;
                FUN_140d2bde0((uint8_t*)a0 + 0x100, slot);
            }
            else
            {
                BSSpinLock* lock = (BSSpinLock*)((uint8_t*)a0 + 0x600);
                uint32_t threadId = GetCurrentThreadId();

                if (lock->owningThread == threadId)
                {
                    _InterlockedIncrement((long*)&lock->lockCount);
                }
                else
                {
                    uint32_t spin = 0;
                    while (_InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) != 0)
                    {
                        if (spin < 0x2710)
                        {
                            ++spin;
                            Sleep(0);
                        }
                        else
                        {
                            Sleep(1);
                        }
                    }
                    lock->owningThread = threadId;
                    _mm_mfence();
                }

                struct { uint8_t* rz_v; } arena = { (uint8_t*)a0 + 0x608 };
                uint8_t* block = *(uint8_t**)(arena.rz_v + 0x10);
                if (block == 0 || *(uint8_t**)(arena.rz_v + 0x20) == block + 0x1000)
                {
                    uint8_t* page = *(uint8_t**)(arena.rz_v + 0x18);
                    if (page != 0)
                    {
                        *(uint8_t**)(arena.rz_v + 0x18) = *(uint8_t**)(page + 0x1000);
                    }
                    else
                    {
                        page = (uint8_t*)FUN_141b13790((Container*)arena.rz_v, 0x1008);
                    }

                    uint8_t* fresh;
                    if (page != 0)
                    {
                        uint8_t** next = (uint8_t**)(page + 0x1000);
                        *next = 0;
                        **(uint8_t***)(arena.rz_v + 8) = page;
                        *(uint8_t***)(arena.rz_v + 8) = next;
                        fresh = page;
                    }
                    else
                    {
                        fresh = 0;
                    }

                    *(uint8_t**)(arena.rz_v + 0x10) = fresh;
                    *(uint8_t**)(arena.rz_v + 0x20) = fresh;
                    if (*(uint8_t**)(arena.rz_v + 0x28) == 0)
                        *(uint8_t**)(arena.rz_v + 0x28) = fresh;
                }

                uint8_t* entry = *(uint8_t**)(arena.rz_v + 0x20);
                ++*(uint32_t*)(arena.rz_v + 0x30);
                *(uint8_t**)(arena.rz_v + 0x20) = entry + 0x10;
                if (entry != 0)
                    *(MovieResource*)entry = item;

                lock->Unlock();
            }
        } while (FUN_140d316a0(a0 + 0x700, &item) != 0);
    }
}
}   // namespace f4m_140d32730

// @f4 0x140d32980
namespace f4m_140d32980 {
extern __declspec(thread) int DAT_146a8c9c0;

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

struct ContextScope
{
    int saved;
    ContextScope(int c) : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = c;
    }
    ~ContextScope()
    {
        DAT_146a8c9c0 = saved;
    }
};

uint8_t FUN_140d317d0(int64_t, ReferenceHandle*);
ReferenceHandle* FUN_140d30ab0(void*);
void FUN_140d2bf70(void*, ReferenceHandle*);
void* FUN_141b13790(void*, uint32_t);

// src: PC_PDB_2019 0x140d32980
class ReferenceCleanupQueue { public: void PostCleanup(); };
void ReferenceCleanupQueue::PostCleanup()
{
    int64_t a0 = (int64_t)this;
    ContextScope scope(0x56);
    ReferenceHandle item;
    item.iBits = 0;

    if (FUN_140d317d0(a0 + 0x13380, &item) != 0)
    {
        do
        {
            ReferenceHandle* slot = FUN_140d30ab0((uint8_t*)a0 + 0x780);
            if (slot != 0)
            {
                *slot = item;
                FUN_140d2bf70((uint8_t*)a0 + 0x180, slot);
            }
            else
            {
                BSSpinLock* lock = (BSSpinLock*)((uint8_t*)a0 + 0xD80);
                uint32_t threadId = GetCurrentThreadId();

                if (lock->owningThread == threadId)
                {
                    _InterlockedIncrement((long*)&lock->lockCount);
                }
                else
                {
                    uint32_t spin = 0;
                    while (_InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) != 0)
                    {
                        if (spin < 0x2710)
                        {
                            ++spin;
                            Sleep(0);
                        }
                        else
                        {
                            Sleep(1);
                        }
                    }
                    lock->owningThread = threadId;
                    _mm_mfence();
                }

                struct { uint8_t* rz_v; } arena = { (uint8_t*)a0 + 0xD88 };
                uint8_t* block = *(uint8_t**)(arena.rz_v + 0x10);
                if (block == 0 || *(uint8_t**)(arena.rz_v + 0x20) == block + 0x400)
                {
                    uint8_t* page = *(uint8_t**)(arena.rz_v + 0x18);
                    if (page != 0)
                    {
                        *(uint8_t**)(arena.rz_v + 0x18) = *(uint8_t**)(page + 0x400);
                    }
                    else
                    {
                        page = (uint8_t*)FUN_141b13790(arena.rz_v, 0x408);
                    }

                    uint8_t* fresh;
                    if (page != 0)
                    {
                        uint8_t** next = (uint8_t**)(page + 0x400);
                        *next = 0;
                        **(uint8_t***)(arena.rz_v + 8) = page;
                        *(uint8_t***)(arena.rz_v + 8) = next;
                        fresh = page;
                    }
                    else
                    {
                        fresh = 0;
                    }

                    *(uint8_t**)(arena.rz_v + 0x10) = fresh;
                    *(uint8_t**)(arena.rz_v + 0x20) = fresh;
                    if (*(uint8_t**)(arena.rz_v + 0x28) == 0)
                        *(uint8_t**)(arena.rz_v + 0x28) = fresh;
                }

                uint8_t* entry = *(uint8_t**)(arena.rz_v + 0x20);
                ++*(uint32_t*)(arena.rz_v + 0x30);
                *(uint8_t**)(arena.rz_v + 0x20) = entry + 4;
                if (entry != 0)
                    *(ReferenceHandle*)entry = item;

                lock->Unlock();
            }
        } while (FUN_140d317d0(a0 + 0x13380, &item) != 0);
    }
}
}   // namespace f4m_140d32980

// @f4 0x140d32b90
namespace f4m_140d32b90 {
// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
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

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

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

enum EXTRA_DATA_TYPE
{
    EXTRA_REFR_INTERACTION = 0xa9,
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;

    char cData[0x18];
};

// src: PC_PDB_2019 (ExtraDataList: its list at 0x08, its lock at 0x20)
class ExtraDataList
{
public:
    bool HasType(EXTRA_DATA_TYPE aeType) const
    {
        BSAutoReadLock kLock(&kLock_);
        return kExtraData.HasExtra(aeType);
    }

    void* pVTable;
    BaseExtraList kExtraData;               // 0x08
    mutable BSReadWriteLock kLock_;         // 0x20
};

class NiAVObject;
class TESObjectREFR;
class Actor;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    void RemoveAutoWaterFromWaterCollisionManager();
    void RemoveReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (TESObjectREFR, 0x110 bytes: the handle reference count at 0x20, parent cell at 0xb8, extra data
// at 0x100, model state at 0x10a)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unresolved_vfunc_074();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_075();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_076();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_077();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_078();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_079();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_080();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_081();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_082();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_083();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_084();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_085();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_086();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_087();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_088();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_089();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_090();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_091();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_092();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_093();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_094();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_095();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_096();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_097();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_098();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_099();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void Set3D(NiAVObject* apObject, bool abQueueAttach);   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void SetParentCell(TESObjectCELL* apCell);   // slot 191 (+0x5f8)
    void RemoveParentsFromPersistentChildren();
    void RemoveInventoryChanges();
    BSPointerHandle<TESObjectREFR> GetHandle();

    char cData30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;     // 0xb8
    char cData0C0[0x100 - 0xc0];
    ExtraDataList* pExtraList;      // 0x100
    unsigned short usRefScale;      // 0x108
    unsigned char eModelState;      // 0x10a
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual void unresolved_vfunc_199();   // slot 199 (+0x638)
    virtual void unresolved_vfunc_200();   // slot 200 (+0x640)
    virtual void unresolved_vfunc_201();   // slot 201 (+0x648)
    virtual void unresolved_vfunc_202();   // slot 202 (+0x650)
    virtual void unresolved_vfunc_203();   // slot 203 (+0x658)
    virtual void unresolved_vfunc_204();   // slot 204 (+0x660)
    virtual void unresolved_vfunc_205();   // slot 205 (+0x668)
    virtual void unresolved_vfunc_206();   // slot 206 (+0x670)
    virtual void unresolved_vfunc_207();   // slot 207 (+0x678)
    virtual void unresolved_vfunc_208();   // slot 208 (+0x680)
    virtual void unresolved_vfunc_209();   // slot 209 (+0x688)
    virtual void unresolved_vfunc_210();   // slot 210 (+0x690)
    virtual void unresolved_vfunc_211();   // slot 211 (+0x698)
    virtual void unresolved_vfunc_212();   // slot 212 (+0x6a0)
    virtual void unresolved_vfunc_213();   // slot 213 (+0x6a8)
    virtual void unresolved_vfunc_214();   // slot 214 (+0x6b0)
    virtual void unresolved_vfunc_215();   // slot 215 (+0x6b8)
    virtual void unresolved_vfunc_216();   // slot 216 (+0x6c0)
    virtual void unresolved_vfunc_217();   // slot 217 (+0x6c8)
    virtual void unresolved_vfunc_218();   // slot 218 (+0x6d0)
    virtual void unresolved_vfunc_219();   // slot 219 (+0x6d8)
    virtual void unresolved_vfunc_220();   // slot 220 (+0x6e0)
    virtual void unresolved_vfunc_221();   // slot 221 (+0x6e8)
    virtual void unresolved_vfunc_222();   // slot 222 (+0x6f0)
    virtual void unresolved_vfunc_223();   // slot 223 (+0x6f8)
    virtual void unresolved_vfunc_224();   // slot 224 (+0x700)
    virtual void unresolved_vfunc_225();   // slot 225 (+0x708)
    virtual void unresolved_vfunc_226();   // slot 226 (+0x710)
    virtual void unresolved_vfunc_227();   // slot 227 (+0x718)
    virtual void unresolved_vfunc_228();   // slot 228 (+0x720)
    virtual void unresolved_vfunc_229();   // slot 229 (+0x728)
    virtual void unresolved_vfunc_230();   // slot 230 (+0x730)
    virtual void unresolved_vfunc_231();   // slot 231 (+0x738)
    virtual void unresolved_vfunc_232();   // slot 232 (+0x740)
    virtual void unresolved_vfunc_233();   // slot 233 (+0x748)
    virtual void unresolved_vfunc_234();   // slot 234 (+0x750)
    virtual void unresolved_vfunc_235();   // slot 235 (+0x758)
    virtual void unresolved_vfunc_236();   // slot 236 (+0x760)
    virtual void unresolved_vfunc_237();   // slot 237 (+0x768)
    virtual void unresolved_vfunc_238();   // slot 238 (+0x770)
    virtual void unresolved_vfunc_239();   // slot 239 (+0x778)
    virtual void unresolved_vfunc_240();   // slot 240 (+0x780)
    virtual void unresolved_vfunc_241();   // slot 241 (+0x788)
    virtual void unresolved_vfunc_242();   // slot 242 (+0x790)
    virtual void unresolved_vfunc_243();   // slot 243 (+0x798)
    virtual void unresolved_vfunc_244();   // slot 244 (+0x7a0)
    virtual void unresolved_vfunc_245();   // slot 245 (+0x7a8)
    virtual void unresolved_vfunc_246();   // slot 246 (+0x7b0)
    virtual void unresolved_vfunc_247();   // slot 247 (+0x7b8)
    virtual void unresolved_vfunc_248();   // slot 248 (+0x7c0)
    virtual void unresolved_vfunc_249();   // slot 249 (+0x7c8)
    virtual void unresolved_vfunc_250();   // slot 250 (+0x7d0)
    virtual void unresolved_vfunc_251();   // slot 251 (+0x7d8)
    virtual void unresolved_vfunc_252();   // slot 252 (+0x7e0)
    virtual void unresolved_vfunc_253();   // slot 253 (+0x7e8)
    virtual void unresolved_vfunc_254();   // slot 254 (+0x7f0)
    virtual void unresolved_vfunc_255();   // slot 255 (+0x7f8)
    virtual void StopCombat();   // slot 256 (+0x800)
};

// src: PC_PDB_2019 (TESDataHandler: a state flag at 0x100d)
class TESDataHandler
{
public:
    char cData[0x100d];
    bool bStateFlag;        // 0x100d (a state flag; its PDB name is not in the facts)
};

class ProcessLists
{
public:
    void RemoveActorFromTempChangeList(Actor* apActor);
};

// src: PC_PDB_2019 (RefrInteraction)
class RefrInteraction
{
public:
    static void ClearAllInteractions(TESObjectREFR& arRef);
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(const BSPointerHandle<T>& aItem);
};

class HandleManager;

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
// Not in the shared symbol map under their own names: TESObjectREFR::GetPersistFlagValue and TESObjectREFR::IsLODWater.
bool FUN_1403f4da0(TESObjectREFR* apRef);
bool FUN_1403f40e0(TESObjectREFR* apRef);

// src: PC_PDB_2019 (ModelLoader)
class ModelLoader
{
public:
    void CancelReference(TESObjectREFR* apRef);
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS
extern ModelLoader* DAT_1458cee90;   // ModelLoader::pinstanceS
extern ProcessLists* DAT_1458cee98;     // ProcessLists::pinstanceS

namespace
{
    struct ReferenceQueuePolicy
    {
    };

    template <class Policy>
    class ReferenceHandleProcessPolicy
    {
    protected:
        virtual bool ProcessItemImpl(const BSPointerHandle<TESObjectREFR>& aItem,
                                     BSPointerHandle<TESObjectREFR>& arProcessedItem) const;
    };

    // Deletes a queued reference (unless it is persistent while the data handler state flag at 0x100d is clear): detaches it
    // from LOD water, its persistent children, its 3D or pending model load, combat, its inventory changes, its
    // interactions and its cell, destroys its handle and hands back the handle it ends up with.
    // src: PC_PDB_2019 0x140d32b90
    template <>
    bool ReferenceHandleProcessPolicy<ReferenceQueuePolicy>::ProcessItemImpl(const BSPointerHandle<TESObjectREFR>& aItem,
                                                                               BSPointerHandle<TESObjectREFR>& arProcessedItem) const
    {
        bool bProcessed;
        NiPointer<TESObjectREFR> spRef;
        FUN_14000ac90(aItem, spRef);
        arProcessedItem = aItem;
        if (!spRef || (FUN_1403f4da0(spRef) && DAT_1458cf080 && !DAT_1458cf080->bStateFlag))
        {
            bProcessed = false;
        }
        else
        {
            bProcessed = true;
                if (FUN_1403f40e0(spRef) && spRef->pParentCell)
                spRef->pParentCell->RemoveAutoWaterFromWaterCollisionManager();
            spRef->RemoveParentsFromPersistentChildren();
            spRef->SetDelete(true);
            if (spRef->Get3D())
                spRef->Set3D(0, true);
            else if (spRef->eModelState == 1)
                DAT_1458cee90->CancelReference(spRef);
            Actor* pActor = spRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spRef)) : 0;
            if (pActor)
            {
                pActor->StopCombat();
                DAT_1458cee98->RemoveActorFromTempChangeList(pActor);
            }
            spRef->RemoveInventoryChanges();
            if (spRef->pExtraList->HasType(EXTRA_REFR_INTERACTION))
                RefrInteraction::ClearAllInteractions(*spRef);
            if (spRef->pParentCell)
            {
                spRef->pParentCell->RemoveReference(spRef);
                spRef->SetParentCell(0);
            }
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(spRef->GetHandle());
            arProcessedItem = spRef->GetHandle();
        }
        return bProcessed;
    }
}
}   // namespace f4m_140d32b90
