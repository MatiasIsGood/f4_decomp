// src/f4staging/f4blk_1407a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <algorithm>
#include <type_traits>

// @f4 0x1407a1010
namespace f4m_1407a1010 {
extern "C" void* FUN_142489a50(void* self);

struct Cls_1407a1010 {
    uint8_t unk00[0x10];
};

struct RefCounted_1407a1010 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_1407a1010(Cls_1407a1010* self, void* a2, float a3, void* a4)
{
    void* r = FUN_142489a50(&self->unk00[0x10]);
    RefCounted_1407a1010* rbx = *reinterpret_cast<RefCounted_1407a1010**>(r);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    void* local = nullptr;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    reinterpret_cast<void(*)(void*, void**)>(vtbl[6])(rbx, &local);
    void* rcx = local;
    void** vtbl2 = *reinterpret_cast<void***>(rcx);
    bool result = reinterpret_cast<bool(*)(void*, void*, float, void*)>(vtbl2[2])(rcx, a2, a3, a4);
    RefCounted_1407a1010* rcx2 = static_cast<RefCounted_1407a1010*>(local);
    if (rcx2 != nullptr) {
        if (_InterlockedDecrement(&rcx2->refCount) == 0) {
            void** vtbl3 = *reinterpret_cast<void***>(rcx2);
            reinterpret_cast<void(*)(void*, int)>(vtbl3[3])(rcx2, 1);
        }
    }
    if (_InterlockedDecrement(&rbx->refCount) == 0) {
        void** vtbl4 = *reinterpret_cast<void***>(rbx);
        reinterpret_cast<void(*)(void*, int)>(vtbl4[0])(rbx, 1);
    }
    return result;
}
}   // namespace f4m_1407a1010

// @f4 0x1407a13b0
namespace f4m_1407a13b0 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    NiPoint3& operator=(const NiPoint3& point) {
        x=point.x;
        y=point.y;
        z=point.z;
        return *this;
    }
    float x, y, z;
};
class PathingRequestFly;
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class RefCountPolicy> class BSTSmartPointer {
public:
    T* pPtr;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
namespace PathBuilderFlight {
    void SmoothPositions(const BSTSmartPointer<PathingRequestFly,BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA);
}
// src: PC_PDB_2019 0x1407a13b0
void PathBuilderFlight::SmoothPositions(const BSTSmartPointer<PathingRequestFly,BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA) {
    unsigned int count=arPositionsA.size;
    if (count<=2)
        return;
    const char* request=reinterpret_cast<const char*>(aspRequest.pPtr);
    const NiPoint3 destPos=*reinterpret_cast<const NiPoint3*>(request+0x58);
    const float startHeight=*reinterpret_cast<const float*>(request+0x18);
    if (destPos.z>=startHeight)
        return;
    for (unsigned int index=count-1; index>0; --index) {
        NiPoint3 position=arPositionsA[index];
        const NiPoint3& next=index==arPositionsA.size-1 ? destPos : arPositionsA[index+1];
        if (next.z>position.z) {
            position.z=(next.z+arPositionsA[index-1].z)*0.5f;
            arPositionsA[index]=position;
        }
    }
}
}   // namespace f4m_1407a13b0

// @f4 0x1407a1a70
namespace f4m_1407a1a70 {
struct QueryData {
    uint32_t queryState[28];
};

struct Point3 {
    float x, y, z;
};

struct ShapeQuery;
typedef bool (*ReadShape)(ShapeQuery*, QueryData&);

struct ShapeQuery {
    struct Dispatch {
        void (*baseOperations[10])();
        ReadShape readShape;
    };
    const Dispatch* dispatch;
};

struct ObjectRefCount {
    virtual ~ObjectRefCount();
    virtual void DeleteThis();

    volatile long handleState;

    void Release()
    {
        const long remaining = _InterlockedExchangeAdd(&handleState, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference {
    std::aligned_storage<0x1a, 2>::type formState;
    uint8_t formType;
    ObjectRefCount reference;
};

struct ObjectPtr {
    ObjectReference* object;

    void Release() const { object->reference.Release(); }
};

struct Actor : ObjectReference {
    std::aligned_storage<0xf8, 8>::type actorState;
    ShapeQuery shape;
};

struct QuerySettings {
    virtual ~QuerySettings();
    virtual float GetScale();
};

struct ActorQueryState {
    uint64_t queryState[32];
    QuerySettings* settings;
    uint64_t handleState[7];
    uint32_t actorHandle;
};

struct ActorQuery {
    ActorQueryState* state;
    void FUN_1407a1a70(float& height, float& offset);
};

bool FUN_14000ac90(const uint32_t* handle, ObjectPtr* reference);
float FUN_1424cb760(ShapeQuery*);
float FUN_1424cbc30(ShapeQuery*, float scale);
void FUN_1424cb7b0(ShapeQuery*, const QueryData& data, Point3& result);

void ActorQuery::FUN_1407a1a70(float& height, float& offset)
{
    height = 0.0f;
    offset = 0.0f;
    ObjectPtr reference = { 0 };
    FUN_14000ac90(&state->actorHandle, &reference);
    Actor* actor = 0;
    if (reference.object) {
        ObjectPtr retained = reference;
        QuerySettings* settings = state->settings;
        if (retained.object->formType == 0x41)
            actor = static_cast<Actor*>(retained.object);
        ShapeQuery* shape = &actor->shape;
        const float actorHeight = settings ? FUN_1424cbc30(shape, settings->GetScale())
                                           : FUN_1424cb760(shape);

        QueryData data;
        std::fill_n(data.queryState, 28, 0u);
        const ShapeQuery::Dispatch* dispatch = shape->dispatch;
        height = actorHeight;
        dispatch->readShape(shape, data);
        Point3 point;
        FUN_1424cb7b0(shape, data, point);
        offset = point.z;
        retained.Release();
    }
}
}   // namespace f4m_1407a1a70

// @f4 0x1407a1ba0
namespace f4m_1407a1ba0 {
class TESObjectREFR;
class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface;

template <class Interface>
class BSPointerHandleSmartPointer;

class BSPathingAvoidNodeArray;

template <class T>
class ActorHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }

    T* end() {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }

    template <class Functor>
    void ForEach(Functor&& arFunctor) {
        T* pIter = begin();
        T* pEnd = end();
        for (; pIter != pEnd; ++pIter) {
            T handle = *pIter;
            if (arFunctor(handle) != 1) {
                break;
            }
        }
    }
};

struct ProcessLists {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ActorHandleArray<uint32_t> highActorHandles;
};

struct LandingActorFunctor {
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& ref;
    BSPathingAvoidNodeArray& avoidNodes;

    LandingActorFunctor(
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& arspRef,
        BSPathingAvoidNodeArray& arAvoidNodeA)
        : ref(arspRef), avoidNodes(arAvoidNodeA) {}

    uint32_t operator()(uint32_t& arHandle) const;
};

extern "C" ProcessLists* DAT_1458cee98;
extern "C" uint32_t FUN_1407a1c40(const LandingActorFunctor* apFunctor, uint32_t* apHandle);

inline uint32_t LandingActorFunctor::operator()(uint32_t& arHandle) const {
    return FUN_1407a1c40(this, &arHandle);
}

namespace PathBuilderFlight {
// src: PC_PDB_2019 0x1407a1ba0
void AddAvoidNodesForLandingActors(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& arspRef,
    BSPathingAvoidNodeArray& arAvoidNodeA) {
    ProcessLists* pLists = DAT_1458cee98;
    pLists->highActorHandles.ForEach(LandingActorFunctor(arspRef, arAvoidNodeA));
}
}
}   // namespace f4m_1407a1ba0
