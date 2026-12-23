// src/f4staging/f4blk_1406e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x1406e5650
namespace f4m_1406e5650 {
class AIProcess;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class Actor;
class ActorState;
class TESObjectREFR;
class BGSProcedureHover;

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const __m128 DAT_142c4a520;
extern const NiPoint3 DAT_1438487e0;

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& pos) : x(pos.x), y(pos.y), z(pos.z) {}
    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A difference;
        _mm_store_ps(&difference.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return difference;
    }
    float Length() const {
        __m128 point = _mm_load_ps(&x);
        __m128 square = _mm_mul_ps(point, point);
        __m128 yz = _mm_shuffle_ps(square, square, _MM_SHUFFLE(1, 2, 1, 2));
        square = _mm_add_ss(square, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        square = _mm_add_ss(square, yz);
        square = _mm_shuffle_ps(square, square, 0);
        __m128 root = _mm_sqrt_ps(square);
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(root, DAT_142c4a520), root));
    }
    float x, y, z, w;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}
    Handle handle;
};

struct BSIntrusiveRefCounted {
    void IncRef() { _InterlockedIncrement(&refCount); }
    bool DecRef() { return _InterlockedDecrement(&refCount) == 0; }
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* pointer) {
        if (pointer) {
            pointer->IncRef();
        }
    }
    template <class T> static void Release(T* pointer) {
        if (pointer && pointer->DecRef()) {
            delete pointer;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(T* value) : pointer(value) { RefCount::Acquire(pointer); }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pointer(rhs.pointer) { RefCount::Acquire(pointer); }
    ~BSTSmartPointer() { RefCount::Release(pointer); }
    T* get() const { return pointer; }
    bool operator==(const BSTSmartPointer& rhs) const { return pointer == rhs.pointer; }
    T* operator->() const { return pointer; }
    template <class U>
    const BSTSmartPointer& operator=(const BSTSmartPointer<U, RefCount>& rhs) {
        T* previous = pointer;
        T* value = rhs.get();
        RefCount::Acquire(value);
        pointer = value;
        RefCount::Release(previous);
        return *this;
    }
private:
    BSTSmartPointer& operator=(const BSTSmartPointer&);
    T* pointer;
};

struct BSPathingFaceTarget {
    enum Mode { kNone, kAngle, kPoint, kDirection };
    explicit BSPathingFaceTarget(float heading)
        : mode(kAngle), point(DAT_1438487e0), angle(heading), tolerance(0.0f), maxTolerance(0.0f) {}
    Mode mode;
    NiPoint3 point;
    float angle;
    float tolerance;
    float maxTolerance;
};

class BSPathingGoal {
public:
    void SetFaceTarget(const BSPathingFaceTarget& target);
    char goalData[0x40];
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    char requestData[0x3c];
    BSPathingGoal goal;
    char pathData[0xb8];
};

class PathingRequest : public BSPathingRequest {};

class PathingRequestFly : public PathingRequest {
public:
    BSPointerHandle<TESObjectREFR> actorHandle;
    char flightData[0x1c];
};

void* AllocateDefaultAlignedBytes(size_t size);

class PathingRequestFlyHover : public PathingRequestFly {
public:
    PathingRequestFlyHover();
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    char hoverData[0x28];
};
static_assert(sizeof(PathingRequestFlyHover) == 0x188, "Hover path request size");

extern const BSFixedString DAT_146594838;

class IMovementQueryPathingState {
public:
    enum REQUEST_QUERY_RESULT { kNo, kYes, kUnknown };
    virtual ~IMovementQueryPathingState();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& request) const = 0;
    virtual void ReservedRequestQuery() = 0;
    virtual REQUEST_QUERY_RESULT IsRequestComplete(const BSTSmartPointer<BSPathingRequest>& request) const = 0;
    virtual REQUEST_QUERY_RESULT CanRetryRequest(const BSTSmartPointer<BSPathingRequest>& request) const = 0;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void ReservedControllerSlot1() = 0;
    virtual void ReservedControllerSlot2() = 0;
    virtual void* GetInterface(const BSFixedString& interfaceName) = 0;
};

class MovementControllerAI : public BSIntrusiveRefCounted, public IMovementControllerRegisterInterface {};

class MovementControllerNPC : public MovementControllerAI {};

struct ActorReferenceVTable {
    void* precedingMethods[0x7c8 / sizeof(void*)];
    void (*InitiateGetUpPackage)(Actor* actor);
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    const ActorReferenceVTable* referenceVTable;
    char referenceData[0xc8];
    NiPoint3A position;
    char extraReferenceData[0x38];
};

enum FLY_STATE { kGrounded = 0, kCruising = 2, kHovering = 3, kPerched = 5 };
struct ActorStateVTable {
    void* precedingMethods[0x100 / sizeof(void*)];
    bool (*IsHovering)(const ActorState* state);
};

class ActorState {
public:
    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(flyState); }
    const ActorStateVTable* vtable;
    unsigned movementState : 14;
    unsigned flyState : 3;
    unsigned otherState : 15;
    unsigned combatState;
};

class Actor : public TESObjectREFR {
public:
    bool CanFly() const;
    bool IsMidAction();
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& request, const NiPoint3& position,
                      TESObjectCELL* cell, TESWorldSpace* world, float radius,
                      BSPathingAvoidNodeArray* avoidNodes, bool useCurrentPath);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& request);

    void InitiateGetUpPackage() { referenceVTable->InitiateGetUpPackage(this); }
    char referenceTail[8];
    ActorState actorState;
    char actorData[0x1c8];
    AIProcess* currentProcess;
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void ReservedLocationSlot1() = 0;
    virtual void ReservedLocationSlot2() = 0;
    virtual void ReservedLocationSlot3() = 0;
    virtual void ReservedLocationSlot4() = 0;
    virtual bool IsRefAt(TESObjectREFR* ref) const = 0;
    virtual float GetAngleZ() const = 0;
    virtual const NiPoint3& GetPosition() const = 0;
    virtual TESObjectCELL* GetCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual void ReservedLocationSlot10() = 0;
    virtual float GetRadius() const = 0;
    virtual void ReservedLocationSlot12() = 0;
    virtual void ReservedLocationSlot13() = 0;
    virtual void ReservedLocationSlot14() = 0;
    virtual void ReservedLocationSlot15() = 0;
    virtual void ReservedLocationSlot16() = 0;
    virtual bool HasPosition() const = 0;
};

class BGSProcedureHoverExecState {
public:
    void* vtable;
    const IAIWorldLocation* location;
    BSTSmartPointer<PathingRequest> activeRequest;
};

class BGSPackageDataList;
struct BGSProcessData {
    Actor* actor;
    void* package;
    BGSPackageDataList* customData;
};

void* PackageDataArray_GetAt_1406c09e0(void* data, unsigned index, void* customData);

class BGSProcessContext {
public:
    void SetNodeSucceeded();
    BGSPackageDataList* GetCustomData() const { return processData->customData; }
    BGSProcessData* processData;
    BGSProcedureHoverExecState* execState;
};

struct BGSProcedureHoverVTable {
    void* precedingMethods[0x48 / sizeof(void*)];
    void (*UpdateExecState)(const BGSProcedureHover* procedure, BGSProcessContext& context);
};

struct BGSPackageDataFloat;

struct PackageDataArray {
    const BGSPackageDataFloat* GetFloat(unsigned index, BGSPackageDataList* customData) const {
        return static_cast<const BGSPackageDataFloat*>(PackageDataArray_GetAt_1406c09e0(
            const_cast<PackageDataArray*>(this), index, customData));
    }
    void* data;
    char indexData[0x10];
    bool usesUniqueIDs;
};
struct BGSPackageDataFloat {
    char packageData[0x10];
    float value;
};

class BGSProcedureHover {
protected:
    void ProcessHigh(BGSProcessContext& context) const;
    const BGSProcedureHoverVTable* vtable;
    PackageDataArray params;
};

class BGSAIOperationsMeter {
public:
    void LogPathing();
};
extern BGSAIOperationsMeter* DAT_145a01710;
extern __declspec(thread) unsigned DAT_146a8c9c0;

class ScopedPathingCategory {
public:
    explicit ScopedPathingCategory(unsigned category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    ~ScopedPathingCategory() { DAT_146a8c9c0 = previous; }
private:
    unsigned previous;
};

extern "C" void FUN_1406e63c0(Actor* actor);

// src: PC_PDB_2019 0x1406e5650
void BGSProcedureHover::ProcessHigh(BGSProcessContext& context) const {
    Actor* actor = context.processData->actor;
    BGSProcedureHoverExecState* state = context.execState;
    if (!actor->currentProcess) {
        return;
    }
    vtable->UpdateExecState(this, context);
    if (!actor->CanFly()) {
        return;
    }
    const ActorState& actorState = actor->actorState;
    FLY_STATE flight = actorState.GetFlyState();
    if (flight == kGrounded || flight == kPerched) {
        actor->InitiateGetUpPackage();
        return;
    }

    const IAIWorldLocation* location = state->location;
    NiPoint3 position = location->GetPosition();
    bool hasPosition = location->HasPosition();
    const BGSPackageDataFloat* height = params.GetFloat(1, context.GetCustomData());
    const float altitude = hasPosition && height ? height->value : 0.0f;
    const ActorStateVTable* stateMethods = actorState.vtable;
    position.z += altitude;

    bool atGoal;
    if (stateMethods->IsHovering(&actorState) &&
        (hasPosition ? (actor->position - NiPoint3A(position)).Length() <= location->GetRadius()
                     : location->IsRefAt(actor))) {
        atGoal = true;
    } else {
        atGoal = false;
    }
    bool checkGoal = true;
    if (state->activeRequest.get()) {
        BSTSmartPointer<MovementControllerNPC> controller = actor->QMovementControllerNPC();
        if (controller == BSTSmartPointer<MovementControllerNPC>()) {
            goto checkHoverGoal;
        }

        IMovementQueryPathingState* query =
            static_cast<IMovementQueryPathingState*>(controller->GetInterface(DAT_146594838));
        if (query) {
            BSTSmartPointer<BSPathingRequest> currentRequest;
            query->GetCurrentRequest(currentRequest);
            if (currentRequest.get() && state->activeRequest.get() == currentRequest.get()) {
                if (query->IsRequestComplete(currentRequest) == IMovementQueryPathingState::kYes) {
                    checkGoal = false;
                    if (atGoal) {
                        context.SetNodeSucceeded();
                    }
                } else {
                    checkGoal = query->CanRetryRequest(currentRequest) == IMovementQueryPathingState::kYes;
                }
            }
        }
    }

checkHoverGoal:
    if (!checkGoal || actor->IsMidAction()) {
        return;
    }
    if (atGoal) {
        context.SetNodeSucceeded();
        return;
    }

    ScopedPathingCategory category(0x4a);
    DAT_145a01710->LogPathing();
    if (actor->actorState.GetFlyState() != kCruising) {
        actor->InitiateGetUpPackage();
        return;
    }

    BSTSmartPointer<PathingRequestFlyHover> request = new PathingRequestFlyHover;
    actor->BuildRequest(request.get(), position, location->GetCell(), location->GetWorldSpace(),
                        location->GetRadius(), nullptr, false);
    request->actorHandle = actor->GetHandle();
    BSPathingFaceTarget faceTarget(location->GetAngleZ());
    request->goal.SetFaceTarget(faceTarget);
    if (actor->SetPathfindingGoal(request.get())) {
        state->activeRequest = request;
    }
    FUN_1406e63c0(actor);
}
}   // namespace f4m_1406e5650

// @f4 0x1406e5b20
namespace f4m_1406e5b20 {
class AIProcess;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class TESObjectREFR;
class BGSProcessContext;
class CustomActorPackageData;

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    float x;
    float y;
    float z;
};

extern const __m128 DAT_142c4a520;
extern const NiPoint3 DAT_1438487e0;

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A difference;
        _mm_store_ps(&difference.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return difference;
    }

    float Length() const {
        const __m128 point = _mm_load_ps(&x);
        __m128 squared = _mm_mul_ps(point, point);
        __m128 components = _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(1, 2, 1, 2));
        squared = _mm_add_ss(squared, components);
        components = _mm_shuffle_ps(components, components, _MM_SHUFFLE(1, 1, 1, 1));
        squared = _mm_add_ss(squared, components);
        const __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0));
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length));
    }

    float x;
    float y;
    float z;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}

    Handle handle;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* pointer) {
        if (pointer) {
            _InterlockedIncrement(&pointer->refCount);
        }
    }

    template <class T> static void Release(T* pointer) {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0) {
            delete pointer;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(T* value) : pointer(value) { RefCount::Acquire(pointer); }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pointer(rhs.pointer) {
        RefCount::Acquire(rhs.pointer);
    }
    ~BSTSmartPointer() { RefCount::Release(pointer); }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    const BSTSmartPointer& operator=(T* value);

private:
    T* pointer;
};

struct BSPathingFaceTarget {
    enum Mode { kNone, kAngle };

    explicit BSPathingFaceTarget(float heading)
        : mode(kAngle), point(DAT_1438487e0), angle(heading), tolerance(0.0f), maxTolerance(0.0f) {}

    Mode mode;
    NiPoint3 point;
    float angle;
    float tolerance;
    float maxTolerance;
};

class BSPathingGoal {
public:
    void SetFaceTarget(const BSPathingFaceTarget& target);

    char goalData[0x40];
};

class PathingRequest {
public:
    virtual ~PathingRequest();

    long refCount;
    char requestData[0x3c];
};

class BSPathingRequest : public PathingRequest {
public:
    BSPathingGoal goal;
    char pathingData[0xb0];
};

class PathingRequestFly : public BSPathingRequest {
public:
    char flightData[8];
    BSPointerHandle<TESObjectREFR> actorHandle;
    char flightTail[0xc];
};

void* AllocateDefaultAlignedBytes(size_t size);

class PathingRequestFlyHover : public PathingRequestFly {
public:
    PathingRequestFlyHover();
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }

    char hoverData[0x20];
    BSTArrayHeapAllocator hoverLocations;
    BSTArrayBase hoverLocationCount;
};

static_assert(sizeof(PathingRequestFlyHover) == 0x188, "Hover path request size");

extern const BSFixedString DAT_146594838; // src: STRING "IMovementQueryPathingState"

class IMovementQueryPathingState {
public:
    enum REQUEST_QUERY_RESULT { kNo, kYes, kUnknown };

    virtual ~IMovementQueryPathingState();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& request) const = 0;
    virtual void ReservedRequestQuery() = 0;
    virtual REQUEST_QUERY_RESULT IsRequestComplete(const BSTSmartPointer<BSPathingRequest>& request) const = 0;
    virtual REQUEST_QUERY_RESULT IsRequestFailed(const BSTSmartPointer<BSPathingRequest>& request) const = 0;
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void ReservedControllerSlot1() = 0;
    virtual void ReservedControllerSlot2() = 0;
    virtual void* GetInterface(const BSFixedString& interfaceName) = 0;

    long refCount;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    char referenceData[0xd0];
    NiPoint3A position;
    char referenceTail[0x40];
};

enum FLY_STATE { kCruising = 2, kHovering = 3 };

class ActorState {
public:
    enum { kFlyStateShift = 14, kFlyStateMask = 7u << kFlyStateShift };

    void* vtable;
    uint32_t stateBits;
    unsigned secondaryState;
};

class Actor : public TESObjectREFR {
public:
    bool CanFly() const;
    bool SetFlyState(FLY_STATE state);
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& request, const NiPoint3& position,
        TESObjectCELL* cell, TESWorldSpace* world, float radius, BSPathingAvoidNodeArray* avoidNodes, bool useCurrentPath);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& request);

    char referenceTail[8];
    ActorState actorState;
    char actorData[0x1c8];
    AIProcess* currentProcess;
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void ReservedLocationSlot1() = 0;
    virtual void ReservedLocationSlot2() = 0;
    virtual void ReservedLocationSlot3() = 0;
    virtual void ReservedLocationSlot4() = 0;
    virtual bool IsRefAt(TESObjectREFR* ref) const = 0;
    virtual float GetAngleZ() const = 0;
    virtual const NiPoint3& GetPosition() const = 0;
    virtual TESObjectCELL* GetCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual void ReservedLocationSlot10() = 0;
    virtual float GetRadius() const = 0;
    virtual void ReservedLocationSlot12() = 0;
    virtual void ReservedLocationSlot13() = 0;
    virtual void ReservedLocationSlot14() = 0;
    virtual void ReservedLocationSlot15() = 0;
    virtual void ReservedLocationSlot16() = 0;
    virtual bool HasPosition() const = 0;
};

class BGSProcedureHoverExecState {
public:
    void* vtable;
    const IAIWorldLocation* location;
    BSTSmartPointer<PathingRequest> activeRequest;
};

struct BGSProcessData {
    Actor* actor;
    void* package;
    CustomActorPackageData* customData;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();

    BGSProcessData* processData;
    BGSProcedureHoverExecState* execState;
};

struct BGSPackageDataFloat {
    char packageData[0x10];
    float value;
};

void* PackageDataArray_GetAt_1406c09e0(void* data, unsigned index, void* customData);

struct PackageDataArray {
    const BGSPackageDataFloat* GetFloat(unsigned index, CustomActorPackageData* customData) const {
        return static_cast<const BGSPackageDataFloat*>(
            PackageDataArray_GetAt_1406c09e0(const_cast<PackageDataArray*>(this), index, customData));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

class BGSProcedureBase {
protected:
    virtual ~BGSProcedureBase();
    virtual void ReservedProcedureSlot1() = 0;
    virtual void ReservedProcedureSlot2() = 0;
    virtual void ReservedProcedureSlot3() = 0;
    virtual void ReservedProcedureSlot4() = 0;
    virtual void ReservedProcedureSlot5() = 0;
    virtual void ReservedProcedureSlot6() = 0;
    virtual void ReservedProcedureSlot7() = 0;
    virtual void ReservedProcedureSlot8() = 0;
    virtual void UpdateExecState(BGSProcessContext& context) const = 0;

    PackageDataArray params;
};

class BGSProcedureHover : public BGSProcedureBase {
protected:
    void ProcessLow(BGSProcessContext& context) const;
};

enum PathingCategory { kPackagePathing = 0x4a };
extern __declspec(thread) PathingCategory DAT_146a8c9c0;

class ScopedPathingCategory {
public:
    explicit ScopedPathingCategory(PathingCategory category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    ~ScopedPathingCategory() { DAT_146a8c9c0 = previous; }

private:
    PathingCategory previous;
};

extern "C" void FUN_1406e63c0(Actor* actor);

// src: shared symbol map, BGSProcedureHover::ProcessLow
void BGSProcedureHover::ProcessLow(BGSProcessContext& context) const {
    Actor* actor = context.processData->actor;
    BGSProcedureHoverExecState* state = context.execState;
    if (!actor->currentProcess) {
        return;
    }
    UpdateExecState(context);
    if (!actor->CanFly()) {
        return;
    }

    const IAIWorldLocation* location = state->location;
    NiPoint3 position = location->GetPosition();
    const bool hasPosition = location->HasPosition();
    const BGSPackageDataFloat* height = params.GetFloat(1, context.processData->customData);
    const float altitude = hasPosition && height ? height->value : 0.0f;
    const float baseZ = position.z;
    const uint32_t stateBits = actor->actorState.stateBits;
    position.z = baseZ + altitude;
    const bool hovering = (stateBits & ActorState::kFlyStateMask) == (kHovering << ActorState::kFlyStateShift);

    const bool atGoal = hovering &&
        (hasPosition ? (actor->position - NiPoint3A(position)).Length() <= location->GetRadius()
                     : location->IsRefAt(actor));

    bool needsRequest = true;
    if (state->activeRequest.get()) {
        const BSTSmartPointer<MovementControllerNPC> controller = actor->QMovementControllerNPC();
        if (controller.get()) {
            const IMovementQueryPathingState* query =
                static_cast<IMovementQueryPathingState*>(controller->GetInterface(DAT_146594838));
            if (query) {
                BSTSmartPointer<BSPathingRequest> currentRequest;
                query->GetCurrentRequest(currentRequest);
                if (currentRequest.get() && state->activeRequest.get() == currentRequest.get()) {
                    if (query->IsRequestComplete(currentRequest) == IMovementQueryPathingState::kYes) {
                        needsRequest = false;
                        if (atGoal) {
                            context.SetNodeSucceeded();
                        }
                    } else {
                        needsRequest = query->IsRequestFailed(currentRequest) == IMovementQueryPathingState::kYes;
                    }
                }
            }
        }
    }
    if (!needsRequest) {
        return;
    }
    if (atGoal) {
        context.SetNodeSucceeded();
        return;
    }

    ScopedPathingCategory category(kPackagePathing);
    actor->SetFlyState(kCruising);
    const BSTSmartPointer<PathingRequestFlyHover> request = new PathingRequestFlyHover;
    actor->BuildRequest(request.get(), position, location->GetCell(), location->GetWorldSpace(),
        location->GetRadius(), nullptr, false);
    request->actorHandle = actor->GetHandle();
    const BSPathingFaceTarget faceTarget(location->GetAngleZ());
    request->goal.SetFaceTarget(faceTarget);
    if (actor->SetPathfindingGoal(request.get())) {
        state->activeRequest = request.get();
    }
    FUN_1406e63c0(actor);
}
}   // namespace f4m_1406e5b20
