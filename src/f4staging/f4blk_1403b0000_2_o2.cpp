// src/f4staging/f4blk_1403b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>

// @f4 0x1403b2140
namespace f4m_1403b2140 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct __declspec(align(16)) NiRow {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};
struct NiMatrix3 {
    NiRow row[3];
    NiMatrix3& operator=(const NiMatrix3& other) {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};
struct NiTransform { NiMatrix3 rotate; NiPoint3 translate; float scale; };
struct NiBound {
    NiPoint3 center;
    float radius;
    void Set(const NiPoint3& middle, float size) {
        center = middle;
        radius = size;
    }
};
struct FixedString;
struct NiNode;
struct BSMultiBoundAABB;
struct NiRefObject;
struct NiDispatch {
    void* deletingDestructor;
    void (*deleteThis)(NiRefObject*);
    void* objectMethods[43];
    void (*setAppCulled)(NiNode*, bool);
    void* updateMethods[12];
    void (*attachChild)(NiNode*, NiNode*, bool);
};
struct NiRefObject {
    NiDispatch* methods;
    volatile long references;
    unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
    unsigned long DecRefCount() {
        unsigned long remaining = _InterlockedDecrement(&references);
        if (remaining == 0) methods->deleteThis(this);
        return remaining;
    }
};
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
    NiPointer(T* object) : ptr(object) { if (object) object->IncRefCount(); }
    NiPointer& operator=(const NiPointer& other) { return *this = other.ptr; }
    void reset() {
        if (ptr) {
            ptr->DecRefCount();
            ptr = 0;
        }
    }
    T* operator->() const { return ptr; }
    NiPointer& operator=(T* object) {
        T* previous = ptr;
        if (previous != object) {
            if (object) object->IncRefCount();
            ptr = object;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }
};
struct ChildArray {
    void FUN_1403de4c0(unsigned short size);
    void SetGrowBy(unsigned short growth) { growBy = growth; }
    void* methods;
    NiNode** data;
    unsigned short capacity, freeIndex, size, growBy;
};
struct SceneFlags {
    enum Flag : unsigned __int64 { AlwaysDraw = 1ULL << 11, FixedBound = 1ULL << 13, PickOff = 1ULL << 44 };
    unsigned __int64 value;
    void Set(Flag flag, bool enabled) {
        if (enabled) value |= flag;
        else value &= ~static_cast<unsigned __int64>(flag);
    }
};
struct NiNode : NiRefObject {
    void SetAppCulled(bool culled) { methods->setAppCulled(this, culled); }
    void AttachChild(NiNode* child, bool firstAvailable) { methods->attachChild(this, child, firstAvailable); }
    void FUN_141b97810(const FixedString& name);
    void FUN_141b97820(FixedString& name);
    static NiNode* Create(unsigned short childCount = 0);
    const char* name;
    void* controller;
    void* extraData;
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    void* collisionObject;
    SceneFlags flags;
    void SetFixedBound(bool fixed) {
        flags.Set(SceneFlags::FixedBound, fixed);
    }
    void SetAlwaysDraw(bool enable) {
        flags.Set(SceneFlags::AlwaysDraw, enable);
        if (enable) {
            worldBound.Set(worldBound.center, 1.0f);
        }
    }
    void* userData;
    float fadeAmount;
    unsigned meshLOD;
    ChildArray children;
    long dirtyState;
    float meshLODFadeAmount;
};
struct __declspec(align(16)) BSMultiBoundAABB : NiRefObject {
    unsigned __int64 shapeState[2];
    NiPoint3 center;
    float centerAlignment;
    NiPoint3 halfExtent;
    float extentAlignment;
};
struct BoundDispatch {
    void* shapeMethods[48];
    void (*setCenter)(BSMultiBoundAABB*, const NiPoint3&);
};
struct BSMultiBound : NiRefObject {
    unsigned visitState;
    NiPointer<BSMultiBoundAABB> shape;
};
struct BSMultiBoundNode : NiNode {
    NiPointer<BSMultiBound> bound;
    unsigned cullMode, lastAccumulatedTime;
};
struct NiUpdateData {
    NiUpdateData() : time(0.0f), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
};
struct CellExterior {
    unsigned coordinateData[7];
    float worldX, worldY;
};
struct PortalGraph {
    unsigned char graphData[0x70];
    NiPointer<NiNode> sharedGeometry;
};
struct LoadedCellData {
    unsigned char referenceMaps[0xc0], referenceArrays[0xc0], waterAndGeometryData[0x38];
    PortalGraph* portalGraph;
    NiPointer<NiNode> cell3D, lightMarkerNode, soundMarkerNode, multiBoundNode, combinedObjects;
};
enum CellCullMask {
    CullActors = 1u << 0,
    CullMarkers = 1u << 1,
    CullLand = 1u << 2,
    CullStatics = 1u << 3,
    CullMultiBounds = 1u << 5,
    CullWater = 1u << 6,
    CullGroup7 = 1u << 7,
    CullGroup8 = 1u << 8,
    CullLightMarkers = 1u << 9,
    CullSoundMarkers = 1u << 10
};

struct TESObjectCELL {
    enum CellState : unsigned char { Loading = 3, Loaded = 4 };
    void FUN_1403c47f0();
    void FUN_1403e2f50();
    void FUN_1403be530();
    void FUN_1403c0770();
    PortalGraph* FUN_1403c2a00();
    NiNode* FUN_1403b2140();
    unsigned char form[0x20], fullName[0x10];
    unsigned __int64 grassCreateLock, grassTaskLock;
    unsigned short cellFlags, cellGameFlags;
    CellState cellState;
    bool autoWaterLoaded, cellDetached;
    void* extraList;
    CellExterior* exterior;
    void* land;
    float waterHeight;
    void* navMeshes;
    unsigned char references[0x18];
    void* autoWater;
    unsigned char waterSet[0x30];
    unsigned __int64 spinLock;
    void* worldSpace;
    LoadedCellData* loadedData;
};
struct SaveLoadManager {
    bool IsLoading() const { return ((flags >> 1) & 1) != 0; }
    bool IsSaving() const { return ((flags >> 4) & 1) != 0; }
    unsigned char saveLoadData[0x360];
    unsigned flags;
};
struct FixedString { const char* data; };
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
struct MemoryManager {
    void* FUN_141b0efd0(size_t size, unsigned alignment, bool aligned);
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return &DAT_1438cc980;
    }
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct AutoMemContext {
    unsigned previous;
    explicit AutoMemContext(unsigned current) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = current;
    }
    void Restore() const { DAT_146a8c9c0 = previous; }
};
extern __declspec(thread) unsigned DAT_146a8c8bc;
extern NiPoint3 DAT_145c08da0;
extern NiMatrix3 DAT_143848810;
extern unsigned DAT_1459d6be0, DAT_1459d6d90;
extern FixedString DAT_1459d6d88;
extern SaveLoadManager* DAT_145a73360;
extern BSMultiBoundNode* FUN_141cd8790(void*);
extern BSMultiBound* FUN_141caa870(void*);
extern BSMultiBoundAABB* FUN_141cabc10(void*);
extern NiNode* FUN_141b98920(void*, unsigned short);
inline NiNode* NiNode::Create(unsigned short childCount) {
    void* storage = MemoryManager::GetSingleton()->FUN_141b0efd0(sizeof(NiNode), 16, true);
    return storage ? FUN_141b98920(storage, childCount) : 0;
}
extern FixedString* FUN_141b41d40(FixedString*, const char*);
extern void FUN_141b41e60(FixedString*);
extern void FUN_141ba3be0(NiNode*, NiUpdateData&);
extern void FUN_140cdc280(SaveLoadManager*, bool);
extern void FUN_142b694f0();
extern int FUN_142936bcc(void (*onExit)());

NiNode* TESObjectCELL::FUN_1403b2140() {
    AutoMemContext cellContext(103);
    NiNode* existing = 0;
    if (loadedData) {
        existing = loadedData->cell3D.ptr;
    }
    NiNode* root = existing;
    if (!root) {
        cellState = Loading;
        cellDetached = false;
        void* memory = MemoryManager::GetSingleton()->FUN_141b0efd0(sizeof(BSMultiBoundNode), 16, true);
        BSMultiBoundNode* cellRoot = memory ? FUN_141cd8790(memory) : 0;
        root = cellRoot;
        root->local.translate = DAT_145c08da0;
        root->local.rotate = DAT_143848810;
        memory = MemoryManager::GetSingleton()->FUN_141b0efd0(sizeof(BSMultiBound), 0, false);
        BSMultiBound* bound = memory ? FUN_141caa870(memory) : 0;
        memory = MemoryManager::GetSingleton()->FUN_141b0efd0(sizeof(BSMultiBoundAABB), 16, true);
        BSMultiBoundAABB* box = memory ? FUN_141cabc10(memory) : 0;
        NiPoint3 center;
        if (!(cellFlags & 1) && exterior) {
            center.x = exterior->worldX;
            center.y = exterior->worldY;
        } else {
            center.x = center.y = 0.0f;
        }
        center.z = 0.0f;
        center.x += 2048.0f;
        center.y += 2048.0f;
        reinterpret_cast<BoundDispatch*>(box->methods)->setCenter(box, center);
        box->halfExtent.x = 3072.0f;
        box->halfExtent.y = 3072.0f;
        box->halfExtent.z = 0.0f;
        bound->shape = box;
        cellRoot->bound = bound;
        root->SetFixedBound(true);
        root->SetAlwaysDraw(true);
        root->children.FUN_1403de4c0(10);

        NiNode* child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->children.SetGrowBy(32);
        child->SetAppCulled((DAT_1459d6be0 & CullActors) != 0);
        root->AttachChild(child, true);

        NiNode* markers = NiNode::Create();
        markers->SetAlwaysDraw(true);
        markers->SetFixedBound(true);
        markers->children.SetGrowBy(32);
        markers->flags.Set(SceneFlags::PickOff, true);
        markers->SetAppCulled((DAT_1459d6be0 & CullMarkers) != 0);
        root->AttachChild(markers, true);
        markers->children.FUN_1403de4c0(2);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->children.SetGrowBy(32);
        child->SetAppCulled((DAT_1459d6be0 & CullLightMarkers) != 0);
        markers->AttachChild(child, true);
        NiPointer<NiNode> lightMarker(child);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->children.SetGrowBy(32);
        child->SetAppCulled((DAT_1459d6be0 & CullSoundMarkers) != 0);
        markers->AttachChild(child, true);
        NiPointer<NiNode> soundMarker(child);

        NiNode* landNode = NiNode::Create();
        landNode->SetAlwaysDraw(true);
        landNode->SetFixedBound(true);
        landNode->SetAppCulled((DAT_1459d6be0 & CullLand) != 0);
        root->AttachChild(landNode, true);
        landNode->children.FUN_1403de4c0(4);

        for (size_t i = 0; i < 4; ++i) {
            memory = MemoryManager::GetSingleton()->FUN_141b0efd0(sizeof(BSMultiBoundNode), 16, true);
            BSMultiBoundNode* quadrant = memory ? FUN_141cd8790(memory) : 0;
            quadrant->cullMode = 1;
            memory = MemoryManager::GetSingleton()->FUN_141b0efd0(sizeof(BSMultiBound), 0, false);
            BSMultiBound* region = memory ? FUN_141caa870(memory) : 0;
            memory = MemoryManager::GetSingleton()->FUN_141b0efd0(sizeof(BSMultiBoundAABB), 16, true);
            region->shape = memory ? FUN_141cabc10(memory) : 0;
            quadrant->bound = region;
            landNode->AttachChild(quadrant, true);
        }

        NiNode* statics = NiNode::Create();
        statics->SetAlwaysDraw(true);
        statics->SetFixedBound(true);
        statics->children.SetGrowBy(32);
        statics->SetAppCulled((DAT_1459d6be0 & CullStatics) != 0);
        root->AttachChild(statics, true);

        NiPointer<NiNode> combined(NiNode::Create());
        combined->SetAlwaysDraw(true);
        combined->SetFixedBound(true);
        combined->children.SetGrowBy(32);
        statics->AttachChild(combined.ptr, true);

        if (!(DAT_1459d6d90 & 1)) {
            DAT_1459d6d90 |= 1;
            FUN_141b41d40(&DAT_1459d6d88, "DynamicNode");
            FUN_142936bcc(FUN_142b694f0);
        }

        child = NiNode::Create();
        child->children.SetGrowBy(128);
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->FUN_141b97810(DAT_1459d6d88);
        child->SetAppCulled(false);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((DAT_1459d6be0 & CullMultiBounds) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((DAT_1459d6be0 & CullWater) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((DAT_1459d6be0 & CullGroup7) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((DAT_1459d6be0 & CullGroup8) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        root->AttachChild(child, true);

        NiUpdateData update;
        FUN_141ba3be0(root, update);
        FUN_1403c47f0();
        loadedData->cell3D = root;
        loadedData->lightMarkerNode = lightMarker;
        loadedData->soundMarkerNode = soundMarker;
        loadedData->combinedObjects = combined;
        FUN_1403e2f50();
        FUN_1403be530();
        FUN_1403c0770();
        if (!DAT_145a73360->IsLoading() && !DAT_145a73360->IsSaving()) {
            bool startedLoad = (DAT_146a8c8bc & 1) == 0;
            DAT_146a8c8bc |= 1;
            bool wasUpdating = (DAT_146a8c8bc & 8) != 0;
            DAT_146a8c8bc |= 8;
            FUN_140cdc280(DAT_145a73360, false);
            if (wasUpdating) DAT_146a8c8bc |= 8;
            else DAT_146a8c8bc &= ~8u;
            if (!startedLoad) DAT_146a8c8bc |= 1;
            else DAT_146a8c8bc &= ~1u;
        }
        cellState = Loaded;
        combined.reset();
        soundMarker.reset();
        lightMarker.reset();
    }
    PortalGraph* graph = FUN_1403c2a00();
    if (graph && !graph->sharedGeometry.ptr) {
        NiNode* portal = NiNode::Create();
        FixedString name;
        portal->FUN_141b97820(*FUN_141b41d40(&name, "Shared Portal Geometry"));
        FUN_141b41e60(&name);
        portal->SetAlwaysDraw(true);
        portal->SetFixedBound(true);
        graph->sharedGeometry = portal;
    }
    cellContext.Restore();
    return root;
}
}   // namespace f4m_1403b2140
