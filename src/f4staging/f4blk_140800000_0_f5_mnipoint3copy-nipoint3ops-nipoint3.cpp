// src/f4staging/f4blk_140800000_0_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140800740
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140800740 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    bool ToEulerAnglesZXY(float &rfZAngle, float &rfXAngle, float &rfYAngle) const;
    NiPoint3 operator*(const NiPoint3 &v) const
    {
        return NiPoint3(m_pEntry[0].x * v.x + m_pEntry[1].x * v.y + m_pEntry[2].x * v.z,
                        m_pEntry[0].y * v.x + m_pEntry[1].y * v.y + m_pEntry[2].y * v.z,
                        m_pEntry[0].z * v.x + m_pEntry[1].z * v.y + m_pEntry[2].z * v.z);
    }
};
class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion &operator*=(const NiQuaternion &q);
    void ToRotation(NiMatrix3 &rot) const;
};
extern NiPoint3 DAT_145c08da0;        // NiPoint3::ZERO
extern NiQuaternion DAT_143848c00;    // NiQuaternion::IDENTITY

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
};

struct AnimationGraphData {
    struct WeightedClipData {
        SubgraphIdentifier Identifier;
        BSFixedString ClipName;
        BSFixedString AnimationName;
        float fPlaybackSpeed;
        float fPreviousWeight;
        float fWeight;
        float fCurrentTime;
        bool bMirrored;
    };
};

struct BSTObjectArenaScrapAllocBase {
    void *pScrapHeap;
    BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {};

template <class T, class A, int N> class BSTObjectArena : public A {
public:
    struct Page {
        T Data[N];
        Page *pNext;
    };
    struct Iterator {
        T *pEntry;
        Page *pPage;
        Iterator(T *apEntry, Page *apPage) : pEntry(apEntry), pPage(apPage) {}
        T &operator*() const { return *pEntry; }
        bool operator!=(const Iterator &arOther) const { return pEntry != arOther.pEntry; }
        Iterator &operator++()
        {
            if (++pEntry >= pPage->Data + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pEntry = pPage->Data;
            }
            return *this;
        }
    };
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    T *pCurrAddPos;
    T *pCurrHeadPos;
    unsigned int Size;

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();
    Iterator end() const
    {
        T *pLimit = pCurrAddPos;
        if (pCurr && pLimit >= pCurr->Data + N && pCurr->pNext)
            pLimit = pCurr->pNext->Data;
        return Iterator(pLimit, 0);
    }
    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    long iRefCount;
    bool QueryAnimations(float afDeltaTime,
                         BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> &arAnimationsA,
                         int aiGraphIndexToCheck) const;
};

template <class T> class BSTSmartPointer {
public:
    T *pPointer;
    BSTSmartPointer() : pPointer(0) {}
    static void Release(T *apPointer)
    {
        if (apPointer && !_InterlockedDecrement(&apPointer->iRefCount))
            delete apPointer;
    }
    ~BSTSmartPointer() { Release(pPointer); }
    T *operator->() const { return pPointer; }
    operator bool() const { return pPointer != 0; }
};

class IAnimationGraphManagerHolder;
// view of IAnimationGraphManagerHolder's slot 4, which the shared header leaves unresolved
class AnimationGraphManagerSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager> &arspGraphManager) const;
};

class BoundAnimationData {
public:
    char data[0x30];
    float fDuration;
    void GetTranslationAtTime(float afTime, NiPoint3 &arOut) const;
    void GetRotationAtTime(float afTime, NiQuaternion &arOut) const;
};

class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        void *pClip;
        BoundAnimationData *pBound;
        AnimationClipData() : pClip(0), pBound(0) {}
    };
    bool GetClipInformation(const SubgraphIdentifier &arIdentifierC, const BSFixedString &arClipNameC,
                            const BSFixedString &arAnimationNameC, AnimationClipData &arAnimClipData) const;
};
extern AnimationClipDataSingleton *DAT_1458d0770;

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x140800740
bool GetDeltaTransform(const IAnimationGraphManagerHolder &arHolder, float afScale, float afDeltaTime,
                       NiPoint3 &arTranslate, NiPoint3 &arEulerRotation, bool &arbInBlendOnlyTransition)
{
    bool bresult = false;
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    reinterpret_cast<const AnimationGraphManagerSource &>(arHolder).GetAnimationGraphManagerImpl(spgraphManager);
    arbInBlendOnlyTransition = false;
    if (spgraphManager) {
        BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> clipsA;
        if (spgraphManager->QueryAnimations(afDeltaTime, clipsA, -1)) {
            arTranslate = DAT_145c08da0;
            arEulerRotation = DAT_145c08da0;
            float ftotalWeight = 0.0f;
            for (const AnimationGraphData::WeightedClipData &clip : clipsA) {
                AnimationClipDataSingleton::AnimationClipData clipData;
                if (!DAT_1458d0770->GetClipInformation(clip.Identifier, clip.ClipName, clip.AnimationName, clipData))
                    continue;
                arbInBlendOnlyTransition = arbInBlendOnlyTransition ||
                    (clip.fWeight - clip.fPreviousWeight > FLT_EPSILON && clip.fPreviousWeight < 1.0f) ||
                    (clip.fWeight < FLT_EPSILON && clip.fPreviousWeight < FLT_EPSILON);
                if (clipData.pBound && clipData.pClip && clip.fWeight > 0.0f) {
                    NiPoint3 vorigtranslation = DAT_145c08da0;
                    NiPoint3 vnewtranslation = DAT_145c08da0;
                    float ftime = clip.fCurrentTime;
                    if (ftime > clipData.pBound->fDuration)
                        ftime = clipData.pBound->fDuration;
                    const float fprevTime = ftime - afDeltaTime * clip.fPlaybackSpeed;
                    clipData.pBound->GetTranslationAtTime(fprevTime, vorigtranslation);
                    clipData.pBound->GetTranslationAtTime(ftime, vnewtranslation);
                    vnewtranslation -= vorigtranslation;
                    vnewtranslation *= clip.fWeight;

                    NiQuaternion qorigRotation = DAT_143848c00;
                    NiQuaternion qnewRotation = DAT_143848c00;
                    clipData.pBound->GetRotationAtTime(fprevTime, qorigRotation);
                    clipData.pBound->GetRotationAtTime(ftime, qnewRotation);
                    qorigRotation.m_fW = -qorigRotation.m_fW;
                    NiQuaternion qdeltaRotation = qorigRotation;
                    qdeltaRotation *= qnewRotation;
                    NiMatrix3 tempMatrix;
                    qdeltaRotation.ToRotation(tempMatrix);
                    NiPoint3 nipdeltaRotation;
                    tempMatrix.ToEulerAnglesZXY(nipdeltaRotation.z, nipdeltaRotation.x, nipdeltaRotation.y);
                    if (clip.bMirrored) {
                        nipdeltaRotation.z = -nipdeltaRotation.z;
                        nipdeltaRotation.y = -nipdeltaRotation.y;
                    }
                    nipdeltaRotation *= clip.fWeight;
                    arEulerRotation += nipdeltaRotation;

                    qorigRotation.ToRotation(tempMatrix);
                    vnewtranslation = tempMatrix * vnewtranslation;
                    if (clip.bMirrored)
                        vnewtranslation.x = -vnewtranslation.x;
                    ftotalWeight += clip.fWeight;
                    arTranslate += vnewtranslation;
                }
            }
            if (ftotalWeight > 0.0f) {
                bresult = true;
                const float finvWeight = 1.0f / ftotalWeight;
                arTranslate *= finvWeight;
                arTranslate *= afScale;
                arEulerRotation *= finvWeight;
            }
        }
    }
    return bresult;
}
} // namespace AnimationSystemUtils
}   // namespace f4m_140800740
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
