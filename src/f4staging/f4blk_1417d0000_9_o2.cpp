// src/f4staging/f4blk_1417d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1417d9040
namespace f4m_1417d9040 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_1417d9230(void*, void*, int);

void FUN_1417d9040(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m0 = apArg2;
    tmp.m8 = apArg3;
    FUN_1417d9230(&tmp, apArg1, 0);
}
}   // namespace f4m_1417d9040

// @f4 0x1417d9070
namespace f4m_1417d9070 {
class hkClass;
class hkClassNameRegistry;
class hkDataWorldNative;
class hkVariantDataUtil;
class hkVtableClassRegistry;
class hkClass {
public:
    char const * getName() const;
};
class hkDataWorldNative {
public:
    void setContents(void * object, hkClass const & klass);
};
class hkVariantDataUtil {
public:
    static hkClass const * findMostDerivedClass(void const *, hkVtableClassRegistry const *, hkClassNameRegistry const *);
};

uint8_t * FUN_1414ffaa0(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x1417d9070
void hkDataWorldNative::setContents(void * object, hkClass const & klass)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)object;
    uint8_t * a2 = (uint8_t *)&klass;
    int64_t *v1;
    int64_t v2;
    char *v3;
    uint64_t v4;
    uint8_t *v5;
    uint8_t *v6;
    uint64_t home_8;

    *(uint8_t **)(self + 0x40) = a1;
    v1 = *(int64_t **)(self + 0x10);
    v2 = *v1;
    v3 = ((char *)(((hkClass *)(a2))->getName()));
    v4 = (*(uint64_t (**)(int64_t *, char *))(v2 + 0x28))(v1,v3);
    v5 = FUN_1414ffaa0(a2,(uint8_t *)(&home_8));
    if (*v5 != (uint8_t)0x0) {
        v6 = ((uint8_t *)(hkVariantDataUtil::findMostDerivedClass((void const *)(a1), (hkVtableClassRegistry const *)(*(uint8_t **)(self + 0x18)), (hkClassNameRegistry const *)(*(uint8_t **)(self + 0x10)))));
        *(uint8_t **)(self + 0x48) = v6;
    }
    else {
        *(uint64_t *)(self + 0x48) = v4;
    }
    if (*(int64_t *)(self + 0x48) == 0) {
        *(uint64_t *)(self + 0x40) = 0;
    }
    return;
}
}   // namespace f4m_1417d9070

// @f4 0x1417d9100
namespace f4m_1417d9100 {
struct Object;

struct Object
{
    char pad0[0x10];
    void* m10; // +0x10
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* __restrict p)
{
    HkReferencedObject* __restrict o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long oldVal, newVal;
        long* word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* __restrict p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* __restrict word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | (0xffff & (oldVal - 1));
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1417d9100(Object* apArg1, void* apArg2)
{
    if (0 != apArg2)
    {
        HkAddReference(apArg2);
    }
    if (0 != (&apArg1->m10)[0])
    {
        HkRemoveReference((&apArg1->m10)[0]);
    }
    (&apArg1->m10)[0] = apArg2;
}
}   // namespace f4m_1417d9100

// @f4 0x1417d9190
namespace f4m_1417d9190 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1417d9190(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m18)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = apArg2;
}
}   // namespace f4m_1417d9190

// @f4 0x1417d9220
namespace f4m_1417d9220 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_1417dbcd0(void*);

void FUN_1417d9220(Object* apArg1)
{
    FUN_1417dbcd0(&apArg1->m58);
}
}   // namespace f4m_1417d9220

// @f4 0x1417d9390
namespace f4m_1417d9390 {
class hkDataObjectImpl {
public:
    void* unk00;
    void* unk08;
    void* field10;
    void* field18;
};

extern "C" void FUN_1419335d0(void* a, void* b, void* address, bool flag);

// src: PC_PDB_2019 0x1417d9390
class hkDataArrayNative {
public:
    virtual void setObject(int index, hkDataObjectImpl* val);

private:
    void* unk08;
    void* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    int m_nativeType;
};

void hkDataArrayNative::setObject(int index, hkDataObjectImpl* val)
{
    if (m_nativeType == 0x19) return;
    int offset = m_elementStride * index;
    char* target = (char*)m_address + offset;
    FUN_1419335d0(val->field18, val->field10, target, true);
}
}   // namespace f4m_1417d9390

// @f4 0x1417d93c0
namespace f4m_1417d93c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1417d93c0(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1417d93c0

// @f4 0x1417d93d0
namespace f4m_1417d93d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1417d93d0(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1417d93d0

// @f4 0x1417d93e0
namespace f4m_1417d93e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1417d93e0(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1417d93e0

// @f4 0x1417d93f0
namespace f4m_1417d93f0 {
// src: PC_PDB_2019 0x1417d93f0
// hkStringMap<hkDataClassNative*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkDataClassNative;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkDataClassNative*, hkContainerHeapAllocator>;
}   // namespace f4m_1417d93f0

// @f4 0x1417d9410
namespace f4m_1417d9410 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0x4];
    void* m48; // +0x48
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void* vf25(int, int, void*, int);
};

extern unsigned char DAT_142dc97e8[];

Object* FUN_1417d9410(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4, int apArg5, int apArg6, int apArg7, void* apArg8, int apArg9, void* apArg10)
{
    apArg1->m10 = apArg2;
    apArg1->m18 = apArg3;
    apArg1->m20 = apArg4;
    apArg1->m8 = 0xffff0000;
    apArg1->mc = 0;
    apArg1->m2c = apArg7;
    apArg1->m30 = apArg8;
    apArg1->m28 = apArg6;
    apArg1->m0 = DAT_142dc97e8;
    apArg1->m24 = apArg5;
    apArg1->m40 = apArg9;
    apArg1->m48 = apArg10;
    apArg1->m38 = apArg2->vf25(apArg6, apArg7, apArg8, apArg9);
    return apArg1;
}
}   // namespace f4m_1417d9410

// @f4 0x1417d94d0
namespace f4m_1417d94d0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint8_t DAT_142dc9928[];
extern void FUN_141938d70(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_1417d94d0(uint64_t *argument1,uint64_t *argument2,int64_t argument3)
{
  int64_t value1;

  *(uint32_t *)(argument1 + 1) = 0xffff0000;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc9928);
  value1 = argument2[1];
  if (value1 == 0) {
    value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(argument3 + 0x18) + 0x30)))((uint64_t)(*(int64_t **)(argument3 + 0x18)), (uint64_t)(*argument2));
  }
  FUN_141938d70((uint64_t)(argument1 + 2), (uint64_t)(*argument2), (uint64_t)(value1));
  argument1[4] = argument3;
  *(uint8_t *)(argument1 + 5) = 0;
  return argument1;
}
}   // namespace f4m_1417d94d0

// @f4 0x1417d9540
namespace f4m_1417d9540 {
extern const void* const DAT_142dc9928;

struct hkVariant {
    void* m_object;
    const void* m_class;
};

struct hkClassAccessor_7d9540 {
    uint64_t data[2];
};

struct hkBool_7d9540 {
    char m_bool;
};

struct hkDataWorldNative;

struct hkDataObjectImpl {
    const void* vtable;
    uint32_t field08;
    uint32_t field0c;
};

struct hkDataObjectNative_7d9540 : hkDataObjectImpl {
    hkClassAccessor_7d9540 m_object;
    hkDataWorldNative* m_world;
    hkBool_7d9540 m_hasOwnedRef;

    hkDataObjectNative_7d9540(hkVariant const& v, hkDataWorldNative* world, hkBool_7d9540 hasOwnedRef);
};

void FUN_141938d90(hkClassAccessor_7d9540* accessor, const hkVariant* v);

// src: PC_PDB_2019 0x1417d9540
hkDataObjectNative_7d9540::hkDataObjectNative_7d9540(hkVariant const& v, hkDataWorldNative* world, hkBool_7d9540 hasOwnedRef)
{
    this->field08 = 0xffff0000;
    this->field0c = 0;
    this->vtable = &DAT_142dc9928;
    FUN_141938d90(&this->m_object, &v);
    this->m_world = world;
    this->m_hasOwnedRef = hasOwnedRef;
}
}   // namespace f4m_1417d9540

// @f4 0x1417d9590
namespace f4m_1417d9590 {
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

struct hkRefPtr_1417d9590 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417d9590();
};

hkRefPtr_1417d9590::~hkRefPtr_1417d9590() {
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
}   // namespace f4m_1417d9590

// @f4 0x1417d95f0
namespace f4m_1417d95f0 {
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

struct hkRefPtr_1417d95f0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417d95f0();
};

hkRefPtr_1417d95f0::~hkRefPtr_1417d95f0() {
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
}   // namespace f4m_1417d95f0

// @f4 0x1417d9700
namespace f4m_1417d9700 {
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

void FUN_1417d9700(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417d9700

// @f4 0x1417d9750
namespace f4m_1417d9750 {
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

class Obj_1417d9750 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417d9750
template <>
void hkRefPtr<Obj_1417d9750>::operator=(Obj_1417d9750* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417d9750

// @f4 0x1417d97e0
namespace f4m_1417d97e0 {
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

class Obj_1417d97e0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417d97e0
template <>
void hkRefPtr<Obj_1417d97e0>::operator=(Obj_1417d97e0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417d97e0

// @f4 0x1417d9870
namespace f4m_1417d9870 {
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

class Obj_1417d9870 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417d9870
template <>
void hkRefPtr<Obj_1417d9870>::operator=(Obj_1417d9870* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417d9870

// @f4 0x1417d9950
namespace f4m_1417d9950 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142dc79b0;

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

hkObj* target_1417d9950(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142dc79b0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417d9950

// @f4 0x1417d99b0
namespace f4m_1417d99b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142dc79b0;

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

hkObj* target_1417d99b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142dc79b0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417d99b0

// @f4 0x1417d9a10
namespace f4m_1417d9a10 {
// src: PC_PDB_2019 0x1417d9a10

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int DAT_145b02960;

extern void FUN_1417d9680(void* self);

class FreeAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    FreeAllocator* m_allocator;
};

class DataObject {
public:
    char m_pad[0xa];
    unsigned short m_memSizeAndFlags;
    char m_rest[48 - 0xc];
};

void* FUN_1417d9a10(DataObject* self, unsigned int flags) {
    FUN_1417d9680(self);
    if (flags & 1) {
        unsigned long long size = sizeof(DataObject);
        unsigned short stored = self->m_memSizeAndFlags;
        if (stored != 0xffff)
            size = stored;
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_allocator->Free(self, static_cast<unsigned int>(size));
    }
    return self;
}
}   // namespace f4m_1417d9a10

// @f4 0x1417d9a70
namespace f4m_1417d9a70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1417d8a60(void* self);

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

hkObj* target_1417d9a70(hkObj* self, uint32_t flags) {
    FUN_1417d8a60(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x168 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417d9a70

// @f4 0x1417d9ad0
namespace f4m_1417d9ad0 {
extern void* DAT_1438309c0;

void* FUN_1417c4cc0(void* arg);
void* FUN_1417c4d40(void* arg, void* global);
void FUN_141938940(void* key, void* found, const char* name);
void* FUN_141938a00(void* key, int index);
void* FUN_1414ff3b0(void* obj);
int FUN_141654840(void* obj, const char* name);
uint32_t FUN_1417c4ce0(void* arg);

struct Motion_1417d9ad0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    void* unk20;                          
};

struct Factory_1417d9ad0
{
    virtual void unk00();                 
    virtual void unk08();                 
    virtual void unk10();                 
    virtual void unk18();                 
    virtual void unk20();                 
    virtual void* byName(void* name);     
};

struct Arg3_1417d9ad0
{
    void* unk00;                          
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint8_t unk18;                        
    uint8_t unk19;                        
    uint16_t unk1a;                       
    uint16_t flags;                       
};

struct Arg4_1417d9ad0
{
    void* unk00;                          
    void* unk08;                          
    void* unk10;                          
};

struct LocalKey_1417d9ad0
{
    __m128 unk00;                         
};

struct Arg2_1417d9ad0
{
    virtual void unk00();                 
    virtual void unk08();                 
    virtual void unk10();                 
    virtual void unk18();                 
    virtual void unk20();                 
    virtual void unk28();                 
    virtual void unk30();                 
    virtual void unk38();                 
    virtual void unk40();                 
    virtual void unk48();                 
    virtual void unk50();                 
    virtual void unk58();                 
    virtual Motion_1417d9ad0* getMotion(); 
    virtual void unk68();                 
    virtual void unk70();                 
    virtual void unk78();                 
    virtual void unk80();                 
    virtual void unk88();                 
    virtual void unk90();                 
    virtual void unk98();                 
    virtual void unka0();                 
    virtual void unka8();                 
    virtual void unkb0();                 
    virtual void unkb8();                 
    virtual void unkc0();                 
    virtual void* apply(uint32_t mode, uint32_t kind, void* object, uint32_t extra); 

    uint64_t unk08Data;                   
    Factory_1417d9ad0* factory;           
    uint64_t unk18Data;                   
    uint64_t unk20Data;                   
    uint64_t unk28Data;                   
    uint64_t unk30Data;                   
    uint64_t unk38Data;                   
    uint64_t unk40Data;                   
    uint64_t unk48Data;                   
    uint8_t unk50Flag;                    
};

void* FUN_1417d9ad0(void* arg1, Arg2_1417d9ad0* arg2, Arg3_1417d9ad0* arg3, Arg4_1417d9ad0* arg4)
{
    Motion_1417d9ad0* motion = arg2->getMotion();

    void* head = arg3->unk00;
    arg4->unk08 = arg1;
    arg4->unk00 = head;

    void* result;
    if (((uint8_t)(arg3->flags >> 10) & 1) != 0 && arg2->unk50Flag == 0)
    {
        result = motion->unk20;
    }
    else
    {
        void* object = FUN_1417c4cc0(arg3);
        void* target = object;

        if (object != nullptr)
        {
            void* found = FUN_1417c4d40(arg3, DAT_1438309c0);
            if (found != nullptr)
            {
                LocalKey_1417d9ad0 key;
                FUN_141938940(&key, found, "typeName");
                Factory_1417d9ad0* factory = arg2->factory;
                void** vtable = *(void***)factory;
                void* entry = FUN_141938a00(&key, 0);
                target = ((void* (*)(void*, void*))vtable[5])(factory, *(void**)entry);
            }
            else
            {
                void* typed = FUN_1414ff3b0(object);
                if (FUN_141654840(typed, "hkpMaxSizeMotion") == 0)
                    target = arg2->factory->byName((void*)"hkpMotion");
            }
        }

        uint32_t kind = arg3->unk19;
        uint32_t mode = arg3->unk18;
        void** vtable = *(void***)arg2;
        uint32_t extra = FUN_1417c4ce0(arg3);
        result = ((void* (*)(Arg2_1417d9ad0*, uint32_t, uint32_t, void*, uint32_t))vtable[25])(arg2, mode, kind, target, extra);
    }

    arg4->unk10 = result;
    return result;
}
}   // namespace f4m_1417d9ad0

// @f4 0x1417d9c00
namespace f4m_1417d9c00 {
struct NodeList_1417d9c00 {
    void** items;   
    int32_t count;  
};

struct Container_1417d9c00 {
    uint8_t unk00[0x10];
    void* head;     
};

int FUN_1414ffa70(void* node);
void* FUN_1414ff720(void*,uint32_t);
void* FUN_1414ff420(void* node);

void FUN_1417d9c00(Container_1417d9c00* container, NodeList_1417d9c00* list)
{
    void** end = list->items + list->count;
    void* node = container->head;
    while (node != 0)
    {
        int count = FUN_1414ffa70(node);
        end -= count;
        for (int i = 0; i < count; ++i)
            end[i] = FUN_1414ff720(node, i);
        node = FUN_1414ff420(node);
    }
}
}   // namespace f4m_1417d9c00

// @f4 0x1417d9cb0
namespace f4m_1417d9cb0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkDataClassImpl;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417d9cb0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkDataClassImpl*>::_pushBack(hkMemoryAllocator& alloc, hkDataClassImpl* const& t);
}   // namespace f4m_1417d9cb0

// @f4 0x1417d9d00
namespace f4m_1417d9d00 {
struct Info_1417d9d00 {
    int16_t unk00;
    uint8_t unk02[0xe];
    int16_t value;      
};

struct Object_1417d9d00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void getInfo(int mode);   
    uint64_t unk08_data;
    uint64_t unk10_data;
    void* target;       
    uint32_t unk20;
    uint32_t unk24;
    uint32_t mode;      
};
uint16_t* FUN_1417c5180(uint32_t);
void FUN_1416550a0(void*, const uint16_t*, int32_t);

void FUN_1417d9d00(Object_1417d9d00* object, int mode, void* data, int count)
{
    int effectiveMode = mode;
    if (mode == 4)
    {
        uint32_t current = object->mode;
        if (current == 1)
            effectiveMode = 1;
        else if (current == 2)
            effectiveMode = 2;
    }

    if (effectiveMode == object->mode)
    {
        object->getInfo(count);
        Info_1417d9d00* info = reinterpret_cast<Info_1417d9d00*>(FUN_1417c5180(effectiveMode));
        FUN_1416550a0(object->target, reinterpret_cast<const uint16_t*>(data), info->value * count);
    }
}
}   // namespace f4m_1417d9d00

// @f4 0x1417d9d80
namespace f4m_1417d9d80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkClassMember;
struct _hkDataObject_MemberHandle;
class hkDataObjectImpl;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

class hkClassAccessor
{
public:
    void* m_object;
    const void* m_class;
};

class hkDataObject_Value
{
public:
    hkDataObject_Value(hkDataObjectImpl* impl, const _hkDataObject_MemberHandle* handle) : m_impl(impl), m_handle(handle) {}
    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

class hkDataObjectNative
{
public:
    hkDataObject_Value accessByName(const char* name);
    void* vtable;
    uint8_t pad8[0x8];
    hkClassAccessor m_object;
};

void FUN_141938940(void*, hkClassAccessor*, const char*);
hkBool* FUN_141938990(void*, hkBool*);
const _hkDataObject_MemberHandle* FUN_1419389b0(void*);

// src: PC_PDB_2019 0x1417d9d80
hkDataObject_Value hkDataObjectNative::accessByName(const char* name)
{
    unsigned char mem[16]; // hkClassMemberAccessor
    FUN_141938940(mem, &m_object, name);
    hkBool ok;
    if (FUN_141938990(mem, &ok)->m_bool != 0)
    {
        return hkDataObject_Value(reinterpret_cast<hkDataObjectImpl*>(this), FUN_1419389b0(mem));
    }
    return hkDataObject_Value(0, 0);
}
}   // namespace f4m_1417d9d80
