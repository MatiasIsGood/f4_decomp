// src/f4staging/f4blk_1414d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x1414d8040
namespace f4m_1414d8040 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1414d8040(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414d8040

// @f4 0x1414d80c0
namespace f4m_1414d80c0 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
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


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hkRefCountedProperties {
public:
    // class key unknown (no RTTI)
    struct Entry {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefCountedProperties::Entry>::clear()
{
    hkRefCountedProperties::Entry* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~Entry();
    }
    m_size = 0;
}
}   // namespace f4m_1414d80c0

// @f4 0x1414d8170
namespace f4m_1414d8170 {
// One allocator object in .data (hkContainerHeapAllocator::s_alloc); its
// vtable's fifth entry frees a block.  // src: PDB 1.10.155
struct AllocatorVTable {
	void (*unknown00)();
	void (*unknown08)();
	void (*unknown10)();
	void (*unknown18)();
	void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
	AllocatorVTable* vtable;
};

extern HeapAllocator DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// Polymorphic root of the Havok object hierarchy. // src: PDB 1.10.155
struct hkBaseObject {
	virtual ~hkBaseObject() {}
	virtual void __first_virtual_table_function__() {}
};

// Reference-counted Havok base object. m_memSizeAndRefCount packs the
// allocation size in its high word and the reference count in its low word;
// a zero size disables reference counting. // src: PDB 1.10.155
struct hkReferencedObject : hkBaseObject {
	virtual const void* GetClassType() const { return nullptr; }
	virtual void DeleteThisReferencedObject() const {}
	union {
		volatile long m_memSizeAndRefCount;
		struct {
			uint16_t m_refCount;
			uint16_t m_memSize;
		};
	};
};

// Owned pointer that takes part in the reference count. // src: PDB 1.10.155
template <typename T>
struct hkRefPtr {
	T* m_pntr;
};

// One property slot: a referenced object plus its key and flags. // src: PDB 1.10.155
struct hkRefCountedProperties {
	struct Entry {
		hkRefPtr<hkReferencedObject> m_object; // 0x00
		uint16_t m_key;                        // 0x08
		uint16_t m_flags;                      // 0x0a
	};
};

// Havok growable array. m_capacityAndFlags stores the element capacity in its
// low 30 bits; a negative value means inplace storage that must not be freed.
// // src: PDB 1.10.155
template <typename T>
struct hkArrayBase {
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// Allocator that hands the request to the heap. // src: PDB 1.10.155
struct hkContainerHeapAllocator {
};

template <typename T, typename A>
struct hkArray : hkArrayBase<T> {
	void clearAndDeallocate();
};

// Empties the array in reverse order, releasing each entry's object, then
// returns the entry storage to the heap. // src: PDB 1.10.155
// (hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::clearAndDeallocate)
void __fastcall FUN_1414d8170(hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>* arArray)
{
	int last = arArray->m_size - 1;
	__int64 index = last;
	if (last >= 0)
	{
		hkRefCountedProperties::Entry* entry = &arArray->m_data[index];
		do
		{
			hkReferencedObject* object = entry->m_object.m_pntr;
			if (object != nullptr && object->m_memSize != 0)
			{
				long previous;
				long updated;
				do
				{
					previous = object->m_memSizeAndRefCount;
					updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
				} while (_InterlockedCompareExchange(&object->m_memSizeAndRefCount, updated, previous) != previous);
				if ((uint16_t)updated == 0)
				{
					object->DeleteThisReferencedObject();
				}
			}
			entry->m_object.m_pntr = nullptr;
			--entry;
			--index;
		} while (index >= 0);
	}

	int capacity = arArray->m_capacityAndFlags;
	arArray->m_size = 0;
	if (capacity >= 0)
	{
		DAT_14382a4d0.vtable->bufFree(&DAT_14382a4d0, arArray->m_data, 16 * (capacity & 0x3fffffff));
	}
	arArray->m_data = nullptr;
	arArray->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_1414d8170

// @f4 0x1414d8240
namespace f4m_1414d8240 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject;

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkRefCountedProperties
{
public:
    enum
    {
        INVALID_PROPERTY_KEY = 0xffff
    };

    struct Entry
    {
        Entry() : m_key(INVALID_PROPERTY_KEY), m_flags(0) {}

        hkRefPtr<hkReferencedObject> m_object;
        hkUint16                     m_key;
        hkUint16                     m_flags;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414d8240
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkRefCountedProperties::Entry& hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_1414d8240

// @f4 0x1414d82d0
namespace f4m_1414d82d0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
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
    hkRefPtr() : m_pntr(0) {}

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414d82d0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkRefCountedProperties
{
public:
    struct Entry
    {
        hkRefPtr<hkReferencedObject> m_object;
        unsigned short               m_key;
        unsigned short               m_flags;
    };
};

template void hkArrayBase<hkRefCountedProperties::Entry>::removeAt(int index);
}   // namespace f4m_1414d82d0

// @f4 0x1414d8390
namespace f4m_1414d8390 {
// Replaces the held object pointer without adding a reference to the new one; the old object loses a reference
// (the low 16 bits of its count word) and deletes itself when that reaches zero.

struct CountedObject
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void DeleteThis();

	uint16_t refCount;  // 08
	uint16_t unk0A;     // 0A
};

struct CountedObjectPtr
{
	void FUN_1414d8390(CountedObject* a_object);

	CountedObject* object;  // 00
};

void CountedObjectPtr::FUN_1414d8390(CountedObject* a_object)
{
	CountedObject* old = object;
	if (old && old != a_object && old->unk0A != 0) {
		long* countWord = (long*)&old->refCount;
		uint32_t expected;
		uint32_t desired;
		do {
			expected = *countWord;
			desired = (expected & 0xFFFF0000) | ((expected - 1) & 0xFFFF);
		} while ((uint32_t)_InterlockedCompareExchange(countWord, desired, expected) != expected);
		if ((uint16_t)desired == 0)
			old->DeleteThis();
	}
	object = a_object;
}
}   // namespace f4m_1414d8390

// @f4 0x1414d8420
namespace f4m_1414d8420 {
extern char DAT_145b02a90;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1414d8420() const;
};

const void* BGSProcedureRangeExecState::FUN_1414d8420() const
{
    return &DAT_145b02a90;
}
}   // namespace f4m_1414d8420

// @f4 0x1414d8430
namespace f4m_1414d8430 {
extern char DAT_145b02b10;

char *FUN_1414d8430() { return &DAT_145b02b10; }
}   // namespace f4m_1414d8430

// @f4 0x1414d8440
namespace f4m_1414d8440 {
void FUN_1414d8550(void* apThis);

void FUN_1414d8440(void* apThis)
{
	if (apThis)
		FUN_1414d8550(apThis);
}
}   // namespace f4m_1414d8440

// @f4 0x1414d8460
namespace f4m_1414d8460 {
// FUN_1414d8460: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_1414d8460 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_1414d8460();
};

void Object_1414d8460::FUN_1414d8460()
{
    Unk00(0);
}
}   // namespace f4m_1414d8460

// @f4 0x1414d8470
namespace f4m_1414d8470 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void FUN_1414d8550(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_1414d8470()
{
    Result result;
    FUN_1414d8550(&result, 0);
    return result.value;
}
}   // namespace f4m_1414d8470

// @f4 0x1414d8490
namespace f4m_1414d8490 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1414d96c0(void* apThis);

void FUN_1414d8490(void* apThis)
{
	if (apThis)
		FUN_1414d96c0(apThis);
}
}   // namespace f4m_1414d8490

// @f4 0x1414d84b0
namespace f4m_1414d84b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1414d84b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1414d84b0

// @f4 0x1414d84c0
namespace f4m_1414d84c0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void FUN_1414d96c0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_1414d84c0()
{
    Result result;
    FUN_1414d96c0(&result, 0);
    return result.value;
}
}   // namespace f4m_1414d84c0

// @f4 0x1414d8550
namespace f4m_1414d8550 {
struct DispatchObject1414d8550 { const void* dispatch; };
extern const char DAT_142c5c0d8[];

DispatchObject1414d8550* FUN_1414d8550(DispatchObject1414d8550* self)
{
    self->dispatch = DAT_142c5c0d8;
    return self;
}
}   // namespace f4m_1414d8550

// @f4 0x1414d8570
namespace f4m_1414d8570 {
// The TLS slot that holds the thread-local memory manager, and the Win32 accessor.
extern "C" {
    extern unsigned long DAT_145b02960;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// src: Havok allocator vtable - deallocate is the third virtual method.
struct hkAllocator {
    virtual void reserve0() = 0;
    virtual void reserve1() = 0;
    virtual void deallocate(void* block, unsigned long size) = 0;
};

// src: Havok thread memory - the allocator lives at offset 0x58.
struct hkThreadMemory {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkAllocator* allocator;
};

// The owned object released by this destructor.
void FUN_1414d73c0(void* obj);

// src: RTTI vftable names ??_7hkBaseObject@@6B@ and ??_7hknpShape@@6B@.
class hkBaseObject {
public:
    __declspec(nothrow) ~hkBaseObject() {}
    virtual void baseVirtual() = 0;
};

class hknpShape : public hkBaseObject {
public:
    __declspec(nothrow) ~hknpShape();
    virtual void shapeVirtual() = 0;

    uint16_t unk08;
    uint16_t flag;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    void* ptr;
};

hknpShape::~hknpShape() {
    void* p = ptr;
    if (p && flag) {
        FUN_1414d73c0(p);
        hkThreadMemory* tm = static_cast<hkThreadMemory*>(TlsGetValue(DAT_145b02960));
        tm->allocator->deallocate(p, 0x10);
    }
    ptr = nullptr;
}
}   // namespace f4m_1414d8570

// @f4 0x1414d85f0
namespace f4m_1414d85f0 {
// src: PC_PDB_2019 0x1414d85f0

extern "C" void __debugbreak(void);

struct hknpShapeType {
    enum Enum {
        HKNP_SHAPE_TYPE_NONE = 0,
        HKNP_SHAPE_TYPE_INVALID = 0x15
    };
};

class hkOstream {
public:
    virtual ~hkOstream() throw();
    hkOstream& operator<<(char const* str) throw();
    char pad[0x18];
};

class hkErrStream : public hkOstream {
public:
    hkErrStream(void* buf, int bufSize) throw();
    virtual ~hkErrStream() throw();
};

class hkError {
public:
    static int messageError(int id, char const* desc, char const* file, int line) throw();
};

class hknpShape {
public:
    virtual hknpShapeType::Enum getType() const throw();
};

hknpShapeType::Enum hknpShape::getType() const throw() {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Not implemented";
    if (hkError::messageError(0x4cc169fa, assertBuf, "Collide\\Shape\\hknpShape.cpp", 32)) {
        __debugbreak();
    }
    return (hknpShapeType::Enum)0x15;
}
}   // namespace f4m_1414d85f0

// @f4 0x1414d8660
namespace f4m_1414d8660 {
struct hkErrStream
{
    uint8_t data[0x20];
};

struct hkOstream
{
    uint8_t data[8];
};

struct hkError
{
};

struct hkReferencedObject_4d8660
{
    uint8_t data[16];
};

class hknpShape
{
public:
    virtual int calcSize() const;

private:
    hkReferencedObject_4d8660 base;
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
};

extern const char DAT_142dbc088[];
extern const char DAT_142dbc098[];

void FUN_1416de070(hkErrStream* stream, void* buffer, int size);
hkOstream& FUN_14174d030(hkErrStream* stream, const char* text);
int FUN_1416de030(int id, const char* message, const char* file, int line);
void FUN_1416de130(hkErrStream* stream);

// src: PC_PDB_2019 0x1414d8660
int hknpShape::calcSize() const
{
    hkErrStream assertBuf;
    char ostr[0x200];

    FUN_1416de070(&assertBuf, ostr, 0x200);
    FUN_14174d030(&assertBuf, DAT_142dbc088);

    if (FUN_1416de030(0x2667021d, ostr, DAT_142dbc098, 0x2b))
        __debugbreak();

    FUN_1416de130(&assertBuf);
    return 0;
}
}   // namespace f4m_1414d8660

// @f4 0x1414d86d0
namespace f4m_1414d86d0 {
struct StringBuffer_1414d8980;

struct MessageBuilder_1414d86d0 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
};
void FUN_1416de070(StringBuffer_1414d8980*,void*,uint32_t);
void FUN_14174d030(StringBuffer_1414d8980*,const char*);
int FUN_1416de030(uint32_t,void*,const char*,int);
void FUN_1416de130(StringBuffer_1414d8980*);

void FUN_1414d86d0()
{
    MessageBuilder_1414d86d0 builder;
    char buffer[0x200];

    FUN_1416de070((StringBuffer_1414d8980*)&builder, (void*)buffer, 0x200);
    FUN_14174d030((StringBuffer_1414d8980*)&builder, "Not implemented");
    if (FUN_1416de030(0x7fe8e736, (void*)buffer, "Collide\\Shape\\hknpShape.cpp", 0x26))
        __debugbreak();
    FUN_1416de130((StringBuffer_1414d8980*)&builder);
}
}   // namespace f4m_1414d86d0

// @f4 0x1414d8740
namespace f4m_1414d8740 {
class hknpShapeSignals;

class hknpShape
{
public:
    virtual hknpShapeSignals* getMutationSignals();
};

// src: PC_PDB_2019 0x1414d8740
hknpShapeSignals* hknpShape::getMutationSignals()
{
    return NULL;
}
}   // namespace f4m_1414d8740

// @f4 0x1414d8750
namespace f4m_1414d8750 {
struct StringBuffer_1414d8980;

extern const char DAT_142dbc088[];
extern const char DAT_142dbc098[];
void FUN_1416de070(StringBuffer_1414d8980*,void*,uint32_t);
void FUN_14174d030(StringBuffer_1414d8980*,const char*);
int FUN_1416de030(uint32_t id, void* out, const char* file, int line);
void FUN_1416de130(StringBuffer_1414d8980*);

int FUN_1414d8750()
{
    uint8_t buffer[0x20];
    uint8_t message[0x200];

    FUN_1416de070((StringBuffer_1414d8980*)buffer, message, 0x200);
    FUN_14174d030((StringBuffer_1414d8980*)buffer, DAT_142dbc088);
    if (FUN_1416de030(0x2c82390a, message, DAT_142dbc098, 0x31) != 0)
        __debugbreak();
    FUN_1416de130((StringBuffer_1414d8980*)buffer);
    return 0;
}
}   // namespace f4m_1414d8750

// @f4 0x1414d87c0
namespace f4m_1414d87c0 {
struct StringBuffer_1414d8980;

struct MessageBuffer_1414d87c0
{
    uint8_t data[0x20];
};

extern const char DAT_142dbc088[];
extern const char DAT_142dbc098[];
void FUN_1416de070(StringBuffer_1414d8980*,void*,uint32_t);
void FUN_14174d030(StringBuffer_1414d8980*,const char*);
int FUN_1416de030(uint32_t id, void* storage, const char* file, int line);
void FUN_1416de130(StringBuffer_1414d8980*);

int FUN_1414d87c0()
{
    MessageBuffer_1414d87c0 buffer;
    uint8_t storage[0x200];

    FUN_1416de070((StringBuffer_1414d8980*)&buffer, storage, 0x200);
    FUN_14174d030((StringBuffer_1414d8980*)&buffer, DAT_142dbc088);

    if (FUN_1416de030(0x6c22654c, storage, DAT_142dbc098, 0x37))
        __debugbreak();

    FUN_1416de130((StringBuffer_1414d8980*)&buffer);
    return 0;
}
}   // namespace f4m_1414d87c0

// @f4 0x1414d8830
namespace f4m_1414d8830 {
struct StringBuffer_1414d8980;

extern const char DAT_142dbc088[];
extern const char DAT_142dbc098[];
void FUN_1416de070(StringBuffer_1414d8980*,void*,uint32_t);
void FUN_14174d030(StringBuffer_1414d8980*,const char*);
int FUN_1416de030(uint32_t id, void* message, const char* file, int line);
void FUN_1416de130(StringBuffer_1414d8980*);

void FUN_1414d8830()
{
    uint8_t message[0x20];
    uint8_t buffer[0x200];

    FUN_1416de070((StringBuffer_1414d8980*)message, buffer, 0x200);
    FUN_14174d030((StringBuffer_1414d8980*)message, DAT_142dbc088);

    if (FUN_1416de030(0x28d78a7d, buffer, DAT_142dbc098, 0x3d))
        __debugbreak();

    FUN_1416de130((StringBuffer_1414d8980*)message);
}
}   // namespace f4m_1414d8830

// @f4 0x1414d8910
namespace f4m_1414d8910 {
struct StringBuffer_1414d8980;

struct Object_1414d8910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Object2_1414d8910
{
    uint8_t data[0x200];
};

extern const char DAT_142dbc088[];
extern const char DAT_142dbc098[];
void FUN_1416de070(StringBuffer_1414d8980*,void*,uint32_t);
void FUN_14174d030(StringBuffer_1414d8980*,const char*);
int FUN_1416de030(uint32_t,void*,const char*,int);
void FUN_1416de130(StringBuffer_1414d8980*);

int FUN_1414d8910()
{
    Object_1414d8910 str;
    Object2_1414d8910 buffer;

    FUN_1416de070((StringBuffer_1414d8980*)&str, (void*)&buffer, 0x200);
    FUN_14174d030((StringBuffer_1414d8980*)&str, DAT_142dbc088);

    if (FUN_1416de030(0x7205d788, (void*)&buffer, DAT_142dbc098, 0x47))
        __debugbreak();

    FUN_1416de130((StringBuffer_1414d8980*)&str);
    return 0;
}
}   // namespace f4m_1414d8910

// @f4 0x1414d8980
namespace f4m_1414d8980 {
struct StringBuffer_1414d8980 {
    uint8_t data[0x20];
};

extern const char DAT_142dbc088[];
extern const char DAT_142dbc098[];

void FUN_1416de070(StringBuffer_1414d8980* buffer, void* dest, uint32_t size);
void FUN_14174d030(StringBuffer_1414d8980* buffer, const char* text);
int FUN_1416de030(uint32_t id, void* dest, const char* file, int line);
void FUN_1416de130(StringBuffer_1414d8980* buffer);

void FUN_1414d8980()
{
    StringBuffer_1414d8980 buffer;
    uint8_t dest[0x200];

    FUN_1416de070(&buffer, dest, 0x200);
    FUN_14174d030(&buffer, DAT_142dbc088);

    if (FUN_1416de030(0x7d77da16, dest, DAT_142dbc098, 0x53))
        __debugbreak();

    FUN_1416de130(&buffer);
}
}   // namespace f4m_1414d8980

// @f4 0x1414d89f0
namespace f4m_1414d89f0 {
struct StringBuffer_1414d8980;

struct MessageBuffer_1414d89f0
{
    uint8_t data[0x20];
};

extern const char DAT_142dbc088[];
extern const char DAT_142dbc098[];
void FUN_1416de070(StringBuffer_1414d8980*,void*,uint32_t);
void FUN_14174d030(StringBuffer_1414d8980*,const char*);
int FUN_1416de030(uint32_t id, void* scratch, const char* file, int line);
void FUN_1416de130(StringBuffer_1414d8980*);

int FUN_1414d89f0()
{
    MessageBuffer_1414d89f0 buffer;
    uint8_t scratch[0x200];

    FUN_1416de070((StringBuffer_1414d8980*)&buffer, scratch, 0x200);
    FUN_14174d030((StringBuffer_1414d8980*)&buffer, DAT_142dbc088);

    if (FUN_1416de030(0x480c7f47, scratch, DAT_142dbc098, 0x4d))
        __debugbreak();

    FUN_1416de130((StringBuffer_1414d8980*)&buffer);
    return 0;
}
}   // namespace f4m_1414d89f0

// @f4 0x1414d8ad0
namespace f4m_1414d8ad0 {
struct StringBuffer_1414d8980;

extern const char DAT_142dbc088[];
extern const char DAT_142dbc098[];
void FUN_1416de070(StringBuffer_1414d8980*,void*,uint32_t);
void FUN_14174d030(StringBuffer_1414d8980*,const char*);
int FUN_1416de030(uint32_t id, void* buffer, const char* file, int line);
void FUN_1416de130(StringBuffer_1414d8980*);

float FUN_1414d8ad0()
{
    char message[0x20];
    char buffer[0x200];

    FUN_1416de070((StringBuffer_1414d8980*)message, buffer, 0x200);
    FUN_14174d030((StringBuffer_1414d8980*)message, DAT_142dbc088);

    if (FUN_1416de030(0x5d043200, buffer, DAT_142dbc098, 0x60) != 0)
        __debugbreak();

    FUN_1416de130((StringBuffer_1414d8980*)message);

    return 0.0f;
}
}   // namespace f4m_1414d8ad0

// @f4 0x1414d8b40
namespace f4m_1414d8b40 {
struct StringBuffer_1414d8980;
void FUN_1416de070(StringBuffer_1414d8980*,void*,uint32_t);
void FUN_14174d030(StringBuffer_1414d8980*,const char*);
int FUN_1416de030(uint32_t,void*,const char*,int);
void FUN_1416de130(StringBuffer_1414d8980*);

struct Frame_1414d8b40
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    char buffer[0x200];          
};

void FUN_1414d8b40()
{
    Frame_1414d8b40 frame;

    FUN_1416de070((StringBuffer_1414d8980*)&frame, (void*)frame.buffer, 0x200);
    FUN_14174d030((StringBuffer_1414d8980*)&frame, "Not implemented");
    if (FUN_1416de030(0x168b0b4f, (void*)frame.buffer, "Collide\\Shape\\hknpShape.cpp", 0x66))
        __debugbreak();
    FUN_1416de130((StringBuffer_1414d8980*)&frame);
}
}   // namespace f4m_1414d8b40
