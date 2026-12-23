// src/f4staging/f4blk_141ac0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141ac2640
namespace f4m_141ac2640 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141ac2640)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141ac2640 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141ac2640* self, int size);

void* FUN_141ac2640(int n, const char*) {
    StackAlloc_141ac2640* s = reinterpret_cast<StackAlloc_141ac2640*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141ac2640

// @f4 0x141ac2690
namespace f4m_141ac2690 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks freed in reverse order of allocation just move the top back.
class hkLifoAllocator {
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void slowBlockFree(void* p, int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

class hkMeshVertexBuffer;

// src: PC_PDB_2019 0x141ac2690
template <typename TYPE>
void hkDeallocateStack(TYPE* ptr, int n)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    a.stack().fastBlockFree(ptr, (n * static_cast<int>(sizeof(TYPE)) + 127) & ~127);
}

template void hkDeallocateStack<hkMeshVertexBuffer*>(hkMeshVertexBuffer** ptr, int n);
}   // namespace f4m_141ac2690

// @f4 0x141ac2880
namespace f4m_141ac2880 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac2880)

struct hkMemoryAllocator_141ac2880 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141ac2880 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ac2880 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ac2880*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ac2880<Elem_141ac2880>;
}   // namespace f4m_141ac2880

// @f4 0x141ac29b0
namespace f4m_141ac29b0 {
struct hkReferencedObject {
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
};

struct hkRefPtr_141ac29b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ac29b0();
};

hkRefPtr_141ac29b0::~hkRefPtr_141ac29b0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141ac29b0

// @f4 0x141ac2a10
namespace f4m_141ac2a10 {
struct hkReferencedObject {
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
};

struct hkRefPtr_141ac2a10 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ac2a10();
};

hkRefPtr_141ac2a10::~hkRefPtr_141ac2a10() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141ac2a10

// @f4 0x141ac2a80
namespace f4m_141ac2a80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkIndexedTransformSet : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141ac2a80 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkIndexedTransformSet::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ac2a80

// @f4 0x141ac2ab0
namespace f4m_141ac2ab0 {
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

void FUN_141ac2ab0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ac2ab0

// @f4 0x141ac2b00
namespace f4m_141ac2b00 {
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

void FUN_141ac2b00(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ac2b00

// @f4 0x141ac2b50
namespace f4m_141ac2b50 {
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

class Obj_141ac2b50 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ac2b50
template <>
void hkRefPtr<Obj_141ac2b50>::operator=(Obj_141ac2b50* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141ac2b50

// @f4 0x141ac2be0
namespace f4m_141ac2be0 {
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

class Obj_141ac2be0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ac2be0
template <>
void hkRefPtr<Obj_141ac2be0>::operator=(Obj_141ac2be0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141ac2be0

// @f4 0x141ac2cb0
namespace f4m_141ac2cb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ac2450(void* self);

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

hkObj* target_141ac2cb0(hkObj* self, uint32_t flags) {
    FUN_141ac2450(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac2cb0

// @f4 0x141ac2d10
namespace f4m_141ac2d10 {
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

hkObj* target_141ac2d10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac2d10

// @f4 0x141ac2d70
namespace f4m_141ac2d70 {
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

void FUN_141ac2d70(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141ac2d70

// @f4 0x141ac2dd0
namespace f4m_141ac2dd0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkMeshVertexBuffer;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ac2dd0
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

template void hkArrayBase<hkMeshVertexBuffer*>::_pushBack(hkMemoryAllocator& alloc, hkMeshVertexBuffer* const& t);
}   // namespace f4m_141ac2dd0

// @f4 0x141ac2e20
namespace f4m_141ac2e20 {
struct HashSlot_141ac0730;
struct HashTable_141ac0730;

struct HashSlot_141ac2e20
{
    uint32_t value;
};

struct HashTable_141ac2e20
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ac0730*,void*,HashTable_141ac0730*,int,int);

HashSlot_141ac2e20* FUN_141ac2e20(HashTable_141ac2e20* table, HashSlot_141ac2e20* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141ac0730*)slot, key, (HashTable_141ac0730*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ac2e20

// @f4 0x141ac2e70
namespace f4m_141ac2e70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ac2e70 {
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

// src: PC_PDB_2019 0x141ac2e70
template <>
void hkArrayBase<Elem_141ac2e70>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ac2e70)));
    }
    m_size = n;
}
}   // namespace f4m_141ac2e70

// @f4 0x141ac2f00
namespace f4m_141ac2f00 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac2f00)

struct hkMemoryAllocator_141ac2f00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141ac2f00 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ac2f00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ac2f00*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ac2f00<Elem_141ac2f00>;
}   // namespace f4m_141ac2f00

// @f4 0x141ac2f60
namespace f4m_141ac2f60 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac2f60() {
}
}   // namespace f4m_141ac2f60

// @f4 0x141ac2f70
namespace f4m_141ac2f70 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac2f70() {
}
}   // namespace f4m_141ac2f70

// @f4 0x141ac2f80
namespace f4m_141ac2f80 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int FUN_141ac2f80(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141ac2f80

// @f4 0x141ac2f90
namespace f4m_141ac2f90 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* FUN_141ac2f90(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_141ac2f90

// @f4 0x141ac2fa0
namespace f4m_141ac2fa0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};


void* FUN_141ac2fa0(Object* apArg1)
{
    return apArg1->m50->m50;
}
}   // namespace f4m_141ac2fa0

// @f4 0x141ac2fb0
namespace f4m_141ac2fb0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141ac2fb0();
};

int BGSActionData::FUN_141ac2fb0() {
    return 0;
}
}   // namespace f4m_141ac2fb0

// @f4 0x141ac2fc0
namespace f4m_141ac2fc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* FUN_141ac2fc0(Object* apArg1)
{
    return apArg1->m50->m40;
}
}   // namespace f4m_141ac2fc0

// @f4 0x141ac2fd0
namespace f4m_141ac2fd0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141ac2fd0();
};

int BGSActionData::FUN_141ac2fd0() {
    return 0;
}
}   // namespace f4m_141ac2fd0

// @f4 0x141ac2fe0
namespace f4m_141ac2fe0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* FUN_141ac2fe0(Object* apArg1)
{
    return apArg1->m50->m30;
}
}   // namespace f4m_141ac2fe0

// @f4 0x141ac2ff0
namespace f4m_141ac2ff0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141ac2ff0();
};

int BGSActionData::FUN_141ac2ff0() {
    return 0;
}
}   // namespace f4m_141ac2ff0
