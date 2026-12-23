// src/f4staging/f4blk_140830000_5_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140835460
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140835460 {
#define NIPOINT3_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(hkVector4f start, hkVector4f end, hkSimdFloat32 fraction) {
        hkVector4f delta;
        delta.setSub(end, start);
        setOriginDirection(start, delta, fraction);
    }
    void setOriginDirection(const hkVector4f &start, const hkVector4f &direction, const hkSimdFloat32 &fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction, fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = dir;
        m_invDirection = inv;
        m_origin = start;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData()
        : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0),
          m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() { m_flags = 0; }
};
struct hknpCollisionResult {
    struct BodyInfo {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
        m_queryBodyInfo.m_shapeKey = ~0u;
        m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
        m_hitBodyInfo.m_shapeKey = ~0u;
        m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }
};
struct hknpRayCastQueryResult : public hknpCollisionResult {};
struct hknpCollisionQueryCollector {
    const void *const *vftable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpClosestHitCollector : hknpCollisionQueryCollector {
    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

class CFilter {
public:
    unsigned int uiFilter;
    CFilter() : uiFilter(0) {}
    CFilter(const CFilter &arFilter) : uiFilter(arFilter.uiFilter) {}
    void SetCollisionLayerOnly(unsigned int aiLayer) { uiFilter = (uiFilter | aiLayer) & (0xffff0000 | aiLayer); }
};
class SpecificItemCollector : public hknpClosestHitCollector {
public:
    CFilter *pFilter;
    SpecificItemCollector(CFilter &arFilter);
};

extern float DAT_145a590dc;

inline hkVector4f ToHavok(const NiPoint3 &arIn) {
    hkVector4f out;
    out(0) = arIn.x * DAT_145a590dc;
    out(1) = arIn.y * DAT_145a590dc;
    out(2) = arIn.z * DAT_145a590dc;
    out(3) = 0;
    return out;
}
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<hkReferencedObject> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned int eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;

    bhkPickData()
        : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true), AllowFailedPicks(true),
          bPickFailed(false) {}
    void SetStartEnd(const hkVector4f &arStart, const hkVector4f &arEnd) {
        npCastQuery.m_ray.setEndPoints(arStart, arEnd, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void SetFilter(const CFilter &arFilter) { npCastQuery.m_filterData.m_collisionFilterInfo = arFilter.uiFilter; }
    void SetCollector(SpecificItemCollector *apCollector) {
        pnpCollector = apCollector;
        eCollectorType = 1;
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int uiRefCount;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleIndex() const { return uiRefCount >> 11; }
};
struct NiBound {
    NiPoint3 center;
    float fRadius;
    NiPoint3 GetCenter() const { return NiPoint3(center.x, center.y, center.z); }
};
class NiAVObject {
public:
    char objectData[0xb0];
    NiBound worldBound;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject *Get3D() const;
    static TESObjectREFR *FindReferenceFor3D(NiAVObject *apAVObjectIn);
};
enum ACTOR_LOS_LOCATION { ACTOR_LOS_LOCATION_EYE = 1 };
class Actor : public TESObjectREFR {
public:
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void unresolved_vfunc_259();
    virtual void unresolved_vfunc_260();
    virtual void unresolved_vfunc_261();
    virtual void unresolved_vfunc_262();
    virtual void unresolved_vfunc_263();
    virtual void unresolved_vfunc_264();
    virtual void unresolved_vfunc_265();
    virtual void unresolved_vfunc_266();
    virtual void unresolved_vfunc_267();
    virtual void unresolved_vfunc_268();
    virtual void unresolved_vfunc_269();
    virtual void unresolved_vfunc_270();
    virtual void unresolved_vfunc_271();
    virtual void unresolved_vfunc_272();
    virtual void unresolved_vfunc_273();
    virtual void unresolved_vfunc_274();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;
    CFilter GetCollisionFilter() const;
};
class TES {
public:
    NiAVObject *Pick(bhkPickData &arResult);
};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *pObject) {
        T *pold = m_pObject;
        if (pold != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle &arOther) : iBits(arOther.iBits) {}
    unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle &arOther) : Handle(arOther) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                NiPointer<T> &spSmartPointerOut);
};
// header template: resolves the handle, clears it when it is stale
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            spSmartPointerOut->QHandleIndex() != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

namespace AttractionObjectLOSUtils {
class CacheEntry : public NiRefObject {
public:
    ActorHandle hActor;
    ObjectRefHandle hTarget;
    float fTime;
    bool bResult;
    bool bQueued;
};
inline unsigned __int64 GetKey(ActorHandle ahActor, ObjectRefHandle ahTarget) {
    return (static_cast<unsigned __int64>(ahTarget.iBits) << 32) | ahActor.iBits;
}
}
using AttractionObjectLOSUtils::CacheEntry;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}
struct CacheMapEntry {
    unsigned __int64 key;
    NiPointer<CacheEntry> value;
    CacheMapEntry *pNext;
};
struct AlwaysMatchFunctor {};
struct CacheMapKernel;
extern bool FUN_140835d60(CacheMapKernel *self, CacheMapEntry *apTable, unsigned int auiHashValue,
                          const unsigned __int64 &arKey, AlwaysMatchFunctor &arFunctor);
struct CacheMapKernel {
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    CacheMapEntry *pEnd;
    void *pAllocatorPad;
    CacheMapEntry *pEntries;
    bool Remove(const unsigned __int64 &arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        AlwaysMatchFunctor functor;
        return FUN_140835d60(this, pEntries, uiHash, arKey, functor);
    }
};
struct CacheMap {
    unsigned __int64 traits;
    CacheMapKernel kernel;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T &back() { return static_cast<T *>(data)[size - 1]; }
    void pop_back() {
        static_cast<T *>(data)[size - 1].~T();
        --size;
    }
};

class BSPrecisionTimer {
public:
    static __int64 GetTimer();
};

struct MemoryContextScope {
    unsigned int uiPrevious;
    explicit MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

inline void LockSpinLock(BSSpinLock &arLock) {
    unsigned int uiThread = GetCurrentThreadId();
    long *pCount = (long *)&arLock.lockCount;
    if (arLock.owningThread == uiThread) {
        _InterlockedIncrement(pCount);
    } else {
        unsigned int uiAttempts = 0;
        while (_InterlockedCompareExchange(pCount, 1, 0)) {
            if (uiAttempts < 10000) {
                ++uiAttempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        arLock.owningThread = uiThread;
        _mm_mfence();
    }
}

extern Setting DAT_143845848;
extern SettingT<GameSettingCollection> fAttractionObjectRememberVisible;
extern SettingT<GameSettingCollection> fAttractionObjectRememberOccluded;
extern float DAT_145ac7a08;
extern BSSpinLock DAT_145a590e0;
extern TES *DAT_145aa4288;

class AttractionObjectLOSManager {
public:
    unsigned __int64 singletonPad;
    CacheMap CachedAttractionObjectLOSMap;
    BSTArray<NiPointer<CacheEntry> > QueuedCachedAttractionObjectLOSArray;
    BSSpinLock AttractionObjectLOSQueueLock;

    void ProcessAttractionObjectLOSQueue();
};

// src: PC_PDB_2019 0x140835460
void AttractionObjectLOSManager::ProcessAttractionObjectLOSQueue() {
    MemoryContextScope context(0x70);
    __int64 start = BSPrecisionTimer::GetTimer();
    __int64 budget = static_cast<__int64>(DAT_143845848.uValue.f * 0.5f);
    bool bdone = QueuedCachedAttractionObjectLOSArray.empty();
    while (!bdone) {
        LockSpinLock(AttractionObjectLOSQueueLock);
        CacheEntry *pentry = QueuedCachedAttractionObjectLOSArray.back();
        if (pentry)
            pentry->IncRefCount();
        QueuedCachedAttractionObjectLOSArray.pop_back();
        AttractionObjectLOSQueueLock.Unlock();
        if (pentry) {
            pentry->bQueued = false;
            bhkPickData pickRes;
            NiPointer<Actor> spowner;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pentry->hActor, spowner);
            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pentry->hTarget, sptarget);
            NiAVObject *p3d = sptarget ? sptarget->Get3D() : 0;
            if (spowner && p3d) {
                CFilter fltr(spowner->GetCollisionFilter());
                CFilter icolFilter(fltr);
                icolFilter.SetCollisionLayerOnly(0x29);
                SpecificItemCollector collector(icolFilter);
                pickRes.SetFilter(icolFilter);
                pickRes.SetCollector(&collector);
                NiPoint3 origin = spowner->CalculateLOSLocation(ACTOR_LOS_LOCATION_EYE);
                NiPoint3 destination = p3d->worldBound.GetCenter();
                hkVector4f hkorigin = ToHavok(origin);
                hkVector4f hkdestination = ToHavok(destination);
                pickRes.SetStartEnd(hkorigin, hkdestination);
                NiAVObject *phit = DAT_145aa4288->Pick(pickRes);
                TESObjectREFR *pref = phit ? TESObjectREFR::FindReferenceFor3D(phit) : 0;
                bool bresult = pref == sptarget || !phit;
                pentry->bResult = bresult;
                if (bresult)
                    pentry->fTime = fAttractionObjectRememberVisible.uValue.f + DAT_145ac7a08;
                else
                    pentry->fTime = fAttractionObjectRememberOccluded.uValue.f + DAT_145ac7a08;
            } else {
                unsigned __int64 uikey = AttractionObjectLOSUtils::GetKey(pentry->hActor, pentry->hTarget);
                LockSpinLock(DAT_145a590e0);
                CachedAttractionObjectLOSMap.kernel.Remove(uikey);
                DAT_145a590e0.Unlock();
            }
        }
        bdone = BSPrecisionTimer::GetTimer() - start > budget || QueuedCachedAttractionObjectLOSArray.empty();
        if (pentry)
            pentry->DecRefCount();
    }
}
}   // namespace f4m_140835460
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
