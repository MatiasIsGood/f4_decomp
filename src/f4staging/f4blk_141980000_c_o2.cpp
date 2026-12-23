// src/f4staging/f4blk_141980000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14198c2d0
namespace f4m_14198c2d0 {
class hkbFootIkDriver {
public:
  float getWorldFromModelFeedback() const;
};

class hkbCharacterController : public hkReferencedObject {
public:
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void getPosition(hkVector4f &positionOut) const;
  virtual void v8();
  virtual void getLinearVelocity(hkVector4f &linearVelocityOut) const;
  virtual bool checkSupport(const hkVector4f &down, float timestep, hkVector4f &supportingNormalOut);
};

class hkbPhysicsInterface;
struct hkbCharacterControllerControlData;

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  char *accessData(int id) const {
    return reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
  }
};

struct hkbCharacterX {
  char pad[0x58];
  hkbFootIkDriver *m_footIkDriver;
};
class hkbContext {
public:
  hkbCharacterX *m_character;
  hkbPhysicsInterface *getPhysicsInterface() const;
  const hkVector4f &getWorldUpWS() const;
  void unmarkPhysicsForWrite() const;
};

extern void FUN_141720910(const hkbContext *self);

struct hkbCharacterControllerDriverUtils {
  static void updateWorldFromModelPosition(const hkVector4f &worldUp,
                                           const hkVector4f &actualCharacterControllerPosition,
                                           const hkVector4f &expectedCharacterControllerPosition,
                                           const hkbCharacterControllerControlData &controlData,
                                           float verticalDisplacement,
                                           hkVector4f &horizontalDisplacementInOut,
                                           hkVector4f &worldFromModelPositionInOut);
};

class hkbCharacterControllerDriver {
public:
  char pad0[0x10];
  hkRefPtr<hkbCharacterController> m_controller;
  hkVector4f m_expectedPosition;
  hkVector4f m_horizontalDisplacement;
  float m_verticalDisplacement;
  hkBool m_isSupported;
  hkVector4f m_supportingNormal;
  hkVector4f m_storedPosition;
  hkVector4f m_storedLinearVelocity;
  hkBool m_isEnabled;

  void postPhysics(float timestep, const hkbContext &context, hkbGeneratorOutput &inOut);
};

// src: PC_PDB_2019 0x14198c2d0
void hkbCharacterControllerDriver::postPhysics(float timestep, const hkbContext &context,
                                               hkbGeneratorOutput &inOut) {
  if (!context.getPhysicsInterface() || !m_controller ||
      !inOut.hasTrack(12)) {
    return;
  }
  const hkbCharacterControllerControlData &controlData =
      *reinterpret_cast<const hkbCharacterControllerControlData *>(inOut.accessData(12));
  FUN_141720910(&context);
  const hkVector4f &worldUp = context.getWorldUpWS();
  const hkbFootIkDriver *footIk = context.m_character->m_footIkDriver;
  float feedback = footIk ? footIk->getWorldFromModelFeedback() : 0.0f;
  m_verticalDisplacement += feedback;
  hkVector4f actualPosition;
  m_controller->getPosition(actualPosition);
  hkVector4f &worldFromModel = *reinterpret_cast<hkVector4f *>(inOut.accessData(0));
  hkbCharacterControllerDriverUtils::updateWorldFromModelPosition(
      worldUp, actualPosition, m_expectedPosition, controlData, m_verticalDisplacement,
      m_horizontalDisplacement, worldFromModel);
  hkVector4f down;
  down.setNeg<4>(worldUp);
  m_supportingNormal.setZero();
  m_isSupported = m_controller->checkSupport(down, timestep, m_supportingNormal);
  m_controller->getPosition(m_storedPosition);
  m_controller->getLinearVelocity(m_storedLinearVelocity);
  context.unmarkPhysicsForWrite();
}
}   // namespace f4m_14198c2d0

// @f4 0x14198c450
namespace f4m_14198c450 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbCharacterController
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool unknown030();
};

struct hkbCharacterControllerDriver
{
    uint8_t unknown000[0x10];
    hkbCharacterController* controller;
};

bool FUN_14198c450(const hkbCharacterControllerDriver* object)
{
    hkbCharacterController* controller = object->controller;
    if (controller != NULL && controller->unknown030())
        return true;
    return false;
}
}   // namespace f4m_14198c450

// @f4 0x14198c4a0
namespace f4m_14198c4a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    uint8_t unknown000[0x30];
};

struct hkbCharacterControllerDriver
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x58];
    hkVector4f unknown070;
};

extern hkVector4f DAT_143828470;

hkVector4f const& FUN_14198c4a0(hkbCharacterControllerDriver const* object)
{
    if (object->unknown010 != nullptr)
        return object->unknown070;
    return DAT_143828470;
}
}   // namespace f4m_14198c4a0

// @f4 0x14198c4c0
namespace f4m_14198c4c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x44];
    unsigned char m44; // +0x44
};


bool FUN_14198c4c0(Object* apArg1)
{
    return (apArg1->m44 != 0);
}
}   // namespace f4m_14198c4c0

// @f4 0x14198c4d0
namespace f4m_14198c4d0 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* FUN_14198c4d0(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_14198c4d0

// @f4 0x14198c4e0
namespace f4m_14198c4e0 {
struct Object
{
    uint8_t pad0[0x10];
    void* m_controller;
    uint8_t pad18[0x8];
    __m128 m_expectedPosition;
    __m128 m_horizontalDisplacement;
    float m_verticalDisplacement;
    unsigned char m_isSupported;
    int8_t pad45[0xb];
    __m128 m_supportingNormal;
    __m128 m_storedPosition;
    __m128 m_storedLinearVelocity;
    unsigned char m_isEnabled;
    void FUN_14198c4e0();
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
    virtual void vf3() throw();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* __restrict o;
    o = (HkReferencedObject*)p;
    if ((0xffff & (o->m8 >> 16)) != 0)
    {
        long* word;
        long oldVal, newVal;
        word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 4294901760) | (0xffff & (oldVal - 1));
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if (0 == (0xffff & newVal))
        {
            o->vf3();
        }
    }
}

void Object::FUN_14198c4e0()
{
    if (this->m_controller != 0)
    {
        HkRemoveReference((this->m_controller));
    }
    this->m_controller = 0;
    this->m_verticalDisplacement = 0;
    (&this->m_expectedPosition)[0] = _mm_setzero_ps();
    this->m_horizontalDisplacement = _mm_setzero_ps();
    this->m_isSupported = 1;
}
}   // namespace f4m_14198c4e0

// @f4 0x14198c580
namespace f4m_14198c580 {
struct hkbCharacterControllerSetup { char pad[0x20]; void *m_marker; };
struct hkbCharacterControllerInstanceSetup {
    const class hkbContext *m_context;
    const hkQsTransformf *m_initialTransform;
    const hkVector4f *m_worldUp;
};
class hkbCharacterController : public hkReferencedObject {};
class hkbPhysicsInterface {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual hkbCharacterController *createCharacterController(const hkbCharacterControllerSetup &setup, const hkbCharacterControllerInstanceSetup &instanceSetup) const;
};
struct hkbCharacterDataX { char pad[0x10]; hkbCharacterControllerSetup m_controllerSetup; };
struct hkbCharacterSetupX { char pad[0x40]; hkbCharacterDataX *m_data; };
class hkbCharacter { public: char pad[0x78]; hkbCharacterSetupX *m_setup; };
class hkbContext {
public:
    hkbCharacter *m_character;
    const hkVector4f &getWorldUpWS() const;
};

class hkbCharacterControllerDriver {
public:
    char pad0[0x10];
    hkRefPtr<hkbCharacterController> m_controller;
    char pad1[0x40 - 0x18];
    float m_verticalDisplacement;
    hkBool m_isSupported;
    char pad2[0x50 - 0x45];
    hkVector4f m_supportingNormal;
    void createController(hkbPhysicsInterface *physicsInterface, const hkbContext &context, const hkQsTransformf &initialTransform);
};

// src: PC_PDB_2019 0x14198c580
void hkbCharacterControllerDriver::createController(hkbPhysicsInterface *physicsInterface, const hkbContext &context, const hkQsTransformf &initialTransform)
{
    m_isSupported = true;
    m_supportingNormal.setZero();
    hkbCharacter *character = context.m_character;
    if (character->m_setup && character->m_setup->m_data && character->m_setup->m_data->m_controllerSetup.m_marker && physicsInterface) {
        const hkVector4f &worldUp = context.getWorldUpWS();
        hkbCharacterControllerInstanceSetup instanceSetup;
        instanceSetup.m_initialTransform = &initialTransform;
        instanceSetup.m_context = &context;
        instanceSetup.m_worldUp = &worldUp;
        const hkbCharacterControllerSetup &controllerSetup = character->m_setup->m_data->m_controllerSetup;
        m_controller.setAndDontIncrementRefCount(physicsInterface->createCharacterController(controllerSetup, instanceSetup));
    }
}
}   // namespace f4m_14198c580

// @f4 0x14198c6a0
namespace f4m_14198c6a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_14198c6a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14198c6a0();
};

hkRefPtr_14198c6a0::~hkRefPtr_14198c6a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_14198c6a0

// @f4 0x14198c700
namespace f4m_14198c700 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_14198c700(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14198c700

// @f4 0x14198c750
namespace f4m_14198c750 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_14198c750 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14198c750
template <>
void hkRefPtr<Obj_14198c750>::operator=(Obj_14198c750* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14198c750

// @f4 0x14198c800
namespace f4m_14198c800 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14198bfe0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14198c800(hkObj* self, uint32_t flags) {
    FUN_14198bfe0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14198c800

// @f4 0x14198c880
namespace f4m_14198c880 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_14198c880 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14198c880
template <>
void hkRefPtr<Obj_14198c880>::setAndDontIncrementRefCount(Obj_14198c880* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14198c880

// @f4 0x14198c900
namespace f4m_14198c900 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    void* mc0; // +0xc0
};

void FUN_1419f7ce0(void*);

void FUN_14198c900(Object* apArg1)
{
    if (apArg1->mc0 != 0)
    {
        FUN_1419f7ce0(apArg1->mc0);
    }
    apArg1->mc0 = 0;
}
}   // namespace f4m_14198c900

// @f4 0x14198cba0
namespace f4m_14198cba0 {
struct Object_14198cce0;
struct Object_14198cd00;
struct Outer_14198cca0;

struct Context_14198cba0
{
    uint8_t data[0x58];                    
};

struct Source_14198cba0
{
    uint8_t unk00[0xf0];                   
    uint64_t field_f0;                     
    uint64_t field_f8;                     
};

struct Interface_14198cba0
{
    virtual void unk00();                  
    virtual void unk08();                  
    virtual void unk10();                  
    virtual void unk18();                  
    virtual void unk20();                  
    virtual void unk28();                  
    virtual void unk30();                  
    virtual void unk38(void* context);     
    virtual void unk40();                  
    virtual void unk48();                  
    virtual void unk50(void* context);     
    uint8_t pad08[0x1a2];                  
    uint8_t flag1aa;                       
};

struct Task_14198cba0
{
    uint8_t unk00[0x80];                   
    Interface_14198cba0* listener;         
    uint8_t unk88[0x18];                   
    Source_14198cba0* source;              
    uint8_t unka8[0x18];                   
    uint64_t handle;                       
};

void FUN_141720530(Context_14198cba0* context, Task_14198cba0* task, uint64_t arg3, uint64_t arg4);
void FUN_1417205b0(Context_14198cba0* context);
bool FUN_14198cd00(Object_14198cd00*);
void FUN_14198cce0(Object_14198cce0*);
void FUN_14198c900(Task_14198cba0* task);
uint64_t FUN_1419f7c70();
void FUN_14198ce50(Task_14198cba0* task);
bool FUN_14198cca0(Outer_14198cca0*);

void FUN_14198cba0(Task_14198cba0* task)
{
    if (task->handle == 0)
        return;

    Context_14198cba0 context;

    uint64_t arg3 = 0;
    uint64_t arg4 = 0;
    Source_14198cba0* source = task->source;
    if (source != 0) {
        arg4 = source->field_f0;
        arg3 = source->field_f8;
    }
    FUN_141720530(&context, task, arg3, arg4);

    bool flag;
    Interface_14198cba0* listener = task->listener;
    if (listener != 0 && listener->flag1aa != 0) {
        flag = true;
        listener->unk50(&context);
    } else {
        flag = false;
    }

    bool changed = FUN_14198cd00(reinterpret_cast<Object_14198cd00*>(task));
    FUN_14198cce0(reinterpret_cast<Object_14198cce0*>(task));
    FUN_14198c900(task);
    task->handle = FUN_1419f7c70();
    FUN_14198ce50(task);

    if (changed)
        FUN_14198cca0(reinterpret_cast<Outer_14198cca0*>(task));

    if (flag)
        task->listener->unk38(&context);

    FUN_1417205b0(&context);
}
}   // namespace f4m_14198cba0

// @f4 0x14198cca0
namespace f4m_14198cca0 {
struct Inner_14198cca0
{
    uint8_t unk00[0x11c];
    uint32_t value;
};

struct Outer_14198cca0
{
    uint8_t unk00[0xa0];
    Inner_14198cca0* inner;
    uint8_t unkA8[0x18];
    void* target;
};

bool FUN_141a02b60(void* target, uint32_t value);

bool FUN_14198cca0(Outer_14198cca0* obj)
{
    void* target = obj->target;
    if (target)
    {
        Inner_14198cca0* inner = obj->inner;
        uint32_t value = inner ? inner->value : 0xffffffff;
        return FUN_141a02b60(target, value);
    }
    return false;
}
}   // namespace f4m_14198cca0

// @f4 0x14198cce0
namespace f4m_14198cce0 {
struct Object_14198cce0 {
    char pad00[0xc0];
    void* pTarget;
};

void FUN_141a02b70(Object_14198cce0* object);

void FUN_14198cce0(Object_14198cce0* object)
{
    Object_14198cce0* target = (Object_14198cce0*)object->pTarget;
    if (target != 0)
        FUN_141a02b70(target);
}
}   // namespace f4m_14198cce0

// @f4 0x14198cd00
namespace f4m_14198cd00 {
struct Object_14198cd00 {
    char pad00[0xc0];
    void* pTarget;
};

bool FUN_141a02b80(void* target);

bool FUN_14198cd00(Object_14198cd00* object)
{
    void* target = object->pTarget;
    if (target != 0)
        return FUN_141a02b80(target);
    return false;
}
}   // namespace f4m_14198cd00

// @f4 0x14198cd20
namespace f4m_14198cd20 {
extern uint8_t DAT_142c4bb83[];
extern void FUN_1414b0100(uint64_t);
extern void FUN_1414b0120(uint64_t, uint64_t);
extern void FUN_1414b0180(uint64_t, uint64_t);
extern void FUN_1414b01c0(uint64_t);
extern uint64_t FUN_141a02b90(uint64_t, uint64_t, uint64_t);

uint64_t FUN_14198cd20(int64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  int value1;
  uint8_t buffer18 [16];

  if (*(int64_t *)(argument1 + 0xc0) != 0) {
    FUN_1414b0100((uint64_t)(buffer18));
    value1 = (int)FUN_141a02b90((uint64_t)(*(uint64_t *)(argument1 + 0xc0)), (uint64_t)(*argument3 & 0xfffffffffffffffe), (uint64_t)(buffer18));
    if (value1 != 0) {
      FUN_1414b0180((uint64_t)(argument2), (uint64_t)(buffer18));
      FUN_1414b01c0((uint64_t)(buffer18));
      return argument2;
    }
    FUN_1414b01c0((uint64_t)(buffer18));
  }
  FUN_1414b0120((uint64_t)(argument2), (uint64_t)(DAT_142c4bb83));
  return argument2;
}
}   // namespace f4m_14198cd20

// @f4 0x14198cdd0
namespace f4m_14198cdd0 {
struct LookupContext_14198cdd0 {
    uint8_t unk00[0xc0];      
    void* container;          
};

struct LookupResult_14198cdd0 {
    uint8_t unk00[8];         
    uint32_t value08;         
};

void FUN_1414b0100(LookupResult_14198cdd0* result);
void FUN_1414b01c0(LookupResult_14198cdd0* result);
int FUN_141a02b90(void* container, uint64_t key, LookupResult_14198cdd0* result);

int FUN_14198cdd0(LookupContext_14198cdd0* context, uint64_t* keyPtr)
{
    if (context->container == 0)
        return -1;

    LookupResult_14198cdd0 result;
    FUN_1414b0100(&result);

    uint64_t key = *keyPtr & 0xfffffffffffffffe;
    if (FUN_141a02b90(context->container, key, &result))
    {
        uint32_t value = result.value08;
        FUN_1414b01c0(&result);
        return (int)value;
    }

    FUN_1414b01c0(&result);
    return -1;
}
}   // namespace f4m_14198cdd0
