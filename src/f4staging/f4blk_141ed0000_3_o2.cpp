// src/f4staging/f4blk_141ed0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ed3430
namespace f4m_141ed3430 {
// src: PC_PDB_2019 0x141ed3430

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    hkReferencedObject(hkFinishLoadedObjectFlag)
    {
        m_memSizeAndFlags = 0xffff;
        m_referenceCount = 1;
    }
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
    hkRefPtr(hkFinishLoadedObjectFlag) {}
};

class hkLocalFrame;
class hkpRigidBody;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    hkRefPtr<hkLocalFrame> m_frame;
    hkpRigidBody* m_rigidBody;
    hkbCharacter* m_character;
    int m_animationBoneIndex;

    hkbHandle(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
        , m_frame(flag)
    {
    }
};

class hkbBindable : public hkReferencedObject
{
public:
    unsigned char m_bindablePad[0x30];

    hkbBindable(hkFinishLoadedObjectFlag flag);
};

class hkbNode : public hkbBindable
{
public:
    unsigned char m_nodePad[0x03];
    unsigned char m_type;
    unsigned char m_nodeTail[0x04];

    hkbNode(hkFinishLoadedObjectFlag flag);
};

class hkbModifier : public hkbNode
{
public:
    unsigned char m_modifierPad[0x10];

    hkbModifier(hkFinishLoadedObjectFlag flag)
        : hkbNode(flag)
    {}
};

class hkbEvaluateHandleModifier : public hkbModifier
{
public:
    hkRefPtr<hkbHandle> m_handle;
    unsigned char m_midPad[0x30];
    hkbHandle m_oldHandle;
    unsigned char m_tail[0x30];

    hkbEvaluateHandleModifier(hkFinishLoadedObjectFlag flag);
};

hkbEvaluateHandleModifier::hkbEvaluateHandleModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_handle(flag)
    , m_oldHandle(flag)
{
    m_oldHandle.m_rigidBody = nullptr;
    if (flag.m_finishing)
    {
        m_type = 0x5d;
    }
}
}   // namespace f4m_141ed3430

// @f4 0x141ed34d0
namespace f4m_141ed34d0 {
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

struct hkRefPtr_141ed34d0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ed34d0();
};

hkRefPtr_141ed34d0::~hkRefPtr_141ed34d0() {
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
}   // namespace f4m_141ed34d0

// @f4 0x141ed3530
namespace f4m_141ed3530 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ed3530(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed3530

// @f4 0x141ed3560
namespace f4m_141ed3560 {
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

void FUN_141ed3560(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ed3560

// @f4 0x141ed35b0
namespace f4m_141ed35b0 {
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

class Obj_141ed35b0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ed35b0
template <>
void hkRefPtr<Obj_141ed35b0>::operator=(Obj_141ed35b0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141ed35b0

// @f4 0x141ed3670
namespace f4m_141ed3670 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ed2c10(void* self);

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

hkObj* target_141ed3670(hkObj* self, uint32_t flags) {
    FUN_141ed2c10(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ed3670

// @f4 0x141ed36e0
namespace f4m_141ed36e0 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    __int64 m30;
    uint8_t pad38[0x28];
    __int64 m60;
    uint8_t m68;
    uint8_t pad69;
};

extern unsigned char DAT_142e9e858[];
void FUN_141ef0f80(void*, int);

void* FUN_141ed36e0(Object* apArg1)
{
    FUN_141ef0f80(apArg1, 0x4b);
    apArg1->m60 = -1;
    apArg1->m0 = DAT_142e9e858;
    (&apArg1->m68)[0] = 0x0;
    apArg1->pad69 = 0x0;
    apArg1->m30 |= 1;
    return apArg1;
}
}   // namespace f4m_141ed36e0

// @f4 0x141ed3720
namespace f4m_141ed3720 {
extern uint8_t DAT_142e9e858[];
extern void FUN_141ef0fc0(void);

uint64_t * FUN_141ed3720(uint64_t *argument1,int64_t argument2)
{
  FUN_141ef0fc0();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e9e858);
  *(uint32_t *)(argument1 + 0xc) = *(uint32_t *)(argument2 + 0x60);
  *(uint32_t *)((int64_t)argument1 + 100) = *(uint32_t *)(argument2 + 100);
  *(uint8_t *)(argument1 + 0xd) = *(uint8_t *)(argument2 + 0x68);
  *(uint8_t *)((int64_t)argument1 + 0x69) = 0;
  argument1[6] = argument1[6] | 1;
  return argument1;
}
}   // namespace f4m_141ed3720

// @f4 0x141ed3770
namespace f4m_141ed3770 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
    unsigned char m69; // +0x69
};


int FUN_141ed3770(Object* apArg1)
{
    apArg1->m69 = apArg1->m68;
    return apArg1->m68;
}
}   // namespace f4m_141ed3770

// @f4 0x141ed3780
namespace f4m_141ed3780 {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int capacity, int elemSize);
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() throw() : m_node(0), m_nodeInfo(0), m_word(0), m_flag(0), m_pad(0) {}
    hkbNode* m_node;
    void* m_nodeInfo;
    uint16_t m_word;
    uint8_t m_flag;
    uint8_t m_pad;
};

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);
};

class hkbEventDrivenModifier : public hkbNode
{
public:
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

    char pad08[0x50 - 0x08];
    bool m_enable;                  // 0x50
    char pad51[0x58 - 0x51];
    hkbNode* m_modifier;            // 0x58
    char pad60[0x69 - 0x60];
    bool m_isActive;                // 0x69
};

// src: PC_PDB_2019 0x141ed3780
void hkbEventDrivenModifier::getChildren(int flags, ChildrenInfo& childrenInfo)
{
    if (!(flags & 4))
    {
        if ((flags & 1) && (!m_isActive || !m_enable))
            return;
        if (m_modifier)
        {
            hkArray<hkbNodeChildInfo>& infos = childrenInfo.m_childInfos;
            if (infos.getCapacity() < 1)
            {
                int cap2 = infos.getCapacity() * 2;
                hkArrayUtil::_reserve(DAT_14382a4d0, &infos, cap2 > 1 ? cap2 : 1, sizeof(hkbNodeChildInfo));
            }
            int oldSize = infos.m_size;
            int numNew = 1 - oldSize;
            hkbNodeChildInfo* p = infos.m_data + oldSize;
            for (int i = 0; i < numNew; ++i)
                new (p + i) hkbNodeChildInfo();
            infos.m_size = 1;
            childrenInfo.m_childInfos.m_data[0].m_node = m_modifier;
        }
    }
}
}   // namespace f4m_141ed3780

// @f4 0x141ed3870
namespace f4m_141ed3870 {
extern uint8_t DAT_142dc26c1;
extern void FUN_14173e6f0(uint64_t, uint64_t, uint64_t, uint8_t);

void FUN_141ed3870(int64_t argument1,int64_t *argument2,int *argument3)
{
  int64_t value1;

  if ((*(char *)(argument1 + 0x69) == '\0') || (*(int64_t *)(argument1 + 0x58) == 0)) {
    if (*(int *)(argument1 + 0x60) == -1) {
      return;
    }
    if (*(int *)(argument1 + 0x60) != *argument3) {
      return;
    }
    *(uint8_t *)(argument1 + 0x69) = 1;
  }
  else {
    if (*(int *)(argument1 + 100) == -1) {
      return;
    }
    if (*(int *)(argument1 + 100) != *argument3) {
      return;
    }
    *(uint8_t *)(argument1 + 0x69) = 0;
  }
  value1 = argument2[1];
  if (value1 == 0) {
    value1 = *(int64_t *)(*argument2 + 0x80);
  }
  FUN_14173e6f0((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument1), (uint8_t)(1));
  *(uint8_t *)(argument2 + 8) = *(uint8_t *)(argument2 + 8) | DAT_142dc26c1;
  return;
}
}   // namespace f4m_141ed3870

// @f4 0x141ed38f0
namespace f4m_141ed38f0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ed3720(uint64_t, uint64_t);

void FUN_141ed38f0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  FUN_141ed3720((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed38f0

// @f4 0x141ed3940
namespace f4m_141ed3940 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
};

extern unsigned char DAT_14382a4d0[];
void FUN_1416dca50(void*, void*, __int64, int);

void FUN_141ed3940(Object* apArg1, void* apArg2)
{
    if (apArg1->m60 >= 0)
    {
        FUN_1416dca50(apArg2, DAT_14382a4d0, (__int64)apArg1->m60, 1);
    }
    if (apArg1->m64 >= 0)
    {
        FUN_1416dca50(apArg2, DAT_14382a4d0, (__int64)apArg1->m64, 1);
    }
}
}   // namespace f4m_141ed3940

// @f4 0x141ed39b0
namespace f4m_141ed39b0 {
// src: PC_PDB_2019 0x141ed39b0

class hkbContext;
class hkbModifier;
class hkbGeneratorOutput;

struct hkbModifierUtils
{
    static void modify(const hkbContext& context, hkbModifier& modifier, hkbGeneratorOutput& output,
                       float timeOffset);
};

class hkbEventDrivenModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

    unsigned char m_reserved00[0x50];
    hkbModifier*  m_pModifier;                        // +0x58
    unsigned char m_reserved60[0x69 - 0x60];
    bool          m_bEnabled;                         // +0x69
};

void hkbEventDrivenModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    if (m_bEnabled)
        hkbModifierUtils::modify(context, *m_pModifier, output, 0.0f);
}
}   // namespace f4m_141ed39b0

// @f4 0x141ed39d0
namespace f4m_141ed39d0 {
extern void FUN_1418e0990(uint64_t, uint64_t);

void FUN_141ed39d0(int64_t argument1,uint64_t argument2)
{
  if (*(char *)(argument1 + 0x69) == '\0') {
    return;
  }
  FUN_1418e0990((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x58)));
  return;
}
}   // namespace f4m_141ed39d0

// @f4 0x141ed3ab0
namespace f4m_141ed3ab0 {
// addr: 0x141ed3ab0
// src: RTTI (hkbEventDrivenModifier constructor)

struct hkFinishLoadedObjectFlag_141ed3ab0
{
    int flag;
};

extern "C" {
    void FUN_1418bb890(void* self, hkFinishLoadedObjectFlag_141ed3ab0 flag);
    extern const void* const DAT_142e9e858[];
}

struct EventDrivenModifier_141ed3ab0
{
    const void* vtable;
    char unk08[0x28];
    uint64_t unk30;
    char unk38[0x0b];
    uint8_t flags43;
};

EventDrivenModifier_141ed3ab0* FUN_141ed3ab0(EventDrivenModifier_141ed3ab0* self, hkFinishLoadedObjectFlag_141ed3ab0 flag)
{
    FUN_1418bb890(self, flag);
    self->vtable = DAT_142e9e858;
    if (flag.flag != 0)
        self->flags43 = 0x4b;
    self->unk30 |= 1;
    return self;
}
}   // namespace f4m_141ed3ab0

// @f4 0x141ed3b00
namespace f4m_141ed3b00 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ed3b00(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed3b00

// @f4 0x141ed3b30
namespace f4m_141ed3b30 {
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

void FUN_141ed3b30(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ed3b30

// @f4 0x141ed3b80
namespace f4m_141ed3b80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ef1050(void* self);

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

hkObj* target_141ed3b80(hkObj* self, uint32_t flags) {
    FUN_141ef1050(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ed3b80

// @f4 0x141ed3c80
namespace f4m_141ed3c80 {
extern "C" {
    extern unsigned long DAT_145b02960;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

struct Allocator {
    virtual void dummy() {}
    virtual void* allocate(unsigned long size) = 0;
};

struct ThreadMemory {
    unsigned char pad[0x58];
    Allocator* m_allocator;
};

class hkReferencedObject {
public:
    int m_refCount;
    virtual ~hkReferencedObject() {}
    hkReferencedObject() : m_refCount(0xffff0001) {}
    hkReferencedObject(const hkReferencedObject&) : m_refCount(0xffff0001) {}
};

class hkpConstraintMotor : public hkReferencedObject {
public:
    signed char m_type;
    virtual ~hkpConstraintMotor() {}
    hkpConstraintMotor() {}
    hkpConstraintMotor(const hkpConstraintMotor& o) : hkReferencedObject(o), m_type(o.m_type) {}
};

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    int m_minForce;
    int m_maxForce;
    virtual ~hkpLimitedForceConstraintMotor() {}
    hkpLimitedForceConstraintMotor() {}
    hkpLimitedForceConstraintMotor(const hkpLimitedForceConstraintMotor& o)
        : hkpConstraintMotor(o), m_minForce(o.m_minForce), m_maxForce(o.m_maxForce) {}
};

class hkpSpringDamperConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    int m_springConstant;
    int m_springDamping;
    virtual ~hkpSpringDamperConstraintMotor() {}
    hkpSpringDamperConstraintMotor() {}
    hkpSpringDamperConstraintMotor(const hkpSpringDamperConstraintMotor& o)
        : hkpLimitedForceConstraintMotor(o), m_springConstant(o.m_springConstant), m_springDamping(o.m_springDamping) {}

    static void* __cdecl operator new(size_t size)
    {
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(DAT_145b02960);
        return tm->m_allocator->allocate((unsigned long)size);
    }
};

hkpConstraintMotor* FUN_141ed3c80(const hkpSpringDamperConstraintMotor* self)
{
    return new hkpSpringDamperConstraintMotor(*self);
}
}   // namespace f4m_141ed3c80

// @f4 0x141ed3d50
namespace f4m_141ed3d50 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ed3d50(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed3d50

// @f4 0x141ed3f10
namespace f4m_141ed3f10 {
extern uint8_t DAT_142e9ea78[];
extern void FUN_1418bb520(uint64_t, uint64_t);

uint64_t * FUN_141ed3f10(uint64_t *argument1)
{
  FUN_1418bb520((uint64_t)(argument1), (uint64_t)(0x4a));
  *(uint8_t *)(argument1 + 10) = 1;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e9ea78);
  argument1[0xb] = 0;
  argument1[0xc] = 0;
  argument1[0xd] = 0;
  *(uint32_t *)(argument1 + 0xe) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x74) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141ed3f10

// @f4 0x141ed3f60
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ed3f60 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Whether Havok copies a type as plain memory.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        copyFromArray(a, typename hkIsPodType<T>::type());
        return *this;
    }
    // Plain elements: a new buffer when the old one is too small, then a plain copy.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsPod)
    {
        if (getCapacity() < a.m_size) {
            if (m_capacityAndFlags >= 0)
                Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
            int n = a.m_size * (int)sizeof(T);
            m_data = static_cast<T*>(Allocator::get().bufAlloc(n));
            m_capacityAndFlags = n / (int)sizeof(T);
        }
        m_size = a.m_size;
        copy(m_data, a.m_data, m_size);
    }
    // Elements with their own copy code: assign the overlap, construct the rest.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsClass)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// The ranges of an event-driven modifier.  src: PC_PDB_2019 (class name)
class hkbEventRangeDataArray : public hkReferencedObject {
};

// Sends events when a value enters ranges.  src: PC_PDB_2019 (class name)
class hkbEventsFromRangeModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 0x141ed3f60
    hkbEventsFromRangeModifier(const hkbEventsFromRangeModifier& eventsFromRangeModifier);

    float m_inputValue;                                               // +58
    float m_lowerBound;                                               // +5C
    hkRefPtr<hkbEventRangeDataArray> m_eventRanges;                   // +60
    hkArray<hkBool, hkContainerHeapAllocator> m_wasActiveInPreviousFrame;  // +68
};

// src: PC_PDB_2019 0x141ed3f60
hkbEventsFromRangeModifier::hkbEventsFromRangeModifier(const hkbEventsFromRangeModifier& eventsFromRangeModifier) :
    hkbModifier(eventsFromRangeModifier), m_inputValue(eventsFromRangeModifier.m_inputValue), m_lowerBound(eventsFromRangeModifier.m_lowerBound), m_eventRanges(eventsFromRangeModifier.m_eventRanges)
{
}
}   // namespace f4m_141ed3f60
#pragma pop_macro("HK_FORCE_INLINE")
