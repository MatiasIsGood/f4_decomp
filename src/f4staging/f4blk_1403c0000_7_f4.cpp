// src/f4staging/f4blk_1403c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1403c7be0
namespace f4m_1403c7be0 {
// src: PC_PDB_2019 0x1403c7be0

class NiCamera;
class NiNode;
class TESObjectCELL;
class TESObjectREFR;

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    bool GetBit19() const { return ((Flags >> 19) & 1) != 0; }
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual NiNode* IsNode();
    virtual void V038();
    virtual void V040();
    virtual void V048();
    virtual void V050();
    virtual void V058();
    virtual void V060();
    virtual void V068();
    virtual void V070();
    virtual void V078();
    virtual void V080();
    virtual void V088();
    virtual void V090();
    virtual void V098();
    virtual void V0a0();
    virtual void V0a8();
    virtual void V0b0();
    virtual void V0b8();
    virtual void V0c0();
    virtual void V0c8();
    virtual void V0d0();
    virtual void V0d8();
    virtual void V0e0();
    virtual void V0e8();
    virtual void V0f0();
    virtual void V0f8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual void V170();
    virtual void V178();
    virtual void V180();
    virtual void V188();
    virtual void V190();
    virtual void V198();
    virtual void V1a0();
    virtual void UpdateParticlesAndMorphs(NiUpdateData& arData);
    char pad08[0x108 - 8];
    uint64_t uiFlags;
    bool GetBit14() const { return ((uiFlags >> 14) & 1) != 0; }
};

class NiNode : public NiAVObject
{
};

template <class T> class NiPointer
{
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject kHandle;
    char pad30[0xB8 - 0x30];
    TESObjectCELL* pParentCell;
};

template <class T> class NiPointerRefr
{
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class H> class BSPointerHandle
{
public:
    H kHandle;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* pObject;
    SmartPtr_14000ac90() : pObject(0) {}
    
    TESObjectREFR* operator->() const { return pObject; }
    operator TESObjectREFR*() const { return pObject; }
};

struct RefPtr
{
    TESObjectREFR* pObject;
    explicit RefPtr(TESObjectREFR* apObject) : pObject(apObject) {}
    ~RefPtr() { if (pObject) pObject->kHandle.DecRefCount(); }
    TESObjectREFR* operator->() const { return pObject; }
    operator TESObjectREFR*() const { return pObject; }
};
bool ResolveHandle_14000ac90(const unsigned int* phandle, SmartPtr_14000ac90& sp);

class TESObjectCELL
{
public:
    void AttachObjectToMultibounds(TESObjectREFR* apRef, bool abA, bool abB);
};

namespace BSContainer { enum ForEachResult { FER_CONTINUE, FER_STOP }; }

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace CELLJobs
{
    struct AnimatedRefJobData
    {
        NiPointer<NiAVObject> sp3D;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
        float fTime;
        unsigned int uiFlags;
        bool bAllowTransformUpdates;
    };

    struct TransUpdateFunctor
    {
        TransUpdateFunctor(const AnimatedRefJobData& arData, NiUpdateData& arUpdateData) : rData(arData), rUpdateData(arUpdateData) {}
        BSContainer::ForEachResult operator()(NiAVObject* apObject) const;
        const AnimatedRefJobData& rData;
        NiUpdateData& rUpdateData;
    };

    void TransUpdateWithParticlesAndMorphs(const AnimatedRefJobData& arData, NiUpdateData& arUpdateData)
    {
        MemoryContextScope kScope(0x68);
        TransUpdateFunctor fn(arData, arUpdateData);
        fn(fn.rData.sp3D);
        if (arData.sp3D->GetBit14())
        {
            NiNode* pNode = arData.sp3D->IsNode();
            if (pNode && arUpdateData.GetBit19())
            {
                pNode->uiFlags &= ~0x40000000ull;
                if (arData.uiFlags & 0x10000)
                {
                    pNode->UpdateParticlesAndMorphs(arUpdateData);
                    SmartPtr_14000ac90 kTmp;
                    ResolveHandle_14000ac90(&arData.hRef.kHandle.uiHandle, kTmp);
                    RefPtr spref(kTmp.pObject);
                    if (spref && spref->pParentCell)
                        spref->pParentCell->AttachObjectToMultibounds(spref, true, false);
                }
            }
        }
    }
}
}   // namespace f4m_1403c7be0

// @f4 0x1403c7e30
namespace f4m_1403c7e30 {
class NiObjectNET;
class TESObjectREFR;
class HandleManager;
template <class T> class BSSimpleList;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    float Length() const;
    float w;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    char pad08[0x108 - 8];
    uint64_t uiFlags;               // 0x108
    bool GetBit3() const { return ((uiFlags >> 3) & 1) != 0; }
    char pad110[0x1b0 - 0x110];
    int iFadeFrame;                 // 0x1b0
};

class BSFadeNode : public NiAVObject {
};

class NiCameraT {
public:
    char pad00[0xa0];
    NiPoint3 kWorldTranslate;       // 0xa0
};

class BSXFlags {
public:
    static BSXFlags* Find(NiObjectNET* apObject);
    char pad00[0x18];
    int iValue;                     // 0x18
};

template <int A, int B> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class H> class BSPointerHandle : public H {
public:
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class ExtraDataList {
public:
    BSSimpleList<RefHandle>* GetAttachRefChildren() const;
};

struct LOADED_REF_DATA {
    char pad00[0x20];
    unsigned short ucFlags;          // 0x20
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x20 - 8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual ~TESObjectREFR();
    virtual void V001();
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
    virtual void V033();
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
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V04a();
    virtual void V04b();
    virtual void V04c();
    virtual void V04d();
    virtual void V04e();
    virtual void V04f();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V05a();
    virtual void V05b();
    virtual void V05c();
    virtual void V05d();
    virtual void V05e();
    virtual void V05f();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V06a();
    virtual void V06b();
    virtual void V06c();
    virtual void V06d();
    virtual void V06e();
    virtual void V06f();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V07a();
    virtual void V07b();
    virtual void V07c();
    virtual void V07d();
    virtual void V07e();
    virtual void V07f();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V08a();
    virtual void V08b();
    virtual NiAVObject* Get3D() const;
    char pad30[0xd0 - 0x30];
    NiPoint3A kLocation;            // 0xd0
    char padE0[0xf0 - 0xe0];
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    char padF8[0x100 - 0xf8];
    ExtraDataList* pExtraList;      // 0x100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject) {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry DAT_1438cd030[];

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits) {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        } else {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSJobs {
class JobList {
public:
    void AddJob(void (*apJob)(void*), void* apData, const char* apName);
};
}

struct RunAnimationsParams {
    float fDeltaTime;
    float fElapsedTime;
    BSJobs::JobList* pAnimJobList;
    BSJobs::JobList* pPostRenderJobList;
};

NiCameraT* FUN_140d3c6b0();
bool FUN_1403de740(const TESObjectREFR& arRef, BSFadeNode& arFadeNode);
bool FUN_1403c78f0(const TESObjectREFR& arRef, BSFadeNode& arFadeNode);
extern const __m128 DAT_142c4a520;
extern int DAT_1438c4e6c;
extern SettingT<INISettingCollection> iMinAnimatedRefDelayFrames;
extern SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames;
extern SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames;

inline float Length3(const NiPoint3A& arV)
{
    __m128 V = _mm_load_ps(&arV.x);
    __m128 V1 = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(V1, V1, _MM_SHUFFLE(1, 2, 1, 2));
    V1 = _mm_add_ss(V1, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    V1 = _mm_add_ss(V1, vTemp);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(V1, V1, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(_mm_load_ps((const float*)&DAT_142c4a520), vLen), vLen));
}

inline float NiPoint3A::Length() const { return Length3(*this); }

inline NiPoint3A operator-(const NiPoint3A& aLhs, const NiPoint3A& aRhs)
{
    NiPoint3A kResult;
    _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_load_ps(&aLhs.x), _mm_load_ps(&aRhs.x)));
    return kResult;
}


namespace CELLJobs {
unsigned int AddJobData(float afTime, RefHandle aHandle, NiAVObject* apNode, bool abFlag);
void UpdateAnimationJob(void* apData);
void PostRenderUpdateJob(void* apData);

// src: PC_PDB_2019 0x1403c7e30
int QueueRef(RefHandle aHandle, const RunAnimationsParams& arParams)
{
    MemoryContextScope kScope(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spref);
    BSFadeNode* pFadeNode = spref ? static_cast<BSFadeNode*>(spref->Get3D()) : 0;
    int iDelay = 1;
    if (pFadeNode && pFadeNode->GetBit3()) {
        if (DAT_1438c4e6c - pFadeNode->iFadeFrame > 5) {
            NiPoint3A kCamera;
            kCamera = FUN_140d3c6b0()->kWorldTranslate;
            NiPoint3A kDiff = spref->kLocation - kCamera;
            iDelay = (int)kDiff.Length() / 256;
            if (iDelay > iMaxAnimatedRefDelayFrames.uValue.i || iDelay < iMinAnimatedRefDelayFrames.uValue.i)
                iDelay = iDelay > iMaxAnimatedRefDelayFrames.uValue.i ? iMaxAnimatedRefDelayFrames.uValue.i : iMinAnimatedRefDelayFrames.uValue.i;
        }
        bool bAnimated = spref->pLoadedData ? ((spref->pLoadedData->ucFlags >> 7) & 1) != 0 : false;
        if (bAnimated || FUN_1403de740(*spref, *pFadeNode)) {
            NiAVObject* p3D = spref->Get3D();
            if (iDelay > iMaxAnimatedRefPhysicsDelayFrames.uValue.i && p3D) {
                BSXFlags* pFlags = BSXFlags::Find((NiObjectNET*)p3D);
                int iFlags = pFlags ? pFlags->iValue & 2 : 0;
                if (iFlags || spref->pExtraList->GetAttachRefChildren())
                    iDelay = iMaxAnimatedRefPhysicsDelayFrames.uValue.i;
            }
            if (!bAnimated && !FUN_1403c78f0(*spref, *pFadeNode))
                pFadeNode = 0;
            unsigned int uiJob = AddJobData(arParams.fElapsedTime, aHandle, pFadeNode, false);
            arParams.pAnimJobList->AddJob(UpdateAnimationJob, (void*)(uintptr_t)uiJob, 0);
            if (pFadeNode) {
                pFadeNode->uiFlags &= ~0x2000000ull;
                arParams.pPostRenderJobList->AddJob(PostRenderUpdateJob, (void*)(uintptr_t)uiJob, 0);
            }
        }
    }
    return iDelay;
}
}
}   // namespace f4m_1403c7e30
