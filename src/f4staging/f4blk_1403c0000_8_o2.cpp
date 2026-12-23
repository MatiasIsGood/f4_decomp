// src/f4staging/f4blk_1403c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "Actor.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "NiTransform.h"

// @f4 0x1403c80b0
namespace f4m_1403c80b0 {
struct Local10;
struct Arg1;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

struct Arg1
{
	char pad00[0x4];
	float f4;
	char pad08[0x8];
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce04;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
unsigned int FUN_1403ac9c0(float, void*, unsigned __int64, unsigned int);
void FUN_1403ac5d0();
void FUN_141b503d0(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_1403c80b0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned int v0 = DAT_1438cce04;
	unsigned int v1 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x67;
	float v2 = apArg1->f4;
	kLocal10.u0 = v0;
	unsigned int r0 = FUN_1403ac9c0(v2, &kLocal10, auiArg0, 0);
	FUN_141b503d0(apArg1->u10, FUN_1403ac5d0, (unsigned int)r0, 0);
	DAT_146a8c9c0 = v1;
}
}   // namespace f4m_1403c80b0

// @f4 0x1403c8330
namespace f4m_1403c8330 {
// addr: 0x1403c8330
// src: reasoned from BSTArray layout and TLS memory context save/restore

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
extern BSTArrayHeapAllocator DAT_1459d6d28;
extern BSTArrayBase DAT_1459d6d38;

void FUN_1403c8330()
{
    unsigned int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x3e;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_1459d6d28);
    FUN_141b10f40(&DAT_1459d6d38, functor, DAT_1459d6d28.capacity, 0x400, 0x18);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_1403c8330

// @f4 0x1403c83b0
namespace f4m_1403c83b0 {
uint64_t FUN_140152bc0(uint64_t);

uint32_t FUN_1403c83b0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return 1;
    }
    FUN_140152bc0(arg2);
    *reinterpret_cast<uint32_t*>(arg2 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x10) & 0xffdfffffu);
    return 1;
}
}   // namespace f4m_1403c83b0

// @f4 0x1403c83f0
namespace f4m_1403c83f0 {
uint64_t FUN_140152bc0();

uint32_t FUN_1403c83f0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return 1;
    }
    FUN_140152bc0();
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xffdfffffu);
    return 1;
}
}   // namespace f4m_1403c83f0

// @f4 0x1403c8430
namespace f4m_1403c8430 {
uint64_t FUN_1427af590(uint64_t, uint64_t);

extern uint64_t DAT_1458d0aa8;

uint32_t FUN_1403c8430(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0aa8;
    FUN_1427af590(value2, value1);
    return 1;
}
}   // namespace f4m_1403c8430

// @f4 0x1403c8460
namespace f4m_1403c8460 {
uint64_t FUN_1427af590(uint64_t, uint64_t);

extern uint64_t DAT_1458d0aa8;

uint32_t FUN_1403c8460(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0aa8;
    FUN_1427af590(value2, value1);
    return 1;
}
}   // namespace f4m_1403c8460

// @f4 0x1403c84b0
namespace f4m_1403c84b0 {
extern "C" bool FUN_141d810a0(void* self);
extern "C" void* FUN_141d7f660(void* self);

extern "C" int FUN_1403c84b0(void** out, void* obj)
{
    if (obj != nullptr &&
        FUN_141d810a0(obj) &&
        FUN_141d7f660(obj) != nullptr)
    {
        void* rax = FUN_141d7f660(obj);
        uint32_t ecx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x44) & 0x7f;
        if (ecx == 0xb) {
            *reinterpret_cast<void**>(*out) = obj;
            return static_cast<int>(ecx - 0xa);
        }
    }
    return 0;
}
}   // namespace f4m_1403c84b0

// @f4 0x1403c8550
namespace f4m_1403c8550 {
struct Target_1403c8550
{
    char pad00[0x40];
    uint32_t flags;         // 0x40
    uint32_t pad44;
    void* owner;            // 0x48
    char pad50[0xd0 - 0x50];
    void* handle;           // 0xd0
};

void* FUN_140094f80(void* owner);
extern void** DAT_1458d0a90;
bool FUN_1403c33d0(void* a, void* handle, void* name, void* c, void* d, void* e);

class Closure_1403c8550
{
public:
    bool FUN_1403c8550(Target_1403c8550* target);

    void* first;        // 0x00
    bool* result;       // 0x08
    void* third;        // 0x10
    void* fourth;       // 0x18
    void** fifth;       // 0x20
};

bool Closure_1403c8550::FUN_1403c8550(Target_1403c8550* target)
{
    if (target != first && target->handle)
    {
        void* name;
        if (target->flags & 1)
            name = FUN_140094f80(target->owner);
        else
            name = *DAT_1458d0a90;
        *result = FUN_1403c33d0(first, target->handle, name, third, fourth, *fifth);
    }
    return !*result;
}
}   // namespace f4m_1403c8550

// @f4 0x1403c8600
namespace f4m_1403c8600 {
extern "C" void FUN_141cbcb60(void* a, void* b, void* c);
extern "C" void FUN_1403e1000(void* a, void* b, void* c);

extern "C" void FUN_1403c8600(void* a1, void* a2, void* a3, void* a4, void* a5)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a4) + 0x28) != a3) {
        FUN_141cbcb60(a5, a4, a3);
        FUN_1403e1000(a2, a3, nullptr);
    }
}
}   // namespace f4m_1403c8600

// @f4 0x1403c8650
namespace f4m_1403c8650 {
struct Ref {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Arg {
    uint8_t pad0[0x28];
    void* field;
};

struct Inner {
    uint8_t pad0[0x128];
    void** items;
    uint8_t pad130[0x2];
    uint16_t count;
};

struct Mid {
    uint8_t pad0[0x1c0];
    Inner* inner;
};

struct Holder {
    uint8_t pad0[0xd0];
    Mid* mid;
    void FUN_1403c8650(Ref* ref, Arg* arg, void* other);
};

void FUN_141cbca40(void* a, void* b);
void FUN_1403e1000(void* a, void* b, int c);

void Holder::FUN_1403c8650(Ref* ref, Arg* arg, void* other)
{
    Ref* checked = (ref->type == 0x41) ? ref : nullptr;
    if (!checked)
    {
        void* f = arg->field;
        FUN_141cbca40(other, arg);
        if (f)
        {
            FUN_1403e1000(ref, nullptr, 0);
        }
        return;
    }
    if (mid)
    {
        Inner* inner = mid->inner;
        if (inner)
        {
            if (0 < inner->count)
            {
                void* first = inner->items[0];
                if (first)
                {
                    FUN_1403e1000(ref, first, 0);
                }
            }
        }
    }
}
}   // namespace f4m_1403c8650

// @f4 0x1403c86f0
namespace f4m_1403c86f0 {
class NiBound {
public:
  NiPoint3 m_kCenter;
  float m_fRadius;
};

class NiPlane {
public:
  NiPoint3 m_kNormal;
  float m_fConstant;
  NiPlane();
};

class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned int m_uiActivePlanes;
  unsigned int m_uiBasePlaneStates;
  NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
};

template <class T> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  T &GetAt(unsigned short usIndex) const { return m_pBase[usIndex]; }
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  char m_objectNET[0x20];
  NiNode *m_pkParent;      // 0x28
  char m_transforms[0x80]; // 0x30 m_kLocal, m_kWorld
  NiBound m_kWorldBound;   // 0xb0
  char m_rest[0x60];
  NiNode *GetParent() const { return m_pkParent; }
};

class NiNode : public NiAVObject {
public:
  NiTArray<NiAVObject *> m_kChildren; // 0x120
  NiAVObject *GetAt(unsigned int i) const {
    if (i < m_kChildren.GetSize())
      return m_kChildren.GetAt(i);
    return 0;
  }
};

template <class T> class NiTListItem {
public:
  NiTListItem *m_pkNext;
  NiTListItem *m_pkPrev;
  T m_element;
};
typedef void *NiTListIterator;

template <class T> class NiTPointerList {
public:
  NiTListItem<T> *m_pkHead;
  NiTListItem<T> *m_pkTail;
  unsigned int m_uiCount;
  unsigned int GetSize() const { return m_uiCount; }
  NiTListIterator GetHeadPos() const { return m_pkHead; }
  T GetNext(NiTListIterator &kPos) const {
    const T &element = static_cast<NiTListItem<T> *>(kPos)->m_element;
    kPos = static_cast<NiTListItem<T> *>(kPos)->m_pkNext;
    return element;
  }
};

class BSOcclusionPlane {
public:
  char m_occlusionPlane[0x130];
  bool TestIntersection(const NiBound &aBound);
};

class BSPortal : public BSOcclusionPlane {
public:
  class BSMultiBoundRoom *pMultiBoundRoom[2]; // 0x130
  NiNode *spSharedGeometry;                   // 0x140 (NiPointer<BSPortalSharedNode>)
};

class BSMultiBoundRoom;
class BSMultiBoundNode : public NiNode {
public:
  struct Methods {
    void *inherited[67];
    BSMultiBoundRoom *(*GetMultiBoundRoom)(BSMultiBoundNode *); // slot 67 (+0x218)
  };
  char m_multiBound[0x150 - sizeof(NiNode)];
  BSMultiBoundRoom *GetMultiBoundRoom() { return (*reinterpret_cast<Methods **>(this))->GetMultiBoundRoom(this); }
};

class BSMultiBoundRoom : public BSMultiBoundNode {
public:
  NiTPointerList<BSPortal *> lPortalList; // 0x150
};

class BSPortalGraph {
public:
  void AttachAlwaysRenderChild(NiAVObject *pkChild);
  void DetachAlwaysRenderChild(NiAVObject *pkChild);
};

struct LOADED_CELL_DATA {
  char m_maps[0x1c0];
  NiNode *spCell3D; // 0x1c0 (NiPointer<NiNode>)
};

class TESObjectCELL : public TESForm {
public:
  char m_cellData[0xd0 - sizeof(TESForm)];
  LOADED_CELL_DATA *pLoadedData; // 0xd0
  NiNode *ActorNode() const;
  NiNode *DynamicNode() const;
  static void QueueAttachChild(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest);
};

// Clears the reference's multibound before choosing its new parent.
extern void FUN_140480b20(TESObjectREFR *self, TESObjectREFR *apRef);

static inline Actor *AsActor(TESObjectREFR *apRef) {
  return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0; // ACHR
}

// src: PC_PDB_2019 0x1403c86f0
bool AttachToPortalInRoom(TESObjectCELL *const apCell, BSMultiBoundNode *const apRoomNode,
                          TESObjectREFR *const apRef, NiAVObject *const apChild,
                          BSPortalGraph *const apPortalGraph) {
  bool bAttached = false;
  bool bFoundPortal = false;
  BSMultiBoundRoom *pRoom = apRoomNode->GetMultiBoundRoom();
  NiTPointerList<BSPortal *> &portals = pRoom->lPortalList;
  if (portals.GetSize() > 0) {
    NiFrustumPlanes boxPlanes;
    NiTListIterator kPos = portals.GetHeadPos();
    BSPortal *pFirstPortal = 0;
    bool bIsActor = AsActor(apRef) != 0;
    while (kPos && !bAttached) {
      BSPortal *pPortal = portals.GetNext(kPos);
      if (pPortal && pPortal->TestIntersection(apChild->m_kWorldBound)) {
        FUN_140480b20(apRef, 0);
        if (!bFoundPortal) {
          pFirstPortal = pPortal;
          bFoundPortal = true;
        } else {
          NiNode *pParent = apChild->GetParent();
          bAttached = true;
          if ((!bIsActor && pParent != apCell->DynamicNode()) || (bIsActor && pParent != apCell->ActorNode())) {
            if (!AsActor(apRef)) {
              apPortalGraph->AttachAlwaysRenderChild(apChild);
              if (pParent)
                TESObjectCELL::QueueAttachChild(apRef, 0, false);
            } else {
              NiNode *pCell3D = apCell->pLoadedData ? apCell->pLoadedData->spCell3D : 0;
              if (pCell3D) {
                NiNode *pNode = static_cast<NiNode *>(pCell3D->GetAt(0));
                if (pNode)
                  TESObjectCELL::QueueAttachChild(apRef, pNode, false);
              }
            }
          }
        }
      }
    }
    if (bFoundPortal && !bAttached) {
      NiNode *pPortalNode = pFirstPortal->spSharedGeometry;
      if (apChild->GetParent() != pPortalNode) {
        apPortalGraph->DetachAlwaysRenderChild(apChild);
        TESObjectCELL::QueueAttachChild(apRef, pPortalNode, false);
      }
    }
  }
  if (!bFoundPortal && apChild->GetParent() != apRoomNode) {
    apPortalGraph->DetachAlwaysRenderChild(apChild);
    TESObjectCELL::QueueAttachChild(apRef, apRoomNode, false);
  }
  return bAttached;
}
}   // namespace f4m_1403c86f0

// @f4 0x1403c88f0
namespace f4m_1403c88f0 {
uint64_t FUN_1404805d0(uint64_t, uint64_t);

bool FUN_1403c88f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x140);
    if (!(value2 == 0)) {
        const uint64_t callResult1 = FUN_1404805d0(arg1, value2);
        return static_cast<uint8_t>(callResult1) != 0;
    }
    return static_cast<bool>(0);
}
}   // namespace f4m_1403c88f0

// @f4 0x1403c8920
namespace f4m_1403c8920 {
class NiNode;
class TESObjectCELL;
class TESWorldSpace;
class BSPortal;
class BSPortalGraph;
class BSMultiBoundRoom;
struct LOADED_CELL_DATA;
class NiCollisionObject;

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();

    unsigned char unk010[0x18];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();

    void* m_kChildrenVftable;
    NiAVObject** m_pChildrenBase;
    unsigned short m_usChildrenMaxSize;
    unsigned short m_usChildrenSize;
    unsigned short m_usChildrenESize;
    unsigned short m_usChildrenGrowBy;
    unsigned char unk138[0x8];

    unsigned int GetArrayCount() const { return m_usChildrenSize; }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_pChildrenBase[auiIndex]; }
};

typedef void* NiTListIterator;

template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T GetNext(NiTListIterator& kPos) const
    {
        // Q14: binding m_element by reference before advancing kPos matches the dead lea [rbx+0x10]
        // and argument-move order emitted by the original NiTPointerListBase::GetNext.
        const T& element = static_cast<NiTListItem<T>*>(kPos)->m_element;
        kPos = static_cast<NiTListItem<T>*>(kPos)->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

class BSOcclusionPlane : public NiRefObject
{
public:
    virtual ~BSOcclusionPlane();

    bool TestIntersection(const NiBound& aBound);

private:
    unsigned char unk010[0x120];
};

class BSPortal : public BSOcclusionPlane
{
public:
    BSMultiBoundRoom* pMultiBoundRoom[2];
    NiNode* spSharedGeometry;
};

class BSPortalGraph : public NiRefObject
{
public:
    virtual ~BSPortalGraph();

    void DetachAlwaysRenderChild(NiAVObject* pkChild);

    unsigned char unk010[0x18];
    NiTPointerList<BSPortal*> lPortalList;
    unsigned char unk040[0x88];
};

struct LOADED_CELL_DATA
{
    unsigned char unk000[0x1b8];
    BSPortalGraph* spPortalGraph;
    NiNode* spCell3D;
    unsigned char unk1c8[0x50];
};

class TESWorldSpace
{
public:
    BSPortalGraph* GetPortalGraph();
};

class TESObjectCELL : public TESForm
{
public:
    enum CELL_CULL_NODE
    {
        CCN_ACTOR = 0,
        CCN_MARKER = 1,
        CCN_LAND = 2,
        CCN_STATIC = 3,
        CCN_DYNAMIC = 4,
        CCN_OCCLUSION_PLANE = 5,
        CCN_PORTAL = 6,
        CCN_MULTIBOUND = 7,
        CCN_COLLISION = 8,
        CCN_LIGHT_MARKER = 9,
        CCN_SOUND_MARKER = 10,
        CCN_WATER = 11,
        NUM_CCN = 12
    };

    unsigned char unk020[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned char unk042[0x86];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unk0d8[0x18];

    static void QueueAttachChild(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest);
};

namespace
{
void MoveToAlwaysRender(TESObjectCELL* const apCell, TESObjectREFR* const apRef, NiAVObject* const apChild,
                        BSPortalGraph* const apPortalGraph);

// src: PC_PDB_2019 0x1403c8920
bool AttemptPortalListAttach(TESObjectCELL* const apCell, TESObjectREFR* const apRef, NiAVObject* const apChild)
{
    BSPortalGraph* apPortalGraph;
    if (apCell->pLoadedData && apCell->pLoadedData->spPortalGraph)
        apPortalGraph = apCell->pLoadedData->spPortalGraph;
    else if ((apCell->sCellFlags & 1) == 0 && apCell->pWorldSpace)
        apPortalGraph = apCell->pWorldSpace->GetPortalGraph();
    else
        apPortalGraph = 0;

    NiTListIterator kPos = apPortalGraph->lPortalList.GetHeadPos();
    bool bFoundSecond = false;
    // Q14: taking the world bound reference before the loop hoists lea [r12+0xb0] and matches register allocation.
    const NiBound& kWorldBound = apChild->m_kWorldBound;
    BSPortal* apFirstPortal = 0;
    if (kPos)
    {
        do
        {
            if (bFoundSecond)
                break;
            BSPortal* apPortal = apPortalGraph->lPortalList.GetNext(kPos);
            if (apPortal->TestIntersection(kWorldBound))
            {
                if (!apFirstPortal)
                    apFirstPortal = apPortal;
                else
                    bFoundSecond = true;
            }
        } while (kPos);
    }

    bool bAttached = false;
    if (bFoundSecond)
    {
        NiAVObject* apCellNode;
        if (apCell->pLoadedData && apCell->pLoadedData->spCell3D &&
            TESObjectCELL::CCN_DYNAMIC < apCell->pLoadedData->spCell3D->GetArrayCount())
            apCellNode = apCell->pLoadedData->spCell3D->GetAt(TESObjectCELL::CCN_DYNAMIC);
        else
            apCellNode = 0;

        if (apChild->m_pkParent == apCellNode)
            bAttached = true;
        else
        {
            // Q14: ternary null-check mirrors inline AsActor() (kFormType_ACHR = 0x41) to produce cmove+test.
            TESObjectREFR* apActorRef = apRef->cFormType == 0x41 ? apRef : 0;
            if (!apActorRef)
                MoveToAlwaysRender(apCell, apRef, apChild, apPortalGraph);
            bAttached = true;
        }
    }
    else if (apFirstPortal)
    {
        NiNode* apPortalNode = apFirstPortal->spSharedGeometry;
        if (apChild->m_pkParent == apPortalNode)
            bAttached = true;
        else
        {
            apPortalGraph->DetachAlwaysRenderChild(apChild);
            TESObjectCELL::QueueAttachChild(apRef, apPortalNode, false);
            bAttached = true;
        }
    }
    return bAttached;
}
}
}   // namespace f4m_1403c8920

// @f4 0x1403c8df0
namespace f4m_1403c8df0 {
extern void* DAT_1458e0ae8;
void FUN_1424d8240(void*);

int FUN_1403c8df0()
{
    FUN_1424d8240(DAT_1458e0ae8);
    return 1;
}
}   // namespace f4m_1403c8df0

// @f4 0x1403c8e10
namespace f4m_1403c8e10 {
extern void* DAT_1458e0ae8;
void FUN_1424d8240(void*, void*);

int FUN_1403c8e10(void* apArg1)
{
    FUN_1424d8240(DAT_1458e0ae8, apArg1);
    return 1;
}
}   // namespace f4m_1403c8e10
