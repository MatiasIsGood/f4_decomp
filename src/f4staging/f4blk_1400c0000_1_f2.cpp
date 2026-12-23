// src/f4staging/f4blk_1400c0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1400c16d0
namespace f4m_1400c16d0 {
typedef unsigned __int64 Tick;
extern "C" __declspec(dllimport) Tick __stdcall GetTickCount64();
extern float DAT_1436d2e88;
extern bool DAT_1438c4e44;

struct FadeNode {
  unsigned char sceneObject[0x108];
  Tick flags;
  unsigned char fadeParameters[0x90];
  float fade;
  bool flagged(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct SceneObject {
  void **vtable;
  unsigned char objectState[0x100];
  Tick flags;
  bool isNode() const { return ((flags >> 14) & 1) != 0; }
  FadeNode *asNode() {
    typedef FadeNode *(*GetNode)(SceneObject *);
    return reinterpret_cast<GetNode>(vtable[6])(this);
  }
};
struct FadeEntry {
  SceneObject *object;
  Tick queued;
  void *context;
  bool complete() const {
    if (!object || !object->isNode())
      return false;
    FadeNode *n = object->asNode();
    return n && ((!n->flagged(15) && DAT_1438c4e44 && n->fade <= 0.0f) ||
                 (n->flagged(38) && n->fade == 1.0f));
  }
  bool transitioning() const {
    if (!object || !object->isNode())
      return false;
    FadeNode *n = object->asNode();
    return n && (n->flagged(38) || (n->fade > 0.0f && n->fade < 1.0f));
  }
  void beginFade() const {
    if (!object || !object->isNode())
      return;
    FadeNode *n = object->asNode();
    if (n) {
      n->flags &= ~(Tick(1) << 15);
      n->flags |= Tick(1) << 38;
    }
  }
};
extern void FUN_1400dc560(FadeEntry *);
struct FadeQueue {
  unsigned char metadata[0x18];
  FadeEntry *entries;
  unsigned __int64 capacity;
  unsigned count;
  unsigned cursorState;
  unsigned short tail, head;
  bool expired(unsigned short i) const {
    FadeEntry *first = entries;
    Tick now = GetTickCount64();
    return float(now - first[i].queued) >= DAT_1436d2e88 * 1000.0f;
  }
};

void FUN_1400c16d0(FadeQueue *queue, bool checkFade) {
  unsigned short index = queue->head;
  const unsigned short start = index;
  while (queue->expired(index)) {
    if (!checkFade || queue->entries[index].complete()) {
      FUN_1400dc560(&queue->entries[index]);
      if (++queue->head == queue->count)
        queue->head = 0;
    } else if (!queue->entries[index].transitioning()) {
      queue->entries[index].beginFade();
    }
    if (++index == queue->count)
      index = 0;
    if (index == start)
      break;
  }
}
}   // namespace f4m_1400c16d0

// @f4 0x1400c1c50
namespace f4m_1400c1c50 {
extern bool DAT_1438c4e44;
extern float DAT_142c48d60;

template <class T>
class NiPointer
{
public:
    T* pObject;

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

struct NiMatrix3
{
    float m00, m01, m02, pad0;
    float m10, m11, m12, pad1;
    float m20, m21, m22, pad2;
};

struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound
{
    NiPoint3 center;
    float radius;
};

class BSFadeNode;

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual BSFadeNode* GetAsBSFadeNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    void* m_spControllers;
    void* m_spExtraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiAVObject* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    void* m_spCollisionObject;
    unsigned long long m_uFlags;
    void* m_pUserData;
    float m_fFadeAmount;
    unsigned int m_uiFlagsEx;

    bool GetFlag(unsigned int bit) const
    {
        return ((m_uFlags >> bit) & 1) != 0;
    }
};

class NiNode : public NiAVObject
{
public:
    NiAVObject** m_ppkChildren;
    unsigned short m_usArraySize;
    unsigned short m_usAllocSize;
    unsigned short m_usGrowBy;
    unsigned short m_usNumValid;
    void* m_spEffectList;
    void* m_pNodeUserData;
};

class BSFadeNode : public NiNode
{
public:
    void* m_pGeomGroup0;
    void* m_pGeomGroup1;
    void* m_pGeomGroup2;
    void* m_pGeomGroup3;
    void* m_pGeomGroup4;
    void* m_pGeomGroup5;
    float m_fNearDistSqr;
    float m_fFarDistSqr;
    float m_fLastFade;
    float m_fCurrentFadeAlpha;
    float m_fBoundRadius;
    float m_fTimeSinceUpdate;
    unsigned int m_uiFrameCounter;
    float m_fFadeStart;
    float m_fFadeEnd;
    float m_fFadeMax;
    float m_fFadeScale;
    float m_fFadeTimer;
    float m_fCurrentFade;
};

class BGSProjectile;

namespace ExtraAttachedArrows3D
{
class DataItem
{
public:
    NiPointer<NiAVObject> spArrow3D;
    unsigned __int64 uiTimeStamp;
    BGSProjectile* pSource;

    bool IsVisible() const;
};
}

struct FadeCheckResult
{
    BSFadeNode* pFadeNode;
    bool bVisible;
};

static inline FadeCheckResult CheckArrowFade(NiAVObject* apArrow)
{
    FadeCheckResult res;
    if (apArrow && apArrow->GetFlag(14))
    {
        BSFadeNode* pNode = apArrow->GetAsBSFadeNode();
        res.pFadeNode = pNode;
        if (pNode && !pNode->GetFlag(15) && DAT_1438c4e44 && pNode->m_fCurrentFade <= 0.0f)
        {
            res.bVisible = false;
            return res;
        }
    }
    else
    {
        res.pFadeNode = 0;
    }
    res.bVisible = true;
    return res;
}

// src: PC_PDB_2019 0x1400c1c50
bool ExtraAttachedArrows3D::DataItem::IsVisible() const
{
    FadeCheckResult res = CheckArrowFade(spArrow3D);
    if (!res.bVisible)
        return false;
    if (res.pFadeNode && res.pFadeNode->GetFlag(38) && res.pFadeNode->m_fCurrentFade == DAT_142c48d60)
        return false;
    return true;
}
}   // namespace f4m_1400c1c50

// @f4 0x1400c1ce0
namespace f4m_1400c1ce0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual __int64 s6();
};

extern unsigned char DAT_142c48d60[];

unsigned char FUN_1400c1ce0(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1001;
    __int64 v1004;
    __int64 v1017;
    
    float v1019;
    float v1020;
    unsigned char v1021;
    unsigned char v1022;
    {
    unsigned char t2;
    unsigned char t6;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    if (v1002 != (__int64)0) {
        __int64 v1018;
          v1003 = (unsigned int)(*(unsigned int*)((char*)(v1002) + 264));
        v1001 = (__int64)((unsigned __int64)(v1003) >> (unsigned char)14);
        t2 = (unsigned char)((unsigned char)(v1001) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            {
                  __int64& v1004_in1 = v1004;
                  __int64 v1002_in1 = v1002;
                  __int64& v1001_in1 = v1001;
                  v1004_in1 = (__int64)(*(__int64*)((char*)(v1002_in1)));
                  v1001_in1 = (__int64)((vc0*)(v1002_in1))->s6();
              }
            if (v1001 != (__int64)0) {
                v1017 = (__int64)(*(__int64*)((char*)(v1001) + 264));
                v1018 = (__int64)((unsigned __int64)(v1017) >> (unsigned char)38);
                t6 = (unsigned char)((unsigned char)(v1018) & (unsigned char)1);
                if (t6 == (unsigned char)0) {
                    v1019 = (float)(*(float*)((char*)(v1001) + 416));
                    v1020 = (float)((float)0);
                    if (v1019 <= v1020) goto L1400c1d35;
                    if (v1019 >= (float)(*(float*)DAT_142c48d60)) goto L1400c1d35;
                }
                v1021 = (unsigned char)((unsigned char)1);
                return (unsigned char)(v1021);
            }
        }
    }
    }
    L1400c1d35:;
    v1022 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1022);
}
}   // namespace f4m_1400c1ce0
