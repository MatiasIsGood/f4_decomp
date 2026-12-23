// src/f4staging/f4blk_1403c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "NiTransform.h"

// @f4 0x1403c33d0
namespace f4m_1403c33d0 {

class TESObjectREFR;
class hkShapeWrapper;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02f18;
extern const float DAT_1459d6c00;
extern __m128 DAT_1459d6d60;
extern __m128 DAT_142c5b760;
extern __m128 DAT_143828670;
extern __m128 DAT_142c49380;
extern __m128i DAT_142c48f50;
extern const char DAT_142c630d0[];

class NiNode;
class NiAVObject;
class hknpShape;
class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class bhkNPCollisionObject;
struct hknpCollisionResult;

void FUN_141b10930(BSReadWriteLock* apLock);
void FUN_141b10bf0(BSReadWriteLock* apLock);

class NiAVObject {
public:
    virtual void VSlot000(); virtual void VSlot001(); virtual void VSlot002(); virtual void VSlot003();
    virtual NiNode* AsNode(); virtual void VSlot005(); virtual void VSlot006(); virtual hkShapeWrapper* GetShape();
};

class TESObjectREFRFormPart {
public:
    virtual void VSlot000(); virtual void VSlot001(); virtual void VSlot002(); virtual void VSlot003();
    virtual void VSlot004(); virtual void VSlot005(); virtual void VSlot006(); virtual void VSlot007();
    virtual void VSlot008(); virtual void VSlot009(); virtual void VSlot010(); virtual void VSlot011();
    virtual void VSlot012(); virtual void VSlot013(); virtual void VSlot014(); virtual void VSlot015();
    virtual void VSlot016(); virtual void VSlot017(); virtual void VSlot018(); virtual void VSlot019();
    virtual void VSlot020(); virtual void VSlot021(); virtual void VSlot022(); virtual void VSlot023();
    virtual void VSlot024(); virtual void VSlot025(); virtual void VSlot026(); virtual void VSlot027();
    virtual void VSlot028(); virtual void VSlot029(); virtual void VSlot030(); virtual void VSlot031();
    virtual void VSlot032(); virtual void VSlot033(); virtual void VSlot034(); virtual void VSlot035();
    virtual void VSlot036(); virtual void VSlot037(); virtual void VSlot038(); virtual void VSlot039();
    virtual void VSlot040(); virtual void VSlot041(); virtual void VSlot042(); virtual void VSlot043();
    virtual void VSlot044(); virtual void VSlot045(); virtual void VSlot046(); virtual void VSlot047();
    virtual void VSlot048(); virtual bool IsLoaded3D() const; virtual void VSlot050(); virtual void VSlot051();
    virtual void VSlot052(); virtual void VSlot053(); virtual void VSlot054(); virtual void VSlot055();
    virtual void VSlot056(); virtual void VSlot057(); virtual void VSlot058(); virtual void VSlot059();
    virtual void VSlot060(); virtual void VSlot061(); virtual void VSlot062(); virtual void VSlot063();
    virtual void VSlot064(); virtual void VSlot065(); virtual void VSlot066(); virtual void VSlot067();
    virtual void VSlot068(); virtual void VSlot069(); virtual void VSlot070(); virtual void VSlot071();
    virtual void VSlot072(); virtual void VSlot073(); virtual void VSlot074(); virtual void VSlot075();
    virtual void VSlot076(); virtual void VSlot077(); virtual void VSlot078(); virtual void VSlot079();
    virtual void VSlot080(); virtual void VSlot081(); virtual void VSlot082(); virtual void VSlot083();
    virtual void VSlot084(); virtual void VSlot085(); virtual void VSlot086(); virtual void VSlot087();
    virtual void VSlot088(); virtual void VSlot089(); virtual void VSlot090(); virtual void VSlot091();
    virtual void VSlot092(); virtual void VSlot093(); virtual void VSlot094(); virtual void VSlot095();
    virtual void VSlot096(); virtual void VSlot097(); virtual void VSlot098(); virtual void VSlot099();
    virtual void VSlot100(); virtual void VSlot101(); virtual void VSlot102(); virtual void VSlot103();
    virtual void VSlot104(); virtual void VSlot105(); virtual void VSlot106(); virtual void VSlot107();
    virtual void VSlot108(); virtual void VSlot109(); virtual void VSlot110(); virtual void VSlot111();
    virtual void VSlot112(); virtual void VSlot113(); virtual void VSlot114(); virtual void VSlot115();
    virtual void VSlot116(); virtual void VSlot117(); virtual void VSlot118(); virtual void VSlot119();
    virtual void VSlot120(); virtual void VSlot121(); virtual void VSlot122(); virtual void VSlot123();
    virtual void VSlot124(); virtual void VSlot125(); virtual void VSlot126(); virtual void VSlot127();
    virtual void VSlot128(); virtual void VSlot129(); virtual void VSlot130(); virtual void VSlot131();
    virtual void VSlot132(); virtual void VSlot133(); virtual void VSlot134(); virtual void VSlot135();
    virtual void VSlot136(); virtual void VSlot137(); virtual void VSlot138(); virtual void VSlot139();
    virtual NiAVObject* Get3D() const;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESObjectREFRFormPart, public BSHandleRefObject {
public:
    uint64_t unk30;
    unsigned char pad_38[0xd8 - 0x38];
    float fWaterHeight;
    RefHandle GetHandle();
};

class NiNode : public NiAVObject {
public:
    unsigned char pad_08[0x120];
    NiAVObject** m_kChildren;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }
    T* m_pObject;
};

class HandleEntry {
public:
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
    unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
    unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// Q14: the handle manager's GetSmartPointer (const handle form), defined in this unit as in the game's header
bool FUN_14000ac90(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    if (aHandle.iBits) {
        const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
        const HandleEntry& rEntry = DAT_1438cd030[uiEntryIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class hknpTriangleShape {
public:
    virtual ~hknpTriangleShape();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void deleteThisReferencedObject();
    __forceinline void removeReference()
    {
        if (m_memSizeAndFlags) {
            uint32_t uiOld;
            uint32_t uiNew;
            do {
                uiOld = m_memSizeAndRefCount;
                uiNew = (uiOld & 0xFFFF0000) | (((uiOld & 0xFFFF) - 1) & 0xFFFF);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)uiNew, (long)uiOld) != uiOld);
            if ((uiNew & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hknpMaterialId {
    hknpMaterialId() : m_value(0xffff) {}
    uint16_t m_value;
};

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

struct hknpPointQuery : public hknpCollisionQuery {
    __m128 m_position;
    float m_maxDistance;
};

struct hkRotationBlock {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
};

struct hkTransformBlock {
    hkRotationBlock m_rotation;
    __m128i m_translation;
};

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    uint32_t m_key;
    uint32_t m_size;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformBlock* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_shapeConvexRadius;
    uint32_t m_shapeIsScaled;
    uint32_t m_shapeScaleMode;
    __m128 m_shapeScale;
    __m128 m_shapeScaleOffset;
    hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale = DAT_142c5b760;
        m_shapeScaleOffset = _mm_setzero_ps();
    }
};

class hknpCollisionQueryContext {
public:
    hknpCollisionQueryContext();
    __forceinline ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpShape {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void queryPointImpl(hknpCollisionQueryContext* apContext, const hknpPointQuery& arQuery,
                                const hknpQueryFilterData& arFilterData, const hknpShapeQueryInfo& arShapeInfo,
                                class hknpCollisionQueryCollector* apCollector) const;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = DAT_143828670; }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void addHit(const hknpCollisionResult& arHit);
    uint32_t m_hints;
    __m128 m_earlyOutThreshold;
};

struct hknpBodyId {
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    uint32_t m_serialAndIndex;
};

struct hknpCollisionResultBodyInfo {
    void clear()
    {
        m_bodyId = hknpBodyId();
        m_shapeMaterialId = hknpMaterialId();
        m_shapeKey = 0xffffffff;
        m_shapeCollisionFilterInfo = 0;
        m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    uint32_t m_shapeKey;
    uint32_t m_shapeCollisionFilterInfo;
    uint64_t m_shapeUserData;
};

struct hknpCollisionResult {
    hknpCollisionResult()
    {
        m_position = _mm_setzero_ps();
        m_hitResult = 0;
        m_normal = _mm_setzero_ps();
        m_fraction = 3.40282002e+38f;
        m_queryBodyInfo.clear();
        m_hitBodyInfo.clear();
    }
    __m128 m_position;
    __m128 m_normal;
    float m_fraction;
    uint32_t m_queryType;
    hknpCollisionResultBodyInfo m_queryBodyInfo;
    hknpCollisionResultBodyInfo m_hitBodyInfo;
    uint64_t m_hitResult;
};

// Q14: the hit result lives in an intermediate base so it is initialised before the any-hit collector's vtable store.
class hknpCollisionQueryCollectorWithHit : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollectorWithHit() : m_hasHit(false) {}
    virtual ~hknpCollisionQueryCollectorWithHit() {}
    hknpCollisionResult m_hit;
    bool m_hasHit;
};

class hknpAnyHitCollector : public hknpCollisionQueryCollectorWithHit {
public:
    hknpAnyHitCollector() { m_hints = 1; }
    virtual ~hknpAnyHitCollector() {}
    virtual void addHit(const hknpCollisionResult& arHit);
};

struct hknpShapeHolder {
    hknpShape* m_pShape;
};

struct hknpWorldData {
    unsigned char pad_00[0x200];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
};

class hknpWorld {
public:
    unsigned char pad_00[0x200];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
};

class bhkWorld {
public:
    unsigned char pad_00[0x60];
    hknpWorld* spWorldNP;
};

struct hknpBodyTransformSource {
    unsigned char pad_00[0x70];
    NiTransform m_kWorld;
};

class hkMonitorStream {
public:
    struct TimerCommand {
        void setTime() { m_time0 = (uint32_t)__rdtsc(); }
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    char* getEnd() { return m_end; }
    void setEnd(char* apEnd) { m_end = apEnd; }
    void timerBegin(const char* apName)
    {
        if (memoryAvailable()) {
            TimerCommand* pCommand = reinterpret_cast<TimerCommand*>(getEnd());
            pCommand->m_commandAndMonitor = apName;
            pCommand->setTime();
            setEnd(reinterpret_cast<char*>(pCommand + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};
struct hknpShapeHolder;

class bhkPhysicsSystem {
public:
    hknpShapeHolder* FUN_141d83fb0(uint32_t auiBodyIndex);
};

struct NPCollisionPart {
    unsigned char pad_00[0x10];
    hknpBodyTransformSource* m_body;
    unsigned char pad_18[8];
    NiPointer<bhkPhysicsSystem> spPhysicsSystem;
    uint32_t iBodyIndex;
    unsigned char pad_28[4];
};

struct ChainInner {
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual int GetType();
    unsigned char pad_08[0x20];
    float fDepth;
};

struct ChainHolder {
    unsigned char pad_00[0x18];
    ChainInner* pInner;
};

class hkShapeWrapper {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual bool ContainsPoint(NiPoint3* apPoint);
    unsigned char pad_08[0x138];
    ChainHolder* pHolder;
};

struct ChainA {
    unsigned char pad_00[0x128];
    NiAVObject** pChild;
};

struct CollisionLambda {
    NPCollisionPart** ppPart;
};

void FUN_1403d1fe0(NiAVObject* apRoot, CollisionLambda& arLambda);
NPCollisionPart* FUN_141d7f660(NPCollisionPart* apPart);


__forceinline void queryPoint(hknpCollisionQueryContext* apContext, const hknpPointQuery& arQuery, const hknpShape& arTargetShape,
                              const hkTransformBlock& arTargetShapeTransform, hknpCollisionQueryCollector* apCollector)
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
    pStream->timerBegin("TtQueryPoint");
    hknpQueryFilterData targetShapeFilterData;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo.m_shapeToWorld = &arTargetShapeTransform;
    arTargetShape.queryPointImpl(apContext, arQuery, targetShapeFilterData, targetShapeInfo, apCollector);
    pStream->timerBegin(DAT_142c630d0);
}

struct LOADED_CELL_DATA {
    unsigned char pad_000[0x180];
    BSReadWriteLock kWaterLock;
    unsigned char pad_188[0x20];
    BSSimpleList<RefHandle> WaterRefs;
};

struct ScopedReadLock {
    BSReadWriteLock* m_pLock;
    ScopedReadLock(BSReadWriteLock* apLock) : m_pLock(apLock) { FUN_141b10930(apLock); }
    ~ScopedReadLock() { if (m_pLock) FUN_141b10bf0(m_pLock); }
};

class TESObjectCELL {
private:
    bool GetWaterHeightForLoadedData(LOADED_CELL_DATA* apLoadedData, bhkWorld* apWorld, const NiPoint3& arPos,
                                     float& arHeight, RefHandle* aphOutWaterRef) const;
};

// src: PC_PDB_2019 0x1403c33d0
bool TESObjectCELL::GetWaterHeightForLoadedData(LOADED_CELL_DATA* apLoadedData, bhkWorld* apWorld,
                                                const NiPoint3& arPos, float& arHeight,
                                                RefHandle* aphOutWaterRef) const
{
    bool bFound = false;
    if (apLoadedData) {
        ScopedReadLock kLock(&apLoadedData->kWaterLock);
        BSSimpleList<RefHandle>* pNode = &apLoadedData->WaterRefs;
        if (pNode) {
            do {
                NiPoint3 pt = arPos;
                NiPointer<TESObjectREFR> spref;
                FUN_14000ac90(pNode->m_item, spref);
                if (spref && spref->Get3D() && spref->IsLoaded3D()) {
                    NPCollisionPart* pcol = 0;
                    CollisionLambda kLambda = { &pcol };
                    FUN_1403d1fe0(spref->Get3D(), kLambda);
                    NiNode* pRoot = spref->Get3D()->AsNode();
                    hkShapeWrapper* pChainShape = pRoot->m_kChildren[0]->GetShape();
                    if (pcol && FUN_141d7f660(pcol)) {
                        hknpAnyHitCollector collector;
                        __m128 targetPointHK;
                        targetPointHK.m128_f32[0] = DAT_1459d6c00 * arPos.x;
                        targetPointHK.m128_f32[1] = DAT_1459d6c00 * arPos.y;
                        targetPointHK.m128_f32[2] = DAT_1459d6c00 * arPos.z;
                        targetPointHK.m128_f32[3] = 0.0f;
                        hknpPointQuery pointQuery;
                        pointQuery.m_position = targetPointHK;
                        pointQuery.m_maxDistance = 0.0f;
                        hknpCollisionQueryContext context;
                        if (apWorld && apWorld->spWorldNP) {
                            context.m_dispatcher = apWorld->spWorldNP->m_collisionQueryDispatcher;
                            hknpShapeHolder* pHolder = pcol->spPhysicsSystem->FUN_141d83fb0(pcol->iBodyIndex);
                            hknpBodyTransformSource* pBody = pcol->m_body;
                            if (pBody) {
                                hknpShape* pShape = pHolder->m_pShape;
                                const NiTransform& rWorld = pBody->m_kWorld;
                                hkTransformBlock bodyTransform;
                                bodyTransform.m_rotation.m_col0 = _mm_and_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[0].m_pt), DAT_142c49380);
                                bodyTransform.m_rotation.m_col1 = _mm_and_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[1].m_pt), DAT_142c49380);
                                bodyTransform.m_rotation.m_col2 = _mm_and_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[2].m_pt), DAT_142c49380);
                                bodyTransform.m_translation = _mm_or_si128(
                                    _mm_castps_si128(_mm_mul_ps(_mm_load_ps(&rWorld.m_Translate.x), DAT_1459d6d60)), DAT_142c48f50);
                                queryPoint(&context, pointQuery, *pShape, bodyTransform, &collector);
                            }
                        }
                        if (collector.m_hasHit) {
                            float fWater = spref->fWaterHeight;
                            if (fWater >= arHeight) {
                                arHeight = fWater;
                                if (aphOutWaterRef)
                                    *aphOutWaterRef = spref->GetHandle();
                            }
                            bFound = true;
                        }
                    } else if (pChainShape) {
                        ChainInner* pInner = pChainShape->pHolder->pInner;
                        if (pInner->GetType() == 1)
                            pt.z = pInner->fDepth;
                        if (pInner->GetType() == 2)
                            pt.z = pInner->fDepth;
                        if (pChainShape->ContainsPoint(&pt)) {
                            float fWater = spref->fWaterHeight;
                            if (fWater >= arHeight) {
                                arHeight = fWater;
                                if (aphOutWaterRef)
                                    *aphOutWaterRef = spref->GetHandle();
                            }
                            bFound = true;
                        }
                    }
                }
                pNode = pNode->m_pkNext;
            } while (pNode);
        }
}
    return bFound;
}
}   // namespace f4m_1403c33d0

// @f4 0x1403c39b0
namespace f4m_1403c39b0 {
class TESObjectREFR;
class TESObjectCELL;
class NiNode;
class BSFadeNode;
class NiCamera;
class BGSLocation;
class BGSPrimitive;
class BSOcclusionShape;
class BSExtraData;

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class C>
class NiTFlags
{
public:
    void SetBit(bool abVal, T auiMask) { if (abVal) m_uFlags |= auiMask; else m_uFlags &= ~auiMask; }
    bool GetBit(T auiMask) const { return (m_uFlags & auiMask) != 0; }
    T m_uFlags;
};

class NiAVObject;

class NiAVObject
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual NiNode* IsNode();
    virtual void Unk005();
    virtual BSFadeNode* IsFadeNode();
    uint64_t unk08[32];
    NiTFlags<uint64_t, NiAVObject> uiFlags;
};

class BSFadeNode : public NiAVObject
{
public:
    bool CheckFadeRadius(NiCamera* apCamera);
    uint64_t unk110[18];
    float fCurrentFade;
    float fCurrentDecalFade;
    uint64_t unk1A8;
    uint32_t unk1B0;
    float fFadeAlpha;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t iWriterThread;
    volatile int32_t iLock;
};

class BSReadLockGuard
{
public:
    BSReadLockGuard(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSReadLockGuard() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    uint64_t unk00[3];
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : iHandle(r.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& r) : hHandle(r.hHandle) {}
    H hHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
    BSOcclusionShape* GetOcclusionShape();
    void AddEnableStateChild(ObjectRefHandle aChild);
    void AddActivateRefChild(TESObjectREFR* apRef);
    uint64_t unk00;
    BaseExtraList kExtraList;
    BSReadWriteLock kExtraRWLock;
};

struct ChildEntry
{
    uint32_t iFormID;
    uint32_t unk04;
};

class ExtraChildList
{
public:
    uint64_t unk00[3];
    uint32_t uiFlags;
    uint32_t unk1C;
    union
    {
        ChildEntry kLocal;
        ChildEntry* pHeap;
    };
    uint32_t uiCount;
    uint32_t unk2C;
    uint32_t iParentID;
};

class TESForm
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual bool IsNavMeshObstacle() const;
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual bool IsWater() const;
    virtual void Unk050();
    virtual TESObjectREFR* AsReference();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    bool IsInitiallyDisabled() const { return (iFormFlags >> 11) & 1; }
    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t unk1B;
    uint32_t unk1C;
};

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20[34];
    uint8_t cDoorFlags;
};

class DoorTeleportData
{
public:
    TESObjectREFR* pLinkedDoor;
};

class LoadedRefData
{
public:
    uint64_t unk00[4];
    uint16_t uiFlags;
    bool IsFlagSet() const { return (uiFlags & 2) != 0; }
};

class TESObjectREFR : public TESForm
{
public:
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Get3D() const;
    void RegisterWithPrecomputedVisibility() const;
    static bool AddMasterParticleAddonNodes(NiNode* apNode, bool abForce);
    DoorTeleportData* GetTeleport() const;
    bool GetVisibleDistant() const;
    bool TracksLoadEvents() const;
    bool ShouldPlaySound();
    void AttachSound(bool abForce);
    void AddWaterRefToWaterSystem();
    void AddLight();
    ObjectRefHandle GetHandle();
    ExtraDataList* GetExtraList() const { return pExtraList; }
    BSOcclusionShape* GetOcclusionShape() const { return pExtraList->GetOcclusionShape(); }

    uint64_t unk20[19];
    TESObjectCELL* parentCell;
    uint64_t unkC0[2];
    NiPoint3 data;
    uint32_t unkDC;
    TESBoundObject* pObjectReference;
    uint64_t unkE8;
    LoadedRefData* pLoadedData;
    bool HasParticleAddonFlag() const { if (pLoadedData) return pLoadedData->IsFlagSet(); return false; }

    uint64_t unkF8;
    ExtraDataList* pExtraList;
    uint16_t unk108;
    uint8_t cLoadState;
};

class TESObjectCELL : public TESForm
{
public:
    BGSLocation* GetLocation();
    void AttachObjectToMultibounds(TESObjectREFR* apRef, bool abUpdate, bool abForce);
    void AttachToWorldRefHelper(const NiPointer<TESObjectREFR>& arspRef, bool abPreLoading) const;
};

class BGSTerrainManager
{
public:
    void SetClipVolume(BGSPrimitive* apPrimitive, const NiPoint3& arPos);
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

TESWorldSpace* FUN_1407c2e00();
void FUN_14033ecb0(TESObjectCELL* apCell);

class TESObjectDOOR
{
public:
    static void AttachTransitionCell(TESObjectREFR& arRef);
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_DEFAULT = 0
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abLoading);
    TESObjectCELL* GetSkyCell() const;
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos);
};

class ModelLoader
{
public:
    bool IsFileQueuedForCell(TESObjectCELL* apCell, bool abCheck);
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abForce);
};

extern unsigned int DAT_14374ab58;

class BGSOnActorAttachEvent
{
public:
    BGSOnActorAttachEvent(BGSLocation* apLocation, TESObjectREFR* apActor);
    static unsigned int EVENT_INDEX() { return DAT_14374ab58; }
    BGSLocation* pLocation;
    TESObjectREFR* pActor;
};

class BGSStoryEventManager
{
public:
    template <class T>
    unsigned int AddEvent(const T& arEvent) { return AddEvent(T::EVENT_INDEX(), &arEvent); }
protected:
    unsigned int AddEvent(unsigned int auiIndex, const void* apEvent);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSLoadedReferenceCollection
{
public:
    void AddReference(TESObjectREFR* apRef);
};

class BGSObjectVisibilityManager
{
public:
    void AddReference(TESObjectREFR& arRef);
};

class NavMeshObstacleManager
{
public:
    void AddObstacleForReference(TESObjectREFR* apRef);
    void OnDoorClose(TESObjectREFR* apRef);
};

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        NONE = 0,
        OPEN = 1
    };
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

namespace TESObjectREFR_Events
{
    void SendObjectLoaded(unsigned int auiFormID, bool abLoaded);
    void SendCellAttachDetach(const NiPointer<TESObjectREFR>& arspRef, bool abAttach);
}

struct ImageSpaceCameraHolder
{
    uint64_t unk000[40];
    NiCamera* pCamera;
};

extern TESBoundObject* DAT_1459d6fc8;
extern TES* DAT_145aa4288;
extern ModelLoader* DAT_1458cee90;
extern bool DAT_1458d08b3;
struct RenderSettings
{
    uint64_t unk000[108];
    uint32_t uiFlags;
};
extern RenderSettings* DAT_145a73360;
extern ImageSpaceCameraHolder* DAT_145aa4358;
extern bool DAT_1438c4e44;
extern BGSLoadedReferenceCollection* DAT_1459d64c8;
extern NavMeshObstacleManager* DAT_1458d0af8;

// src: PC_PDB_2019 0x1403c39b0
void TESObjectCELL::AttachToWorldRefHelper(const NiPointer<TESObjectREFR>& arspRef, bool abPreLoading) const
{
    if (arspRef->pObjectReference == DAT_1459d6fc8)
    {
        TESWorldSpace* pWorld = FUN_1407c2e00();
        if (pWorld)
            pWorld->GetTerrainManager(false)->SetClipVolume(arspRef->pExtraList->GetPrimitive(), arspRef->data);
    }
    arspRef->RegisterWithPrecomputedVisibility();

    NiAVObject* p3D = arspRef->Get3D();
    if (p3D)
    {
        if (arspRef->HasParticleAddonFlag())
            TESObjectREFR::AddMasterParticleAddonNodes(p3D->IsNode(), false);

        DoorTeleportData* pTeleport = arspRef->GetTeleport();
        if (pTeleport && pTeleport->pLinkedDoor && (TESObjectCELL*)pTeleport->pLinkedDoor != arspRef->parentCell)
        {
            if (DAT_145aa4288->IsCellLoaded((TESObjectCELL*)pTeleport->pLinkedDoor, false) && !DAT_1458cee90->IsFileQueuedForCell((TESObjectCELL*)pTeleport->pLinkedDoor, true))
                TESObjectDOOR::AttachTransitionCell(*arspRef);
            else if (!DAT_145aa4288->IsCellLoaded((TESObjectCELL*)pTeleport->pLinkedDoor, false))
                FUN_14033ecb0((TESObjectCELL*)pTeleport->pLinkedDoor);
        }

        if ((bool)((p3D->uiFlags.m_uFlags >> 14) & 1))
        {
            BSFadeNode* pFade = p3D->IsFadeNode();
            if (pFade)
            {
                if (!abPreLoading)
                {
                    if ((DAT_1458d08b3 || (bool)((DAT_145a73360->uiFlags >> 1) & 1)) && (this != DAT_145aa4288->GetSkyCell() || !(pFade->uiFlags.m_uFlags & 1)))
                    {
                        pFade->fFadeAlpha = 1.0f;
                        pFade->fCurrentDecalFade = 1.0f;
                        pFade->fCurrentFade = 1.0f;
                        pFade->uiFlags.SetBit(true, 0x2000000000);
                    }
                    else
                    {
                        TESBoundObject* pBase = arspRef->pObjectReference;
                        if (!pBase || pBase->cFormType != 0x22)
                        {
                            pFade->CheckFadeRadius(DAT_145aa4358->pCamera);
                            if (!arspRef->GetVisibleDistant())
                            {
                                pFade->fCurrentFade = 0.0f;
                                pFade->fCurrentDecalFade = 0.0f;
                                pFade->fFadeAlpha = 1.0f;
                                pFade->uiFlags.SetBit(false, 0x2000000000);
                            }
                        }
                    }
                }
                if (!DAT_1438c4e44)
                    pFade->fCurrentFade = 1.0f;
            }
        }
    }
    else if (!abPreLoading)
    {
        TESObjectREFR* pRef = arspRef;
        if (pRef->cLoadState == 1)
        {
            ModelLoader* pLoader = DAT_1458cee90;
            pLoader->QueueReference(pRef, DAT_145aa4288->GetCellPriority(this, 0), true);
        }
    }
    if (!abPreLoading && (p3D || arspRef->IsInitiallyDisabled()) && arspRef->TracksLoadEvents())
        TESObjectREFR_Events::SendObjectLoaded(arspRef->iFormID, true);
    if (!abPreLoading)
    {
        if (arspRef->ShouldPlaySound() && arspRef->Get3D())
            arspRef->AttachSound(true);

        TESObjectREFR* pActor = arspRef;
        if (pActor->cFormType == 0x41 ? pActor : 0)
        {
            BGSOnActorAttachEvent attachEvent(pActor->parentCell->GetLocation(), pActor);
            BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(attachEvent);
        }
        TESObjectREFR_Events::SendCellAttachDetach(arspRef, true);
        DAT_1459d64c8->AddReference(arspRef);
        BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance().AddReference(*arspRef);
        if (arspRef->IsNavMeshObstacle())
            DAT_1458d0af8->AddObstacleForReference(arspRef);
        if (arspRef->pObjectReference->cFormType == 0x20)
        {
            if (BGSOpenCloseForm::GetOpenState(arspRef) == BGSOpenCloseForm::OPEN)
            {
                if (!(arspRef->pObjectReference->cDoorFlags & 0x10))
                    DAT_1458d0af8->AddObstacleForReference(arspRef);
            }
            else
                DAT_1458d0af8->OnDoorClose(arspRef);
        }
        if (arspRef->IsWater())
            arspRef->AddWaterRefToWaterSystem();
        if (arspRef->GetExtraList()->GetOcclusionShape() && arspRef->parentCell)
            arspRef->parentCell->AttachObjectToMultibounds(arspRef, true, false);
        if (arspRef->HasParticleAddonFlag())
        {
            LoadedRefData* pData = arspRef->pLoadedData;
            if (pData)
                pData->uiFlags |= 0x4000;
        }
        arspRef->AddLight();
    }

    ExtraDataList* pExtra = arspRef->pExtraList;
    ExtraChildList* pList;
    {
        BSReadLockGuard kGuard(&pExtra->kExtraRWLock);
        pList = (ExtraChildList*)pExtra->kExtraList.GetExtraData(0xb3);
    }
    if (pList)
    {
        TESForm* pParent = TESForm::GetFormByNumericID(pList->iParentID);
        TESObjectREFR* pParentRef;
        if (pParent && (pParentRef = pParent->AsReference()) != 0)
        {
            ExtraDataList* pParentList = pParentRef->pExtraList;
            pParentList->AddEnableStateChild(arspRef->GetHandle());
        }
        uint32_t uiCount = pList->uiCount;
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            TESForm* pChild = TESForm::GetFormByNumericID(((pList->uiFlags & 0x80000000) ? &pList->kLocal : pList->pHeap)[i].iFormID);
            TESObjectREFR* pChildRef;
            if (pChild && (pChildRef = pChild->AsReference()) != 0)
                pChildRef->pExtraList->AddActivateRefChild(arspRef);
        }
    }
}
}   // namespace f4m_1403c39b0
