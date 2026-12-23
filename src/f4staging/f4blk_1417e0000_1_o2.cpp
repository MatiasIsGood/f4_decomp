// src/f4staging/f4blk_1417e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>

// @f4 0x1417e1020
namespace f4m_1417e1020 {
// 0x1417e1020

extern char DAT_14382a4d0[];

extern "C" int FUN_1417e1020(hkStreamWriter* self, int alignment, uint8_t fillChar) {
    int written = 0;
    int pos = self->tell();

    hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    hkInplaceArray<char, 32> buf;
    buf._setSize(alloc, alignment, fillChar);

    int rem = pos & (alignment - 1);
    if (rem != 0) {
        written = alignment - rem;
        self->write(buf.begin(), written);
    }

    buf._clearAndDeallocate(alloc);
    return written;
}
}   // namespace f4m_1417e1020

// @f4 0x1417e1130
namespace f4m_1417e1130 {
// src: PC_PDB_2019 0x1417e1130

extern uint8_t DAT_145b07dc0;

struct ConfigPart_1417e1130
{
    uint8_t unk00;                    
    uint8_t flag01;                   
    uint8_t unk02;                    
    uint8_t unk03;                    
};

struct Config_1417e1130
{
    uint32_t unk00;                   
    ConfigPart_1417e1130 part04;      
    uint64_t unk08;                   
    void* ptr10;                      
    void* ptr18;                      
    uint32_t count20;                 
};

struct Descriptor_1417e1130
{
    uint32_t magic00;                 
    uint32_t magic04;                 
    uint32_t value08;                 
    uint32_t count0c;                 
    uint8_t data10[4];                
    uint32_t arg14;                   
    uint8_t gap18[0x10];              
    uint8_t bits28[0x10];             
    uint32_t zero38;                  
    uint16_t unk3c;                   
    uint16_t unk3e;                   
};

struct Interval_1417e1130
{
    uint64_t unk00;                   
    uint32_t unk08;                   
    uint32_t unk0c;                   
};

struct RangeSet_1417e1130
{
    Interval_1417e1130 entries[4];    
    uint64_t tail;                    
};

struct Output_1417e1130
{
    uint8_t unk00[0x20];              
};

struct Owner_1417e1130
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void process(uint32_t* result, void* target, Descriptor_1417e1130* descriptor,
                         uint8_t* global, RangeSet_1417e1130* ranges) = 0;
};

void FUN_1416550c0(void* destination, int32_t value, uint32_t count);
void FUN_1416550a0(void* destination, const void* source, uint32_t count);
void FUN_1416549c0(void* destination, const void* source, uint32_t count);
void FUN_1417c6aa0(void* destination, uint32_t count);
void FUN_1417c5600(Output_1417e1130* output, void* target, bool flag);
void FUN_1417c5b60(Output_1417e1130* output, void* data, uint32_t count);
void FUN_1417e1020(void* target, uint32_t count, uint32_t flags);
void FUN_1417c58a0(Output_1417e1130* output);
void FUN_141934950(RangeSet_1417e1130* ranges);

void FUN_1417e1130(Owner_1417e1130* owner, void* target, Config_1417e1130* config, uint32_t arg4)
{
    Descriptor_1417e1130 descriptor;
    FUN_1416550c0(&descriptor, -1, 0x40);

    descriptor.magic00 = 0x57e0e057;
    descriptor.magic04 = 0x10c0c010;
    descriptor.bits28[0] = 0;
    descriptor.zero38 = 0;
    descriptor.value08 = config->unk00;
    descriptor.count0c = 0xb;
    FUN_1416550a0(descriptor.data10, &config->part04, 4);
    descriptor.arg14 = arg4;
    descriptor.unk3c = 0x15;
    uint16_t raw = static_cast<uint16_t>(config->count20);
    descriptor.unk3e = static_cast<uint16_t>((raw + raw + 15) & 0xfff0);

    if (!config->ptr10)
        FUN_1417c6aa0(descriptor.bits28, 0x10);
    else
        FUN_1416549c0(descriptor.bits28, config->ptr10, 0x10);

    RangeSet_1417e1130 ranges = {
        { { 0, 0, 0x80000000 }, { 0, 0, 0x80000000 }, { 0, 0, 0x80000000 }, { 0, 0, 0x80000000 } },
        0
    };
    uint32_t result;

    owner->process(&result, target, &descriptor, &DAT_145b07dc0, &ranges);

    if (config->count20 != 0)
    {
        Output_1417e1130 output;
        FUN_1417c5600(&output, target, config->part04.flag01 != 1);
        FUN_1417c5b60(&output, config->ptr18, config->count20);
        FUN_1417e1020(target, 0x10, 0);
        FUN_1417c58a0(&output);
    }

    FUN_141934950(&ranges);
}
}   // namespace f4m_1417e1130

// @f4 0x1417e1310
namespace f4m_1417e1310 {
extern void FUN_1416550c0(uint64_t, uint64_t, uint64_t);

void FUN_1417e1310(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        FUN_1416550c0((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(8));
      }
      argument1 = argument1 + 0x40;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_1417e1310

// @f4 0x1417e13f0
namespace f4m_1417e13f0 {
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Value, class Allocator>
class hkStorageStringMap;

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

private:
    struct Local;
    struct Global;
    struct Finish;
    struct Import;

    hkArray<Local, hkContainerHeapAllocator> m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

namespace hkTrait
{
template <bool Value>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void destruct(Element* elements, int count, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x1417e13f0
template <>
void hkArrayUtil::destruct<hkRelocationInfo>(
    hkRelocationInfo* elements, int count, hkTrait::TraitBool<false>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hkRelocationInfo();
}
}   // namespace f4m_1417e13f0

// @f4 0x1417e1430
namespace f4m_1417e1430 {
struct hkPackfileSectionHeader
{
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    int m_pad[4];
};

template <typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

namespace
{
    // Number of bytes the array's elements occupy.
    // src: PC_PDB_2019 0x1417e1430
    template <typename T>
    int getArraySizeInBytes(hkArray<T, hkContainerHeapAllocator> const& a)
    {
        return a.getSize() * sizeof(T);
    }
}

// Instantiation of getArraySizeInBytes for section headers (the anonymous-namespace name is not addressable).
int FUN_1417e1430(hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> const& a)
{
    return getArraySizeInBytes(a);
}
}   // namespace f4m_1417e1430

// @f4 0x1417e1440
namespace f4m_1417e1440 {
// src: PC_PDB_2019 0x1417e1440

extern "C" void FUN_1417e1440(void* dst, const void* src)
{
    char* d = (char*)dst;
    const char* s = (const char*)src;
    for (int n = 32; n > 0; n -= 8)
    {
        *(unsigned long long*)d = *(const unsigned long long*)s;
        d += 8;
        s += 8;
    }
}
}   // namespace f4m_1417e1440

// @f4 0x1417e1470
namespace f4m_1417e1470 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1417e1470(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e1470

// @f4 0x1417e1490
namespace f4m_1417e1490 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1417e1490(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e1490

// @f4 0x1417e14b0
namespace f4m_1417e14b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1417e14b0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e14b0

// @f4 0x1417e14d0
namespace f4m_1417e14d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1417e14d0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e14d0

// @f4 0x1417e14f0
namespace f4m_1417e14f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1417e14f0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e14f0

// @f4 0x1417e1510
namespace f4m_1417e1510 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1417e1510(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e1510

// @f4 0x1417e1530
namespace f4m_1417e1530 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
};


Object* FUN_1417e1530(Object* apArg1, int apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->mc = 0x80000020;
    apArg1->m0 = &apArg1->m10;
    return apArg1;
}
}   // namespace f4m_1417e1530

// @f4 0x1417e1550
namespace f4m_1417e1550 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


Object* FUN_1417e1550(Object* apArg1, int apArg2, int apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m4 = apArg3;
    return apArg1;
}
}   // namespace f4m_1417e1550

// @f4 0x1417e15f0
namespace f4m_1417e15f0 {
void FUN_1416550c0(void* dst, int value, unsigned int count);

struct hkPackfileSectionHeader // src: PC_PDB_2019 0x1417e15f0
{
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    int m_pad[4];

    hkPackfileSectionHeader(); // src: PC_PDB_2019 0x1417e15f0
};

hkPackfileSectionHeader::hkPackfileSectionHeader()
{
    FUN_1416550c0(this, 0, 8);
}
}   // namespace f4m_1417e15f0

// @f4 0x1417e1610
namespace f4m_1417e1610 {
struct StreamWriter_1417e1610 {
    void* vtable;
    uint32_t status;
    uint32_t unk0c;
    void* stream;
    uint32_t result;
    uint32_t unk1c;
};

extern void* DAT_142dc9b68;

StreamWriter_1417e1610* FUN_1417e1610(StreamWriter_1417e1610* writer, void* stream)
{
    writer->status = 0xffff0001;
    writer->stream = stream;
    writer->vtable = &DAT_142dc9b68;
    void** vtable = *(void***)stream;
    writer->result = ((uint32_t(__fastcall*)(void*))vtable[9])(stream);
    return writer;
}
}   // namespace f4m_1417e1610

// @f4 0x1417e1650
namespace f4m_1417e1650 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e1650)

struct hkMemoryAllocator_1417e1650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e1650 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e1650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e1650*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e1650<Elem_1417e1650>;
}   // namespace f4m_1417e1650

// @f4 0x1417e16b0
namespace f4m_1417e16b0 {
// src: PC_PDB_2019 0x1417e16b0

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

private:
    void* m_a[2];
    void* m_b[2];
    void* m_c[2];
    void* m_d[2];
    void* m_map;
};

template <typename T>
inline void destructElements(T* p, int n)
{
    for (int i = n - 1; i >= 0; --i)
        p[i].~T();
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
    destructElements(m_data, m_size);

    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

template class hkArray<hkRelocationInfo, hkContainerHeapAllocator>;
}   // namespace f4m_1417e16b0

// @f4 0x1417e1750
namespace f4m_1417e1750 {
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

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1417e1750(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417e1750

// @f4 0x1417e17b0
namespace f4m_1417e17b0 {
// src: PC_PDB_2019 0x1417e17b0

struct hkPackfileWriterOptions {
    int m_flags;
};

struct hkPackfileSectionHeader {
    unsigned char m_data[64];
};

struct WriteLocation {
    unsigned char m_data[8];
};

struct hkRelocationInfo {
    ~hkRelocationInfo() throw();
    unsigned char m_data[72];
};

struct hkStringMapOperations {
    int m_ops;
};

struct hkContainerHeapAllocator {
    int m_alloc;
};

template <class OPS, class ALLOC>
struct hkCachedHashMap {
    ~hkCachedHashMap() throw();
    unsigned char m_data[24];
};

struct hkPlatformObjectWriter {
    virtual ~hkPlatformObjectWriter() throw();
    unsigned char m_data[24];
};

struct AllocatorVtbl {
    void* m_reserved[4];
    void (*m_deallocate)(void* allocator, void* block, uint32_t size);
};

struct AllocatorObject {
    AllocatorVtbl* m_vtable;
};

extern AllocatorObject DAT_14382a4d0;

template <class T>
struct Array {
    __forceinline ~Array() throw() {
        T* data = m_data;
        for (int i = m_count - 1; i >= 0; --i) {
            data[i].~T();
        }
        int capacity = m_capacity;
        m_count = 0;
        if (capacity >= 0) {
            AllocatorObject* allocator = &DAT_14382a4d0;
            allocator->m_vtable->m_deallocate(allocator, m_data,
                                             static_cast<uint32_t>(capacity & 0x3fffffff) *
                                                 static_cast<uint32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacity = 0x80000000;
    }
    T* m_data;
    int m_count;
    int m_capacity;
};

namespace hkBinaryPackfileWriter {

struct SaveContext {
    ~SaveContext() throw();
    const hkPackfileWriterOptions& m_options;
    Array<hkPackfileSectionHeader> m_sectionHeaders;
    Array<WriteLocation> m_locations;
    void* m_stream;
    hkPlatformObjectWriter m_writer;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_usedClassNames;
    Array<hkRelocationInfo> m_relocsBySect;
    int m_endianSwapRequired;
};

hkBinaryPackfileWriter::SaveContext::~SaveContext() throw() {}

}  // namespace hkBinaryPackfileWriter
}   // namespace f4m_1417e17b0

// @f4 0x1417e18d0
namespace f4m_1417e18d0 {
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

void FUN_1417e18d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417e18d0

// @f4 0x1417e1920
namespace f4m_1417e1920 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417e1920(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x48));
  }
  return;
}
}   // namespace f4m_1417e1920

// @f4 0x1417e1960
namespace f4m_1417e1960 {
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

void FUN_1417e1960(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417e1960

// @f4 0x1417e1a10
namespace f4m_1417e1a10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1417dfe50(void* self);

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

hkObj* target_1417e1a10(hkObj* self, uint32_t flags) {
    FUN_1417dfe50(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417e1a10

// @f4 0x1417e1a70
namespace f4m_1417e1a70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141934950(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1417e1a70(void* self, uint32_t flags) {
    FUN_141934950(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x48);
    }
    return self;
}
}   // namespace f4m_1417e1a70

// @f4 0x1417e1ac0
namespace f4m_1417e1ac0 {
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

hkObj* target_1417e1ac0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417e1ac0

// @f4 0x1417e1b30
namespace f4m_1417e1b30 {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

namespace
{
    // 8 bytes (the array frees capacity * 8); fields unknown.
    struct WriteLocation
    {
        void* unk00;
    };
}

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not the array's to free.  src: function signature from the pack (0x1417e1b30)
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<WriteLocation>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1417e1b30

// @f4 0x1417e1b90
namespace f4m_1417e1b90 {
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

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

// src: PC_PDB_2019 0x1417e1b90
template <>
void hkArrayBase<hkRelocationInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkRelocationInfo>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1417e1b90

// @f4 0x1417e1c20
namespace f4m_1417e1c20 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_1417e1c20(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_1417e1c20

// @f4 0x1417e1c70
namespace f4m_1417e1c70 {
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

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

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
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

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

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

class hkRelocationInfo
{
public:
    struct Local
    {
    public:
        void* unk00;
    };
};

// src: PC_PDB_2019 0x1417e1c70
template <>
void hkArrayBase<hkRelocationInfo::Local>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Local const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Local)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Local>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_1417e1c70

// @f4 0x1417e1cc0
namespace f4m_1417e1cc0 {
struct HashSlot_1417e1cc0
{
    uint32_t value;
};

struct HashTable_1417e1cc0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1417e1cc0* slot, void* key, HashTable_1417e1cc0* table, int capacity, int mode);

HashSlot_1417e1cc0* FUN_1417e1cc0(HashTable_1417e1cc0* table, HashSlot_1417e1cc0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417e1cc0

// @f4 0x1417e1d10
namespace f4m_1417e1d10 {
struct HashSlot_1417e1cc0;
struct HashTable_1417e1cc0;

struct HashSlot_1417e1d10
{
    uint32_t value;
};

struct HashTable_1417e1d10
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1417e1cc0*,void*,HashTable_1417e1cc0*,int,int);

HashSlot_1417e1d10* FUN_1417e1d10(HashTable_1417e1d10* table, HashSlot_1417e1d10* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1417e1cc0*)slot, key, (HashTable_1417e1cc0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417e1d10

// @f4 0x1417e1d60
namespace f4m_1417e1d60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417e1d60 {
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

// src: PC_PDB_2019 0x1417e1d60
template <>
hkResult hkArrayBase<Elem_1417e1d60>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417e1d60)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417e1d60

// @f4 0x1417e1db0
namespace f4m_1417e1db0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417e1db0 {
    uint8_t unk00[72];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1db0
template <>
hkResult hkArrayBase<Elem_1417e1db0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417e1db0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417e1db0

// @f4 0x1417e1e00
namespace f4m_1417e1e00 {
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

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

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
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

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

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1417e1e00
template <>
void hkArrayBase<char>::_setSize(hkMemoryAllocator& alloc, int n, char const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(char)));
    }
    hkArrayUtil::destruct<char>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<char>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_1417e1e00

// @f4 0x1417e1e90
namespace f4m_1417e1e90 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417e1e90 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1e90
template <>
void hkArrayBase<Elem_1417e1e90>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417e1e90)));
    }
    m_size = n;
}
}   // namespace f4m_1417e1e90

// @f4 0x1417e1ef0
namespace f4m_1417e1ef0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417e1ef0 {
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

// src: PC_PDB_2019 0x1417e1ef0
template <>
void hkArrayBase<Elem_1417e1ef0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417e1ef0)));
    }
    m_size = n;
}
}   // namespace f4m_1417e1ef0

// @f4 0x1417e1ff0
namespace f4m_1417e1ff0 {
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
    // src: PC_PDB_2019 0x1417e1ff0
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

template<typename V>
class hkStringMap;

class hkRelocationInfo
{
public:
    struct Local
    {
        unsigned int m_fromOffset;
        unsigned int m_toOffset;
    };

    struct Global
    {
        unsigned int m_fromOffset;
        void*        m_toAddress;
    };

    struct Finish
    {
        unsigned int m_fromOffset;
        const char*  m_className;
    };

    struct Import
    {
        unsigned int m_fromOffset;
        const char*  m_identifier;
    };

    hkRelocationInfo() : m_pool(0) {}
    ~hkRelocationInfo();

    hkArray<Local, hkContainerHeapAllocator>  m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStringMap<int>*                         m_pool;
};

template void hkArrayBase<hkRelocationInfo>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1417e1ff0
