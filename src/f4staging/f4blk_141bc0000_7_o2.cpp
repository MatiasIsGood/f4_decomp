// src/f4staging/f4blk_141bc0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141bc7060
namespace f4m_141bc7060 {
class NiGeometry;

int FUN_141bc7060(const NiGeometry*)
{
    return 0;
}
}   // namespace f4m_141bc7060

// @f4 0x141bc7070
namespace f4m_141bc7070 {
// src: modding community (Gamebryo NiUpdateData: time, culler, flags)
struct GeometryUpdateData {
    float time;        // 00
    uint32_t unk04;
    void* culler;      // 08
    uint64_t flags;    // 10
    uint32_t unk18;    // 18
};

// src: reasoned. The object at +0x100 that is told about the new data; vtable slot 41 takes an update record.
class GeometryDataListener {
public:
    virtual ~GeometryDataListener();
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
    virtual void Unk40();
    virtual void Update(GeometryUpdateData& data);
};

// src: modding community (Gamebryo NiGeometryData: reference counted, DeleteThis is vtable slot 1)
class NiGeometryData {
public:
    virtual ~NiGeometryData();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiGeometry@@) seen through the members this function sets; a separate stand-in name because another
// function of this file declares NiGeometry for its comparison.
struct NiGeometryModelView {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    GeometryDataListener* listener;  // 100
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    NiGeometryData* modelData;       // 130
};

// src: modding community (NiGeometry::SetModelData, slot 60) and RTTI. Takes the new model data: refreshes the
// listener first, then holds a reference on the data and drops the old one.
void SetModelData(NiGeometryModelView* geometry, NiGeometryData* data)
{
    if (!data) {
        return;
    }
    if (geometry->listener) {
        GeometryUpdateData update;
        update.time = 0.0f;
        update.culler = 0;
        update.flags = 0;
        update.unk18 = 0;
        geometry->listener->Update(update);
    }
    NiGeometryData* old = geometry->modelData;
    if (old != data) {
        _InterlockedIncrement(&data->refCount);
        geometry->modelData = data;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_141bc7070

// @f4 0x141bc77f0
namespace f4m_141bc77f0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void target();
};
struct Obj {
    char m_pad[0x130];
    Base* m_obj;
};

void FUN_141bc77f0(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_141bc77f0

// @f4 0x141bc7810
namespace f4m_141bc7810 {
class EntryBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual bool unknown168();
};

struct Entry : EntryBase
{
    uint8_t unknown008[0x38];
    Entry* next;
};

struct Object
{
    uint8_t unknown000[0x18];
    Entry* entry;
    uint8_t unknown020[0x110];
    void* target;
};

void FUN_141baf4f0(void* target, int value);

void FUN_141bc7810(Object* object)
{
    int value = 0x4000;
    Entry* current = object->entry;
    while (current)
    {
        if (current->unknown168())
        {
            value = 0;
            break;
        }
        current = current->next;
    }
    FUN_141baf4f0(object->target, value);
}
}   // namespace f4m_141bc7810

// @f4 0x141bc7870
namespace f4m_141bc7870 {
class NiCloningProcess;
class NiObject;
class NiAVObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct NiRTTI;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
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
  virtual bhkRigidBody *IsBhkRigidBody();
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  long m_uiRefCount;
};

extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
extern void FUN_141ba4780(NiAVObject *self, NiCloningProcess &kCloning);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class NiAVObject : public NiObject {
  char sceneState[272];
};
class NiSkinInstance : public NiObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  void operator=(T *value) {
    T *old = m_pObject;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->m_uiRefCount);
      m_pObject = value;
      if (old && !_InterlockedDecrement(&old->m_uiRefCount))
        old->DeleteThis();
    }
  }
};

class NiGeometry : public NiAVObject {
public:
  NiPointer<class NiProperty> spProperties[2];
  NiPointer<class NiGeometryData> m_spModelData;
  NiPointer<NiSkinInstance> m_spSkinInstance;
  void *pRendererData;
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141bc7870
void NiGeometry::ProcessClone(NiCloningProcess &kCloning) {
  FUN_141ba4780(this, kCloning);
  NiObject *pkClone = 0;
  kCloning.Lookup(this, pkClone);
  NiGeometry *pkGeom = static_cast<NiGeometry *>(pkClone);
  if (m_spSkinInstance.m_pObject) {
    if (kCloning.Lookup(m_spSkinInstance.m_pObject, pkClone))
      pkGeom->m_spSkinInstance = static_cast<NiSkinInstance *>(pkClone);
    else {
      pkGeom->m_spSkinInstance = static_cast<NiSkinInstance *>(
          m_spSkinInstance.m_pObject->CreateClone(kCloning));
      m_spSkinInstance.m_pObject->ProcessClone(kCloning);
    }
  }
}
}   // namespace f4m_141bc7870

// @f4 0x141bc7a00
namespace f4m_141bc7a00 {
struct GeometryProperty {
    char base[0x18];
    void* reference;
};

struct Geometry {
    char base[0x108];
    uint64_t flags;
    char reserved[0x10];
    GeometryProperty* primaryProperty;
    GeometryProperty* secondaryProperty;
};

struct BinaryStream;
extern void FUN_141b97e60(Geometry*, BinaryStream*);

void FUN_141bc7a00(Geometry* geometry, BinaryStream* stream)
{
    FUN_141b97e60(geometry, stream);

    const uint64_t propertyFlag = UINT64_C(1) << 46;
    if (geometry->secondaryProperty && geometry->secondaryProperty->reference)
        geometry->flags |= propertyFlag;
    if (geometry->primaryProperty && geometry->primaryProperty->reference)
        geometry->flags |= propertyFlag;
}
}   // namespace f4m_141bc7a00

// @f4 0x141bc7a60
namespace f4m_141bc7a60 {
// Sets the selective-update flags of a geometry: its base class's part, then, when it has geometry data, sets
// flag bits 2 and 1 and reports an update that is not rigid.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiAVObject
{
public:
    void FUN_141ba3dc0(bool& update, bool transforms, bool& rigid);   // NiAVObject::SetSelectiveUpdateFlags

    unsigned char unknown000[0x108];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

class NiObject;

// src: RTTI (NiGeometry); geometryData named by its RTTI type (NiGeometryData).
class NiGeometry : public NiAVObject
{
public:
    void FUN_141bc7a60(bool& update, bool transforms, bool& rigid);

    unsigned char unknown110[0x28];
    NiObject* geometryData;
};

void NiGeometry::FUN_141bc7a60(bool& update, bool transforms, bool& rigid)
{
    NiAVObject::FUN_141ba3dc0(update, transforms, rigid);
    if (geometryData)
    {
        flags |= 4;
        update = true;
        flags |= 2;
        rigid = false;
    }
}
}   // namespace f4m_141bc7a60
