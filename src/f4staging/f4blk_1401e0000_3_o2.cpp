// src/f4staging/f4blk_1401e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1401e3110
namespace f4m_1401e3110 {
struct Object;

struct Object
{
	unsigned char u0;
	char pad01[0x7];
	unsigned __int64 u8;
	float f10;
	float f14;
	float f18;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* FUN_1401e3110(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->f10 = DAT_145c08da0;
	apThis->f14 = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apThis->f18 = v0;
	return apThis;
}
}   // namespace f4m_1401e3110

// @f4 0x1401e3150
namespace f4m_1401e3150 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeBuffer(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct ByteSizedBuffer
{
    uint8_t length;
    void* data;
};

void FUN_1401e3150(ByteSizedBuffer* buffer)
{
    FreeBuffer(buffer->data);
    buffer->length = 0;
    buffer->data = 0;
}
}   // namespace f4m_1401e3150

// @f4 0x1401e3420
namespace f4m_1401e3420 {
class NiNode;
class NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
};
class NiAVObject {
public:
    struct Methods {
        void *inherited[4];
        NiNode *(*AsNode)(NiAVObject *);
    } *methods;
    char objectState[0x28];
    NiMatrix3 m_kLocalRotate;
};
class NiNode : public NiAVObject {
public:
    char nodeState[0x128 - sizeof(NiAVObject)];
    NiAVObject **children;
    unsigned short capacity, size;
    NiAVObject *GetAt(unsigned index) const {
        return size > index ? children[index] : 0;
    }
};
class Actor;
class TESObjectREFR {
public:
    struct Methods {
        void *inherited[140];
        NiAVObject *(*Get3D)(TESObjectREFR *);
    } *methods;
    char formState[0x12];
    unsigned char cFormType;
    NiAVObject *Get3D() { return methods->Get3D(this); }
    Actor *AsActor();
};
class Actor : public TESObjectREFR {};
inline Actor *TESObjectREFR::AsActor() {
    return cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
}
class RagDollBone;
class RagDollData {
    unsigned char iBoneCount;
    RagDollBone *pBoneArray;
    NiPoint3 Bip01Rot;
public:
    bool UpdateDataFromReference(TESObjectREFR *apRef);
};

extern bool FUN_141b906a0(const NiMatrix3 *self, float &rfXAngle, float &rfYAngle, float &rfZAngle);
extern void FUN_1401e3a20(RagDollData *self, TESObjectREFR *apRef);
extern bool FUN_1401e3b10(RagDollData *self, NiNode *apNode, unsigned &aiBoneIndex, bool abInit);

// src: PC_PDB_2019 0x1401e3420
bool RagDollData::UpdateDataFromReference(TESObjectREFR *apRef) {
    unsigned ibone = 0;
    bool success = true;
    if (apRef && apRef->Get3D()) {
        NiAVObject *object = apRef->Get3D();
        NiNode *node = object ? object->methods->AsNode(object) : 0;
        if (apRef->AsActor()) {
            NiAVObject *root = apRef->Get3D();
            NiNode *actorNode = root ? root->methods->AsNode(root) : 0;
            NiAVObject *bone = actorNode ? actorNode->GetAt(0) : 0;
            if (bone) {
                FUN_141b906a0(&bone->m_kLocalRotate, Bip01Rot.x, Bip01Rot.y, Bip01Rot.z);
            }
        }
        if (!iBoneCount)
            FUN_1401e3a20(this, apRef);
        if (iBoneCount)
            success = FUN_1401e3b10(this, node, ibone, false);
        if (!success)
            FUN_1401e3a20(this, apRef);
    }
    return ibone == iBoneCount && success;
}
}   // namespace f4m_1401e3420

// @f4 0x1401e3970
namespace f4m_1401e3970 {
struct Object_1401e3970;

struct Object2_1401e3970
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual Object_1401e3970* unk20() = 0;
};

struct ObjectBase_1401e3970
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void* unk30() = 0;
};

struct Object_1401e3970 : ObjectBase_1401e3970
{
    uint8_t unk08[0x100];
    int32_t flags;
    uint8_t unk10c[0x1c];
    Object2_1401e3970** entries;
    uint8_t unk130[2];
    uint16_t count;
};

void* FUN_141d7f370(Object_1401e3970* object);
uint8_t FUN_1401e3970(Object_1401e3970* obj)
{
    uint8_t result = 0;
    if (obj == 0)
        goto done;

    if (FUN_141d7f370(obj) != 0)
    {
        uint64_t flags = obj->flags;
        if (((uint8_t)(flags >> 14) & 1) != 0)
        {
            if (obj->unk30() != 0)
                goto done;
        }
        result = 1;
    }

    uint32_t count = obj->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        Object2_1401e3970* entry = obj->entries[i];
        if (entry != 0)
        {
            Object_1401e3970* sub = entry->unk20();
            if (sub != 0)
                result += FUN_1401e3970(sub);
        }
    }

done:
    return result;
}
}   // namespace f4m_1401e3970

// @f4 0x1401e3b10
namespace f4m_1401e3b10 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 entry[3];
  bool ToEulerAnglesXYZ(float &rfXAngle, float &rfYAngle,
                        float &rfZAngle) const;
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

class NiNode;
class BSFadeNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void vf01();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual void *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char pad8[0x28];
  NiTransform local;
  char pad70[0x108 - 0x70];
  unsigned long long flags;
  char pad110[0x10];
  bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
template <class T> class NiTObjectArray {
public:
  void *vtable;
  T *data;
  unsigned short capacity;
  unsigned short size;
  unsigned short esize;
  unsigned short growBy;
  unsigned short GetSize() const { return size; }
  T &GetAt(unsigned i) const { return data[i]; }
};
class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiAVObject *> children;
};

class CFilter {
  unsigned int iFilter;

public:
  unsigned int GetLayer() const { return (iFilter >> 8) & 0x1f; }
};
class bhkNPCollisionObject {
public:
  static bhkNPCollisionObject *GetbhkNPCollisionObject(NiAVObject *apObj);
  CFilter GetCollisionFilterInfo() const;
};

struct RagDollBone {
  unsigned char cLayer;
  NiPoint3 Position;
  NiPoint3 Rotation;
};

class RagDollData {
public:
  unsigned char iBoneCount;
  RagDollBone *pBoneArray;
  NiPoint3 Bip01Rot;

protected:
  bool UpdateRagDollDataFromNode(NiNode *apNode, unsigned int &aiBoneIndex,
                                 bool abInit);
};

// src: PC_PDB_2019 0x1401e3b10
bool RagDollData::UpdateRagDollDataFromNode(NiNode *apNode,
                                            unsigned int &aiBoneIndex,
                                            bool abInit) {
  bool bResult = true;
  if (apNode && aiBoneIndex < iBoneCount) {
    bhkNPCollisionObject *pCollision =
        bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
    if (!pCollision || !apNode->GetFlag(14) || !apNode->IsFadeNode()) {
      if (pCollision) {
        if (abInit)
          pBoneArray[aiBoneIndex].cLayer =
              pCollision->GetCollisionFilterInfo().GetLayer();
        else if (pBoneArray[aiBoneIndex].cLayer !=
                 pCollision->GetCollisionFilterInfo().GetLayer())
          return false;
        pBoneArray[aiBoneIndex].Position = apNode->local.translate;
        apNode->local.rotate.ToEulerAnglesXYZ(
            pBoneArray[aiBoneIndex].Rotation.x,
            pBoneArray[aiBoneIndex].Rotation.y,
            pBoneArray[aiBoneIndex].Rotation.z);
        ++aiBoneIndex;
      }
      unsigned int count = apNode->children.GetSize();
      for (unsigned int i = 0; i < count; ++i) {
        NiAVObject *pChild = apNode->children.GetAt(i);
        if (pChild) {
          NiNode *pNode = pChild->IsNode();
          if (pNode) {
            if (!UpdateRagDollDataFromNode(pNode, aiBoneIndex, abInit))
              bResult = false;
          }
        }
        if (aiBoneIndex >= iBoneCount)
          break;
      }
    }
  }
  return bResult;
}
}   // namespace f4m_1401e3b10

// @f4 0x1401e3cd0
namespace f4m_1401e3cd0 {
class NiNode;
class NiCamera;
class NiSwitchNode;
class BSFadeNode;

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;  // src: reasoned (NiPoint3's x, y, z plus w)
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);

    NiPoint4 m_pEntry[3];  // src: reasoned (Gamebryo NiMatrix3 rows)
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();   // src: reasoned (slot 0x30, overridden only by BSFadeNode)
};

class NiAVObject : public NiObject
{
public:
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UpdateWorldData(NiUpdateData* apData);   // src: PC_PDB_2019 0x141ba40f0

    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;               // 0x28
    NiMatrix3 m_kLocalRotate;         // 0x30  src: reasoned
    NiPoint3 m_kLocalTranslate;       // 0x60  src: reasoned
    unsigned char pad_006c[0x9c];
    unsigned long long m_uFlags;     // 0x108  src: reasoned
    unsigned char pad_0110[0x10];
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class CFilter
{
public:
    unsigned int uiFilter;
};

namespace hknpMotionPropertiesId {
    enum Preset {
        STATIC = 0,
        DYNAMIC = 1,   // src: reasoned
        KEYFRAMED = 2
    };
}

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    CFilter GetCollisionFilterInfo() const;
    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;

    unsigned char pad_0000[0x18];
    unsigned short usFlags;   // 0x18  src: reasoned
};

struct RagDollBone
{
    unsigned char ucLayer;   // 0x0   src: reasoned
    NiPoint3 kPosition;      // 0x4   src: reasoned
    NiPoint3 kRotation;      // 0x10  src: reasoned
};

class RagDollData
{
public:
    unsigned char iBoneCount;
    RagDollBone* pBoneArray;
    NiPoint3 Bip01Rot;

protected:
    bool UpdateNodeFromRagDollData(NiNode* apNode, unsigned int& aiBoneIndex);
};

// src: PC_PDB_2019 0x1401e3cd0
bool RagDollData::UpdateNodeFromRagDollData(NiNode* apNode, unsigned int& aiBoneIndex)
{
    bool bResult = true;
    if (apNode && aiBoneIndex < iBoneCount)
    {
        bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
        bool bWasFlagged = pCollision ? (pCollision->usFlags & 0x80) != 0 : true;
        bool bSelectiveUpdate = (apNode->m_uFlags >> 14) & 1;
        if (!pCollision || !bSelectiveUpdate || !apNode->IsFadeNode())
        {
            if (pCollision)
            {
                if (pBoneArray[aiBoneIndex].ucLayer != ((pCollision->GetCollisionFilterInfo().uiFilter >> 8) & 0x1F))
                    return false;
                apNode->m_kLocalTranslate = pBoneArray[aiBoneIndex].kPosition;
                NiMatrix3 rot;
                rot.FromEulerAnglesXYZ(pBoneArray[aiBoneIndex].kRotation.x, pBoneArray[aiBoneIndex].kRotation.y, pBoneArray[aiBoneIndex].kRotation.z);
                apNode->m_kLocalRotate = rot;
                pCollision->usFlags |= 0x40;
                pCollision->SetMotionType(hknpMotionPropertiesId::DYNAMIC);
                pCollision->usFlags |= 0x80;
                ++aiBoneIndex;
            }
            {
                NiUpdateData UpdateData;
                apNode->UpdateWorldData(&UpdateData);
            }
            if (pCollision)
            {
                if (bWasFlagged)
                    pCollision->usFlags |= 0x80;
                else
                    pCollision->usFlags &= ~0x80;
            }
            unsigned int uiCount = apNode->m_kChildren.GetSize();
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
                if (pChild)
                {
                    NiNode* pChildNode = pChild->IsNode();
                    if (pChildNode && !UpdateNodeFromRagDollData(pChildNode, aiBoneIndex))
                        bResult = false;
                }
                if (aiBoneIndex >= iBoneCount)
                    break;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1401e3cd0

// @f4 0x1401e3ff0
namespace f4m_1401e3ff0 {
struct NiMatrix3 {
    float entry[3][4];
};

extern "C" bool FUN_141b906a0(const NiMatrix3* matrix, float* outX, float* outY, float* outZ);

struct NiNode;

struct NiAVObject {
    virtual ~NiAVObject();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual NiNode* IsNode();

    uint8_t unk08[0x28];
    NiMatrix3 localRotate;
};

struct NiNode : NiAVObject {
    uint8_t unk60[0xC8];
    NiAVObject** childrenData;
    uint16_t childrenSize;
    uint16_t childrenFirstFree;
};

struct TESForm;

struct TESFormVTable {
    void* slots[0x460 / sizeof(void*)];
    NiAVObject* (*Get3D)(TESForm* self);
};

struct TESForm {
    const TESFormVTable* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

struct Actor : TESForm {};

struct ActorRootChildEulerAngles {
    uint64_t unk00;
    uint64_t unk08;
    float x;
    float y;
    float z;
};

// src: reasoned
void ReadActorRootChildEulerAngles(ActorRootChildEulerAngles* outAngles, TESForm* form) {
    if (!form) {
        return;
    }

    Actor* actor = (form->formType == 0x41) ? static_cast<Actor*>(form) : nullptr;
    if (!actor) {
        return;
    }

    NiAVObject* rootObj = form->vtable->Get3D(form);
    if (!rootObj) {
        return;
    }

    NiNode* rootNode = rootObj->IsNode();
    if (!rootNode) {
        return;
    }

    if (rootNode->childrenFirstFree > 0) {
        NiAVObject* firstChild = rootNode->childrenData[0];
        if (firstChild) {
            FUN_141b906a0(&firstChild->localRotate, &outAngles->x, &outAngles->y, &outAngles->z);
        }
    }
}
}   // namespace f4m_1401e3ff0
