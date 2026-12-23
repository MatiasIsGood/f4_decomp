// src/f4staging/f4blk_140810000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"

// @f4 0x14081e330
namespace f4m_14081e330 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14081e330Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown14081e330Functor& functor, uint32_t count, uint32_t itemSize);

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT(const BSStaticStringT& other);
    ~BSStaticStringT()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const
    {
        uint32_t length;
        if (sLen == 0xffff) {
            length = static_cast<uint32_t>(strlen(pString));
        } else {
            length = sLen;
        }
        return length;
    }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// BSStringT<char,260,FixedLengthMemoryManagementPol>::Set.  src: f4decomp_symbols.json
bool FUN_14003b0a0(BSStaticStringT<260>* string, const char* apString, size_t auiLength);

template <>
inline BSStaticStringT<260>::BSStaticStringT(const BSStaticStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
{
    FUN_14003b0a0(this, other.c_str(), 0);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { FUN_141b10d00(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14081e330Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(T));
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class IAnimationGraphManagerLoadingTask;

// Holds an animation graph manager.  src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
    friend class IAnimationGraphManagerLoadingTask;

public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> >& arFiles);
};

// A queued I/O task.  src: PC_PDB_2019 (IOTask layout)
class Unknown14081e330IOTask {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual IAnimationGraphManagerHolder* UnkB0();
    virtual void UnkB8();

    uint64_t iKey;
    Unknown14081e330IOTask* pLeft;
    Unknown14081e330IOTask* pRight;
    Unknown14081e330IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    int32_t eState;
    bool bPausable;
};

// A queued file.  src: PC_PDB_2019 (QueuedFile layout)
class Unknown14081e330QueuedFile : public Unknown14081e330IOTask {
public:
    int32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
};

// src: PC_PDB_2019 (BSResource::IEntryDB::PostFlushNotify layout)
class Unknown14081e330PostFlushNotify {
public:
    virtual ~Unknown14081e330PostFlushNotify();

    uint32_t State;
    Unknown14081e330PostFlushNotify* pNext;
};

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase layout)
class Unknown14081e330CollectionBase : public Unknown14081e330QueuedFile, public Unknown14081e330PostFlushNotify {
public:
    uint32_t uiBusyCount;
    int32_t ePreviousPriority;
    bool bWarnOnError;
};

// One queued handle.
struct Unknown14081e330HandleEntry {
    void* pEntry;
    void* pHandle;
    uint64_t uiData;
};

// A BSTSmallArray<HandleEntry, 2>.
struct Unknown14081e330HandleArray {
    uint32_t capacityAndFlag;
    union {
        Unknown14081e330HandleEntry* heap;
        Unknown14081e330HandleEntry local[2];
    };
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BShkbHkxDB::QueuedHandles layout)
class Unknown14081e330QueuedHandles : public Unknown14081e330CollectionBase {
public:
    Unknown14081e330HandleArray HandlesA;
    uint32_t BusyList;
    void* pArg;
    void* pCallback;
};

// Loads the behaviour projects of an animation graph manager holder.  src: PC_PDB_2019 IAnimationGraphManagerLoadingTask
class IAnimationGraphManagerLoadingTask : public Unknown14081e330QueuedHandles {
public:
    virtual bool Process();

    BSStaticStringT<260> ProjectFilenameA[2];
    uint32_t uiState;
};

// src: PC_PDB_2019 0x14081e330
bool IAnimationGraphManagerLoadingTask::Process()
{
    if (uiState == 1 && _InterlockedCompareExchange(reinterpret_cast<long*>(&uiState), 2, 1) == 1) {
        IAnimationGraphManagerHolder* holder = UnkB0();
        BSScrapArray<BSStaticStringT<260> > projectA;
        projectA.InitialReserve(2);
        for (uint32_t i = 0; i < 2; ++i) {
            if (ProjectFilenameA[i].GetLength()) {
                Unknown14081e330Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &projectA.allocator;
                uint32_t index = projectA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), projectA.allocator.capacity, sizeof(BSStaticStringT<260>));
                functor.vtable = DAT_142c496c8;
                if (index != 0xffffffff) {
                    new (static_cast<BSStaticStringT<260>*>(projectA.allocator.data) + index) BSStaticStringT<260>(ProjectFilenameA[i]);
                }
            }
        }
        holder->CreateAnimationGraphManager(projectA);
        UnkB8();
        uiState = 3;
    }
    return false;
}
}   // namespace f4m_14081e330

// @f4 0x14081e550
namespace f4m_14081e550 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14081e550Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown14081e550Functor& functor, uint32_t count, uint32_t itemSize);

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT(const BSStaticStringT& other);
    ~BSStaticStringT()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const
    {
        uint32_t length;
        if (sLen == 0xffff) {
            length = static_cast<uint32_t>(strlen(pString));
        } else {
            length = sLen;
        }
        return length;
    }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// BSStringT<char,260,FixedLengthMemoryManagementPol>::Set.  src: f4decomp_symbols.json
bool FUN_14003b0a0(BSStaticStringT<260>* string, const char* apString, size_t auiLength);

template <>
inline BSStaticStringT<260>::BSStaticStringT(const BSStaticStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
{
    FUN_14003b0a0(this, other.c_str(), 0);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { FUN_141b10d00(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14081e550Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(T));
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class IAnimationGraphManagerLoadingTask;

// Holds an animation graph manager.  src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
    friend class IAnimationGraphManagerLoadingTask;

public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> >& arFiles);
};

// A queued I/O task.  src: PC_PDB_2019 (IOTask layout)
class Unknown14081e550IOTask {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual IAnimationGraphManagerHolder* UnkB0();
    virtual void UnkB8();

    uint64_t iKey;
    Unknown14081e550IOTask* pLeft;
    Unknown14081e550IOTask* pRight;
    Unknown14081e550IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    int32_t eState;
    bool bPausable;
};

// A queued file.  src: PC_PDB_2019 (QueuedFile layout)
class Unknown14081e550QueuedFile : public Unknown14081e550IOTask {
public:
    int32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
};

// src: PC_PDB_2019 (BSResource::IEntryDB::PostFlushNotify layout)
class Unknown14081e550PostFlushNotify {
public:
    virtual ~Unknown14081e550PostFlushNotify();

    uint32_t State;
    Unknown14081e550PostFlushNotify* pNext;
};

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase layout)
class Unknown14081e550CollectionBase : public Unknown14081e550QueuedFile, public Unknown14081e550PostFlushNotify {
public:
    uint32_t uiBusyCount;
    int32_t ePreviousPriority;
    bool bWarnOnError;
};

// One queued handle.
struct Unknown14081e550HandleEntry {
    void* pEntry;
    void* pHandle;
    uint64_t uiData;
};

// A BSTSmallArray<HandleEntry, 2>.
struct Unknown14081e550HandleArray {
    uint32_t capacityAndFlag;
    union {
        Unknown14081e550HandleEntry* heap;
        Unknown14081e550HandleEntry local[2];
    };
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BShkbHkxDB::QueuedHandles layout)
class Unknown14081e550QueuedHandles : public Unknown14081e550CollectionBase {
public:
    Unknown14081e550HandleArray HandlesA;
    uint32_t BusyList;
    void* pArg;
    void* pCallback;
};

// Loads the behaviour projects of an animation graph manager holder.  src: PC_PDB_2019 IAnimationGraphManagerLoadingTask
class IAnimationGraphManagerLoadingTask : public Unknown14081e550QueuedHandles {
public:
    bool AttemptForceProcess();

    BSStaticStringT<260> ProjectFilenameA[2];
    uint32_t uiState;
};

// src: PC_PDB_2019 0x14081e550
bool IAnimationGraphManagerLoadingTask::AttemptForceProcess()
{
    bool result = false;
    if (uiState == 0 && _InterlockedCompareExchange(reinterpret_cast<long*>(&uiState), 2, 0) == 0) {
        IAnimationGraphManagerHolder* holder = UnkB0();
        BSScrapArray<BSStaticStringT<260> > projectA;
        projectA.InitialReserve(2);
        for (uint32_t i = 0; i < 2; ++i) {
            if (ProjectFilenameA[i].GetLength()) {
                Unknown14081e550Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &projectA.allocator;
                uint32_t index = projectA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), projectA.allocator.capacity, sizeof(BSStaticStringT<260>));
                functor.vtable = DAT_142c496c8;
                if (index != 0xffffffff) {
                    new (static_cast<BSStaticStringT<260>*>(projectA.allocator.data) + index) BSStaticStringT<260>(ProjectFilenameA[i]);
                }
            }
        }
        holder->CreateAnimationGraphManager(projectA);
        UnkB8();
        uiState = 3;
        result = true;
    }
    return result;
}
}   // namespace f4m_14081e550

// @f4 0x14081ea20
namespace f4m_14081ea20 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

namespace BShkbHkxDB {
    class QueuedHandles;
}

namespace AnimationSystemUtils {
    bool QueueAnimationsForProject(const char* projectName, BShkbHkxDB::QueuedHandles& handles, BSFixedString& outStr);
}

struct ProjectSlot {
    const char* name;
    uint16_t length;
    uint8_t pad0A[0x10E];

    uint32_t GetLength() const {
        if (length == 0xFFFF) {
            return static_cast<uint32_t>(std::strlen(name));
        }
        return length;
    }
};

namespace BShkbHkxDB {
    class QueuedHandles {
    public:
        uint8_t pad00[0x1E8];
        ProjectSlot slots[2];
    };
}

void FUN_14081ea20(BShkbHkxDB::QueuedHandles* self) {
    bool done = false;
    for (uint32_t i = 0; i < 2 && !done; ++i) {
        if (self->slots[i].GetLength() != 0) {
            BSFixedString str;
            const char* name = self->slots[i].name;
            AnimationSystemUtils::QueueAnimationsForProject(name ? name : "", *self, str);
        } else {
            done = true;
        }
    }
}
}   // namespace f4m_14081ea20

// @f4 0x14081ece0
namespace f4m_14081ece0 {
struct GraphObject;

// Per-call functor: the value to set and an accumulated result flag.
struct SetValueFunctor {
    uint64_t field_00;
    int value;
    bool changed;
};

// Small array of object pointers with inline storage for one element.
struct SmallPtrArray {
    uint32_t capacityFlags;
    uint32_t pad;
    GraphObject** heapData;
    uint32_t size;

    GraphObject** begin() {
        if (capacityFlags & 0x80000000) {
            return reinterpret_cast<GraphObject**>(&heapData);
        }
        return heapData;
    }
};

struct GraphManager {
    char pad0[0x40];
    SmallPtrArray graphs;
    char pad1[0xc8 - 0x40 - sizeof(SmallPtrArray)];
    BSSpinLock lock;
};

extern __declspec(thread) int DAT_146a8c9c0;
bool FUN_141626a20(GraphObject* graph, SetValueFunctor* functor, int value);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ContextScope {
    ContextScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
    int saved;
};

void FUN_14081ece0(GraphManager* manager, SetValueFunctor* functor) {
    ContextScope scope;
    LockGuard guard(&manager->lock);
    for (uint32_t i = 0; i < manager->graphs.size; ++i) {
        GraphObject* graph = manager->graphs.begin()[i];
        if (graph) {
            bool result = FUN_141626a20(graph, functor, functor->value);
            functor->changed = result || functor->changed;
        }
    }
}
}   // namespace f4m_14081ece0

// @f4 0x14081edf0
namespace f4m_14081edf0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~MemTagGuard() { DAT_146a8c9c0 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct SmallArr_81edf0 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        void** ptr;
        void* inlineBuf[1];
    };
    uint32_t size;

    void** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Functor_81edf0 {
    void* name;
    float val;
    bool anySet;
};

struct Obj_14081edf0 {
    uint8_t unk00[0x40];
    SmallArr_81edf0 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;

    void TargetFunc(Functor_81edf0* fn);
};

extern "C" bool FUN_141626a10(void* graph, void* name, float val);

void Obj_14081edf0::TargetFunc(Functor_81edf0* fn) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    for (uint32_t i = 0; i < arr40.size; ++i) {
        void* graph = arr40.Data()[i];
        if (graph) {
            bool ok = FUN_141626a10(graph, fn, fn->val);
            fn->anySet = ok || fn->anySet;
        }
    }
}
}   // namespace f4m_14081edf0
