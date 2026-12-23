// src/f4staging/f4blk_141a80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a8b000
namespace f4m_141a8b000 {
struct Object;
struct Object2;
struct StackObj60;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    uint8_t pad1c[0xb4];
    unsigned char md0;
    uint8_t padd1[0x1b];
    int mec;
    uint8_t padf0[0x30];
    float m120;
};

struct Object2
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj60
{
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7140(void*, void*, void*, int, int);
void FUN_141a8b100(Object*, void*, float, void*);
void FUN_141a8b3d0(void*, float, void*, int, Object2*);

void FUN_141a8b000(Object* apArg1, float apArg2, Object2* apArg3)
{
    StackObj60 tmp;
    int value = apArg1->m18;
    int count = 0;
    __int64 offset = 0;
    (&apArg3->m8)[0] = value;
    (&apArg3->m8)[0] = value;
    if (value > 0)
    {
        __int64 r14v = 0;
        do
        {
            FUN_141a8b100(apArg1, (uint8_t*)apArg1->m10 + r14v, apArg2, (uint8_t*)apArg3->m0 + r14v);
            FUN_141a8b3d0(&tmp, apArg1->m120, &apArg1->md0, count, apArg3);
            count = count + 1;
            r14v = r14v + 0x40;
        } while (count < value);
        offset = r14v;
    }
    if (((int)((apArg3->mc & 0x3fffffff) - apArg3->m8)) < apArg1->mec && ((int)(apArg3->mc & 0x3fffffff)) < ((int)(apArg1->mec + apArg3->m8)))
    {
        FUN_1414d7140(&tmp, DAT_14382a4d0, apArg3, (((int)(apArg1->mec + apArg3->m8)) < ((int)((apArg3->mc & 0x3fffffff) + (apArg3->mc & 0x3fffffff))) ? (apArg3->mc & 0x3fffffff) + (apArg3->mc & 0x3fffffff) : apArg1->mec + apArg3->m8), 0x40);
    }
}
}   // namespace f4m_141a8b000

// @f4 0x141a8b3d0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141a8b3d0 {
// src: Havok reciprocal square root constants
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: Havok surface constraint layout and member roles
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_dynamicFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    int m_priority;
};

class hknpCharacterProxyInternals
{
public:
    static hkBool addMaxSlopePlane(float maxSlopeCos, const hkVector4f& up, int index,
                                  hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>& constraints);
};

// src: PC_PDB_2019 0x141a8b3d0
hkBool hknpCharacterProxyInternals::addMaxSlopePlane(
    float maxSlopeCos, const hkVector4f& up, int index,
    hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>& constraints)
{
    const hkSimdFloat32 slopeCos = constraints[index].m_plane.dot<3>(up);
    const hkSimdFloat32 maxCos = hkSimdFloat32::fromFloat(maxSlopeCos);
    const hkSimdFloat32 minCos = hkSimdFloat32::fromFloat(0.01f);
    const hkVector4fComparison belowMax = slopeCos.less(maxCos);
    const hkVector4fComparison aboveMin = slopeCos.greater(minCos);
    hkVector4fComparison needsSlopePlane;
    needsSlopePlane.setAnd(aboveMin, belowMax);
    if (needsSlopePlane.anyIsSet())
    {
        hkSurfaceConstraintInfo& slopeConstraint = constraints.expandOne();
        slopeConstraint = constraints[index];
        slopeConstraint.m_plane.subMul(up, slopeCos);
        slopeConstraint.m_plane.normalize<3>();
        return true;
    }

    return false;
}
}   // namespace f4m_141a8b3d0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141a8b930
namespace f4m_141a8b930 {
// src: PC_PDB_2019 0x141a8b930

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int DAT_145b02960;

class Contact {
public:
    char m_pad[64];
};

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;

protected:
    void* allocateFromNewSlab(int nbytes);

    friend Contact* FUN_141a8b930(int n, char const* what);
};

Contact* FUN_141a8b930(int n, char const* what) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = n * static_cast<int>(sizeof(Contact));
    int aligned = (bytes + 0x7f) & ~0x7f;
    char* pointer = allocator->m_current;
    char* newPointer = pointer + aligned;
    if (aligned > allocator->m_maxSize || newPointer > allocator->m_end)
        return static_cast<Contact*>(allocator->allocateFromNewSlab(aligned));
    allocator->m_current = newPointer;
    return reinterpret_cast<Contact*>(pointer);
}
}   // namespace f4m_141a8b930

// @f4 0x141a8b980
namespace f4m_141a8b980 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_141a8b980 {
    char bytes[0x40];
};

// src: PC_PDB_2019 0x141a8b980 (hkDeallocateStack<hknpCharacterProxy::Contact>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void FUN_141a8b980(Element_141a8b980* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_141a8b980) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_141a8b980

// @f4 0x141a8ba70
namespace f4m_141a8ba70 {
// src: placeholder name for hkLocalArray destructor FUN_141a8ba70 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141a8ba70 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141a8ba70();
};
hkLocalArrayStub_141a8ba70::~hkLocalArrayStub_141a8ba70()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 6) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 6));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a8ba70

// @f4 0x141a8bbb0
namespace f4m_141a8bbb0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a8bbb0 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a8bbb0
template <>
hkResult hkArrayBase<Elem_141a8bbb0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a8bbb0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a8bbb0

// @f4 0x141a8bc00
namespace f4m_141a8bc00 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a8bc00 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a8bc00
template <>
void hkArrayBase<Elem_141a8bc00>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a8bc00)));
    }
    m_size = n;
}
}   // namespace f4m_141a8bc00

// @f4 0x141a8bcc0
namespace f4m_141a8bcc0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141a8bcc0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141a8bcc0 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141a8bcc0
template <>
hkResult hkArray<Elem_141a8bcc0, Alloc_141a8bcc0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141a8bcc0::get(), this, newCap, static_cast<int>(sizeof(Elem_141a8bcc0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a8bcc0

// @f4 0x141a8bd60
namespace f4m_141a8bd60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141a8bd60 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141a8bd60 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141a8bd60
template <>
void hkArray<Elem_141a8bd60, Alloc_141a8bd60>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141a8bd60::get(), this, newCap, static_cast<int>(sizeof(Elem_141a8bd60)));
    }
    m_size = n;
}
}   // namespace f4m_141a8bd60

// @f4 0x141a8bde0
namespace f4m_141a8bde0 {
// src: reasoned 0x141a8bde0
class hkMemoryAllocator;
class hkContainerHeapAllocator_x;
struct hkArrayUtil { static void _reserveMore(hkMemoryAllocator& a, void* arr, int elemSize); };
extern hkMemoryAllocator DAT_14382a4d0;
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    long m_refDword;
    void addReference() {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
};
class hknpCharacterProxy;
class hknpCharacterProxyListener : public hkReferencedObject {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void onAdded(hknpCharacterProxy* proxy);
};
struct hkArrayL {
    hknpCharacterProxyListener** data;
    int size;
    int capAndFlags;
};
class hknpCharacterProxy {
public:
    char pad[0x100];
    hkArrayL m_listeners;
};
void FUN_141a8bde0(hknpCharacterProxy* self, hknpCharacterProxyListener* listener)
{
    hkArrayL* a = &self->m_listeners;
    if (a->size == (a->capAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, a, 8);
    a->data[a->size++] = listener;
    listener->addReference();
    listener->onAdded(self);
}
}   // namespace f4m_141a8bde0

// @f4 0x141a8be80
namespace f4m_141a8be80 {
// src: PC_PDB_2019 0x141a8be80
class __declspec(novtable) hkReferencedObject
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void deleteThisReferencedObject() const throw(); // slot 3

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            do
            {
                old = m_countAndSize;
            } while (_InterlockedCompareExchange(&m_countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&m_countAndSize, updated, old) != old);
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize; // +0x08
        struct
        {
            unsigned short m_referenceCount;  // +0x08
            unsigned short m_memSize;         // +0x0a
        };
    };
};

template <class T> __forceinline void hkMemUtil_memCpyOneAligned(void* dst, const void* src)
{
    for (int i = 0; i < (int)(sizeof(T) / 8); i++)
        ((unsigned __int64*)dst)[i] = ((const unsigned __int64*)src)[i];
}

template <class T> class hkArray
{
public:
    int indexOf(const T& t, int start = 0, int end = -1) const
    {
        if (end < 0)
            end = m_size;
        for (int i = start; i < end; ++i)
        {
            if (m_data[i] == t)
                return i;
        }
        return -1;
    }
    void removeAt(int index)
    {
        m_size--;
        if (m_size != index)
            hkMemUtil_memCpyOneAligned<T>(m_data + index, m_data + m_size);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpCharacterProxyListener : public hkReferencedObject {};

class hknpCharacterProxy : public hkReferencedObject
{
public:
    void removeListener(hknpCharacterProxyListener* listener);
    char pad10[0x100 - 0x10];
    hkArray<hknpCharacterProxyListener*> m_listeners; // +0x100
};

void hknpCharacterProxy::removeListener(hknpCharacterProxyListener* listener)
{
    int i = m_listeners.indexOf(listener);
    m_listeners.removeAt(i);
    listener->removeReference();
}
}   // namespace f4m_141a8be80

// @f4 0x141a8bf20
namespace f4m_141a8bf20 {
class Child_141a8bf20;

struct Parent_141a8bf20
{
    uint8_t unk00[0x100];
    Child_141a8bf20** children;
    uint32_t childCount;
};

class Child_141a8bf20
{
public:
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
    virtual void unk50(Parent_141a8bf20* parent);
};

void FUN_141a8bf20(Parent_141a8bf20* parent)
{
    uint32_t count = parent->childCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        Child_141a8bf20* child = parent->children[index];
        child->unk50(parent);
    }
}
}   // namespace f4m_141a8bf20

// @f4 0x141a8bf70
namespace f4m_141a8bf70 {
class Listener_141a8bf70
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* owner, void* arg);
};

struct ListenerOwner_141a8bf70
{
    uint8_t unk000[0x100];
    Listener_141a8bf70** listeners;   
    uint32_t count;         
};

void FUN_141a8bf70(ListenerOwner_141a8bf70* owner, void* arg)
{
    uint32_t count = owner->count;
    if (count == 0)
        return;

    for (int i = (int)(count - 1); i >= 0; --i)
    {
        Listener_141a8bf70* listener = owner->listeners[i];
        listener->unk28(owner, arg);
    }
}
}   // namespace f4m_141a8bf70

// @f4 0x141a8bfe0
namespace f4m_141a8bfe0 {
struct hknpCharacterProxyListener {
    void* vtable;
};

struct hknpCharacterProxy {
    struct Contact {
        char pad_0[64];
    };
    char pad_0[0x100];
    hknpCharacterProxyListener** m_listeners;
    int m_listener_count;
};

struct hknpCharacterProxyInternals : hknpCharacterProxy {
    void fireContactRemoved(const hknpCharacterProxy::Contact& contact) const; // src: PC_PDB_2019 0x141a8bfe0
};

void hknpCharacterProxyInternals::fireContactRemoved(const hknpCharacterProxy::Contact& contact) const {
    int size = this->m_listener_count;
    if (size != 0) {
        for (__int64 i = size - 1; i >= 0; --i) {
            hknpCharacterProxyListener* listener = this->m_listeners[i];
            void** vtbl = (void**)listener->vtable;
            ((void(*)(hknpCharacterProxyListener*, const hknpCharacterProxyInternals*, const hknpCharacterProxy::Contact*))vtbl[0x30 / 8])(listener, this, &contact);
        }
    }
}
}   // namespace f4m_141a8bfe0
