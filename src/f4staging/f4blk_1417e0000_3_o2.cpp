// src/f4staging/f4blk_1417e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>

// @f4 0x1417e3080
namespace f4m_1417e3080 {
class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    unsigned short m_externalCount, m_memSize;
    int m_count;
    void addExternalReference() { ++m_externalCount; ++m_count; }
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    hkDataObject(const hkDataObject& rhs) : m_impl(rhs.m_impl) { if (m_impl) m_impl->addExternalReference(); }
    ~hkDataObject() throw() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataArrayImpl;
struct ArrayMethods {
    void* accessors[22];
    void (*setObject)(hkDataArrayImpl*, int, hkDataObjectImpl*);
};
class hkDataArrayImpl { public: const ArrayMethods* methods; };
class hkDataArray_Value {
public:
    hkDataArrayImpl* m_impl;
    int m_index;
    void operator=(const hkDataObject& obj) const {
        m_impl->methods->setObject(m_impl, m_index, obj.m_impl);
    }
};
class hkDataObject_Value { public: hkDataObjectImpl* m_impl; const void* m_handle; };
class hkDataClassImpl;
class hkIArchive {
public:
    void readArrayGeneric(void*, int, int);
    unsigned char read8() {
        unsigned char byte;
        readArrayGeneric(&byte, 1, 1);
        return byte;
    }
    void* m_stream;
    char archiveState[0x10];
};
namespace {
struct PendingReferences {
    hkArray<hkDataArray_Value> m_arrayValues;
    hkArray<hkDataObject_Value> m_objectValues;
    void add(hkDataArray_Value value) { m_arrayValues.pushBack(value); }
    static void* operator new(size_t size) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};
class Reader {
public:
    int m_version;
    hkIArchive m_archive;
    char stringAndClassTables[0x60 - 0x20];
    hkArray<hkDataObject> m_rememberedObjects;
    hkPointerMap<int,PendingReferences*> m_pending;
    hkDataObject FUN_1417e6fa0(int, const hkDataClassImpl*) throw();
    __forceinline int readInt() {
        unsigned byte = m_archive.read8();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read8();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        return negative ? -static_cast<int>(magnitude) : static_cast<int>(magnitude);
    }
    template<class Value> void readObjectIntoValue(Value value) throw();
};
// src: PC_PDB_2019 0x1417e3080
template<> void Reader::readObjectIntoValue<hkDataArray_Value>(hkDataArray_Value value) throw() {
    if (m_version >= 2) {
        int id = readInt();
        if (id < m_rememberedObjects.getSize()) {
            hkDataObject found = m_rememberedObjects[id];
            value = found;
        } else {
            hkPointerMap<int, PendingReferences*>::Iterator where = m_pending.findOrInsertKey(id, 0);
            PendingReferences* pending = m_pending.getValue(where);
            if (!pending) {
                pending = new PendingReferences;
                m_pending.setValue(where, pending);
            }
            pending->add(value);
        }
    } else {
        hkDataObject obj = FUN_1417e6fa0(0, 0);
        value = obj;
    }
}
}
}   // namespace f4m_1417e3080

// @f4 0x1417e3560
namespace f4m_1417e3560 {
// The heap every buffer's block comes from.
class Allocator;

extern uint32_t DAT_14382a4c8;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_1417e3560 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_1417e3560 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_1417e3560& heap, int& count)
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
ItemArray_1417e3560* FUN_1417e3560(ItemArray_1417e3560* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_1417e3560::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_1417e3560::Allocate(*reinterpret_cast<BufferHeap_1417e3560*>(reinterpret_cast<Allocator*>(&DAT_14382a4c8)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_1417e3560::kNotOwned);
    return array;
}
}   // namespace f4m_1417e3560

// @f4 0x1417e37b0
namespace f4m_1417e37b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* object = m_cur;
        void* nextObject = static_cast<char*>(object) + numBytes;
        if (numBytes <= m_slabSize && nextObject <= m_end) {
            m_cur = nextObject;
            return object;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
public:
    uint64_t unk00;
    uint64_t unk08;
    int m_slabSize;   // 10
    int unk14;
    void* m_cur;      // 18
    void* m_end;      // 20
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;   // 00
};
struct hkContainerHeapAllocator {};
template <typename T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
};
struct hkDataClass_MemberInfo {
    uint64_t a, b, c, d;
};
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    hkLocalArray(int capacity);
    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

// src: PC_PDB_2019 0x1417e37b0
template <>
hkLocalArray<hkDataClass_MemberInfo>::hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    hkDataClass_MemberInfo* p = capacity ? static_cast<hkDataClass_MemberInfo*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(capacity * sizeof(hkDataClass_MemberInfo))) : 0;
    this->m_data = p;
    m_localMemory = p;
    this->m_capacityAndFlags = capacity | hkArrayBase<hkDataClass_MemberInfo>::DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1417e37b0

// @f4 0x1417e3a50
namespace f4m_1417e3a50 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4c8;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1417e3a50(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4c8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417e3a50

// @f4 0x1417e3ab0
namespace f4m_1417e3ab0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4c8;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_1417e3ab0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4c8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417e3ab0

// @f4 0x1417e3b10
namespace f4m_1417e3b10 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3b10)

struct hkMemoryAllocator_1417e3b10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e3b10 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e3b10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e3b10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e3b10<Elem_1417e3b10>;
}   // namespace f4m_1417e3b10

// @f4 0x1417e3b70
namespace f4m_1417e3b70 {
// src: PC_PDB_2019 0x1417e3b70

class hkDataObjectImpl;

// Havok's memory interface. The shared headers do not describe it, so only the
// part that the array destructor reaches is declared here.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& numBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The heap allocator the engine's containers are released through.
struct hkContainerHeapAllocator : hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& numBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    static void deallocate(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

inline void hkContainerHeapAllocator::deallocate(void* p, int numBytes)
{
    hkMemoryAllocator& memory = DAT_14382a4d0;
    memory.bufFree(p, numBytes);
}

template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    ~hkArray();
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        Allocator::deallocate(m_data, getCapacity() * sizeof(T));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}

template class hkArray<hkDataObjectImpl*, hkContainerHeapAllocator>;
}   // namespace f4m_1417e3b70

// @f4 0x1417e3bd0
namespace f4m_1417e3bd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3bd0)

struct hkMemoryAllocator_1417e3bd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e3bd0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e3bd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e3bd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e3bd0<Elem_1417e3bd0>;
}   // namespace f4m_1417e3bd0

// @f4 0x1417e3c30
namespace f4m_1417e3c30 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3c30)

struct hkMemoryAllocator_1417e3c30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e3c30 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1417e3c30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e3c30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e3c30<Elem_1417e3c30>;
}   // namespace f4m_1417e3c30

// @f4 0x1417e3c90
namespace f4m_1417e3c90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3c90)

struct hkMemoryAllocator_1417e3c90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e3c90 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417e3c90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e3c90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e3c90<Elem_1417e3c90>;
}   // namespace f4m_1417e3c90

// @f4 0x1417e3cf0
namespace f4m_1417e3cf0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3cf0)

struct hkMemoryAllocator_1417e3cf0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e3cf0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417e3cf0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e3cf0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e3cf0<Elem_1417e3cf0>;
}   // namespace f4m_1417e3cf0

// @f4 0x1417e3e40
namespace f4m_1417e3e40 {
template <typename T> class hkLocalArray;

class hkLifoAllocator
{
protected:
    void slowBlockFree(void* block, int numBytes);
    template <typename T> friend class hkLocalArray;
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkDataClass_MemberInfo
{
public:
    char data[32];
};

template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T* m_localMemory;           // 0x10
    int m_initialCapacity;      // 0x18
};

extern uint32_t DAT_145b02960;
extern hkMemoryAllocator DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// src: PC_PDB_2019 0x1417e3e40
template <>
hkLocalArray<hkDataClass_MemberInfo>::~hkLocalArray()
{
    hkDataClass_MemberInfo* local = m_localMemory;
    if (local == m_data)
        m_size = 0;
    int bytes = (m_initialCapacity * (int)sizeof(hkDataClass_MemberInfo) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        allocator->slowBlockFree(local, aligned);
    else
        allocator->current = (char*)local;
    int flags = m_capacityAndFlags;
    m_size = 0;
    if (flags >= 0)
    {
        hkMemoryAllocator& container = DAT_14382a4d0;
        container.bufFree(m_data, (flags & 0x3fffffff) * (int)sizeof(hkDataClass_MemberInfo));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1417e3e40

// @f4 0x1417e3f00
namespace f4m_1417e3f00 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1417e3f00(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1417e3f00

// @f4 0x1417e3f30
namespace f4m_1417e3f30 {
extern unsigned char DAT_14382a4d0[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

struct ForwardReferenceEntry
{
    uint8_t data[0x10];
};

template <typename T>
struct hkInplaceArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct ForwardReferences
{
    hkInplaceArray<ForwardReferenceEntry> m0;
    hkInplaceArray<ForwardReferenceEntry> m10;

    ~ForwardReferences();
};

// src: PC_PDB_2019 0x1417e3f30
ForwardReferences::~ForwardReferences()
{
    m10.clearAndDeallocate();
    m0.clearAndDeallocate();
}
}   // namespace f4m_1417e3f30

// @f4 0x1417e3fc0
namespace f4m_1417e3fc0 {
extern unsigned __int64 DAT_14382a4c8;

// hkArray<unsigned char, hkContainerTempAllocator>: buffer pointer, element
// count, and a capacity/flags word.  // src: PDB 1.10.155
struct HkArrayBuffer
{
    unsigned char* m_data;    // 0x0
    int m_size;               // 0x8
    int m_capacityAndFlags;   // 0xc
};

struct HkContainerTempAllocatorVtable
{
    void* reserved[4];        // 0x00 .. 0x1f
    void (*bufFree)(void* allocator, void* data, unsigned int byteCount); // 0x20
};

struct hkIArchive;

// IntReader reads tagged integers from an hkIArchive; m_buffer holds the bytes
// it has read ahead.  // src: PDB 1.10.155
namespace {
struct IntReader
{
    int m_remaining;                    // 0x0
    hkIArchive* m_archive;              // 0x8
    const unsigned __int8* m_cur;       // 0x10
    const unsigned __int8* m_end;       // 0x18
    HkArrayBuffer m_buffer;             // 0x20
    ~IntReader();
};
}

// `anonymous namespace'::IntReader::~IntReader  // src: PC_PDB_2019 0x1417e3fc0
IntReader::~IntReader()
{
    int capacityAndFlags = m_buffer.m_capacityAndFlags;
    m_buffer.m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((HkContainerTempAllocatorVtable*)DAT_14382a4c8)->bufFree(
            &DAT_14382a4c8, m_buffer.m_data, capacityAndFlags & 0x3fffffff);
        m_buffer.m_data = nullptr;
        m_buffer.m_capacityAndFlags = 0x80000000;
    }
    else
    {
        m_buffer.m_data = nullptr;
        m_buffer.m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_1417e3fc0
