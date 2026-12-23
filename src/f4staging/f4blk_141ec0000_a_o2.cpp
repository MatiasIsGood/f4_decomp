// src/f4staging/f4blk_141ec0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141eca260
namespace f4m_141eca260 {
class Object_141ecc360;

// The heap every buffer's block comes from.
class Allocator;

extern Object_141ecc360 DAT_14382a4d0;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141eca260 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141eca260 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141eca260& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141eca260* FUN_141eca260(ItemArray_141eca260* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141eca260::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141eca260::Allocate(*reinterpret_cast<BufferHeap_141eca260*>(reinterpret_cast<Allocator*>(&DAT_14382a4d0)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141eca260::kNotOwned);
    return array;
}
}   // namespace f4m_141eca260

// @f4 0x141eca370
namespace f4m_141eca370 {
// src: PC_PDB_2019 0x141eca370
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

struct Elem_141eca370
{
	char m_pad[28];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141eca370
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<Elem_141eca370, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141eca370

// @f4 0x141eca3e0
namespace f4m_141eca3e0 {
class Object_141ecc360;

class MemoryAllocator_141eca3e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Block_141eca3e0 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct TripleArray_141eca3e0 {
    Block_141eca3e0 blocks[3];  
};

extern Object_141ecc360 DAT_14382a4d0;

static inline MemoryAllocator_141eca3e0* Allocator_141eca3e0()
{
    return reinterpret_cast<MemoryAllocator_141eca3e0*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

static inline void ClearBlock_141eca3e0(Block_141eca3e0* block, uint32_t itemSize)
{
    uint32_t capacity = block->capacity;
    block->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eca3e0()->unk20(block->data, (capacity & 0x3fffffff) * itemSize);
    block->data = 0;
    block->capacity = 0x80000000;
}

void FUN_141eca3e0(TripleArray_141eca3e0* array)
{
    ClearBlock_141eca3e0(&array->blocks[2], 4);
    ClearBlock_141eca3e0(&array->blocks[1], 4);
    ClearBlock_141eca3e0(&array->blocks[0], 28);
}
}   // namespace f4m_141eca3e0

// @f4 0x141eca4c0
namespace f4m_141eca4c0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
    public:
        int unk00;
        int unk04;
        int unk08;
        int unk0C;
        int unk10;
        int unk14;
        int unk18;
    };
};

// src: PC_PDB_2019 0x141eca4c0
template <>
void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkaSplineCompressedAnimation::TrackCompressionParams>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141eca4c0

// @f4 0x141eca520
namespace f4m_141eca520 {
struct Object_141eca520
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray_141eca520
{
    Object_141eca520* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, EntryArray_141eca520* array, int itemSize);

void FUN_141eca520(EntryArray_141eca520* array, void* lock, const Object_141eca520* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x1c);

    Object_141eca520* slot = &array->data[array->size];
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}
}   // namespace f4m_141eca520

// @f4 0x141eca610
namespace f4m_141eca610 {
// src: PC_PDB_2019 0x141eca610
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

struct Elem_141eca610
{
	char m_pad[28];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141eca610
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<Elem_141eca610, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141eca610

// @f4 0x141eca680
namespace f4m_141eca680 {
struct EntryArray_141eca520;
class Object_141ecc360;

struct Object_141eca680
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray_141eca680
{
    Object_141eca680* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_141ecc360 DAT_14382a4d0;
void FUN_1414d7200(void*,EntryArray_141eca520*,int);

void FUN_141eca680(EntryArray_141eca680* array, const Object_141eca680* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (EntryArray_141eca520*)array, 0x1c);

    Object_141eca680* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141eca680

// @f4 0x141eca7b0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141eca7b0 {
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
    virtual void deleteThisReferencedObject();

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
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

// The base of the motors that drive constraints.  src: modding community (Buffout 4 PDB)
class hkpConstraintMotor : public hkReferencedObject {
public:
    // src: modding community (Havok headers)
    enum MotorType {
        TYPE_INVALID = 0,
        TYPE_POSITION = 1,
        TYPE_VELOCITY = 2,
        TYPE_SPRING_DAMPER = 3,
        TYPE_CALLBACK = 4,
        TYPE_MAX = 5
    };
    // src: PC_PDB_2019 (bound name)
    virtual hkpConstraintMotor* clone() const;
    unsigned char m_type;    // +10
};

// A motor whose force is clamped to a range.  src: modding community (Buffout 4 PDB)
class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    float m_minForce;    // +18
    float m_maxForce;    // +1C
};

// A motor that drives toward a target position like a damped spring.  src: modding community (Buffout 4 PDB)
class hkpPositionConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    // src: PC_PDB_2019 (bound name)
    virtual hkpConstraintMotor* clone() const;
    float m_tau;                              // +20
    float m_damping;                          // +24
    float m_proportionalRecoveryVelocity;     // +28
    float m_constantRecoveryVelocity;         // +2C
};

// Makes a new motor with the same settings.  src: PC_PDB_2019 0x141eca7b0
hkpConstraintMotor* hkpPositionConstraintMotor::clone() const
{
    hkpPositionConstraintMotor* pcm = new hkpPositionConstraintMotor(*this);
    return pcm;
}
}   // namespace f4m_141eca7b0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141eca960
namespace f4m_141eca960 {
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

void FUN_141eca960(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eca960

// @f4 0x141eca9c0
namespace f4m_141eca9c0 {
// src: PC_PDB_2019 0x141eca9c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbAttachmentInstance;
class hkbHandle;
enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkbEventProperty
{
    hkbEventProperty() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_68
{
    hkbEventProperty_68() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_78
{
    hkbEventProperty_78() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkbEventProperty_88
{
    hkbEventProperty_88() : unk00((uint32_t)0xffffffff), unk08(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
    uint64_t unk08;   // 08
};

struct hkRefPtr_hkbAttachmentSetup
{
    hkRefPtr_hkbAttachmentSetup() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkReferencedObject
{
    hkRefPtr_hkReferencedObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char
{
    hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char() : unk00((uint8_t)0xff) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

class hkbAttachmentModifier : public hkbModifier
{
public:
    hkbAttachmentModifier();

    hkbEventProperty m_sendToAttacherOnAttach;   // 58 hkbEventProperty
    hkbEventProperty_68 m_sendToAttacheeOnAttach;   // 68 hkbEventProperty
    hkbEventProperty_78 m_sendToAttacherOnDetach;   // 78 hkbEventProperty
    hkbEventProperty_88 m_sendToAttacheeOnDetach;   // 88 hkbEventProperty
    hkRefPtr_hkbAttachmentSetup m_attachmentSetup;   // 98 hkRefPtr<hkbAttachmentSetup>
    hkbHandle* m_attacherHandle;   // A0
    hkbHandle* m_attacheeHandle;   // A8
    int m_attacheeLayer;   // B0
    hkRefPtr_hkReferencedObject m_attacheeRB;   // B8 hkRefPtr<hkReferencedObject>
    hkEnum_enum_hkbRigidBodySetup_Type_unsigned_char m_oldMotionType;   // C0 hkEnum<enum hkbRigidBodySetup::Type,unsigned char>
    int m_oldFilterInfo;   // C4
    hkbAttachmentInstance* m_attachment;   // C8
};

hkbAttachmentModifier::hkbAttachmentModifier()
    : hkbModifier((hkbNodeType)0x40), m_sendToAttacherOnAttach(), m_sendToAttacheeOnAttach(), m_sendToAttacherOnDetach(), m_sendToAttacheeOnDetach(), m_attachmentSetup(), m_attacherHandle(0), m_attacheeHandle(0), m_attacheeLayer((int)0xffffffff), m_attacheeRB(), m_oldMotionType(), m_oldFilterInfo(0), m_attachment(0)
{
}
}   // namespace f4m_141eca9c0

// @f4 0x141ecaff0
namespace f4m_141ecaff0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
    uint8_t padc0[0x4];
    int mc4; // +0xc4
    void* mc8; // +0xc8
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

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

int FUN_141ecaff0(Object* apArg1)
{
    if (apArg1->mb8 != 0)
    {
        HkRemoveReference(apArg1->mb8);
    }
    apArg1->mb8 = 0;
    apArg1->mc4 = 0;
    apArg1->mc8 = 0;
    return 0;
}
}   // namespace f4m_141ecaff0
