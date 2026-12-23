// src/f4staging/f4blk_141760000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141769020
namespace f4m_141769020 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769020)

struct hkMemoryAllocator_141769020 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141769020 {
    uint64_t f[18];
};

template <typename T>
struct hkArray_141769020 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141769020() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141769020*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141769020<Elem_141769020>;
}   // namespace f4m_141769020

// @f4 0x141769080
namespace f4m_141769080 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769080)

struct hkMemoryAllocator_141769080 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141769080 {
    uint64_t f[18];
};

template <typename T>
struct hkArray_141769080 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141769080() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141769080*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141769080<Elem_141769080>;
}   // namespace f4m_141769080

// @f4 0x141769120
namespace f4m_141769120 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

class hkSimdFloat32
{
public:
	uint8_t raw[16];
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141769120
template <>
void hkArrayBase<hkSimdFloat32>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkSimdFloat32));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141769120

// @f4 0x141769180
namespace f4m_141769180 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Copy-constructs n elements (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

struct hkMassProperties
{
    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141769180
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

template void hkArrayBase<hkMassElement>::_pushBack(hkMemoryAllocator& alloc, const hkMassElement& t);
}   // namespace f4m_141769180

// @f4 0x141769220
namespace f4m_141769220 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkSimdFloat32 { public: __m128 m_real; };

// src: PC_PDB_2019 0x141769220
template <>
hkResult hkArrayBase<hkSimdFloat32>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkSimdFloat32));
    }
    return hkResult(0);
}
}   // namespace f4m_141769220

// @f4 0x1417692e0
namespace f4m_1417692e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417692e0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417692e0
template <>
void hkArrayBase<Elem_1417692e0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417692e0)));
    }
    m_size = n;
}
}   // namespace f4m_1417692e0

// @f4 0x141769340
namespace f4m_141769340 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141769340 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141769340
template <>
void hkArrayBase<Elem_141769340>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141769340)));
    }
    m_size = n;
}
}   // namespace f4m_141769340

// @f4 0x141769490
namespace f4m_141769490 {
// src: PC_PDB_2019 0x140060630 (twin 0x141769490)

struct hkMemoryAllocator_141769490 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141769490 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141769490 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141769490*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141769490<Elem_141769490>;
}   // namespace f4m_141769490

// @f4 0x141769560
namespace f4m_141769560 {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void*, Object*, int);

void FUN_141769560(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 0x90);
    }

    __int64 index = (__int64)apArg1->m8 * 144;
    void* target = (uint8_t*)apArg1->m0 + index;

    if (target != 0)
    {
        const __m128* src = (const __m128*)apArg2;
        _mm_store_ps((float*)target, src[0]);
        _mm_store_ps((float*)((uint8_t*)target + 0x10), src[1]);
        _mm_store_ps((float*)((uint8_t*)target + 0x20), src[2]);
        _mm_store_ps((float*)((uint8_t*)target + 0x30), src[3]);
        _mm_store_ps((float*)((uint8_t*)target + 0x40), src[4]);
        _mm_store_ps((float*)((uint8_t*)target + 0x50), src[5]);
        _mm_store_ps((float*)((uint8_t*)target + 0x60), src[6]);
        _mm_store_ps((float*)((uint8_t*)target + 0x70), src[7]);
        _mm_store_ps((float*)((uint8_t*)target + 0x80), src[8]);
    }

    ++apArg1->m8;
}
}   // namespace f4m_141769560

// @f4 0x141769610
namespace f4m_141769610 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141769610 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141769610 {
    uint8_t unk00[16];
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

// src: PC_PDB_2019 0x141769610
template <>
void hkArray<Elem_141769610, Alloc_141769610>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141769610::get(), this, newCap, static_cast<int>(sizeof(Elem_141769610)));
    }
    m_size = n;
}
}   // namespace f4m_141769610

// @f4 0x141769670
namespace f4m_141769670 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141769670 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141769670 {
    uint8_t unk00[16];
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

// src: PC_PDB_2019 0x141769670
template <>
void hkArray<Elem_141769670, Alloc_141769670>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141769670::get(), this, newCap, static_cast<int>(sizeof(Elem_141769670)));
    }
    m_size = n;
}
}   // namespace f4m_141769670

// @f4 0x1417696d0
namespace f4m_1417696d0 {
// src: PC_PDB_2019 0x1417696d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkSecondaryCommandDispatcher
{
public:
    hkSecondaryCommandDispatcher() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkSecondaryCommandDispatcher();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkBlockStream_hkCommand_Writer
{
    hkBlockStream_hkCommand_Writer() : unk00(0) {}

    uint64_t unk00;   // 00
    uint8_t pad08[0x20];
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    hkBlockStreamCommandWriter();

    hkBlockStream_hkCommand_Writer m_writer;   // 10 hkBlockStream<hkCommand>::Writer
};

hkBlockStreamCommandWriter::hkBlockStreamCommandWriter()
    : m_writer()
{
}
}   // namespace f4m_1417696d0

// @f4 0x141769700
namespace f4m_141769700 {
struct Object;
struct hkBlockStreamCommandWriter;
struct Object3;
struct Object4;

struct Object
{
    unsigned short m0;
};

struct hkBlockStreamCommandWriter
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    int m10;
    int m14;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

void* FUN_14175e7b0(Object3*, Object*);

void FUN_141769700(hkBlockStreamCommandWriter* apThis, Object* command)
{
    Object3* sub = (Object3*)&apThis->m10;
    void* value5;
    int value6;
    if (((int)(sub->m10 + (&command->m0)[0])) <= 0xfe0)
    {
        value5 = (uint8_t*)&sub->m8->m20 + (__int64)sub->m10;
        value6 = command->m0;
    }
    else
    {
        int value2 = command->m0;
        void* result = FUN_14175e7b0(sub, command);
        value5 = result;
        value6 = value2;
    }
    if ((value6 >> 2) > 0)
    {
        Object* cur = command;
        __int64 base = (uint8_t*)value5 - (uint8_t*)command;
        unsigned __int64 cur2 = (unsigned int)(value6 >> 2);
        do
        {
            (*(int*)((uint8_t*)cur + 4 + base + -0x4)) = (*(int*)&cur->m0);
            cur = (Object*)((uint8_t*)cur + 4);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    sub->m10 += value6;
    ++sub->m14;
}
}   // namespace f4m_141769700

// @f4 0x141769780
namespace f4m_141769780 {
struct Object;
struct hkBlockStreamCommandWriter;
struct Object3;
struct Object4;

struct Object
{
    unsigned short m0;
};

struct hkBlockStreamCommandWriter
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    int m10;
    int m14;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

void* FUN_14175e7b0(Object3*, Object*);

void FUN_141769780(hkBlockStreamCommandWriter* apThis, Object* command)
{
    Object3* sub = (Object3*)&apThis->m10;
    void* value5;
    int value6;
    if (((int)(sub->m10 + (&command->m0)[0])) <= 0xfe0)
    {
        value5 = (uint8_t*)&sub->m8->m20 + (__int64)sub->m10;
        value6 = command->m0;
    }
    else
    {
        int value2 = command->m0;
        void* result = FUN_14175e7b0(sub, command);
        value5 = result;
        value6 = value2;
    }
    if ((value6 >> 2) > 0)
    {
        Object* cur = command;
        __int64 base = (uint8_t*)value5 - (uint8_t*)command;
        unsigned __int64 cur2 = (unsigned int)(value6 >> 2);
        do
        {
            (*(int*)((uint8_t*)cur + 4 + base + -0x4)) = (*(int*)&cur->m0);
            cur = (Object*)((uint8_t*)cur + 4);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    sub->m10 += value6;
    ++sub->m14;
}
}   // namespace f4m_141769780

// @f4 0x141769950
namespace f4m_141769950 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141769950 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_141769950& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// src: reasoned name (stores a reference-counted pointer at an index)
void SetHavokReference_141769950(hkRefPtr_141769950* references, int index, hkReferencedObject* pointer)
{
    references[index] = pointer;
}
}   // namespace f4m_141769950

// @f4 0x1417699f0
namespace f4m_1417699f0 {
// src: reasoned; a message whose byte at +3 selects the handler
struct Message_1417699f0 {
    unsigned char unk00[3];
    unsigned char kind;  // 03
};

class Handler_1417699f0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(const Message_1417699f0* message);
};

struct Dispatcher_1417699f0 {
    Handler_1417699f0* handlers[1];
};

// src: reasoned; passes the message to slot 4 of the handler its kind selects. Name unknown.
void* FUN_1417699f0(const Dispatcher_1417699f0* dispatcher, const Message_1417699f0* message)
{
    return dispatcher->handlers[message->kind]->Slot04(message);
}
}   // namespace f4m_1417699f0

// @f4 0x141769a10
namespace f4m_141769a10 {
// src: reasoned; a message whose byte at +3 selects the handler
struct Message_141769a10 {
    unsigned char unk00[3];
    unsigned char kind;  // 03
};

class Handler_141769a10 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(const Message_141769a10* message);
    virtual void* Slot05(const Message_141769a10* message);
};

struct Dispatcher_141769a10 {
    Handler_141769a10* handlers[1];
};

// src: reasoned; passes the message to slot 5 of the handler its kind selects. Name unknown.
void* FUN_141769a10(const Dispatcher_141769a10* dispatcher, const Message_141769a10* message)
{
    return dispatcher->handlers[message->kind]->Slot05(message);
}
}   // namespace f4m_141769a10

// @f4 0x141769a20
namespace f4m_141769a20 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142dc4688[];

Object* FUN_141769a20(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142dc4688;
	return apThis;
}
}   // namespace f4m_141769a20

// @f4 0x141769a40
namespace f4m_141769a40 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_141769a40(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_141769a40

// @f4 0x141769a50
namespace f4m_141769a50 {
struct C141769a50 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142c4a7c0;

void FUN_141769a50(C141769a50* self)
{
    self->vptr = &DAT_142c4a7c0;
}
}   // namespace f4m_141769a50

// @f4 0x141769a60
namespace f4m_141769a60 {
// Does nothing (an empty override or callback).
void FUN_141769a60()
{
}
}   // namespace f4m_141769a60

// @f4 0x141769a70
namespace f4m_141769a70 {
// src: RTTI
class hkBaseObject
{
public:
    hkBaseObject() {}
    virtual ~hkBaseObject();

    void FUN_141769a70();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void hkBaseObject::FUN_141769a70()
{
    this->hkBaseObject::hkBaseObject();
}
}   // namespace f4m_141769a70

// @f4 0x141769a80
namespace f4m_141769a80 {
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
void FUN_141769a80(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141769a80

// @f4 0x141769af0
namespace f4m_141769af0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI ErrorCommandDispatcher; REASONED destroys the object and conditionally releases its storage.
void* DeleteErrorCommandDispatcher(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141769af0

// @f4 0x141769b50
namespace f4m_141769b50 {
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

hkObj* target_141769b50(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141769b50

// @f4 0x141769bb0
namespace f4m_141769bb0 {
class ErrorCommandDispatcher;

void FUN_141769bb0(ErrorCommandDispatcher*)
{
}
}   // namespace f4m_141769bb0

// @f4 0x141769bc0
namespace f4m_141769bc0 {
class ErrorCommandDispatcher;

void FUN_141769bc0(ErrorCommandDispatcher*)
{
}
}   // namespace f4m_141769bc0

// @f4 0x141769bd0
namespace f4m_141769bd0 {
void* FUN_14175e7b0(void* buffer, int size);

struct Buffer_141769bd0 {
    void* unk00;      // 00
    char* data;       // 08
    int used;         // 10
};

// src: reasoned; the next free spot in the inline 0xfe0-byte block, or FUN_14175e7b0 when it would overflow. Name unknown.
void* FUN_141769bd0(Buffer_141769bd0* buffer, int size)
{
    long long used = buffer->used;
    if ((int)used + size <= 0xfe0) {
        return buffer->data + 0x20 + used;
    }
    return FUN_14175e7b0(buffer, size);
}
}   // namespace f4m_141769bd0

// @f4 0x141769bf0
namespace f4m_141769bf0 {
struct LocalizationRecord_141769bf0
{
    uint32_t unk00;           
    uint16_t unk04;           
    uint16_t unk06;           
    uint32_t unk08;           
    uint32_t unk0c;           
    uint64_t unk10[2];        
    uint64_t unk20[2];        
};

extern void* DAT_145b07bc8;
extern uint32_t DAT_145b07bd0;

void FUN_1418e7f10(void* table, uint64_t* first, uint64_t* second,
                   uint32_t value, uint32_t flags, uint32_t fallback);

void FUN_141769bf0(void* unused, LocalizationRecord_141769bf0* record)
{
    if (record->unk04 == 0) {
        FUN_1418e7f10(DAT_145b07bc8, record->unk10, record->unk20,
                      record->unk08, 0, DAT_145b07bd0);
    }
}
}   // namespace f4m_141769bf0

// @f4 0x141769c40
namespace f4m_141769c40 {
// Havok 2014.1 hkColor.h
class hkColor
{
public:
    typedef hkUint32 Argb;
};

// Havok 2014.1 hkCommandStream.h
class hkCommand
{
public:
    enum PrimaryType
    {
        TYPE_DEBUG_DISPLAY,
        TYPE_PHYSICS_API,
        TYPE_PHYSICS_INTERNAL,
        TYPE_PHYSICS_EVENTS,
        TYPE_DESTRUCTION_API,
        TYPE_DESTRUCTION_INTERNAL,
        TYPE_DESTRUCTION_EVENTS,
        TYPE_MAX
    };

    hkUint16 m_sizePaddedTo16;
    hkUint8  m_filterBits;
    hkEnum<PrimaryType, hkUint8> m_primaryType;
    hkUint16 m_secondaryType;
};

class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
    virtual ~hkSecondaryCommandDispatcher() {}
    virtual void exec(const hkCommand& command) = 0;
    virtual void print(const hkCommand& command, hkOstream& stream) const {}
};

// Havok 2014.1 hkDebugCommands.h
class hkDebugCommand : public hkCommand
{
public:
    enum
    {
        CMD_DEBUG_LINE,
    };
};

struct hkEmptyDebugCommand : public hkDebugCommand
{
    __forceinline void printCommand(hkOstream& stream) const {}
};

template <int X> struct hkDebugCommandTypeDiscriminator { typedef hkEmptyDebugCommand CommandType; };

struct hkDebugLineCommand : public hkDebugCommand
{
    void printCommand(hkOstream& stream) const;

    hkColor::Argb m_color;
    hkVector4 m_start;
    hkVector4 m_end;
};
template <> struct hkDebugCommandTypeDiscriminator<hkDebugCommand::CMD_DEBUG_LINE> { typedef hkDebugLineCommand CommandType; };

class hkDebugCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    virtual void exec(const hkCommand& command);
    virtual void print(const hkCommand& command, hkOstream& stream) const;
};

__forceinline void hkDebugLineCommand::printCommand(hkOstream& stream) const
{
    stream << "hkDebugLineCommand Start=" << m_start << " End=" << m_end << " Color=" << m_color;
}

// Prints a debug command by its secondary type.
// src: PC_PDB_2019 0x141769c40
void hkDebugCommandProcessor::print(const hkCommand& command, hkOstream& stream) const
{
    switch (command.m_secondaryType)
    {
        case 0: static_cast<const hkDebugCommandTypeDiscriminator<0>::CommandType&>(command).printCommand(stream); break;
        case 1: static_cast<const hkDebugCommandTypeDiscriminator<1>::CommandType&>(command).printCommand(stream); break;
        case 2: static_cast<const hkDebugCommandTypeDiscriminator<2>::CommandType&>(command).printCommand(stream); break;
        case 3: static_cast<const hkDebugCommandTypeDiscriminator<3>::CommandType&>(command).printCommand(stream); break;
        case 4: static_cast<const hkDebugCommandTypeDiscriminator<4>::CommandType&>(command).printCommand(stream); break;
        case 5: static_cast<const hkDebugCommandTypeDiscriminator<5>::CommandType&>(command).printCommand(stream); break;
        case 6: static_cast<const hkDebugCommandTypeDiscriminator<6>::CommandType&>(command).printCommand(stream); break;
        case 7: static_cast<const hkDebugCommandTypeDiscriminator<7>::CommandType&>(command).printCommand(stream); break;
        case 8: static_cast<const hkDebugCommandTypeDiscriminator<8>::CommandType&>(command).printCommand(stream); break;
    }
}
}   // namespace f4m_141769c40

// @f4 0x141769d30
namespace f4m_141769d30 {
class hkVector4f {
public:
    float m_quad[4];
};

class hkOstream {
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(const hkVector4f& v);
    hkOstream& operator<<(unsigned int val);
};

struct hkDebugCommand {
    uint64_t m_pad;
};

struct hkDebugLineCommand : hkDebugCommand {
    unsigned int m_color;
    uint32_t m_pad0C;
    hkVector4f m_start;
    hkVector4f m_end;

    void printCommand(hkOstream& out) const;
};

// src: PC_PDB_2019 0x141769d30
void hkDebugLineCommand::printCommand(hkOstream& out) const {
    out << "hkDebugLineCommand Start=" << m_start << " End=" << m_end << " Color=" << m_color;
}
}   // namespace f4m_141769d30

// @f4 0x141769dc0
namespace f4m_141769dc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc46f8[];

Object* FUN_141769dc0(Object* apArg1)
{
    apArg1->m0 = DAT_142dc46f8;
    return apArg1;
}
}   // namespace f4m_141769dc0

// @f4 0x141769de0
namespace f4m_141769de0 {
extern "C" {
extern uint8_t DAT_142dc4738[];
}

struct hknpBroadPhaseConfig
{
    struct Layer
    {
        uint32_t volatile m_collisionFilterInfo;
        uint8_t volatile m_enabled;
    };

    void* volatile vftable;
    uint32_t volatile m_memSizeAndFlags;
};

struct hknpDefaultBroadPhaseConfig : hknpBroadPhaseConfig
{
    Layer m_layers[4];

    hknpDefaultBroadPhaseConfig* FUN_141769de0();
};

hknpDefaultBroadPhaseConfig* hknpDefaultBroadPhaseConfig::FUN_141769de0()
{
    m_memSizeAndFlags = 0xffff0001u;
    vftable = (void*)DAT_142dc4738;
    m_layers[3].m_collisionFilterInfo = 1u;
    m_layers[3].m_enabled = (uint8_t)0;
    m_layers[0].m_collisionFilterInfo = 1u;
    m_layers[0].m_enabled = (uint8_t)1;
    m_layers[2].m_collisionFilterInfo = 1u;
    m_layers[2].m_enabled = (uint8_t)0;
    m_layers[1].m_collisionFilterInfo = 0u;
    hknpDefaultBroadPhaseConfig* result = this;
    m_layers[1].m_enabled = (uint8_t)1;
    return result;
}
}   // namespace f4m_141769de0

// @f4 0x141769e30
namespace f4m_141769e30 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141769dc0(ConstructedObject* object);

extern const char DAT_142dc4738;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141769e30(ConstructedObject* object)
{
    FUN_141769dc0(object);
    object->vtable = &DAT_142dc4738;
    return object;
}
}   // namespace f4m_141769e30

// @f4 0x141769e60
namespace f4m_141769e60 {
// Fixed result: always reports four.
int FUN_141769e60()
{
    return 4;
}
}   // namespace f4m_141769e60

// @f4 0x141769e70
namespace f4m_141769e70 {
uint64_t* FUN_141769e70(uint64_t* base, uint8_t index)
{
    return base + (uint64_t)index + 2;
}
}   // namespace f4m_141769e70

// @f4 0x141769e90
namespace f4m_141769e90 {
struct TableEntry_141769e90
{
    uint8_t unk00[0x40];                      
    uint32_t flags;                           
    uint8_t unk44[0x4c];                      
};

void FUN_141769e90(void* context, const uint32_t* indices, int32_t count, const TableEntry_141769e90* table, uint8_t* output)
{
    for (int64_t i = 0; i < count; ++i)
    {
        uint32_t index = *indices;
        uint32_t flags = table[index].flags;
        if (flags & 0x100)
            *output = 1;
        else if (flags & 8)
            *output = 0;
        else
            *output = static_cast<uint8_t>((flags & 1) | 2);
        ++indices;
        ++output;
    }
}
}   // namespace f4m_141769e90

// @f4 0x141769ee0
namespace f4m_141769ee0 {
// src: PC_PDB_2019 0x141769ee0  hknpBroadPhaseConfig::Layer::Layer()
struct FUN_141769ee0
{
    FUN_141769ee0();
};

FUN_141769ee0::FUN_141769ee0()
{
}
}   // namespace f4m_141769ee0

// @f4 0x141769ef0
namespace f4m_141769ef0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142dc46f8[];

Object* FUN_141769ef0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc46f8;
    return apArg1;
}
}   // namespace f4m_141769ef0

// @f4 0x141769f10
namespace f4m_141769f10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141769f10(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141769f10

// @f4 0x141769f20
namespace f4m_141769f20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141769f20(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141769f20

// @f4 0x141769f30
namespace f4m_141769f30 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;

class hkReferencedObject
{
public:
	virtual void Unk00();
	uint16_t m_referenceCount;   // 08
	uint16_t m_memSizeAndFlags;  // 0A
};

class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
	static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141769f30
void hknpBroadPhaseConfig::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
	router->heap->blockFree(p, numBytes);
}
}   // namespace f4m_141769f30

// @f4 0x141769f80
namespace f4m_141769f80 {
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

void FUN_141769f80(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141769f80

// @f4 0x141769fd0
namespace f4m_141769fd0 {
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

hkObj* target_141769fd0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141769fd0
