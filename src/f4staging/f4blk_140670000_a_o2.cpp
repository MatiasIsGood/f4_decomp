// src/f4staging/f4blk_140670000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14067a350
namespace f4m_14067a350 {
struct InterlockedWord4At0 {
    volatile long value;
};
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_14067a350(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value61;
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value141 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value141)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value141;
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value311;
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value391 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At30*>(value391)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value391;
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value561;
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value641;
    const uint8_t value721 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = static_cast<uint8_t>(static_cast<uint32_t>(value721));
    const uint8_t value791 = *reinterpret_cast<const uint8_t*>(arg2 + 0x29);
    *reinterpret_cast<uint8_t*>(arg1 + 0x29) = static_cast<uint8_t>(static_cast<uint32_t>(value791));
    const uint8_t value861 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2a);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2a) = static_cast<uint8_t>(static_cast<uint32_t>(value861));
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value931;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value1011 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value1011)->value);
    }
    return arg1;
}
}   // namespace f4m_14067a350

// @f4 0x14067a3d0
namespace f4m_14067a3d0 {
// src: PC_PDB_2019 0x14067a3d0
extern "C" void FUN_14067d160(void* self);
extern "C" void FUN_141b0f450(void* buffer, void* fence);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool free);
extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;
struct FaceGenData { volatile long refcount; };
struct ObjA {
    uint8_t pad[0x28];
    volatile long refcount;   // +0x30
    virtual void Destroy(uint32_t forced) {}
};
struct ObjB { void* vtable; volatile long refcount; };
struct Race { uint8_t pad[8]; ObjB* b; ObjA* a; uint8_t pad2[0x18]; FaceGenData* face; };
void FUN_14067a3d0(Race* self)
{
    FaceGenData* f = self->face;
    if (f) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&f->refcount);
        if (left == 0) {
            FUN_14067d160(f);
            if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, f, false);
        }
    }
    ObjA* a = self->a;
    if (a) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&a->refcount);
        if (left == 0) a->Destroy(1);
    }
    ObjB* b = self->b;
    if (b) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&b->refcount);
        if (left == 0) {
            void** vt = *(void***)b;
            ((void(__cdecl*)(ObjB*))vt[1])(b);
        }
    }
}
}   // namespace f4m_14067a3d0

// @f4 0x14067a470
namespace f4m_14067a470 {
struct CopyRefA {
    virtual ~CopyRefA() {}
    virtual void DeleteThis() {}
    uint32_t refCount; // +8
};

struct CopyRefB {
    virtual ~CopyRefB() {}
    uint8_t pad[0x28];
    uint32_t refCount; // +0x30
};

struct CopyPart {
    uint8_t data[8];
};

struct CopyRecord {
    uint64_t key;     // +0
    CopyRefA* refA;   // +8
    CopyRefB* refB;   // +0x10
    uint64_t value18; // +0x18
    uint64_t value20; // +0x20
    uint8_t flag28;
    uint8_t flag29;
    uint8_t flag2a;
    uint8_t pad2b[5];
    CopyPart part;    // +0x30
};

extern void FUN_14067d260(CopyPart* dst, const CopyPart* src);

CopyRecord* FUN_14067a470(CopyRecord* self, const CopyRecord* src)
{
    self->key = src->key;
    CopyRefA* oldA = self->refA;
    CopyRefA* newA = src->refA;
    if (oldA != newA) {
        if (newA) _InterlockedIncrement((long*)&newA->refCount);
        self->refA = newA;
        if (oldA) {
            uint32_t remaining = _InterlockedDecrement((long*)&oldA->refCount);
            if (remaining == 0) oldA->DeleteThis();
        }
    }
    CopyRefB* oldB = self->refB;
    CopyRefB* newB = src->refB;
    if (oldB != newB) {
        if (newB) _InterlockedIncrement((long*)&newB->refCount);
        self->refB = newB;
        if (oldB) {
            uint32_t remaining = _InterlockedDecrement((long*)&oldB->refCount);
            if (remaining == 0) delete oldB;
        }
    }
    self->value18 = src->value18;
    self->value20 = src->value20;
    self->flag28 = src->flag28;
    self->flag29 = src->flag29;
    self->flag2a = src->flag2a;
    FUN_14067d260(&self->part, &src->part);
    return self;
}
}   // namespace f4m_14067a470

// @f4 0x14067a530
namespace f4m_14067a530 {
// Forwards a pending-entry record to FUN_14067a840: three register-held
// references pass through, while six trailing values are laid down as stack
// arguments (flag, value, three zeroed fields and an entry reference).
void FUN_14067a840(void* manager, void* key, void* ref, bool flag,
                   unsigned char inFlag, void* inValue, void* unusedA,
                   void* unusedB, void* unusedC, void* inTracker);

void FUN_14067a530(void* manager, void* key, void* ref, bool flag,
                   unsigned char inFlag, void* inValue, void* inTracker)
{
    FUN_14067a840(manager, key, ref, flag, inFlag, inValue, 0, 0, 0, inTracker);
}
}   // namespace f4m_14067a530

// @f4 0x14067a580
namespace f4m_14067a580 {
void FUN_14067a840(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_14067a580(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4, unsigned __int64 auiArg5)
{
	FUN_14067a840(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4), 0, 0, 0, 0, auiArg5);
}
}   // namespace f4m_14067a580

// @f4 0x14067a5d0
namespace f4m_14067a5d0 {
void* FUN_14067a840(void* target, void* arg1, void* arg2, void* arg3, bool flag, void* extra, void* arg5, void* arg6,
                    void* arg7, void* arg8);

// Forwards every argument, with a null sixth argument inserted.
void* FUN_14067a5d0(void* target, void* arg1, void* arg2, void* arg3, bool flag, void* arg5, void* arg6, void* arg7,
                    void* arg8)
{
    return FUN_14067a840(target, arg1, arg2, arg3, flag, 0, arg5, arg6, arg7, arg8);
}
}   // namespace f4m_14067a5d0

// @f4 0x14067a630
namespace f4m_14067a630 {
class NiAVObject;
namespace BGSCharacterTint {
struct Entry {
    virtual ~Entry() throw();
    void Delete() throw() { delete this; }
};
}
namespace BSFaceGenUtils {
class FaceGenData;
}

extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *) throw();

struct EntryIterator {
    BGSCharacterTint::Entry **ptr;
    explicit EntryIterator(BGSCharacterTint::Entry **p) : ptr(p) {}
    BGSCharacterTint::Entry *operator*() const { return *ptr; }
    EntryIterator &operator++() { ++ptr; return *this; }
    bool operator!=(BGSCharacterTint::Entry **end) const { return ptr != end; }
};

struct TintArray : BSTArrayHeapAllocator, BSTArrayBase {
    TintArray() {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
        size = 0;
    }
    ~TintArray() throw() {
        if (data) {
            Free();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
    void Free() throw() { Deallocate(); }
    void Clear() throw() {
        BGSCharacterTint::Entry **entries = (BGSCharacterTint::Entry **)data;
        uint32_t count = size;
        BGSCharacterTint::Entry **first = count == 0 ? 0 : entries;
        BGSCharacterTint::Entry **last = count == 0 ? 0 : entries + count;
        for (EntryIterator it(first); it != last; ++it)
            if (*it)
                (*it)->Delete();
        if (data) {
            Free();
            size = 0;
        }
    }
};

class TESNPC {
    char formState[0x300];
public:
    TintArray *pTintingEntries;
};
class Actor {
    char actorState[0xd00];
public:
    TintArray *pTintingEntries;
};

extern TESNPC *FUN_140da4320(const Actor *self) throw();
extern void FUN_1402a4740(TintArray *self, TintArray *arEntries) throw();
extern void *FUN_1405bde40(const TESNPC *self) throw();
extern void FUN_1402a48e0(TintArray *self, void *apGroups) throw();
extern bool FUN_1406899a0(TESNPC &arNPC, const TintArray &arData, BSFaceGenUtils::FaceGenData *apFaceGenData, bool abForceMaxLayers) throw();

extern Actor *DAT_145aa4388;
extern __declspec(thread) bool DAT_146a8c8b8;

struct NiRefObject {
    void *vtable;
    long refCount;
};
struct GeomPointer {
    NiAVObject *object;
    GeomPointer(NiAVObject *geom) : object(geom) {
        if (object)
            _InterlockedIncrement(&((NiRefObject *)object)->refCount);
    }
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC *pNPC;
        GeomPointer spGeom;
        void *spPendingHeadData, *pOnFinish, *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        BSFaceGenUtils::FaceGenData *spFaceGenData;
        PendingCustomizationData(TESNPC *npc, NiAVObject *geom, bool updateBodyTint, bool initialize, bool blocking)
            : pNPC(npc), spGeom(geom), spPendingHeadData(0), pOnFinish(0), pOnFinishData(0),
              bUpdateBodyTint(updateBodyTint), bInitialize(initialize), bBlocking(blocking), spFaceGenData(0) {}
        ~PendingCustomizationData() throw();
    };
    void UpdateCustomizationTexturesForNPC(TESNPC *apNPC, NiAVObject *ap3D, bool abUpdateBodyTint, bool abInitialize);
private:
    void OnFinishUpdateCustomization(const PendingCustomizationData &arData) throw();
    char managerState[0x3238];
    BSFaceGenUtils::FaceGenData *ownCustomizationData;
};


// src: PC_PDB_2019 0x14067a630
void BSFaceGenManager::UpdateCustomizationTexturesForNPC(TESNPC *apNPC, NiAVObject *ap3D, bool abUpdateBodyTint, bool abInitialize) {
    if (!apNPC || !ap3D)
        return;
    TintArray tintingArray;
    TintArray *source = apNPC == FUN_140da4320(DAT_145aa4388) ? DAT_145aa4388->pTintingEntries : apNPC->pTintingEntries;
    if (source)
        FUN_1402a4740(&tintingArray, source);
    FUN_1402a48e0(&tintingArray, FUN_1405bde40(apNPC));
    FUN_1406899a0(*apNPC, tintingArray, (BSFaceGenUtils::FaceGenData *)&ownCustomizationData, false);
    OnFinishUpdateCustomization(PendingCustomizationData(apNPC, ap3D, abUpdateBodyTint, abInitialize, DAT_146a8c8b8));
    tintingArray.Clear();
}
}   // namespace f4m_14067a630

// @f4 0x14067a7e0
namespace f4m_14067a7e0 {
class TESNPC;
class NiAVObject;
class BSFaceGenPendingHeadData;
namespace BSFaceGenUtils { class FaceGenData; }
template <class T> class NiPointer {
public:
    T* ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { T* ptr; };

namespace BSTLocklessQueue {
struct Cursor { __declspec(align(128)) volatile uint32_t position; };

template <class T, unsigned Capacity, unsigned Policy> class PtrMultiProdCons {
    T* slots[Capacity];
    Cursor readClaim, readCommit, writeCommit, writeClaim;
public:
    unsigned Count() const {
        const uint32_t committed = writeCommit.position;
        const uint32_t claimed = readClaim.position;
        const int read = claimed % Capacity;
        const int write = committed % Capacity;
        return write >= read ? write - read : Capacity + write - read;
    }
};
template <class Queue, class T, unsigned Capacity, unsigned Policy> class ObjQueueBase {
    T objects[Capacity];
public:
    Queue pending, available;
};
}

template <class T, unsigned Capacity> class BSTCommonStaticMessageQueue {
    typedef BSTLocklessQueue::PtrMultiProdCons<T, 2 * Capacity, 0> Ring;
    typedef BSTLocklessQueue::ObjQueueBase<Ring, T, Capacity, 0> Pool;
    Pool storage;
public:
    virtual ~BSTCommonStaticMessageQueue();
    Pool* pool;
};

struct BSTObjectArenaHeapAlloc;
template <class T, class Allocator, unsigned Capacity> class BSTObjectArena {
    struct Page { T records[Capacity]; Page* next; };
    Page* head;
    Page** tailLink;
    Page* current;
    Page* freePages;
    T* write;
    T* read;
public:
    unsigned count;
};

class BSFaceGenManager {
    struct PendingCustomizationData {
        TESNPC* npc;
        NiPointer<NiAVObject> object;
        NiPointer<BSFaceGenPendingHeadData> head;
        void (*completion)(void*);
        void* context;
        bool updateDiffuse, updateNormal, fromMainThread;
        BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> data;
    };
    bool disableCustomFaceGeneration;
    unsigned numActorsAllowedToMorph;
    long pendingLock;
    BSTCommonStaticMessageQueue<PendingCustomizationData, 128> queue;
    BSTObjectArena<PendingCustomizationData, BSTObjectArenaHeapAlloc, 128> overflow;
    PendingCustomizationData current, next;
    bool HasNextPendingCustomization();
};

// src: PC_PDB_2019 0x14067a7e0
bool BSFaceGenManager::HasNextPendingCustomization() {
    return (next.npc && next.object.ptr) || queue.pool->pending.Count() || overflow.count;
}
}   // namespace f4m_14067a7e0

// @f4 0x14067aaf0
namespace f4m_14067aaf0 {
// src: PC_PDB_2019 0x14067aaf0

class NiAVObject;

class NiColorA {
public:
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
    float r;
    float g;
    float b;
    float a;
};

class BGSCharacterTint {
public:
    class Entry;
};

class TESNPC {
public:
    void CalculateBodyTintColor(NiColorA& arColor, BGSCharacterTint::Entry* apEntry, bool abA, bool abB);
};

namespace BSFaceGenUtils {
void UpdateFaceCustomizationTexturesOnScene(NiAVObject* apRoot, TESNPC* apNPC, bool abA, bool abB);
void UpdateBodyTintColorsOnScene(NiAVObject* apRoot, const NiColorA& arColor);
}

// Marks the geometry of a scene for a later update.
struct UpdateVisitor14067aaf0 {
    bool bChanged;
};

void FUN_14067c7b0(NiAVObject* apRoot, UpdateVisitor14067aaf0& arVisitor);

struct FaceGenOwner14067aaf0 {
    uint8_t unk00[0x83];
    bool bPending;
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC* pNPC;
        NiAVObject* p3D;
        FaceGenOwner14067aaf0* pOwner;
        void (*pfnCallback)(void*);
        void* pCallbackData;
        bool bUpdateBodyTint;
        bool bUpdateFaceA;
    };

private:
    void OnFinishUpdateCustomization(const PendingCustomizationData& arData);
};

// Finishes a face customization: applies the textures, runs the callback and refreshes the body tint when asked.
void BSFaceGenManager::OnFinishUpdateCustomization(const PendingCustomizationData& arData)
{
    BSFaceGenUtils::UpdateFaceCustomizationTexturesOnScene(arData.p3D, arData.pNPC, arData.bUpdateFaceA, false);
    if (arData.pOwner)
        arData.pOwner->bPending = false;
    if (arData.pfnCallback)
        arData.pfnCallback(arData.pCallbackData);
    if (arData.bUpdateBodyTint) {
        NiAVObject* p3D = arData.p3D;
        NiColorA kColor(0.0f, 0.0f, 0.0f, 0.0f);
        arData.pNPC->CalculateBodyTintColor(kColor, 0, true, false);
        BSFaceGenUtils::UpdateBodyTintColorsOnScene(p3D, kColor);
        UpdateVisitor14067aaf0 kVisitor = UpdateVisitor14067aaf0();
        FUN_14067c7b0(p3D, kVisitor);
    }
}
}   // namespace f4m_14067aaf0

// @f4 0x14067aba0
namespace f4m_14067aba0 {
struct Obj_14067aba0 {
    char pad[0x3490];
    uint32_t count;
    int pad2;
    int mode;
    uint32_t cursor;

    uint32_t FUN_14067aba0(uint32_t index);
};

uint32_t Obj_14067aba0::FUN_14067aba0(uint32_t index)
{
    if (mode == -2)
        return cursor;
    if (cursor != 0 && index > cursor && index != 0)
        return index - 1;
    cursor = 0;
    if (index < count - 1)
        return index + 1;
    return 0xffffffff;
}
}   // namespace f4m_14067aba0

// @f4 0x14067abf0
namespace f4m_14067abf0 {
// addr: 0x14067abf0
// src: public symbol name, PC_PDB_2019 0x14067abf0
// BSFaceGenPendingHeadData::BSFaceGenPendingHeadData(apNPC, ahActor, abChargen, abPrepareForShaders, abUpdateBodyTint, aePriority, apParent)

enum IO_TASK_PRIORITY_14067abf0 {
    IO_TASK_PRIORITY_DEFAULT_14067abf0 = 0
};

class TESNPC_14067abf0;
class BSFaceGenNiNode_14067abf0;

extern void* DAT_142cea858[];             // BSFaceGenPendingHeadData vftable

// QueuedFile::QueuedFile(IO_TASK_PRIORITY, QueuedFile*, bool)
void FUN_141ca7bd0(void* apThis, IO_TASK_PRIORITY_14067abf0 aePriority, void* apParent, bool abFlag);

class QueuedFile_14067abf0 {
public:
    QueuedFile_14067abf0(IO_TASK_PRIORITY_14067abf0 aePriority, QueuedFile_14067abf0* apParent, bool abFlag)
    {
        FUN_141ca7bd0(this, aePriority, apParent, abFlag);
    }

    void* vftable;
    uint8_t pad08[0x58];
};

// Base construction followed by the vftable install for the derived class.
class QueuedFileVtbl_14067abf0 : public QueuedFile_14067abf0 {
public:
    QueuedFileVtbl_14067abf0(IO_TASK_PRIORITY_14067abf0 aePriority, QueuedFile_14067abf0* apParent)
        : QueuedFile_14067abf0(aePriority, apParent, true)
    {
        vftable = DAT_142cea858;
    }
};

class BSPointerHandle_14067abf0 {
public:
    uint32_t iBits;
    BSPointerHandle_14067abf0(const BSPointerHandle_14067abf0& other) : iBits(other.iBits) {}
};

class RHandleType_14067abf0 {
public:
    void* pEntry;
    RHandleType_14067abf0() : pEntry(0) {}
};

template <class T>
class NiPointer_14067abf0 {
public:
    T* m_pObject;
    NiPointer_14067abf0() : m_pObject(0) {}
};

class BSFaceGenPendingHeadData_14067abf0 : public QueuedFileVtbl_14067abf0 {
public:
    BSFaceGenPendingHeadData_14067abf0(TESNPC_14067abf0* apNPC, BSPointerHandle_14067abf0 ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, IO_TASK_PRIORITY_14067abf0 aePriority, QueuedFile_14067abf0* apParent);

    TESNPC_14067abf0* pNPC;
    BSPointerHandle_14067abf0 hActor;
    RHandleType_14067abf0 rhHeadData;
    NiPointer_14067abf0<BSFaceGenNiNode_14067abf0> spFaceNode;
    bool bChargen;
    bool bPrepareForShaders;
    bool bCreated;
    bool bCustomizationPending;
    bool bFlag84;
    bool bUpdateBodyTint;
};

BSFaceGenPendingHeadData_14067abf0::BSFaceGenPendingHeadData_14067abf0(TESNPC_14067abf0* apNPC, BSPointerHandle_14067abf0 ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, IO_TASK_PRIORITY_14067abf0 aePriority, QueuedFile_14067abf0* apParent)
    : QueuedFileVtbl_14067abf0(aePriority, apParent),
      pNPC(apNPC),
      hActor(ahActor)
{
    bChargen = abChargen;
    bPrepareForShaders = abPrepareForShaders;
    bCreated = false;
    bCustomizationPending = false;
    bFlag84 = false;
    bUpdateBodyTint = abUpdateBodyTint;
}
}   // namespace f4m_14067abf0

// @f4 0x14067aca0
namespace f4m_14067aca0 {
// The reference header every form carries at +0x20: the deleting virtual and
// the reference count.  src: reasoned name (shared release code)
struct FormHandleHeader {
    virtual void Unknown00();
    virtual void DeleteThis();
    long handleAndCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&handleAndCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A form as the handle resolver returns it.  src: reasoned name
struct FormRef {
    char pad00[0x20];
    FormHandleHeader header;  // +0x20
};

// The form component that holds a form's display name.  src: reasoned name
struct TESFullName {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual const char* GetName();  // slot 8
};

// An NPC form: its full-name component sits at +0x120.  src: reasoned name
struct TESNPC {
    char pad00[0x120];
    TESFullName fullName;  // +0x120
};

// The queued head data base: the NPC it belongs to and the form handle it was
// created from.  src: RTTI (BSFaceGenPendingHeadData)
struct BSFaceGenPendingHeadData {
    char pad00[0x60];
    TESNPC* npc;      // +0x60
    uint32_t formID;  // +0x68
};

// Holds the form resolved from a handle and releases it when done.  src: reasoned name
struct FormRefHolder {
    FormRef* form;

    void Release()
    {
        if (form)
            form->header.Release();
    }
};

extern "C" bool FUN_14000ac90(uint32_t* handle, FormRef** out);
extern "C" void FUN_1400431d0(char* buffer, size_t size, const char* format, ...);

// Writes a description of the queued head into the caller's buffer.
// src: reasoned name
bool BSFaceGenPendingHeadData_Describe(BSFaceGenPendingHeadData* self, char* buffer, uint32_t size)
{
    FormRefHolder holder;
    holder.form = 0;
    FUN_14000ac90(&self->formID, &holder.form);

    if (self->npc)
        FUN_1400431d0(buffer, size, "Queued head for NPC %s", self->npc->fullName.GetName());
    else
        FUN_1400431d0(buffer, size, "Invalid QueuedHead");

    holder.Release();

    return true;
}
}   // namespace f4m_14067aca0

// @f4 0x14067ad50
namespace f4m_14067ad50 {
struct ReferenceState
{
    virtual void Reserved();
    virtual void ReleaseObject();

    volatile long references;

    void Release()
    {
        if (!(_InterlockedDecrement(&references) & 0x3ff))
        {
            ReleaseObject();
        }
    }
};

struct Target
{
    uint64_t objectState[4];
    ReferenceState reference;
};

struct TargetReference
{
    Target* object;

    void Release()
    {
        if (object)
        {
            object->reference.Release();
        }
    }
};

struct TargetHandle
{
    uint32_t value;
};

struct TargetAction
{
    uint64_t actionState[13];
    TargetHandle target;

    void FUN_14067ad50();
};

void FUN_14000ab60(TargetHandle* handle, Target** result);
void FUN_14067adc0(TargetAction* action, Target* target);

void TargetAction::FUN_14067ad50()
{
    TargetReference resolved = {0};
    FUN_14000ab60(&target, &resolved.object);
    TargetReference object = resolved;
    FUN_14067adc0(this, object.object);
    object.Release();
}
}   // namespace f4m_14067ad50
