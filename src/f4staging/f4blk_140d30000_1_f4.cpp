// src/f4staging/f4blk_140d30000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140d31480
namespace f4m_140d31480 {
class TESBoundObject;

namespace BSTLocklessQueue
{
    // Lock-free ring of item pointers; each index sits on its own cache line.
    template <class T, unsigned int SlotCount, unsigned int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* item);

        T* slots[SlotCount];
        uint32_t readIndex;
        uint32_t unk404;
        uint64_t unk408;
        uint64_t unk410;
        uint64_t unk418;
        uint64_t unk420;
        uint64_t unk428;
        uint64_t unk430;
        uint64_t unk438;
        uint64_t unk440;
        uint64_t unk448;
        uint64_t unk450;
        uint64_t unk458;
        uint64_t unk460;
        uint64_t unk468;
        uint64_t unk470;
        uint64_t unk478;
        uint32_t commitIndex;
        uint32_t unk484;
        uint64_t unk488;
        uint64_t unk490;
        uint64_t unk498;
        uint64_t unk4A0;
        uint64_t unk4A8;
        uint64_t unk4B0;
        uint64_t unk4B8;
        uint64_t unk4C0;
        uint64_t unk4C8;
        uint64_t unk4D0;
        uint64_t unk4D8;
        uint64_t unk4E0;
        uint64_t unk4E8;
        uint64_t unk4F0;
        uint64_t unk4F8;
        uint32_t writeIndex;
        uint32_t unk504;
        uint64_t unk508;
        uint64_t unk510;
        uint64_t unk518;
        uint64_t unk520;
        uint64_t unk528;
        uint64_t unk530;
        uint64_t unk538;
        uint64_t unk540;
        uint64_t unk548;
        uint64_t unk550;
        uint64_t unk558;
        uint64_t unk560;
        uint64_t unk568;
        uint64_t unk570;
        uint64_t unk578;
        uint32_t reserveIndex;
        uint32_t unk584;
        uint64_t unk588;
        uint64_t unk590;
        uint64_t unk598;
        uint64_t unk5A0;
        uint64_t unk5A8;
        uint64_t unk5B0;
        uint64_t unk5B8;
        uint64_t unk5C0;
        uint64_t unk5C8;
        uint64_t unk5D0;
        uint64_t unk5D8;
        uint64_t unk5E0;
        uint64_t unk5E8;
        uint64_t unk5F0;
        uint64_t unk5F8;
    };
}

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* block) const;
};

// Paged FIFO; each page holds PageSize items followed by the next-page link.
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

    void RemoveHeadPage(bool freePage)
    {
        Page* page = head;
        Page* next = head->next;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            page->next = freePages;
            freePages = head;
            head = next;
        }
    }

    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// A lockless queue of fixed capacity, backed by a locked overflow arena.
template <class T, unsigned int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& out);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    BSTLocklessQueue::PtrMultiProdCons<T, 128, 0> queue;
    BSTLocklessQueue::PtrMultiProdCons<T, 128, 0> freeQueue;
    BSSpinLock overflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> overflow;
};

// Takes the oldest item, first from the lockless queue, then from the overflow arena.
// src: PC_PDB_2019 0x140d31480
template <class T, unsigned int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& out)
{
    bool result = false;
    T* item = queue.Next();
    if (item) {
        out = *item;
        freeQueue.Add(item);
        result = true;
    } else {
        BSAutoLock<BSSpinLock> lock(overflowLock);
        if (overflow.count != 0) {
            out = *overflow.readCursor;
            overflow.ClearFront(true);
            result = true;
        }
    }
    return result;
}

template class QueueWithOverflow<TESBoundObject*, 64>;
}   // namespace f4m_140d31480

// @f4 0x140d31590
namespace f4m_140d31590 {
class MuzzleFlash;

namespace BSTLocklessQueue
{
    // Lock-free ring of item pointers; each index sits on its own cache line.
    template <class T, unsigned int SlotCount, unsigned int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* item);

        T* slots[SlotCount];
        uint32_t readIndex;
        uint32_t unk204;
        uint64_t unk208;
        uint64_t unk210;
        uint64_t unk218;
        uint64_t unk220;
        uint64_t unk228;
        uint64_t unk230;
        uint64_t unk238;
        uint64_t unk240;
        uint64_t unk248;
        uint64_t unk250;
        uint64_t unk258;
        uint64_t unk260;
        uint64_t unk268;
        uint64_t unk270;
        uint64_t unk278;
        uint32_t commitIndex;
        uint32_t unk284;
        uint64_t unk288;
        uint64_t unk290;
        uint64_t unk298;
        uint64_t unk2A0;
        uint64_t unk2A8;
        uint64_t unk2B0;
        uint64_t unk2B8;
        uint64_t unk2C0;
        uint64_t unk2C8;
        uint64_t unk2D0;
        uint64_t unk2D8;
        uint64_t unk2E0;
        uint64_t unk2E8;
        uint64_t unk2F0;
        uint64_t unk2F8;
        uint32_t writeIndex;
        uint32_t unk304;
        uint64_t unk308;
        uint64_t unk310;
        uint64_t unk318;
        uint64_t unk320;
        uint64_t unk328;
        uint64_t unk330;
        uint64_t unk338;
        uint64_t unk340;
        uint64_t unk348;
        uint64_t unk350;
        uint64_t unk358;
        uint64_t unk360;
        uint64_t unk368;
        uint64_t unk370;
        uint64_t unk378;
        uint32_t reserveIndex;
        uint32_t unk384;
        uint64_t unk388;
        uint64_t unk390;
        uint64_t unk398;
        uint64_t unk3A0;
        uint64_t unk3A8;
        uint64_t unk3B0;
        uint64_t unk3B8;
        uint64_t unk3C0;
        uint64_t unk3C8;
        uint64_t unk3D0;
        uint64_t unk3D8;
        uint64_t unk3E0;
        uint64_t unk3E8;
        uint64_t unk3F0;
        uint64_t unk3F8;
    };
}

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* block) const;
};

// Paged FIFO; each page holds PageSize items followed by the next-page link.
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

    void RemoveHeadPage(bool freePage)
    {
        Page* page = head;
        Page* next = head->next;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            page->next = freePages;
            freePages = head;
            head = next;
        }
    }

    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// A lockless queue of fixed capacity, backed by a locked overflow arena.
template <class T, unsigned int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& out);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    BSTLocklessQueue::PtrMultiProdCons<T, 64, 0> queue;
    BSTLocklessQueue::PtrMultiProdCons<T, 64, 0> freeQueue;
    BSSpinLock overflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> overflow;
};

// Takes the oldest item, first from the lockless queue, then from the overflow arena.
// src: PC_PDB_2019 0x140d31590
template <class T, unsigned int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& out)
{
    bool result = false;
    T* item = queue.Next();
    if (item) {
        out = *item;
        freeQueue.Add(item);
        result = true;
    } else {
        BSAutoLock<BSSpinLock> lock(overflowLock);
        if (overflow.count != 0) {
            out = *overflow.readCursor;
            overflow.ClearFront(true);
            result = true;
        }
    }
    return result;
}

template class QueueWithOverflow<const MuzzleFlash*, 32>;
}   // namespace f4m_140d31590

// @f4 0x140d316a0
namespace f4m_140d316a0 {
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

struct MovieResource {
    void* p0;
    uint32_t i1;
    uint32_t unk0c;
    __forceinline MovieResource() : p0(0), i1(0) {}
};

typedef QueueWithOverflow<MovieResource, 4> TargetQueue;

// src: PC_PDB_2019 0x140d316a0
template <>
bool TargetQueue::Pop(MovieResource& arOut)
{
    bool bPopped = false;
    MovieResource* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = MovieResource();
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
}   // namespace f4m_140d316a0

// @f4 0x140d317d0
namespace f4m_140d317d0 {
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

class TESObjectREFR;
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
    __forceinline BSUntypedPointerHandle() : uiHandle(0) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    __forceinline BSPointerHandle() {}
};

typedef QueueWithOverflow<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 64> TargetQueue;

// src: PC_PDB_2019 0x140d317d0
template <>
bool TargetQueue::Pop(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arOut)
{
    bool bPopped = false;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >();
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
}   // namespace f4m_140d317d0

// @f4 0x140d318e0
namespace f4m_140d318e0 {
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

class TESObjectREFR;
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
    __forceinline BSUntypedPointerHandle() : uiHandle(0) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    __forceinline BSPointerHandle() {}
};

typedef QueueWithOverflow<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 2048> TargetQueue;

// src: PC_PDB_2019 0x140d318e0
template <>
bool TargetQueue::Pop(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arOut)
{
    bool bPopped = false;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >();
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
}   // namespace f4m_140d318e0

// @f4 0x140d319f0
namespace f4m_140d319f0 {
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

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long iRefCount;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer() : pObject(0) {}
    __forceinline ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->iRefCount) == 0) {
                delete p;
            }
        }
    }
    __forceinline BSTSmartPointer& operator=(T* p) {
        if (pObject != p) {
            T* old = pObject;
            if (p) {
                _InterlockedIncrement(&p->iRefCount);
            }
            pObject = p;
            if (old) {
                if (_InterlockedDecrement(&old->iRefCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& o) {
        T* p = o.pObject;
        if (p != pObject) {
            T* old = pObject;
            if (p) {
                _InterlockedIncrement(&p->iRefCount);
            }
            pObject = p;
            if (old) {
                if (_InterlockedDecrement(&old->iRefCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

typedef QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d319f0
template <>
bool TargetQueue::Pop(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arOut)
{
    bool bPopped = false;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>* pItem = m_kQueue.Next();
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
}   // namespace f4m_140d319f0

// @f4 0x140d31b90
namespace f4m_140d31b90 {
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

class BipedAnim {
public:
    volatile long iRefCount;
    ~BipedAnim();
    static __forceinline void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer() : pObject(0) {}
    __forceinline ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->iRefCount) == 0) {
                delete p;
            }
        }
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& o);
    __forceinline BSTSmartPointer& operator=(T* p) {
        if (pObject != p) {
            T* old = pObject;
            pObject = p;
            if (old) {
                if (_InterlockedDecrement(&old->iRefCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

typedef QueueWithOverflow<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d31b90
template <>
bool TargetQueue::Pop(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arOut)
{
    bool bPopped = false;
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>* pItem = m_kQueue.Next();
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
}   // namespace f4m_140d31b90

// @f4 0x140d31d40
namespace f4m_140d31d40 {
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
class BSCloneReserver : public NiRefObject {};

typedef QueueWithOverflow<NiPointer<BSCloneReserver>, 64> TargetQueue;

// src: PC_PDB_2019 0x140d31d40
template <>
bool TargetQueue::Pop(NiPointer<BSCloneReserver>& arOut)
{
    bool bPopped = false;
    NiPointer<BSCloneReserver>* pItem = m_kQueue.Next();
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
}   // namespace f4m_140d31d40

// @f4 0x140d31ed0
namespace f4m_140d31ed0 {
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

typedef QueueWithOverflow<NiPointer<BSTempEffect>, 16> TargetQueue;

// src: PC_PDB_2019 0x140d31ed0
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
}   // namespace f4m_140d31ed0
