// src/f4staging/f4blk_140220000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1402261e0
namespace f4m_1402261e0 {
struct VisitContext;
struct BGSKeyword;

struct ReferenceHandle
{
    uint32_t value;
};

struct LinkedReference
{
    BGSKeyword* keyword;
    ReferenceHandle handle;
};

struct LinkedReferenceStorage
{
    uint32_t capacityAndFlags;
    union
    {
        LinkedReference* heap;
        LinkedReference inlineReference;
    };

    const LinkedReference* Data() const
    {
        return capacityAndFlags & 0x80000000u ? &inlineReference : heap;
    }
};

struct ExtraLinkedReferences
{
    const void* vtable;
    void* next;
    uint8_t recordFlags;
    uint8_t listFlags;
    uint8_t type;
    uint32_t extraFlags;
    LinkedReferenceStorage storage;
    uint32_t count;

    const LinkedReference* Begin() const
    {
        if (!count)
            return nullptr;
        return storage.Data();
    }

    const LinkedReference* End() const
    {
        if (!count)
            return nullptr;
        return storage.Data() + count;
    }
};

struct ExtraRecordList
{
    void* head;
    void** tail;
    uint8_t* presence;
};

struct ExtraListLock
{
    uint32_t state;
    uint32_t owner;
};

struct ExtraDataList
{
    const void* vtable;
    ExtraRecordList records;
    ExtraListLock lock;
};

void FUN_141b10930(ExtraListLock* lock);
void FUN_141b10bf0(ExtraListLock* lock);
ExtraLinkedReferences* FUN_140080680(ExtraRecordList* list, uint8_t type);
int FUN_14021d8b0(const VisitContext* context, const ReferenceHandle* handle);

struct ReadLockScope
{
    ExtraListLock* lock;

    void Enter(ExtraListLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

void FUN_1402261e0(ExtraDataList* extraList, const VisitContext* context, BGSKeyword* keyword)
{
    ReadLockScope scope;
    scope.Enter(&extraList->lock);
    const ExtraLinkedReferences* linked = FUN_140080680(&extraList->records, 0x51);
    scope.Leave();

    if (linked)
    {
        const LinkedReference* entry = linked->Begin();
        const LinkedReference* end = linked->End();
        for (; entry != end; ++entry)
        {
            if (entry->keyword == keyword)
            {
                ReferenceHandle handle = entry->handle;
                if (FUN_14021d8b0(context, &handle) != 1)
                    break;
            }
        }
    }
}
}   // namespace f4m_1402261e0

// @f4 0x140226970
namespace f4m_140226970 {
struct BSReadWriteLock_140226970
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140226970
{
    explicit BSAutoWriteLock_140226970(BSReadWriteLock_140226970* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140226970() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140226970* lock;
};

struct Entry_140226970
{
    void* key;
    uint32_t value;
    uint32_t pad;
};

struct Found_140226970
{
    char pad00[0x18];
    uint32_t flags;                 // 0x18
    uint32_t pad1c;
    Entry_140226970* dataSlot;      // 0x20 (inline storage start, or the data pointer)
    char pad28[0x30 - 0x28];
    uint32_t count;                 // 0x30

    Entry_140226970* Data() { return (flags & 0x80000000) ? (Entry_140226970*)&dataSlot : dataSlot; }
    Entry_140226970* begin() { return count == 0 ? 0 : Data(); }
    Entry_140226970* end() { return count == 0 ? 0 : Data() + count; }
};

Found_140226970* FUN_140080680(void* chain, uint8_t type) throw();
int FUN_140204c10(void* visitor, void* key, uint32_t* value) throw();

class Holder_140226970
{
public:
    char pad00[8];
    char chain[0x18];                        // 0x08
    BSReadWriteLock_140226970 lock;          // 0x20

    void FUN_140226970(void* visitor);
};

void Holder_140226970::FUN_140226970(void* visitor)
{
    Found_140226970* found;
    {
        BSAutoWriteLock_140226970 guard(&lock);
        found = FUN_140080680(chain, 0x51);
    }
    if (found)
    {
        Entry_140226970* it = found->begin();
        Entry_140226970* last = found->end();
        for (; it != last; ++it)
        {
            uint32_t value = it->value;
            if (FUN_140204c10(visitor, it->key, &value) != 1)
                break;
        }
    }
}
}   // namespace f4m_140226970

// @f4 0x140226a40
namespace f4m_140226a40 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* DAT_145aa4288;
extern "C" int FUN_140223970(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* FUN_1400f5350(const TES_14053fd70* apTES);
extern "C" int FUN_140227b40(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int FUN_140226a40(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)DAT_145aa4288 + 0x58);
    if (pInterior) {
        iResult = FUN_140227b40(pInterior, arFunc);
    } else {
        iResult = FUN_140223970(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = FUN_1400f5350(self);
            if (pSky && pSky->cCellState == 8)
                iResult = FUN_140227b40(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_140226a40

// @f4 0x140226ad0
namespace f4m_140226ad0 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* DAT_145aa4288;
extern "C" int FUN_140223a20(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* FUN_1400f5350(const TES_14053fd70* apTES);
extern "C" int FUN_140227d40(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int FUN_140226ad0(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)DAT_145aa4288 + 0x58);
    if (pInterior) {
        iResult = FUN_140227d40(pInterior, arFunc);
    } else {
        iResult = FUN_140223a20(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = FUN_1400f5350(self);
            if (pSky && pSky->cCellState == 8)
                iResult = FUN_140227d40(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_140226ad0

// @f4 0x140226b60
namespace f4m_140226b60 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}
using BSContainer::ForEachResult;

class TESWorldSpace;
class BGSLocalizedString {
    const char* pData;
};

class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

template <class T>
struct BSTSmartPointer { T* pPtr; };
template <class T>
struct NiPointer { T* m_pObject; };
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

template <class T> struct BSTScatterTableTraits {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class T> struct BSTHashMapTraits {};
template <class T> struct BSTScatterTableEntry;

template <class T>
struct BSTScatterTableKernel : BSTScatterTableTraits<T>, BSTScatterTableDefaultHashPolicy<T> {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<T>* pTerminator;
};

template <class T>
struct BSTScatterTableBase : BSTScatterTableKernel<T> {
    BSTScatterTableHeapAllocator<T> allocator;
    BSTScatterTableEntry<T>* pTable;
};

template <class T>
struct BSTSet : BSTHashMapTraits<T>, BSTScatterTableBase<T> {};

class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;
class TESObjectREFR;
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESWorldSpace* GetWorldSpace() const
    {
        return (sCellFlags & 1) ? 0 : pWorldSpace;
    }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> > WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    TESObjectCELL* GetSkyCell() const;
    template <class Func>
    ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
};
extern TES* DAT_145aa4288;

// Capture names are inferred from the world-space comparison and reference traversal.
struct lambda_3f2169ccefc70eb09a2669d4a0b9edc6;
ForEachResult FUN_140227ca0(TESObjectCELL*, const lambda_3f2169ccefc70eb09a2669d4a0b9edc6&);
struct lambda_1b331e4343800d0e4e1fa335c350a4a7 {
    TESObjectCELL* const& rpCell;
    const lambda_3f2169ccefc70eb09a2669d4a0b9edc6& rVisitReferences;

    ForEachResult operator()(TESObjectCELL* pCell) const
    {
        if (pCell->GetWorldSpace() == rpCell->GetWorldSpace())
            FUN_140227ca0(pCell, rVisitReferences);
        return BSContainer::Continue;
    }
};

ForEachResult FUN_140223ad0(GridCellArray*, const lambda_1b331e4343800d0e4e1fa335c350a4a7&, TESObjectCELL*);

// Out-of-line copy of lambda_1b331e4343800d0e4e1fa335c350a4a7::operator().
ForEachResult FUN_140212f10(const lambda_1b331e4343800d0e4e1fa335c350a4a7&, TESObjectCELL*);

// src: PC_PDB_2019 0x140226b60
template <>
ForEachResult TES::ForEachLoadedCell<lambda_1b331e4343800d0e4e1fa335c350a4a7>(const lambda_1b331e4343800d0e4e1fa335c350a4a7& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* pCell = DAT_145aa4288->pInteriorCell;
    if (pCell) {
        result = arFunc(pCell);
    } else {
        result = FUN_140223ad0(pGridCellA, arFunc, apStartCell);
        if (result == BSContainer::Continue) {
            TESObjectCELL* pSkyCell = GetSkyCell();
            if (pSkyCell && pSkyCell->cCellState == 8)
                result = FUN_140212f10(arFunc, pSkyCell);
        }
    }
    return result;
}
}   // namespace f4m_140226b60

// @f4 0x140226c20
namespace f4m_140226c20 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class LambdaD67039b4 { public: void* pArg; };
typedef LambdaD67039b4 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_140223c40(LoadedRefFunc const& arFunc);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    void FUN_140227be0(void* apArg);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell, LoadedRefFunc const& arFunc)
{
    apCell->FUN_140227be0(arFunc.pArg);
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140226c20
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = DAT_145aa4288->pInteriorCell) {
        result = VisitCell(interior, arFunc);
    } else {
        ForEachResult r = pGridCellA->FUN_140223c40(arFunc);
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                VisitCell(sky, arFunc);
                result = r;
            }
        }
    }
    return result;
}
}   // namespace f4m_140226c20

// @f4 0x140226cb0
namespace f4m_140226cb0 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class Lambda0d86108d;
typedef Lambda0d86108d LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_140223970(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult FUN_140227b40(const Lambda0d86108d& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x140226cb0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->FUN_140223970(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->FUN_140227b40(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_140227b40(arFunc);
done:
    return result;
}
}   // namespace f4m_140226cb0

// @f4 0x140226d40
namespace f4m_140226d40 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_3f2169ccefc70eb09a2669d4a0b9edc6 {};
class lambda_e6d372fb0353050c23c27b164e4f5965 : public lambda_3f2169ccefc70eb09a2669d4a0b9edc6 {};
typedef lambda_e6d372fb0353050c23c27b164e4f5965 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_140223a20(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult FUN_140227d40(const lambda_3f2169ccefc70eb09a2669d4a0b9edc6& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x140226d40
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->FUN_140223a20(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->FUN_140227d40(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_140227d40(arFunc);
done:
    return result;
}
}   // namespace f4m_140226d40

// @f4 0x140226dd0
namespace f4m_140226dd0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140226df0(void* owner, void* value);

void FUN_140226dd0(void* owner, void* value)
{
    void* saved = value;
    FUN_140226df0(owner, &saved);
}
}   // namespace f4m_140226dd0

// @f4 0x140226df0
namespace f4m_140226df0 {
extern "C" void* FUN_14003ca20(uint32_t value);
extern "C" void* FUN_1402e8480(void* object);
extern "C" void FUN_14021d200(void* target, void* object);

struct SubBlock {
    void* base;
    uint32_t offset;
};

struct OwnerBlock {
    uint64_t reserved0;
    uint64_t reserved8;
    uint64_t reserved10;
    SubBlock* sub;
};

// Walks a packed table of records, resolves each id and notifies a listener.
void FUN_140226df0(OwnerBlock* owner, void** out)
{
    SubBlock* sub = owner->sub;
    if (!sub)
        return;

    void* base = sub->base;
    uint32_t index = 0;
    uint32_t sum;
    uint32_t passes;
    uint32_t count;
    uint8_t* items;

    if (!base)
        goto empty;
    uint8_t* cursor = (uint8_t*)base + sub->offset;
    if (!cursor)
        goto empty;

    sum = index;
    passes = index;
parse_loop:
    {
        uint8_t tag = cursor[3];
        if (tag == 0)
            goto parse_zero;
        if (tag == 0xff)
            goto empty;
        uint32_t word = *(uint32_t*)cursor;
        ++passes;
        cursor += 4;
        sum += word & 0xffffff;
        if (passes < 1)
            goto parse_loop;
    }

empty:
    items = (uint8_t*)index;
    count = index;

loop_check:
    {
        uint8_t* entry = items;
        for (; index < count; ++index, entry += 8) {
            uint32_t value = *(uint32_t*)entry;
            void* resolved = FUN_14003ca20(value);
            if (!resolved)
                goto next_item;
            void** node = (void**)*out;
            if (entry[6] != 0)
                goto next_item;
            if (*(uint8_t*)node[0] != 0) {
                uint8_t bit = (uint8_t)(*(uint32_t*)((uint8_t*)resolved + 0x10) >> 7);
                if ((bit & 1) != 0)
                    goto next_item;
            }
            void* sink = node[1];
            void* next = FUN_1402e8480(resolved);
            if (!next)
                goto next_item;
            uint8_t bit2 = (uint8_t)(*(uint32_t*)((uint8_t*)next + 0x10) >> 5);
            if ((bit2 & 1) != 0)
                goto next_item;
            FUN_14021d200(*(void**)sink, next);
        next_item:
            ;
        }
    }
    return;

parse_zero:
    {
        uint32_t packed = *(uint32_t*)cursor;
        uint32_t shifted = packed >> 3;
        items = (uint8_t*)((uintptr_t)sum + (uintptr_t)base);
        count = shifted & 0x1fffff;
        goto loop_check;
    }
}
}   // namespace f4m_140226df0

// @f4 0x140226f00
namespace f4m_140226f00 {
// addr: 0x140226f00
// src: reasoned from PC_PDB_2019 0x140226f00
// BGSTypedFormValuePair::ForEachPair with a forwarding closure

class TESForm;

template <class T1, class T2>
struct BSTTuple;

template <class T>
class BSScrapArray;

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t>>& items, T* form, uint32_t count);
}

struct Form_140226f00
{
    uint8_t unk_00[0x1a];
    uint8_t formType;
};

struct Pair_140226f00
{
    TESForm* form;
    uint32_t value;
};

struct Pairs_140226f00
{
    Pair_140226f00* data;
    uint32_t capacity;
    uint32_t pad_0c;
    uint32_t size;
};

struct Captures_140226f00
{
    BSScrapArray<BSTTuple<TESForm*, uint32_t>>* items;
    uint32_t* count;
};

struct Func_140226f00
{
    Captures_140226f00* captures;
};

void FUN_140226f00(Func_140226f00& arFunc, const Pairs_140226f00* apPairs)
{
    if (apPairs)
    {
        Pair_140226f00* it = apPairs->size == 0 ? 0 : apPairs->data;
        Pair_140226f00* last = apPairs->size == 0 ? 0 : apPairs->data + apPairs->size;
        for (; it != last; ++it)
        {
            TESForm* form = it->form;
            uint32_t value = it->value;
            if (reinterpret_cast<Form_140226f00*>(form)->formType == 8)
            {
                uint32_t count = *arFunc.captures->count;
                Workshop::AggregateItemAndCount(*arFunc.captures->items, form, count > value ? count : value);
            }
        }
    }
}
}   // namespace f4m_140226f00

// @f4 0x140226fc0
namespace f4m_140226fc0 {
// Offers each pair of the given list to this object in order, until one is refused.


class Object;

struct Pair
{
    Object* object;
    uint32_t value;
};

// A BSTArray of pairs; a private stand-in until include/ has the BSTArray template.
struct PairArray
{
    bool empty() const { return items.size == 0; }
    Pair* begin() const { return empty() ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return empty() ? 0 : static_cast<Pair*>(allocator.data) + items.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

class Receiver
{
public:
    uint32_t FUN_140213ee0(Object* object, uint32_t value);  // takes one pair; 0 refuses it
    void FUN_140226fc0(const PairArray* pairs);
};

void Receiver::FUN_140226fc0(const PairArray* pairs)
{
    if (pairs)
    {
        for (const Pair& pair : *pairs)
        {
            if (!FUN_140213ee0(pair.object, pair.value))
                break;
        }
    }
}
}   // namespace f4m_140226fc0
