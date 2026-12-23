// src/f4staging/f4blk_1402b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1402b0030
namespace f4m_1402b0030 {
class BSSubIndexTriShape;class NiTransform;struct DISMEMBERMENT_CREATION_DATA;
template<class T>class NiPointer {public:T* pointer;};
struct BoneVisitor_1402b0030 {DISMEMBERMENT_CREATION_DATA const* input;NiTransform* transform;bool* found;};
extern int FUN_1402b3d10(BoneVisitor_1402b0030*,NiPointer<BSSubIndexTriShape> const*);
template<class T,class A>class BSTArray:public A,public BSTArrayBase {public:
    T const* begin() const { T const* r=0; if(size) r=static_cast<T const*>(data); return r; }
    T const* end() const { T const* r=0; if(size) r=static_cast<T const*>(data)+size; return r; }
};
class BGSDismembermentManager {bool FindDismemberBone(DISMEMBERMENT_CREATION_DATA const&,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const&,NiTransform&);};
// src: PC_PDB_2019 0x1402b0030
bool BGSDismembermentManager::FindDismemberBone(DISMEMBERMENT_CREATION_DATA const& arInput,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const& arShapeArray,NiTransform& boneTransform)
{
    bool bfoundbone=false;
    BoneVisitor_1402b0030 visitor={&arInput,&boneTransform,&bfoundbone};
    NiPointer<BSSubIndexTriShape> const* first=arShapeArray.begin(); NiPointer<BSSubIndexTriShape> const* last=arShapeArray.end();
    if(first!=last){for(;first!=last;++first){if(FUN_1402b3d10(&visitor,first)!=1)break;} return bfoundbone;}
    return false;
}
}   // namespace f4m_1402b0030

// @f4 0x1402b00b0
namespace f4m_1402b00b0 {
struct NiPoint4 {
  union {
    __m128 v;
    struct {
      float x, y, z, w;
    };
  };
};

namespace BSDismember {
struct DismemberCSData {
  char pad0[0x20];
  NiPoint4 Rotate[3];
  char pad50[0xd0 - 0x50];
  unsigned int uiData0;
  unsigned int uiData1;
  unsigned __int64 uiBits0;
  unsigned __int64 uiBits1;
  char padE8[0x110 - 0xe8];
  unsigned int uiData2;
  char pad114[0x1d0 - 0x114];
  NiPoint4 Vec0;
  NiPoint4 Vec1;
};
struct ComputeSegmentData {
  unsigned int a, b, c, d;
};
}

class BGSDismembermentManager {
  void FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                          BSDismember::ComputeSegmentData *const apComputeSegmentData,
                          const unsigned int &numSegments,
                          const unsigned int &aConstantBufferSizeMax,
                          unsigned char *apConstantBuffer);
};

template <class T> static inline void AddToBuffer(unsigned char *apBuffer, unsigned int &auiOffset, const T &aValue) {
  *reinterpret_cast<T *>(apBuffer + auiOffset) = aValue;
  auiOffset += sizeof(T);
}

static inline void AlignBuffer(unsigned int &auiOffset) { auiOffset = (auiOffset + 15) & ~15u; }

// src: PC_PDB_2019 0x1402b00b0
void BGSDismembermentManager::FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                                                 BSDismember::ComputeSegmentData *const apComputeSegmentData,
                                                 const unsigned int &numSegments,
                                                 const unsigned int &aConstantBufferSizeMax,
                                                 unsigned char *apConstantBuffer) {
  unsigned int uiOffset = 0;
  const unsigned int ui0 = (unsigned int)((arDismemberData.uiBits0 >> 14) & 0x3c);
  const unsigned int ui1 = (unsigned int)((arDismemberData.uiBits0 >> 18) & 0x3c);
  const unsigned int ui2 = (unsigned int)((arDismemberData.uiBits0 >> 6) & 0x3c);
  const unsigned int ui3 = (unsigned int)((arDismemberData.uiBits0 >> 10) & 0x3c);
  const unsigned int ui4 = (unsigned int)((arDismemberData.uiBits0 >> 22) & 0x3c);
  const unsigned int ui5 = (unsigned int)((arDismemberData.uiBits0 >> 26) & 0x3c);
  const unsigned int ui6 = (unsigned int)((arDismemberData.uiBits1 >> 34) & 0x3c);
  const unsigned int uiD0 = arDismemberData.uiData0;
  NiPoint4 tmp;
  tmp.x = arDismemberData.Rotate[0].x;
  tmp.y = arDismemberData.Rotate[1].x;
  (&tmp.z)[0] = arDismemberData.Rotate[2].x;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  tmp.x = arDismemberData.Rotate[0].y;
  tmp.y = arDismemberData.Rotate[1].y;
  tmp.z = arDismemberData.Rotate[2].y;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  tmp.x = arDismemberData.Rotate[0].z;
  tmp.y = arDismemberData.Rotate[1].z;
  tmp.z = arDismemberData.Rotate[2].z;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.Vec0.v);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.Vec1.v);
  AddToBuffer(apConstantBuffer, uiOffset, uiD0);
  AddToBuffer(apConstantBuffer, uiOffset, ui0);
  AddToBuffer(apConstantBuffer, uiOffset, ui1);
  AddToBuffer(apConstantBuffer, uiOffset, ui2);
  AddToBuffer(apConstantBuffer, uiOffset, ui3);
  AddToBuffer(apConstantBuffer, uiOffset, ui4);
  AddToBuffer(apConstantBuffer, uiOffset, ui5);
  AddToBuffer(apConstantBuffer, uiOffset, ui6);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.uiData1);
  AlignBuffer(uiOffset);
  AddToBuffer(apConstantBuffer, uiOffset, 1u);
  AddToBuffer(apConstantBuffer, uiOffset, numSegments);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.uiData2);
  AlignBuffer(uiOffset);
  for (unsigned int i = 0; i < 12; ++i) {
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].a);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].b);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].c);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].d);
  }
}
}   // namespace f4m_1402b00b0

// @f4 0x1402b04a0
namespace f4m_1402b04a0 {
struct Node_1402b04a0;
struct Object2_1402b04a0;
struct Manager_1402b04a0;
struct Data_1402b04a0;

extern uint64_t DAT_1458d5010;

struct Handle_1402b04a0
{
    void* unk00;                     
};

struct Data_1402b04a0
{
    uint8_t unk00[0x40];             
    Handle_1402b04a0 handle;    
    uint8_t unk48[0x44];             
    uint32_t replacementFlag;        
    uint8_t unk90[0x0d];             
    uint8_t hasFaceFlag;             
};

struct RefBase_1402b04a0
{
    virtual void unk00_1402b04a0() {}
    virtual void unk08() {}

    long handleRefs;                 
};

struct Object2_1402b04a0
{
    virtual void v000_1402b04a0() = 0; virtual void v001_1402b04a0() = 0; virtual void v002_1402b04a0() = 0; virtual void v003_1402b04a0() = 0; virtual void v004_1402b04a0() = 0; virtual void v005_1402b04a0() = 0; virtual void v006_1402b04a0() = 0; virtual void v007_1402b04a0() = 0; virtual void v008_1402b04a0() = 0; virtual void v009_1402b04a0() = 0;
    virtual void v010_1402b04a0() = 0; virtual void v011_1402b04a0() = 0; virtual void v012_1402b04a0() = 0; virtual void v013_1402b04a0() = 0; virtual void v014_1402b04a0() = 0; virtual void v015_1402b04a0() = 0; virtual void v016_1402b04a0() = 0; virtual void v017_1402b04a0() = 0; virtual void v018_1402b04a0() = 0; virtual void v019_1402b04a0() = 0;
    virtual void v020_1402b04a0() = 0; virtual void v021_1402b04a0() = 0; virtual void v022_1402b04a0() = 0; virtual void v023_1402b04a0() = 0; virtual void v024_1402b04a0() = 0; virtual void v025_1402b04a0() = 0; virtual void v026_1402b04a0() = 0; virtual void v027_1402b04a0() = 0; virtual void v028_1402b04a0() = 0; virtual void v029_1402b04a0() = 0;
    virtual void v030_1402b04a0() = 0; virtual void v031_1402b04a0() = 0; virtual void v032_1402b04a0() = 0; virtual void v033_1402b04a0() = 0; virtual void v034_1402b04a0() = 0; virtual void v035_1402b04a0() = 0; virtual void v036_1402b04a0() = 0; virtual void v037_1402b04a0() = 0; virtual void v038_1402b04a0() = 0; virtual void v039_1402b04a0() = 0;
    virtual void v040_1402b04a0() = 0; virtual void v041_1402b04a0() = 0; virtual void v042_1402b04a0() = 0; virtual void v043_1402b04a0() = 0; virtual void v044_1402b04a0() = 0; virtual void v045_1402b04a0() = 0; virtual void v046_1402b04a0() = 0; virtual void v047_1402b04a0() = 0; virtual void v048_1402b04a0() = 0; virtual void v049_1402b04a0() = 0;
    virtual void v050_1402b04a0() = 0; virtual void v051_1402b04a0() = 0; virtual void v052_1402b04a0() = 0; virtual void v053_1402b04a0() = 0; virtual void v054_1402b04a0() = 0; virtual void v055_1402b04a0() = 0; virtual void v056_1402b04a0() = 0; virtual void v057_1402b04a0() = 0; virtual void v058_1402b04a0() = 0; virtual void v059_1402b04a0() = 0;
    virtual void v060_1402b04a0() = 0; virtual void v061_1402b04a0() = 0; virtual void v062_1402b04a0() = 0; virtual void v063_1402b04a0() = 0; virtual void v064_1402b04a0() = 0; virtual void v065_1402b04a0() = 0; virtual void v066_1402b04a0() = 0; virtual void v067_1402b04a0() = 0; virtual void v068_1402b04a0() = 0; virtual void v069_1402b04a0() = 0;
    virtual void v070_1402b04a0() = 0; virtual void v071_1402b04a0() = 0; virtual void v072_1402b04a0() = 0; virtual void v073_1402b04a0() = 0; virtual void v074_1402b04a0() = 0; virtual void v075_1402b04a0() = 0; virtual void v076_1402b04a0() = 0; virtual void v077_1402b04a0() = 0; virtual void v078_1402b04a0() = 0; virtual void v079_1402b04a0() = 0;
    virtual void v080_1402b04a0() = 0; virtual void v081_1402b04a0() = 0; virtual void v082_1402b04a0() = 0; virtual void v083_1402b04a0() = 0; virtual void v084_1402b04a0() = 0; virtual void v085_1402b04a0() = 0; virtual void v086_1402b04a0() = 0; virtual void v087_1402b04a0() = 0; virtual void v088_1402b04a0() = 0; virtual void v089_1402b04a0() = 0;
    virtual void v090_1402b04a0() = 0; virtual void v091_1402b04a0() = 0; virtual void v092_1402b04a0() = 0; virtual void v093_1402b04a0() = 0; virtual void v094_1402b04a0() = 0; virtual void v095_1402b04a0() = 0; virtual void v096_1402b04a0() = 0; virtual void v097_1402b04a0() = 0; virtual void v098_1402b04a0() = 0; virtual void v099_1402b04a0() = 0;
    virtual void v100_1402b04a0() = 0; virtual void v101_1402b04a0() = 0; virtual void v102_1402b04a0() = 0; virtual void v103_1402b04a0() = 0; virtual void v104_1402b04a0() = 0; virtual void v105_1402b04a0() = 0; virtual void v106_1402b04a0() = 0; virtual void v107_1402b04a0() = 0; virtual void v108_1402b04a0() = 0; virtual void v109_1402b04a0() = 0;
    virtual void v110_1402b04a0() = 0; virtual void v111_1402b04a0() = 0; virtual void v112_1402b04a0() = 0; virtual void v113_1402b04a0() = 0; virtual void v114_1402b04a0() = 0; virtual void v115_1402b04a0() = 0; virtual void v116_1402b04a0() = 0; virtual void v117_1402b04a0() = 0; virtual void v118_1402b04a0() = 0; virtual void v119_1402b04a0() = 0;
    virtual void v120_1402b04a0() = 0; virtual void v121_1402b04a0() = 0; virtual void v122_1402b04a0() = 0; virtual void v123_1402b04a0() = 0; virtual void v124_1402b04a0() = 0; virtual void v125_1402b04a0() = 0; virtual void v126_1402b04a0() = 0; virtual void v127_1402b04a0() = 0; virtual void v128_1402b04a0() = 0; virtual void v129_1402b04a0() = 0;
    virtual void v130_1402b04a0() = 0; virtual void v131_1402b04a0() = 0; virtual void v132_1402b04a0() = 0; virtual void v133_1402b04a0() = 0; virtual void v134_1402b04a0() = 0; virtual void v135_1402b04a0() = 0; virtual void v136_1402b04a0() = 0; virtual void v137_1402b04a0() = 0; virtual void v138_1402b04a0() = 0;
    virtual Node_1402b04a0* getRoot_1402b04a0(void* arg) = 0;

    uint8_t unk08[0x12];             
    uint8_t formType;                
    uint8_t unk1b[0x05];             
    RefBase_1402b04a0 refBase;       
};

struct Node_1402b04a0
{
    virtual void unk00_1402b04a0() = 0;
    virtual void unk08() = 0;
    virtual void unk10_1402b04a0() = 0;
    virtual void unk18_1402b04a0() = 0;
    virtual Node_1402b04a0* getChild_1402b04a0() = 0;

    long refCount;                   
};

struct NodePointer_1402b04a0
{
    Node_1402b04a0* node;            

    NodePointer_1402b04a0() {}
    void release()
    {
        Node_1402b04a0* held = node;
        if (held)
        {
            long remaining = _InterlockedDecrement(&held->refCount);
            if (remaining == 0)
                held->unk08();
        }
    }
    void assign(Node_1402b04a0* next)
    {
        Node_1402b04a0* previous = node;
        if (previous != next)
        {
            if (next)
                _InterlockedIncrement(&next->refCount);
            (&node)[0] = next;
            if (previous)
            {
                long remaining = _InterlockedDecrement(&previous->refCount);
                if (remaining == 0)
                    previous->unk08();
            }
        }
    }
};

struct Context_1402b04a0
{
    NodePointer_1402b04a0* previous; 
    Data_1402b04a0* data;            
};

bool FUN_140023740(Handle_1402b04a0* handle, Object2_1402b04a0** out);
Node_1402b04a0* FUN_141c93980(Node_1402b04a0* root, const uint64_t* name, bool first, bool second);
void FUN_1402b90b0(Node_1402b04a0* node, Context_1402b04a0* context);
void FUN_1403fecb0(Object2_1402b04a0* actor, void* faceNode, bool first, bool second);
NodePointer_1402b04a0* FUN_1402b0dc0(Manager_1402b04a0* self, NodePointer_1402b04a0* out, Data_1402b04a0* data);
bool FUN_1402b1020(Manager_1402b04a0* self, Data_1402b04a0* data, NodePointer_1402b04a0* previous);
void FUN_1402b0280(Manager_1402b04a0* self, Data_1402b04a0* data, NodePointer_1402b04a0* current, NodePointer_1402b04a0* previous);
void FUN_1402b0890(Manager_1402b04a0* self, Data_1402b04a0* data, NodePointer_1402b04a0* current, NodePointer_1402b04a0* previous);
void FUN_1427d25f0(Node_1402b04a0* node, bool update);

// src: PC_PDB_2019 0x1402b04a0
void FUN_1402b04a0(Manager_1402b04a0* self, Data_1402b04a0* data)
{
    NodePointer_1402b04a0 splimbReplacement;
    NodePointer_1402b04a0 sppreviousLimbReplacement;
    Object2_1402b04a0* actor = 0;
    FUN_140023740(&data->handle, &actor);
    if (!actor)
        return;

    Object2_1402b04a0* subject = actor->formType == 0x41 ? actor : 0;
    Node_1402b04a0* root = subject->getRoot_1402b04a0(0);
    if (root)
    {
        (&splimbReplacement.node)[0] = 0;
        (&sppreviousLimbReplacement.node)[0] = 0;

        Node_1402b04a0* face = FUN_141c93980(root, &DAT_1458d5010, true, true);
        if (face)
        {
            Node_1402b04a0* child = face->getChild_1402b04a0();
            if (child)
            {
                Context_1402b04a0 context;
                (&context.data)[0] = data;
                (&context.previous)[0] = &sppreviousLimbReplacement;
                FUN_1402b90b0(child, &context);
            }
        }

        if (data->hasFaceFlag)
        {
            if (data->replacementFlag == 1)
                FUN_1403fecb0(subject, 0, false, true);
            NodePointer_1402b04a0 temp;
            NodePointer_1402b04a0* result = FUN_1402b0dc0(self, &temp, data);
            splimbReplacement.assign(result->node);
            temp.release();
        }
        else
        {
            FUN_1402b1020(self, data, &sppreviousLimbReplacement);
        }

        FUN_1402b0280(self, data, &splimbReplacement, &sppreviousLimbReplacement);
        FUN_1402b0890(self, data, &splimbReplacement, &sppreviousLimbReplacement);
        FUN_1427d25f0(root, false);
        sppreviousLimbReplacement.release();
        splimbReplacement.release();
    }

    RefBase_1402b04a0* base = &actor->refBase;
    long remaining = _InterlockedDecrement(&base->handleRefs);
    if ((remaining & 0x3ff) == 0)
        base->unk08();
}
}   // namespace f4m_1402b04a0

// @f4 0x1402b0b30
namespace f4m_1402b0b30 {
class NiObject;
extern void FUN_1401952f0(void *table);
extern void FUN_140195230(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  FUN_140195230(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  FUN_1401952f0(this);
}

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(DAT_1436d8ca8), m_kProcessMap(DAT_1436d8cac),
        m_eCopyType(DAT_145c08ea0), m_cAppendChar(DAT_1438488fc) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  NiObject *Clone(NiCloningProcess &);
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LinkObject(NiStream &);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
public:
  char namedObjectState[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *pParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct BoneMapNode {
  void *entries[6];
  BoneMapNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class BoneMap;
extern void FUN_1402bc690(BoneMap *);
class BoneMap : public BSTObjectArenaScrapAlloc {
public:
  BoneMapNode *root;
  void *extra;
  BoneMap() : root(0), extra(0) {
    BoneMapNode *node = static_cast<BoneMapNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~BoneMap() { FUN_1402bc690(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  void *pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};

extern BSFixedString DAT_1458d5010;
extern NiAVObject *FUN_141c93980(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void FUN_1402b27c0(NiPointer<NiNode> &);
extern void FUN_141d8d080(NiAVObject *, NiAVObject *);
extern void FUN_141ba4720(NiAVObject *);
extern void FUN_140e784b0(AIProcess *, int, NiNode *);
namespace BSDismember {
struct FindRootFunctor {
  BoneMap &rMap;
  NiNode *pRoot;
  unsigned RootCount;
  bool Find(NiNode *p) { return DoFind(p); }

private:
  bool DoFind(NiNode *);
};
struct CloneBoneFunctor {
  BoneMap &rMap;
  const DISMEMBERMENT_CREATION_DATA &rInput;
  NiCloningProcess &rProc;
  NiNode *pRoot;
  NiNode *pHitBone;
  bool bStopCloning, bFoundHavok;
  CloneBoneFunctor(BoneMap &map, const DISMEMBERMENT_CREATION_DATA &input,
                   NiCloningProcess &proc, NiNode *root)
      : rMap(map), rInput(input), rProc(proc), pRoot(root), pHitBone(0),
        bStopCloning(false), bFoundHavok(false) {}
  NiNode *Clone() { return DoClone(rInput.spModelRoot, false, false); }

private:
  NiNode *DoClone(NiNode *, bool, bool);
};
} // namespace BSDismember
struct CollectBones {
  BoneMap &map;
};
struct MergeBones {
  NiNode *&phitbone;
  NiPointer<NiNode> &root;
};
extern void FUN_1402babf0(NiNode *, const CollectBones &);
extern void FUN_1402bafc0(NiNode *, const CollectBones &);
extern void FUN_1402bacb0(NiNode *, const MergeBones &);
extern void FUN_1402baa70(NiNode *, const MergeBones &);
class BGSDismembermentManager {
  void MergePreviousSeveredLimbs(const DISMEMBERMENT_CREATION_DATA &,
                                 NiPointer<NiNode> &, NiPointer<NiNode> &,
                                 Actor *) throw();
};
// src: PC_PDB_2019 0x1402b0b30
void BGSDismembermentManager::MergePreviousSeveredLimbs(
    const DISMEMBERMENT_CREATION_DATA &arInput, NiPointer<NiNode> &aspLimb,
    NiPointer<NiNode> &aspPrevLimb, Actor *apActor) throw() {
  BoneMap boneMap;
  CollectBones previous = {boneMap};
  FUN_1402babf0(aspPrevLimb.m_pObject, previous);
  CollectBones current = {boneMap};
  FUN_1402bafc0(aspLimb.m_pObject, current);
  NiCloningProcess cproc(1.0f);
  cproc.m_eCopyType = 1;
  BSDismember::FindRootFunctor fr = {boneMap, 0, 0};
  if (arInput.spModelRoot)
    fr.Find(arInput.spModelRoot);
  BSDismember::CloneBoneFunctor cb(boneMap, arInput, cproc, fr.pRoot);
  NiPointer<NiNode> sprootBoneParent(cb.Clone());
  NiNode *phitbone = cb.pHitBone;
  MergeBones previousBones = {phitbone, sprootBoneParent};
  FUN_1402bacb0(aspPrevLimb.m_pObject, previousBones);
  MergeBones currentBones = {phitbone, sprootBoneParent};
  FUN_1402baa70(aspLimb.m_pObject, currentBones);
  FUN_1402b27c0(sprootBoneParent);
  NiNode *model = apActor ? (*reinterpret_cast<ActorSceneMethods **>(apActor))
                                ->Get3D(apActor, false)
                          : 0;
  NiNode *attach =
      static_cast<NiNode *>(FUN_141c93980(model, DAT_1458d5010, true, true));
  NiAVObject *detached = aspLimb.m_pObject;
  while (detached->pParent && detached->pParent != attach)
    detached = detached->pParent;
  FUN_141d8d080(detached, sprootBoneParent.m_pObject);
  FUN_141ba4720(detached);
  attach->AttachChild(sprootBoneParent.m_pObject, true);
  if (apActor && apActor->pCurrentProcess)
    FUN_140e784b0(apActor->pCurrentProcess, arInput.eLimb,
                  sprootBoneParent.m_pObject);
}
}   // namespace f4m_1402b0b30

// @f4 0x1402b0dc0
namespace f4m_1402b0dc0 {
class NiObject;
extern void FUN_1401952f0(void *table);
extern void FUN_140195230(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  FUN_140195230(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  FUN_1401952f0(this);
}

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(DAT_1436d8ca8), m_kProcessMap(DAT_1436d8cac),
        m_eCopyType(DAT_145c08ea0), m_cAppendChar(DAT_1438488fc) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  NiObject *Clone(NiCloningProcess &);
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LinkObject(NiStream &);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
public:
  char namedObjectState[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *pParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct CollisionTreeNode {
  NiPointer<bhkNPCollisionObject> *entries[6];
  CollisionTreeNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class CollisionSet;
extern void FUN_1402bc5c0(CollisionSet *);
class CollisionSet : public BSTObjectArenaScrapAlloc {
public:
  CollisionTreeNode *root;
  void *extra;
  CollisionSet() : root(0), extra(0) {
    CollisionTreeNode *node = static_cast<CollisionTreeNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~CollisionSet() { FUN_1402bc5c0(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  void Set(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  void *pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};
class BGSBodyPart;
class BGSBodyPartData;
struct BodyPartVisitor {
  const DISMEMBERMENT_CREATION_DATA &input;
  Actor *&actor;
  BGSBodyPart *&bodyPart;
};
struct CollisionVisitor {
  CollisionSet &collisionObjects;
};
class HandleManager;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
  static bool GetSmartPointer(const Handle &aHandle, NiPointer<T> &out) {
    unsigned bits = aHandle.iBits;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      unsigned age = bits & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.pObject));
      if (!(entry.iHandleEntryBits & 0x4000000) ||
          (entry.iHandleEntryBits & 0x3e00000) != age ||
          (out.m_pObject->m_uiRefCount >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.m_pObject != 0;
  }
};
extern BGSBodyPartData *FUN_140d6fdc0(const Actor *);
extern BGSBodyPart *FUN_14055f600(const BGSBodyPartData *, int);
extern void FUN_1402b8e00(NiNode *, BodyPartVisitor &);
extern void FUN_1402bb080(NiNode *, CollisionVisitor &);
extern NiAVObject *FUN_141c93980(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void FUN_141b97810(NiObjectNET *, BSFixedString &);
extern BSFixedString DAT_1458d5010;
class BGSDismembermentManager {
  // Q14: the cloning operation has no exception cleanup.
  NiPointer<NiNode>
  DoModelSwapDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) throw();
};

// src: PC_PDB_2019 0x1402b0dc0
NiPointer<NiNode> BGSDismembermentManager::DoModelSwapDismemberment(
    const DISMEMBERMENT_CREATION_DATA &arInput) throw() {
  CollisionSet cacheColObjSet;
  NiCloningProcess cloningProcess(1.0f);
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> actorHandle;
  actorHandle.iBits = arInput.hActor.iBits;
  NiPointer<TESObjectREFR> spactorhandle;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(actorHandle,
                                                     spactorhandle);
  Actor *pactor = spactorhandle.m_pObject->cFormType == 65
                      ? static_cast<Actor *>(spactorhandle.m_pObject)
                      : 0;
  NiNode *root =
      (*reinterpret_cast<ActorSceneMethods **>(pactor))->Get3D(pactor, false);
  BGSBodyPartData *parts = FUN_140d6fdc0(pactor);
  BGSBodyPart *pbodyPart = parts ? FUN_14055f600(parts, arInput.eLimb) : 0;
  if (!arInput.bExplode) {
    BodyPartVisitor visitor = {arInput, pactor, pbodyPart};
    FUN_1402b8e00(root, visitor);
  }
  NiPointer<NiNode> copy(
      arInput.spDismemberBone->Clone(cloningProcess)->IsNode());
  CollisionVisitor visitor = {cacheColObjSet};
  FUN_1402bb080(copy.m_pObject, visitor);
  NiAVObject *existing = FUN_141c93980(root, DAT_1458d5010, true, true);
  if (!existing || !existing->IsNode()) {
    void *storage = MemoryManager::Instance().Allocate(320, 16, true);
    NiNode *node = storage ? new (storage) NiNode(0) : 0;
    FUN_141b97810(node, DAT_1458d5010);
    root->AttachChild(node, true);
  }
  return copy;
}
}   // namespace f4m_1402b0dc0
