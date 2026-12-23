// src/f4staging/f4blk_1400f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <atomic>
#include "NiPoint3.h"

// @f4 0x1400fe060
namespace f4m_1400fe060 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (TESIdleManager)
class TESIdleManager
{
public:
    ~TESIdleManager() throw();
};

extern TESIdleManager* DAT_1458d0aa0;   // TESIdleManager::pinstanceS

// src: PC_PDB_2019 (namespaces BGSBttDB, BGSBtoDB, BGSBtrDB)
namespace BGSBttDB { void KillSDM() throw(); }
namespace BGSBtoDB { void KillSDM() throw(); }
namespace BGSBtrDB { void KillSDM() throw(); }

// src: PC_PDB_2019 (static KillSDM members)
class BSFaceGenAnimationData { public: static void KillSDM() throw(); };
class BSFaceGenModelExtraData { public: static void KillSDM() throw(); };
class BSFaceGenBaseMorphExtraData { public: static void KillSDM() throw(); };
class BGSAddonNodeSoundHandleExtra { public: static void KillSDM() throw(); };
class BSSplatterExtraData { public: static void KillSDM() throw(); };

// src: PC_PDB_2019 0x1400fe060
class TES
{
public:
    static void KillSDM();
};

// Tears down the small data managers the world keeps, inside memory context 0x56.
void TES::KillSDM()
{
    MemoryContextScope scope(0x56);
    BGSBttDB::KillSDM();
    BGSBtoDB::KillSDM();
    BGSBtrDB::KillSDM();
    BSFaceGenAnimationData::KillSDM();
    BSFaceGenModelExtraData::KillSDM();
    BSFaceGenBaseMorphExtraData::KillSDM();
    if (DAT_1458d0aa0)
    {
        DAT_1458d0aa0->~TESIdleManager();
        DAT_1458d0aa0 = 0;
    }
    BGSAddonNodeSoundHandleExtra::KillSDM();
    BSSplatterExtraData::KillSDM();
}
}   // namespace f4m_1400fe060

// @f4 0x1400fe0f0
namespace f4m_1400fe0f0 {
struct AllocatorNode_1400fe0f0 {
    AllocatorNode_1400fe0f0* next;
    void* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern AllocatorNode_1400fe0f0* DAT_1458d08b8;

void FUN_1400fe0f0()
{
    AllocatorNode_1400fe0f0* node = DAT_1458d08b8;
    while (node)
    {
        uint32_t zero = 0;
        node->data = reinterpret_cast<void*>(zero);
        node->unk10 = 0x7fffffff;
        node->unk14 = 0x7fffffff;
        node = node->next;
    }
}
}   // namespace f4m_1400fe0f0

// @f4 0x1400fe130
namespace f4m_1400fe130 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    Point3(const Point3& o) : x(o.x), y(o.y), z(o.z) {}
    Point3 operator*(float s) const { Point3 r(*this); r.x *= s; r.y *= s; r.z *= s; return r; }
    Point3 operator+(const Point3& o) const { return Point3(x + o.x, y + o.y, z + o.z); }
};

struct RefObject {
    virtual void Destroy();
    virtual void DeleteThis();
    long refCount;
};

struct CollisionFilter { uint8_t data[0x10]; uint32_t layer; };
struct CollisionData { uint8_t data[0x18]; CollisionFilter* filter; };

struct AVObject : RefObject {
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V00a();
    virtual void V00b();
    virtual void V00c();
    virtual void V00d();
    virtual void V00e();
    virtual void V00f();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V01a();
    virtual void V01b();
    virtual void V01c();
    virtual void V01d();
    virtual void V01e();
    virtual void V01f();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V02a();
    virtual void V02b();
    virtual void V02c();
    virtual void V02d();
    virtual void V02e();
    virtual void V02f();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void Reset();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V03a();
    virtual void V03b();
    virtual void V03c();
    virtual void V03d();
    virtual void V03e();
    virtual void V03f();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void* GetController();
    virtual bool Contains(Point3* point);
    uint8_t data10[0x130];
    CollisionData* collision;
};

struct NodeArray {
    uint8_t data[0x128];
    AVObject** children;
    uint16_t unk130;
    uint16_t count;
    NodeArray* GetAt(uint16_t index) const { return index < count ? (NodeArray*)children[index] : 0; }
};

struct PhaseList : RefObject {
    uint8_t data10[0x30];
    AVObject** items;
    uint8_t data48[8];
    uint32_t count;
    uint8_t data54[0x6c];
    uint32_t phase;
};

struct PhantomEntry { uint8_t data[0x68]; CollisionData* phantom; };

struct EntryIterator {
    PhantomEntry** p;
    EntryIterator(PhantomEntry** v) : p(v) {}
    bool operator!=(const EntryIterator& o) const { return p != o.p; }
    void operator++() { ++p; }
    PhantomEntry* operator*() const { return *p; }
};

struct EntryArray {
    PhantomEntry** entries;
    uint8_t data08[8];
    uint32_t entryCount;
    EntryIterator begin(uint32_t n) { return EntryIterator(n == 0 ? 0 : entries); }
    EntryIterator end(uint32_t n) { return EntryIterator(n == 0 ? 0 : entries + n); }
};

struct PhysicsWorld {
    uint8_t data[0x1d8];
    EntryArray phantoms;
    long lock;
    uint8_t data1f4[0x44];
    PhaseList* phases;
};

struct Shape {
    uint8_t data[0x30];
    AVObject* current;
    uint8_t data38[0x108];
    uint32_t phase;
};

struct Body {
    uint8_t data00[0x18];
    struct Mover* mover;
    uint8_t data20[0x1c];
    Point3 position;
    uint8_t data48[0x108];
    Shape* shape;
};

struct Mover {
    uint8_t data00[0x70];
    Point3 velocity;
    uint8_t data7c[0x24];
    Point3 position;
    uint8_t dataac[0xc4];
    float scale;
};

struct Cell {
    uint8_t data00[0x18];
    void* grid;
    uint8_t data20[0x38];
    void* root;
    uint8_t data60[0x63];
    bool unloading;
    uint8_t datac4[0x14];
    void* water;
};

extern PhysicsWorld* DAT_146721b70;
extern uint32_t DAT_1436d9b50;

void FUN_141cbfb00(Point3* out, Point3* position);
void FUN_141cbbfd0(Shape* shape);
void FUN_141cbbeb0(Shape* shape);
bool FUN_141cbd210(PhaseList* list, Shape* shape);
void FUN_141cbc080(Shape* shape, PhaseList* list);
void FUN_142811e30(PhysicsWorld* world, AVObject* object, Body* body, Point3* out, bool first, bool force);
void FUN_141cbbe70(Shape* shape, AVObject* object);
NodeArray* FUN_1403b30f0(void* root);
void FUN_142812a10(PhysicsWorld* world, AVObject* object, Point3* position, Body* body);
void FUN_142812a50(PhysicsWorld* world, CollisionFilter* filter, Point3* position, Body* body);
void* FUN_140493070(void* water, int unk);
void FUN_1407c2b00(void* water, Mover* mover);
void FUN_1407c2310(void* water, Mover* mover);
void** FUN_1401d2d00(void* grid, uint32_t x, uint32_t y);

static inline void* GetGridRoot(void* grid, const uint32_t& x, const uint32_t& y)
{
    return *FUN_1401d2d00(grid, x, y);
}

static inline void ReleaseObject(RefObject* object)
{
    if (!_InterlockedDecrement(&object->refCount))
        object->DeleteThis();
}

struct ObjectPtr {
    AVObject* p;
    explicit ObjectPtr(AVObject* object) : p(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ObjectPtr& operator=(AVObject* object)
    {
        if (p != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            AVObject* old = p;
            p = object;
            if (old)
                ReleaseObject(old);
        }
        return *this;
    }
    operator AVObject*() const { return p; }
    AVObject* operator->() const { return p; }
};

struct SpinGuard {
    long* lock;
    SpinGuard(long* l) : lock(l)
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else
                Sleep(1);
        }
        _mm_mfence();
    }
    void Release()
    {
        if (lock) {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    }
};

static inline void UpdateChildren(PhysicsWorld* world, NodeArray* node, Point3* position, Body* body)
{
    for (uint32_t i = 0; i < node->count; ++i) {
        AVObject* child = node->children[i];
        if (child) {
            child->collision->filter->layer = 0;
            FUN_142812a10(world, child, position, body);
        }
    }
}

void FUN_1400fe130(Cell* cell, Body* body)
{
    Mover* mover = body->mover;
    Point3* bodyPos = &body->position;
    Point3* position = &mover->position;
    FUN_141cbfb00(bodyPos, position);
    PhysicsWorld* world = DAT_146721b70;
    Point3 start(*position);
    PhaseList** phases = &world->phases;
    if (*phases) {
        Shape** shape = &body->shape;
        FUN_141cbbfd0(*shape);
        FUN_141cbbeb0(*shape);
        ObjectPtr found((*shape)->current);
        Point3 next = mover->velocity * mover->scale + *position;
        Shape* current = *shape;
        PhaseList* list = DAT_146721b70->phases;
        if (!FUN_141cbd210(list, current) || !DAT_146721b70->phases->count) {
            found = 0;
            FUN_141cbc080(*shape, DAT_146721b70->phases);
            (*shape)->phase = DAT_146721b70->phases->phase;
        }
        if (found) {
            if (!found->Contains(&next))
                found = 0;
            else
                FUN_142811e30(world, found, body, bodyPos, true, false);
        }
        bool first = true;
        if (!found) {
            PhaseList* list = *phases;
            for (uint32_t i = 0; i < list->count; ++i) {
                AVObject* item = list->items[i];
                if (item && item->Contains(&next)) {
                    FUN_142811e30(world, item, body, bodyPos, first, false);
                    if (!found) {
                        found = item;
                        first = false;
                    }
                }
            }
            if (!found)
                FUN_142811e30(world, 0, body, bodyPos, first, false);
        }
        FUN_141cbbe70(*shape, found);
        if (found)
            ReleaseObject(found.p);
    }
    auto refresh = [&](AVObject* child) {
        child->collision->filter->layer = 0;
        FUN_142812a10(world, child, &start, body);
    };
    if (cell->root && !cell->unloading) {
        NodeArray* node = FUN_1403b30f0(cell->root);
        NodeArray* group;
        if (node && (group = node->GetAt(7)) != 0) {
            {
                for (uint32_t i = 0; i < group->count; ++i) {
                    AVObject* child = group->children[i];
                    if (child && !child->GetController())
                        refresh(child);
                }
            }
        }
    } else {
        if (cell->water) {
            void* water = FUN_140493070(cell->water, 0);
            if (water) {
                FUN_1407c2b00(water, mover);
                FUN_1407c2310(water, mover);
            }
        }
        for (uint32_t x = 0; x < DAT_1436d9b50; ++x) {
            for (uint32_t y = 0; y < DAT_1436d9b50; ++y) {
                void* root = GetGridRoot(cell->grid, x, y);
                if (root) {
                    NodeArray* node = FUN_1403b30f0(root);
                    NodeArray* group;
                    if (node && (group = node->GetAt(7)) != 0) {
                        {
                            AVObject* child;
                            for (uint32_t i = 0; i < group->count; ++i) {
                                child = group->children[i];
                                if (child) {
                                    child->Reset();
                                    refresh(child);
                                }
                            }
                        }
                    }
                    node = FUN_1403b30f0(root);
                    if (node && (group = node->GetAt(2)) != 0) {
                        for (uint32_t i = 0; i < group->count; ++i) {
                            AVObject* child = group->children[i];
                            if (child)
                                refresh(child);
                        }
                    }
                }
            }
        }
    }
    SpinGuard guard(&world->lock);
    uint32_t phantomCount = world->phantoms.entryCount;
    EntryIterator it = world->phantoms.begin(phantomCount);
    auto refreshPhantom = [&]() {
        PhantomEntry* entry = *it;
        if (entry->phantom) {
            entry->phantom->filter->layer = 0;
            FUN_142812a50(world, entry->phantom->filter, &start, body);
        }
    };
    for (EntryIterator end = world->phantoms.end(phantomCount); it != end; ++it)
        refreshPhantom();
    guard.Release();
}
}   // namespace f4m_1400fe130

// @f4 0x1400fe760
namespace f4m_1400fe760 {
class BSPortalGraphEntry;
void FUN_1400fe760(uint8_t *self,uint8_t *a1,bool a2,bool a3);
class BSPortalGraphEntry {
public:
    void ResetRoomAccumList();
};

extern int64_t DAT_146721b70;

inline uint32_t decref_34(int64_t * v1, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v4 + 8))(v4);
    }
    return count;
}

void FUN_1400fe760(uint8_t *self,uint8_t *a1,bool a2,bool a3)
{
    int64_t *v1;
    uint64_t *v2;
    int64_t v3;
    int64_t *v4;
    uint32_t v5;

    ((BSPortalGraphEntry *)(*(uint8_t **)(a1 + 0x150)))->ResetRoomAccumList();
    if (*(int64_t *)(DAT_146721b70 + 0x238) != 0) {
        v2 = *(uint64_t **)(*(int64_t *)(DAT_146721b70 + 0x238) + 0x10);
        while (v2 != (uint64_t *)0x0) {
            v4 = (int64_t *)(v2 + 2);
            v2 = (uint64_t *)*v2;
            if (*v4 != 0) {
                *(uint32_t *)(*v4 + 0x50) = 0;
            }
        }
        v3 = *(int64_t *)(DAT_146721b70 + 0x238);
        for (v5 = 0; v5 < *(uint32_t *)(v3 + 0x50); v5 = v5 + 1) {
            if (!a3) {
                return;
            }
            v4 = *(int64_t **)(*(int64_t *)(v3 + 0x40) + (uint64_t)v5 * 8);
            if (v4 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v4 + 1));
                (*(void (**)(int64_t *))(*v4 + 0x198))(v4);
                v2 = (uint64_t *)v4[0x2d];
                while (v2 != (uint64_t *)0x0) {
                    v1 = (int64_t *)(v2 + 2);
                    v2 = (uint64_t *)*v2;
                    if (*v1 != 0) {
                        *(uint32_t *)(*v1 + 0x50) = 0;
                    }
                }
                v1 = v4 + 1;
                decref_34(v1, v4);
            }
        }
    }
    return;
}
}   // namespace f4m_1400fe760

// @f4 0x1400fe870
namespace f4m_1400fe870 {
class NiRTTI;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
class BSMultiBound;
class BSMultiBoundShape;
class BSOcclusionShape;
class BSMultiBoundRoom;
class ShadowSceneNode;
class BSCullingProcess;

// src: PDB 1.10.155
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PDB 1.10.155
template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// src: PDB 1.10.155
template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

// BSTArray<T, Allocator>: the allocator's block members first, the element count second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

// src: PDB 1.10.155
class BSMultiBoundShape : public NiRefObject
{
public:
    // src: PDB 1.10.155
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0x0,
        BS_CULL_VISIBLE = 0x1,
        BS_CULL_CULLED = 0x2,
        BS_CULL_OCCLUDED = 0x3
    };

    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        const NiRTTI* pRTTI = GetRTTI();
        while (pRTTI != nullptr)
        {
            if (pRTTI == apRTTI)
                return true;
            pRTTI = pRTTI->m_pkBaseRTTI;
        }
        return false;
    }
};

// src: PDB 1.10.155
class BSMultiBound : public NiRefObject
{
public:
    unsigned int uiBoundFrameCount;          // +0x10
    BSMultiBoundShape* spShape;              // +0x18
};

// src: PDB 1.10.155
class BSOcclusionShape : public NiRefObject
{
public:
    unsigned char unk0010[0x40];
    BSMultiBoundShape::BSMBCullResult kCullResult;   // +0x50
};

// src: PDB 1.10.155
class BSMultiBoundRoom
{
public:
    unsigned char unk0000[0x140];
    BSMultiBound* spMultiBound;                          // +0x140
    int CullingMode;                                     // +0x148
    float fLastAccumTime;                                // +0x14C
    NiTPointerList<BSPortal*> kPortalList;               // +0x150
    NiTPointerList<BSOcclusionShape*> lOccluderList;     // +0x168
    NiTPointerList<BSMultiBound*> kJoinedMultiBoundList; // +0x180
};

// src: PDB 1.10.155
class BSPortalGraph : public NiRefObject
{
public:
    NiTPointerList<BSOcclusionShape*> lOccluderList;                            // +0x10
    NiTPointerList<BSPortal*> lPortalList;                                      // +0x28
    BSTArray<BSMultiBoundRoom*, BSTArrayHeapAllocator> lMultiBoundRoomList;     // +0x40
};

// src: PDB 1.10.155
class BSPortalGraphEntry : public NiRefObject
{
public:
    void ResetRoomAccumList();
};

// src: PDB 1.10.155
class ShadowSceneNode
{
public:
    unsigned char unk0000[0x238];
    BSPortalGraph* pBSPortalGraph;           // +0x238
};

// src: PDB 1.10.155
class BSCullingProcess
{
public:
    unsigned char unk0000[0x150];
    BSPortalGraphEntry* pPortalGraphEntry;   // +0x150
};

// src: PDB 1.10.155
class TES
{
public:
    // src: PC_PDB_2019 0x1400fe870
    void AddMultiBoundsToDebugLines(BSCullingProcess* apCullingProcess);
};

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern ShadowSceneNode* DAT_146721b70;     // BSShaderManager::St.pShadowSceneNode
extern const NiRTTI DAT_145fff0c8;         // BSMultiBoundAABB::ms_RTTI
extern const char DAT_142c56110[];         // "Room : %p"
extern const char DAT_142c56120[];         // "RoomT : %p"

// src: PC_PDB_2019 0x1400fe870
void TES::AddMultiBoundsToDebugLines(BSCullingProcess* apCullingProcess)
{
    char pnodename[256];

    apCullingProcess->pPortalGraphEntry->ResetRoomAccumList();

    ShadowSceneNode* pNode = DAT_146721b70;   // placeholder local
    if (pNode->pBSPortalGraph != nullptr)
    {
        NiTListItem<BSOcclusionShape*>* pItem = pNode->pBSPortalGraph->lOccluderList.m_pkHead;
        if (pItem != nullptr)
        {
            do
            {
                BSOcclusionShape*& rpShape = pItem->m_element;
                pItem = pItem->m_pkNext;
                if (rpShape != nullptr)
                    rpShape->kCullResult = BSMultiBoundShape::BS_CULL_UNTESTED;
            } while (pItem != nullptr);
            pNode = DAT_146721b70;
            __nop();
        }
    }

    BSPortalGraph* pPortalGraph = pNode->pBSPortalGraph;
    for (unsigned int i = 0; i < pPortalGraph->lMultiBoundRoomList.size; i++)
    {
        BSMultiBoundRoom* pRoom = pPortalGraph->lMultiBoundRoomList[i];
        if (pRoom != nullptr)
        {
            BSsprintf(pnodename, 0xFF, DAT_142c56110, pRoom);

            BSMultiBoundShape* pShape = pRoom->spMultiBound->spShape;
            if (pShape != nullptr && pShape->IsKindOf(&DAT_145fff0c8))
            {
                BSsprintf(pnodename, 0xFF, DAT_142c56120, pRoom);
                for (NiTListItem<BSPortal*>* pPortalItem = pRoom->kPortalList.m_pkHead; pPortalItem != nullptr; pPortalItem = pPortalItem->m_pkNext)
                {
                }
            }

            if (pRoom->kJoinedMultiBoundList.m_uiCount != 0)
            {
                for (NiTListItem<BSMultiBound*>* pBoundItem = pRoom->kJoinedMultiBoundList.m_pkHead; pBoundItem != nullptr; pBoundItem = pBoundItem->m_pkNext)
                {
                }
            }
        }
    }
}
}   // namespace f4m_1400fe870

// @f4 0x1400fe9e0
namespace f4m_1400fe9e0 {
extern "C" void* FUN_1427d2570(void* self);
extern "C" void FUN_141d81150(void* self, uint8_t flag);
extern "C" void FUN_141ba3be0(void* self, void* req);
extern "C" void FUN_1403f62f0(void* self, int flag);
extern "C" void FUN_1403f6440(void* self);

struct RefCounted_1400fe9e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1400fe9e0 {
    uint8_t unk00[0x28];
    void* unk28;
};

struct Req_1400fe9e0 {
    float f00;
    uint8_t unk04[4];
    void* unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" void FUN_1400fe9e0(Cls_1400fe9e0* self, uint8_t flag)
{
    void* rbx = FUN_1427d2570(self);
    if (rbx != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_1400fe9e0*>(rbx)->refCount);
        do {
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x108) &= 0xffffffffbfffffffULL;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            void* next = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
            void* rax = FUN_1427d2570(next);
            if (rbx != rax) {
                void* rcx = rbx;
                if (rax != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted_1400fe9e0*>(rax)->refCount);
                }
                rbx = rax;
                if (rcx != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1400fe9e0*>(rcx)->refCount) == 0) {
                        void** vtbl = *reinterpret_cast<void***>(rcx);
                        reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
                    }
                }
            }
        } while (rbx != nullptr);
    }

    if (flag != 0) {
        FUN_141d81150(self, 1);
        Req_1400fe9e0 req;
        req.f00 = 0.0f;
        req.unk08 = nullptr;
        req.unk10 = 1;
        req.unk18 = 0;
        FUN_141ba3be0(self, &req);
        FUN_1403f62f0(self, 0);
    } else {
        FUN_1403f6440(self);
    }

    if (rbx != nullptr) {
        long count66 = _InterlockedDecrement(&reinterpret_cast<RefCounted_1400fe9e0*>(rbx)->refCount);
        if (count66 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rbx);
        }
    }
}
}   // namespace f4m_1400fe9e0

// @f4 0x1400fead0
namespace f4m_1400fead0 {
struct Form_1400fead0
{
    bool IsBit1() const { return (flags >> 1) & 1; }

    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x154 - 0x1b];
    uint32_t flags;             // 0x154
};

int FUN_1400fead0(Form_1400fead0* form)
{
    switch (form->type)
    {
    case 0x2d:
        return 3;
    case 0x1a:
    case 0x1d:
    case 0x1e:
    case 0x21:
    case 0x23:
    case 0x2b:
    case 0x2c:
    case 0x2f:
    case 0x30:
    case 0x34:
    case 0x36:
        return 2;
    case 0x22:
        return form->IsBit1() ? 2 : 1;
    default:
        return 1;
    }
}
}   // namespace f4m_1400fead0

// @f4 0x1400feb60
namespace f4m_1400feb60 {
extern uint32_t DAT_1436d9b50;

struct Owner {
    uint8_t pad0[0x18];
    void* grid;
};

void** FUN_1401d2d00(void* grid, uint32_t x, uint32_t y);
void* FUN_1403b1530(void* obj);
void FUN_1403a63a0(void* obj);

struct Node {
    uint8_t pad[1];
};

struct Inner {
    uint8_t pad0[0x40];
    void* p;
};

void FUN_1400feb60(Owner* self)
{
    uint32_t x = 0;
    if (DAT_1436d9b50 != 0)
    {
        do
        {
            uint32_t y = 0;
            if (DAT_1436d9b50 != 0)
            {
                do
                {
                    void* obj = *FUN_1401d2d00(self->grid, x, y);
                    if (obj)
                    {
                        Inner* r = (Inner*)FUN_1403b1530(obj);
                        if (r && r->p)
                        {
                            FUN_1403a63a0(FUN_1403b1530(obj));
                        }
                    }
                    ++y;
                } while (y < DAT_1436d9b50);
            }
            ++x;
        } while (x < DAT_1436d9b50);
    }
}
}   // namespace f4m_1400feb60

// @f4 0x1400fec00
namespace f4m_1400fec00 {
extern "C" {
extern uint32_t DAT_1436d9b50;
void** FUN_1401d2d00(void* grid, uint32_t row, uint32_t column);
void FUN_1403c2da0(void* cell);
}

// src: reasoned name from the single-cell and grid traversal paths.
void ProcessLoadedCells(void* world)
{
    unsigned char* state = static_cast<unsigned char*>(world);
    void* cell = *reinterpret_cast<void**>(state + 0x58);
    if (cell) {
        return FUN_1403c2da0(cell);
    }

    for (uint32_t row = 0; row < DAT_1436d9b50; ++row) {
        for (uint32_t column = 0; column < DAT_1436d9b50; ++column) {
            void* grid = *reinterpret_cast<void**>(state + 0x18);
            void* gridCell = *FUN_1401d2d00(grid, row, column);
            if (gridCell) {
                FUN_1403c2da0(gridCell);
            }
        }
    }
}
}   // namespace f4m_1400fec00

// @f4 0x1400fec90
namespace f4m_1400fec90 {
// inc dword ptr [rcx + 0x120]. // src: reasoned name

void FUN_1400fec90(void* self, void* a2)
{
    ++(*(int*)((char*)self + 0x120));
}
}   // namespace f4m_1400fec90

// @f4 0x1400feca0
namespace f4m_1400feca0 {
// dec dword ptr [rcx + 0x120]. // src: reasoned name

void FUN_1400feca0(void* self, void* a2)
{
    --(*(int*)((char*)self + 0x120));
}
}   // namespace f4m_1400feca0

// @f4 0x1400fecb0
namespace f4m_1400fecb0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    unsigned int unk120;
};

unsigned int FUN_1400fecb0(C* self)
{
    return self->unk120;
}
}   // namespace f4m_1400fecb0

// @f4 0x1400fed60
namespace f4m_1400fed60 {
struct RenderSystem;
struct SceneManager;
struct WorldStreaming;
struct WorldEffects;

extern bool DAT_1436d4db0;
extern RenderSystem* DAT_145fff088;
extern SceneManager* DAT_1458cee90;
extern WorldStreaming* DAT_1458d0888;
extern WorldEffects* DAT_1459d66b0;

void FUN_141b48700(bool enabled);
void FUN_141caf2a0(bool enabled);
void FUN_14035de00(bool enabled);
void FUN_141ca45c0(RenderSystem* renderer, bool enabled);
void FUN_1400e57f0(SceneManager* scene, bool enabled);
void FUN_14018c890(WorldStreaming* streaming);
void FUN_14018c5b0(WorldStreaming* streaming);
void FUN_140392290(WorldEffects* effects);

inline void SetWorldSystemsEnabled(bool enabled)
{
    if (DAT_1436d4db0)
    {
        FUN_141b48700(enabled);
        FUN_141caf2a0(enabled);
        FUN_14035de00(enabled);
        FUN_141ca45c0(DAT_145fff088, enabled);
        FUN_1400e57f0(DAT_1458cee90, enabled);
    }
}

struct WorldEvent
{
    enum State
    {
        Suspend = 0,
        Resume = 3
    };

    State state;
};

struct TES
{
    uint32_t FUN_1400fed60(const WorldEvent& event);
};

uint32_t TES::FUN_1400fed60(const WorldEvent& event)
{
    switch (event.state)
    {
    case WorldEvent::Resume:
        SetWorldSystemsEnabled(true);
        FUN_14018c890(DAT_1458d0888);
        break;
    case WorldEvent::Suspend:
        SetWorldSystemsEnabled(false);
        FUN_140392290(DAT_1459d66b0);
        FUN_14018c5b0(DAT_1458d0888);
        break;
    }

    return 0;
}
}   // namespace f4m_1400fed60

// @f4 0x1400fee20
namespace f4m_1400fee20 {
// twin propagate: copied from matched 0x1400ff130 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x1400fee20 (bool TES::FindClosestReferenceOfBaseObjectWithinRadius(const TESBoundObject& arBaseObject)), skeleton-driven port.
// Stand-ins: the closest-reference state, the base-object filter, the radius filter and the functor wrapper.

extern float DAT_142c48d68;

struct NiPointerStub {
    void* m_pObject;
};

struct FindClosestRefStub {
    NiPoint3 m_center;
    float m_fBestDistSq;
    NiPointerStub* m_pOut;
};

struct FilterBaseObjectStub {
    const void* m_pBaseObjects;
    FindClosestRefStub* m_pClosest;
};

struct FilterRadiusStub {
    FilterBaseObjectStub* m_pInner;
    const NiPoint3* m_pCenter;
    float m_fRadius;
    float m_fRadiusSq;
    bool m_bFlag0;
    bool m_bFlag1;
};

struct ForEachFuncStub {
    FilterRadiusStub* m_pFilter;
};

extern int FUN_140103930(const void* self, const ForEachFuncStub* func, const NiPoint3* center, float radius);

bool FUN_1400fee20(const void* self, const void* arBaseObjectsA, const NiPoint3* arCenter, float afRadius,
                   NiPointerStub* aspOutRef)
{
    FindClosestRefStub closestRef;
    closestRef.m_center = *arCenter;
    closestRef.m_fBestDistSq = DAT_142c48d68;

    FilterBaseObjectStub inner;
    inner.m_pBaseObjects = arBaseObjectsA;
    inner.m_pClosest = &closestRef;

    FilterRadiusStub filter;
    filter.m_pInner = &inner;
    filter.m_pCenter = arCenter;
    filter.m_fRadius = afRadius;
    filter.m_fRadiusSq = afRadius * afRadius;
    filter.m_bFlag0 = true;
    filter.m_bFlag1 = false;

    closestRef.m_pOut = aspOutRef;

    ForEachFuncStub func;
    func.m_pFilter = &filter;

    FUN_140103930(self, &func, arCenter, afRadius);
    return aspOutRef->m_pObject != 0;
}
}   // namespace f4m_1400fee20

// @f4 0x1400feec0
namespace f4m_1400feec0 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct SharedNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted counted;

};

struct NodeRef {
    SharedNode* node;
};

struct NodeList {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
    NodeRef* begin() { return static_cast<NodeRef*>(allocator.data); }
};

struct SearchOrigin {
    uint64_t origin;
    NodeList** list;
};

struct SearchFilter {
    SearchOrigin* origin;
    uint64_t target;
    float radius;
    float radiusSquared;
    bool exact;
    bool unused;
};

struct Visitor {
    SearchFilter* filter;
};

struct Space;

BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(BSScrapArrayAllocator* allocator);
uint32_t FUN_141b12c80(uint32_t limit);
void FUN_140103740(Space* space, Visitor* visitor, uint64_t target, float radius);

// Collects candidates within a radius into a temporary list, picks one at random into the output.
bool FUN_1400feec0(Space* space, uint64_t origin, uint64_t target, float radius, NodeRef* out)
{
    NodeList list;
    list.allocator.heap = 0;
    list.allocator.data = 0;
    list.allocator.capacity = 0;
    FUN_141b10d00(&list.base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&list.allocator);
    FUN_141b10d50(&list.base, &functor, 0x20, 8);
    NodeList* listPtr = &list;
    SearchOrigin searchOrigin = { origin, &listPtr };
    SearchFilter filter = { &searchOrigin, target, radius, radius * radius, true, false };
    Visitor visitor = { &filter };
    FUN_140103740(space, &visitor, target, radius);
    if (list.base.size != 0) {
        uint32_t index = FUN_141b12c80(list.base.size);
        SharedNode* previous = out->node;
        SharedNode* chosen = list.begin()[index].node;
        if (previous != chosen) {
            if (chosen)
                chosen->counted.IncRef();
            out->node = chosen;
            if (previous)
                previous->counted.DecRef();
        }
    }
    bool found = out->node != 0;
    if (list.allocator.data) {
        NodeRef* it = list.begin();
        if (list.base.size) {
            size_t n = list.base.size;
            do {
                if (it->node)
                    it->node->counted.DecRef();
                ++it;
                --n;
            } while (n);
        }
        FUN_141b114b0(&list.allocator);
        list.base.size = 0;
    }
    FUN_141b10fc0(&list.base);
    return found;
}
}   // namespace f4m_1400feec0
