// src/f4staging/f4blk_141c80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c81020
namespace f4m_141c81020 {
struct Object
{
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
    virtual void* unknown140(double first, double second, double third, uint16_t value, void* pointer);
};

struct Container
{
    uint8_t unknown000[0x38];
    Object* object;
};

void* FUN_141c81020(Container* container, double first, double second, double third, uint16_t value, void* pointer)
{
    Object* object = container->object;
    if (object != nullptr)
    {
        void* result = object->unknown140(first, second, third, value, pointer);
        if (result != nullptr)
            return result;
    }
    return nullptr;
}
}   // namespace f4m_141c81020

// @f4 0x141c81060
namespace f4m_141c81060 {
struct Vec3_141c81060 { float x, y, z; };

struct Body_141c81060 { char pad[0x20]; void* shapeKey; };

struct Listener_141c81060 {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void Notify(Body_141c81060* body, float f, uint16_t idx, void* shapeKey, Vec3_141c81060* out, void* extra);
};

struct Handler_141c81060 {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void Finish(uint16_t idx);
};

struct NiPSysCollider {
    char pad0[0x14];
    bool notifyListener;
    bool notifyHandler;
    char pad1[2];
    Listener_141c81060* listener;
    float pos[3];
    float radius;
    Body_141c81060* body;

    void FUN_141c81060(void* unused, Handler_141c81060* handler, uint16_t idx, Vec3_141c81060* out, void* unused2, void* extra);
};

void NiPSysCollider::FUN_141c81060(void* unused, Handler_141c81060* handler, uint16_t idx, Vec3_141c81060* out, void* unused2, void* extra)
{
    out[idx].x = pos[0];
    out[idx].y = pos[1];
    out[idx].z = pos[2];
    if (notifyListener && listener)
        listener->Notify(body, radius, idx, body->shapeKey, out, extra);
    if (notifyHandler)
        handler->Finish(idx);
}
}   // namespace f4m_141c81060

// @f4 0x141c81110
namespace f4m_141c81110 {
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
extern void FUN_141b94ce0(NiObject *self, NiCloningProcess &kCloning);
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

class NiPSysSpawnModifier : public NiObject {};
class NiPSysColliderManager : public NiObject {};
class NiPSysCollider : public NiObject {
  float m_fBounce;
  bool m_bSpawnOnCollide, m_bDieOnCollide;
  NiPSysSpawnModifier *m_pkSpawnModifier;
  float m_kCollisionPoint[3], m_fCollisionTime;
  NiPSysColliderManager *m_pkManager;
  NiPSysCollider *m_spNext;

public:
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c81110
void NiPSysCollider::ProcessClone(NiCloningProcess &kCloning) {
  FUN_141b94ce0(this, kCloning);
  NiObject *clone = 0;
  kCloning.Lookup(this, clone);
  NiPSysCollider *dest = static_cast<NiPSysCollider *>(clone);
  if (m_pkSpawnModifier) {
    if (kCloning.Lookup(m_pkSpawnModifier, clone))
      dest->m_pkSpawnModifier = static_cast<NiPSysSpawnModifier *>(clone);
    else
      dest->m_pkSpawnModifier = m_pkSpawnModifier;
  }
  if (m_pkManager) {
    if (kCloning.Lookup(m_pkManager, clone))
      dest->m_pkManager = static_cast<NiPSysColliderManager *>(clone);
    else
      dest->m_pkManager = m_pkManager;
  }
  if (m_spNext)
    m_spNext->ProcessClone(kCloning);
}
}   // namespace f4m_141c81110

// @f4 0x141c812b0
namespace f4m_141c812b0 {
// src: PC_PDB_2019 0x141c812b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiPSysColliderManager;
class NiPSysSpawnModifier;

class NiObject
{
protected:
    NiObject();
    virtual ~NiObject();
    uint8_t pad08[0x8];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

struct NiPointer_NiPSysCollider
{
    NiPointer_NiPSysCollider() : unk00(0) {}

    uint64_t unk00;   // 00
};

extern NiPoint3 DAT_145c08da0;

class NiPSysCollider : public NiObject
{
public:
protected:
    NiPSysCollider(float, bool, bool, NiPSysSpawnModifier*);

public:
    float m_fBounce;   // 10
    bool m_bSpawnOnCollide;   // 14
    bool m_bDieOnCollide;   // 15
    NiPSysSpawnModifier* m_pkSpawnModifier;   // 18
    NiPoint3 m_kCollisionPoint;   // 20 NiPoint3
    float m_fCollisionTime;   // 2C
    NiPSysColliderManager* m_pkManager;   // 30
    NiPointer_NiPSysCollider m_spNext;   // 38 NiPointer<NiPSysCollider>
};

NiPSysCollider::NiPSysCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier* pkSpawnModifier)
    : NiObject(), m_fBounce(fBounce), m_bSpawnOnCollide(bSpawnOnCollide), m_bDieOnCollide(bDieOnCollide), m_pkSpawnModifier(pkSpawnModifier), m_kCollisionPoint(DAT_145c08da0), m_fCollisionTime(0.0f), m_pkManager(0), m_spNext()
{
}
}   // namespace f4m_141c812b0

// @f4 0x141c81350
namespace f4m_141c81350 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// Stand-in for the NiObject base (src: RTTI); its constructor is FUN_141b94ee0.
class NiObject_FUN_141b94ee0
{
public:
    NiObject_FUN_141b94ee0() throw();
    virtual ~NiObject_FUN_141b94ee0();

    char pad08[0x10 - 0x8];
};

// src: RTTI (class name)
class NiPSysCollider : public NiObject_FUN_141b94ee0
{
public:
    NiPSysCollider() throw();
    virtual ~NiPSysCollider();

    float bounce;           // 0x10
    bool spawnOnCollide;    // 0x14
    bool dieOnCollide;      // 0x15
    void* spawnModifier;    // 0x18
    float normal[3];        // 0x20
    uint32_t pad2c;         // 0x2c
    void* manager;          // 0x30
    void* next;             // 0x38
};

NiPSysCollider::NiPSysCollider() throw()
    : bounce(1.0f), spawnOnCollide(false), dieOnCollide(false), spawnModifier(0)
{
    normal[0] = DAT_145c08da0;
    normal[1] = DAT_145c08da4;
    normal[2] = DAT_145c08da8;
    pad2c = 0;
    manager = 0;
    next = 0;
}
}   // namespace f4m_141c81350

// @f4 0x141c813c0
namespace f4m_141c813c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    Object2* m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141c813c0(Object* apArg1, int apArg2)
{
    if (apArg1->m38 != 0)
    {
        Object2* value = apArg1->m38;
        if (_InterlockedDecrement((long*)&apArg1->m38->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c813c0

// @f4 0x141c81440
namespace f4m_141c81440 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c3e8;

class NiPSysCollider {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysCollider::GetRTTI() const
{
    return &DAT_145c0c3e8;
}
}   // namespace f4m_141c81440

// @f4 0x141c81450
namespace f4m_141c81450 {
struct Buffer_141c81450 {
    char* begin;          // 00
    char* end;            // 08
    void* parent;         // 10
    void* owner;          // 18
    unsigned int refs;    // 20
    char unk24[4];
    char data[8];         // 28
};

// src: reasoned; sets up an inline buffer of `size` bytes at +0x28 with one reference. Name unknown.
Buffer_141c81450* FUN_141c81450(Buffer_141c81450* buffer, void* owner, unsigned int size)
{
    buffer->owner = owner;
    char* data = buffer->data;
    buffer->parent = 0;
    buffer->refs = 1;
    buffer->end = data + size;
    buffer->begin = data;
    return buffer;
}
}   // namespace f4m_141c81450

// @f4 0x141c81480
namespace f4m_141c81480 {
struct Buffer_141c81480 {
    char* begin;                 // 00
    char* end;                   // 08
    Buffer_141c81480* parent;    // 10
    void* owner;                 // 18
    volatile long refs;          // 20
};

// src: reasoned; a view sharing the source buffer: copies its range and owner, points at it and adds a reference to it. Name unknown.
Buffer_141c81480* FUN_141c81480(Buffer_141c81480* buffer, Buffer_141c81480* source)
{
    buffer->begin = source->begin;
    buffer->end = source->end;
    buffer->parent = source;
    void* owner = source->owner;
    buffer->refs = 1;
    buffer->owner = owner;
    _InterlockedIncrement(&source->refs);
    return buffer;
}
}   // namespace f4m_141c81480

// @f4 0x141c814b0
namespace f4m_141c814b0 {
struct Part;
void FUN_141c81570(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_141c814b0();
};

// Hands the part on when there is one.
void Owner::FUN_141c814b0()
{
    if (part)
        FUN_141c81570(part);
}
}   // namespace f4m_141c814b0

// @f4 0x141c814d0
namespace f4m_141c814d0 {
// src: PC_PDB_2019 0x141c814d0
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(int iNumBytes);
    virtual unsigned int GetPosition() const;
    virtual void SetEndianSwap(bool b);
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes);
    unsigned __int64 m_uiAbsoluteCurrentPos;
};
class NiStream {
public:
    char pad[0x398];
    NiBinaryStream* m_pkIstr;
};
namespace BSStaticTriShapeDB {
    struct CpuBuffer { unsigned char* pVertexData; unsigned short* pIndexData; CpuBuffer* pParent; const unsigned __int64 uiVertexDesc; unsigned int RefCount; };
    CpuBuffer* CreateCpuBuffer(unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount);
    CpuBuffer* CreateShape(NiStream& arStream, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount);
}
BSStaticTriShapeDB::CpuBuffer* BSStaticTriShapeDB::CreateShape(NiStream& arStream, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount)
{
    unsigned int uiVertexSize = ((unsigned int)(aVertexDesc << 2) & 0x3c) * aVertexCount;
    unsigned int uiIndexSize = aIndexCount * 2;
    CpuBuffer* pBuffer = CreateCpuBuffer(aVertexDesc, uiVertexSize, uiIndexSize);
    { NiBinaryStream* s = arStream.m_pkIstr; s->m_uiAbsoluteCurrentPos += s->DoRead(pBuffer->pVertexData, uiVertexSize); }
    { NiBinaryStream* s = arStream.m_pkIstr; s->m_uiAbsoluteCurrentPos += s->DoRead(pBuffer->pIndexData, uiIndexSize); }
    return pBuffer;
}
}   // namespace f4m_141c814d0

// @f4 0x141c81570
namespace f4m_141c81570 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Obj_141c81570;
struct Obj_141c81570
{
    char pad[0x10];
    Obj_141c81570* member;           // 0x10
    char pad2[0x20 - 0x18];
    long refCount;          // 0x20

    void FUN_141c81570();
};


void Obj_141c81570::FUN_141c81570()
{
    if (_InterlockedDecrement(&refCount) == 0)
    {
        if (member)
            member->FUN_141c81570();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, true);
    }
}
}   // namespace f4m_141c81570

// @f4 0x141c816f0
namespace f4m_141c816f0 {
extern "C" void FUN_141c81570(void* ptr);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141c816f0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[8];
    volatile long refCount;
};

extern "C" void FUN_141c816f0(void** self)
{
    Cls_141c816f0* obj = static_cast<Cls_141c816f0*>(*self);
    if (_InterlockedDecrement(&obj->refCount) == 0) {
        if (obj->unk10 != nullptr) {
            FUN_141c81570(obj->unk10);
        }
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, true);
        *self = nullptr;
        return;
    }
    *self = nullptr;
}
}   // namespace f4m_141c816f0

// @f4 0x141c81770
namespace f4m_141c81770 {
struct Object_141c81770 {
    char unk00[0x20];
    int kind;  // 20
};

// src: reasoned; true when the object kind is 1. Name unknown.
bool FUN_141c81770(void* unused, Object_141c81770* const* object)
{
    return (*object)->kind == 1;
}
}   // namespace f4m_141c81770

// @f4 0x141c81790
namespace f4m_141c81790 {
extern unsigned char DAT_145c0c420[];
extern unsigned char DAT_145e4fc20[];
extern void* DAT_1438ccfd8;
extern void* DAT_145c0c418;
void* FUN_141c86630(void*);
void* FUN_141c870b0(void*);

void FUN_141c81790()
{
    if (DAT_1438ccfd8 == 0)
    {
        DAT_1438ccfd8 = FUN_141c86630(DAT_145c0c420);
    }
    if (DAT_145c0c418 == 0)
    {
        DAT_145c0c418 = FUN_141c870b0(DAT_145e4fc20);
    }
}
}   // namespace f4m_141c81790

// @f4 0x141c817e0
namespace f4m_141c817e0 {
extern "C" void* DAT_1438ccfd8;
extern "C" void* DAT_145c0c418;
extern "C" void* DAT_145e4fc20;
extern "C" void* FUN_141c870b0(void* self);

extern "C" void FUN_141c817e0()
{
    void* obj = DAT_1438ccfd8;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0])(obj, nullptr);
        DAT_1438ccfd8 = nullptr;
    }
    if (DAT_145c0c418 == nullptr) {
        DAT_145c0c418 = FUN_141c870b0(&DAT_145e4fc20);
    }
}
}   // namespace f4m_141c817e0

// @f4 0x141c81930
namespace f4m_141c81930 {
void FUN_141c81830();
void FUN_141c860e0(void*, void (*)());

void FUN_141c81930(void* apArg1)
{
    FUN_141c860e0(apArg1, FUN_141c81830);
}
}   // namespace f4m_141c81930
