#include "f4_common.h"
#include "Workshop_ContextData.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class NiAVObject;
class bhkNPCollisionObject;
class hknpShape;
class ScrapHeap;

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    ScrapHeap* scrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned size) const;
};

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T buffer[PageSize];
        Page* next;
    };

    struct Iterator {
        T* position;
        Page* page;

        Iterator(T* pos, Page* current) : position(pos), page(current) {}

        T& operator*() const { return *position; }
        bool operator!=(Iterator rhs) const { return position != rhs.position; }

        Iterator& operator++()
        {
            T* pageEnd = page->buffer + PageSize;
            ++position;
            if (position >= pageEnd) {
                page = page->next;
                if (page)
                    position = page->buffer;
            }
            return *this;
        }
    };

    Page* head;
    Page** tail;
    Page* current;
    Page* available;
    T* cursor;
    T* first;
    unsigned count;

    BSTObjectArena()
        : head(0), tail(&head), current(0), available(0), cursor(0), first(0), count(0) {}

    ~BSTObjectArena();

    unsigned Add(const T& value)
    {
        T* slot = Reserve();
        if (slot)
            new (slot) T(value);
        return count - 1;
    }

    Iterator begin() const
    {
        return first == cursor ? end() : Iterator(head ? first : 0, head);
    }

    Iterator end() const
    {
        T* position = cursor;
        if (current && position >= current->buffer + PageSize && current->next)
            position = current->next->buffer;
        return Iterator(position, 0);
    }

    // Balance the temporary handle reference after inserting the non-owning pointer.
    struct AddedReference {
        T pointer;
        explicit AddedReference(T value) : pointer(value) {}
        ~AddedReference() { pointer->BSHandleRefObject::DecRefCount(); }
    };

    void AddAndRelease(const T& value)
    {
        T* slot = Reserve();
        AddedReference ref(value);
        if (slot)
            new (slot) T(ref.pointer);
    }

private:
    Page* AppendPage()
    {
        Page* page = available;
        if (page)
            available = page->next;
        else
            page = static_cast<Page*>(this->Allocate(sizeof(Page)));
        if (page) {
            page->next = 0;
            *tail = page;
            tail = &page->next;
            current = page;
        } else {
            current = 0;
        }
        return current;
    }

    T* Reserve()
    {
        if (!current || cursor == current->buffer + PageSize) {
            T* start = reinterpret_cast<T*>(AppendPage());
            first = first ? first : start;
            cursor = start;
        }
        ++count;
        T* slot = cursor;
        cursor = slot + 1;
        return slot;
    }
};

struct hknpBodyId {
    unsigned value;
};
typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> ReferenceArena;
typedef BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> BodyArena;
typedef BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> BodyIdArena;

// Shared TESObjectREFR has no declarations for IsSpline or the primary Get3D slot.
bool FUN_1403f4070(const TESObjectREFR*);
static NiAVObject* Get3D(TESObjectREFR& ref)
{
    typedef NiAVObject* (*GetObject)(TESObjectREFR*);
    return (*reinterpret_cast<GetObject**>(&ref))[140](&ref);
}

struct ReferencePtr {
    TESObjectREFR* pointer;

    ReferencePtr() : pointer(0) {}

    ~ReferencePtr()
    {
        if (pointer)
            pointer->BSHandleRefObject::DecRefCount();
    }
};

bool FUN_14000ab60(unsigned* handle, TESObjectREFR** out);
extern unsigned DAT_1458dfdb4;

class bhkNPCollisionObject {
public:
    const hknpShape* GetShape() const;
    bool GetTransform(hkTransformf& transform) const;
};

struct hknpCollisionFilter;
struct hknpClosestPointsQuery {
    hknpCollisionFilter* filter;
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
    uint8_t levelOfDetail;
    const hknpShape* shape;
    float maxDistance;
    const void* body;

    explicit hknpClosestPointsQuery(const hknpShape* value)
    {
        shape = value;
        materialId = 0xffff;
        collisionFilterInfo = 0;
        userData = 0;
        filter = 0;
        levelOfDetail = 0;
        maxDistance = 0.0f;
        body = 0;
    }
};

extern const unsigned char DAT_142c4cf58[];
struct hknpCollisionFilter {
    const void* vtable;
    uint32_t sizeAndRefCount;
    uint32_t reserved;
    uint8_t type;
};

struct hknpBSCustomCollisionFilter : hknpCollisionFilter {
    uint64_t collideAgainstLayers;
    uint32_t customFilter;
    bool ignoreNoCollisionFlag;

    hknpBSCustomCollisionFilter(uint64_t layers, uint32_t filter, bool ignore)
    {
        ignoreNoCollisionFlag = ignore;
        sizeAndRefCount = (0xffffu << 16) | 1;
        type = 4;
        vtable = DAT_142c4cf58;
        collideAgainstLayers = layers;
        customFilter = filter;
    }
};

extern const unsigned char DAT_142c4a7c0[];
extern const __m128 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    const void* vtable;
    unsigned hints;
    __m128 earlyOutThreshold;

    ~hknpCollisionQueryCollector() { vtable = DAT_142c4a7c0; }
};

struct hknpCollisionResult {
    struct BodyInfo {
        unsigned bodyId;
        uint16_t materialId;
        unsigned shapeKey;
        unsigned collisionFilterInfo;
        uint64_t userData;

        void Reset()
        {
            bodyId = 0x7fffffff;
            shapeKey = 0xffffffff;
            materialId = 0xffff;
            collisionFilterInfo = 0;
            userData = 0;
        }
    };

    __m128 position;
    __m128 normal;
    float fraction;
    BodyInfo queryBody;
    BodyInfo hitBody;
    unsigned queryType;
    unsigned hitResult;
};

struct hknpAnyHitCollector : hknpCollisionQueryCollector {
    hknpCollisionResult hit;
    uint8_t hasHit;

    void Reset()
    {
        earlyOutThreshold = DAT_143828670;
        hit.position = _mm_setzero_ps();
        hit.normal = _mm_setzero_ps();
        hit.queryType = 0;
        hit.hitResult = 0;
        hit.fraction = 3.40282002e38f;
        hit.queryBody.Reset();
        hit.hitBody.Reset();
        hasHit = false;
    }
};

class hknpWorld {
public:
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& transform,
                          hknpCollisionQueryCollector* collector) const;
};

class hknpBSWorld : public hknpWorld {};
void FUN_141d6d8d0(const hknpBSWorld* world);
void FUN_141d6d8f0(const hknpBSWorld* world);
void FUN_141d6d8b0(const hknpBSWorld* world);
extern __declspec(thread) bool DAT_146a8d539;

struct bhkAutoWorldMark {
    enum MarkType { Read, Write, Empty };
    const hknpBSWorld* world;
    MarkType mark;

    explicit bhkAutoWorldMark(const hknpBSWorld& target) : world(&target), mark(Read)
    {
        if (!DAT_146a8d539) {
            FUN_141d6d8d0(&target);
        } else {
            world = 0;
            mark = Empty;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (world) {
            if (mark == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

class bhkWorld {
public:
    unsigned char worldData[0x60];
    const hknpBSWorld* world;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

void FUN_141d8ce50(NiAVObject* root, BodyArena* bodies);
extern const unsigned DAT_142e3ec9c;

namespace Workshop {

struct hknpWorkshopIntersectCollector : hknpAnyHitCollector {
    hknpWorkshopIntersectCollector(const hknpBSWorld& world, ReferenceArena& ignoreRefs,
                                   bool sinkable, BodyIdArena* ignoreBodies);

    BodyIdArena ignoreBodies;
    const hknpBSWorld* physicsWorld;
    bool sinkable;
    bool ignoreSplineIntersections;
};

static_assert(sizeof(hknpWorkshopIntersectCollector)==224 && sizeof(BodyArena)==64, "collector");
static_assert(sizeof(hknpClosestPointsQuery)==56 && sizeof(hknpBSCustomCollisionFilter)==40, "query");
// src: PC_PDB_2019 0x1401fb870
bool CheckSplineIntersections(const ContextData& context, TESObjectREFR& spline,
                              TESObjectREFR* endpoint1, TESObjectREFR* endpoint2)
{
    bool hit = false;
    NiAVObject* root = FUN_1403f4070(&spline) ? Get3D(spline) : 0;
    if (root) {
        BodyArena bodies;
        FUN_141d8ce50(root, &bodies);
        bhkWorld* parentWorld = context.pParentCell ? context.pParentCell->GetHavokWorld() : 0;
        if (parentWorld) {
            const hknpBSWorld* physicsWorld = parentWorld->world;
            if (physicsWorld && bodies.count) {
                const hknpBSWorld& world = *physicsWorld;
                ReferenceArena ignoreRefs;
                ignoreRefs.Add(&spline);
                if (endpoint1)
                    ignoreRefs.Add(endpoint1);
                if (endpoint2)
                    ignoreRefs.Add(endpoint2);

                ReferencePtr powerConnection;
                TESObjectREFR* connection = 0;
                FUN_14000ab60(&DAT_1458dfdb4, &connection);
                powerConnection.pointer = connection;
                if (connection) {
                    connection->BSHandleRefObject::IncRefCount();
                    ignoreRefs.AddAndRelease(connection);
                    powerConnection.pointer = connection;
                }

                hknpWorkshopIntersectCollector collector(world, ignoreRefs, false, 0);
                BodyArena::Iterator body = bodies.begin();
                while (body != bodies.end() && !hit) {
                    collector.Reset();
                    const hknpShape* shape = (*body)->GetShape();
                    bhkNPCollisionObject* active = *body;
                    hknpClosestPointsQuery query(shape);
                    hkTransformf transform;
                    if (active->GetTransform(transform)) {
                        query.collisionFilterInfo = DAT_142e3ec9c;
                        hknpBSCustomCollisionFilter filter(0x20000616, 0x60000, false);
                        query.filter = &filter;
                        bhkAutoWorldMark readMark(world);
                        world.getClosestPoints(query, transform, &collector);
                    }
                    hit = collector.hasHit != 0;
                    ++body;
                }
            }
        }
    }
    return hit;
}
}


