// src/f4staging/f4blk_141f50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141f5c0c0
namespace f4m_141f5c0c0 {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* DAT_142ea3bb8[];
void FUN_1414b01b0(void* apThis);

Object* FUN_141f5c0c0(Object* apThis)
{
	apThis->pVtable = DAT_142ea3bb8;
	FUN_1414b01b0(&apThis->k40);
	return apThis;
}
}   // namespace f4m_141f5c0c0

// @f4 0x141f5c210
namespace f4m_141f5c210 {
// src: PC_PDB_2019 0x141f5c210
class hkMemoryMeshShape {
public:
    virtual int getNumSections() const;
};

int hkMemoryMeshShape::getNumSections() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x18);
}
}   // namespace f4m_141f5c210

// @f4 0x141f5c3e0
namespace f4m_141f5c3e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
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

void FUN_141f5c3e0(Object2* apArg1, Object* apArg2)
{
    Object3* value3 = (Object3*)((uint8_t*)apArg1->m10 + ((__int64)apArg2->m38 * 0x38));
    void* value4 = apArg2->m28;
    if (apArg2->m28 != 0)
    {
        void* value = (uint8_t*)apArg1->m10 + ((__int64)apArg2->m38 * 0x38);
        void* value2 = apArg2->m28;
        HkAddReference(apArg2->m28);
        value3 = (Object3*)value;
        value4 = value2;
    }
    if (value3->m8 != 0)
    {
        HkRemoveReference(value3->m8);
    }
    value3->m8 = value4;
}
}   // namespace f4m_141f5c3e0

// @f4 0x141f5c4c0
namespace f4m_141f5c4c0 {
namespace hkTrait
{
    template <int Value>
    struct TraitBool {};
}

template <class Type>
class hkRefPtr
{
    Type* m_pntr;
};

class hkMeshVertexBuffer;
class hkMeshMaterial;

class hkMeshBoneIndexMapping
{
    unsigned short* m_mapping;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshSection
{
public:
    enum PrimitiveType;
    enum MeshSectionIndexType;
};

template <class Enum, class Storage>
class hkEnum
{
    Storage m_storage;
};

class hkMemoryMeshShape
{
public:
    struct Section
    {
        ~Section();

        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        hkRefPtr<hkMeshMaterial> m_material;
        hkMeshBoneIndexMapping m_boneMatrixMap;
        hkEnum<hkMeshSection::PrimitiveType, unsigned char> m_primitiveType;
        int m_numPrimitives;
        hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char> m_indexType;
        int m_vertexStartIndex;
        int m_transformIndex;
        int m_indexBufferOffset;
    };
};

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* t, int n, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f5c4c0
template <>
void hkArrayUtil::destruct<hkMemoryMeshShape::Section>(
    hkMemoryMeshShape::Section* t, int n, hkTrait::TraitBool<0>)
{
    for (int index = n - 1; index >= 0; --index)
        t[index].~Section();
}
}   // namespace f4m_141f5c4c0

// @f4 0x141f5c6a0
namespace f4m_141f5c6a0 {
// src: PC_PDB_2019 0x141f5c6a0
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

namespace hkMemoryMeshShape
{
	class Section
	{
	public:
		~Section();

		char m_pad[56];
	};
}

template <typename T, typename A>
class hkArrayOut_141f5c6a0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141f5c6a0();
};

// src: PC_PDB_2019 0x141f5c6a0
template <typename T, typename A>
hkArrayOut_141f5c6a0<T, A>::~hkArrayOut_141f5c6a0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141f5c6a0<hkMemoryMeshShape::Section, hkContainerHeapAllocator>::~hkArrayOut_141f5c6a0();
}   // namespace f4m_141f5c6a0

// @f4 0x141f5c740
namespace f4m_141f5c740 {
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

void FUN_141f5c740(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f5c740

// @f4 0x141f5c790
namespace f4m_141f5c790 {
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

void FUN_141f5c790(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f5c790

// @f4 0x141f5c7e0
namespace f4m_141f5c7e0 {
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

class Obj_141f5c7e0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f5c7e0
template <>
void hkRefPtr<Obj_141f5c7e0>::operator=(Obj_141f5c7e0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f5c7e0

// @f4 0x141f5c870
namespace f4m_141f5c870 {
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

class Obj_141f5c870 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f5c870
template <>
void hkRefPtr<Obj_141f5c870>::operator=(Obj_141f5c870* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f5c870

// @f4 0x141f5c960
namespace f4m_141f5c960 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f5c0f0(void* self);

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

hkObj* target_141f5c960(hkObj* self, uint32_t flags) {
    FUN_141f5c0f0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f5c960

// @f4 0x141f5c9c0
namespace f4m_141f5c9c0 {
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

hkObj* target_141f5c9c0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f5c9c0

// @f4 0x141f5ca20
namespace f4m_141f5ca20 {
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

class hkMemoryMeshShape
{
public:
    struct Section
    {
    public:
        ~Section();

        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
    };
};

// src: PC_PDB_2019 0x141f5ca20
template <>
void hkArrayBase<hkMemoryMeshShape::Section>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkMemoryMeshShape::Section>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f5ca20

// @f4 0x141f5cab0
namespace f4m_141f5cab0 {
struct HashSlot_141f544f0;
struct HashTable_141f544f0;

struct HashSlot_141f5cab0
{
    uint32_t value;
};

struct HashTable_141f5cab0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f544f0*,void*,HashTable_141f544f0*,int,int);

HashSlot_141f5cab0* FUN_141f5cab0(HashTable_141f5cab0* table, HashSlot_141f5cab0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f544f0*)slot, key, (HashTable_141f544f0*)table, capacity, 0x38);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f5cab0

// @f4 0x141f5cb00
namespace f4m_141f5cb00 {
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

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141f5cb00
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkMemoryMeshShape
{
public:
    // A mesh section (56 bytes): two pointers, an index array and counters.
    struct Section
    {
        Section() : unk00(0), unk08(0), unk24(0), unk34(0) {}
        ~Section();

        void*                                             unk00;
        void*                                             unk08;
        hkArray<unsigned short, hkContainerHeapAllocator> m_indices;
        unsigned int                                      unk20;
        unsigned int                                      unk24;
        uint64_t                                          unk28;
        unsigned int                                      unk30;
        unsigned int                                      unk34;
    };
};

template void hkArrayBase<hkMemoryMeshShape::Section>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141f5cb00

// @f4 0x141f5cbe0
namespace f4m_141f5cbe0 {
namespace hkMemoryMeshShape {
struct Section {
    ~Section();
};
}  // namespace hkMemoryMeshShape

template <class T>
class hkArrayBase {
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f5cbe0
template <>
void hkArrayBase<hkMemoryMeshShape::Section>::clear() {
    char* base = reinterpret_cast<char*>(m_data);
    for (int i = m_size - 1; i >= 0; --i) {
        reinterpret_cast<hkMemoryMeshShape::Section*>(base + static_cast<long long>(i) * 0x38)
            ->~Section();
    }
    m_size = 0;
}
}   // namespace f4m_141f5cbe0

// @f4 0x141f5cc30
namespace f4m_141f5cc30 {
// src: PC_PDB_2019 0x141f5cc30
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

namespace hkMemoryMeshShape
{
	class Section
	{
	public:
		~Section();

		char m_pad[56];
	};
}

template <typename T, typename A>
class hkArrayOut_141f5cc30
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141f5cc30();
};

// src: PC_PDB_2019 0x141f5cc30
template <typename T, typename A>
hkArrayOut_141f5cc30<T, A>::~hkArrayOut_141f5cc30()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141f5cc30<hkMemoryMeshShape::Section, hkContainerHeapAllocator>::~hkArrayOut_141f5cc30();
}   // namespace f4m_141f5cc30

// @f4 0x141f5ccc0
namespace f4m_141f5ccc0 {
extern unsigned char DAT_14656d8a0[];

void* FUN_141f5ccc0()
{
    return DAT_14656d8a0;
}
}   // namespace f4m_141f5ccc0

// @f4 0x141f5ccd0
namespace f4m_141f5ccd0 {
// src: RTTI (vtable of hkMemoryMeshShape, virtual function slot 7)

// The memory-backed mesh shape is not part of the shared headers, so only what this accessor
// touches is declared here.

class hkMemoryMeshShape
{
public:
    void* getMesh() const;

    unsigned char m_unk000[0x40];  // 0x00
    void* m_mesh;                  // 0x40: mesh pointer tagged with a user flag in bit 0
};

void* hkMemoryMeshShape::getMesh() const
{
    return (void*)((uintptr_t)m_mesh & ~(uintptr_t)1);
}
}   // namespace f4m_141f5ccd0

// @f4 0x141f5cce0
namespace f4m_141f5cce0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f5cce0();
};

int BGSActionData::FUN_141f5cce0() {
    return 0;
}
}   // namespace f4m_141f5cce0

// @f4 0x141f5ccf0
namespace f4m_141f5ccf0 {
// src: PC_PDB_2019 0x141f5ccf0

namespace hkMemoryMeshShape { struct Section; }

template <typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }

private:
    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template class hkArrayBase<hkMemoryMeshShape::Section>;
}   // namespace f4m_141f5ccf0

// @f4 0x141f5cd00
namespace f4m_141f5cd00 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1414b01e0(void*);

void FUN_141f5cd00(Object* apArg1)
{
    FUN_1414b01e0(&apArg1->m40);
}
}   // namespace f4m_141f5cd00

// @f4 0x141f5cd10
namespace f4m_141f5cd10 {
// Empty stub: returns immediately without touching any state.
void FUN_141f5cd10() {
}
}   // namespace f4m_141f5cd10

// @f4 0x141f5ce30
namespace f4m_141f5ce30 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned char u50;
	char pad51[0x7];
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	unsigned __int64 ue0;
	unsigned __int64 ue8;
	unsigned __int64 uf0;
	unsigned __int64 uf8;
	unsigned __int64 u100;
	unsigned __int64 u108;
	unsigned __int64 u110;
};

extern void* DAT_142ea3c08[];
void FUN_1418bb520(Object*, unsigned int);

Object* FUN_141f5ce30(Object* apThis)
{
	FUN_1418bb520(apThis, 0x7d);
	apThis->u50 = 1;
	apThis->pVtable = DAT_142ea3c08;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->ua8 = 0;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	apThis->ue0 = 0;
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf8 = 0;
	apThis->u100 = 0;
	apThis->u108 = 0;
	apThis->u110 = 0;
	return apThis;
}
}   // namespace f4m_141f5ce30

// @f4 0x141f5cf00
namespace f4m_141f5cf00 {
// src: PC_PDB_2019 0x141f5cf00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag);
    virtual ~hkbNode();
    uint8_t pad08[0x50];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag c0) : hkbNode(c0) {}


};

class BSAssignVariablesModifier : public hkbModifier
{
public:
    BSAssignVariablesModifier(hkFinishLoadedObjectFlag);

    float m_floatVariable1;   // 58
    float m_floatValue1;   // 5C
    float m_floatVariable2;   // 60
    float m_floatValue2;   // 64
    float m_floatVariable3;   // 68
    float m_floatValue3;   // 6C
    float m_floatVariable4;   // 70
    float m_floatValue4;   // 74
    float m_floatVariable5;   // 78
    float m_floatValue5;   // 7C
    float m_floatVariable6;   // 80
    float m_floatValue6;   // 84
    float m_floatVariable7;   // 88
    float m_floatValue7;   // 8C
    float m_floatVariable8;   // 90
    float m_floatValue8;   // 94
    float m_floatVariable9;   // 98
    float m_floatValue9;   // 9C
    float m_floatVariable10;   // A0
    float m_floatValue10;   // A4
    float m_floatVariable11;   // A8
    float m_floatValue11;   // AC
    float m_floatVariable12;   // B0
    float m_floatValue12;   // B4
    float m_floatVariable13;   // B8
    float m_floatValue13;   // BC
    float m_floatVariable14;   // C0
    float m_floatValue14;   // C4
    float m_floatVariable15;   // C8
    float m_floatValue15;   // CC
    float m_floatVariable16;   // D0
    float m_floatValue16;   // D4
    float m_floatVariable17;   // D8
    float m_floatValue17;   // DC
    float m_floatVariable18;   // E0
    float m_floatValue18;   // E4
    float m_floatVariable19;   // E8
    float m_floatValue19;   // EC
    float m_floatVariable20;   // F0
    float m_floatValue20;   // F4
    int m_intVariable1;   // F8
    int m_intValue1;   // FC
    int m_intVariable2;   // 100
    int m_intValue2;   // 104
    int m_intVariable3;   // 108
    int m_intValue3;   // 10C
    int m_intVariable4;   // 110
    int m_intValue4;   // 114
};

BSAssignVariablesModifier::BSAssignVariablesModifier(hkFinishLoadedObjectFlag aFlag)
    : hkbModifier(aFlag)
{
    if (aFlag.unk00) {
        *(uint8_t*)((uint8_t*)this + 0x43) = (uint8_t)0x7d;
    }
}
}   // namespace f4m_141f5cf00

// @f4 0x141f5cf40
namespace f4m_141f5cf40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // the TLS slot of the thread's memory router

struct Allocator_141f5cf40 {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct BSAssignVariablesModifier_141f5cf40;

void* FUN_141f5d0b0(void* memory, const BSAssignVariablesModifier_141f5cf40* source);

// src: RTTI (slot 15 of BSAssignVariablesModifier's vtable); the function's name is not known. Clones the modifier: a
// 0x118-byte block from the thread's heap, copy-constructed with FUN_141f5d0b0 (null when out of memory).
void* FUN_141f5cf40(const BSAssignVariablesModifier_141f5cf40* object)
{
    char* router = static_cast<char*>(TlsGetValue(DAT_145b02960));
    void* memory = (*reinterpret_cast<Allocator_141f5cf40**>(router + 0x58))->BlockAlloc(0x118);
    if (memory) {
        return FUN_141f5d0b0(memory, object);
    }
    return 0;
}
}   // namespace f4m_141f5cf40

// @f4 0x141f5cf90
namespace f4m_141f5cf90 {
void FUN_141f5cf90(int64_t argument1)



{

  if (*(char *)(argument1 + 0x50) != '\0') {

    *(uint32_t *)(argument1 + 0x58) = *(uint32_t *)(argument1 + 0x5c);

    *(uint32_t *)(argument1 + 0x60) = *(uint32_t *)(argument1 + 100);

    *(uint32_t *)(argument1 + 0x68) = *(uint32_t *)(argument1 + 0x6c);

    *(uint32_t *)(argument1 + 0x70) = *(uint32_t *)(argument1 + 0x74);

    *(uint32_t *)(argument1 + 0x78) = *(uint32_t *)(argument1 + 0x7c);

    *(uint32_t *)(argument1 + 0x80) = *(uint32_t *)(argument1 + 0x84);

    *(uint32_t *)(argument1 + 0x88) = *(uint32_t *)(argument1 + 0x8c);

    *(uint32_t *)(argument1 + 0x90) = *(uint32_t *)(argument1 + 0x94);

    *(uint32_t *)(argument1 + 0x98) = *(uint32_t *)(argument1 + 0x9c);

    *(uint32_t *)(argument1 + 0xa0) = *(uint32_t *)(argument1 + 0xa4);

    *(uint32_t *)(argument1 + 0xa8) = *(uint32_t *)(argument1 + 0xac);

    *(uint32_t *)(argument1 + 0xb0) = *(uint32_t *)(argument1 + 0xb4);

    *(uint32_t *)(argument1 + 0xb8) = *(uint32_t *)(argument1 + 0xbc);

    *(uint32_t *)(argument1 + 0xc0) = *(uint32_t *)(argument1 + 0xc4);

    *(uint32_t *)(argument1 + 200) = *(uint32_t *)(argument1 + 0xcc);

    *(uint32_t *)(argument1 + 0xd0) = *(uint32_t *)(argument1 + 0xd4);

    *(uint32_t *)(argument1 + 0xd8) = *(uint32_t *)(argument1 + 0xdc);

    *(uint32_t *)(argument1 + 0xe0) = *(uint32_t *)(argument1 + 0xe4);

    *(uint32_t *)(argument1 + 0xe8) = *(uint32_t *)(argument1 + 0xec);

    *(uint32_t *)(argument1 + 0xf0) = *(uint32_t *)(argument1 + 0xf4);

    *(uint32_t *)(argument1 + 0xf8) = *(uint32_t *)(argument1 + 0xfc);

    *(uint32_t *)(argument1 + 0x100) = *(uint32_t *)(argument1 + 0x104);

    *(uint32_t *)(argument1 + 0x108) = *(uint32_t *)(argument1 + 0x10c);

    *(uint32_t *)(argument1 + 0x110) = *(uint32_t *)(argument1 + 0x114);

  }

  return;

}
}   // namespace f4m_141f5cf90
