// src/f4staging/f4blk_140f20000_6_o2_mnipoint3a-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140f26960
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140f26960 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PDB 1.10.155
struct MovementAvoidancePriority
{
    uint32_t iPriority;
    uint32_t iTieBreaker;
};

// src: PDB 1.10.155
struct AvoidanceData
{
    NiPoint3 Location;
    NiPoint3 MovementDirection;
    MovementAvoidancePriority Priority;
    uint32_t ActorID;
    float ActorRadius;
    float MovementSpeed;
};

// src: PDB 1.10.155
struct AvoidanceDataArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

namespace
{
// src: PC_PDB_2019 0x140f26960
struct CollectHighActorsAvoidanceData
{
    AvoidanceDataArray* rOutArray;
    bool operator()(ActorHandle& ahActor);
};
} // namespace

// The movement state's virtuals used here, in table order.  // src: PDB 1.10.155
struct MovementStateVirtuals
{
    virtual ~MovementStateVirtuals();
    virtual uint32_t DoGetNumericID();
    virtual void DoGetPathingLocation(void* out);
    virtual void DoGetLocation(NiPoint3* out);
    virtual void DoGetEulerAngles(NiPoint3* out);
    virtual float DoGetMovementSpeed();
    virtual float DoGetAnimationSpeed();
    virtual float DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed(NiPoint3* out);
    virtual void DoGetMovementRotation(NiPoint3* out);
    virtual bool DoGetCurrentMaxSpeeds(void* out);
    virtual float DoGetMovementRadius();
    virtual float DoGetMovementWidth();
    virtual float DoGetMovementLength();
    virtual float DoGetMovementHeight();
};

// The avoidance manager's virtuals, in table order.  // src: PDB 1.10.155
struct AvoidanceManagerVirtuals
{
    virtual ~AvoidanceManagerVirtuals();
    virtual uint32_t GetNClosestActorsWithinRangeOfPoint(const NiPoint3* point, float radius, AvoidanceData* out, uint32_t count);
    virtual void GetAvoidancePriority(uint32_t formID, float height, float speed, MovementAvoidancePriority* out);
};

// Handle reference object layout for releasing a smart pointer.  // src: reasoned
struct HandleObject
{
    virtual ~HandleObject();
    virtual void DeleteThis();
    unsigned int refCount;
};

struct ActorSmartPointer
{
    Actor* m_pObject;
};

// src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c49db8[];
extern const __m128 DAT_142c4a520;
extern float DAT_143798738;
extern unsigned int DAT_145aa4390;
extern AvoidanceManagerVirtuals* DAT_145ad2fc0;

__declspec(noalias) bool FUN_140023740(ActorHandle* handle, ActorSmartPointer* out);
float FUN_140ca6aa0(Actor* actor, NiPoint3* out);
char FUN_140d71c30(Actor* actor);
char FUN_140da8e80(Actor* actor);
bool FUN_140dafcc0(Actor* actor, NiPoint3* out);
void FUN_1424cb200(IMovementState* state, NiPoint3* out, bool headingOnly);

static inline __m128 NormalizeDirection(__m128 direction)
{
    __m128 squared = _mm_mul_ps(direction, direction);
    __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x99);
    squared = _mm_add_ss(squared, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
    squared = _mm_add_ss(squared, shuffled);
    __m128 zero = _mm_setzero_ps();
    squared = _mm_shuffle_ps(squared, squared, 0x00);
    __m128 length = _mm_sqrt_ps(squared);
    __m128 normalized = _mm_div_ps(direction, length);
    __m128 infiniteMask = _mm_cmpneq_ps(length, DAT_142c4a520);
    __m128 nonzeroMask = _mm_cmpneq_ps(length, zero);
    normalized = _mm_and_ps(normalized, nonzeroMask);
    normalized = _mm_and_ps(normalized, infiniteMask);
    return normalized;
}

namespace
{
bool CollectHighActorsAvoidanceData::operator()(ActorHandle& ahActor)
{
    ActorSmartPointer spActor;
    spActor.m_pObject = nullptr;
    FUN_140023740(&ahActor, &spActor);
    Actor* actor = spActor.m_pObject;
    if (actor != nullptr)
    {
        AvoidanceDataArray* outArray = rOutArray;
        uint32_t allocSize = outArray->allocator.capacity;
        ScrapAllocatorFunctor functor;
        functor.vftable = DAT_142c49db8;
        functor.pAllocator = &outArray->allocator;
        uint32_t index = outArray->base.AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), allocSize, sizeof(AvoidanceData));
        functor.vftable = DAT_142c496c8;
        if (index != 0xFFFFFFFFu)
        {
            AvoidanceData* initData = static_cast<AvoidanceData*>(outArray->allocator.data) + index;
            if (initData != nullptr)
            {
                initData->Priority.iPriority = 0xFFFFFFFFu;
                initData->Priority.iTieBreaker = 0;
            }
        }
        MovementStateVirtuals* actorState = reinterpret_cast<MovementStateVirtuals*>(static_cast<ActorState*>(actor));
        uint32_t actorID = actorState->DoGetNumericID();
        float radius = actorState->DoGetMovementRadius();
        float height = actorState->DoGetMovementHeight();
        float speed = actorState->DoGetMovementSpeed();
        AvoidanceData& data = static_cast<AvoidanceData*>(rOutArray->allocator.data)[index];
        data.ActorID = actorID;
        data.Location.x = actor->data.Location.x;
        data.Location.y = actor->data.Location.y;
        (&data.Location.z)[0] = actor->data.Location.z;
        data.ActorRadius = radius;
        data.MovementSpeed = speed;
        FUN_1424cb200(static_cast<ActorState*>(actor), &data.MovementDirection, true);
        MovementAvoidancePriority* priority = &data.Priority;
        AvoidanceManagerVirtuals* manager = DAT_145ad2fc0;
        manager->GetAvoidancePriority(actorID, height, speed, priority);
        if (FUN_140d71c30(actor) != 0)
            data.ActorRadius = FUN_140ca6aa0(actor, &data.Location);
        bool isPlayer = ahActor.iBits == DAT_145aa4390;
        bool expandedRadius = ((actor->uiMoreFlags >> 3) & 1) != 0;
        if (expandedRadius || (isPlayer && FUN_140da8e80(actor) != 0))
        {
            float oldRadius = data.ActorRadius;
            data.ActorRadius *= DAT_143798738;
            float expansion = data.ActorRadius - oldRadius;
            __declspec(align(16)) NiPoint3A offsetVector;
            offsetVector = NiPoint3::ZERO;
            if (!isPlayer)
            {
                ActorSmartPointer spPlayer;
                spPlayer.m_pObject = nullptr;
                FUN_140023740((ActorHandle*)&DAT_145aa4390, &spPlayer);
                Actor* player = spPlayer.m_pObject;
                if (player != nullptr)
                {
                    __m128 delta = _mm_sub_ps(_mm_load_ps(&player->data.Location.x), _mm_load_ps(&actor->data.Location.x));
                    __declspec(align(16)) NiPoint3A deltaTemp;
                    _mm_store_ps(&deltaTemp.x, delta);
                    _mm_store_ps(&offsetVector.x, NormalizeDirection(delta));
                    HandleObject* playerHandle = reinterpret_cast<HandleObject*>(static_cast<BSHandleRefObject*>(player));
                    long oldCount = _InterlockedExchangeAdd(reinterpret_cast<long*>(&playerHandle->refCount), -1);
                    if (((oldCount - 1) & 0x3ff) == 0)
                        playerHandle->DeleteThis();
                    actor = spActor.m_pObject;
                }
            }
            else
            {
                FUN_140dafcc0(actor, &offsetVector);
                _mm_store_ps(&offsetVector.x, NormalizeDirection(_mm_load_ps(&offsetVector.x)));
            }
            __declspec(align(16)) NiPoint3A scaledTemp;
            _mm_store_ps(&scaledTemp.x, _mm_mul_ps(_mm_load_ps(&offsetVector.x), _mm_set1_ps(expansion)));
            NiPoint3 newLocation;
            newLocation.x = data.Location.x + scaledTemp.x;
            newLocation.y = data.Location.y + scaledTemp.y;
            newLocation.z = data.Location.z + scaledTemp.z;
            data.Location.x = newLocation.x;
            data.Location.z = newLocation.z;
            data.Location.y = newLocation.y;
            priority->iPriority = 0xFFFFFFFFu;
            priority->iTieBreaker = (uint32_t)(__int64)height;
        }
        HandleObject* actorHandle = reinterpret_cast<HandleObject*>(static_cast<BSHandleRefObject*>(actor));
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&actorHandle->refCount), -1) - 1) & 0x3ff) == 0)
            actorHandle->DeleteThis();
    }
    return 1;
}
} // namespace
}   // namespace f4m_140f26960
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
