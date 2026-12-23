// src/f4staging/f4blk_142110000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <cstring>

// @f4 0x142115050
namespace f4m_142115050 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitState);

public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAligned);

    static __forceinline MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

namespace ScaleformFile { struct FileData; struct DBTraits {}; }


namespace anon_142115050 {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* FUN_141b6cfb0(BSResource::EntryBase* apThis, const BSResource::ID& arID);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            FUN_141b6cfb0(p, arID);
            p->pNext = 0;
            p->Data = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon_142115050::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;
    void RemoveTombstones();

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    ScaleformFile::FileData*,
    BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_142115050;

extern "C" CacheTraits_142115050::TEntry DAT_1438676c0;

namespace anon_142115050 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_142115050::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits_142115050::TEntry** appTable, uint32_t auiTableSize, CacheTraits_142115050::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits_142115050> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x142115050
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &DAT_1438676c0);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1438676c0);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        RemoveTombstones();
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1438676c0) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon_142115050
}   // namespace f4m_142115050

// @f4 0x142115410
namespace f4m_142115410 {
namespace ScaleformFile { struct FileData {}; struct DBTraits {}; }
namespace BSResource {
template<class T> class EntryDB {};
template<class T, class D> struct EntryDBTraits { struct CArgs {}; };
template<class T, class Args> class Entry {};
template<class T1, class T2> class RHandleType {};
template<class H, unsigned int N> struct StreamerTraits {
  struct StreamRequest {
    void* m_pad00;
    void* m_pad08;
    StreamRequest* m_left;    // 0x10
    StreamRequest* m_right;   // 0x18
    void* m_pad20;
    StreamRequest* m_parent;  // 0x28 (color bit in low bit)
  };
  struct StreamRequestKey {};
  struct RBTNodeAccess {};
};
}

template<class K, class V, class A> class BSTIntrusiveRBTree {
  struct LeftRight {};
  template<class Op> static K* Iterate(K* apNode);
public:
  struct Force { static K* (*get())(K*) { return &BSTIntrusiveRBTree::Iterate<LeftRight>; } };
};

// src: PC_PDB_2019 0x142115410
template<class K, class V, class A>
template<class Op>
K* BSTIntrusiveRBTree<K, V, A>::Iterate(K* apNode)
{
    K* succ = 0;
    if (apNode)
    {
        K* right = apNode->m_right;
        if (right)
        {
            succ = right;
            K* n = right->m_left;
            while (n)
            {
                succ = n;
                n = n->m_left;
            }
        }
        else
        {
            K* p = (K*)((uintptr_t)apNode->m_parent & ~(uintptr_t)1);
            while (p && !succ)
            {
                if (p->m_left == apNode)
                    succ = p;
                else
                {
                    apNode = p;
                    p = (K*)((uintptr_t)p->m_parent & ~(uintptr_t)1);
                }
            }
        }
    }
    return succ;
}

typedef BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2> ST;
typedef BSTIntrusiveRBTree<ST::StreamRequest, ST::StreamRequestKey, ST::RBTNodeAccess> TREE;

ST::StreamRequest* (*forceIter)(ST::StreamRequest*) = &TREE::Force::get();
}   // namespace f4m_142115410

// @f4 0x142115480
namespace f4m_142115480 {
// addr: 0x140d54b60
// src: PC_PDB_2019 0x140d54b60
// src: public symbol name, PC_PDB_2019 0x140d54b60

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock_140d54b60
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// BSResource::Entry
struct Entry_140d54b60
{
    uint8_t pad00[0x18];
    Entry_140d54b60* pNext;
};

// BSResource::EntryDBBase
class EntryDBBase_140d54b60
{
public:
    // ReleaseEntry
    void FUN_1421192b0(Entry_140d54b60* apEntry, uint32_t auiBucket);
};

// lambda capturing the database
struct Functor_140d54b60
{
    EntryDBBase_140d54b60* pDB;

    void operator()(Entry_140d54b60* apEntry, uint32_t auiBucket) const
    {
        pDB->FUN_1421192b0(apEntry, auiBucket);
    }
};

// BSResource::EntryQueue
struct EntryQueue_140d54b60
{
    BSNonReentrantSpinLock_140d54b60 kLock;
    Entry_140d54b60* pHead;
    Entry_140d54b60** ppTail;

    bool Pop(Entry_140d54b60*& arpEntry)
    {
        kLock.Lock();
        bool bResult;
        Entry_140d54b60* pEntry = pHead;
        if (pEntry)
        {
            arpEntry = pEntry;
            pHead = pEntry->pNext;
            pEntry->pNext = 0;
            bResult = true;
            if (!pHead)
                ppTail = &pHead;
        }
        else
            bResult = false;
        kLock.Unlock();
        return bResult;
    }
};

// BSResource::EntryBucketQueue
class EntryBucketQueue_140d54b60
{
public:
    void FUN_142115480(const Functor_140d54b60& aFunctor);

    EntryQueue_140d54b60 kQueues[2];
    volatile long uiCurrent;
};

void EntryBucketQueue_140d54b60::FUN_142115480(const Functor_140d54b60& aFunctor)
{
    uint32_t uiBucket;
    do
    {
        uiBucket = uiCurrent;
    } while ((uint32_t)_InterlockedCompareExchange(&uiCurrent, (uiBucket - 1) & 1, uiBucket) != uiBucket);

    EntryQueue_140d54b60& kQueue = kQueues[uiBucket];
    Entry_140d54b60* pEntry = 0;
    while (kQueue.Pop(pEntry))
        aFunctor(pEntry, uiBucket);
}
}   // namespace f4m_142115480

// @f4 0x142115570
namespace f4m_142115570 {
class RBNodeLocal;

extern "C" {
void __fastcall FUN_142115a90(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall FUN_142115b00(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x10];
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;
    uint64_t pad20;
    uint64_t uiParentPtrAndBlackBit;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x142115570
bool FUN_142115570(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirLR::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        RotateInline<DirLR>(arpTreeRoot, arpParent);
        pSibling = DirLR::Right(arpParent);
    }
    RBNodeLocal* pNear = DirLR::Left(pSibling);
    RBNodeLocal* pFar = DirLR::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            FUN_142115b00(&arpTreeRoot, pSibling);
            pSibling = DirLR::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirLR::Right(pSibling)) {
            DirLR::Right(pSibling)->SetBlack();
        }
        FUN_142115a90(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_142115570

// @f4 0x1421156b0
namespace f4m_1421156b0 {
class RBNodeLocal;

extern "C" {
void __fastcall FUN_142115b00(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall FUN_142115a90(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x10];
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;
    uint64_t pad20;
    uint64_t uiParentPtrAndBlackBit;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x1421156b0
bool FUN_1421156b0(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirRL::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        RotateInline<DirRL>(arpTreeRoot, arpParent);
        pSibling = DirRL::Right(arpParent);
    }
    RBNodeLocal* pNear = DirRL::Left(pSibling);
    RBNodeLocal* pFar = DirRL::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            FUN_142115a90(&arpTreeRoot, pSibling);
            pSibling = DirRL::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirRL::Right(pSibling)) {
            DirRL::Right(pSibling)->SetBlack();
        }
        FUN_142115b00(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_1421156b0

// @f4 0x1421157f0
namespace f4m_1421157f0 {
// src: PC_PDB_2019 0x1421157f0

struct RBNode {
    uint8_t unk00[0x10];
    RBNode* left;
    RBNode* right;
    uint8_t unk20[8];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };

    inline RBNode* parent() const {
        return (RBNode*)(parentAndColor & ~1ULL);
    }
    inline void setParent(RBNode* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};

bool target_1421157f0(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->right;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* r = p->right;
    if (*curPtr == r) {
        RBNode* rl = r->left;
        RBNode* pParent = p->parent();
        r->left = p;
        p->setParent(r);
        p->right = rl;
        if (rl) {
            rl->setParent(p);
        }
        if (!pParent) {
            *root = r;
        } else if (pParent->left == p) {
            pParent->left = r;
        } else {
            pParent->right = r;
        }
        r->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    uint64_t rawGgp = gp->parentAndColor & ~1ULL;
    gp->parentAndColor = rawGgp;
    RBNode* gpLeft = gp->left;
    RBNode* gpLeftRight = gpLeft->right;
    gpLeft->right = gp;
    gp->setParent(gpLeft);
    RBNode* ggp = (RBNode*)(rawGgp & ~1ULL);
    gp->left = gpLeftRight;
    if (gpLeftRight) {
        gpLeftRight->setParent(gp);
    }
    if (!ggp) {
        *root = gpLeft;
    } else if (ggp->right == gp) {
        ggp->right = gpLeft;
    } else {
        ggp->left = gpLeft;
    }
    gpLeft->setParent(ggp);
    return true;
}
}   // namespace f4m_1421157f0

// @f4 0x142115940
namespace f4m_142115940 {
// src: PC_PDB_2019 0x142115940

struct RBNode {
    uint8_t unk00[0x10];
    RBNode* left;
    RBNode* right;
    uint8_t unk20[8];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };

    inline RBNode* parent() const {
        return (RBNode*)(parentAndColor & ~1ULL);
    }
    inline void setParent(RBNode* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};

bool target_142115940(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->left;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* l = p->left;
    if (*curPtr == l) {
        RBNode* lr = l->right;
        RBNode* pParent = p->parent();
        l->right = p;
        p->setParent(l);
        p->left = lr;
        if (lr) {
            lr->setParent(p);
        }
        if (!pParent) {
            *root = l;
        } else if (pParent->right == p) {
            pParent->right = l;
        } else {
            pParent->left = l;
        }
        l->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    uint64_t rawGgp = gp->parentAndColor & ~1ULL;
    gp->parentAndColor = rawGgp;
    RBNode* gpRight = gp->right;
    RBNode* gpRightLeft = gpRight->left;
    gpRight->left = gp;
    gp->setParent(gpRight);
    RBNode* ggp = (RBNode*)(rawGgp & ~1ULL);
    gp->right = gpRightLeft;
    if (gpRightLeft) {
        gpRightLeft->setParent(gp);
    }
    if (!ggp) {
        *root = gpRight;
    } else if (ggp->left == gp) {
        ggp->left = gpRight;
    } else {
        ggp->right = gpRight;
    }
    gpRight->setParent(ggp);
    return true;
}
}   // namespace f4m_142115940

// @f4 0x142115a90
namespace f4m_142115a90 {
// src: PC_PDB_2019 0x142115a90
// Right rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode_142115a90
{
	void* unk00;
	void* unk08;
	TreeNode_142115a90* right;
	TreeNode_142115a90* left;
	void* unk20;
	uintptr_t parentAndColor;

	TreeNode_142115a90* GetParent() const { return reinterpret_cast<TreeNode_142115a90*>(parentAndColor & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode_142115a90* a_parent)
	{
		parentAndColor &= 1;
		parentAndColor |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct Tree_142115a90
{
	TreeNode_142115a90* root;

	void FUN_142115a90(TreeNode_142115a90* a_node);
};

void Tree_142115a90::FUN_142115a90(TreeNode_142115a90* a_node)
{
	TreeNode_142115a90* pivot = a_node->left;
	TreeNode_142115a90* parent = a_node->GetParent();
	TreeNode_142115a90* inner = pivot->right;
	pivot->right = a_node;
	a_node->SetParent(pivot);
	a_node->left = inner;
	if (inner)
		inner->SetParent(a_node);
	if (!parent)
		root = pivot;
	else if (parent->right == a_node)
		parent->right = pivot;
	else
		parent->left = pivot;
	pivot->SetParent(parent);
}
}   // namespace f4m_142115a90

// @f4 0x142115b00
namespace f4m_142115b00 {
struct StreamRequestNode
{
    int unk00;                    // 0x00
    int unk04;                    // 0x04
    int unk08;                    // 0x08
    int unk0c;                    // 0x0c
    StreamRequestNode* m_right;   // 0x10
    StreamRequestNode* m_left;    // 0x18
    int unk20;                    // 0x20
    int unk24;                    // 0x24
    StreamRequestNode* m_parent;  // 0x28
};

// src: PC_PDB_2019 0x142115b00 (BSTIntrusiveRBTree Rotate RightLeft)
void FUN_142115b00(StreamRequestNode** arpTreeRoot, StreamRequestNode* apNode)
{
    StreamRequestNode* pRight = apNode->m_right;
    StreamRequestNode* pParent = (StreamRequestNode*)((unsigned __int64)apNode->m_parent & ~(unsigned __int64)1);
    StreamRequestNode* pLeft = pRight->m_left;

    pRight->m_left = apNode;
    apNode->m_parent = (StreamRequestNode*)(((unsigned __int64)apNode->m_parent & 1) | (unsigned __int64)pRight);
    apNode->m_right = pLeft;

    if (pLeft)
    {
        pLeft->m_parent = (StreamRequestNode*)(((unsigned __int64)pLeft->m_parent & 1) | (unsigned __int64)apNode);
    }

    if (pParent == 0)
    {
        *arpTreeRoot = pRight;
    }
    else if (pParent->m_left == apNode)
    {
        pParent->m_left = pRight;
    }
    else
    {
        pParent->m_right = pRight;
    }

    pRight->m_parent = (StreamRequestNode*)(((unsigned __int64)pRight->m_parent & 1) | (unsigned __int64)pParent);
}
}   // namespace f4m_142115b00

// @f4 0x142115ca0
namespace f4m_142115ca0 {
extern void FUN_141b13830(void);

int64_t FUN_142115ca0(int64_t argument1)
{
  FUN_141b13830();
  *(uint64_t *)(argument1 + 0x18) = 0;
  *(uint64_t *)(argument1 + 0x20) = 0;
  *(uint64_t *)(argument1 + 8) = 0;
  *(uint64_t **)(argument1 + 0x10) = (uint64_t *)(argument1 + 8);
  *(uint64_t *)(argument1 + 0x28) = 0;
  *(uint64_t *)(argument1 + 0x30) = 0;
  *(uint32_t *)(argument1 + 0x38) = 0;
  return argument1;
}
}   // namespace f4m_142115ca0

// @f4 0x142115d50
namespace f4m_142115d50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

void FUN_141b6cfb0(void*);

void* FUN_142115d50(Object* apArg1)
{
    FUN_141b6cfb0(apArg1);
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace f4m_142115d50

// @f4 0x142115db0
namespace f4m_142115db0 {
extern const void* const DAT_142eb9738[];

struct FileEntryDB_142115db0
{
    const void* const* vtable;   
    uint8_t unk08[0xf8];
    uint64_t unk100;             
    uint8_t unk108[0x8f8];
    uint64_t unkA00;             
};

extern FileEntryDB_142115db0* DAT_146577f78;

void FUN_141b6d0f0(FileEntryDB_142115db0* object);
void FUN_142115e20(void* object);

FileEntryDB_142115db0* FUN_142115db0(FileEntryDB_142115db0* object)
{
    FUN_141b6d0f0(object);
    FUN_142115e20(&object->unk100);
    uint64_t* tail = &object->unkA00;
    DAT_146577f78 = tail ? (FileEntryDB_142115db0*)((uint8_t*)tail - 0xa00) : 0;
    object->vtable = DAT_142eb9738;
    return object;
}
}   // namespace f4m_142115db0

// @f4 0x142115e20
namespace f4m_142115e20 {
class ScaleformFile {public:struct FileData;struct DBTraits {};};
template<class T> struct BSTAtomicValue {T Value; BSTAtomicValue(T value):Value(value) {} operator T()const{return Value;} };
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T> class EntryDB;
template<class T,class DB> struct EntryDBTraits {struct CArgs;};
template<class T,class Args> class Entry;
template<class E,class DB> class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count> struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits> class __declspec(align(128)) REntryCache {
public:
// bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0) { ppTable=static_cast<typename Traits::EntryType**>(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N> class __declspec(align(128)) Streamer {unsigned char storage[1920];public:Streamer();};
template<class E> struct EntryQueue {BSNonReentrantSpinLock Lock;E* pHead;E** ppTail;EntryQueue():pHead(0),ppTail(&pHead){}};
template<class E,unsigned int N> struct EntryBucketQueue {EntryQueue<E> Buckets[N];/* bsresource/bsresourceentryqueue.h:228 PC_PDB_2019 */ volatile unsigned int uiStep;EntryBucketQueue() {uiStep=0;} ~EntryBucketQueue();};
template<class Traits> struct EntryDBBase;
template<class T,class DB> struct __declspec(align(128)) EntryDBBase<EntryDBTraits<T,DB>>:EntryDBBaseUtil,T {
 typedef typename EntryDBTraits<T,DB>::CArgs Args;
 REntryCache<EntryCacheTraits<ScaleformFile::FileData*,Args,DAP,64>> ECache;
 Streamer<RHandleType<Entry<ScaleformFile::FileData*,Args>,DB>,2> EStreamer;
 EntryBucketQueue<Entry<ScaleformFile::FileData*,Args>,2> ReleaseQueue;
 EntryDBBase();
};
// src: PC_PDB_2019 0x142115e20
template<> EntryDBBase<EntryDBTraits<ScaleformFile::DBTraits,EntryDB<ScaleformFile::DBTraits>>>::EntryDBBase() {}
}






}   // namespace f4m_142115e20

// @f4 0x142115f00
namespace f4m_142115f00 {
void FUN_142115f20(void*);

void* FUN_142115f00(void* apArg1)
{
    FUN_142115f20(apArg1);
    return apArg1;
}
}   // namespace f4m_142115f00

// @f4 0x142115f20
namespace f4m_142115f20 {
namespace ScaleformFile {
struct FileData;
struct DBTraits;
}  // namespace ScaleformFile
namespace BSResource {
template <class Traits>
class EntryDB;
template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};
template <class Data, class Args>
class Entry;
template <class E, class DB>
class RHandleType;
template <class Handle, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        StreamRequest() {
            KeyHigh = ~0ULL;
            KeyLow = ~0ULL;
            pLeft = 0;
            pRight = 0;
            ppRoot = 0;
            ParentAndBlack = 0;
            ppTableSlot = 0;
            pEntry = 0;
        }
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };
};
}  // namespace BSResource
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x142115f20
template <>
ObjQueueBase<
    PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>::StreamRequest, 4, 0>,
    BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>::StreamRequest,
    2,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_142115f20
