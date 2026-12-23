// src/f4staging/f4blk_142390000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14239f030
namespace f4m_14239f030 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
void FUN_14213f3f0(void* apThis);
extern void* DAT_142eeade0[];

void FUN_14239f030(Object* apThis)
{
	FUN_14213f3f0(&apThis->k8);
	apThis->pVtable = DAT_142eeade0;
}
}   // namespace f4m_14239f030

// @f4 0x14239f060
namespace f4m_14239f060 {
struct Object;

struct Member18_Object
{
	char data[0x28];
};

struct Member40_Object
{
	char data[0x28];
};

struct Member68_Object
{
	char data[0x28];
};

struct Member90_Object
{
	char data[0x28];
};

struct Memberb8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member40_Object k40;
	Member68_Object k68;
	Member90_Object k90;
	Memberb8_Object kb8;
};

void FUN_14239f4b0(void*);
void FUN_14239f540(void*);
void FUN_14239f5d0(void*);
void FUN_14239f660(void*);

void FUN_14239f060(Object* apThis)
{
	FUN_14239f4b0(&apThis->kb8);
	FUN_14239f540(&apThis->k90);
	FUN_14239f5d0(&apThis->k68);
	FUN_14239f660(&apThis->k40);
	FUN_14239f660(&apThis->k18);
}
}   // namespace f4m_14239f060

// @f4 0x14239f0e0
namespace f4m_14239f0e0 {
extern "C" {
    bool FUN_14239ff00(void* param_rcx, void* param_rdx);
}

bool FUN_14239f0e0(void* param_rcx, void** param_rdx)
{
    void* ptr_rcx = *(void**)param_rcx;
    void* ptr_rdx = *param_rdx;

    if (ptr_rcx == ptr_rdx)
    {
        void* arg_rcx = *(void**)((uint8_t*)param_rcx + 8);
        void* arg_rdx = *(void**)((uint8_t*)param_rdx + 8);

        if (FUN_14239ff00(arg_rcx, arg_rdx))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14239f0e0

// @f4 0x14239f1a0
namespace f4m_14239f1a0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210eae0(void* apThis);

void* FUN_14239f1a0(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14239f1a0

// @f4 0x14239f1e0
namespace f4m_14239f1e0 {
struct DeletingDestructorAllocator
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Free(void* object) = 0;
};

extern DeletingDestructorAllocator* DAT_146577eb0;
void FUN_14239ef40(void* object);

// src: REASONED (destruction followed by optional storage release)
void* DestroyAndMaybeFreeObject(void* object, unsigned int flags)
{
    FUN_14239ef40(object);
    if (flags & 1) {
        DAT_146577eb0->Free(object);
    }
    return object;
}
}   // namespace f4m_14239f1e0

// @f4 0x14239f220
namespace f4m_14239f220 {
struct Input {
  uint64_t value;
  uint64_t extraData;
  uint32_t extra;
};

struct LocalData {
  Input *input;
  void *data;
};

void FUN_14239e670(void *object, void *sameObject, LocalData *local,
                   uint64_t hash);

void FUN_14239f220(void *object, Input *input, void *data) {
  LocalData local;
  local.input = input;
  local.data = data;
  uint64_t hash = input->extra;
  hash ^= input->value >> 6;
  hash ^= input->value;
  FUN_14239e670(object, object, &local, hash);
}
}   // namespace f4m_14239f220

// @f4 0x14239f260
namespace f4m_14239f260 {
// src: PC_PDB_2019 0x14239f260

namespace Scaleform {
typedef unsigned __int64 UPInt;
class MemoryHeap;

template <class T, int SID> struct AllocatorPagedLH_POD { MemoryHeap* pHeap; };

template <class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator {
public:
    enum { PageSize = 1 << PageSh, PageMask = PageSize - 1 };
    void PushBack(const T& val)
    {
        UPInt page = Size >> PageSh;
        if (page >= NumPages)
            allocatePage(page);
        Pages[page][Size & PageMask] = val;
        ++Size;
    }
private:
    void allocatePage(UPInt nb);
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T, int PageSh, int PtrPoolInc, int SID>
class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> > {};

namespace Render {
class RectPacker {
public:
    struct RectType { unsigned x; unsigned y; unsigned Id; };
    struct PackType { unsigned Width; unsigned Height; unsigned StartRect; unsigned NumRects; };
    struct NodeType { unsigned x, y, w, h, id, Child; };
    void AddRect(unsigned w, unsigned h, unsigned id);

    unsigned Width;
    unsigned Height;
    unsigned NumPacked;
    unsigned MinWidth;
    unsigned MinHeight;
    ArrayPagedLH_POD<RectType, 8, 64, 2> SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, 2> PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, 2> Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, 2> PackTree;
    ArrayPagedLH_POD<unsigned, 6, 64, 2> Failed;
};

void RectPacker::AddRect(unsigned w, unsigned h, unsigned id)
{
    if (w && h && w <= Width && h <= Height)
    {
        RectType r;
        r.x = w;
        r.y = h;
        r.Id = id;
        SrcRects.PushBack(r);
    }
    else
    {
        Failed.PushBack(id);
    }
}
}
}
}   // namespace f4m_14239f260

// @f4 0x14239f330
namespace f4m_14239f330 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1423a18c0(Container* object, void* context, uint64_t size);

void FUN_14239f330(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1423a18c0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1423a18c0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_14239f330

// @f4 0x14239f380
namespace f4m_14239f380 {
void FUN_14239f380(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_14239f380

// @f4 0x14239f390
namespace f4m_14239f390 {
void FUN_14239f390(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_14239f390

// @f4 0x14239f3a0
namespace f4m_14239f3a0 {
void FUN_14239f3a0(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_14239f3a0

// @f4 0x14239f3b0
namespace f4m_14239f3b0 {
void FUN_14239f3b0(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_14239f3b0

// @f4 0x14239f3c0
namespace f4m_14239f3c0 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x18];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_14239f3c0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Entry* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_14239f3c0

// @f4 0x14239f420
namespace f4m_14239f420 {
// Scaleform memory heap; Free is its thirteenth virtual function.
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

// One hash set slot: chain link (-2 when empty), hash and a trivially destructible value.
struct HashEntry
{
    intptr_t nextInChain;
    uint64_t hashValue;   // 0x08
    uint8_t value[0x20];  // 0x10

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear() { nextInChain = -2; }
};

// Entry table of a Scaleform hash set.
struct HashTable
{
    size_t entryCount;
    size_t sizeMask;      // 0x08
    HashEntry entries[1]; // 0x10

    HashEntry& E(size_t index) { return entries[index]; }
};

// Scaleform HashSetBase: a pointer to the entry table.
struct HashSetBase
{
    HashTable* table;

    void FUN_14239f420();
};

// Clears every used entry, frees the table and leaves the set empty.
void HashSetBase::FUN_14239f420()
{
    if (table)
    {
        for (size_t i = 0, n = table->sizeMask; i <= n; ++i)
        {
            HashEntry& entry = table->E(i);
            if (!entry.IsEmpty())
                entry.Clear();
        }
        DAT_146577eb0->Free(table);
        table = 0;
    }
}
}   // namespace f4m_14239f420

// @f4 0x14239f4b0
namespace f4m_14239f4b0 {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* DAT_146577eb0;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void FUN_14239f4b0(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            DAT_146577eb0->Free(*item);
        }
        --self->count;
        DAT_146577eb0->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace f4m_14239f4b0

// @f4 0x14239f540
namespace f4m_14239f540 {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* DAT_146577eb0;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void FUN_14239f540(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            DAT_146577eb0->Free(*item);
        }
        --self->count;
        DAT_146577eb0->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace f4m_14239f540

// @f4 0x14239f5d0
namespace f4m_14239f5d0 {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* DAT_146577eb0;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void FUN_14239f5d0(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            DAT_146577eb0->Free(*item);
        }
        --self->count;
        DAT_146577eb0->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace f4m_14239f5d0

// @f4 0x14239f660
namespace f4m_14239f660 {
class GlobalHeap
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void Free(void* memory);
};

extern GlobalHeap* DAT_146577eb0;

struct PageArray
{
    void* unk00;
    size_t size;
    size_t numPages;
    size_t maxPages;
    void** pages;

    void FUN_14239f660();
};

void PageArray::FUN_14239f660()
{
    if (numPages)
    {
        void** page = pages + numPages - 1;
        while (numPages--)
        {
            DAT_146577eb0->Free(*page);
            --page;
        }
        DAT_146577eb0->Free(pages);
    }
    size = numPages = maxPages = 0;
    pages = 0;
}
}   // namespace f4m_14239f660

// @f4 0x14239fa60
namespace f4m_14239fa60 {
// The engine's generic allocator singleton.  src: reasoned name
struct AllocatorVtbl {
    void* entries[10];                                                  // 0x00..0x48
    void* (__fastcall* allocate)(void* self, uint32_t size, uint32_t align);  // 0x50
};

struct Allocator {
    AllocatorVtbl* vtbl;  // 0x00
};

extern "C" Allocator* DAT_146577eb0;

// Builds the request object and returns it (or null).  src: reasoned name
extern "C" void* FUN_14239eb20(void* self, void* target, void* a3, void* a4,
                               void* a5, void* a6, uint8_t a7);
// Dispatches the finished request.  src: reasoned name
extern "C" void FUN_14239fb10(void* request, void* a2);
// Drops one reference on the request.  src: reasoned name
extern "C" void FUN_14210ecb0(void* request);

// Creates a request object for the caller and hands it to the dispatcher.
// src: reasoned name
void FUN_14239fa60(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, uint8_t a7)
{
    if (self == NULL)
        return;
    if (a3 == NULL)
        return;

    Allocator* allocator = DAT_146577eb0;
    void* request = allocator->vtbl->allocate(allocator, 0x408, 0);
    if (request != NULL)
        request = FUN_14239eb20(request, self, a3, a4, a5, a6, a7);
    else
        request = NULL;

    FUN_14239fb10(request, a2);
    if (request != NULL)
        FUN_14210ecb0(request);
}
}   // namespace f4m_14239fa60

// @f4 0x14239fd20
namespace f4m_14239fd20 {
struct Key_14239fd20
{
    uint64_t id;            // 0x00
    uint64_t pad08;         // 0x08
    uint32_t extra;         // 0x10
};

struct Entry_14239fd20
{
    char pad00[0x18];
    uint64_t value;         // 0x18
    char pad20[0x10];
};

struct Header_14239fd20
{
    uint64_t pad00;
    uint64_t mask;          // 0x08
    char pad10[0x10];
    Entry_14239fd20 entries[1]; // 0x20
};

struct Table_14239fd20;
int64_t FUN_14239e880(Table_14239fd20* self, const Key_14239fd20* key, uint64_t hash);

struct Table_14239fd20
{
    void* FUN_14239fd20(const Key_14239fd20* key);

    Header_14239fd20* header;   // 0x00
};

void* Table_14239fd20::FUN_14239fd20(const Key_14239fd20* key)
{
    if (header)
    {
        int64_t index = FUN_14239e880(this, key, (key->extra ^ (key->id >> 6) ^ key->id) & header->mask);
        if (index >= 0)
        {
            Entry_14239fd20* e = header->entries + index;
            if (e)
                return &e->value;
        }
    }
    return 0;
}
}   // namespace f4m_14239fd20
