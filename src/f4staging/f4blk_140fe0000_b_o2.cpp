// src/f4staging/f4blk_140fe0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <atomic>

// @f4 0x140feb080
namespace f4m_140feb080 {
struct CameraNode;
void FUN_1402bfcd0(CameraNode* node);
void FUN_1412be320(const char* eventName);

struct VATSCamera
{
    char cameraState[0x38];
    CameraNode* focusNode;
    CameraNode* trackingNode;
    char trackingState[0x24];
    bool tracking;
    char transitionState[0x1c];
    bool playingExitCue;

    void FUN_140feb080();
};

void FUN_140febbd0(VATSCamera* camera);

inline void ClearCameraNode(CameraNode*& node)
{
    if (CameraNode* previous = node)
    {
        node = 0;
        FUN_1402bfcd0(previous);
    }
}

void VATSCamera::FUN_140feb080()
{
    if (playingExitCue)
    {
        playingExitCue = false;
        FUN_1412be320("UIVATSCameraOut");
    }

    tracking = false;
    ClearCameraNode(focusNode);
    ClearCameraNode(trackingNode);
    FUN_140febbd0(this);
    FUN_1402bfcd0(trackingNode);
    return FUN_1402bfcd0(focusNode);
}
}   // namespace f4m_140feb080

// @f4 0x140feb3b0
namespace f4m_140feb3b0 {
extern "C" float FUN_140fbf390(void** arg);
extern "C" float FUN_140d8cd20(void* object, float value);

// The target recorded by the argument; its type tag sits at 0x08.  src: reasoned name
struct TargetEntry {
    char pad00[8];
    uint32_t type;  // 0x08
};

// The accumulator: a target pointer, a matching tag and a running float.  src: reasoned name
struct MatchCounter {
    void* target;    // 0x00
    uint32_t type;   // 0x08
    float total;     // 0x0c
};

// Adds the sampled value to the running total when the target's tag matches.  src: reasoned name
int32_t MatchCounter_Sample(MatchCounter* self, void** arg)
{
    TargetEntry* entry = (TargetEntry*)*arg;
    if (entry != NULL && entry->type == self->type) {
        float value = FUN_140fbf390(arg);
        self->total += FUN_140d8cd20(self->target, value);
    }
    return 1;
}
}   // namespace f4m_140feb3b0

// @f4 0x140feb6c0
namespace f4m_140feb6c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct TESDeathEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESDeathEvent@@@@)
template <>
class BSTEventSink<TESDeathEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESDeathEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESDeathEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESDeathEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb6c0

// @f4 0x140feb710
namespace f4m_140feb710 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ProjectileBeginUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VProjectileBeginUpdateEvent@@@@)
template <>
class BSTEventSink<ProjectileBeginUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ProjectileBeginUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ProjectileBeginUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ProjectileBeginUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb710

// @f4 0x140feb760
namespace f4m_140feb760 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_14275ff40 {
    void* member;  // 00
};
void FUN_1402bfcd0(void* member);

// Destroys the object (FUN_1402bfcd0 on its member), freeing it on the engine heap when flags bit 0 is set.
Object_14275ff40* FUN_140feb760(Object_14275ff40* object, uint32_t flags)
{
    FUN_1402bfcd0(object->member);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb760

// @f4 0x140feb7c0
namespace f4m_140feb7c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIValidateGoalFunctor@@)
class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IValidateGoalFunctor() {}
};

// src: RTTI (slot 0 of IValidateGoalFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IValidateGoalFunctor* object, unsigned int flags)
{
    object->IValidateGoalFunctor::~IValidateGoalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb7c0

// @f4 0x140feb810
namespace f4m_140feb810 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class VATS;

void FUN_140fdfd00(VATS* object);  // VATS's destructor

// src: RTTI (slot 0 of VATS's vtable, .?AVVATS@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VATS* object, unsigned int flags)
{
    FUN_140fdfd00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb810

// @f4 0x140feb870
namespace f4m_140feb870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIValidateGoalFunctor@@)
class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IValidateGoalFunctor() {}
};

// src: RTTI (.?AVValidateStrangerLineOfSightGoalToOriginFunctor@VATSUtils@@)
namespace VATSUtils {
    class ValidateStrangerLineOfSightGoalToOriginFunctor : public IValidateGoalFunctor {
    public:
        virtual ~ValidateStrangerLineOfSightGoalToOriginFunctor() {}
    };
}

// src: RTTI (slot 0 of VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor* object, unsigned int flags)
{
    object->VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor::~ValidateStrangerLineOfSightGoalToOriginFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb870

// @f4 0x140feb8d0
namespace f4m_140feb8d0 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140feb8d0(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_140feb8d0(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_140feb8d0

// @f4 0x140feb930
namespace f4m_140feb930 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkVATSCommand* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkVATSCommandPtrArray::Add(BSTEventSinkVATSCommand* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkVATSCommand*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkVATSCommand**>(data)[index]) BSTEventSinkVATSCommand*(item);
    }
    return index;
}
}   // namespace f4m_140feb930

// @f4 0x140feb990
namespace f4m_140feb990 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class VATSCommand : public BSIntrusiveRefCounted {
};

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;

// BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct VATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const VATSCommandPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t VATSCommandPtrArray::Add(const VATSCommandPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(VATSCommandPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<VATSCommandPtr*>(data)[index]) VATSCommandPtr(item);
    }
    return index;
}
}   // namespace f4m_140feb990

// @f4 0x140feba00
namespace f4m_140feba00 {
void* FUN_140f1be20(void*, void*);

int FUN_140feba00(void* apArg1, void* apArg2)
{
    void* result = FUN_140f1be20(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140feba00

// @f4 0x140feba30
namespace f4m_140feba30 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140feba30(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140feba30

// @f4 0x140feba70
namespace f4m_140feba70 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkVATSCommandPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkVATSCommand*));
}
}   // namespace f4m_140feba70

// @f4 0x140febab0
namespace f4m_140febab0 {
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140febab0

// @f4 0x140febaf0
namespace f4m_140febaf0 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkVATSEvents_ModeChangePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140febaf0

// @f4 0x140febb20
namespace f4m_140febb20 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkVATSCommandPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140febb20

// @f4 0x140febb50
namespace f4m_140febb50 {
// FUN_140febb50: empties a heap array: when it has a buffer, destroys its elements (FUN_140febcb0 over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void FUN_140febb50(bool release);
    void FUN_140febcb0(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::FUN_140febb50(bool release)
{
    if (allocator.data)
    {
        FUN_140febcb0(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140febb50

// @f4 0x140febb90
namespace f4m_140febb90 {
extern "C" void FUN_1404a3510(void* ptr);

extern "C" void FUN_140febb90(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x18);
    if (ptr != nullptr) {
        FUN_1404a3510(ptr);
    }
    *reinterpret_cast<uint32_t*>(p + 0x50) = 0xBF800000U;
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x48) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x54) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x5C) = 0;
}
}   // namespace f4m_140febb90

// @f4 0x140febbd0
namespace f4m_140febbd0 {
class BGSCameraPath;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;
class VATSCommand;
template <class T> class BSSimpleList;

class BGSCameraShot
{
public:
    enum CAM_ACTION { };
    void FreeCamera() throw();
};

class ImageSpaceModifierInstance
{
public:
    static void Stop(ImageSpaceModifierInstance* apInstance) throw();
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {};
class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstance {};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

extern NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

template <class T>
class BSTSmartPointer_140febbd0
{
public:
    T* pObject;
};

class VATSCameraContext
{
public:
    void ClearContext();

    BGSCameraPath* pForceCameraPath;                        // 0x00
    BGSCameraPath* pCameraPath;                             // 0x08
    BSSimpleList<BGSCameraShot*>* pCameraList;              // 0x10
    BGSCameraShot* pCamera;                                 // 0x18
    ImageSpaceModifierInstanceForm* pImagespaceMod;         // 0x20
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod; // 0x28
    BGSCameraShot::CAM_ACTION eCameraAction;                // 0x30
    BSTSmartPointer_140febbd0<VATSCommand> spCameraCommand; // 0x38
    BSTSmartPointer_140febbd0<VATSCommand> spPreviousCommand; // 0x40
    float fCameraTimer;                                     // 0x48
    float fCameraMinTimer;                                  // 0x4c
    float fDynamicCamCutTime;                               // 0x50
    float fDynamicCamShotTimer;                             // 0x54
    float fDynamicCamActionTime;                            // 0x58
    float fDynamicCamIntroTime;                             // 0x5c
    float fDynamicCamOutroTime;                             // 0x60
    float fNextHitFrameSec;                                 // 0x64
    bool bAdvanceCameraShot;                                // 0x68
    bool bHasFollowCamera;                                  // 0x69
    bool bHasHitCamera;                                     // 0x6a
    bool bDynamicCameraTimes;                               // 0x6b
    bool bCalculateHitFrame;                                // 0x6c
    bool bForce1stPerson;                                   // 0x6d
    bool bCameraPathFinished;                               // 0x6e
    NiPoint3 DollyStartingPos;                              // 0x70
    float fDollyStartTime;                                  // 0x7c
    float fDollyPercentage;                                 // 0x80
    float fDollyTime;                                       // 0x84
    bool bDollyToNewPos;                                    // 0x88
    bool bPlayCameraZoomSounds;                             // 0x89
};

// src: PC_PDB_2019 0x140febbd0
void VATSCameraContext::ClearContext()
{
    DollyStartingPos = DAT_145c08da0;
    fDollyStartTime = -1.0f;
    fDollyPercentage = 0.0f;
    fDollyTime = 0.0f;
    bDollyToNewPos = false;
    bPlayCameraZoomSounds = false;
    if (pCamera)
        pCamera->FreeCamera();
    pCamera = 0;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    fDynamicCamCutTime = -1.0f;
    fDynamicCamShotTimer = 0.0f;
    fDynamicCamActionTime = 0.0f;
    fDynamicCamIntroTime = 0.0f;
    fDynamicCamOutroTime = 0.0f;
    pCameraPath = 0;
    pCameraList = 0;
    fNextHitFrameSec = 3.402823466e+38f;
    bAdvanceCameraShot = false;
    bHasFollowCamera = false;
    bHasHitCamera = false;
    bDynamicCameraTimes = false;
    bCameraPathFinished = true;
    eCameraAction = (BGSCameraShot::CAM_ACTION)0;
    if (pImagespaceMod)
        ImageSpaceModifierInstance::Stop(pImagespaceMod);
    pImagespaceMod = 0;
    if (pTransitionImagespaceMod)
        ImageSpaceModifierInstance::Stop(pTransitionImagespaceMod);
    pTransitionImagespaceMod = 0;
}
}   // namespace f4m_140febbd0

// @f4 0x140febc90
namespace f4m_140febc90 {
// Does nothing (an empty override or callback).
void FUN_140febc90()
{
}
}   // namespace f4m_140febc90

// @f4 0x140febca0
namespace f4m_140febca0 {
// Does nothing (an empty override or callback).
void FUN_140febca0()
{
}
}   // namespace f4m_140febca0

// @f4 0x140febcb0
namespace f4m_140febcb0 {
class VATSCommand;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    T* pPointee;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

struct RefCountedHandle_140febcb0
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;
};

struct HitData_140febcb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

class VATSCommand
{
public:
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    RefCountedHandle_140febcb0* handle;
    uint64_t unk18;
    HitData_140febcb0 hitData;
    VATSCommand* self;
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

extern "C" void FUN_140fbfd40(HitData_140febcb0* hitData);
extern "C" void FUN_140fbdef0(HitData_140febcb0* hitData);
extern "C" void FUN_141b0f450(uint64_t* heap, int* state);
extern "C" void FUN_141b0f2e0(uint64_t* heap, void* object, int mode);

// src: PC_PDB_2019 0x140febcb0
void BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> item_t;
    item_t* item = reinterpret_cast<item_t*>(this->data) + aiStartIndex;
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            VATSCommand* object = item->pPointee;

            if (object)
            {
                if (object->refCount == 2 && object->self == object)
                    FUN_140fbfd40(&object->hitData);

                long count0 = _InterlockedDecrement(&object->refCount);
                if (count0 == 0)
                {
                    FUN_140fbdef0(&object->hitData);

                    RefCountedHandle_140febcb0* handle = object->handle;
                    if (handle)
                    {
                        if (_InterlockedDecrement(&handle->refCount) == 0)
                            handle->DeleteThis();
                    }

                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
                }
            }

            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140febcb0

// @f4 0x140febd60
namespace f4m_140febd60 {
extern "C" void FUN_1412be320(const char* name);
extern "C" void FUN_1402bfcd0(void* ptr);
extern "C" void FUN_140febbd0(void* self);

struct Cls_140febd60 {
    uint8_t unk00[0x38];
    void* unk38;
    void* unk40;
    uint8_t unk48[0x24];
    uint8_t unk6c;
    uint8_t unk6d;
    uint8_t unk6e[0x1b];
    uint8_t unk89;
};

extern "C" void FUN_140febd60(Cls_140febd60* self)
{
    if (self->unk89 != 0) {
        self->unk89 = 0;
        FUN_1412be320("UIVATSCameraOut");
    }
    self->unk6c = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* p38 = self->unk38;
    if (p38 != nullptr) {
        self->unk38 = nullptr;
        FUN_1402bfcd0(p38);
    }
    void* p40 = self->unk40;
    if (p40 != nullptr) {
        self->unk40 = nullptr;
        FUN_1402bfcd0(p40);
    }
    FUN_140febbd0(self);
    self->unk6d = 0;
}
}   // namespace f4m_140febd60
