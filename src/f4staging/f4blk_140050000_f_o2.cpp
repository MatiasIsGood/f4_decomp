// src/f4staging/f4blk_140050000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <math.h>
#include <cstdint>

// @f4 0x14005f020
namespace f4m_14005f020 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14005f020 {
public:
    void* vtbl;         // +0x00

    Cls14005f020* FUN_14005f020(int flags);
};

Cls14005f020* Cls14005f020::FUN_14005f020(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14005f020

// @f4 0x14005f080
namespace f4m_14005f080 {
extern uint8_t DAT_142c4cc98;
extern uint32_t DAT_145b02960;

struct Vtable_14005f080 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_14005f080 {
    uint8_t unk00[0x58];
    Vtable_14005f080* unk58;
};

struct Object_14005f080 {
    void* vtable;              
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c[0x24];
    uint8_t unk30[0x80];
    uint8_t unkB0[0x60];
};

void FUN_14005e9e0(void* object);
void FUN_14005e780(void* object);
void FUN_1414d8570(void* object);

Object_14005f080* FUN_14005f080(Object_14005f080* object, uint32_t flags)
{
    object->vtable = (void*)&DAT_142c4cc98;
    FUN_14005e9e0(object->unkB0);
    FUN_14005e780(object->unk30);
    FUN_1414d8570(object);

    if (flags & 1)
    {
        uint32_t size = 0x110;
        uint16_t stored = object->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsBlock_14005f080* tls = (TlsBlock_14005f080*)TlsGetValue(DAT_145b02960);
        Vtable_14005f080* vt = tls->unk58;
        vt->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_14005f080

// @f4 0x14005f1a0
namespace f4m_14005f1a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkpConstraintData)
class hkpConstraintData : public hkReferencedObject
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

// src: PC_PDB_2019 (hknpConstraintCinfo, Shared/Havok/CellHfCollision.cpp)
class hknpConstraintCinfo
{
public:
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    void* ScalarDeletingDestructor(unsigned int flags);

    hkRefPtr<hkpConstraintData> m_constraintData;  // 00
    hknpBodyId m_bodyA;                            // 08
    hknpBodyId m_bodyB;                            // 0c
    unsigned char m_flags;                         // 10
};

// src: PC_PDB_2019 0x14005f1a0 (hknpConstraintCinfo scalar deleting destructor)
void* hknpConstraintCinfo::ScalarDeletingDestructor(unsigned int flags)
{
    this->~hknpConstraintCinfo();
    if (flags & 1)
        operator delete(this, sizeof(hknpConstraintCinfo));
    return this;
}
}   // namespace f4m_14005f1a0

// @f4 0x14005f230
namespace f4m_14005f230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

// src: PC_PDB_2019 0x14005f230
void* target_14005f230(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x50);
    }
    return self;
}
}   // namespace f4m_14005f230

// @f4 0x14005f280
namespace f4m_14005f280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414db6d0(void* self);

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

// src: PC_PDB_2019 0x14005f280
hkObj* target_14005f280(hkObj* self, uint32_t flags) {
    FUN_1414db6d0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14005f280

// @f4 0x14005f300
namespace f4m_14005f300 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_14005f300(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_14005f300

// @f4 0x14005f340
namespace f4m_14005f340 {
extern "C" unsigned int FUN_141b10d80(void* self, void* functor, unsigned int n, unsigned int elem);
extern "C" char DAT_142c4a948;

struct Functor
{
    void* m_vtable;
    void* m_owner;
};

class BSTArray
{
public:
    unsigned int AddUninitialized();
    char m_pad[8];
    unsigned int m_size;
};

// src: PC_PDB_2019 0x14005f340
unsigned int BSTArray::AddUninitialized()
{
    unsigned int n = m_size;
    void* vt = &DAT_142c4a948;
    Functor f;
    f.m_vtable = vt;
    f.m_owner = this;
    return FUN_141b10d80((char*)this + 0x10, &f, n, 8);
}
}   // namespace f4m_14005f340

// @f4 0x14005f380
namespace f4m_14005f380 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b111f0(Object*);

void FUN_14005f380(Object* apArg1, unsigned char apArg2)
{
    Object2* value7 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value6 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b111f0(apArg1);
        }
        apArg1->m10 = 0;
        value7 = value6;
    }
}
}   // namespace f4m_14005f380

// @f4 0x14005f400
namespace f4m_14005f400 {
// src: PC_PDB_2019 0x14005f400

// The reference-counted base of every engine object. The second vtable slot
// frees the object once its last reference is gone.
class NiRefObject
{
public:
    virtual void Unused();     // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1

    long refCount;             // 0x08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};

class bhkNPCollisionObject;

// A pointer that keeps its target alive and releases it when the pointer dies.
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject; // 0x00
};

class bhkNPCollisionObject : public NiRefObject
{
};

// The engine's dynamic array: the heap block first, then the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;

    if (aiCount == 0)
        return;

    size_t remaining = aiCount;
    do
    {
        item->~T();
        ++item;
    } while (--remaining);
}

template class BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>;
}   // namespace f4m_14005f400

// @f4 0x14005f450
namespace f4m_14005f450 {
extern "C" float sinf(float angle);
extern "C" float cosf(float angle);

struct Quaternion_14005f450 {
    float w;             
    float x;             
    float y;             
    float z;             
};

void FUN_14005f450(Quaternion_14005f450* quaternion, float angle)
{
    float halfAngle = angle * 0.5f;
    quaternion->x = sinf(halfAngle);
    quaternion->w = cosf(halfAngle);
    quaternion->y = 0.0f;
    quaternion->z = 0.0f;
}
}   // namespace f4m_14005f450

// @f4 0x14005f580
namespace f4m_14005f580 {
// src: PC_PDB_2019 0x14005f580 (function name)
// src: PDB 1.10.155 (parameter names)
void NiSinCos(float fRadians, float& fSin, float& fCos)
{
    fSin = sinf(fRadians);
    fCos = cosf(fRadians);
}
}   // namespace f4m_14005f580

// @f4 0x14005f600
namespace f4m_14005f600 {
struct RefTarget_14005f600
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
    virtual void unk60();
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
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140(void* owner);

    long refCount;
    void* owner;
};

struct Owner_14005f600
{
    uint8_t unk000[0x100];
    RefTarget_14005f600* target;
};

void FUN_14005f600(Owner_14005f600* owner, RefTarget_14005f600* incoming)
{
    RefTarget_14005f600* previous = owner->target;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        owner->target = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }

    RefTarget_14005f600* target = owner->target;
    if (target != 0 && target->owner != owner)
        target->unk140(owner);
}
}   // namespace f4m_14005f600

// @f4 0x14005f660
namespace f4m_14005f660 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

class hkArrayBase
{
public:
    void FUN_14005f660(hkMemoryAllocator& allocator);

    uint16_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArrayBase::FUN_14005f660(hkMemoryAllocator& allocator)
{
    int32_t capacityAndFlags = _capacityAndFlags;
    _size = 0;
    if (capacityAndFlags >= 0)
    {
        int32_t byteCount = (capacityAndFlags & 0x3FFFFFFF) * sizeof(uint16_t);
        allocator.unknown020(_data, byteCount);
        _data = 0;
        _capacityAndFlags = 0x80000000;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_14005f660

// @f4 0x14005f6c0
namespace f4m_14005f6c0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14005f6c0)

struct hkMemoryAllocator_14005f6c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14005f6c0 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_14005f6c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14005f6c0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14005f6c0<Elem_14005f6c0>;
}   // namespace f4m_14005f6c0

// @f4 0x14005f720
namespace f4m_14005f720 {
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
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    __forceinline ~hkArray() {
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
struct hknpMinMaxQuadTree {
    struct MinMaxLevel {
        hkArray<uint32_t, hkContainerHeapAllocator> m_minMaxData;   // 00
        uint16_t m_xRes;   // 10
        uint16_t m_zRes;   // 12
        uint32_t m_pad14;
    };
};

// src: PC_PDB_2019 0x14005f720
template <>
void hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hknpMinMaxQuadTree::MinMaxLevel));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14005f720

// @f4 0x14005f8e0
namespace f4m_14005f8e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct hknpMotionCinfo
{
    uint8_t unknown000[0x70];
};

class hkArrayBase
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_14005f8e0(hkMemoryAllocator& allocator);

    hknpMotionCinfo* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArrayBase::FUN_14005f8e0(hkMemoryAllocator& allocator)
{
    int32_t capacity = _capacityAndFlags;
    _size = 0;
    if (capacity >= 0)
    {
        allocator.unknown020(_data, (capacity & kCapacityMask) * sizeof(hknpMotionCinfo));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace f4m_14005f8e0

// @f4 0x14005f940
namespace f4m_14005f940 {
struct hkReferencedObject_14005f940 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_14005f940 {
    const hkReferencedObject_14005f940* m_pntr;
    ~hkRefPtr_14005f940() {
        const hkReferencedObject_14005f940* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_14005f940 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_14005f940 {
    hkRefPtr_14005f940* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14005f940& alloc);
};

// src: PC_PDB_2019 0x14005f940
void hkArrayBase_14005f940::_clearAndDeallocate(hkMemoryAllocator_14005f940& alloc) {
    hkRefPtr_14005f940* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_14005f940();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_14005f940));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_14005f940

// @f4 0x14005fa10
namespace f4m_14005fa10 {
// src: PC_PDB_2019 0x14005fa10

// The Havok heap allocator interface. Only the block release entry (slot 4) is
// used here; the earlier slots belong to the allocator's own interface.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, int numBytes);
};

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue - 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);

        if ((unsigned short)newValue == 0)
            deleteThisReferencedObject();
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// A counted pointer to a Havok object; releasing it drops one reference.
template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr != 0)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// The constraint record an array holds: a counted constraint plus its ids.
class hknpConstraintCinfo
{
public:
    hkRefPtr<hkReferencedObject> m_constraint;   // 0x00
    unsigned int m_constraintId;                 // 0x08
    unsigned int m_bodyIdA;                      // 0x0c
    unsigned int m_bodyIdB;                      // 0x10
    unsigned int m_flags;                        // 0x14
};

// A growable array; the top bit of the capacity word marks storage it does not own.
template <typename T>
class hkArrayBase
{
public:
    // Destroys every element and releases the storage block.
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        T* data = m_data;
        int i = m_size - 1;
        for (; i >= 0; i--)
        {
            data[i].~T();
        }

        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            alloc.blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

template class hkArrayBase<hknpConstraintCinfo>;
}   // namespace f4m_14005fa10

// @f4 0x14005fae0
namespace f4m_14005fae0 {
// src: PC_PDB_2019 0x14005fae0

class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_stringAndFlag;
};

class hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* blockRealloc(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hknpMaterial
{
public:
    hkStringPtr m_name;         // 0x00
    unsigned int unk08;         // 0x08
    unsigned int unk0C;         // 0x0C
    unsigned int unk10;         // 0x10
    unsigned int unk14;         // 0x14
    unsigned int unk18;         // 0x18
    unsigned int unk1C;         // 0x1C
    unsigned int unk20;         // 0x20
    unsigned int unk24;         // 0x24
    unsigned int unk28;         // 0x28
    unsigned int unk2C;         // 0x2C
    unsigned int unk30;         // 0x30
    unsigned int unk34;         // 0x34
    unsigned int unk38;         // 0x38
    unsigned int unk3C;         // 0x3C
    unsigned int unk40;         // 0x40
    unsigned int unk44;         // 0x44
    unsigned int unk48;         // 0x48
    unsigned int unk4C;         // 0x4C
};

template <typename T>
class hkArrayBase;

template <>
class hkArrayBase<hknpMaterial>
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    hknpMaterial* m_data;       // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hkArrayBase<hknpMaterial>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hknpMaterial* data = m_data;
    int i = m_size;
    while (--i >= 0)
    {
        data[i].~hknpMaterial();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hknpMaterial));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_14005fae0

// @f4 0x14005fb70
namespace f4m_14005fb70 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14005fb70)

struct hkMemoryAllocator_14005fb70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14005fb70 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_14005fb70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14005fb70& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14005fb70<Elem_14005fb70>;
}   // namespace f4m_14005fb70

// @f4 0x14005fbd0
namespace f4m_14005fbd0 {
struct Object_14005fc30;

struct Object_14005fbd0
{
    uint8_t unk00[0x50];
};

struct EntryArray_14005fbd0
{
    Object_14005fbd0* data;
    int32_t size;
    uint32_t capacityBits;
};
void FUN_1414d7200(void*,Object_14005fc30*,int);
void FUN_1414b0880(Object_14005fbd0* entry);

Object_14005fbd0* FUN_14005fbd0(EntryArray_14005fbd0* array, void* lock)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (Object_14005fc30*)array, 0x50);

    Object_14005fbd0* slot = array->data + array->size;
    if (slot != 0)
        FUN_1414b0880(slot);

    Object_14005fbd0* result = array->data + array->size;
    array->size = array->size + 1;
    return result;
}
}   // namespace f4m_14005fbd0

// @f4 0x14005fc30
namespace f4m_14005fc30 {
struct Element_14005fc30
{
    uint8_t unk00[0x60];
};

struct Object_14005fc30
{
    Element_14005fc30* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, Object_14005fc30* array, int itemSize);
void FUN_14005ddb0(Element_14005fc30* dest, const void* source);

void FUN_14005fc30(Object_14005fc30* array, void* lock, const void* source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x60);

    Element_14005fc30* slot = array->data + array->size;
    if (slot != 0)
        FUN_14005ddb0(slot, source);

    ++array->size;
}
}   // namespace f4m_14005fc30

// @f4 0x14005fc90
namespace f4m_14005fc90 {
// src: PC_PDB_2019 0x14005fc90
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<const hkReferencedObject>>;
}   // namespace f4m_14005fc90

// @f4 0x14005fd20
namespace f4m_14005fd20 {
struct Object_14005fc30;

struct Object_14005fd20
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
};

struct EntryArray_14005fd20
{
    Object_14005fd20* data;
    int32_t size;
    uint32_t capacityBits;
};
void FUN_1414d7200(void*,Object_14005fc30*,int);
void FUN_1414b0970(Object_14005fd20* dest, const void* source);

void FUN_14005fd20(EntryArray_14005fd20* array, void* lock, const void* source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (Object_14005fc30*)array, 0x50);

    Object_14005fd20* slot = &array->data[array->size];
    if (slot != 0)
        FUN_1414b0970(slot, source);

    ++array->size;
}
}   // namespace f4m_14005fd20

// @f4 0x14005fdd0
namespace f4m_14005fdd0 {
struct Obj_14005fdd0
{
    int FUN_14005fdd0();
};

int Obj_14005fdd0::FUN_14005fdd0()
{
    return 0x110;
}
}   // namespace f4m_14005fdd0

// @f4 0x14005fde0
namespace f4m_14005fde0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_14005fde0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14005fde0

// @f4 0x14005fdf0
namespace f4m_14005fdf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_14005fdf0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14005fdf0

// @f4 0x14005fe00
namespace f4m_14005fe00 {
// src: PC_PDB_2019 0x14005fe00
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct MinMaxLevel_14005fe00
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14005fe00
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<MinMaxLevel_14005fe00>;
}   // namespace f4m_14005fe00

// @f4 0x14005ff70
namespace f4m_14005ff70 {
struct hkReferencedObject_14005ff70 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_14005ff70 {
    const hkReferencedObject_14005ff70* m_pntr;
    ~hkRefPtr_14005ff70() {
        const hkReferencedObject_14005ff70* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_14005ff70 {
    hkRefPtr_14005ff70* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x14005ff70
void hkArrayBase_14005ff70::clear() {
    hkRefPtr_14005ff70* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_14005ff70();
    }
    m_size = 0;
}
}   // namespace f4m_14005ff70
