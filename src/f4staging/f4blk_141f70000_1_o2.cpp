// src/f4staging/f4blk_141f70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f714b0
namespace f4m_141f714b0 {
class hkpCogWheelConstraintData { public: virtual int getType() const; };
// src: PC_PDB_2019 0x141f714b0
int hkpCogWheelConstraintData::getType() const { return 22; }
}   // namespace f4m_141f714b0

// @f4 0x141f714c0
namespace f4m_141f714c0 {
// src: PC_PDB_2019 0x141f714c0
// hkpCogWheelConstraintData::isValid() const -- validates both rotations and
// the two angular limits stored at +0xb4/+0xb8 against a 1e-5 tolerance.

// The two isOrthonormal calls are bound by their decorated names via the
// shared hkRotationf declaration in hkPlanarPrelude.h.

extern "C" { extern const float DAT_142c89518; }

class hkpCogWheelConstraintData
{
public:
    virtual hkBool isValid() const;
private:
    char pad0[0x20];
    hkRotationf m_rotA;
    char padA[0x10];
    hkRotationf m_rotB;
    float pad1[5];
    float m_limitA;
    float m_limitB;
};

hkBool hkpCogWheelConstraintData::isValid() const
{
    bool ok = m_rotA.isOrthonormal(DAT_142c89518)
           && m_rotB.isOrthonormal(DAT_142c89518)
           && !hkMath::equal(0.0f, m_limitA, 1.192092896e-07F)
           && !hkMath::equal(0.0f, m_limitB, 1.192092896e-07F);
    return hkBool(ok);
}
}   // namespace f4m_141f714c0

// @f4 0x141f715b0
namespace f4m_141f715b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_141f715b0(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0xa0, apArg2);
}
}   // namespace f4m_141f715b0

// @f4 0x141f715d0
namespace f4m_141f715d0 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void FUN_141f715d0(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 1;
    apArg3->m0 = 0x20;
}
}   // namespace f4m_141f715d0

// @f4 0x141f715e0
namespace f4m_141f715e0 {
struct Object
{
	unsigned short u0;
	char pad02[0x8e];
	unsigned short u90;
};


Object* FUN_141f715e0(Object* apThis)
{
	apThis->u0 = 2;
	apThis->u90 = 0x16;
	return apThis;
}
}   // namespace f4m_141f715e0

// @f4 0x141f71600
namespace f4m_141f71600 {
struct Object
{
	unsigned short u0;
};


Object* FUN_141f71600(Object* apThis)
{
	apThis->u0 = 0x16;
	return apThis;
}
}   // namespace f4m_141f71600

// @f4 0x141f71610
namespace f4m_141f71610 {
// Returns its argument unchanged.
void* FUN_141f71610(void* object)
{
    return object;
}
}   // namespace f4m_141f71610

// @f4 0x141f71620
namespace f4m_141f71620 {
// src: reasoned - constant getter
int FUN_141f71620()
{
    return 0xa0;
}
}   // namespace f4m_141f71620

// @f4 0x141f71630
namespace f4m_141f71630 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141f71630(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141f71630

// @f4 0x141f71660
namespace f4m_141f71660 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    int m70; // +0x70
    uint8_t pad74[0xc];
    __m128 m80; // +0x80
    unsigned int m90; // +0x90
    uint8_t pad94[0x4];
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
};


extern unsigned char DAT_142ea60e8[];
void FUN_1418bb520(void*, int);

void* FUN_141f71660(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x76);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142ea60e8;
    apArg1->m60 = _mm_setzero_ps();
    apArg1->m70 = 0;
    (&apArg1->m80)[0] = _mm_setzero_ps();
    apArg1->m98 = 0;
    (&apArg1->m90)[0] = 0xffffffff;
    apArg1->m30 |= 1;
    (&apArg1->ma0)[0] = 1;
    return apArg1;
}
}   // namespace f4m_141f71660

// @f4 0x141f716c0
namespace f4m_141f716c0 {
// The modifier's virtual table.  src: reasoned name
extern "C" char DAT_142ea60e8[];

// Initialises the base modifier.  src: reasoned name
extern "C" void FUN_1418bb890(void* aSelf, int a2);

// The mode passed by value.  src: reasoned name
struct IntRef
{
    int m_value;  // 0x00
};

// The modifier object.  src: reasoned name
struct Self
{
    void* m_pVtbl;           // 0x00
    char pad008[0x28];
    unsigned long long m_u30; // 0x30
    char pad038[0x0b];
    unsigned char m_b43;      // 0x43
};

// Initialises the modifier.
// src: reasoned name
Self* FUN_141f716c0(Self* self, IntRef a2)
{
    FUN_1418bb890(self, a2.m_value);
    self->m_u30 |= 1;
    self->m_pVtbl = DAT_142ea60e8;
    if (a2.m_value != 0)
        self->m_b43 = 0x76;
    return self;
}
}   // namespace f4m_141f716c0

// @f4 0x141f71700
namespace f4m_141f71700 {
class BSPassByTargetTriggerModifier;

bool FUN_141f71700(const BSPassByTargetTriggerModifier*)
{
    return true;
}
}   // namespace f4m_141f71700

// @f4 0x141f71710
namespace f4m_141f71710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f71a20(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f71710(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xb0);
    return mem ? FUN_141f71a20(mem, arg) : 0;
}
}   // namespace f4m_141f71710

// @f4 0x141f71760
namespace f4m_141f71760 {
// src: REASONED sets the field to the observed constant.
void SetByteAtA0To1(uint8_t* fields) {
    fields[160] = 0x1;
}
}   // namespace f4m_141f71760

// @f4 0x141f71a20
namespace f4m_141f71a20 {
typedef volatile long vlong;
typedef volatile uint16_t vu16;

// The target is the protected copy constructor of BSPassByTargetTriggerModifier.
// src: RTTI / vtable symbols in the executable; the base copy ctor is FUN_1418bb5a0.

class hkbNode {
public:
    virtual void nodeVirtual();
protected:
    hkbNode(const hkbNode& other);
    unsigned char _nodeReserved[0x28];
    uint64_t m_nodeFlags;
    unsigned char _nodeTail[0x18];
};

class hkbModifier : public hkbNode {
public:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enabled(other.m_enabled) {}
protected:
    unsigned char m_enabled;
    unsigned char _modReserved[7];
};

struct RefCountedObject {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void releaseRef();
    vu16 m_count;
    uint16_t m_flags;
};

struct SmartPtr {
    RefCountedObject* m_ptr;
};

class BSPassByTargetTriggerModifier : public hkbModifier {
protected:
    BSPassByTargetTriggerModifier(const BSPassByTargetTriggerModifier& other);
private:
    unsigned char _pad58[8];
    __m128 m_vec60;
    uint32_t m_dword70;
    unsigned char _pad74[12];
    __m128 m_vec80;
    uint32_t m_dword90;
    unsigned char _pad94[4];
    SmartPtr m_ptr98;
    unsigned char m_byteA0;
};

BSPassByTargetTriggerModifier::BSPassByTargetTriggerModifier(const BSPassByTargetTriggerModifier& other)
    : hkbModifier(other)
{
    m_vec60 = other.m_vec60;
    m_dword70 = other.m_dword70;
    m_vec80 = other.m_vec80;
    m_dword90 = other.m_dword90;
    m_ptr98.m_ptr = 0;

    RefCountedObject* src = other.m_ptr98.m_ptr;
    if (src && src->m_flags != 0) {
        for (;;) {
            uint32_t oldVal = *(vlong*)&src->m_count;
            uint32_t newVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xffffu);
            if (_InterlockedCompareExchange((vlong*)&src->m_count, (long)newVal, (long)oldVal) == (long)oldVal)
                break;
        }
    }
    RefCountedObject* dst = m_ptr98.m_ptr;
    if (dst && dst->m_flags) {
        for (;;) {
            uint32_t oldVal = *(vlong*)&dst->m_count;
            uint32_t newVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xffffu);
            if (_InterlockedCompareExchange((vlong*)&dst->m_count, (long)newVal, (long)oldVal) == (long)oldVal) {
                if ((uint16_t)newVal == 0)
                    dst->releaseRef();
                break;
            }
        }
    }
    m_ptr98.m_ptr = src;

    m_byteA0 = other.m_byteA0;
    m_nodeFlags |= 1;
}
}   // namespace f4m_141f71a20

// @f4 0x141f71b30
namespace f4m_141f71b30 {
class Shared_141f71b30
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((uint16_t)desired == 0)
				Destroy();
		}
	}
};

struct Holder_141f71b30
{
	char pad00[0x98];
	Shared_141f71b30* shared;   // 0x98
};

void FUN_14171ccb0(Holder_141f71b30* self) throw();

void FUN_141f71b30(Holder_141f71b30* self)
{
	Shared_141f71b30* s = self->shared;
	if (s)
		s->Release();
	self->shared = 0;
	FUN_14171ccb0(self);
}
}   // namespace f4m_141f71b30

// @f4 0x141f71b90
namespace f4m_141f71b90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f71b90(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f71b90

// @f4 0x141f71bc0
namespace f4m_141f71bc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f71bc0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f71bc0

// @f4 0x141f71d50
namespace f4m_141f71d50 {
class __declspec(novtable) hkbModifier {
public:
    __forceinline explicit hkbModifier(uint32_t type) {
        FUN_1418bb520(type);
        enable = true;
    }
    virtual ~hkbModifier();

    void FUN_1418bb520(uint32_t type);

    uint8_t unk08[0x28];
    uint64_t flags;
    uint8_t unk38[0x18];
    bool enable;
    uint8_t pad51[7];
};

struct ContactListenerState {
    __forceinline ContactListenerState() : contactEvent(0xffffffff), bones(0), payload(0), throwEvent(false) {}

    uint32_t contactEvent;
    uint32_t pad04;
    void* bones;
    void* payload;
    bool throwEvent;
};

class BSRagdollContactListenerModifier : public hkbModifier {
public:
    __forceinline BSRagdollContactListenerModifier() : hkbModifier(0x77) {
        flags |= 2;
    }
    virtual ~BSRagdollContactListenerModifier();

    BSRagdollContactListenerModifier* FUN_141f71d50();

    ContactListenerState state;
};

// Constructs the modifier in place.
BSRagdollContactListenerModifier* BSRagdollContactListenerModifier::FUN_141f71d50() {
    this->BSRagdollContactListenerModifier::BSRagdollContactListenerModifier();
    return this;
}
}   // namespace f4m_141f71d50

// @f4 0x141f71da0
namespace f4m_141f71da0 {
// BSRagdollContactListenerModifier vtable.  src: RTTI (??_7BSRagdollContactListenerModifier@@6B@)
extern "C" char DAT_142ea61e8[];

// The base node constructor.  src: traced callee
extern "C" void FUN_1418bb890(void* self, int nArg);

// The constructor argument record.  src: reasoned name
struct ModifierInit {
    int m_nValue;   // +0x00
};

// The ragdoll contact listener modifier.  src: RTTI (BSRagdollContactListenerModifier)
struct BSRagdollContactListenerModifier {
    void* m_pVTable;              // +0x00
    uint8_t m_pad08[0x28];
    volatile uint64_t m_uFlags30; // +0x30
    uint8_t m_pad38[0x0b];
    uint8_t m_ucField43;          // +0x43
    uint8_t m_pad44[0x2c];
    uint8_t m_ucField70;          // +0x70
};

// Initialises the modifier.  src: RTTI (BSRagdollContactListenerModifier)
BSRagdollContactListenerModifier* FUN_141f71da0(
    BSRagdollContactListenerModifier* self, ModifierInit arg)
{
    FUN_1418bb890(self, arg.m_nValue);

    self->m_pVTable = DAT_142ea61e8;
    self->m_ucField70 = 0;
    self->m_uFlags30 |= 2;

    if (arg.m_nValue)
        self->m_ucField43 = 0x77;

    return self;
}
}   // namespace f4m_141f71da0

// @f4 0x141f71de0
namespace f4m_141f71de0 {
class Shared_141f71de0
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((desired & 0xffff) == 0)
				Destroy();
		}
	}
};


class hkBase_FUN_14171ccb0
{
public:
    virtual ~hkBase_FUN_14171ccb0() throw();

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
    char pad10[0x50];
};

// src: RTTI
class BSRagdollContactListenerModifier : public hkBase_FUN_14171ccb0
{
public:
    virtual ~BSRagdollContactListenerModifier() throw();

    Shared_141f71de0* shared60;     // 0x60
    Shared_141f71de0* shared68;     // 0x68
};

BSRagdollContactListenerModifier::~BSRagdollContactListenerModifier() throw()
{
    Shared_141f71de0** p = &shared68;
    if (*p)
        (*p)->Release();
    *p = 0;
    p = &shared60;
    if (*p)
        (*p)->Release();
    *p = 0;
}
}   // namespace f4m_141f71de0

// @f4 0x141f71eb0
namespace f4m_141f71eb0 {
struct Visitor_141f71eb0 {
    virtual void Visit(void* object);
};

struct Listener_141f71eb0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Accept(Visitor_141f71eb0* visitor);
};

// src: RTTI (slot 4 of BSRagdollContactListenerModifier's vtable); the function's name is not known. Lets the visitor
// visit the modifier, then hands it to the modifier's listener (+0x68) when there is one.
void FUN_141f71eb0(char* object, Visitor_141f71eb0* visitor)
{
    visitor->Visit(object);
    Listener_141f71eb0* listener = *reinterpret_cast<Listener_141f71eb0**>(object + 0x68);
    if (listener) {
        listener->Accept(visitor);
    }
}
}   // namespace f4m_141f71eb0

// @f4 0x141f71ef0
namespace f4m_141f71ef0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f723a0(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f71ef0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x78);
    return mem ? FUN_141f723a0(mem, arg) : 0;
}
}   // namespace f4m_141f71ef0

// @f4 0x141f71f40
namespace f4m_141f71f40 {
void FUN_141739930(void*, void*, unsigned char);

void FUN_141f71f40(void* apArg1, void* apArg2)
{
    FUN_141739930(apArg2, apArg1, 1);
}
}   // namespace f4m_141f71f40

// @f4 0x141f71f60
namespace f4m_141f71f60 {
void FUN_141739930(void*, void*, int);

void FUN_141f71f60(void* apArg1, void* apArg2)
{
    FUN_141739930(apArg2, apArg1, 0);
}
}   // namespace f4m_141f71f60
