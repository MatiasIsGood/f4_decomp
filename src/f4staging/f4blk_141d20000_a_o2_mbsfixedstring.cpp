// src/f4staging/f4blk_141d20000_a_o2_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x141d2a0f0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141d2a0f0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
namespace std {
struct _Container_base0 {
  __declspec(dllimport) void _Orphan_all();
};
} // namespace std

struct MemberName {
  union {
    char buffer[16];
    char *ptr;
  } storage;
  size_t size, capacity;

  const char *c_str() const {
    return capacity >= sizeof(storage.buffer) ? storage.ptr : storage.buffer;
  }
  __forceinline ~MemberName() {
    if (capacity >= sizeof(storage.buffer)) {
      char *allocation = storage.ptr;
      MemoryManager::Instance().Deallocate(allocation, false);
    }
    capacity = sizeof(storage.buffer) - 1;
    size = 0;
    storage.buffer[0] = 0;
  }
};

class MemberNames : public std::_Container_base0 {
public:
  MemberName *first, *last, *limit;

  struct Iterator {
    const MemberName *current;
    explicit Iterator(const MemberName *p) : current(p) {}
    const MemberName &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &rhs) const {
      return current != rhs.current;
    }
  };
  Iterator begin() const { return Iterator(first); }
  Iterator end() const { return Iterator(last); }
  __forceinline ~MemberNames() {
    if (first) {
      _Orphan_all();
      MemberName *endName = last;
      for (MemberName *name = first; name != endName; ++name)
        name->~MemberName();
      MemberName *allocation = first;
      MemoryManager::Instance().Deallocate(allocation, false);
      first = last = limit = 0;
    }
  }
};

namespace Json {
enum ValueType {
  nullValue,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};
class Value {
public:
  Value(ValueType type = nullValue);
  ~Value();
  // The returned vector owns three pointers and destroys each 32-byte string
  // before releasing its storage.
  MemberNames FUN_141496c40() const;
  Value &operator[](const char *key);

private:
  union {
    __int64 integer;
    double real;
    void *object;
  } value_;
  ValueType type_ : 8;
  unsigned allocated_ : 1;
  struct CommentInfo;
  CommentInfo *comments_;
  size_t start_, limit_;
};
} // namespace Json

class BSGeometrySegmentFlagData {
public:
  void ReadFromJson(const Json::Value &data);
};
struct BSGeometrySegmentSharedData {
  unsigned refCount;
  BSFixedString SSFFileName;
  unsigned uiNumSegments, uiTotalNumSegments;
  unsigned *pSegmentStarts;
  struct PerSegmentSharedData *pPerSegmentSharedData;
  BSGeometrySegmentFlagData SegmentsEnabledData;
};
class BSGeometrySegmentData;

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
  virtual void LoadBinary(NiStream &);
  virtual void LinkObject(NiStream &);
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
  virtual const NiControllerManager *IsNiControllerManager() const;
};
class BSGeometrySegmentData : public NiObject {
public:
  BSGeometrySegmentSharedData *spSharedData;
};
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual bool GetAppCulled() const;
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
};
class BSGeometry : public NiAVObject {
public:
  virtual void UpdatePropertyControllers(NiUpdateData &);
  virtual BSGeometrySegmentData *GetSegmentData() const;
};
namespace BSGraphics {
namespace Utility {
bool LoadSSFMetadata(const char *apSSFName, Json::Value &arOutJSONRoot);

// src: PC_PDB_2019 0x141d2a0f0
bool LoadSSFMetadata(NiAVObject *apRoot, const char *apSSFName) {
  if (apRoot) {
    Json::Value root;
    bool loaded = LoadSSFMetadata(apSSFName, root);
    if (!loaded)
      return false;
    {
      MemberNames names = root.FUN_141496c40();
      for (const auto &name : names) {
        const char *key = name.c_str();
        const Json::Value &data = root[key];
        BSFixedString geometryName(key);
        NiAVObject *object = apRoot->GetObjectByName(geometryName);
        if (!object)
          continue;
        BSGeometry *geometry = object->IsGeometry();
        if (!geometry)
          continue;
        BSGeometrySegmentData *segments = geometry->GetSegmentData();
        if (segments && segments->spSharedData)
          segments->spSharedData->SegmentsEnabledData.ReadFromJson(data);
      }
    }
    return loaded;
  }
  return false;
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace f4m_141d2a0f0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
