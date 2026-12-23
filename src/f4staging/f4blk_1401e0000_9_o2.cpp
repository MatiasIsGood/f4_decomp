// src/f4staging/f4blk_1401e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x1401e95f0
namespace f4m_1401e95f0 {
extern unsigned char DAT_14384fd30[];
extern unsigned char DAT_145c08f00[];
extern unsigned char DAT_1461e0900[];
extern void* DAT_146721b70;

struct VatsEffectTarget;
struct NiNodeLite;
struct BSGeometryLite;

struct AccumulatorData
{
    char pad[0x558];
    void* pActiveShadowSceneNode;
    int eRenderMode;
};
extern AccumulatorData* DAT_1458df5b8;
extern VatsEffectTarget** DAT_1458df4c8;
extern unsigned DAT_1458df4d8;

struct BSCullingProcess
{
    char pad[0x198];
};

struct BSGeometrySegmentData
{
    char pad[0x2c];
    int segmentCount;
    char pad2[0xd];
    unsigned char flag;
};

struct NiNodeLite
{
    char pad[0x128];
    void** children;
    unsigned short pad2;
    unsigned short childCount;
};

struct NiAVObjectLite
{
    virtual void dtr() {}
    virtual void DeleteThis() {}
    virtual void* GetRTTI() { return nullptr; }
    virtual void* IsNode() { return nullptr; }
    virtual NiNodeLite* IsNode_2() { return nullptr; }
    virtual void* IsSwitchNode() { return nullptr; }
    virtual void* IsFadeNode() { return nullptr; }
    virtual void* IsMultiBoundNode() { return nullptr; }
    virtual BSGeometryLite* IsGeometry() { return nullptr; }
};

struct BSGeometryLite
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual BSGeometrySegmentData* GetSegmentData() { return nullptr; }
};

struct VatsEffectTarget
{
    unsigned int refCount;
    unsigned int pad0;
    unsigned int allocFlags;
    unsigned int pad1;
    void* objectsData;
    char inlineRest[0x18];
    unsigned int segmentCount;
    unsigned int pad2;
    char parts[8];
};

struct MaxSegmentVisitor
{
    unsigned int* uimaxSegmentCount;
};

struct RenderHighlightedPart
{
    VatsEffectTarget* rtarget;
    void** apCamera;
    BSCullingProcess* culler;
};

void FUN_141ccde90(__int64, int);
void FUN_141ccdf10(__int64);
void FUN_141ccdf70(__int64, __int64);
void FUN_141d0b760(__int64);
void FUN_141d0b770(__int64, float, float, float, float);
void FUN_141d318b0(__int64, int, int, int);
void FUN_141d31940(__int64, int, int, int, bool);
void FUN_141d31ac0(__int64);
void FUN_141d32ae0(__int64, int);
void FUN_141d32b50(__int64, int);
void FUN_1427d63c0(int);
int FUN_1401ea1d0(__int64, int);
void FUN_1401ea820(__int64, int, int);
int FUN_1401eb990(void*, MaxSegmentVisitor*);
char FUN_141b42100(__int64, __int64);
__int64 FUN_141b9a770(__int64, int);

void FUN_1401e95f0(void* apCamera)  // VatsEffectControl::RenderDebugMask  // src: PDB 1.10.155
{
    unsigned int i;
    unsigned int maxSegments;
    FUN_141d0b770((__int64)DAT_1461e0900, 0.0f, 0.0f, 0.0f, 0.0f);
    FUN_141d318b0((__int64)DAT_14384fd30, 0, 15, 0);
    FUN_141d32ae0((__int64)DAT_14384fd30, 4);
    FUN_141d31940((__int64)DAT_14384fd30, 4, 0, 0, false);
    FUN_141d31ac0((__int64)DAT_14384fd30);
    FUN_141d0b760((__int64)DAT_1461e0900);

    BSCullingProcess culler;
    RenderHighlightedPart lambda;
    MaxSegmentVisitor visitor;
    FUN_141ccde90((__int64)&culler, 0);
    FUN_141ccdf70((__int64)&culler, (__int64)DAT_1458df5b8);
    DAT_1458df5b8->pActiveShadowSceneNode = DAT_146721b70;
    FUN_1427d63c0(0x22);
    i = 0;
    DAT_1458df5b8->eRenderMode = 0x22;

    for (i = 0; i < DAT_1458df4d8; ++i)
    {
        maxSegments = 0;
        unsigned int segIndex = 0;
        VatsEffectTarget* target = DAT_1458df4c8[i];
        if (target->segmentCount > 0u)
        {
            do
            {
                void** objects = &target->objectsData;
                if ((target->allocFlags & 0x80000000u) == 0)
                    objects = *(void***)objects;
                NiAVObjectLite* segmentObj = (NiAVObjectLite*)objects[segIndex];

                unsigned int geoMax = 0;
                if (segmentObj)
                {
                    unsigned int visitControl = 0;
                    visitor.uimaxSegmentCount = &geoMax;
                    BSGeometryLite* geometry = segmentObj->IsGeometry();
                    if (geometry)
                    {
                        BSGeometrySegmentData* segData = geometry->GetSegmentData();
                        if (segData)
                        {
                            unsigned int candidate = 1;
                            if (segData->flag == 0)
                                candidate = segData->segmentCount;
                            if (*visitor.uimaxSegmentCount > candidate)
                                candidate = *visitor.uimaxSegmentCount;
                            *visitor.uimaxSegmentCount = candidate;
                        }
                    }
                    else
                    {
                        NiNodeLite* node = segmentObj->IsNode_2();
                        if (node)
                        {
                            unsigned int childCount = node->childCount;
                            unsigned int childIndex = 0;
                            if (childCount != 0)
                            {
                                unsigned __int64 byteOffset = 0;
                                do
                                {
                                    if (visitControl == 1)
                                        break;
                                    unsigned __int64 childrenAddr = (unsigned __int64)node->children;
                                    unsigned __int64 childAddr = childrenAddr + byteOffset;
                                    void* child = *(void**)childAddr;
                                    visitControl = FUN_1401eb990(child, &visitor);
                                    ++childIndex;
                                    byteOffset += 8;
                                } while (childIndex < childCount);
                            }
                        }
                    }
                }
                unsigned int tempMax = geoMax;
                if (maxSegments > tempMax)
                    tempMax = maxSegments;
                ++segIndex;
                maxSegments = tempMax;
            } while (segIndex < target->segmentCount);
        }

        for (unsigned int j = 0; j < maxSegments; ++j)
        {
            __int64 boneName = FUN_141b9a770((__int64)&target->parts, ((unsigned char)j << 16) | 0xff00);
            if (FUN_141b42100((__int64)DAT_145c08f00, boneName))
            {
                lambda.rtarget = target;
                lambda.apCamera = &apCamera;
                lambda.culler = &culler;
                FUN_1401ea820((__int64)&lambda, j, 0xff);
                unsigned int maxSub = FUN_1401ea1d0((__int64)target, j);
                unsigned int k = 0;
                if (maxSub != 0)
                {
                    do
                    {
                        FUN_1401ea820((__int64)&lambda, j, k);
                        ++k;
                    } while (k < maxSub);
                }
            }
        }
    }

    FUN_141ccdf70((__int64)&culler, 0);
    FUN_141d32b50((__int64)DAT_14384fd30, 4);
    FUN_141d31940((__int64)DAT_14384fd30, 1, 3, 0, false);
    FUN_1427d63c0(0);
    FUN_141ccdf10((__int64)&culler);
}
}   // namespace f4m_1401e95f0

// @f4 0x1401e9970
namespace f4m_1401e9970 {
// src: PC_PDB_2019 0x1401e9970

class NiAVObject;

namespace BSGraphics {
class OcclusionQuery;
}

// The engine's small array: the elements sit in the object itself until the array
// outgrows them, then a heap block is used and its pointer takes their place.
template <class T, uint32_t N>
class BSTSmallArray {
public:
    T* GetData() { return (uiFlags & 0x80000000u) ? aData : pData; }

    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    uint32_t GetSize() const { return uiSize; }

private:
    uint32_t uiFlags;       // +0x00  0x80000000: the elements are stored inline
    uint32_t uiCapacity;    // +0x04
    union {
        T aData[N];         // +0x08
        T* pData;
    };
    uint32_t uiSize;        // +0x28
};

// The segment flags of the parts of one effect target.
struct BSGeometrySegmentFlagData {
    uint64_t uiFlags[7];    // +0x00
};

// The segment state saved before the effect replaced it.
class VatsSegmentStateArray {
public:
    void* pData;            // +0x00
    uint32_t uiCapacity;    // +0x08
    uint32_t uiUnknown0C;   // +0x0C
    uint32_t uiSize;        // +0x10
};

// One actor or object the VATS effect is applied to.
class VatsEffectTarget {
public:
    uint32_t uiRefCount;                                  // +0x00
    uint32_t uiUnknown04;                                 // +0x04
    BSTSmallArray<NiAVObject*, 4> Objects;                // +0x08
    BSGeometrySegmentFlagData Parts;                      // +0x38
    VatsSegmentStateArray SavedSegmentStates;             // +0x70
    BSGraphics::OcclusionQuery* OcclusionQueries[2];      // +0x88
    uint32_t QueryResults[2];                             // +0x98
    bool bPartiallyLit;                                   // +0xA0
};

unsigned int FUN_1401e9a50(VatsEffectTarget& arTarget, NiAVObject& arObject);
unsigned int FUN_1401e9c00(VatsEffectTarget& arTarget);
bool FUN_1427bc790(NiAVObject* apObject, uint32_t aeFlag, bool abValue, bool abRecurse, uint32_t aeMask);
void FUN_1428201d0(NiAVObject* apObject);

class VatsEffectControl {
private:
    static unsigned int SetupVatsFlags(VatsEffectTarget& arTarget, bool bVatsEnabled);
};

// Flags the segments of every object of the target for the VATS shader and returns
// the number of segments set up.
unsigned int VatsEffectControl::SetupVatsFlags(VatsEffectTarget& arTarget, bool bVatsEnabled)
{
    unsigned int uiSegments = 0;

    for (uint32_t uiIndex = 0; uiIndex < arTarget.Objects.GetSize(); ++uiIndex) {
        NiAVObject*& spObject = arTarget.Objects[uiIndex];
        if (!spObject)
            continue;

        FUN_1427bc790(spObject, 0x34, bVatsEnabled, false, 0x40);

        FUN_1427bc790(spObject, 0x3B, bVatsEnabled && !arTarget.bPartiallyLit, false, 0x40);

        FUN_1428201d0(spObject);

        if (bVatsEnabled)
            uiSegments += FUN_1401e9a50(arTarget, *spObject);
        else
            uiSegments += FUN_1401e9c00(arTarget);
    }

    return uiSegments;
}
}   // namespace f4m_1401e9970

// @f4 0x1401e9c00
namespace f4m_1401e9c00 {
struct Item_1401e9c00
{
    char pad00[0x28];
    uint32_t count;             // 0x28
    uint32_t amount;            // 0x2c
    uint32_t pad30;
    uint32_t limit;             // 0x34
    char pad38[5];
    bool flag3d;                // 0x3d
};

struct Entry_1401e9c00
{
    Item_1401e9c00* item;       // 0x00
    char extra[0x38];           // 0x08
};

void FUN_141b9a900(void* extra, Item_1401e9c00* item);

struct Owner_1401e9c00
{
    char pad00[0x70];
    Entry_1401e9c00* entries;   // 0x70
    char pad78[8];
    uint32_t size;              // 0x80
    char pad84[0x20 - 4];
    bool update;                // 0xa0

    inline Entry_1401e9c00* begin() { return size == 0 ? 0 : entries; }
    inline Entry_1401e9c00* end() { return size == 0 ? 0 : entries + size; }
    uint32_t FUN_1401e9c00();
};

uint32_t Owner_1401e9c00::FUN_1401e9c00()
{
    uint32_t total = 0;
    Entry_1401e9c00* it = begin();
    Entry_1401e9c00* last = end();
    for (; it != last; ++it)
    {
        if (update)
            FUN_141b9a900(it->extra, it->item);
        Item_1401e9c00* item = it->item;
        uint32_t n;
        if (item->flag3d && item->limit > 0)
            n = 1;
        else
            n = item->count;
        total += n;
    }
    return total;
}
}   // namespace f4m_1401e9c00

// @f4 0x1401e9ca0
namespace f4m_1401e9ca0 {
namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    unsigned int QLength() const;
    const char* QString() const;
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    BSStringPool::Entry* pData;
};

struct NiRTTI;
class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSGeometry;

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNiNode();
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual void UnkSlot06();
    virtual void UnkSlot07();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;
    void* m_spControllers;
    void* m_spExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    unsigned long long m_uFlags;
    unsigned long long uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();
    T* m_pBase;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usTSize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTArray<NiAVObject*> m_kChildren;
};

class NiSwitchNode : public NiNode {
public:
    NiAVObject* GetActiveChild() const;
};

class BSShaderAccumulator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void RegisterObject(BSGeometry* apGeom);
};

extern const char* DAT_1436db8c0;
extern const NiRTTI DAT_1458d4668;
extern BSFixedString DAT_1458df538;
extern BSShaderAccumulator* DAT_1458df5b8;
extern bool DAT_146721f54;

namespace {
// src: PC_PDB_2019 0x1401e9ca0
void RegisterRecurse(NiAVObject* apObj, bool aAllowEffectShaderHighlight) {
    bool bAllow = aAllowEffectShaderHighlight;
    if (!bAllow && apObj->m_name.QLength() >= 4) {
        const char* pPrefix = DAT_1436db8c0;
        if (strncmp(apObj->m_name.QString(), pPrefix, 4) == 0) {
            bAllow = true;
        }
    }

    NiNode* pNode = apObj->IsNode();
    BSGeometry* pGeom = apObj->IsGeometry();
    NiSwitchNode* pSwitch = apObj->IsSwitchNode();

    if (apObj->m_uFlags & 1) {
        return;
    }

    if (pSwitch) {
        RegisterRecurse(pSwitch->GetActiveChild(), bAllow);
        return;
    }

    if (pNode && pNode->GetRTTI() != &DAT_1458d4668 && !(pNode->m_name == DAT_1458df538)) {
        for (unsigned int i = 0; i < pNode->m_kChildren.m_usESize; ++i) {
            NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
            if (pChild) {
                RegisterRecurse(pChild, bAllow);
            }
        }
        return;
    }

    if (pGeom) {
        bool bPrev = DAT_146721f54;
        DAT_146721f54 = bAllow;
        DAT_1458df5b8->RegisterObject(pGeom);
        DAT_146721f54 = bPrev;
    }
}
}
}   // namespace f4m_1401e9ca0

// @f4 0x1401e9df0
namespace f4m_1401e9df0 {
struct ObjectType;
struct SceneNode;
struct SceneOperation;
struct SceneOperationContext;

struct SceneObject {
    virtual void DeleteThis();
    virtual void Dispose();
    virtual const ObjectType* GetType() const;
    virtual void* AsObject();
    virtual SceneNode* AsNode();
};

struct SceneNode : SceneObject {
    unsigned char nodeState[0x120];
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childSlots;
};

extern const ObjectType DAT_1458d4668;
void FUN_14281ade0(SceneOperation* operation, SceneObject* object,
    SceneOperationContext* context, bool includeChildren);

void FUN_1401e9df0(SceneOperation* operation, SceneObject* object, SceneOperationContext* context)
{
    if (!object)
        return;

    SceneNode* node = object->AsNode();
    if (node)
    {
        const uint32_t childSlots = node->childSlots;
        if (childSlots)
        {
            size_t index = 0;
            size_t remaining = childSlots;
            do
            {
                object = *reinterpret_cast<SceneObject**>(reinterpret_cast<unsigned char*>(node->children) + index);
                if (!object || object->GetType() != &DAT_1458d4668)
                    FUN_14281ade0(operation, object, context, false);
                index += sizeof(SceneObject*);
            } while (--remaining);
        }
    }
    else
    {
        FUN_14281ade0(operation, object, context, false);
    }
}
}   // namespace f4m_1401e9df0

// @f4 0x1401e9ed0
namespace f4m_1401e9ed0 {
// src: PC_PDB_2019 0x1401e9ed0 (`anonymous namespace'::AccumulateVatsTarget, Shared/misc/VatsEffectControl.cpp)

class NiNode;
class BSCullingProcess;

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual NiNode* IsNode();

    bool GetAppCulled() const { return (uiFlags >> 14) & 1; }

    char unk008[0x108 - 0x8];
    unsigned __int64 uiFlags;  // 108
};

class NiCamera : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    unsigned int uiCapacity : 31;  // 00
    unsigned int bLocal : 1;
    union
    {
        void* pHeap;
        char Local[N];
    };  // 08
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>
{
public:
    T& operator[](unsigned int auiIndex) { return ((T*)this->GetBuffer())[auiIndex]; }

    unsigned int uiSize;  // 28
};

class VatsEffectTarget
{
public:
    unsigned int uiRefCount;                         // 00
    BSTSmallArray<NiPointer<NiAVObject>, 4> Objects;  // 08
};

// Reasoned names: the object behind DAT_1458df5b8 brackets a camera pass (slots 40/41).
class BSShaderAccumulatorRegistry
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void BeginCamera(NiCamera* apCamera);
    virtual void EndCamera();
};

extern int DAT_146721ab8;
extern BSShaderAccumulatorRegistry* DAT_1458df5b8;
extern bool DAT_146721f54;

void FUN_1401e9ca0(NiNode* apNode, bool abFlag);
void FUN_1401e9df0(NiCamera* apCamera, NiAVObject* apObject, BSCullingProcess& arCuller);

namespace
{
    void AccumulateVatsTarget(NiCamera* apCamera, VatsEffectTarget& arTarget, BSCullingProcess& arCuller)
    {
        for (unsigned int i = 0; i < arTarget.Objects.uiSize; ++i) {
            NiAVObject* pObject = arTarget.Objects[i];
            NiNode* pNode;
            if (pObject->GetAppCulled() && (pNode = pObject->IsNode()) != 0 && (DAT_146721ab8 == 0x21 || DAT_146721ab8 == 0x23)) {
                DAT_1458df5b8->BeginCamera(apCamera);
                FUN_1401e9ca0(pNode, DAT_146721f54);
                DAT_1458df5b8->EndCamera();
            } else {
                FUN_1401e9df0(apCamera, arTarget.Objects[i], arCuller);
            }
        }
    }
}
}   // namespace f4m_1401e9ed0

// @f4 0x1401e9fd0
namespace f4m_1401e9fd0 {
struct Local8;
struct Local10;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Local10
{
	void* p0;
};

void FUN_1401eb990(unsigned __int64, void*);

unsigned int FUN_1401e9fd0(unsigned __int64 auiArg0)
{
	Local8 kLocal8;
	Local10 kLocal10;
	kLocal8.u0 = 0;
	if (auiArg0)
	{
	kLocal10.p0 = &kLocal8;
	FUN_1401eb990(auiArg0, &kLocal10);
	return kLocal8.u0;
	}
	return 0;
}
}   // namespace f4m_1401e9fd0
