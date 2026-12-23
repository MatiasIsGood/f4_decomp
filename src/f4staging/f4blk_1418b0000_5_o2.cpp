// src/f4staging/f4blk_1418b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b52f0
namespace f4m_1418b52f0 {
class HkB_FUN_1418b52f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* Get(void* arg);
};

class HkA_FUN_1418b52f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual HkB_FUN_1418b52f0* Get();
};

extern HkA_FUN_1418b52f0* DAT_145b02b90;
extern char DAT_145b08ba0;

char* FUN_1414ff470(void* table, void* out, void* key);
void FUN_1419b0690(void* item, void* ctx);

struct Elem_FUN_1418b52f0
{
    char pad[0x28];
    void* ref;
    char pad2[0x48 - 0x30];
};

struct List_FUN_1418b52f0
{
    Elem_FUN_1418b52f0* data;
    int size;
};

void FUN_1418b52f0(void* ctx, List_FUN_1418b52f0* list)
{
    int n = list->size;
    for (int i = 0; i < n; ++i)
    {
        Elem_FUN_1418b52f0* e = &list->data[i];
        if (e->ref)
        {
            char tmp[8];
            HkB_FUN_1418b52f0* a = DAT_145b02b90->Get();
            void* b = a->Get(e->ref);
            if (*FUN_1414ff470(&DAT_145b08ba0, tmp, b))
                FUN_1419b0690(e->ref, ctx);
        }
    }
}
}   // namespace f4m_1418b52f0

// @f4 0x1418b5390
namespace f4m_1418b5390 {
class Dummy;
struct hkStringMapOperations {};
extern const char *FUN_1418b5550(const char *apAnimationName) throw();

template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  hkResult get(hkUlong key, hkUlong *out) const throw();
  void insert(hkUlong key, hkUlong val) throw();
  Dummy *findOrInsertKey(hkUlong key, hkUlong val) throw();
  hkUlong m_pad[3];
};

template <class V, class A> class hkStringMap {
public:
  hkStringMap() : m_map(hkStringMapOperations()) {}
  void insert(const char *key, V val) { m_map.insert((hkUlong)key, (hkUlong)val); }
  void findOrInsertKey(const char *key, V val) { m_map.findOrInsertKey((hkUlong)key, (hkUlong)val); }
  hkResult get(const char *key, V *out) const { hkUlong tmp; if (m_map.get((hkUlong)key, &tmp) == HK_SUCCESS) { *out = (V)tmp; return HK_SUCCESS; } return HK_FAILURE; }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

struct hkbBundleStrings {
  hkStringPtr m_bundleName;
  hkArray<hkStringPtr> m_animationNames;
};
class hkbCharacterStringData {
public:
  char m_pad[0x30];
  hkArray<hkbBundleStrings> m_bundleNames;
};

class hkbBehaviorLinkingUtils {
public:
  struct BundleBindingInfo {
    int m_startingIndex;
    hkStringMap<int, hkContainerHeapAllocator> m_animationNameToIndex;
  };
  static void buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
      hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
      hkArray<BundleBindingInfo> &bundleInfoMapStorage,
      hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap);
};

// src: PC_PDB_2019 0x1418b5390
void hkbBehaviorLinkingUtils::buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
    hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
    hkArray<BundleBindingInfo> &bundleInfoMapStorage,
    hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap)
{
  int animIndex = 0;
  for (int i = 0; i < stringData->m_bundleNames.getSize(); ++i) {
    const hkbBundleStrings &bundle = stringData->m_bundleNames[i];
    BundleBindingInfo *info = 0;
    if (bundle.m_bundleName.cString()) {
      if (bundleNameToInfoMap.get(bundle.m_bundleName.cString(), &info) != HK_SUCCESS) {
        info = &bundleInfoMapStorage.expandOne();
        bundleNameToInfoMap.insert(FUN_1418b5550(bundle.m_bundleName.cString()), info);
      }
      info->m_startingIndex = animIndex;
    }
    for (int j = 0; j < bundle.m_animationNames.getSize(); ++j) {
      const char *animName = FUN_1418b5550(bundle.m_animationNames[j].cString());
      if (info) info->m_animationNameToIndex.insert(animName, j);
      looseAnimationNameToIdxMap.findOrInsertKey(animName, animIndex + j);
    }
    animIndex += bundle.m_animationNames.getSize();
  }
}
}   // namespace f4m_1418b5390

// @f4 0x1418b5550
namespace f4m_1418b5550 {
char* FUN_141654c00(char* string, int ch);
int FUN_1416549e0(char* string);
int FUN_141654780(int ch);

char* FUN_1418b5550(char* string)
{
    char* found = FUN_141654c00(string, 0x5c);
    if (!found)
        return string;
    int length = FUN_1416549e0(found);
    for (int i = 0; i < length; ++i)
        found[i] = (char)FUN_141654780((unsigned char)found[i]);
    return found;
}
}   // namespace f4m_1418b5550

// @f4 0x1418b55d0
namespace f4m_1418b55d0 {
extern "C" void FUN_1414b0100(void* self);
extern "C" void FUN_1414b01c0(void* self);

struct Cls_1418b55d0 {
    uint8_t unk00[0x42];
    uint8_t unk42;
};

struct Arg_1418b55d0 {
    uint8_t unk00[8];
    void* unk08;
};

struct Obj_1418b55d0 {
    uint8_t unk00[0x1ae];
    uint8_t unk1ae;
};

extern "C" void FUN_1418b55d0(Arg_1418b55d0* self, Cls_1418b55d0* obj)
{
    if (obj == nullptr) {
        return;
    }
    if (*(void**)((uint8_t*)obj + 0xe8) == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, Arg_1418b55d0*)>(vtbl[0x0a])(obj, self);
    void** vtbl2 = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, Arg_1418b55d0*)>(vtbl2[0x07])(obj, self);

    uint8_t local[8];
    FUN_1414b0100(local);

    if (obj->unk42 != 1) {
        void* rax = self->unk08;
        if (rax == nullptr) {
            void* p = *reinterpret_cast<void**>(self);
            rax = *reinterpret_cast<void**>((uint8_t*)p + 0x80);
        }
        if (reinterpret_cast<Obj_1418b55d0*>(rax)->unk1ae != 0) {
            void** vtbl3 = *reinterpret_cast<void***>(obj);
            void* p2 = *reinterpret_cast<void**>(self);
            bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl3[0x0d])(obj, p2, local);
            if (!r) {
                FUN_1414b01c0(local);
                return;
            }
        }
        void* rdx = *reinterpret_cast<void**>((uint8_t*)obj + 0x48);
        void** vtbl4 = *reinterpret_cast<void***>(obj);
        rdx = (uint8_t*)rdx + 0x28;
        reinterpret_cast<void(*)(void*, void*, Arg_1418b55d0*)>(vtbl4[0x1d])(obj, rdx, self);
    }

    FUN_1414b01c0(local);
}
}   // namespace f4m_1418b55d0

// @f4 0x1418b5760
namespace f4m_1418b5760 {
struct IntArray {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct IntArrayOwner_1418b5760 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray* array, uint32_t allocatorTag);

uint32_t FUN_1418b5760(IntArrayOwner_1418b5760* owner, int32_t value)
{
    uint32_t previous = owner->unk18;
    IntArray* array = (IntArray*)&owner->unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
    return previous;
}
}   // namespace f4m_1418b5760

// @f4 0x1418b57d0
namespace f4m_1418b57d0 {
struct hkStringMapOperations {};

extern void FUN_1417c88c0(uint64_t, hkStringMapOperations);

void FUN_1418b57d0(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        FUN_1417c88c0((uint64_t)(argument1 + 8), hkStringMapOperations());
      }
      argument1 = argument1 + 0x20;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_1418b57d0

// @f4 0x1418b5930
namespace f4m_1418b5930 {
void FUN_1417c8910(void* entry);

struct Entry_1418b5930 {
    char unk00[0x20];
};

struct Table_1418b5930 {
    uint64_t unk00;
    Entry_1418b5930 entries[1];
};

void FUN_1418b5930(Table_1418b5930* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_1417c8910(&table->entries[index]);
    }
}
}   // namespace f4m_1418b5930

// @f4 0x1418b5990
namespace f4m_1418b5990 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[4]; };

Elem* FUN_1418b5990(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_1418b5990

// @f4 0x1418b59e0
namespace f4m_1418b59e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long DAT_145b02960;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void FUN_141507190(ScrapHeap* heap, void* block, int size);

// An entry of 0x20 bytes.  src: reasoned name
struct Entry20 {
    char data[0x20];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void FUN_1418b59e0(Entry20* block, int count)
{
    int size = (count * (int)sizeof(Entry20) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(DAT_145b02960);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        FUN_141507190(heap, block, aligned);
}
}   // namespace f4m_1418b59e0

// @f4 0x1418b5b10
namespace f4m_1418b5b10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
class hkbBehaviorLinkingUtils {
public:
    // class key unknown (no RTTI)
    struct BundleBindingInfo {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbBehaviorLinkingUtils::BundleBindingInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418b5b10

// @f4 0x1418b5bc0
namespace f4m_1418b5bc0 {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag_1418b5bc0 {
    bool value;
};

void FUN_1417c88c0(void* object, Tag_1418b5bc0 tag);

// src: reasoned; FUN_1417c88c0 with a value-initialized tag argument, returning the object. Name unknown.
void* FUN_1418b5bc0(void* object)
{
    FUN_1417c88c0(object, Tag_1418b5bc0());
    return object;
}
}   // namespace f4m_1418b5bc0

// @f4 0x1418b5be0
namespace f4m_1418b5be0 {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag_1418b5bc0 {
    bool value;
};

void FUN_1417c88c0(void* object, Tag_1418b5bc0 tag);

struct Object_1418b5be0 {
    void* unk00;     // 00
    char member[8];  // 08
};

// src: reasoned; FUN_1417c88c0 on the +8 member with a value-initialized tag, returning the object. Name unknown.
Object_1418b5be0* FUN_1418b5be0(Object_1418b5be0* object)
{
    FUN_1417c88c0(object->member, Tag_1418b5bc0());
    return object;
}
}   // namespace f4m_1418b5be0

// @f4 0x1418b5c50
namespace f4m_1418b5c50 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1418b5c50();
};

void BufferStub::FUN_1418b5c50()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1418b5c50

// @f4 0x1418b5cb0
namespace f4m_1418b5cb0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4c8;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1418b5cb0();
};

void BufferStub::FUN_1418b5cb0()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4c8;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1418b5cb0

// @f4 0x1418b5d10
namespace f4m_1418b5d10 {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* reallocateBuffer;
    void (*freeBuffer)(HavokAllocator* allocator, void* buffer, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

extern HavokAllocator DAT_14382a4d0;

struct EntryStorage
{
    void* buffer;
    int32_t count;
    int32_t capacityAndFlags;
};

struct Entry
{
    void* key;
    EntryStorage storage;
    void* metadata;
};

void FUN_1417c8910(EntryStorage* storage);

struct EntryArray
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void FUN_1418b5d10();
};

void EntryArray::FUN_1418b5d10()
{
    Entry* data = entries;
    for (int32_t index = count - 1; index >= 0; --index)
        FUN_1417c8910(&data[index].storage);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HavokAllocator* allocator = &DAT_14382a4d0;
        allocator->dispatch->freeBuffer(allocator, entries,
            (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Entry)));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1418b5d10

// @f4 0x1418b5da0
namespace f4m_1418b5da0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator1418b5da0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item1418b5da0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray1418b5da0 {
    Item1418b5da0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_1418b5da0();
};

// hkArray::clearAndDeallocate.
void HavokArray1418b5da0::FUN_1418b5da0()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator1418b5da0*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1418b5da0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_1418b5da0

// @f4 0x1418b5f30
namespace f4m_1418b5f30 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1418b5f30(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1418b5f30
