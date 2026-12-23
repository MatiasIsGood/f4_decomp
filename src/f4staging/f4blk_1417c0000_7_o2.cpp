// src/f4staging/f4blk_1417c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1417c70a0
namespace f4m_1417c70a0 {
extern const char* FUN_1414ff3b0(void* object);
extern int FUN_141654840(const char* name, const char* kind);
extern void* FUN_1417c8e30(void* table, const char* name, uint32_t index);
extern uint32_t FUN_1414fff60(void* object, uint32_t index);
extern void FUN_1416de070(void* string, void* buffer, uint32_t capacity);
extern void* FUN_14174d030(void* string, const char* text);
extern int FUN_1416de030(uint32_t code, void* buffer, const char* file, uint32_t line);
extern void FUN_1416de130(void* string);
extern int FUN_1416dc990(void* list, void* object, int64_t index);
extern void FUN_1416dca50(void* list, void* key, void* value, int64_t param);
extern void FUN_1417c8ee0(void* table, const char* name, void* object);

extern const char DAT_142dc7788;
extern const char DAT_142dc7790;
extern const char DAT_142dc77c0;
extern const char DAT_142dc7828;
extern const char DAT_14382a4d0;

struct PackfileWriter_1417c70a0
{
    uint8_t unk00[0x20];   
    void* list20;          
    uint8_t unk28[0x28];   
    void* table50;         
    uint8_t unk58[0x10];   
    void* list68;          
};

struct Message_1417c70a0
{
    uint8_t unk00[0x20];   
};

int FUN_1417c70a0(PackfileWriter_1417c70a0* writer, void* metadata, void* candidate)
{
    if (!FUN_141654840(FUN_1414ff3b0(candidate), &DAT_142dc7788))
    {
        void* found = FUN_1417c8e30(&writer->table50, FUN_1414ff3b0(metadata), 0);
        if (found != 0)
        {
            uint32_t existing = FUN_1414fff60(found, 0);
            uint32_t current = FUN_1414fff60(metadata, 0);
            if (current != existing)
            {
                Message_1417c70a0 message;
                char buffer[0x200];
                FUN_1416de070(&message, buffer, 0x200);
                const char* name = FUN_1414ff3b0(metadata);
                void* msg = FUN_14174d030(&message, &DAT_142dc7790);
                msg = FUN_14174d030(msg, name);
                FUN_14174d030(msg, &DAT_142dc77c0);
                if (FUN_1416de030(0x2518721c, buffer, &DAT_142dc7828, 0xb8) != 0)
                    __debugbreak();
                FUN_1416de130(&message);
            }
            int index = FUN_1416dc990(&writer->list20, found, -1);
            FUN_1416dca50(&writer->list20, (void *)(&DAT_14382a4d0), metadata, (int64_t)index);
            FUN_1416dca50(&writer->list68, (void *)(&DAT_14382a4d0), metadata, (int64_t)found);
            return 0;
        }
        FUN_1417c8ee0(&writer->table50, FUN_1414ff3b0(metadata), metadata);
        return 1;
    }
    return 1;
}
}   // namespace f4m_1417c70a0

// @f4 0x1417c7230
namespace f4m_1417c7230 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator singleton

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

struct hkResult
{
    hkResult() : m_enum(0) {}
    int m_enum;
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkResult get(uint64_t key, uint64_t* out) const;
    void insert(uint64_t key, uint64_t value);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
};

char* FUN_141654fb0(const char* s);   // hkString::strDup

class hkPackfileWriter
{
public:
    unsigned int sectionTagToIndex(const char* sectionTag);

    char pad00[0x78];
    hkArray<char*> m_knownSections;                                          // 0x78
    hkStringMap<int, hkContainerHeapAllocator> m_sectionTagToIndex;          // 0x88
};

// src: PC_PDB_2019 0x1417c7230
unsigned int hkPackfileWriter::sectionTagToIndex(const char* sectionTag)
{
    uint64_t index;
    if (m_sectionTagToIndex.get((uint64_t)sectionTag, &index).m_enum == 0)
        return (unsigned int)index;
    char* dup = FUN_141654fb0(sectionTag);
    int newIndex = m_knownSections.getSize();
    m_sectionTagToIndex.insert((uint64_t)dup, newIndex);
    m_knownSections.pushBack(dup);
    return newIndex;
}
}   // namespace f4m_1417c7230

// @f4 0x1417c72f0
namespace f4m_1417c72f0 {
// hkPlanarPrelude.h only forward-declares hkClass; the exact-class query needs its hasVtable().
class hkClass
{
public:
    hkBool hasVtable() const;
};

// The engine's vtable-to-class registry; the headers only forward-declare it. getClassFromVirtualInstance
// is the seventh vtable slot (offset 0x30) behind the destructor and five other virtuals.
class hkVtableClassRegistry
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual const hkClass* getClassFromVirtualInstance(const void* instance) const;
};

// src: PDB 1.10.155 getExactClass
const hkClass* FUN_1417c72f0(const void* instance, const hkClass* klass, const hkVtableClassRegistry* registry)
{
    if (klass->hasVtable())
    {
        if (registry)
            return registry->getClassFromVirtualInstance(instance);
        else
            return 0;
    }

    return klass;
}
}   // namespace f4m_1417c72f0

// @f4 0x1417c7810
namespace f4m_1417c7810 {
// src: PC_PDB_2019 0x1417c7810

struct hkStringMapOperations
{
    bool m_caseSensitive;
};

struct hkContainerHeapAllocator
{
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void FUN_1417c88c0(Ops ops);

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

template <typename T, typename Alloc>
class hkStringMap
{
public:
    hkStringMap()
    {
        m_map.FUN_1417c88c0(hkStringMapOperations());
    }

private:
    hkCachedHashMap<hkStringMapOperations, Alloc> m_map;
};

template class hkStringMap<unsigned int, hkContainerHeapAllocator>;
}   // namespace f4m_1417c7810

// @f4 0x1417c7880
namespace f4m_1417c7880 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void blockFree(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator {
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <class T, class A>
class hkArray {
public:
    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c7880
template <>
hkArray<char*, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(char*));
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace f4m_1417c7880

// @f4 0x1417c78e0
namespace f4m_1417c78e0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1417c78e0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, int bytes);
};

extern uint8_t DAT_14382a4d0;

// A 16-byte array element.
struct Element_1417c78e0
{
    float components[4];
};

// A heap array: its block, the number of elements in use, and the capacity
// with the top bit set when the array does not own the block.
struct Object2_1417c78e0
{
    Element_1417c78e0* data;
    int size;
    int capacityAndFlags;
};

// Empties the array and returns its block to the heap when the array owns it.
void FUN_1417c78e0(Object2_1417c78e0* array)
{
    int capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        int bytes = (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_1417c78e0);
        Object_1417c78e0* allocator = reinterpret_cast<Object_1417c78e0*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_1417c78e0

// @f4 0x1417c7940
namespace f4m_1417c7940 {
// src: PC_PDB_2019 0x1417c7940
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

namespace hkRelocationInfo
{
	struct Global
	{
		char m_pad[32];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1417c7940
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

// src: PC_PDB_2019 0x1417c7940
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1417c7940

// @f4 0x1417c79a0
namespace f4m_1417c79a0 {
// src: PC_PDB_2019 0x1417c79a0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkRelocationInfo
{
	struct Import
	{
	public:
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1417c79a0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1417c79a0

// @f4 0x1417c7a00
namespace f4m_1417c7a00 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1417c7a00 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1417c7a00 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_1417c7a00(PointerArray_1417c7a00* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1417c7a00* allocator = reinterpret_cast<Object_1417c7a00*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417c7a00

// @f4 0x1417c7a60
namespace f4m_1417c7a60 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {
    };
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

class hkPackfileWriter {
public:
    // A write that is waiting for its target (40 bytes).
    struct PendingWrite {
        const void* m_pointer;
        const void* m_class;
        const void* m_target;
        int m_offset;
        int m_section;
        int m_kind;
        int m_padding;
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x1417c7a60
template <>
hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::~hkArray()
{
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkPackfileWriter::PendingWrite)));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1417c7a60

// @f4 0x1417c7ac0
namespace f4m_1417c7ac0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1417c7ac0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1417c7ac0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_1417c7ac0(PointerArray_1417c7ac0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1417c7ac0* allocator = reinterpret_cast<Object_1417c7ac0*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417c7ac0

// @f4 0x1417c7b90
namespace f4m_1417c7b90 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417c7b90(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417c7b90

// @f4 0x1417c7bc0
namespace f4m_1417c7bc0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417c7bc0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417c7bc0

// @f4 0x1417c7bf0
namespace f4m_1417c7bf0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417c7bf0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417c7bf0

// @f4 0x1417c7c20
namespace f4m_1417c7c20 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417c7c20(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417c7c20

// @f4 0x1417c7c50
namespace f4m_1417c7c50 {
class Allocator_1417c7c50 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0;

void FUN_1416dc710(void* obj, void* allocator);
void FUN_1416dc570(void* obj);

struct BufferOwner_1417c7c50 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void FUN_1417c7c50(BufferOwner_1417c7c50* buffer)
{
    FUN_1416dc710(&buffer->unk10, reinterpret_cast<Allocator_1417c7c50*>(&DAT_14382a4d0));
    FUN_1416dc570(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1417c7c50* allocator = reinterpret_cast<Allocator_1417c7c50*>(&DAT_14382a4d0);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417c7c50

// @f4 0x1417c7ce0
namespace f4m_1417c7ce0 {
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

void FUN_1417c7ce0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417c7ce0

// @f4 0x1417c7d70
namespace f4m_1417c7d70 {
extern uint32_t DAT_145b02960;

struct TlsContext_1417c7d70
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
    uint64_t unk50;
    void* unk58;
};

struct TlsDispatcher_1417c7d70
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t value);
};

struct Object_1417c7d70
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

void FUN_1417c6550(Object_1417c7d70* object);

Object_1417c7d70* FUN_1417c7d70(Object_1417c7d70* object, uint32_t flag)
{
    FUN_1417c6550(object);

    if (flag & 1)
    {
        uint32_t value = 0x138;
        if (object->unk0a != 0xffff)
            value = object->unk0a;

        TlsContext_1417c7d70* context = (TlsContext_1417c7d70*)TlsGetValue(DAT_145b02960);
        TlsDispatcher_1417c7d70* dispatcher = (TlsDispatcher_1417c7d70*)context->unk58;
        dispatcher->unk10(object, value);
    }

    return object;
}
}   // namespace f4m_1417c7d70

// @f4 0x1417c7de0
namespace f4m_1417c7de0 {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

template <class T>
class hkArrayBase
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c7de0
template <>
void hkArrayBase<char*>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(char*)));
	m_data = 0;
	m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace f4m_1417c7de0

// @f4 0x1417c7e40
namespace f4m_1417c7e40 {
// src: PC_PDB_2019 0x1417c7e40
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkRelocationInfo
{
	struct Finish
	{
		char m_pad[16];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417c7e40
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkRelocationInfo::Finish>;
}   // namespace f4m_1417c7e40

// @f4 0x1417c7ea0
namespace f4m_1417c7ea0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

class hkRelocationInfo
{
public:
	struct Global
	{
		uint32_t m_fromOffset;  // 00
		uint32_t pad04;         // 04
		void* m_toAddress;      // 08
		const void* m_toClass;  // 10
		uint64_t unk18;         // 18
	};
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

// src: PC_PDB_2019 0x1417c7ea0
template <>
void hkArrayBase<hkRelocationInfo::Global>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkRelocationInfo::Global));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1417c7ea0

// @f4 0x1417c7f00
namespace f4m_1417c7f00 {
// src: PC_PDB_2019 0x1417c7f00
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkRelocationInfo
{
	struct Import
	{
		char m_pad[16];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417c7f00
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkRelocationInfo::Import>;
}   // namespace f4m_1417c7f00

// @f4 0x1417c7f60
namespace f4m_1417c7f60 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1417c7f60(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417c7f60

// @f4 0x1417c7fc0
namespace f4m_1417c7fc0 {
class Object_1417c7fc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_1417c7fc0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1417c7fc0(Object2_1417c7fc0* buffer, Object_1417c7fc0* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace f4m_1417c7fc0
