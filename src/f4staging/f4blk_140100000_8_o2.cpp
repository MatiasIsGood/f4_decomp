// src/f4staging/f4blk_140100000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1401082e0
namespace f4m_1401082e0 {
struct Target;
void FUN_1401091f0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1401082e0(Target** slot)
{
    FUN_1401091f0(*slot);
    return 1;
}
}   // namespace f4m_1401082e0

// @f4 0x140108300
namespace f4m_140108300 {
// src: PC_PDB_2019 0x140108300
// FindClosestReference::operator(), Shared/FileIO/TES.cpp

namespace BSContainer
{
enum ForEachResult
{
    kBreak = 0,
    kContinue = 1
};
}

// A 3D point, 12 bytes.
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

// A 16-byte aligned point for SSE work.
struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}

    NiPoint3A operator-(const NiPoint3A& o) const
    {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&o.x)));
        return r;
    }

    float SqrLength() const
    {
        __m128 v = _mm_load_ps(&x);
        v = _mm_mul_ps(v, v);
        __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
        v = _mm_add_ss(v, t);
        t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
        v = _mm_add_ss(v, t);
        return _mm_cvtss_f32(v);
    }
};

// The reference count base inside a reference.
class CountedBase
{
public:
    virtual void Unused();
    virtual void Delete();

    long refCount;
};

class TESObjectREFR
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    CountedBase counted;        // 0x20
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    NiPoint3A position;         // 0xd0
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* p);
    NiPointer& operator=(const NiPointer& rhs);

    T* m_pObject;
};

template <class T>
NiPointer<T>& NiPointer<T>::operator=(const NiPointer<T>& rhs)
{
    T* old = m_pObject;
    T* p = rhs.m_pObject;
    if (old != p)
    {
        if (p)
            _InterlockedIncrement(&p->counted.refCount);
        m_pObject = p;
        if (old)
        {
            CountedBase* pBase = &old->counted;
            if ((_InterlockedDecrement(&pBase->refCount) & 0x3ff) == 0)
                pBase->Delete();
        }
    }
    return *this;
}

template <class T>
NiPointer<T>& NiPointer<T>::operator=(T* p)
{
    if (m_pObject != p)
    {
        if (p)
            _InterlockedIncrement(&p->counted.refCount);
        T* old = m_pObject;
        m_pObject = p;
        if (old)
        {
            CountedBase* pBase = &old->counted;
            if ((_InterlockedDecrement(&pBase->refCount) & 0x3ff) == 0)
                pBase->Delete();
        }
    }
    return *this;
}

class FindClosestReference
{
public:
    BSContainer::ForEachResult FUN_140108300(NiPointer<TESObjectREFR>& aspRef) const;

    NiPoint3 m_origin;
    mutable float m_fClosestDist;
    NiPointer<TESObjectREFR>* m_pClosest;
};

BSContainer::ForEachResult FindClosestReference::FUN_140108300(NiPointer<TESObjectREFR>& aspRef) const
{
    NiPoint3A delta = aspRef.m_pObject->position - NiPoint3A(m_origin);
    float dist = delta.SqrLength();
    if (dist >= m_fClosestDist)
        return BSContainer::kContinue;

    m_fClosestDist = dist;
    *m_pClosest = aspRef;
    return BSContainer::kContinue;
}
}   // namespace f4m_140108300

// @f4 0x1401083b0
namespace f4m_1401083b0 {
struct Entry;

// src: reasoned name from the eligibility check and pointer append.
int CollectEligibleEntry(BSTArrayHeapAllocator* allocator, Entry* entry)
{
    if (reinterpret_cast<const uint8_t*>(entry)[0x10A] == 1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
        BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(allocator + 1);
        uint32_t index = array->AddUninitialized(functor, allocator->capacity, sizeof(Entry*));
        if (index != static_cast<uint32_t>(-1)) {
            new (static_cast<Entry**>(allocator->data) + index) Entry*(entry);
        }
    }
    return 1;
}
}   // namespace f4m_1401083b0

// @f4 0x140108430
namespace f4m_140108430 {
class TESForm;
struct TESFullName;
struct FormMethods {
    void* formOperations[58];
    const char* (*GetFormEditorID)(const TESForm*);
};
struct FullNameMethods {
    void* componentOperations[8];
    const char* (*GetFullName)(const TESFullName*);
};
class TESForm { public: FormMethods* methods; char formState[0x18]; };
struct TESFullName { FullNameMethods* names; void* strFullName; };
struct NiPoint2 { float x, y; };
struct TESWorldSpace : TESForm, TESFullName {
    char worldData[0x1a8];
    NiPoint2 MinimumCoords, MaximumCoords;
};
class TES;
class TESObjectCELL;
extern TES* DAT_145aa4288;
extern short DAT_1436d9b50;
extern void FUN_1400f7a90(TES*, TESWorldSpace*, bool);
extern TESObjectCELL* FUN_140066950(const TESWorldSpace*, unsigned);
extern TESObjectCELL* FUN_140492560(TESWorldSpace*, int, int);
extern void FUN_1400f90e0(TES*, TESObjectCELL*, unsigned, unsigned __int64);

inline short CellCoordinate(float position) {
    float whole = static_cast<float>(static_cast<int>(position));
    float floored = position - whole >= 0.0f ? whole : whole - 1.0f;
    return static_cast<short>(static_cast<int>(floored) >> 12);
}

namespace BSContainer { enum ForEachResult { Stop, Continue }; }
namespace {
class RunCellTestFunctor {
public:
    unsigned __int64 testStartTime;
    unsigned testFlags;
    BSContainer::ForEachResult operator()(TESForm* apForm);
};

// src: PC_PDB_2019 0x140108430
BSContainer::ForEachResult RunCellTestFunctor::operator()(TESForm* apForm) {
    TESWorldSpace* world = static_cast<TESWorldSpace*>(apForm);
    if (world) {
        FUN_1400f7a90(DAT_145aa4288, world, true);
        short minX = CellCoordinate(world->MinimumCoords.x);
        short minY = CellCoordinate(world->MinimumCoords.y);
        short maxX = CellCoordinate(world->MaximumCoords.x);
        short maxY = CellCoordinate(world->MaximumCoords.y);
        const char* name = world->names->GetFullName(world);
        if (name && *name) world->methods->GetFormEditorID(world);
        short step = DAT_1436d9b50;
        for (short x = minX; x < maxX; x += step) {
            for (short y = minY; y < maxY; y += step) {
                unsigned key = (static_cast<unsigned>(x) << 16) | static_cast<unsigned short>(y);
                TESObjectCELL* cell = FUN_140066950(world, key);
                if (!cell) cell = FUN_140492560(world, x, y);
                if (cell) FUN_1400f90e0(DAT_145aa4288, cell, testFlags, testStartTime);
            }
        }
    }
    return BSContainer::Continue;
}
}
}   // namespace f4m_140108430

// @f4 0x140108650
namespace f4m_140108650 {
struct SceneObject;
struct WorldReference;
struct LinkedReference;

struct ExtraDataList
{
    LinkedReference* FUN_140093a10();
};

struct SceneVTable
{
    void (*destroy)(SceneObject*);
    void (*release)(SceneObject*);
    void (*objectMethods[4])();
    SceneObject* (*GetFadeNode)(SceneObject*);
    void (*sceneMethods[38])();
    void (*SetVisibility)(SceneObject*, uint8_t);
};

struct SceneObject
{
    SceneVTable* vtable;
    long references;
    unsigned char sceneState[0xfc];
    union
    {
        uint64_t flags;
        struct
        {
            uint64_t updateFlags : 14;
            uint64_t fadeEnabled : 1;
        } fadeState;
    };

    bool IsFadeEnabled() const { return fadeState.fadeEnabled != 0; }
    void AddReference() { _InterlockedIncrement(&references); }
    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            vtable->release(this);
    }
};

struct WorldReferenceVTable
{
    void (*formMethods[140])();
    SceneObject* (*GetSceneObject)(WorldReference*);
};

struct BaseForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t type;
};

struct WorldReference
{
    WorldReferenceVTable* vtable;
    unsigned char referenceState[0xd8];
    BaseForm* baseForm;
    void* parentCell;
    void* loadedData;
    void* referenceData;
    ExtraDataList* extraData;

    ExtraDataList* GetExtraData() const { return extraData; }
    SceneObject* GetSceneObject() { return vtable->GetSceneObject(this); }
};

struct ReferencePtr
{
    WorldReference* reference;

    WorldReference* Get() const { return reference; }
};

bool FUN_14040ee40(WorldReference* reference);

struct VisibilityVisitor
{
    uint8_t visibility;

    uint32_t FUN_140108650(const ReferencePtr& target);
};

uint32_t VisibilityVisitor::FUN_140108650(const ReferencePtr& target)
{
    if (target.Get() && target.Get()->GetSceneObject())
    {
        if (FUN_14040ee40(target.Get()) ||
            (target.Get()->GetExtraData()->FUN_140093a10() && target.Get()->baseForm &&
             target.Get()->baseForm->type == 0x1b))
        {
            SceneObject* scene = target.Get()->GetSceneObject();
            scene->vtable->SetVisibility(scene, visibility);
        }

        SceneObject* scene = target.Get()->GetSceneObject();
        if (scene->IsFadeEnabled())
        {
            SceneObject* fade = scene->vtable->GetFadeNode(scene);
            if (fade)
            {
                fade->AddReference();
                fade->flags &= ~uint64_t(0x40000000);
                fade->Release();
            }
        }
    }
    return 1;
}
}   // namespace f4m_140108650

// @f4 0x140108730
namespace f4m_140108730 {
// addr: 0x140108730
// src: PC_PDB_2019 0x140108730
// src: public symbol name, PC_PDB_2019 0x140108730

struct Markers_140108730;
struct Ref_140108730 {
    char pad0[0xE0];
    void* bound;
};

struct Functor_140108730 {
    void* key;
    unsigned char flag;
};

struct RefHolder_140108730 {
    Ref_140108730* ref;
};

typedef Markers_140108730* (*GetFn)(Ref_140108730*);
typedef void (*SetFn)(Markers_140108730*, unsigned char);

int FUN_140108730(Functor_140108730* self, RefHolder_140108730* h);
int FUN_140108730(Functor_140108730* self, RefHolder_140108730* h)
{
    Ref_140108730* r = h->ref;
    if (r && (*(GetFn**)r)[140](r) && h->ref->bound == self->key) {
        Markers_140108730* m = (*(GetFn**)h->ref)[140](h->ref);
        (*(SetFn**)m)[45](m, self->flag);
    }
    return 1;
}
}   // namespace f4m_140108730

// @f4 0x1401087a0
namespace f4m_1401087a0 {
extern "C" void* DAT_142c560e0[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" void FUN_141ca7d50(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_1401087a0 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (TESQueuedHandles of TESModelDB): vtable at 0, handle block at 8.
struct QueuedCollection_1401087a0 {
    void* vtbl;
    HandleBlock_1401087a0* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_1401087a0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_1401087a0::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142c560e0;
    if (handles) {
        FUN_141ca7d50(handles);
    }
    HandleBlock_1401087a0* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        FUN_141b0f2e0(GetMemMgr_1401087a0(), this, false);
    }
    return this;
}
}   // namespace f4m_1401087a0

// @f4 0x140108830
namespace f4m_140108830 {
struct MemoryManager;
struct ReferenceList;
struct ReferencedObject;
struct ReferenceLink;

typedef void (*ReferenceLinkCleanup)(ReferenceLink* link, void* context);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14010caf0(ReferenceList* list, ReferenceLinkCleanup cleanup, void* context);
void FUN_1401066e0(ReferenceList* list);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ReferenceList
{
    ReferencedObject* reference;
    ReferenceLink* head;

    ReferenceList* FUN_140108830(uint32_t flags);
};

ReferenceList* ReferenceList::FUN_140108830(uint32_t flags)
{
    FUN_14010caf0(this, 0, 0);
    FUN_1401066e0(this);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140108830

// @f4 0x1401088a0
namespace f4m_1401088a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1401088a0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401088a0

// @f4 0x140108920
namespace f4m_140108920 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c55790;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140108920(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c55790;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140108920

// @f4 0x140108970
namespace f4m_140108970 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c55778;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140108970(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c55778;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140108970

// @f4 0x1401089c0
namespace f4m_1401089c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b6d030(void* object);

void* FUN_1401089c0(void* object, unsigned int flags)
{
    FUN_141b6d030(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401089c0

// @f4 0x140108a20
namespace f4m_140108a20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b6d030(void* object);

void* FUN_140108a20(void* object, unsigned int flags)
{
    FUN_141b6d030(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108a20

// @f4 0x140108a80
namespace f4m_140108a80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b6d030(void* object);

void* FUN_140108a80(void* object, unsigned int flags)
{
    FUN_141b6d030(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108a80

// @f4 0x140108ae0
namespace f4m_140108ae0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* FUN_140108ae0(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140108ae0

// @f4 0x140108b60
namespace f4m_140108b60 {
extern "C" void* DAT_142c556f0;
extern "C" void FUN_14010a0a0(void* self);
extern "C" void FUN_141c91ef0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_145b5be58;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct SettingT_INIPrefSettingCollection_140108b60 {
    void* vtable;
};

extern "C" SettingT_INIPrefSettingCollection_140108b60* FUN_140108b60(SettingT_INIPrefSettingCollection_140108b60* self, uint32_t flags)
{
    self->vtable = &DAT_142c556f0;
    FUN_14010a0a0(self);
    void* mgr = DAT_145b5be58;
    void** vt = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vt[2])(mgr, self);
    FUN_141c91ef0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140108b60

// @f4 0x140108be0
namespace f4m_140108be0 {
struct AddCellGrassTask;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141ca7c70(AddCellGrassTask* task);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeTaskMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

AddCellGrassTask* FUN_140108be0(AddCellGrassTask* task, uint32_t deleteFlags)
{
    FUN_141ca7c70(task);
    if (deleteFlags & 1)
        FreeTaskMemory(task);

    return task;
}
}   // namespace f4m_140108be0

// @f4 0x140108c40
namespace f4m_140108c40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1407d1250(void* object);

void* FUN_140108c40(void* object, unsigned int flags)
{
    FUN_1407d1250(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108c40

// @f4 0x140108ca0
namespace f4m_140108ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140108ca0(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140108ca0

// @f4 0x140108d00
namespace f4m_140108d00 {
class INIPrefSettingCollection {
public:
    void* FUN_140108d00(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400200d0(void* object);

void* INIPrefSettingCollection::FUN_140108d00(unsigned int flags)
{
    FUN_1400200d0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140108d00

// @f4 0x140108d60
namespace f4m_140108d60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400e3a00(void* object);

void* FUN_140108d60(void* object, unsigned int flags)
{
    FUN_1400e3a00(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108d60

// @f4 0x140108dc0
namespace f4m_140108dc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140106830(void* object);

void* FUN_140108dc0(void* object, unsigned int flags)
{
    FUN_140106830(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108dc0

// @f4 0x140108e20
namespace f4m_140108e20 {
class TES {
public:
    void* FUN_140108e20(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400f4cc0(void* object);

void* TES::FUN_140108e20(unsigned int flags)
{
    FUN_1400f4cc0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140108e20

// @f4 0x140108e80
namespace f4m_140108e80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14010e450(void* object);

void* FUN_140108e80(void* object, unsigned int flags)
{
    FUN_14010e450(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108e80

// @f4 0x140108ee0
namespace f4m_140108ee0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1405aa1b0(void* object);

void* FUN_140108ee0(void* object, unsigned int flags)
{
    FUN_1405aa1b0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108ee0

// @f4 0x140108f40
namespace f4m_140108f40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1407dd080(void* object);

void* FUN_140108f40(void* object, unsigned int flags)
{
    FUN_1407dd080(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140108f40
