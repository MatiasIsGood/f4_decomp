// src/f4staging/f4blk_1417e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1417e4160
namespace f4m_1417e4160 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417e4160(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_1417e4160

// @f4 0x1417e4190
namespace f4m_1417e4190 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417e4190(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1417e4190

// @f4 0x1417e41d0
namespace f4m_1417e41d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

struct hkReferencedObject {
    uint8_t pad00[0x0a];
    uint16_t m_memSizeAndFlags;
};

class hkBinaryTagfileReader {
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x1417e41d0
void hkBinaryTagfileReader::operator delete(void* p, unsigned __int64 nbytes) {
    hkReferencedObject* obj = static_cast<hkReferencedObject*>(p);
    if (obj->m_memSizeAndFlags != 0xffff) {
        nbytes = obj->m_memSizeAndFlags;
    }
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    router->m_heap->blockFree(p, static_cast<int>(nbytes));
}
}   // namespace f4m_1417e41d0

// @f4 0x1417e43a0
namespace f4m_1417e43a0 {
extern uint32_t DAT_145b02960;

void FUN_1417e3f30(void* object);

struct TlsContext_1417e43a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_1417e43a0
{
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
    TlsContext_1417e43a0* context;
};

void* FUN_1417e43a0(void* object, uint32_t flags)
{
    FUN_1417e3f30(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock_1417e43a0* tls = (TlsBlock_1417e43a0*)TlsGetValue(DAT_145b02960);
        tls->context->unk10(object, 0x20);
    }

    return object;
}
}   // namespace f4m_1417e43a0

// @f4 0x1417e43f0
namespace f4m_1417e43f0 {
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

hkObj* target_1417e43f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417e43f0

// @f4 0x1417e4470
namespace f4m_1417e4470 {
// src: PDB 1.10.155
typedef char* CharPtr;

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_1417e4470(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<CharPtr>::_append_1417e4470(hkMemoryAllocator& alloc, const CharPtr* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    CharPtr* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        dst[i] = t[i];
    }
    m_size = newSize;
}
}   // namespace f4m_1417e4470

// @f4 0x1417e4510
namespace f4m_1417e4510 {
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

void FUN_1417e4510(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1417e4510

// @f4 0x1417e4570
namespace f4m_1417e4570 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417e4570)

struct hkMemoryAllocator_1417e4570 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417e4570 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1417e4570 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417e4570& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417e4570<Elem_1417e4570>;
}   // namespace f4m_1417e4570

// @f4 0x1417e45d0
namespace f4m_1417e45d0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417e45d0)

struct hkMemoryAllocator_1417e45d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417e45d0 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1417e45d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417e45d0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417e45d0<Elem_1417e45d0>;
}   // namespace f4m_1417e45d0

// @f4 0x1417e4630
namespace f4m_1417e4630 {
struct Reader_1417e4630 {
    int32_t count;               
    uint32_t unk04;              
    void* source;                
    uint8_t* cursor;             
    uint8_t* end;                
    uint8_t* base;               
    int32_t storedCount;         
};
void FUN_1419413e0(void*,float*,int,int);

uint8_t FUN_1417e4630(Reader_1417e4630* reader)
{
    int32_t count = reader->count;
    reader->storedCount = count;
    FUN_1419413e0(reader->source, (float*)reader->base, 1, count);
    uint8_t* base = reader->base;
    (&reader->cursor)[0] = base;
    reader->end = base + reader->storedCount;
    uint8_t result = *base;
    reader->cursor = base + 1;
    return result;
}
}   // namespace f4m_1417e4630

// @f4 0x1417e4680
namespace f4m_1417e4680 {
// addr: 0x1417e4680
// src: reasoned

struct TwoQwordEntry_1417e4680
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_1417e4680
{
    TwoQwordEntry_1417e4680* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_1417e4680(TwoQwordEntryArray_1417e4680* array, void* lock, const TwoQwordEntry_1417e4680* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x10);

    TwoQwordEntry_1417e4680* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417e4680

// @f4 0x1417e46e0
namespace f4m_1417e46e0 {
// addr: 0x1417e46e0
// src: reasoned from disassembly

struct TwoQwordEntry_1417e46e0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_1417e46e0
{
    TwoQwordEntry_1417e46e0* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_1417e46e0(TwoQwordEntryArray_1417e46e0* array, void* lock, const TwoQwordEntry_1417e46e0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x10);

    TwoQwordEntry_1417e46e0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417e46e0
