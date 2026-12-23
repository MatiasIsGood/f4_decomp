// src/f4staging/f4blk_141cf0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141cfa100
namespace f4m_141cfa100 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class ParticleArray_141cfa100 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~ParticleArray_141cfa100() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Member_FUN_140173900
{
public:
    ~Member_FUN_140173900() throw();
    char storage[0x18];
};

class Base_FUN_141b989c0
{
public:
    virtual ~Base_FUN_141b989c0() throw();
    char state[0x138];
};

// src: RTTI (class name and vtable)
class BSMasterParticleSystem : public Base_FUN_141b989c0
{
public:
    virtual ~BSMasterParticleSystem() throw();

    Member_FUN_140173900 member;      // 0x140
    ParticleArray_141cfa100 particles; // 0x158
};

BSMasterParticleSystem::~BSMasterParticleSystem() throw()
{
}
}   // namespace f4m_141cfa100

// @f4 0x141cfa270
namespace f4m_141cfa270 {
bool FUN_141cfaa20(void* a1);
void FUN_141cfacc0(void* a1, void* a2, bool a3);
void FUN_141b99400(void* a1, void* a2, int a3);

struct Data {
    uint8_t pad0[0x150];
    uint32_t field150;
    uint8_t pad154[0x20];
    float value;
    uint16_t count;
    uint16_t maxCount;
};

void FUN_141cfa270(Data* data, float* value, int index)
{
    uint64_t scratch;
    void* buffer = (uint8_t*)data + 0x140;
    FUN_141cfacc0(buffer, &scratch, true);
    uint32_t f = data->field150;
    uint16_t cnt = data->maxCount;
    if ((uint16_t)f < cnt) {
        cnt = (uint16_t)f;
    }
    data->count = cnt;
    if (cnt == 0) {
        if (!FUN_141cfaa20(data)) {
            return;
        }
    }
    float newValue = *value + data->value;
    data->value = newValue;
    float old = *value;
    *value = newValue;
    FUN_141b99400(data, value, index);
    *value = old;
}
}   // namespace f4m_141cfa270

// @f4 0x141cfa320
namespace f4m_141cfa320 {
class NiCamera;

class NiUpdateData {
public:
    float fTime;            // 0x00
    NiCamera* pCamera;      // 0x08
    uint32_t Flags;         // 0x10
};

class NiNode {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    char pad08[0x140 - 8];
};

struct StalePredicate_141cfacc0 {};
void FUN_141cfacc0(void* emitters, const StalePredicate_141cfacc0* predicate, bool abRemove) throw();

class BSMasterParticleSystem : public NiNode {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

    void* lEmitterObjListData;          // 0x140
    uint32_t lEmitterObjListCap;        // 0x148
    uint32_t pad14c;
    uint32_t lEmitterObjListSize;       // 0x150
    char pad154[0x174 - 0x154];
    float fMasterPSysTime;              // 0x174
    unsigned short usActiveEmitterObjCount;     // 0x178
    unsigned short usMaxEmitterObj;             // 0x17a

protected:
    bool ChildHasActiveParticles() const;
};

// src: PC_PDB_2019 0x141cfa320
void BSMasterParticleSystem::UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    StalePredicate_141cfacc0 predicate;
    FUN_141cfacc0(&lEmitterObjListData, &predicate, true);
    uint32_t count = lEmitterObjListSize;
    usActiveEmitterObjCount = (uint16_t)count < usMaxEmitterObj ? (uint16_t)count : usMaxEmitterObj;
    if (usActiveEmitterObjCount != 0 || ChildHasActiveParticles()) {
        float fTime = UpdateData.fTime + fMasterPSysTime;
        fMasterPSysTime = fTime;
        float fOldTime = UpdateData.fTime;
        UpdateData.fTime = fTime;
        NiNode::UpdateRigidDownwardPass(UpdateData, uFlags);
        UpdateData.fTime = fOldTime;
    }
}
}   // namespace f4m_141cfa320

// @f4 0x141cfa3d0
namespace f4m_141cfa3d0 {
void FUN_141b97e60();

void FUN_141cfa3d0(void)
{
    FUN_141b97e60();
    return;
}
}   // namespace f4m_141cfa3d0

// @f4 0x141cfa3e0
namespace f4m_141cfa3e0 {
void FUN_141cfa3e0(void* self, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(self) + 0x17a) = value;
}
}   // namespace f4m_141cfa3e0

// @f4 0x141cfa3f0
namespace f4m_141cfa3f0 {
extern void* DAT_142c4a948;
extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct RefObj_141cfa3f0 {
    uint64_t m_o0;
    long m_o8;
};

struct BSTArray_141cfa3f0 {
    RefObj_141cfa3f0** m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint32_t m_o10;
};

struct Functor_141cfa3f0 {
    void* m_o0;
    void* m_o8;
};

void FUN_141cfa3f0(void* pThis, RefObj_141cfa3f0* pObj) {
    BSTArray_141cfa3f0* pArray = (BSTArray_141cfa3f0*)((char*)pThis + 0x140);
    uint32_t foundIdx = 0xFFFFFFFF;
    uint32_t size = pArray->m_o10;
    for (uint32_t i = 0; i < size; ++i) {
        if (foundIdx != 0xFFFFFFFF) {
            return;
        }
        if (pArray->m_o0[i] == pObj) {
            foundIdx = i;
        }
    }
    if (foundIdx != 0xFFFFFFFF) {
        return;
    }

    Functor_141cfa3f0 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pArray;

    uint32_t idx = FUN_141b10d80(&pArray->m_o10, &functor, pArray->m_o8, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj_141cfa3f0** pSlot = &pArray->m_o0[idx];
        if (pSlot) {
            *pSlot = pObj;
            if (pObj) {
                _InterlockedIncrement(&pObj->m_o8);
            }
        }
    }
}
}   // namespace f4m_141cfa3f0

// @f4 0x141cfa4a0
namespace f4m_141cfa4a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x140];
    unsigned char m140; // +0x140
    uint8_t pad141[0x37];
    unsigned short m178; // +0x178
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b111f0(Object2*);

void FUN_141cfa4a0(Object* apArg1)
{
    apArg1->m178 = 0;
    Object2* sub = (Object2*)&apArg1->m140;
    Object3* value10 = (Object3*)sub->m0;
    if (sub->m0 != 0)
    {
        Object3* value8 = (Object3*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value10 = value8;
    }
}
}   // namespace f4m_141cfa4a0

// @f4 0x141cfa520
namespace f4m_141cfa520 {
struct FlagHolder
{
    uint8_t unknown000[0x19c];
    uint8_t flag19c;
};

struct Object
{
    uint8_t unknown000[0x158];
    FlagHolder** entries;
    uint8_t unknown160[0x8];
    uint32_t count168;
};

void FUN_141cfa520(Object* object)
{
    uint32_t count = object->count168;
    for (uint32_t i = 0; i < count; ++i)
    {
        FlagHolder* holder = object->entries[i];
        if (holder)
            holder->flag19c = 1;
    }
}
}   // namespace f4m_141cfa520

// @f4 0x141cfa560
namespace f4m_141cfa560 {
struct Slot_141cfa560
{
    void* object;           // 0x00
    char pad08[8];
    uint32_t state;         // 0x10
};

struct Owner_141cfa560
{
    char pad00[0x158];
    Slot_141cfa560 slot;    // 0x158
};

void FUN_141cfaea0(Owner_141cfa560* owner, Slot_141cfa560** slot);

void FUN_141cfa560(Owner_141cfa560* owner)
{
    Slot_141cfa560* p = &owner->slot;
    if (p->object)
        p->state = 0;
    Slot_141cfa560* slot = p;
    FUN_141cfaea0(owner, &slot);
}
}   // namespace f4m_141cfa560

// @f4 0x141cfa5a0
namespace f4m_141cfa5a0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float distanceSquared(const NiPoint3 &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
extern NiRTTI DAT_145fff100;
extern const NiPoint3 DAT_145c08e30;
struct SceneObject;
struct RenderMethods {
  void *objectMethods[2];
  const NiRTTI *(*getType)(SceneObject *);
  void *sceneMethods[42];
  void (*render)(SceneObject *, float, unsigned, void *);
  void *extraMethods[3];
  void (*select)(SceneObject *, SceneObject *);
};
struct SceneObject {
  RenderMethods *methods;
  char transform[0x64];
  float scale;
  char worldRotation[0x30];
  NiPoint3 position;
  char bounds[0x108 - 0xac];
  unsigned flags;
  char renderState[0x140 - 0x10c];
  unsigned localFlags;
  bool isKindOf(const NiRTTI *type) {
    for (const NiRTTI *r = methods->getType(this); r; r = r->parent)
      if (r == type)
        return true;
    return false;
  }
};
extern SceneObject *DAT_146721fc8;
struct ObjectArray {
  SceneObject **data;
  unsigned capacity, state, size;
  unsigned FUN_141cfab20(const NiPoint3 &, unsigned, unsigned);
  void FUN_141cfac30(const NiPoint3 &, unsigned, unsigned);
  void sort(const NiPoint3 &origin) {
    if (size > 1) {
      unsigned end = size - 1;
      if (end) {
        unsigned pivot = FUN_141cfab20(origin, 0, end);
        if (pivot)
          FUN_141cfac30(origin, 0, pivot - 1);
        if (pivot < size - 1)
          FUN_141cfac30(origin, pivot + 1, end);
      }
    }
  }
};
struct ScenePass {
  char state[0x140];
  ObjectArray objects;
  void FUN_141cfa5a0(SceneObject *renderer, float time, unsigned mode,
                     void *context, unsigned maximum);
};
void ScenePass::FUN_141cfa5a0(SceneObject *renderer, float time, unsigned mode,
                              void *context, unsigned maximum) {
  if (maximum < objects.size) {
    NiPoint3 origin = DAT_146721fc8->position;
    objects.sort(origin);
  } else
    maximum = objects.size;
  for (unsigned i = 0; i < maximum; ++i) {
    SceneObject *object = objects.data[i];
    if (!object || (object->flags & 1))
      continue;
    if (object->isKindOf(&DAT_145fff100) && (object->localFlags & 2))
      object->position = DAT_145c08e30 + object->position;
    if (object->position.distanceSquared(DAT_146721fc8->position) >
        100000000.0f)
      break;
    renderer->methods->select(renderer, object);
    renderer->scale = object->scale;
    renderer->methods->render(renderer, time, mode, context);
  }
}
}   // namespace f4m_141cfa5a0

// @f4 0x141cfa810
namespace f4m_141cfa810 {
extern char DAT_14609a138;

void* FUN_141b41fe0(void* object);

struct Node141cfa810
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void* GetType();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node141cfa810* next;          // 40
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint16_t value;               // 88
};

struct Info141cfa810
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t first;               // 12
    uint16_t second;              // 14
};

struct Entry141cfa810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t handleSource;        // 10
    Node141cfa810* nodes;         // 18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    Info141cfa810* info;          // 160
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint32_t weight;              // 180
};

struct Owner141cfa810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint32_t id;                  // 150
    uint32_t unk154;
    Entry141cfa810** entries;     // 158
    uint64_t unk160;
    uint32_t entryCount;          // 168
};

struct Result141cfa810
{
    uint32_t id;                  // 00
    uint32_t count;               // 04
    uint32_t total;               // 08
    uint32_t unk0C;
    void* handles[10];            // 10
    uint32_t values[10];          // 60
    uint32_t firsts[10];          // 88
    uint32_t seconds[10];         // B0
};

// Fills result with up to ten entries that carry a node of the wanted type.
void FUN_141cfa810(Owner141cfa810* owner, Result141cfa810* result)
{
    uint32_t total = 0;
    uint32_t count = owner->entryCount;
    if (count > 10)
        count = 10;
    for (uint32_t i = 0; i < count; ++i)
    {
        Entry141cfa810* entry = owner->entries[i];
        if (!entry)
            continue;
        Node141cfa810* found = 0;
        for (Node141cfa810* node = entry->nodes; node; node = node->next)
        {
            if (node->GetType() == &DAT_14609a138)
                found = node;
        }
        if (!found)
            continue;
        result->handles[i] = FUN_141b41fe0(&entry->handleSource);
        result->values[i] = found->value;
        result->firsts[i] = entry->info->first;
        result->seconds[i] = entry->info->second;
        total += entry->weight;
    }
    result->count = count;
    result->id = owner->id;
    result->total = total;
}
}   // namespace f4m_141cfa810

// @f4 0x141cfa970
namespace f4m_141cfa970 {
// src: PC_PDB_2019 0x141cfa970 (function name, parameter name)
// src: PDB 1.10.155 (class, member and method names, layouts)

class NiRTTI;

// src: PDB 1.10.155 (members, slots 0-2, both IsExactKindOf members as the root class declares them)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    static bool IsExactKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsExactKindOf(pkRTTI);
    }
    bool IsExactKindOf(const NiRTTI* pkRTTI) const { return GetRTTI() == pkRTTI; }

protected:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (the smart pointer's member and its conversion)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, GetNext); a private stand-in until include/ has it
class NiTimeController : public NiObject
{
public:
    NiTimeController* GetNext() const { return m_spNext; }

private:
    uint8_t unknown010[0x30];
    NiPointer<NiTimeController> m_spNext;
};

// src: PDB 1.10.155 (member, GetControllers); a private stand-in until include/ has it
class NiObjectNET : public NiObject
{
public:
    NiTimeController* GetControllers() const { return m_spControllers; }

private:
    uint8_t unknown010[0x8];
    NiPointer<NiTimeController> m_spControllers;
};

// src: PDB 1.10.155 (bases)
class NiAVObject : public NiObjectNET
{
};

class BSGeometry : public NiAVObject
{
};

class NiParticles : public BSGeometry
{
};

// BSPSysMultiTargetEmitterCtlr::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI DAT_14609a138;

class BSMasterParticleSystem
{
public:
    static bool IsMasterParticleSystem(NiParticles* apSystem);
};

// Whether one of the particle system's controllers is exactly a multi-target emitter controller.
bool BSMasterParticleSystem::IsMasterParticleSystem(NiParticles* apSystem)
{
    for (NiTimeController* controller = apSystem->GetControllers(); controller; controller = controller->GetNext())
    {
        if (NiObject::IsExactKindOf(&DAT_14609a138, controller))
            return true;
    }
    return false;
}
}   // namespace f4m_141cfa970

// @f4 0x141cfa9d0
namespace f4m_141cfa9d0 {
extern "C" void FUN_141cfacc0(void* self, void* out, bool flag);

struct Cls_141cfa9d0 {
    uint8_t unk00[0x140];
    uint32_t unk140;
    uint8_t unk144[0xC];
    uint32_t unk150;
    uint8_t unk154[0x24];
    uint16_t unk178;
    uint16_t unk17a;
};

extern "C" void FUN_141cfa9d0(Cls_141cfa9d0* self)
{
    uint8_t local[8];
    FUN_141cfacc0(reinterpret_cast<uint8_t*>(self) + 0x140, local, true);
    uint32_t a = self->unk150;
    uint16_t b = self->unk17a;
    uint16_t m = (static_cast<uint16_t>(a) < b) ? static_cast<uint16_t>(a) : b;
    self->unk178 = m;
}
}   // namespace f4m_141cfa9d0

// @f4 0x141cfaa20
namespace f4m_141cfaa20 {
class Interface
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
    virtual uint16_t unknown148();
};

class Element
{
public:
    uint8_t unknown000[0x160];
    Interface* unknown160;
};

class Object
{
public:
    bool FUN_141cfaa20();

    uint8_t unknown000[0x158];
    Element** data;
    uint8_t unknown160[0x8];
    uint32_t count;
};

bool Object::FUN_141cfaa20()
{
    Element** begin = count == 0 ? 0 : data;
    Element** end = count == 0 ? 0 : data + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item != 0)
        {
            if (item->unknown160->unknown148())
                return true;
        }
    }
    return false;
}
}   // namespace f4m_141cfaa20

// @f4 0x141cfab10
namespace f4m_141cfab10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cf9fe0();

void FUN_141cfab10(void)
{
    FUN_141cf9fe0();
    return;
}
}   // namespace f4m_141cfab10

// @f4 0x141cfab20
namespace f4m_141cfab20 {
class NiAVObject;

namespace {
struct SortFunctor { int FUN_141cfb120(const NiAVObject* apFirst, const NiAVObject* apSecond) const; };
}



template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template<class T>
class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    void Swap(NiPointer& rhs) {
        T* other = m_pObject;
        m_pObject = rhs.m_pObject;
        rhs.m_pObject = other;
    }
};
typedef NiPointer<NiAVObject> ItemPtr;
typedef SortFunctor ItemOrder;

template <>
// src: PC_PDB_2019 0x141cfab20
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        const NiAVObject* pivotObject = pivot;
        ItemPtr* buffer = arArray.QBuffer();
        while (left < last && arFunctor.FUN_141cfb120(buffer[last].m_pObject, pivotObject) > 0)
            --last;
        while (left < last && arFunctor.FUN_141cfb120(buffer[left].m_pObject, pivotObject) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            lower->Swap(*upper);
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    first.Swap(end);
    return last;
}
}   // namespace f4m_141cfab20

// @f4 0x141cfac30
namespace f4m_141cfac30 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_141cfab20(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_141cfac30(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_141cfab20(range, items, low, high);
        if (split != 0) {
            FUN_141cfac30(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141cfac30

// @f4 0x141cfacc0
namespace f4m_141cfacc0 {
// FUN_141cfacc0: removes NiAVObject pointers that nothing else holds or that are hidden, from a BSTArray of them.

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    // bit 0 of the flags: the object is hidden (APP_CULLED)
    bool GetAppCulled() const { return (m_uiFlags & 1) != 0; }

    char acPad10[0xf8];
    unsigned __int64 m_uiFlags;     // 108
};

// src: PC_PDB_2019
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* position = nullptr) : position(position) {}
    BSTArrayIterator(const BSTArrayIterator& other) : position(other.position) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& other)
    {
        if (this != &other)
            position = other.position;
        return *this;
    }

    bool operator!=(T* other) const { return position != other; }
    bool CanCompare() const { return true; }
    T& operator*() const { return *position; }
    BSTArrayIterator& operator++()
    {
        ++position;
        return *this;
    }

    ptrdiff_t operator-(const BSTArrayIterator& other) const { return position - other.position; }
    T* get() const { return position; } // src: reasoned from iterator address

protected:
    void Reset() { position = nullptr; }

private:
    T* position;
};

// src: PC_PDB_2019
template <class T>
class BSTArrayConstIterator : public BSTArrayIterator<T> {
public:
    explicit BSTArrayConstIterator(const BSTArrayIterator<T>& other)
    {
        BSTArrayIterator<T>::operator=(other);
    }
    ~BSTArrayConstIterator() { this->Reset(); }
};

// src: PC_PDB_2019 0x140c6f630
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    __forceinline Iterator begin() { return GetIterator(0); }
    __forceinline T* EndPosition() throw()
    {
        if (!size)
            return nullptr;
        return Items() + size;
    }
    void Remove(uint32_t index, uint32_t count); // src: PC_PDB_2019 0x140c73040

    T* Items() { return static_cast<T*>(this->data); } // src: reasoned from allocator storage
    __forceinline Iterator GetIterator(uint32_t index)
    {
        if (!size)
            return Iterator();
        return Iterator(Items() + index);
    }

    __forceinline Iterator RemoveFast(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        uint32_t tailCount = size - index - 1;
        uint32_t moveCount = tailCount < 1u ? tailCount : 1u;
        Items()[index].~T();
        MoveItems(Items(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        return GetIterator(index);
    }

    __forceinline Iterator RemoveAt(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        Remove(index, 1);
        return GetIterator(index);
    }
};

typedef BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> NiAVObjectArray;

// Drops entries only the array still holds, and hidden ones.
struct UnusedObjectPredicate {
    bool operator()(const NiPointer<NiAVObject>& aspObject) const
    {
        return aspObject->GetRefCount() == 1 || aspObject->GetAppCulled();
    }
};

// src: PC_PDB_2019 0x141cfacc0 (BSTArray<NiPointer<NiAVObject>>::ConditionalRemove<lambda>)
void FUN_141cfacc0(NiAVObjectArray* apArray, const UnusedObjectPredicate& aFunctor, bool abRemoveFast)
{
    NiAVObjectArray::Iterator curr = apArray->begin();
    while (curr.CanCompare() && BSTArrayConstIterator<NiPointer<NiAVObject> >(curr) != apArray->EndPosition()) {
        if (!aFunctor(*curr))
            ++curr;
        else if (abRemoveFast)
            curr = apArray->RemoveFast(curr);
        else
            curr = apArray->RemoveAt(curr);
    }
}
}   // namespace f4m_141cfacc0

// @f4 0x141cfae20
namespace f4m_141cfae20 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_141cfab20(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_141cfac30(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_141cfae20(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_141cfab20(list, key, 0, last);
            if (found != 0) {
                FUN_141cfac30(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_141cfac30(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141cfae20

// @f4 0x141cfaea0
namespace f4m_141cfaea0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_141cfb0a0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_141cfaea0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_141cfb0a0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_141cfaea0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141cfaea0

// @f4 0x141cfaf80
namespace f4m_141cfaf80 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141cfaf80: construct the array allocator and base, then return it.
void* FUN_141cfaf80(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cfaf80
