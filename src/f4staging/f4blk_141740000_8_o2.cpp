// src/f4staging/f4blk_141740000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141748030
namespace f4m_141748030 {
class hkbNode;

class hkMemoryAllocator
{
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

// hkContainerHeapAllocator::s_alloc
extern "C" hkMemoryAllocator DAT_14382a4d0;

struct hkTypeIsPod
{
};

struct hkTypeIsClass
{
};

template <typename T>
struct hkIsPodType
{
    typedef hkTypeIsPod type;
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, T const& tcopy, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(T const& e);
};

// src: PC_PDB_2019 0x141748030
template <>
void hkArray<hkbNode*, hkContainerHeapAllocator>::pushBack(hkbNode* const& e)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkbNode*));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, e, hkIsPodType<hkbNode*>::type());
    m_size++;
}
}   // namespace f4m_141748030

// @f4 0x141748090
namespace f4m_141748090 {
// FUN_141748090: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141748090(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141748090(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141748090(const uint64_t& t);
}   // namespace f4m_141748090

// @f4 0x1417480f0
namespace f4m_1417480f0 {
// src: PC_PDB_2019 0x1417480f0
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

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

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class hkbNodeInternalStateInfo : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x1417480f0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>;
}   // namespace f4m_1417480f0

// @f4 0x141748180
namespace f4m_141748180 {
struct UShortArray_141748180 {
    uint16_t* data;      
    uint32_t count;      
    uint32_t capacityBits; 
};

struct Owner141748180_141748180 {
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
    uint64_t unk50;      
    uint64_t unk58;      
    uint64_t unk60;      
    uint64_t unk68;      
    uint64_t unk70;      
    uint64_t unk78;      
    uint64_t unk80;      
    uint64_t unk88;      
    UShortArray_141748180 array; 
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, UShortArray_141748180* array, uint32_t allocatorTag);

void FUN_141748180(Owner141748180_141748180* owner, uint16_t value)
{
    UShortArray_141748180* array = &owner->array;

    if (array->count == (array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 2);

    array->data[(int64_t)(int32_t)array->count] = value;
    array->count++;
}
}   // namespace f4m_141748180

// @f4 0x1417481d0
namespace f4m_1417481d0 {
void FUN_1416dcbc0(void*, void*);

void* FUN_1417481d0(void* apArg1, void* apArg2)
{
    FUN_1416dcbc0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417481d0

// @f4 0x1417481f0
namespace f4m_1417481f0 {
void FUN_1416dcbc0(void*, void*);

void* FUN_1417481f0(void* apArg1, void* apArg2)
{
    FUN_1416dcbc0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417481f0

// @f4 0x141748360
namespace f4m_141748360 {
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

struct Obj_141748360 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141748360
template <>
void hkRefPtr<Obj_141748360>::setAndDontIncrementRefCount(Obj_141748360* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141748360

// @f4 0x1417483d0
namespace f4m_1417483d0 {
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

struct Obj_1417483d0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1417483d0
template <>
void hkRefPtr<Obj_1417483d0>::setAndDontIncrementRefCount(Obj_1417483d0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417483d0

// @f4 0x141748450
namespace f4m_141748450 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbSequence : public hkReferencedObject
{
public:
    void setEventIdMap(hkbSymbolIdMap* eventIdMap);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
};

// src: PC_PDB_2019 0x141748450
void hkbSequence::setEventIdMap(hkbSymbolIdMap* eventIdMap)
{
    m_eventIdMap = eventIdMap;
}
}   // namespace f4m_141748450

// @f4 0x141748570
namespace f4m_141748570 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbSequence : public hkReferencedObject
{
public:
    void setVariableIdMap(hkbSymbolIdMap* variableIdMap);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
};

// src: PC_PDB_2019 0x141748570
void hkbSequence::setVariableIdMap(hkbSymbolIdMap* variableIdMap)
{
    m_variableIdMap = variableIdMap;
}
}   // namespace f4m_141748570

// @f4 0x1417487e0
namespace f4m_1417487e0 {
struct GlobalObject_1417487e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct SelfObject_1417487e0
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
    virtual void unk48(void* arg, void* result);
};

extern GlobalObject_1417487e0* DAT_145b02b90;

void FUN_1417487e0(SelfObject_1417487e0* self, void* arg)
{
    void* result = DAT_145b02b90->unk20();
    self->unk48(arg, result);
}
}   // namespace f4m_1417487e0

// @f4 0x141748820
namespace f4m_141748820 {
struct Service_141748820
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* acquire();
};

struct Handler_141748820
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void invoke(void* arg, void* value);
};

extern Service_141748820* DAT_145b02b90;

void FUN_141748820(Handler_141748820* handler, void* arg)
{
    void* value = DAT_145b02b90->acquire();
    handler->invoke(arg, value);
}
}   // namespace f4m_141748820

// @f4 0x141748860
namespace f4m_141748860 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, void*, void*);
};

extern unsigned char DAT_145b06ab0[];

void FUN_141748860(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->vf5(apArg2, DAT_145b06ab0, apArg3);
}
}   // namespace f4m_141748860

// @f4 0x141748880
namespace f4m_141748880 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, void*, void*);
};

extern unsigned char DAT_145b06ab0[];

void FUN_141748880(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->vf4(apArg2, DAT_145b06ab0, apArg3);
}
}   // namespace f4m_141748880

// @f4 0x1417488a0
namespace f4m_1417488a0 {
struct GlobalObject_1417487e0;

extern GlobalObject_1417487e0* DAT_145b02b90;

struct ManagerVtbl_1417488a0
{
    uint8_t unk00[0x20];
    void* (*resolve)(void* self, void* key, void* arg);
};

struct Manager_1417488a0
{
    ManagerVtbl_1417488a0* vtbl;
};

struct TargetVtbl_1417488a0
{
    uint8_t unk00[0x28];
    void* (*apply)(void* self, void* key, void* arg, void* resolved);
};

struct Target_1417488a0
{
    TargetVtbl_1417488a0* vtbl;
};

void* FUN_1417488a0(Target_1417488a0* target, void* key, void* arg)
{
    Manager_1417488a0* manager = (Manager_1417488a0*)DAT_145b02b90;
    void* resolved = manager->vtbl->resolve(manager, key, arg);

    return target->vtbl->apply(target, key, arg, resolved);
}
}   // namespace f4m_1417488a0

// @f4 0x1417488f0
namespace f4m_1417488f0 {
struct ServiceVtbl_1417488f0
{
    uint8_t unk00[0x20];
    void* (*get)(void* self);
};

struct Service_1417488f0
{
    ServiceVtbl_1417488f0* vtbl;
};

struct CallerVtbl_1417488f0
{
    uint8_t unk00[0x20];
    void* (*dispatch)(void* self, void* arg1, void* arg2, void* value);
};

struct Caller_1417488f0
{
    CallerVtbl_1417488f0* vtbl;
};

extern Service_1417488f0* DAT_145b02b90;

void* FUN_1417488f0(Caller_1417488f0* caller, void* arg1, void* arg2)
{
    void* value = DAT_145b02b90->vtbl->get(DAT_145b02b90);
    return caller->vtbl->dispatch(caller, arg1, arg2, value);
}
}   // namespace f4m_1417488f0

// @f4 0x141748940
namespace f4m_141748940 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, void*, void*);
};

struct StackObj28
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void* FUN_1417c9470(void*, void*, void*, void*);
void* FUN_1417c96a0(void*);
Object* FUN_1417c9720(void*, void*);

void* FUN_141748940(Object2* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    StackObj28 tmp;
    unsigned char tmp2[8];
    FUN_1417c9470(&tmp, apArg2, apArg3, apArg4);
    Object* result2 = (Object*)(FUN_1417c9720(&tmp, tmp2));
    void* value5;
    if (result2->m0 != 0)
    {
        void* result3 = apArg1->vf4(tmp.m10, apArg3, apArg4);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    FUN_1417c96a0(&tmp);
    return value5;
}
}   // namespace f4m_141748940

// @f4 0x141748ad0
namespace f4m_141748ad0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void FUN_1414b0100(void*);

void* FUN_141748ad0(Object* apArg1)
{
    apArg1->m0 = 0;
    FUN_1414b0100(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141748ad0

// @f4 0x141748b20
namespace f4m_141748b20 {
struct HashSlot_141748b20
{
    uint32_t value;
};

struct HashTable_141748b20
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141748b20* slot, void* key, HashTable_141748b20* table, int capacity, int mode);

HashSlot_141748b20* FUN_141748b20(HashTable_141748b20* table, HashSlot_141748b20* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141748b20

// @f4 0x141748b70
namespace f4m_141748b70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141748b70 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141748b70
template <>
void hkArrayBase<Elem_141748b70>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141748b70)));
    }
    m_size = n;
}
}   // namespace f4m_141748b70

// @f4 0x141748be0
namespace f4m_141748be0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141748be0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141748be0 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x141748be0
template <>
void hkArray<Elem_141748be0, Alloc_141748be0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141748be0::get(), this, newCap, static_cast<int>(sizeof(Elem_141748be0)));
    }
    m_size = n;
}
}   // namespace f4m_141748be0

// @f4 0x141748c50
namespace f4m_141748c50 {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* FUN_141748c50(void* value)
{
    return value;
}
}   // namespace f4m_141748c50

// @f4 0x141748c60
namespace f4m_141748c60 {
struct ParseNode_141748c60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1414b0100(void* node);
void FUN_1414b01e0(void* node, void* value);
void FUN_1418e1f40(void* node, void* text, void* context);
void* FUN_1418e1fd0(void* node);
void* FUN_1414ff3b0(void* value);

ParseNode_141748c60* FUN_141748c60(ParseNode_141748c60* node, void* first, void* text, void* context)
{
    FUN_1414b0100(node);
    FUN_1414b0100(&node->unk08);
    node->unk10 = 0;
    FUN_1414b01e0(node, first);
    FUN_1418e1f40(&node->unk10, text, context);
    void* parsed = FUN_1418e1fd0(&node->unk10);
    void* converted = 0;
    if (parsed != 0) {
        converted = FUN_1414ff3b0(FUN_1418e1fd0(&node->unk10));
    }
    FUN_1414b01e0(&node->unk08, converted);
    return node;
}
}   // namespace f4m_141748c60

// @f4 0x141748eb0
namespace f4m_141748eb0 {
class hkClass;
class hkRootLevelContainer;
namespace hkString { int strCmp(char const *, char const *); }
class hkClass {
public:
    char const * getName() const;
};
class hkRootLevelContainer {
public:
    void * findObjectByType(char const * typeName, void const * prevObject) const;
};

uint8_t * FUN_1418e1fd0(uint8_t *);

// src: PC_PDB_2019 0x141748eb0
void * hkRootLevelContainer::findObjectByType(char const * typeName, void const * prevObject) const
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)typeName;
    uint8_t * a2 = (uint8_t *)prevObject;
    int v1;
    uint8_t *v2;
    char *v3;
    int64_t v4;
    int v5;
    int64_t v6;

    v5 = 0;
    v6 = 0;
    do {
        if ((a2 == (uint8_t *)0x0) || (v5 >= *(int *)(self + 8))) break;
        v5 = v5 + 1;
        v4 = *(int64_t *)self + v6;
        v6 = v6 + 0x18;
    } while (*(uint8_t **)(v4 + 0x10) != a2);
    for (; v5 < *(int *)(self + 8); v5 = v5 + 1) {
        v6 = (int64_t)v5 * 0x18;
        v4 = *(int64_t *)self;
        v2 = FUN_1418e1fd0((uint8_t *)(v4 + 0x10 + v6));
        if (v2 != (uint8_t *)0x0) {
            v2 = FUN_1418e1fd0((uint8_t *)(v4 + 0x10 + v6));
            v3 = ((char *)(((hkClass *)(v2))->getName()));
        }
        else {
            v3 = (char *)(*(uint64_t *)(v4 + 8 + v6) & 0xfffffffffffffffe);
        }
        if (v3 != (char *)0x0) {
            v4 = *(int64_t *)self;
            v2 = FUN_1418e1fd0((uint8_t *)(v4 + 0x10 + v6));
            if (v2 != (uint8_t *)0x0) {
                v2 = FUN_1418e1fd0((uint8_t *)(v4 + 0x10 + v6));
                v3 = ((char *)(((hkClass *)(v2))->getName()));
            }
            else {
                v3 = (char *)(*(uint64_t *)(v4 + 8 + v6) & 0xfffffffffffffffe);
            }
            v1 = hkString::strCmp((char const *)(a1), (char const *)(v3));
            if (v1 == 0) {
                return (void *)(*(uint8_t **)(*(int64_t *)self + 0x10 + (int64_t)v5 * 0x18));
            }
        }
    }
    return (void *)((uint8_t *)0x0);
}
}   // namespace f4m_141748eb0

// @f4 0x141748fd0
namespace f4m_141748fd0 {
namespace hkString { int strCmp(const char* a, const char* b); }

struct hkContainerHeapAllocator {};

template <typename T, typename A>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkStringPtr
{
    const char* getCString() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }
    const char* m_stringAndFlag;
};

class hkRootLevelContainer
{
public:
    struct NamedVariant
    {
        hkStringPtr m_name;         // 0x00
        hkStringPtr m_className;    // 0x08
        void* m_variant;            // 0x10
    };

    void* findObjectByName(const char* objectName, const void* prevObject) const;

    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants;
};

// src: PC_PDB_2019 0x141748fd0
void* hkRootLevelContainer::findObjectByName(const char* objectName, const void* prevObject) const
{
    int i = 0;
    bool done = false;
    while (!done)
    {
        if (!prevObject || i >= m_namedVariants.m_size)
            done = true;
        else
        {
            const NamedVariant& nv = m_namedVariants.m_data[i];
            i++;
            if (nv.m_variant == prevObject)
                done = true;
        }
    }
    for (; i < m_namedVariants.m_size; i++)
    {
        const char* name = m_namedVariants.m_data[i].m_name.getCString();
        if (name && hkString::strCmp(objectName, name) == 0)
            return m_namedVariants.m_data[i].m_variant;
    }
    return 0;
}
}   // namespace f4m_141748fd0
