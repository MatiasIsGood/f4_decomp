// src/f4staging/f4blk_1411f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1411fc050
namespace f4m_1411fc050 {
// src: PC_PDB_2019 0x1411fc050

class Actor;
class TESForm;
class HandleManager;
class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3() : x(0), y(0), z(0) {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveFormID(const TESForm* apForm, unsigned int auiUnk) throw();
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiAlignment, unsigned int auiUnk) throw();

    template <class T>
    void SaveData(const T* apData, unsigned int auiSize, unsigned int auiUnk = 1) {
        if (auiSize == sizeof(T)) {
            T val = *apData;
            unsigned int newPos = iBufferPosition + auiSize;
            if (newPos > iBufferSize)
                ExpandBuffer(newPos);
            *(T*)(Buffer + iBufferPosition) = val;
            iBufferPosition = newPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiUnk);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
    friend class CombatPathingTweener;
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT {
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatPathingTweener : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    char m_pad00[8];
    ActorPtrHandle hActor;
    NiPoint3 TargetLocation;
    float fTargetAngle;
    float fStartTime;
    float fEndTime;
    float fCurrentTime;

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411fc050
void CombatPathingTweener::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);

    {
        ActorPtrHandle hc = hActor;
        NiPointer<Actor> sp;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hc, sp);
        struct ActorRef { Actor* p; };
        ActorRef ar = { sp };
        apSaveGameBuffer->SaveFormID((const TESForm*)ar.p, 0);
        if (ar.p)
            releaseRefr(ar.p);
    }

    apSaveGameBuffer->SaveData(&TargetLocation, 12);
    apSaveGameBuffer->SaveData(&fTargetAngle, 4);
    apSaveGameBuffer->SaveData(&fStartTime, 4);
    apSaveGameBuffer->SaveData(&fEndTime, 4);
    apSaveGameBuffer->SaveData(&fCurrentTime, 4);
}
}   // namespace f4m_1411fc050

// @f4 0x1411fc1d0
namespace f4m_1411fc1d0 {
// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::LoadGame
void FUN_14108b4c0(void* apThis, void* apLoadGameBuffer);

// BGSLoadGameBuffer::LoadFormID<Actor,BSUntypedPointerHandle<21,5>>
void FUN_14001de60(void* apLoadGameBuffer, unsigned int* apHandle);

// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(void* apLoadGameBuffer, void* apData, unsigned int auiDataSize, unsigned int auiElementSize);

struct CombatPathingTweener  // src: PDB 1.10.155
{
    unsigned char base[0x10];
    unsigned int hActor;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >  // src: PDB 1.10.155
    struct
    {
        float x;
        float y;
        float z;
    } TargetLocation;  // src: PDB 1.10.155
    float fTargetAngle;   // src: PDB 1.10.155
    float fStartTime;     // src: PDB 1.10.155
    float fEndTime;       // src: PDB 1.10.155
    float fCurrentTime;   // src: PDB 1.10.155
};

// CombatPathingTweener::LoadGame  // src: PDB 1.10.155
// Restores the tweener's state from a save-game buffer.
void FUN_1411fc1d0(CombatPathingTweener* apThis, void* apLoadGameBuffer)
{
    FUN_14108b4c0(apThis, apLoadGameBuffer);
    FUN_14001de60(apLoadGameBuffer, &apThis->hActor);
    FUN_140d06e20(apLoadGameBuffer, &apThis->TargetLocation, sizeof(apThis->TargetLocation), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->fTargetAngle, sizeof(apThis->fTargetAngle), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->fStartTime, sizeof(apThis->fStartTime), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->fEndTime, sizeof(apThis->fEndTime), sizeof(float));
    FUN_140d06e20(apLoadGameBuffer, &apThis->fCurrentTime, sizeof(apThis->fCurrentTime), sizeof(float));
}
}   // namespace f4m_1411fc1d0

// @f4 0x1411fc270
namespace f4m_1411fc270 {
extern uint32_t DAT_145ada9b4, DAT_145ada9b0;
extern const char DAT_142d7ad70[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathingTweener; caches the registered type ID.
uint32_t FUN_1411fc270() {
    if (!(DAT_145ada9b4 & 1)) {
        DAT_145ada9b4 |= 1;
        return DAT_145ada9b0 = FUN_14108a550(DAT_142d7ad70);
    }
    return DAT_145ada9b0;
}
}   // namespace f4m_1411fc270

// @f4 0x1411fc2b0
namespace f4m_1411fc2b0 {
class CombatPathMovementMessage;

void FUN_1411fc2b0(CombatPathMovementMessage*)
{
}
}   // namespace f4m_1411fc2b0

// @f4 0x1411fc2c0
namespace f4m_1411fc2c0 {
class CombatPathMovementMessage;

void FUN_1411fc2c0(CombatPathMovementMessage*)
{
}
}   // namespace f4m_1411fc2c0

// @f4 0x1411fc2d0
namespace f4m_1411fc2d0 {
extern uint32_t DAT_145ac67f4, DAT_145ac67f0;
extern const char DAT_142d40198[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathMovementMessage; caches the registered type ID.
uint32_t FUN_1411fc2d0() {
    if (!(DAT_145ac67f4 & 1)) {
        DAT_145ac67f4 |= 1;
        return DAT_145ac67f0 = FUN_14108a550(DAT_142d40198);
    }
    return DAT_145ac67f0;
}
}   // namespace f4m_1411fc2d0

// @f4 0x1411fc310
namespace f4m_1411fc310 {
extern uint32_t DAT_145ac67f4, DAT_145ac67f0;
extern const char DAT_142d40198[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathMovementMessage; caches the registered type ID.
uint32_t FUN_1411fc310() {
    if (!(DAT_145ac67f4 & 1)) {
        DAT_145ac67f4 |= 1;
        return DAT_145ac67f0 = FUN_14108a550(DAT_142d40198);
    }
    return DAT_145ac67f0;
}
}   // namespace f4m_1411fc310

// @f4 0x1411fc620
namespace f4m_1411fc620 {
// src: PDB parameter type of Actor::GetLinearVelocity
class NiPoint3
{
public:
    __m128 xyz;
};

// src: PC_PDB_2019, owner of GetLinearVelocity
class Actor
{
public:
    virtual void GetLinearVelocity(NiPoint3& velocity) const;

    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    NiPoint3 position; // src: reasoned from the displacement calculation
};

extern const __m128 DAT_142c4a520;

// src: reasoned from the order of the three components
static inline __m128 SumXYZ(__m128 value)
{
    __m128 shuffled = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 1, 2, 1));
    value = _mm_add_ss(value, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, _MM_SHUFFLE(1, 1, 1, 1));
    value = _mm_add_ss(value, shuffled);
    return _mm_shuffle_ps(value, value, 0);
}

static inline __m128 SumXZY(__m128 value)
{
    __m128 shuffled = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 2, 1, 2));
    value = _mm_add_ss(value, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, _MM_SHUFFLE(1, 1, 1, 1));
    value = _mm_add_ss(value, shuffled);
    return _mm_shuffle_ps(value, value, 0);
}

// src: reasoned from the square root and comparison mask
static inline __m128 MaskedSqrt(__m128 squaredLength)
{
    const __m128 length = _mm_sqrt_ps(squaredLength);
    return _mm_and_ps(_mm_cmpneq_ps(_mm_load_ps(DAT_142c4a520.m128_f32), length), length);
}

// src: PC_PDB_2019 0x1411fc620
float CalculateRelativeSpeed(const Actor& arActor, const Actor& arTarget)
{
    NiPoint3 velocity;
    arTarget.Actor::GetLinearVelocity(velocity);

    const __m128 targetPosition = arTarget.position.xyz;
    const __m128 nextPosition = _mm_add_ps(velocity.xyz, targetPosition);
    const __m128 displacement = _mm_sub_ps(nextPosition, arActor.position.xyz);
    const __m128 targetDisplacement = _mm_sub_ps(nextPosition, targetPosition);
    __m128 dotProduct = _mm_mul_ps(targetDisplacement, displacement);
    __m128 lengthSquared = _mm_mul_ps(displacement, displacement);

    dotProduct = SumXYZ(dotProduct);
    lengthSquared = SumXZY(lengthSquared);
    return _mm_cvtss_f32(dotProduct) / _mm_cvtss_f32(MaskedSqrt(lengthSquared));
}
}   // namespace f4m_1411fc620

// @f4 0x1411fc810
namespace f4m_1411fc810 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411fc810(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411fc810

// @f4 0x1411fc890
namespace f4m_1411fc890 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411fc890(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411fc890

// @f4 0x1411fc920
namespace f4m_1411fc920 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1411fc920(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411fc920

// @f4 0x1411fc940
namespace f4m_1411fc940 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1411fc940(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1411fc940

// @f4 0x1411fc990
namespace f4m_1411fc990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411fc990(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411fc990

// @f4 0x1411fc9e0
namespace f4m_1411fc9e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411fc9e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411fc9e0

// @f4 0x1411fca50
namespace f4m_1411fca50 {
struct Object_1411fca50 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411fca50 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411fca50 handleRef;
};

struct PathSource_1411fca50 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411fca50 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1411fca50* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1411fca50 {
    Params_1411fca50* params;
};

struct __declspec(align(16)) ReferenceHolder_1411fca50 {
    Reference_1411fca50* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_1411fca50** reference);
float FUN_1410b6b10(Reference_1411fca50* reference, const void* points);

static inline const void* PointsOrNull_1411fca50(const PathSource_1411fca50* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411fca50(const Filter_1411fca50* self, Reference_1411fca50* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_1411fca50(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411fca50
int FUN_1411fca50(Filter_1411fca50* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411fca50 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_1411fca50* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411fca50(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411fca50

// @f4 0x1411fcb20
namespace f4m_1411fcb20 {
struct Reference_1411fca50;
struct Reference_140853bf0;

struct Object_1411fcb20 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411fcb20 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411fcb20 handleRef;
};

struct PathSource_1411fcb20 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411fcb20 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1411fcb20* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1411fcb20 {
    Params_1411fcb20* params;
};

struct __declspec(align(16)) ReferenceHolder_1411fcb20 {
    Reference_1411fcb20* pointer;
};
void FUN_140023740(const uint32_t*,Reference_1411fca50**);
float FUN_1410b6b10(Reference_1411fca50*,const void*);

static inline const void* PointsOrNull_1411fcb20(const PathSource_1411fcb20* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411fcb20(const Filter_1411fcb20* self, Reference_1411fcb20* reference)
{
    float distance = FUN_1410b6b10((Reference_1411fca50*)((Reference_140853bf0*)reference), PointsOrNull_1411fcb20(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411fcb20
int FUN_1411fcb20(Filter_1411fcb20* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411fcb20 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_1411fca50**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1411fcb20* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411fcb20(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411fcb20

// @f4 0x1411fcc70
namespace f4m_1411fcc70 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1411fcc70Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1411fcc70Functor& functor, uint32_t count, uint32_t itemSize);

// A BSPointerHandle<TESObjectREFR>.  src: PC_PDB_2019 0x1411fcc70 (element type)
struct Unknown1411fcc70Handle {
    Unknown1411fcc70Handle(const Unknown1411fcc70Handle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};

// A BSTTuple<BSPointerHandle<TESObjectREFR>, float>.  src: PC_PDB_2019 0x1411fcc70 (element type)
struct Unknown1411fcc70Tuple {
    Unknown1411fcc70Tuple(const Unknown1411fcc70Tuple& other) : first(other.first), second(other.second) {}

    Unknown1411fcc70Handle first;
    float second;
};

// A BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x1411fcc70
class Unknown1411fcc70Source : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    const Unknown1411fcc70Tuple* begin() const
    {
        const Unknown1411fcc70Tuple* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown1411fcc70Tuple*>(pBuffer);
        }
        return first;
    }
    const Unknown1411fcc70Tuple* end() const
    {
        const Unknown1411fcc70Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown1411fcc70Tuple*>(pBuffer) + size;
        }
        return last;
    }
};

// A BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x1411fcc70
class Unknown1411fcc70 {
public:
    // Builds the array as a copy of a scrap-heap array.  src: PC_PDB_2019 0x1411fcc70 (converting constructor)
    Unknown1411fcc70* FUN_1411fcc70(const Unknown1411fcc70Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown1411fcc70Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(Unknown1411fcc70Tuple));
    }

    void Add(const Unknown1411fcc70Tuple& item)
    {
        Unknown1411fcc70Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1411fcc70Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1411fcc70Tuple*>(allocator.data) + index) Unknown1411fcc70Tuple(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown1411fcc70* Unknown1411fcc70::FUN_1411fcc70(const Unknown1411fcc70Source& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.size);
    const Unknown1411fcc70Tuple* item = aCopy.begin();
    const Unknown1411fcc70Tuple* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_1411fcc70

// @f4 0x1411fcd60
namespace f4m_1411fcd60 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1411fcd60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1411fcd60Functor& functor, uint32_t count, uint32_t itemSize);

class TESWorldSpace;

// src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// A position in a world space.  src: PC_PDB_2019 BGSWorldLocation
struct BGSWorldLocation {
    BGSWorldLocation(const BGSWorldLocation& arLocation) : kLocation(arLocation.kLocation), pWorldSpace(arLocation.pWorldSpace) {}

    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 BSTTuple<BGSWorldLocation,float>
struct Unknown1411fcd60Tuple {
    Unknown1411fcd60Tuple(const Unknown1411fcd60Tuple& arTuple) : first(arTuple.first), second(arTuple.second) {}

    BGSWorldLocation first;
    float second;
};

// A position in the array.
class Unknown1411fcd60Iterator {
public:
    explicit Unknown1411fcd60Iterator(const Unknown1411fcd60Tuple* item) : item(item) {}
    const Unknown1411fcd60Tuple& operator*() const { return *item; }
    Unknown1411fcd60Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1411fcd60Iterator& other) const { return item != other.item; }

    const Unknown1411fcd60Tuple* item;
};

// A BSScrapArray<BSTTuple<BGSWorldLocation,float> >.
class Unknown1411fcd60ScrapArray {
public:
    Unknown1411fcd60Iterator begin() const
    {
        const Unknown1411fcd60Tuple* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown1411fcd60Tuple*>(allocator.data);
        }
        return Unknown1411fcd60Iterator(first);
    }
    Unknown1411fcd60Iterator end() const
    {
        const Unknown1411fcd60Tuple* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown1411fcd60Tuple*>(allocator.data) + base.size;
        }
        return Unknown1411fcd60Iterator(last);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<BSTTuple<BGSWorldLocation,float> > on the heap allocator.
class Unknown1411fcd60Array {
public:

    void InitialReserve(uint32_t count)
    {
        Unknown1411fcd60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(Unknown1411fcd60Tuple));
    }

    void Add(const Unknown1411fcd60Tuple& item)
    {
        Unknown1411fcd60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1411fcd60Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1411fcd60Tuple*>(allocator.data) + index) Unknown1411fcd60Tuple(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x1411fcd60
    Unknown1411fcd60Array* FUN_1411fcd60(const Unknown1411fcd60ScrapArray& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown1411fcd60Array* Unknown1411fcd60Array::FUN_1411fcd60(const Unknown1411fcd60ScrapArray& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_1411fcd60

// @f4 0x1411fcec0
namespace f4m_1411fcec0 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    float x, y, z;
};

template <class T1, class T2, class T3>
struct BSTTuple3
{
    BSTTuple3(T1 a, T2 b, T3 c) : first(a), second(b), third(c) {}

    T1 first;       // 0x00
    T2 second;      // 0x04
    T3 third;       // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    // src: PC_PDB_2019 0x1411fcec0
    template <class A, class B, class C>
    uint32_t Add(A aP0, B aP1, C aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xffffffff)
        {
            T value(aP0, aP1, aP2);
            new ((T*)this->data + index) T(value);
        }
        return index;
    }

    BSTArrayBase base;      // 0x10
};

template uint32_t BSTArray<BSTTuple3<uint32_t, float, NiPoint3>, BSTArrayHeapAllocator>::Add<uint32_t, float, NiPoint3>(uint32_t, float, NiPoint3);
}   // namespace f4m_1411fcec0

// @f4 0x1411fcf60
namespace f4m_1411fcf60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    uint8_t pad0[0x2b];
    unsigned char m2b;
    uint8_t pad2c[0x4];
    int m30;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c496c8;
extern unsigned char DAT_142c49db8[];
int FUN_141b10d80(void*, void*, int, int);
void* FUN_142488de0(void*, void*);
void FUN_1424891c0(void*);

unsigned int FUN_1411fcf60(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned int result = FUN_141b10d80(&apArg1->m18, &tmp, value, 0x38);
    tmp.m0 = &DAT_142c496c8;
    if (result != -1)
    {
        void* result2 = FUN_142488de0(tmp2, apArg2);
        void* value6 = (uint8_t*)apArg1->m8 + ((__int64)result * 0x38);
        if (value6 != 0)
        {
            Object2* value4 = (Object2*)value6;
            FUN_142488de0(value6, result2);
            value4->m30 = 0x7f7fffff;
            (&value4->m2b)[0] &= -4;
        }
        FUN_1424891c0(result2);
    }
    FUN_1424891c0(apArg2);
    return result;
}
}   // namespace f4m_1411fcf60
