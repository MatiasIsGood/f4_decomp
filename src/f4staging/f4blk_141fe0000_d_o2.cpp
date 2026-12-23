// src/f4staging/f4blk_141fe0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141fed560
namespace f4m_141fed560 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fed560)

struct hkMemoryAllocator_141fed560 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fed560 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141fed560 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141fed560() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fed560*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fed560<Elem_141fed560>;
}   // namespace f4m_141fed560

// @f4 0x141fed5d0
namespace f4m_141fed5d0 {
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

struct hkRefPtr_141fed5d0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141fed5d0();
};

hkRefPtr_141fed5d0::~hkRefPtr_141fed5d0() {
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
}   // namespace f4m_141fed5d0

// @f4 0x141fed630
namespace f4m_141fed630 {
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

struct hkRefPtr_141fed630 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141fed630();
};

hkRefPtr_141fed630::~hkRefPtr_141fed630() {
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
}   // namespace f4m_141fed630

// @f4 0x141fed750
namespace f4m_141fed750 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141fed750(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_141fed750

// @f4 0x141fed780
namespace f4m_141fed780 {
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

void FUN_141fed780(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fed780

// @f4 0x141fed7b0
namespace f4m_141fed7b0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_141fed7b0(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141fed7b0

// @f4 0x141fed960
namespace f4m_141fed960 {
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

class Obj_141fed960 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141fed960
template <>
void hkRefPtr<Obj_141fed960>::operator=(Obj_141fed960* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141fed960

// @f4 0x141fed9f0
namespace f4m_141fed9f0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141fed9f0)

struct hkRefObj_141fed9f0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141fed9f0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141fed9f0 {
    const hkRefObj_141fed9f0* m_pntr;

    void FUN_141fed9f0(const hkRefPtr_141fed9f0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141fed9f0(hkRefPtr_141fed9f0* a, const hkRefPtr_141fed9f0& b) {
    a->FUN_141fed9f0(b);
}
}   // namespace f4m_141fed9f0

// @f4 0x141feda90
namespace f4m_141feda90 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141feda90)

struct hkRefObj_141feda90 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141feda90*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141feda90 {
    const hkRefObj_141feda90* m_pntr;

    void FUN_141feda90(const hkRefPtr_141feda90& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141feda90(hkRefPtr_141feda90* a, const hkRefPtr_141feda90& b) {
    a->FUN_141feda90(b);
}
}   // namespace f4m_141feda90

// @f4 0x141fedb30
namespace f4m_141fedb30 {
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

class Obj_141fedb30 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141fedb30
template <>
void hkRefPtr<Obj_141fedb30>::operator=(Obj_141fedb30* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141fedb30

// @f4 0x141fedbc0
namespace f4m_141fedbc0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141fedbc0)

struct hkRefObj_141fedbc0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141fedbc0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141fedbc0 {
    const hkRefObj_141fedbc0* m_pntr;

    void FUN_141fedbc0(const hkRefPtr_141fedbc0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141fedbc0(hkRefPtr_141fedbc0* a, const hkRefPtr_141fedbc0& b) {
    a->FUN_141fedbc0(b);
}
}   // namespace f4m_141fedbc0

// @f4 0x141fedc60
namespace f4m_141fedc60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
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

void* FUN_141fedc60(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_141fedc60

// @f4 0x141fedd10
namespace f4m_141fedd10 {
// Assigning a planar CSG operand: the geometry, dangling geometry and solid references, the geometry sources and the
// convex cell regions are copied member by member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkcdPlanarGeometry : public hkReferencedObject
{
};

class hkcdPlanarSolid : public hkReferencedObject
{
};

class hkcdConvexCellsTree3D : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    struct GeomSource
    {
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);

        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_unk08;   // the three remaining fields' names are not known
        int m_unk0C;
        int m_unk10;
    };

    hkcdPlanarCsgOperand& operator=(const hkcdPlanarCsgOperand& other);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141fedd10
hkcdPlanarCsgOperand& hkcdPlanarCsgOperand::operator=(const hkcdPlanarCsgOperand& other)
{
    hkReferencedObject::operator=(other);
    m_geometry = other.m_geometry;
    m_danglingGeometry = other.m_danglingGeometry;
    m_solid = other.m_solid;
    m_geomSources = other.m_geomSources;
    m_regions = other.m_regions;
    return *this;
}
}   // namespace f4m_141fedd10
