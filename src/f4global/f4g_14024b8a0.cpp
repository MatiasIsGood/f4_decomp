#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "Workshop_PlacementItemData.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "ActorValue.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include <intrin.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>
#include <new>

class TESBoundObject : public TESForm {};
class BGSKeyword;
class Projectile;
class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class NiExtraData {
public:
    void *vtable;
    unsigned refCount;
    BSFixedString name;
};
class NiQuaternion {
public:
    float w, x, y, z;
    void ToRotation(NiMatrix3 &rot) const;
};
namespace BSConnectPoint {
class Parent : public BSIntrusiveRefCounted {
public:
    BSFixedString ParentName, Name;
    NiQuaternion Rotation;
    static __forceinline void operator delete(void *memory) {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> SnapPoint;
// GetHandle returns its result through the second argument after the reference.
extern RefHandle *FUN_140411410(TESObjectREFR *self, RefHandle *result);
extern bool FUN_14014f2a0(const TESForm *form);
extern bool FUN_1403f4070(const TESObjectREFR *self);
extern bool FUN_1401fe710(const TESObjectREFR &, const BSFixedString &, NiPoint3 &, float *);
extern bool FUN_1401fe3e0(const TESObjectREFR &, const BSFixedString &, SnapPoint &);
extern TESObjectREFR *FUN_140408580(NiAVObject *object);
extern bool FUN_141d810c0(const bhkNPCollisionObject *self, hkAabb &bounds);
extern TESBoundObject *FUN_14040bc80(const TESObjectREFR *self);
extern NiExtraData *FUN_141b97a10(const NiObjectNET *self, const BSFixedString &key);

// The primary table continues past the form methods.
struct ReferenceSlots {
    void *formAndReferenceMethods[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
    void *sceneMethods[6];
    // Both bound queries take a temporary result buffer after the object.
    NiPoint3 *(*GetBoundMin)(TESObjectREFR *, NiPoint3 *);
    NiPoint3 *(*GetBoundMax)(TESObjectREFR *, NiPoint3 *);
    void *placementMethods[32];
    const Projectile *(*IsProjectile)(const TESObjectREFR *);
};
static inline const ReferenceSlots &ReferenceMethods(TESObjectREFR &ref) {
    return **reinterpret_cast<const ReferenceSlots *const *>(&ref);
}
struct KeywordSlots {
    void *destroy;
    bool (*HasKeyword)(IKeywordFormBase *, BGSKeyword *, const void *);
};
static inline bool HasKeyword(IKeywordFormBase &keywords, BGSKeyword *key) {
    return (*reinterpret_cast<const KeywordSlots *const *>(&keywords))->HasKeyword(&keywords, key, 0);
}
static inline TESBoundObject *Original(TESObjectREFR *ref) {
    TESObjectREFR *placed = ref->cFormType == 0x41 ? ref : 0;
    return placed ? FUN_14040bc80(ref) : ref->data.pObjectReference;
}
static inline bool CanStore(TESObjectREFR &ref) {
    bool nonProjectile = !ReferenceMethods(ref).IsProjectile(&ref);
    return FUN_14014f2a0(ref.data.pObjectReference) && nonProjectile;
}

class BSTObjectArenaScrapAllocBase {
    void *scrapHeap;
public:
    BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template<class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
    struct Page { T values[N]; Page *next; };
    Page *head, **next, *tail, *free;
    T *endValue, *firstValue;
    unsigned size;
public:
    BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
    ~BSTObjectArena();
};
class bhkNPCollisionObject {
public:
    void *vtable;
    unsigned refCount;
    NiAVObject *target;
};
struct ShapeSlots {
    void *baseMethods[6];
    void (*GetAabb)(hknpShape *, const hkTransformf &, hkAabb &);
};
class hknpShape {
public:
    const ShapeSlots *vtable;
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32> BodyArena;
extern void FUN_141d8ce50(NiAVObject *, BodyArena &);
extern void FUN_1401fce50(const BodyArena &, bool, float, BSTArray<hknpShape *, BSTArrayHeapAllocator> &);
extern bool FUN_1402204a0(const BodyArena *, BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator> &);
struct SnapVisitor {
    BSConnectPoint::Parent **previous;
    Workshop::PlacementItemData **item;
};
struct ConnectPointData : NiExtraData {
    BSTArray<SnapPoint, BSTArrayHeapAllocator> points;
};
extern void FUN_1402226e0(BSTArray<SnapPoint, BSTArrayHeapAllocator> *, SnapVisitor &);

extern ActorValueInfo *DAT_1458dfb60, *DAT_1458dfb98, *DAT_1458dfbd0, *DAT_1458dfc08;
extern ActorValueInfo *DAT_1458dfc40, *DAT_1458dfc78, *DAT_1458dfcb0, *DAT_1458dfd58, *DAT_1458dfd90;
extern BGSKeyword *DAT_1458dfd20;
extern float DAT_1458df638;
extern SettingT<GameSettingCollection> DAT_1436dbdd8, DAT_1436dbdf0, DAT_1436dbe20;
extern BSFixedString DAT_1458d5450, DAT_1458d5458, DAT_1458d5460, DAT_1458d5468, DAT_146542bc0;
extern const hkTransformf DAT_143828620;
extern unsigned DAT_1458e0c18;
extern BSFixedString DAT_1458e0c10;
extern void DAT_142b60280();

template<class T>
static inline bool Empty(const BSTArray<T, BSTArrayHeapAllocator> &items) { return items.size == 0; }
template<class T>
static inline T *First(BSTArray<T, BSTArrayHeapAllocator> &items) {
    return Empty(items) ? 0 : static_cast<T *>(items.QBuffer());
}
template<class T>
static inline T *Last(BSTArray<T, BSTArrayHeapAllocator> &items) {
    return Empty(items) ? 0 : static_cast<T *>(items.QBuffer()) + items.size;
}

static __forceinline bool Matches(TESObjectREFR &ref, const RefHandle &item) {
    RefHandle current;
    return *FUN_140411410(&ref, &current) == item;
}

static __forceinline NiPoint3 BoundExtent(TESObjectREFR &ref, NiPoint3 &&low = NiPoint3(), NiPoint3 &&high = NiPoint3()) {
    const NiPoint3 &minimum = *ReferenceMethods(ref).GetBoundMin(&ref, &low);
    return *ReferenceMethods(ref).GetBoundMax(&ref, &high) - minimum;
}

// src: PC_PDB_2019 0x14024b8a0
void Workshop::PlacementItemData::Set(TESObjectREFR &arPlacementItem) {
    RefHandle handle;
    if (Matches(arPlacementItem, hPlacementItem))
        return;
    Clear();
    IsSet = true;
    hPlacementItem = *FUN_140411410(&arPlacementItem, &handle);
    ActorValueInfo *avAnythingIsGround = ActorValue::QInstance().pWORKSHOP_ANYTHING_IS_GROUND;
    AnythingIsGround = arPlacementItem.GetActorValue(*avAnythingIsGround) != 0 || CanStore(arPlacementItem);
    ActorValueInfo *avClampUp = ActorValue::QInstance().pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ClampUp = arPlacementItem.GetActorValue(*avClampUp) > 0;
    ActorValueInfo *avIgnoreSimpleIntersection = ActorValue::QInstance().pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS;
    IgnoreSimpleIntersection = arPlacementItem.GetActorValue(*avIgnoreSimpleIntersection) ? true : false;
    ActorValueInfo *avAllowUnsupportedStacking = ActorValue::QInstance().pWORKSHOP_ALLOW_UNSUPPORTED_STACKING;
    AllowUnsupportedStacking = arPlacementItem.GetActorValue(*avAllowUnsupportedStacking) ? true : false;
    if (FUN_1403f4070(&arPlacementItem))
        return;

    XYBoundOverride = 0;
    XBoundMinOverride = 0;
    XBoundMaxOverride = 0;
    YBoundMinOverride = 0;
    YBoundMaxOverride = 0;
    ZBoundMinOverride = 0;
    ZBoundMaxOverride = 0;
    if (DAT_1458dfb60) XYBoundOverride = arPlacementItem.GetActorValue(*DAT_1458dfb60);
    if (DAT_1458dfb98) XBoundMinOverride = arPlacementItem.GetActorValue(*DAT_1458dfb98);
    if (DAT_1458dfbd0) XBoundMaxOverride = arPlacementItem.GetActorValue(*DAT_1458dfbd0);
    if (DAT_1458dfc08) YBoundMinOverride = arPlacementItem.GetActorValue(*DAT_1458dfc08);
    if (DAT_1458dfc40) YBoundMaxOverride = arPlacementItem.GetActorValue(*DAT_1458dfc40);
    if (DAT_1458dfc78) ZBoundMinOverride = arPlacementItem.GetActorValue(*DAT_1458dfc78);
    if (DAT_1458dfcb0) ZBoundMaxOverride = arPlacementItem.GetActorValue(*DAT_1458dfcb0);
    ActorValueInfo *avSnapPointQueryRadius = ActorValue::QInstance().pWORKSHOP_SNAP_POINT_RADIUS;
    SnapPointQueryRadius = arPlacementItem.GetActorValue(*avSnapPointQueryRadius);
    if (SnapPointQueryRadius <= 0)
        SnapPointQueryRadius = DAT_1436dbdd8.Float();
    MustSnap = HasKeyword(arPlacementItem, DAT_1458dfd20);
    bool stacks = false;
    if (DAT_1458dfd58 && arPlacementItem.GetActorValue(*DAT_1458dfd58) != 0)
        stacks = true;
    StacksWhenSnapped = stacks;
    if (!MustSnap && DAT_1458dfd90)
        MustSnap = arPlacementItem.GetActorValue(*DAT_1458dfd90) != 0;

    NiAVObject *root = ReferenceMethods(arPlacementItem).Get3D(&arPlacementItem);
    if (!root)
        return;
    NiPoint3 ground, sink;
    ground.z = arPlacementItem.data.Location.z;
    FUN_1401fe710(arPlacementItem, DAT_1458d5450, ground, 0);
    float groundZ = ground.z;
    ZOffset = arPlacementItem.data.Location.z - groundZ;
    if (FUN_1401fe710(arPlacementItem, DAT_1458d5460, sink, 0))
        SinkDepth = fabsf(sink.z - groundZ);
    if (!ClampUp) {
        SnapPoint forward = {0};
        ForwardCast = FUN_1401fe3e0(arPlacementItem, DAT_1458d5468, forward);
        BSConnectPoint::Parent *point = forward.pPtr;
        if (ForwardCast && point) {
            NiMatrix3 rotation;
            point->Rotation.ToRotation(rotation);
            float xAngle, yAngle;
            rotation.ToEulerAnglesZXY(ForwardCastZRot, xAngle, yAngle);
        }
        if (point && _InterlockedDecrement(reinterpret_cast<long *>(&point->uiRefCount)) == 0) {
            BSConnectPoint::Parent *released = forward.pPtr;
            released->~Parent();
            BSConnectPoint::Parent::operator delete(released);
        }
    }

    BodyArena bodies;
    FUN_141d8ce50(root, bodies);
    FUN_1401fce50(bodies, ClampUp, ZOffset, DropProxyA);
    DropProxyExtents.setEmpty();
    for (hknpShape **it = First(DropProxyA), **end = Last(DropProxyA); it != end; ++it) {
        if (*it) {
            hkAabb box;
            (*it)->vtable->GetAabb(*it, DAT_143828620, box);
            DropProxyExtents.includeAabb(box);
        }
    }
    FUN_1402204a0(&bodies, BodyA);
    DropProxyIndex = 0;
    if (BodyA.size > 1) {
        float lowest = FLT_MAX;
        unsigned index = 0;
        bool found = false;
        for (bhkNPCollisionObject **it = First(BodyA), **end = Last(BodyA); it != end; ++it) {
            bhkNPCollisionObject *body = *it;
            if (FUN_140408580(body->target) == &arPlacementItem) {
                found = true;
                hkAabb box;
                if (FUN_141d810c0(body, box)) {
                    hkVector4 extent;
                    extent.setSub(box.m_max, box.m_min);
                    float height = extent.getComponent<2>().getReal();
                    if (height < lowest) {
                        lowest = height;
                        DropProxyIndex = index;
                    }
                }
                ++index;
            } else if (found)
                break;
        }
    }
    ActorValueInfo *avIntersectTolerance = ActorValue::QInstance().pWORKSHOP_ITEM_OVERLAP;
    IntersectTolerance = arPlacementItem.GetActorValue(*avIntersectTolerance);
    float tolerance = IntersectTolerance;
    if (tolerance == 0)
        tolerance = DAT_1436dbdf0.Float();
    IntersectTolerance = tolerance * DAT_1458df638;
    float smallest = FLT_MAX;
    if (BodyA.size > 1) {
        NiPoint3 extent = BoundExtent(arPlacementItem);
        float yz = extent.y < extent.z ? extent.y : extent.z;
        smallest = (extent.x < yz ? extent.x : yz) * DAT_1458df638;
    } else if (BodyA.size) {
        hkAabb box;
        FUN_141d810c0(static_cast<bhkNPCollisionObject **>(BodyA.QBuffer())[0], box);
        hkVector4 extent;
        extent.setSub(box.m_max, box.m_min);
        smallest = extent.horizontalMin<3>().getReal();
    }
    if (smallest < IntersectTolerance) {
        float scale = DAT_1436dbe20.Float();
        IntersectTolerance = scale * smallest;
    }

    TESObjectREFR *ref = &arPlacementItem;
    if (!CanStore(arPlacementItem) ||
        (Original(ref)->sInGameFormFlags & 1)) {
        PlacementItemData *item = this;
        BSConnectPoint::Parent *previous = 0;
        NiAVObject *object = ReferenceMethods(*ref).Get3D(ref);
        if (object) {
            ConnectPointData *data = static_cast<ConnectPointData *>(FUN_141b97a10(object, DAT_146542bc0));
            if (data) {
                if (!(DAT_1458e0c18 & 1)) {
                    DAT_1458e0c18 |= 1;
                    new (&DAT_1458e0c10) BSFixedString("WorkshopConnectPoints");
                    atexit(DAT_142b60280);
                }
                SnapVisitor visitor = {&previous, &item};
                FUN_1402226e0(&data->points, visitor);
            }
        }
    }
    Recenter = FUN_1401fe3e0(arPlacementItem, DAT_1458d5458, spRecenterPoint);
}
