// src/f4staging/f4blk_1407d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1407df190
namespace f4m_1407df190 {
void FUN_1407e2cb0(); // the callback
void FUN_1401d0bf0(void* object, void (*callback)());

// Reasoned: runs FUN_1401d0bf0 on the object with the fixed callback (the owner is not used).
struct FUN_1407df190_Owner
{
    void FUN_1407df190(void* object);
};

void FUN_1407df190_Owner::FUN_1407df190(void* object)
{
    if (object)
        FUN_1401d0bf0(object, FUN_1407e2cb0);
}
}   // namespace f4m_1407df190

// @f4 0x1407df1b0
namespace f4m_1407df1b0 {
extern "C" void FUN_1407e33f0(void* param_rcx, void* param_rdx);

void FUN_1407df1b0(void* param_rcx, void* param_rdx)
{
    void* stack_buffer;
    FUN_1407e33f0(param_rdx, &stack_buffer);
}
}   // namespace f4m_1407df1b0

// @f4 0x1407df680
namespace f4m_1407df680 {
// NiAVObject stand-in; slot 45 (0x168) is SetAppCulled, bit 0 of flags is the app-culled flag.
struct NiAVObject_1407df680 { // src: CommonLibF4 NiAVObject.h
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void SetAppCulled(bool appCulled); // 0x168 slot // src: CommonLibF4 NiAVObject.h

    uint8_t pad08[0x100];
    uint64_t flags; // 0x108, bit 0 = app culled // src: CommonLibF4 NiAVObject.h
};

// TESWaterObject: NiRefObject base, NiPlane kWaterPlane, spWaterObject at 0x20. // src: PDB 1.10.155
struct TESWaterObject_1407df680 { // src: PDB 1.10.155
    uint8_t unk00[0x20];
    NiAVObject_1407df680* spWaterObject; // +0x20
};

// WaterObjects: element buffer at 0x18, element count at 0x28 of the system.
struct WaterObjectArray_1407df680 { // src: reasoned
    TESWaterObject_1407df680** data; // +0x18
    uint32_t capacity;               // +0x20
    uint32_t pad24;                  // +0x24
    uint32_t size;                   // +0x28
    uint32_t pad2C;                  // +0x2c
};

class TESWaterSystem { // src: PDB 1.10.155
public:
    void DisplayWater(bool abVisible, bool abLOD, bool abInverseCull); // src: PC_PDB_2019 0x1407df680

    uint8_t unk00[8];               // singleton base
    void* pTag;                     // 0x08
    int iAccumulationCount;         // 0x10
    int iGlobalGetWaterGeometryCount; // 0x14
    WaterObjectArray_1407df680 WaterObjects; // 0x18
    uint8_t unk30[0x82];            // 0x30..0xb2
    bool bWaterVisible;             // 0xb2
};

// src: reasoned
static __forceinline void ApplyNodeVisibility(NiAVObject_1407df680* node, bool abVisible, bool lod, bool abInverseCull)
{
    if (lod) {
        if (abInverseCull)
            node->SetAppCulled(!(node->flags & 1));
        else
            node->SetAppCulled(!abVisible);
    } else {
        if (abInverseCull)
            node->SetAppCulled(!(node->flags & 1));
        else
            node->SetAppCulled(!abVisible);
    }
}

// src: PC_PDB_2019 0x1407df680
void TESWaterSystem::DisplayWater(bool abVisible, bool abLOD, bool abInverseCull)
{
    bWaterVisible = abVisible;

    for (uint32_t i = 0; i < WaterObjects.size; ++i) {
        NiAVObject_1407df680* node = WaterObjects.data[i]->spWaterObject;
        ApplyNodeVisibility(node, abVisible, abLOD, abInverseCull);
    }
}
}   // namespace f4m_1407df680

// @f4 0x1407df720
namespace f4m_1407df720 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* FUN_1407df720(Obj* self) { return self->m_value; }
}   // namespace f4m_1407df720

// @f4 0x1407df730
namespace f4m_1407df730 {
extern "C" void* DAT_1458d0aa8;
extern "C" void FUN_1427af590(void* a, void* b);
extern "C" void FUN_141b98df0(void* p);

struct RefCounted_1407df730 {
    void* vtable;
    volatile long refCount;
};

struct Cls_1407df730 {
    uint8_t unk00[0x88];
    RefCounted_1407df730* ptr88;
};

extern "C" void FUN_1407df730(Cls_1407df730* self)
{
    RefCounted_1407df730* p = self->ptr88;
    if (p != nullptr) {
        FUN_1427af590(DAT_1458d0aa8, p);
        FUN_141b98df0(self->ptr88);
    }
    RefCounted_1407df730* q = self->ptr88;
    if (q != nullptr) {
        self->ptr88 = nullptr;
        if (_InterlockedDecrement(&q->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(q);
            typedef void (*Fn)(RefCounted_1407df730*);
            Fn fn = reinterpret_cast<Fn>(vtbl[1]);
            fn(q);
        }
    }
}
}   // namespace f4m_1407df730

// @f4 0x1407df7a0
namespace f4m_1407df7a0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void FUN_1407df7a0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1407df7a0

// @f4 0x1407df7b0
namespace f4m_1407df7b0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);

uint64_t FUN_1407df7b0(int64_t argument1,int64_t *argument2)



{

  int64_t *value1;

  int64_t value2;

  

  if (argument2 != (int64_t *)0x0) {

    value1 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x460)))((uint64_t)(argument2));

    if (value1 != (int64_t *)0x0) {

      *(int *)(argument1 + 0x14) = *(int *)(argument1 + 0x14) + 1;

      value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x20)))((uint64_t)(value1));

      if ((value2 != 0) && (value1 = *(int64_t **)value1[0x25], value1 != (int64_t *)0x0)) {

        value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x20)))((uint64_t)(value1));

        if (value2 != 0) {

          return *(uint64_t *)value1[0x25];

        }

      }

    }

  }

  return 0;

}
}   // namespace f4m_1407df7b0

// @f4 0x1407df830
namespace f4m_1407df830 {
extern uint8_t DAT_14609a070[]; // the NiRTTI of the graph type checked for

struct FUN_1407df830_State
{
    uint8_t unk00[0x10];
    int32_t mode; // 0x10
};

struct FUN_1407df830_Inner
{
    uint8_t              unk00[0x18];
    FUN_1407df830_State* state; // 0x18
};

// The reference's 3D/graph object (GetRTTI is virtual 0x10).
class FUN_1407df830_Graph
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void* GetRTTI();

    uint8_t              unk08[0x138];
    FUN_1407df830_Inner* inner; // 0x140
};

struct FUN_1407df830_Ref
{
    uint8_t              unk00[0x28];
    FUN_1407df830_Graph* graph; // 0x28
};

void* FUN_140d3c6b0();
bool  FUN_1401cf520(FUN_1407df830_Ref* ref, void* value);

// Reasoned: for a graph of the checked type, whether its state is mode 1; otherwise the general check.
struct FUN_1407df830_Handler
{
    bool FUN_1407df830(FUN_1407df830_Ref* ref);
};

bool FUN_1407df830_Handler::FUN_1407df830(FUN_1407df830_Ref* ref)
{
    if (ref)
    {
        if (ref->graph && ref->graph->GetRTTI() == DAT_14609a070)
            return ref->graph->inner->state->mode == 1;
        return FUN_1401cf520(ref, FUN_140d3c6b0());
    }
    return false;
}
}   // namespace f4m_1407df830

// @f4 0x1407df8a0
namespace f4m_1407df8a0 {
struct NiRTTI;
class BSGeometry;
class NiNode;
class NiSwitchNode;
class NiCamera;
class NiVisibleArray;
class BSMultiBoundRoom;
class TESObjectCELL;

class NiBound {
public:
    NiPoint3 center;
    float radius;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual void ReservedVirtual7();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
    unsigned char reserved[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    enum { kAppCulled = 1 };
    NiNode* parent;
    unsigned char localAndWorldTransforms[0x80];
    NiBound worldBound;
    unsigned char previousWorldTransform[0x48];
    uint64_t flags;
    unsigned char reserved[0x10];
};

class NiNode : public NiAVObject {
    unsigned char children[0x20];
};

class BSFadeNode : public NiNode {
public:
    unsigned char fadeData[0x60];
    float currentFade;
};

class BSShaderProperty {
public:
    unsigned char shaderState[0x48];
    BSFadeNode* fadeNode;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    void* alphaProperty;
    BSShaderProperty* shaderProperty;
};

class BSPortal : public NiAVObject {
public:
    unsigned char portalData[0x10];
    BSMultiBoundRoom* rooms[2];
};

class BSPortalSharedNode : public NiNode {
public:
    unsigned char sharedNodeData[0x18];
    BSPortal* portal;
};

class BSMultiBoundShape : public NiObject {
public:
    enum Visibility { kUntested, kVisible, kCulled };
    Visibility visibility;
};

class BSMultiBoundAABB : public BSMultiBoundShape {};

class BSMultiBound {
public:
    unsigned char baseData[0x18];
    BSMultiBoundShape* shape;
};

class BSMultiBoundNode : public NiNode {
public:
    BSMultiBound* multiBound;
};

class BSMultiBoundRoom : public BSMultiBoundNode {};

class NiCullingProcess {
public:
    virtual ~NiCullingProcess();

private:
    // Slots preceding the visibility interface are not needed here.
    virtual void ReservedVirtual01();
    virtual void ReservedVirtual02();
    virtual void ReservedVirtual03();
    virtual void ReservedVirtual04();
    virtual void ReservedVirtual05();
    virtual void ReservedVirtual06();
    virtual void ReservedVirtual07();
    virtual void ReservedVirtual08();
    virtual void ReservedVirtual09();
    virtual void ReservedVirtual10();
    virtual void ReservedVirtual11();
    virtual void ReservedVirtual12();
    virtual void ReservedVirtual13();
    virtual void ReservedVirtual14();
    virtual void ReservedVirtual15();
    virtual void ReservedVirtual16();
    virtual void ReservedVirtual17();
    virtual void ReservedVirtual18();
    virtual void ReservedVirtual19();
    virtual void ReservedVirtual20();
    virtual void ReservedVirtual21();
    virtual void ReservedVirtual22();
    virtual void ReservedVirtual23();
    virtual void ReservedVirtual24();

public:
    virtual void Process(NiAVObject* object);
    virtual void Process(const NiCamera* camera, NiAVObject* object, NiVisibleArray* visible);
    virtual void AppendVirtual(BSGeometry& geometry);

    unsigned char cullingData[0x94];
    uint32_t activePlaneState;
};

class BSCullingProcess : public NiCullingProcess {
    virtual void ReservedVirtual28();
    virtual void ReservedVirtual29();
    virtual void ReservedVirtual30();

public:
    virtual bool TestBaseVisibility(const NiBound& bound) const;
    bool TestBaseVisibility(BSMultiBoundShape& bound);
};

class TreeContext;

class ConditionTree {
public:
    bool WalkToLeaf(TreeContext* context);

    unsigned char treeData[0xcc];
    bool includesBaseFrustum;
    unsigned char reserved[3];
};

class BSCompoundFrustum : public ConditionTree {
public:
    void GetActivePlaneState(int* __restrict state, unsigned int capacity);
    void SetActivePlaneState(int* state, unsigned int capacity);
    bool Process(NiAVObject* object);
};

extern const NiRTTI DAT_145fff0b8; // BSMultiBoundRoom
extern const NiRTTI DAT_146098dd0; // BSPortalSharedNode
extern const NiRTTI DAT_14609a070; // BSMultiBoundNode

class BSPortalGraphEntry {
    friend class TESWaterSystem;

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* key) const;

private:
    unsigned char visibilityData[0x68];
    BSCompoundFrustum exteriorFrustum;
    bool hasExteriorFrustum;
};

class TESWorldSpace {
public:
    enum { kNoSky = 0x40 };
    unsigned char worldSpaceData[0x88];
    uint8_t flags;
};

class TES {
public:
    TESWorldSpace* GetWorldSpace() const;

    unsigned char cellData[0x58];
    TESObjectCELL* interiorCell;
};

class Main {
public:
    BSPortalGraphEntry* GetCameraPortalGraphEntry();
};

class ShadowSceneNode {
public:
    void UpdateMultiboundVisibility(BSMultiBoundShape* shape, const NiPoint3& eye, BSCullingProcess& culler);
    void UpdateMultiboundVisibility(BSMultiBoundNode* node, const NiPoint3& eye, BSCullingProcess& culler);
};

class BSShaderUtil {
public:
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& eye, NiCullingProcess& culler,
                                                         BSMultiBoundShape* shape);
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& eye, NiCullingProcess& culler,
                                                         BSMultiBound* bound);
};

class WaterBounds : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSMultiBoundAABB* operator[](uint32_t index) const {
        return static_cast<BSMultiBoundAABB* const*>(data)[index];
    }
};

class TESWaterObject {
public:
    unsigned char waterData[0x20];
    NiAVObject* object;
    unsigned char reflectionData[0x28];
    WaterBounds bounds;
};

class TESWaterSystem {
public:
    bool ComputeWaterVisibility(TESWaterObject* water, const NiPoint3& eye, BSCullingProcess* culler);
    bool IsWaterObjectVisible(NiAVObject* object);

private:
    unsigned char waterSystemData[0xa0];
    TESWorldSpace* worldSpace;
};

extern TES* DAT_145aa4288;
extern Main* DAT_145aa4278;
extern ShadowSceneNode* DAT_146721b70;

// src: PC_PDB_2019 0x1407df8a0
bool TESWaterSystem::ComputeWaterVisibility(TESWaterObject* water, const NiPoint3& eye, BSCullingProcess* culler) {
    NiAVObject* object = water->object;
    BSGeometry* geometry = object->IsGeometry();
    BSMultiBoundNode* boundNode = static_cast<BSMultiBoundNode*>(object->parent);
    bool passesFade = true;
    BSFadeNode* fadeNode = nullptr;
    if (geometry && geometry->m_uiRefCount > 1 && geometry->shaderProperty) {
        fadeNode = geometry->shaderProperty->fadeNode;
        passesFade = !(fadeNode->currentFade <= 0.01f);
    }

    TESWorldSpace* currentWorld = worldSpace;
    if (!currentWorld) {
        currentWorld = DAT_145aa4288->GetWorldSpace();
    }

    bool visible;
    if (fadeNode && (DAT_145aa4288->interiorCell || (currentWorld && (currentWorld->flags & TESWorldSpace::kNoSky)))) {
        if (fadeNode->parent) {
            BSPortalGraphEntry* cameraEntry = DAT_145aa4278->GetCameraPortalGraphEntry();
            NiNode* parent = fadeNode->parent;
            BSCompoundFrustum* frustum;
            if (parent && parent->GetRTTI() == &DAT_145fff0b8) {
                frustum = cameraEntry->GetVisibilityFromMap(parent);
            } else if (parent && parent->GetRTTI() == &DAT_146098dd0) {
                BSPortalSharedNode* sharedNode = static_cast<BSPortalSharedNode*>(parent);
                frustum = cameraEntry->GetVisibilityFromMap(sharedNode);
                if (!frustum) {
                    const BSPortal* portal = sharedNode->portal;
                    const BSMultiBoundRoom* room = portal->rooms[0];
                    frustum = cameraEntry->GetVisibilityFromMap(room);
                }
                if (!frustum) {
                    const BSPortal* portal = sharedNode->portal;
                    const BSMultiBoundRoom* room = portal->rooms[1];
                    frustum = cameraEntry->GetVisibilityFromMap(room);
                }
            } else {
                frustum = cameraEntry->hasExteriorFrustum ? &cameraEntry->exteriorFrustum : nullptr;
            }
            if (frustum) {
                int activePlanes[256];
                if (water->bounds.size > 0) {
                    uint32_t index = 0;
                    visible = false;
                    do {
                        frustum->GetActivePlaneState(activePlanes, 256);
                        BSMultiBoundShape* shape = water->bounds[index];
                        const uint32_t basePlaneState = culler->activePlaneState;
                        bool shapeVisible = frustum->includesBaseFrustum || culler->TestBaseVisibility(*shape);
                        if (shapeVisible) {
                            shapeVisible = frustum->WalkToLeaf(reinterpret_cast<TreeContext*>(shape));
                        }
                        shape->visibility = shapeVisible ? BSMultiBoundShape::kVisible : BSMultiBoundShape::kCulled;
                        visible |= shapeVisible;
                        frustum->SetActivePlaneState(activePlanes, 256);
                        culler->activePlaneState = basePlaneState;
                    } while (++index < water->bounds.size && !visible);
                } else {
                    frustum->GetActivePlaneState(activePlanes, 256);
                    const uint32_t basePlaneState = culler->activePlaneState;
                    if (!frustum->includesBaseFrustum && !culler->TestBaseVisibility(object->worldBound)) {
                        goto culled;
                    }
                    visible = true;
                    if (!frustum->Process(object)) {
                    culled:
                        visible = false;
                    }
                    frustum->SetActivePlaneState(activePlanes, 256);
                    culler->activePlaneState = basePlaneState;
                }
            } else {
                visible = false;
            }
        } else {
            visible = false;
            for (uint32_t index = 0; index < water->bounds.size && !visible; ++index) {
                BSMultiBoundShape* shape = water->bounds[index];
                visible = culler->TestBaseVisibility(*shape);
                shape->visibility = visible ? BSMultiBoundShape::kVisible : BSMultiBoundShape::kCulled;
            }
        }
        if (boundNode) {
            boundNode->multiBound->shape->visibility = visible ? BSMultiBoundShape::kVisible : BSMultiBoundShape::kCulled;
        }
    } else {
        ShadowSceneNode* shadowScene = DAT_146721b70;
        if (!(object->flags & NiAVObject::kAppCulled) && passesFade && object->parent &&
            object->parent->GetRTTI() == &DAT_14609a070) {
            visible = true;
            if (water->bounds.size > 0) {
                if (boundNode) {
                    boundNode->multiBound->shape->visibility = BSMultiBoundShape::kCulled;
                }
                for (uint32_t index = 0; index < water->bounds.size; ++index) {
                    BSMultiBoundShape* shape = water->bounds[index];
                    shape->visibility = BSMultiBoundShape::kUntested;
                    shadowScene->UpdateMultiboundVisibility(shape, eye, *culler);
                    if (shape->visibility == BSMultiBoundShape::kVisible) {
                        visible = BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(eye, *culler, shape);
                        if (visible) {
                            if (boundNode) {
                                boundNode->multiBound->shape->visibility = BSMultiBoundShape::kVisible;
                            }
                            break;
                        }
                    } else {
                        visible = false;
                    }
                }
            } else if (boundNode) {
                boundNode->multiBound->shape->visibility = BSMultiBoundShape::kUntested;
                shadowScene->UpdateMultiboundVisibility(boundNode, eye, *culler);
                visible = IsWaterObjectVisible(water->object);
                if (visible) {
                    visible = BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(eye, *culler, boundNode->multiBound);
                }
            }
        } else {
            visible = false;
        }
    }
    return visible;
}
}   // namespace f4m_1407df8a0

// @f4 0x1407dfe70
namespace f4m_1407dfe70 {
// src: PC_PDB_2019 0x1407dfe70

struct TESWaterReflections
{
    uint8_t unk00[0x10];
    uint16_t flags;
};

struct TESWaterSystem
{
    uint8_t unk00[0x30];
    TESWaterReflections** reflectionList;
    uint8_t unk38[8];
    uint32_t reflectionCount;

    TESWaterReflections* FindWaterReflectionSkyOnly();
};

TESWaterReflections* TESWaterSystem::FindWaterReflectionSkyOnly()
{
    uint32_t count = this->reflectionCount;
    for (uint32_t i = 0; i < count; ++i)
    {
        TESWaterReflections* reflection = this->reflectionList[i];
        uint16_t flags = reflection->flags;
        const bool isSky = ((flags >> 8) & 1) != 0;
        const bool bit5 = ((flags >> 5) & 1) != 0;
        const bool bit6 = ((flags >> 6) & 1) != 0;
        const bool bit7 = ((flags >> 7) & 1) != 0;
        const bool bit10 = ((flags >> 10) & 1) != 0;
        const bool bit9 = ((flags >> 9) & 1) != 0;
        if (isSky && !bit5 && !bit6 && !bit7 && !bit10 && !bit9)
        {
            return this->reflectionList[i];
        }
    }
    return 0;
}
}   // namespace f4m_1407dfe70

// @f4 0x1407dfef0
namespace f4m_1407dfef0 {
struct Entry_1407dfef0
{
    char pad[0x10];
    uint8_t flags;
};

struct Arr_1407dfef0 : BSTArrayHeapAllocator, BSTArrayBase
{
    Entry_1407dfef0*& operator[](uint32_t i) { return ((Entry_1407dfef0**)data)[i]; }
};
struct Holder_1407dfef0
{
    char pad[0x30];
    Arr_1407dfef0 arr;
};

Entry_1407dfef0* FUN_1407dfef0(Holder_1407dfef0* self, bool alt)
{
    for (uint32_t i = 0; i < self->arr.size; ++i) {
        uint8_t bit = !alt ? self->arr[i]->flags >> 2 : self->arr[i]->flags >> 1;
        if (bit & 1) return self->arr[i];
    }
    return 0;
}
}   // namespace f4m_1407dfef0

// @f4 0x1407dff50
namespace f4m_1407dff50 {
struct Entry
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Container
{
    uint8_t unknown000[0x48];
    Entry** entries;
    uint8_t unknown050[0x8];
    uint32_t count;
};

Entry* FUN_1407dff50(Container* object, void* value)
{
    uint32_t count = object->count;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (object->entries[index]->unknown018 == value)
            return object->entries[index];
    }
    return 0;
}
}   // namespace f4m_1407dff50

// @f4 0x1407dfff0
namespace f4m_1407dfff0 {
struct ExtraData_1407dfff0;
struct Handler_1407dfff0;
struct Queue_1407dfff0;

struct LocalData_1407dfff0
{
    float weight;                     
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint32_t unk18;                   
};

struct Target_1407dfff0
{
    uint8_t unk00[0x1a8];             
    float weight;                     
};

bool FUN_1404932b0(Target_1407dfff0* target);
void FUN_141ba3be0(ExtraData_1407dfff0* extra, LocalData_1407dfff0* data);

struct VTableBase_1407dfff0
{
    virtual void unk00() = 0;         
    virtual void unk08() = 0;         
    virtual void unk10() = 0;         
    virtual void unk18() = 0;         
    virtual void unk20() = 0;         
    virtual void unk28() = 0;         
    virtual void unk30() = 0;         
    virtual void unk38() = 0;         
    virtual void unk40() = 0;         
    virtual void unk48() = 0;         
    virtual void unk50() = 0;         
    virtual void unk58() = 0;         
    virtual void unk60() = 0;         
    virtual void unk68() = 0;         
    virtual void unk70() = 0;         
    virtual void unk78() = 0;         
    virtual void unk80() = 0;         
    virtual void unk88() = 0;         
    virtual void unk90() = 0;         
    virtual void unk98() = 0;         
    virtual void unka0() = 0;         
    virtual void unka8() = 0;         
    virtual void unkb0() = 0;         
    virtual void unkb8() = 0;         
    virtual void unkc0() = 0;         
    virtual void unkc8() = 0;         
    virtual void unkd0() = 0;         
    virtual void unkd8() = 0;         
    virtual void unke0() = 0;         
    virtual void unke8() = 0;         
    virtual void unkf0() = 0;         
    virtual void unkf8() = 0;         
    virtual void unk100() = 0;        
    virtual void unk108() = 0;        
    virtual void unk110() = 0;        
    virtual void unk118() = 0;        
    virtual void unk120() = 0;        
    virtual void unk128() = 0;        
    virtual void unk130() = 0;        
    virtual void unk138() = 0;        
    virtual void unk140() = 0;        
    virtual void unk148() = 0;        
    virtual void unk150() = 0;        
    virtual void unk158() = 0;        
    virtual void unk160() = 0;        
    virtual void unk168() = 0;        
    virtual void unk170() = 0;        
    virtual void unk178() = 0;        
    virtual void unk180() = 0;        
    virtual void unk188() = 0;        
    virtual void unk190() = 0;        
    virtual void unk198() = 0;        
    virtual void unk1a0() = 0;        
    virtual void unk1a8() = 0;        
    virtual void unk1b0() = 0;        
    virtual void unk1b8() = 0;        
    virtual void unk1c0() = 0;        
    virtual void unk1c8() = 0;        
};

struct Map_1407dfff0 : VTableBase_1407dfff0
{
    virtual void setData(ExtraData_1407dfff0* extra, bool flag) = 0;  
};

struct Value_1407dfff0 : VTableBase_1407dfff0
{
    virtual void unk1d0() = 0;        
    virtual void unk1d8() = 0;        
    virtual void unk1e0() = 0;        
    virtual void unk1e8() = 0;        
    virtual void unk1f0() = 0;        
    virtual void unk1f8() = 0;        
    virtual void unk200() = 0;        
    virtual void unk208() = 0;        
    virtual void unk210() = 0;        
    virtual void unk218() = 0;        
    virtual void unk220() = 0;        
    virtual void unk228() = 0;        
    virtual void unk230() = 0;        
    virtual void unk238() = 0;        
    virtual void unk240() = 0;        
    virtual void unk248() = 0;        
    virtual void unk250() = 0;        
    virtual void* getValue() = 0;     
};

Handler_1407dfff0* FUN_140493970(Target_1407dfff0* target);
Value_1407dfff0* FUN_14048aa30(Handler_1407dfff0* handler);

void FUN_1407de5a0(void* output, void* context, void* value, float weight, uint64_t arg5, uint8_t arg6, uint8_t arg7);

struct Object_1407dfff0
{
    uint8_t unk00[0x20];              
    float weight;                     
};

Object_1407dfff0* FUN_1407dfe70(void* output);

extern float DAT_142c48d68;
extern Queue_1407dfff0* DAT_1458d0aa8;

void FUN_1427af460(Queue_1407dfff0* queue, ExtraData_1407dfff0* extra);
void FUN_1407e01e0(void* output);

void FUN_1407dfff0(void* output, void* context, Target_1407dfff0* target, Map_1407dfff0* map, ExtraData_1407dfff0* extra, uint8_t useOverride)
{
    if (!target)
        return;

    if (FUN_1404932b0(target))
        return;

    uint64_t zero = 0;

    if (extra)
    {
        LocalData_1407dfff0 data;
        data.unk08 = zero;
        data.unk10 = zero;
        data.unk18 = (uint32_t)zero;
        data.weight = 0.0f;
        FUN_141ba3be0(extra, &data);
    }

    Value_1407dfff0* value = FUN_14048aa30(FUN_140493970(target));
    void* result = value->getValue();

    if (useOverride != (uint8_t)zero)
    {
        FUN_1407de5a0(output, context, result, target->weight, zero, (uint8_t)zero, (uint8_t)zero);
    }
    else
    {
        float weight = DAT_142c48d68;
        Object_1407dfff0* config = FUN_1407dfe70(output);
        if (config)
            weight = config->weight;
        FUN_1407de5a0(output, context, result, weight, zero, (uint8_t)zero, (uint8_t)zero);
    }

    map->setData(extra, true);
    FUN_1427af460(DAT_1458d0aa8, extra);
    FUN_1407e01e0(output);
}
}   // namespace f4m_1407dfff0
