// src/f4staging/f4blk_141920000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x14192c020
namespace f4m_14192c020 {
struct Obj_14192c020
{
    int FUN_14192c020();
};

int Obj_14192c020::FUN_14192c020()
{
    return 0x18;
}
}   // namespace f4m_14192c020

// @f4 0x14192c030
namespace f4m_14192c030 {
class hkBool
{
public:
    hkBool() : m_bool(0) {}
    hkBool(char b) : m_bool(b) {}
    hkBool(const hkBool& other) : m_bool(other.m_bool) {}
    hkBool& operator=(const hkBool& other) { m_bool = other.m_bool; return *this; }

    char m_bool;
};

class hkpDeformableFixedConstraintData
{
public:
    virtual hkBool isValid() const;
};

// src: PC_PDB_2019 0x14192c030
hkBool hkpDeformableFixedConstraintData::isValid() const
{
    return hkBool(1);
}
}   // namespace f4m_14192c030

// @f4 0x14192c040
namespace f4m_14192c040 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192c040(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0x150, apArg2);
}
}   // namespace f4m_14192c040

// @f4 0x14192c060
namespace f4m_14192c060 {
struct Result_14192c060
{
    uint32_t unk00;
    uint32_t unk04;
};

void FUN_14192c060(void* unused, uint8_t flag, Result_14192c060* result)
{
    if (flag)
    {
        result->unk04 = 6;
        result->unk00 = 0x30;
    }
    else
    {
        result->unk00 = 0;
        result->unk04 = 0;
    }
}
}   // namespace f4m_14192c060

// @f4 0x14192c080
namespace f4m_14192c080 {
struct InitObject_14192c080
{
    uint16_t unk00;
    uint8_t unk02[0x8e];
    uint16_t unk90;
    uint8_t unk92[0xe];
    __m128 unka0;
    uint8_t unkb0[0x40];
    uint16_t unkf0;
    uint8_t unkf2[0xe];
    __m128 unk100;
};

extern __m128 DAT_143828650;

InitObject_14192c080* FUN_14192c080(InitObject_14192c080* object)
{
    object->unk00 = 2;
    object->unk90 = 0x19;
    object->unka0 = _mm_setzero_ps();
    object->unkf0 = 0x1a;
    object->unk100 = DAT_143828650;
    return object;
}
}   // namespace f4m_14192c080

// @f4 0x14192c0c0
namespace f4m_14192c0c0 {
// src: PC_PDB_2019 0x14192c0c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern __m128 DAT_143828650;

class hkpDeformableAngConstraintAtom
{
public:
    hkpDeformableAngConstraintAtom();

    uint16_t unk00;   // 00
    uint8_t pad02[0xe];
    struct { __m128 unk00; } m_offset;   // 10 hkQuaternionf
    uint8_t m_yieldStrengthDiag[0x10];   // 20 hkVector4f
    uint8_t m_yieldStrengthOffDiag[0x10];   // 30 hkVector4f
    uint8_t m_ultimateStrengthDiag[0x10];   // 40 hkVector4f
    uint8_t m_ultimateStrengthOffDiag[0x10];   // 50 hkVector4f
};

hkpDeformableAngConstraintAtom::hkpDeformableAngConstraintAtom()
{
    unk00 = (uint16_t)0x1a;
    m_offset.unk00 = DAT_143828650;
}
}   // namespace f4m_14192c0c0

// @f4 0x14192c0e0
namespace f4m_14192c0e0 {
// src: PC_PDB_2019 0x14192c0e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkpConstraintAtom
{
public:
    hkpConstraintAtom() : unk00((uint16_t)0x19) {}

    uint16_t unk00;   // 00
    uint8_t pad02[0xe];
};

struct hkVector4f
{
    hkVector4f() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

class hkpDeformableLinConstraintAtom : public hkpConstraintAtom
{
public:
    hkpDeformableLinConstraintAtom();

    hkVector4f m_offset;   // 10 hkVector4f
    uint8_t m_yieldStrengthDiag[0x10];   // 20 hkVector4f
    uint8_t m_yieldStrengthOffDiag[0x10];   // 30 hkVector4f
    uint8_t m_ultimateStrengthDiag[0x10];   // 40 hkVector4f
    uint8_t m_ultimateStrengthOffDiag[0x10];   // 50 hkVector4f
};

hkpDeformableLinConstraintAtom::hkpDeformableLinConstraintAtom()
    : m_offset()
{
}
}   // namespace f4m_14192c0e0

// @f4 0x14192c100
namespace f4m_14192c100 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_14192c100(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14192c100

// @f4 0x14192c110
namespace f4m_14192c110 {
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

void FUN_14192c110(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192c110

// @f4 0x14192c160
namespace f4m_14192c160 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_14192c160(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x170 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192c160

// @f4 0x14192c880
namespace f4m_14192c880 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkpRagdollLimitsData
{
public:
    uint8_t unknown000[0xb6];
    uint8_t unknown0b6;
};

void FUN_14192c880(hkpRagdollLimitsData* object, uint8_t enabled)
{
    uint8_t value = (enabled != 0);
    value <<= 4;
    object->unknown0b6 = value;
}
}   // namespace f4m_14192c880

// @f4 0x14192c8a0
namespace f4m_14192c8a0 {
class hkpRagdollLimitsData { public: virtual int getType() const; };
// src: PC_PDB_2019 0x14192c8a0
int hkpRagdollLimitsData::getType() const { return 19; }
}   // namespace f4m_14192c8a0

// @f4 0x14192c9b0
namespace f4m_14192c9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_14192c9b0(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0xd0, apArg2);
}
}   // namespace f4m_14192c9b0

// @f4 0x14192c9d0
namespace f4m_14192c9d0 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void FUN_14192c9d0(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 3;
    apArg3->m0 = 0x1c;
}
}   // namespace f4m_14192c9d0

// @f4 0x14192c9e0
namespace f4m_14192c9e0 {
// src: PC_PDB_2019 0x14192c9e0  
struct FUN_14192c9e0
{
    FUN_14192c9e0();
};

FUN_14192c9e0::FUN_14192c9e0()
{
}
}   // namespace f4m_14192c9e0

// @f4 0x14192c9f0
namespace f4m_14192c9f0 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x6e];
    unsigned short m70; // +0x70
    unsigned char m72; // +0x72
    uint8_t pad73[0x1d];
    unsigned short m90; // +0x90
    unsigned char m92; // +0x92
    uint8_t pad93[0x3];
    unsigned char m96; // +0x96
    uint8_t pad97[0x19];
    unsigned short mb0; // +0xb0
    unsigned char mb2; // +0xb2
    uint8_t padb3[0x3];
    unsigned char mb6; // +0xb6
};


Object* FUN_14192c9f0(Object* apArg1)
{
    apArg1->m0 = 4;
    apArg1->m70 = 0xf;
    (&apArg1->m72)[0] = 1;
    apArg1->m90 = 0x10;
    apArg1->m92 = 1;
    apArg1->m96 = 0;
    (&apArg1->mb0)[0] = 0x10;
    apArg1->mb2 = 1;
    apArg1->mb6 = 0;
    return apArg1;
}
}   // namespace f4m_14192c9f0

// @f4 0x14192ca40
namespace f4m_14192ca40 {
// addr: 0x14192ca40
// src: reasoned (Havok cone limit constraint atom initialisation)
//
// Tags the atom with the cone limit type, enables it, and starts with no
// offset between the atom and the angle offset.

enum AtomType_14192ca40
{
	TYPE_CONE_LIMIT_14192ca40 = 0x10
};

struct hkAtomTypeEnum_14192ca40
{
	unsigned short m_storage;

	hkAtomTypeEnum_14192ca40(AtomType_14192ca40 e) : m_storage((unsigned short)e) {}
};

struct hkBool_14192ca40
{
	char m_bool;

	hkBool_14192ca40& operator=(bool b) { m_bool = (char)b; return *this; }
};

struct hkpConstraintAtom_14192ca40
{
	hkAtomTypeEnum_14192ca40 m_type;          // +0x00

	hkpConstraintAtom_14192ca40(AtomType_14192ca40 type) : m_type(type) {}
};

struct hkpConeLimitConstraintAtom_14192ca40 : public hkpConstraintAtom_14192ca40
{
	hkBool_14192ca40 m_isEnabled;             // +0x02
	unsigned char m_twistAxisInA;             // +0x03
	unsigned char m_refAxisInB;               // +0x04
	unsigned char m_angleMeasurementMode;     // +0x05
	unsigned char m_memOffsetToAngleOffset;   // +0x06
	float         m_minAngle;                 // +0x08
	float         m_maxAngle;                 // +0x0c
	float         m_angularLimitsTauFactor;   // +0x10
	unsigned char m_padding[12];              // +0x14

	hkpConeLimitConstraintAtom_14192ca40();
};

hkpConeLimitConstraintAtom_14192ca40::hkpConeLimitConstraintAtom_14192ca40()
	: hkpConstraintAtom_14192ca40(TYPE_CONE_LIMIT_14192ca40)
{
	m_isEnabled = true;
	m_memOffsetToAngleOffset = 0;
}
}   // namespace f4m_14192ca40

// @f4 0x14192ca60
namespace f4m_14192ca60 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* FUN_14192ca60(Object* apArg1)
{
    apArg1->m0 = 4;
    return apArg1;
}
}   // namespace f4m_14192ca60

// @f4 0x14192ca70
namespace f4m_14192ca70 {
// addr: 0x14192ca70
// src: REASONED: small value/type descriptor constructor

struct Value_14192ca70
{
    unsigned short m_bits;
    Value_14192ca70(int v) { m_bits = (unsigned short)v; }
};

class Descriptor_14192ca70
{
public:
    Descriptor_14192ca70();

    Value_14192ca70 m_value;  // +0x00
    unsigned char   m_type;   // +0x02
};

Descriptor_14192ca70::Descriptor_14192ca70()
    : m_value(0x0f), m_type(1)
{
}
}   // namespace f4m_14192ca70

// @f4 0x14192ca80
namespace f4m_14192ca80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_14192ca80(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14192ca80

// @f4 0x14192ca90
namespace f4m_14192ca90 {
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

void FUN_14192ca90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192ca90

// @f4 0x14192caf0
namespace f4m_14192caf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_14192caf0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192caf0

// @f4 0x14192cb80
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14192cb80 {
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

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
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
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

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

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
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
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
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


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Makes room for n elements, at least doubling the storage.  src: modding community (Havok headers)
    HK_FORCE_INLINE void reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    // Adds one element at the end and returns it, without constructing it.  src: modding community (Havok headers)
    HK_FORCE_INLINE T& expandOne()
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }

};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    // Sets the identity rotation.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setIdentity();
};
// The first three rows of Havok's constant table: the identity rotation's columns.  src: reasoned
extern const hkRotationf DAT_143828620;
HK_FORCE_INLINE void hkRotationf::setIdentity()
{
    m_col0.m_quad = DAT_143828620.m_col0.m_quad;
    m_col1.m_quad = DAT_143828620.m_col1.m_quad;
    m_col2.m_quad = DAT_143828620.m_col2.m_quad;
}
// The base of the old physics constraint data classes.  src: modding community (Buffout 4 PDB); fields src: modding
// community (Havok headers)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};
// The start of every constraint atom: its type.  src: modding community (Havok headers)
struct hkpConstraintAtom {
    // The atom types used here.  src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_ROTATIONS = 4,
        TYPE_2D_ANG = 12,
        TYPE_ANG_LIMIT = 14
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
// Sets the two bodies' constraint frames' rotations.  src: modding community (Havok headers)
struct __declspec(align(16)) hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalRotationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_ROTATIONS) {}
    hkRotationf m_rotationA;    // +10
    hkRotationf m_rotationB;    // +40
};
// Limits the rotation about one axis.  src: modding community (Havok headers)
struct hkpAngLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpAngLimitConstraintAtom() : hkpConstraintAtom(TYPE_ANG_LIMIT) { m_isEnabled = true; }
    unsigned char m_isEnabled;              // +02
    unsigned char m_limitAxis;              // +03
    float m_minAngle;                       // +04
    float m_maxAngle;                       // +08
    float m_angularLimitsTauFactor;         // +0C
};
// Keeps two axes perpendicular, leaving free the rotation about one.  src: modding community (Havok headers)
struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}
    unsigned char m_freeRotationAxis;       // +02
};
// The angle limits of a hinge, without the hinge itself.  src: PC_PDB_2019 0x14192cb80 (class, field)
class hkpHingeLimitsData : public hkpConstraintData {
public:
    // The atoms of the constraint.  src: PC_PDB_2019 (type name); fields src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        hkpSetLocalRotationsConstraintAtom m_rotations;    // +00
        hkpAngLimitConstraintAtom m_angLimit;              // +70
        hkp2dAngConstraintAtom m_2dAng;                    // +80
    };
    // src: PC_PDB_2019 (bound name)
    hkpHingeLimitsData();

    Atoms m_atoms;    // +20
};

// Identity frames, limits of minus to plus pi about the first axis, and the second axis left free.
// src: PC_PDB_2019 0x14192cb80
hkpHingeLimitsData::hkpHingeLimitsData()
{
    m_atoms.m_rotations.m_rotationA.setIdentity();
    m_atoms.m_rotations.m_rotationB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = 0;
    m_atoms.m_angLimit.m_limitAxis = 0;
    m_atoms.m_angLimit.m_minAngle = -3.14159265358979f;
    m_atoms.m_angLimit.m_maxAngle = 3.14159265358979f;
    m_atoms.m_angLimit.m_angularLimitsTauFactor = 1.0f;
}
}   // namespace f4m_14192cb80
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192cc40
namespace f4m_14192cc40 {
// src: PC_PDB_2019 0x14192cc40

extern const __m128 DAT_142db9ea0;
extern const __m128 DAT_142db9eb0;

struct Vector4_14192cc40
{
    __m128 data;                     
};

static inline __m128 normalize14192cc40(__m128 value, __m128 zero)
{
    __m128 squared = _mm_mul_ps(value, value);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0x55),
                            _mm_shuffle_ps(squared, squared, 0x00));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(squared, squared, 0xaa));
    __m128 refined = DAT_142db9ea0;
    __m128 invSqrt = _mm_rsqrt_ps(sum);
    __m128 mask = _mm_cmple_ps(sum, zero);
    __m128 product = _mm_mul_ps(invSqrt, sum);
    product = _mm_mul_ps(product, invSqrt);
    invSqrt = _mm_mul_ps(invSqrt, DAT_142db9eb0);
    refined = _mm_sub_ps(refined, product);
    refined = _mm_mul_ps(refined, invSqrt);
    mask = _mm_andnot_ps(mask, refined);
    return _mm_mul_ps(mask, value);
}

struct HingeLimits_14192cc40
{
    uint8_t unk00[0x30];             
    Vector4_14192cc40 axisA;         
    Vector4_14192cc40 axisB;         
    Vector4_14192cc40 crossAB;       
    Vector4_14192cc40 axisC;         
    Vector4_14192cc40 axisD;         
    Vector4_14192cc40 crossCD;       
};

void FUN_14192cc40(HingeLimits_14192cc40* limits, const Vector4_14192cc40& axisAValue,
                   const Vector4_14192cc40& axisCValue, const Vector4_14192cc40& axisBValue,
                   const Vector4_14192cc40& axisDValue)
{
    __m128 a = axisAValue.data;
    __m128 zero = _mm_setzero_ps();
    limits->axisA.data = a;
    a = normalize14192cc40(a, zero);
    limits->axisA.data = a;

    __m128 b = axisBValue.data;
    limits->axisB.data = b;
    b = normalize14192cc40(b, zero);
    limits->axisB.data = b;

    __m128 bv = axisBValue.data;
    __m128 av = axisAValue.data;
    __m128 shufA = _mm_shuffle_ps(av, av, 0xc9);
    __m128 termA = _mm_mul_ps(shufA, bv);
    __m128 shufB = _mm_shuffle_ps(bv, bv, 0xc9);
    __m128 termB = _mm_mul_ps(shufB, av);
    __m128 crossAB = _mm_sub_ps(termB, termA);
    limits->crossAB.data = _mm_shuffle_ps(crossAB, crossAB, 0xc9);

    __m128 c = axisCValue.data;
    limits->axisC.data = c;
    c = normalize14192cc40(c, zero);
    limits->axisC.data = c;

    __m128 d = axisDValue.data;
    limits->axisD.data = d;
    d = normalize14192cc40(d, zero);
    limits->axisD.data = d;

    __m128 cv = axisCValue.data;
    __m128 dv = axisDValue.data;
    __m128 shufD = _mm_shuffle_ps(dv, dv, 0xc9);
    __m128 termD = _mm_mul_ps(shufD, cv);
    __m128 shufC = _mm_shuffle_ps(cv, cv, 0xc9);
    __m128 termC = _mm_mul_ps(shufC, dv);
    __m128 crossCD = _mm_sub_ps(termD, termC);
    limits->crossCD.data = _mm_shuffle_ps(crossCD, crossCD, 0xc9);
}
}   // namespace f4m_14192cc40

// @f4 0x14192ce10
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14192ce10 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

// A vector perpendicular to vectorIn: two candidates are built from its x, y and z components with one sign
// flipped, and the second is kept when the squared length of x and y is below the first candidate's.
inline void calculatePerpendicularVector(hkVector4fParameter vectorIn, hkVector4f& biVectorOut)
{
    __m128i xyz = _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(vectorIn.m_quad), 4), 4);
    __m128 squares = _mm_mul_ps(vectorIn.m_quad, vectorIn.m_quad);
    __m128 candidateA = _mm_shuffle_ps(_mm_castsi128_ps(xyz), _mm_castsi128_ps(xyz), _MM_SHUFFLE(3, 0, 3, 2));
    __m128 lengthXY = _mm_add_ps(_mm_shuffle_ps(squares, squares, _MM_SHUFFLE(1, 1, 1, 1)),
        _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(0, 0, 0, 0)));
    __m128 squaresA = _mm_mul_ps(candidateA, candidateA);
    __m128 candidateB = _mm_shuffle_ps(_mm_castsi128_ps(xyz), _mm_castsi128_ps(xyz), _MM_SHUFFLE(3, 3, 0, 1));
    __m128 lengthA = _mm_add_ps(_mm_shuffle_ps(squaresA, squaresA, _MM_SHUFFLE(1, 0, 3, 2)), squaresA);
    lengthA = _mm_add_ps(_mm_shuffle_ps(lengthA, lengthA, _MM_SHUFFLE(2, 3, 0, 1)), lengthA);
    __m128 useA = _mm_cmplt_ps(lengthXY, lengthA);
    __m128 flipY = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
    biVectorOut.m_quad = _mm_or_ps(_mm_andnot_ps(useA, _mm_xor_ps(candidateB, flipY)),
        _mm_and_ps(_mm_xor_ps(flipY, candidateA), useA));
}

class hkpHingeLimitsData
{
public:
    void setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform, hkVector4fParameter axis);

    uint8_t pad00[0x30];
    hkRotationf m_rotationA;
    hkRotationf m_rotationB;
};

// src: PC_PDB_2019 0x14192ce10
void hkpHingeLimitsData::setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform, hkVector4fParameter axis)
{
    hkVector4f perpToAxle1;
    hkVector4f perpToAxle2;
    calculatePerpendicularVector(axis, perpToAxle1);
    perpToAxle1.normalize<3>();
    perpToAxle2.setCross(axis, perpToAxle1);

    m_rotationA.getColumn<0>().setRotatedInverseDir(bodyATransform.getRotation(), axis);
    m_rotationA.getColumn<1>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle1);
    m_rotationA.getColumn<2>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle2);
    m_rotationB.getColumn<0>().setRotatedInverseDir(bodyBTransform.getRotation(), axis);
    m_rotationB.getColumn<1>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle1);
    m_rotationB.getColumn<2>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle2);
}
}   // namespace f4m_14192ce10
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192cfb0
namespace f4m_14192cfb0 {
struct Obj_14192cfb0
{
    int FUN_14192cfb0();
};

int Obj_14192cfb0::FUN_14192cfb0()
{
    return 0x12;
}
}   // namespace f4m_14192cfb0

// @f4 0x14192cfc0
namespace f4m_14192cfc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    unsigned char m60; // +0x60
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1416a3950(void*, float);

void* FUN_14192cfc0(Object* apArg1, Object2* apArg2)
{
    if ((FUN_1416a3950(&apArg1->m30, 1e-05f)) != 0)
    {
        if ((FUN_1416a3950(&apArg1->m60, 1e-05f)) != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_14192cfc0
