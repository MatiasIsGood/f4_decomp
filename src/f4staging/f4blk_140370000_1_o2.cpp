// src/f4staging/f4blk_140370000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x140371070
namespace f4m_140371070 {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
};

extern char DAT_142c82820[];
void FUN_141b15a30(Object*, unsigned int, void*);
void FUN_141b15ba0(Object*, unsigned int);

void FUN_140371070(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u50 = auiArg1;
	FUN_141b15a30(apThis, 0x10000, DAT_142c82820);
	FUN_141b15ba0(apThis, 0);
}
}   // namespace f4m_140371070

// @f4 0x1403710a0
namespace f4m_1403710a0 {
// src: PC_PDB_2019 0x1403710a0 (BGSCombinedCellGeometryDB::LoadTask::StoreClone,
// Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp): under the clone-map lock, maps a geometry to its clone,
// growing the table until the insert succeeds.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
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

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

class BSGeometry;
class BSFadeNode;

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int GetHash(const Key& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        return uiHash;
    }
};

template <class Key, class T, class Storage>
struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator;

// src: PC_PDB_2019 (BSTScatterTableTraits)
template <class Key, class T, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef T mapped_type;
    typedef HashPolicy hash_policy;
    typedef BSTScatterTableEntry<Key, T, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel;

namespace BGSCombinedCellGeometryDB
{
    class LoadTask;
}

// src: PC_PDB_2019 (BSTScatterTableBase, reduced)
template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

    friend class BGSCombinedCellGeometryDB::LoadTask;

public:
    char unk00[0x20];
    typename Traits::entry_type* pTable;   // 20

private:
    void Rehash() throw();
};

// src: PC_PDB_2019 (BSTScatterTableKernel, reduced)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class Functor>
    bool SetAt(typename Traits::entry_type* apTable, unsigned int auiHash, const key_type& aKey,
               const mapped_type& aValue, Functor& aFunctor) throw();

};

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry*, NiPointer<BSFadeNode>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSGeometry*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>, BSTScatterTableDefaultKVStorage> >,
    8> > CloneTable;

// src: PC_PDB_2019 (BSTHashMap<BSGeometry*, NiPointer<BSFadeNode>, BSTDefaultScatterTable>, reduced)
struct CloneHashMap
{
    unsigned __int64 uiHeader;  // 00
    CloneTable kTable;          // 08
};

namespace BGSCombinedCellGeometryDB
{
    // src: PC_PDB_2019 (BGSCombinedCellGeometryDB::LoadTask, reduced)
    class LoadTask
    {
    public:
        void StoreClone(BSGeometry* apGeom, const NiPointer<BSFadeNode>& arspClone);

        char unk00[0xd0];
        CloneHashMap CloneMap;                  // d0
        char unk100[0x128 - 0x100];
        BSNonReentrantSpinLock CloneMapLock;    // 128
    };

    void LoadTask::StoreClone(BSGeometry* apGeom, const NiPointer<BSFadeNode>& arspClone)
    {
        BSNonReentrantSpinLock* pLock = &CloneMapLock;
        pLock->Lock();
        CloneTable& table = CloneMap.kTable;
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<BSGeometry*>::GetHash(apGeom);
        CloneTable::NoOpPreviousValueFunctor functor;
        while (!table.SetAt(table.pTable, uiHash, apGeom, arspClone, functor))
            table.Rehash();
        if (pLock)
            pLock->Unlock();
    }
}
}   // namespace f4m_1403710a0

// @f4 0x140371340
namespace f4m_140371340 {
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject DAT_142c172a8;
}

bool FUN_140371340(void* param_rcx)
{
    void* handle = *reinterpret_cast<void**>(param_rcx);
    uint32_t result = DAT_142c172a8(handle, 0);

    return (result == 0x102);
}
}   // namespace f4m_140371340

// @f4 0x140371360
namespace f4m_140371360 {
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject DAT_142c172a8;
}

bool FUN_140371360(void* param_rcx)
{
    void* handle = *reinterpret_cast<void**>(param_rcx);
    uint32_t result = DAT_142c172a8(handle, 0);

    return (result == 0x102);
}
}   // namespace f4m_140371360

// @f4 0x140371600
namespace f4m_140371600 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

// One value the acquisition protocol stages in the home area before the
// compare-exchange.  src: reasoned name
struct SpinWaitValue {
    volatile long value;
};

// The spin lock this acquisition routine belongs to.  src: reasoned name
// (BSSpinLock's fields are not declared in the shared header for a member
// function, so the lock word is modelled here)
struct SpinLockState {
    volatile long owner;

    bool TryLock(uint32_t* spins);
};

// Tries to take the lock by swapping 1 for the busy bit, and backs off with a
// yielding or sleeping wait when the lock is already held.  src: reasoned name
bool SpinLockState::TryLock(uint32_t* spins)
{
    SpinWaitValue desired;
    SpinWaitValue expected;
    desired.value = 0x80000000;
    expected.value = 1;

    bool ok = _InterlockedCompareExchange(&owner, desired.value, expected.value) == 1;
    if (!ok) {
        _InterlockedDecrement(&owner);
        if (*spins < 10000) {
            *spins += 1;
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140371600

// @f4 0x1403716a0
namespace f4m_1403716a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_1403716a0 {
    volatile long raw;
};

bool FUN_1403716a0(LockVal_1403716a0* lockVal, uint32_t* spinCount) {
    LockVal_1403716a0 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_1403716a0 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_1403716a0

// @f4 0x140371740
namespace f4m_140371740 {
class TESObjectCELL
{
public:
    void AttachCombinedObjectArt();
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

// The TES singleton.
extern TES* DAT_145aa4288;
// Switch for the combined-geometry path; a task has nothing left to do while it is off.
extern bool DAT_1436e9c00;

namespace BSResource
{
    // What a resource handle points at. The top bits of the control word hold the load state.
    struct EntryBase
    {
        enum
        {
            STATE_MASK    = 0x70000000,
            STATE_NONE    = 0x00000000,
            STATE_DROPPED = 0x50000000
        };

        unsigned int QState() const { return uiCtrl & STATE_MASK; }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a volatile.
        volatile unsigned int uiCtrl;   // 0x0c
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            REQUEST_ACTION_0 = 0,
            REQUEST_ACTION_CREATE = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    public:
        unsigned char pad_10[0x10];
        T             Value;   // 0x20
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;   // 0x0
    };

    template <class TTraits>
    class EntryDB
    {
    public:
        typedef Entry<typename TTraits::U_Type, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

        void Cancel(RHandleType<EntryType, EntryDB<TTraits> >& arHandle);
    };
}

namespace BGSCombinedCellGeometryDB
{
    class Data;

    struct DBTraits
    {
        typedef Data* U_Type;
    };

    typedef BSResource::EntryDB<DBTraits>                                              DB;
    typedef BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, DB>::CArgs>   DataEntry;
    typedef BSResource::RHandleType<DataEntry, DB>                                     Handle;

    // Loads the combined geometry of one cell: waits for its queued tasks, then builds the data.
    class LoadTask
    {
    public:
        virtual ~LoadTask();

    private:
        bool  TryFinish();
        Data* CreateData();

    public:
        // ModelDB::QueuedHandles (0xd0 bytes)
        unsigned char pad_008[0x2c];
        int           eState;           // 0x34
        unsigned char pad_038[0x88];
        int           iUnknownC0;       // 0xc0
        unsigned char pad_0c4[0xc];
        // LoadTask
        unsigned char pad_0d0[0x48];
        Handle        hData;            // 0x118
        unsigned char pad_120[0xc];
        unsigned int  QueuedTasks;      // 0x12c
        unsigned int  CompletedTasks;   // 0x130
        unsigned int  CellID;           // 0x134
    };
}

// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>* pinstanceS
extern BGSCombinedCellGeometryDB::DB* DAT_1458e3f80;

// src: PC_PDB_2019 0x140371740
// Answers whether the task is finished. In state 6 it cancels its entry at once. Otherwise it waits until no
// queued task is outstanding; then it either builds the data for the entry and attaches the combined art to
// the cell if that is loaded, or cancels the entry when the count at 0xc0 is zero.
bool BGSCombinedCellGeometryDB::LoadTask::TryFinish()
{
    bool bResult = false;
    if (eState == 6)
    {
        DAT_1458e3f80->Cancel(hData);
        bResult = true;
    }
    else
    {
        bool bActive = true;
        if (hData.pEntry)
        {
            unsigned int uiState = hData.pEntry->QState();
            if (uiState == BSResource::EntryBase::STATE_NONE || uiState == BSResource::EntryBase::STATE_DROPPED)
                bActive = false;
        }
        if (bActive && DAT_1436e9c00)
        {
            if (QueuedTasks == 0)
            {
                if (iUnknownC0 != 0)
                {
                    if (hData.pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction(hData.pEntry) == BSResource::EntryDBBaseUtil::REQUEST_ACTION_CREATE)
                    {
                        hData.pEntry->Value = CreateData();
                        BSResource::EntryDBBaseUtil::PostDemandEntryAction(hData.pEntry);
                    }

                    TESObjectCELL* pCell = reinterpret_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(CellID));
                    if (pCell && DAT_145aa4288->IsCellLoaded(pCell, true))
                        pCell->AttachCombinedObjectArt();
                }
                else
                {
                    DAT_1458e3f80->Cancel(hData);
                }
                bResult = true;
            }
        }
        else
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140371740

// @f4 0x140371860
namespace f4m_140371860 {
extern "C" void* DAT_142c18040;

struct Cls_140371860 {
    uint8_t unk00[0xffc];
    uint32_t unk_ffc;
};

extern "C" bool FUN_140371860(Cls_140371860* self, const void* item, uint32_t index)
{
    uint32_t ebx = self->unk_ffc;
    ebx &= 0x7FFFFFFFU;
    if (ebx < 0xfeU) {
        uint32_t eax = ebx - index;
        if (eax != 0) {
            uint32_t edx = eax << 4;
            uint64_t r8 = static_cast<uint64_t>(index) << 4;
            uint8_t* base = reinterpret_cast<uint8_t*>(self) + r8;
            reinterpret_cast<int(*)(void*, size_t, const void*, size_t)>(DAT_142c18040)(base + 0x10, static_cast<size_t>(edx), base, static_cast<size_t>(edx));
        }
        uint8_t* dest = reinterpret_cast<uint8_t*>(self) + (static_cast<uint64_t>(index) << 4);
        if (dest != nullptr) {
            *reinterpret_cast<uint64_t*>(dest) = *reinterpret_cast<const uint64_t*>(item);
            *reinterpret_cast<uint64_t*>(dest + 8) = *reinterpret_cast<const uint64_t*>(static_cast<const uint8_t*>(item) + 8);
        }
        self->unk_ffc = (ebx + 1) | 0x80000000U;
        return true;
    }
    return false;
}
}   // namespace f4m_140371860

// @f4 0x140371900
namespace f4m_140371900 {
struct Key {
    uint64_t a;
    uint64_t b;
    Key(const Key& other) : a(other.a), b(other.b) {}
};

void FUN_140370fd0(void* self, uint32_t index, uint32_t count);

struct Node {
    Key keys[170];
    uint64_t values[171];
    uint32_t extra;
    uint32_t count;

    bool Insert(const Key* key, uint64_t value, uint32_t index);
};

bool Node::Insert(const Key* key, uint64_t value, uint32_t index)
{
    uint32_t n = count;
    bool ok = n < 0xaa;
    if (ok) {
        FUN_140370fd0(this, index, n);
        new ((void*)&keys[index]) Key(*key);
        values[index + 1] = value;
        count = n + 1;
    }
    return ok;
}
}   // namespace f4m_140371900

// @f4 0x1403719a0
namespace f4m_1403719a0 {
struct TreeEntry {
  unsigned __int64 first, second;
  TreeEntry(const TreeEntry &entry)
      : first(entry.first), second(entry.second) {}
};
struct InteriorPage {
  enum { capacity = 170 };
  TreeEntry keys[capacity];
  InteriorPage *children[capacity + 1];
  unsigned pageMetadata, count;
};
void FUN_14036bbb0(InteriorPage *, unsigned, InteriorPage *, unsigned,
                   unsigned);
void FUN_14036b960(InteriorPage *, unsigned, unsigned, unsigned);
bool FUN_1403719a0(InteriorPage *left, InteriorPage *full,
                   const TreeEntry &entry, InteriorPage *child, unsigned index,
                   InteriorPage *parent, unsigned parentIndex) {
  unsigned leftSize = left->count;
  unsigned capacity = InteriorPage::capacity;
  bool success = leftSize < capacity;
  if (success) {
    unsigned middle = (leftSize + capacity) / 2;
    unsigned transfer = capacity - middle;
    unsigned pivot = transfer - 1;
    TreeEntry *separator = parent->keys + parentIndex - 1;
    memcpy_s(left->keys + leftSize, sizeof(TreeEntry), separator,
             sizeof(TreeEntry));
    left->children[leftSize + 1] = full->children[0];
    if (pivot < index) {
      FUN_14036bbb0(left, leftSize + 1, full, 0, pivot);
      memcpy_s(separator, sizeof(TreeEntry), full->keys + pivot,
               sizeof(TreeEntry));
      full->children[0] = full->children[pivot + 1];
      size_t dest = index - transfer;
      FUN_14036b960(full, 0, transfer, static_cast<unsigned>(dest));
      new (full->keys + dest) TreeEntry(entry);
      full->children[static_cast<unsigned>(dest) + 1] = child;
      FUN_14036b960(full, static_cast<unsigned>(dest) + 1, index,
                    capacity - index);
      full->count = middle + 1;
      left->count = leftSize + transfer;
    } else if (pivot == index) {
      new (separator) TreeEntry(entry);
      full->children[0] = child;
      FUN_14036bbb0(left, leftSize + 1, full, 0, pivot);
      FUN_14036b960(full, 0, pivot, capacity - pivot);
      full->count = middle + 1;
      left->count = leftSize + transfer;
    } else {
      memcpy_s(separator, sizeof(TreeEntry), full->keys + pivot,
               sizeof(TreeEntry));
      full->children[0] = full->children[pivot + 1];
      unsigned dest = leftSize + 1;
      FUN_14036bbb0(left, dest, full, 0, index);
      dest += index;
      new (left->keys + dest) TreeEntry(entry);
      left->children[dest + 1] = child;
      FUN_14036bbb0(left, dest + 1, full, index, pivot - index);
      FUN_14036b960(full, 0, transfer, middle);
      full->count = middle;
      left->count = leftSize + (transfer + 1);
    }
  }
  return success;
}
}   // namespace f4m_1403719a0

// @f4 0x140371c60
namespace f4m_140371c60 {
extern int (*DAT_142c18048)(void* dst, size_t dstSize, const void* src, size_t count);

namespace BGSCombinedCellGeometryDB
{
class CDXInfoKey
{
public:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;

    CDXInfoKey(const CDXInfoKey& arKey) : HighBits(arKey.HighBits), LowBits(arKey.LowBits) {}
    CDXInfoKey& operator=(const CDXInfoKey& arKey)
    {
        DAT_142c18048(this, sizeof(*this), &arKey, sizeof(arKey));
        return *this;
    }
};
}

namespace BSBTreeFile
{
template <class K, int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        K KeyA[(PageSize - 8 - 8) / (sizeof(K) + 8)];
        unsigned __int64 uiPageIndexA[(PageSize - 8 - 8) / (sizeof(K) + 8) + 1];
    };

    // Page trailer: the entry count is the last dword of the page.
    static unsigned int& Count(InteriorNode* apNode)
    {
        return *(unsigned int*)((char*)apNode + PageSize - sizeof(unsigned int));
    }

    static void MoveRight(InteriorNode* apNode, unsigned int auiFrom, unsigned int auiTo, unsigned int auiCount);
    static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDestPos, InteriorNode* __restrict apSrc, unsigned int auiSourcePos, unsigned int auiCount);
    static void ShiftRight(InteriorNode* apNode, unsigned int auiPos, unsigned int auiEnd);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const K& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos);
};

// src: PC_PDB_2019 0x140371c60
template <>
bool PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey, 4096>::TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos)
{
    typedef BGSCombinedCellGeometryDB::CDXInfoKey Key;
    const unsigned int uiMaxKeys = 170;
    unsigned int uiRightCount = Count(apRight);
    bool bRoom = uiRightCount < uiMaxKeys;
    if (bRoom)
    {
        unsigned int uiMiddle = (uiRightCount + uiMaxKeys) / 2;
        unsigned int uiShift = uiMaxKeys - uiMiddle;
        unsigned int uiKeep = uiMiddle + 1;
        MoveRight(apRight, 0, uiShift, uiRightCount);
        apRight->uiPageIndexA[uiShift] = apRight->uiPageIndexA[0];

        (apRight->KeyA + uiShift)[-1] = apParent->KeyA[auiParentPos];
        if (auiPos < uiKeep)
        {
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep];
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiMiddle];
            ShiftRight(apNode, auiPos, uiMiddle);
            new (apNode->KeyA + auiPos) Key(arKey);
            apNode->uiPageIndexA[auiPos + 1] = auiPageIndex;
        }
        else if (uiKeep == auiPos)
        {
            new (apParent->KeyA + auiParentPos) Key(arKey);
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = auiPageIndex;
        }
        else
        {
            unsigned int uiSlot = auiPos - uiKeep - 1;
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiKeep];
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep + 1];
            MoveToNode(apRight, 0, apNode, uiKeep + 1, uiSlot);
            new (apRight->KeyA + uiSlot) Key(arKey);
            apRight->uiPageIndexA[uiSlot + 1] = auiPageIndex;
            MoveToNode(apRight, uiSlot + 1, apNode, auiPos, uiMaxKeys - auiPos);
        }
        Count(apNode) = uiMiddle + 1;
        Count(apRight) = uiShift + uiRightCount;
    }
    return bRoom;
}
}
}   // namespace f4m_140371c60

// @f4 0x140371ed0
namespace f4m_140371ed0 {
extern "C" void* FUN_14036bd70(void* queue);
extern "C" void FUN_140367800(void* self, void* item);

struct Cls_140371ed0 {
    uint8_t unk00[0xe480];
    void* unk_e480;
};

struct RefCounted_140371ed0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Item_140371ed0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Dst_140371ed0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bool FUN_140371ed0(Cls_140371ed0* self, Dst_140371ed0* dst)
{
    void* rbx;
    void* queue = self->unk_e480;
    if (queue != nullptr) {
        rbx = FUN_14036bd70(reinterpret_cast<uint8_t*>(queue) + 0x6000);
    } else {
        rbx = nullptr;
    }
    bool sil = rbx != nullptr;
    if (sil) {
        Item_140371ed0* item = reinterpret_cast<Item_140371ed0*>(rbx);
        void* v0 = item->unk00;
        long dec = -1;
        dst->unk00 = v0;
        dst->unk08 = item->unk08;
        void* old = (&dst->unk10)[0];
        void* nw = item->unk10;
        if (old != nw) {
            if (nw != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_140371ed0*>(nw)->refCount);
            }
            (&dst->unk10)[0] = nw;
            if (old != nullptr) {
                long val = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted_140371ed0*>(old)->refCount, dec) + dec;
                if (val == 0) {
                    void** vtbl = *reinterpret_cast<void***>(old);
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(old, 1);
                }
            }
        }
        void* rc = item->unk10;
        if (rc != nullptr) {
            long val = _InterlockedDecrement(&reinterpret_cast<RefCounted_140371ed0*>(rc)->refCount);
            if (val == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
            }
        }
        FUN_140367800(reinterpret_cast<uint8_t*>(self->unk_e480) + 0xa200, rbx);
    }
    return sil;
}
}   // namespace f4m_140371ed0

// @f4 0x140371fa0
namespace f4m_140371fa0 {
extern "C" void* FUN_14036be30(void* self);
extern "C" void FUN_14035c290(void* self, void* arg);
extern "C" void FUN_1403678d0(void* self, void* arg);

struct Cls_140371fa0 {
    uint8_t unk00[0x60480];
    void* unk_60480;
};

struct RefCounted_140371fa0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct RefCounted2_140371fa0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_140371fa0(Cls_140371fa0* self, void* arg)
{
    void* rbx;
    void* rcx = self->unk_60480;
    if (rcx != nullptr) {
        rbx = FUN_14036be30(reinterpret_cast<uint8_t*>(rcx) + 0x20000);
    } else {
        rbx = nullptr;
    }
    bool sil = rbx != nullptr;
    if (sil) {
        FUN_14035c290(arg, rbx);
        RefCounted_140371fa0* rc = *reinterpret_cast<RefCounted_140371fa0**>(reinterpret_cast<uint8_t*>(rbx) + 8);
        if (rc != nullptr) {
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if (val == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
            }
        }
        RefCounted2_140371fa0* rc2 = *reinterpret_cast<RefCounted2_140371fa0**>(rbx);
        if (rc2 != nullptr) {
            long old2 = _InterlockedDecrement(&rc2->refCount);
            if (old2 == 0) {
                void** vtbl2 = *reinterpret_cast<void***>(rc2);
                reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc2);
            }
        }
        void* rcx2 = self->unk_60480;
        FUN_1403678d0(reinterpret_cast<uint8_t*>(rcx2) + 0x40200, rbx);
    }
    return sil;
}
}   // namespace f4m_140371fa0
