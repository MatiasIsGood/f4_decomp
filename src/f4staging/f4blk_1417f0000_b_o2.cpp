// src/f4staging/f4blk_1417f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417fb040
namespace f4m_1417fb040 {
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

void FUN_1417fb040(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417fb040

// @f4 0x1417fb090
namespace f4m_1417fb090 {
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

hkObj* target_1417fb090(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417fb090

// @f4 0x1417fb100
namespace f4m_1417fb100 {
struct Object_1417fb100 {
    uint32_t unk00;
    uint32_t unk04;
    int32_t size;          
    int32_t used;          
    int32_t peak;          
};

void* FUN_1417fb100(Object_1417fb100* allocator, int32_t size)
{
    int32_t previous = _InterlockedExchangeAdd((long*)&allocator->used, size);
    uint32_t total = (uint32_t)previous + (uint32_t)size;
    if (total > (uint32_t)allocator->peak)
        allocator->peak = allocator->used;

    return _aligned_malloc(size, allocator->size);
}
}   // namespace f4m_1417fb100

// @f4 0x1417fb130
namespace f4m_1417fb130 {
extern "C" __declspec(dllimport) void _aligned_free(void* p);

struct hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMallocAllocator : hkMemoryAllocator {
    virtual void blockFree(void* p, int numBytes);

    int m_align;
    long m_currentUsed;
    unsigned int m_peakUse;
};

// src: PC_PDB_2019 0x1417fb130
void hkMallocAllocator::blockFree(void* p, int numBytes) {
    _InterlockedExchangeAdd(&m_currentUsed, -numBytes);
    _aligned_free(p);
}
}   // namespace f4m_1417fb130

// @f4 0x1417fb150
namespace f4m_1417fb150 {
// src: PC_PDB_2019 0x1417fb150

// The Havok memory allocator classes are not part of the shared headers, so the part of them
// this override needs is declared here.

class hkMemoryAllocator
{
public:
    // The counters every allocator reports.
    struct MemoryStatistics
    {
        __int64 m_allocated;       // 0x00
        __int64 m_inUse;           // 0x08
        __int64 m_peakInUse;       // 0x10
        __int64 m_available;       // 0x18
        __int64 m_totalAvailable;  // 0x20
        __int64 m_largestBlock;    // 0x28
    };

    virtual void getMemoryStatistics(MemoryStatistics& u) const;
};

// The allocator that hands every request to the C runtime, tracking the usage itself.
class hkMallocAllocator : public hkMemoryAllocator
{
public:
    virtual void getMemoryStatistics(MemoryStatistics& u) const;

    int m_align;                   // 0x08
    unsigned int m_currentUsed;    // 0x0c
    unsigned int m_peakUse;        // 0x10
};

// Reports the bytes in use and the peak, which is all this allocator tracks.
void hkMallocAllocator::getMemoryStatistics(MemoryStatistics& u) const
{
    u.m_allocated = m_currentUsed;
    u.m_peakInUse = m_peakUse;
}
}   // namespace f4m_1417fb150

// @f4 0x1417fb170
namespace f4m_1417fb170 {
class hkMallocAllocator {
public:
    virtual int getAllocatedSize(void const *, int) const;
};

int hkMallocAllocator::getAllocatedSize(void const *, int arg1) const
{
    return arg1;
}
}   // namespace f4m_1417fb170

// @f4 0x1417fb180
namespace f4m_1417fb180 {
struct Record_1417fb180
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
void FUN_1417fb180(Record_1417fb180* record)
{
    record->unk10 = record->unk0c;
}
}   // namespace f4m_1417fb180

// @f4 0x1417fb190
namespace f4m_1417fb190 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkMallocAllocator
{
public:
    virtual void* unknown008();
    virtual void unknown010();
    virtual void* unknown018();
    virtual void unknown020();
    virtual void* unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();

    int align;
    unsigned int currentUsed;
    unsigned int peakUse;

    hkMallocAllocator(int value) : align(value), currentUsed(0), peakUse(0) {}
};

hkMallocAllocator FUN_1417fb190(int align)
{
    return hkMallocAllocator(align);
}
}   // namespace f4m_1417fb190

// @f4 0x1417fb1b0
namespace f4m_1417fb1b0 {
void FUN_14174c980();

void FUN_1417fb1b0(void)
{
    FUN_14174c980();
    return;
}
}   // namespace f4m_1417fb1b0

// @f4 0x1417fb1c0
namespace f4m_1417fb1c0 {
void FUN_14174c980(void*);

void* FUN_1417fb1c0(void* apArg1)
{
    FUN_14174c980(apArg1);
    return apArg1;
}
}   // namespace f4m_1417fb1c0

// @f4 0x1417fb1e0
namespace f4m_1417fb1e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_14382a4d0[];
void FUN_1416dca50(void*, void*, void*, void*);

void FUN_1417fb1e0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1416dca50(&apArg1->m10, DAT_14382a4d0, apArg2, apArg3);
}
}   // namespace f4m_1417fb1e0

// @f4 0x1417fb200
namespace f4m_1417fb200 {
struct Item_1417fb200 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    void* target;                
};

struct Context_1417fb200 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* target, void* value);
};

void FUN_1417fb200(Context_1417fb200* context, Item_1417fb200** items, void** values)
{
    Item_1417fb200** item = items;
    void** valueSlot = values;
    while (*item != 0) {
        void* value = *valueSlot;
        if (value == 0)
            break;
        void* target = (*item)->target;
        if (target != 0)
            context->unk20(target, value);
        ++item;
        ++valueSlot;
    }
}
}   // namespace f4m_1417fb200

// @f4 0x1417fb260
namespace f4m_1417fb260 {
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable);
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

    void merge(const hkVtableClassRegistry& mergeFrom);

protected:
    hkPointerMap<const void*, const hkClass*> m_map;
};

// Merges all entries from mergeFrom, overwriting local entries.
// src: PC_PDB_2019 0x1417fb260
void hkVtableClassRegistry::merge(const hkVtableClassRegistry& mergeFrom)
{
    hkPointerMap<const void*, const hkClass*>::Iterator iter = mergeFrom.m_map.getIterator();
    while (mergeFrom.m_map.isValid(iter))
    {
        m_map.insert(mergeFrom.m_map.getKey(iter), mergeFrom.m_map.getValue(iter));
        iter = mergeFrom.m_map.getNext(iter);
    }
}
}   // namespace f4m_1417fb260

// @f4 0x1417fb330
namespace f4m_1417fb330 {
struct hkMapInit {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkMapInit() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
};

class hkVtableClassRegistry : public hkReferencedObject {
public:
    hkVtableClassRegistry() : m_map() {}
    virtual ~hkVtableClassRegistry() {}

    hkMapInit m_map;
};

hkVtableClassRegistry* FUN_1417fb330() {
    return new hkVtableClassRegistry();
}
}   // namespace f4m_1417fb330

// @f4 0x1417fb400
namespace f4m_1417fb400 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

extern unsigned char DAT_142dca788[];

Object* FUN_1417fb400(Object* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m18 = apArg2;
    apArg1->m0 = DAT_142dca788;
    apArg1->m20 = apArg3;
    apArg1->m24 = 1;
    apArg1->m10 = apArg4;
    return apArg1;
}
}   // namespace f4m_1417fb400

// @f4 0x1417fb430
namespace f4m_1417fb430 {
// FUN_1417fb430: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1417fb430(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417fb430

// @f4 0x1417fb440
namespace f4m_1417fb440 {
struct hkClass;

class hkStaticClassNameRegistry
{
public:
    virtual const hkClass* getClassByName(const char* className) const; // src: PC_PDB_2019 0x1417fb440

private:
    unsigned int m_refCount;
    unsigned char pad[4];
    const char* m_name;
    const hkClass* const* m_classes;
    int m_classVersion;
    unsigned int m_ready;
};

extern "C" {
void FUN_1417fb5a0(void* thisPtr); // hkStaticClassNameRegistry::checkIfReady
const char* FUN_1414ff3b0(const hkClass* cls); // hkClass::getName
int FUN_141654840(const char* lhs, const char* rhs); // hkString::strCmp
}

const hkClass* hkStaticClassNameRegistry::getClassByName(const char* className) const
{
    FUN_1417fb5a0(const_cast<hkStaticClassNameRegistry*>(this));
    int index = 0;
    while (m_classes[index] != nullptr)
    {
        const char* name = FUN_1414ff3b0(m_classes[index]);
        if (FUN_141654840(className, name) == 0)
            return m_classes[index];
        ++index;
    }
    return nullptr;
}
}   // namespace f4m_1417fb440

// @f4 0x1417fb4d0
namespace f4m_1417fb4d0 {
// src: PC_PDB_2019 0x1417fb4d0

class hkClass;
struct hkContainerHeapAllocator;
class hkMemoryAllocator;
struct hkResult {
    enum Result { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Result m_enum;
    hkResult() : m_enum(HK_SUCCESS) {}
    hkResult(const hkResult& o) : m_enum(o.m_enum) {}
    ~hkResult() {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int n, int elemSize);
};

template <typename T, typename A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" hkMemoryAllocator DAT_14382a4d0;

class hkStaticClassNameRegistry {
    char pad[8];
    const char* m_name;
    const hkClass** m_classes;
    int m_classVersion;
    unsigned int m_ready;
    void checkIfReady() const;
public:
    virtual void getClasses(hkArray<const hkClass*, hkContainerHeapAllocator>& classes) const;
};

void hkStaticClassNameRegistry::getClasses(hkArray<const hkClass*, hkContainerHeapAllocator>& classes) const
{
    checkIfReady();

    int n = 0;
    const hkClass* const* p = m_classes;
    while (*p)
    {
        ++p;
        ++n;
    }

    int oldSize = classes.m_size;
    int needed = oldSize + n;
    int cap = classes.m_capacityAndFlags & 0x3fffffff;
    if (cap < needed)
    {
        int newCap = cap * 2;
        if (needed < newCap)
            needed = newCap;
        hkArrayUtil::_reserve(DAT_14382a4d0, &classes, needed, 8);
    }

    classes.m_size += n;

    const hkClass** dst = classes.m_data + oldSize;
    for (int i = 0; m_classes[i]; ++i)
        dst[i] = m_classes[i];
}
}   // namespace f4m_1417fb4d0

// @f4 0x1417fb5a0
namespace f4m_1417fb5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

void FUN_1417f9fc0(void*, int);

void FUN_1417fb5a0(Object* apArg1)
{
    if (apArg1->m24 == 0)
    {
        FUN_1417f9fc0(apArg1->m18, apArg1->m20);
        apArg1->m24 = 1;
    }
}
}   // namespace f4m_1417fb5a0

// @f4 0x1417fb5d0
namespace f4m_1417fb5d0 {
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

void FUN_1417fb5d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417fb5d0

// @f4 0x1417fb620
namespace f4m_1417fb620 {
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

hkObj* target_1417fb620(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417fb620

// @f4 0x1417fb680
namespace f4m_1417fb680 {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void FUN_1414d7140(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* FUN_1417fb680(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        FUN_1414d7140(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace f4m_1417fb680

// @f4 0x1417fb6f0
namespace f4m_1417fb6f0 {
struct HashSlot_1417f2490;
struct HashTable_1417f2490;

struct HashSlot_1417fb6f0
{
    uint32_t value;
};

struct HashTable_1417fb6f0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1417f2490*,void*,HashTable_1417f2490*,int,int);

HashSlot_1417fb6f0* FUN_1417fb6f0(HashTable_1417fb6f0* table, HashSlot_1417fb6f0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1417f2490*)slot, key, (HashTable_1417f2490*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417fb6f0

// @f4 0x1417fb740
namespace f4m_1417fb740 {
// src: placeholder name FUN_1417fb740 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub_1417fb740 { char bytes[8]; };
struct hkArrayStub_1417fb740 {
    hkElemStub_1417fb740 *data; int size; int capacityAndFlags;
    hkElemStub_1417fb740 *FUN_1417fb740(int n);
};
hkElemStub_1417fb740 *hkArrayStub_1417fb740::FUN_1417fb740(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newSize < want ? want : newSize, 8);
    }
    hkElemStub_1417fb740 *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace f4m_1417fb740

// @f4 0x1417fb7b0
namespace f4m_1417fb7b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops) throw();
    char m_storage[0x18];
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject() throw() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;
};

class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual ~hkClassNameRegistry();
};

class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    hkDynamicClassNameRegistry() throw() : m_version("hk_2014.1.0-r1"), m_map(hkStringMapOperations()) {}
    virtual ~hkDynamicClassNameRegistry();

    const char* m_version;              // 0x10
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x18
};

class hkDefaultClassNameRegistry : public hkDynamicClassNameRegistry
{
public:
    hkDefaultClassNameRegistry() throw() {}
    virtual ~hkDefaultClassNameRegistry();

    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x38);
    }
};

// src: PC_PDB_2019 0x1417fb7b0
hkDefaultClassNameRegistry* hkDefaultClassNameRegistrycreate()
{
    return new hkDefaultClassNameRegistry;
}
}   // namespace f4m_1417fb7b0
