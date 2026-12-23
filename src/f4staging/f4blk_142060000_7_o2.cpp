// src/f4staging/f4blk_142060000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142067270
namespace f4m_142067270 {
// src: PC_PDB_2019 0x142067270
class MemMgr_142067270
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
	virtual void Free(void* p);
};

extern MemMgr_142067270* DAT_146577eb0;

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};
}

struct Elem_142067270
{
	char m_pad0[0x28];
	Scaleform::RefCountNTSImpl* m_p;
	char m_pad1[8];

	~Elem_142067270()
	{
		if (m_p != 0)
			m_p->Release();
	}
};

class Array_142067270
{
public:
	Elem_142067270* m_pData;
	unsigned __int64 m_uiSize;

	~Array_142067270();
};

// src: PC_PDB_2019 0x142067270
Array_142067270::~Array_142067270()
{
	Elem_142067270* pData = m_pData;
	unsigned __int64 uiCount = m_uiSize;
	Elem_142067270* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Elem_142067270();
			--p;
		} while (--uiCount != 0);
	}

	MemMgr_142067270& mgr = *DAT_146577eb0;
	mgr.Free(m_pData);
}
}   // namespace f4m_142067270

// @f4 0x1420672e0
namespace f4m_1420672e0 {
// Scaleform: the destructor of an array of fill styles. The styles are destroyed from the last to the first (each
// releases its complex fill), then the element block goes back to the global heap.
// Names from the PDB (src: PDB 1.10.155): ArrayDataBase with Data, Size and Policy, AllocatorLH, ArrayDefaultPolicy
// with Capacity, Render::FillStyleType with Color and pFill, Ptr with pObject, ComplexFill, RefCountImpl::Release (in
// a comment), MemoryHeap and its slots up to Free, Memory::pGlobalHeap (in a comment; the global keeps its
// placeholder). Compared with the Scaleform GFx 4.4 source as a private reference; no text or names from it. The
// types are private stand-ins.

namespace Scaleform {

class SysAllocPaged;   // src: PDB 1.10.155
struct AllocInfo;      // src: PDB 1.10.155

// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
    virtual void DestroyArena(size_t arena) = 0;
    virtual bool ArenaIsEmpty(size_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(size_t limit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    virtual void* Realloc(void* old, size_t newSize) = 0;
    virtual void Free(void* memory) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155
class RefCountImpl
{
public:
    virtual ~RefCountImpl();

    void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)
};

// src: PDB 1.10.155 (member)
template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->FUN_14210ec90();
    }

    C* pObject;
};

namespace Render {

class ComplexFill : public RefCountImpl {};   // src: PDB 1.10.155

// src: PDB 1.10.155 (members)
struct FillStyleType
{
    unsigned long    Color;
    Ptr<ComplexFill> pFill;
};

}

// src: PDB 1.10.155 (member)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int StatId>
struct AllocatorLH;   // src: PDB 1.10.155

// src: PDB 1.10.155 (members)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    ~ArrayDataBase();

    T*         Data;
    size_t     Size;
    SizePolicy Policy;
};

template <>
ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy>::~ArrayDataBase()
{
    size_t count = Size;
    Render::FillStyleType* item = Data + count - 1;
    for (size_t i = 0; i < count; ++i, --item)
        item->~FillStyleType();
    DAT_146577eb0->Free(Data);
}

}
}   // namespace f4m_1420672e0

// @f4 0x142067350
namespace f4m_142067350 {
struct Mem_FUN_142067350 {
    void** vtable;
};

extern Mem_FUN_142067350* DAT_146577eb0;

struct Item_FUN_142067350 {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

struct Items_FUN_142067350 {
    Item_FUN_142067350* data;
    size_t count;
    void FUN_142067350();
};

typedef void (*FreeFn)(Mem_FUN_142067350*, void*);

static void ReleaseBlock(void* block)
{
    Mem_FUN_142067350* mem = DAT_146577eb0;
    ((FreeFn)mem->vtable[12])(mem, block);
}

void Items_FUN_142067350::FUN_142067350()
{
    size_t n = count;
    Item_FUN_142067350* item = data + n - 1;
    if (n) {
        do {
            ReleaseBlock(item->field20);
            ReleaseBlock(item->field8);
            --item;
            --n;
        } while (n);
    }
    ReleaseBlock(data);
}
}   // namespace f4m_142067350

// @f4 0x1420673d0
namespace f4m_1420673d0 {
extern "C" void FUN_14206dde0(void* self);
extern "C" void FUN_1421aca00(void* self);
extern "C" void* DAT_146577eb0;

struct Element_1420673d0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Array_1420673d0 {
    Element_1420673d0* data;
    uint64_t size;
};

extern "C" void FUN_1420673d0(Array_1420673d0* self)
{
    uint64_t count = self->size;
    Element_1420673d0* p = self->data;
    p = reinterpret_cast<Element_1420673d0*>(reinterpret_cast<uint8_t*>(p) - 0x38);
    p = reinterpret_cast<Element_1420673d0*>(reinterpret_cast<uint8_t*>(p) + count * 0x38);

    if (count != 0) {
        do {
            FUN_14206dde0(&p->unk10);
            void* obj = p->ptr;
            if (obj != nullptr) {
                if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) == 0) {
                    FUN_1421aca00(obj);
                }
            }
            p = reinterpret_cast<Element_1420673d0*>(reinterpret_cast<uint8_t*>(p) - 0x38);
        } while (--count);
    }

    void* mgr = DAT_146577eb0;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    typedef void (*FUN_VTABLE_FREE)(void*, void*);
    FUN_VTABLE_FREE func = reinterpret_cast<FUN_VTABLE_FREE>(vtable[0x60 / 8]);
    func(mgr, data);
}
}   // namespace f4m_1420673d0

// @f4 0x142067450
namespace f4m_142067450 {
extern "C" void FUN_14206dde0(void* self);
extern "C" void FUN_1421aca00(void* self);
extern "C" void* DAT_146577eb0;

struct Element_1420673d0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Array_1420673d0 {
    Element_1420673d0* data;
    uint64_t size;
};

extern "C" void FUN_142067450(Array_1420673d0* self)
{
    uint64_t count = self->size;
    Element_1420673d0* p = self->data;
    p = reinterpret_cast<Element_1420673d0*>(reinterpret_cast<uint8_t*>(p) - 0x38);
    p = reinterpret_cast<Element_1420673d0*>(reinterpret_cast<uint8_t*>(p) + count * 0x38);

    if (count != 0) {
        do {
            FUN_14206dde0(&p->unk10);
            void* obj = p->ptr;
            if (obj != nullptr) {
                if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) == 0) {
                    FUN_1421aca00(obj);
                }
            }
            p = reinterpret_cast<Element_1420673d0*>(reinterpret_cast<uint8_t*>(p) - 0x38);
        } while (--count);
    }

    void* mgr = DAT_146577eb0;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    typedef void (*FUN_VTABLE_FREE)(void*, void*);
    FUN_VTABLE_FREE func = reinterpret_cast<FUN_VTABLE_FREE>(vtable[0x60 / 8]);
    func(mgr, data);
}
}   // namespace f4m_142067450

// @f4 0x1420674f0
namespace f4m_1420674f0 {
struct Resource;
void FUN_14210ec90(Resource* resource);

struct Entry
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    Resource* primary;
    Resource* secondary;
};

struct EntryArray
{
    Entry* entries;
    size_t size;
};

struct EntryAllocator
{
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* storage);
};

extern EntryAllocator* DAT_146577eb0;

void FUN_1420674f0(EntryArray* array)
{
    size_t remaining = array->size;
    uintptr_t address = reinterpret_cast<uintptr_t>(array->entries + remaining) - sizeof(Entry);
    while (remaining != 0)
    {
        const Entry& current = *reinterpret_cast<const Entry*>(address);
        if (current.secondary)
            FUN_14210ec90(current.secondary);
        if (current.primary)
            FUN_14210ec90(current.primary);
        address -= sizeof(Entry);
        --remaining;
    }

    DAT_146577eb0->Free(array->entries);
}
}   // namespace f4m_1420674f0

// @f4 0x142067570
namespace f4m_142067570 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;
extern "C" void FUN_14210ec90(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void FUN_142067570(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            FUN_14210ec90(*p);
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_142067570

// @f4 0x1420675d0
namespace f4m_1420675d0 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;
extern "C" void FUN_14210ecb0(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void FUN_1420675d0(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            FUN_14210ecb0(*p);
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_1420675d0

// @f4 0x142067630
namespace f4m_142067630 {
extern "C" void FUN_1421aca00(void* ptr);
extern "C" void* DAT_146577eb0;

struct Cls_142067630 {
    void** data;
    uint64_t count;
};

extern "C" void FUN_142067630(Cls_142067630* self)
{
    uint64_t count = self->count;
    void** rbx = self->data + (count - 1);
    if (count != 0) {
        do {
            void* rcx = *rbx;
            if (rcx != nullptr) {
                if (reinterpret_cast<uintptr_t>(rcx) & 1) {
                    *rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(rcx) - 1);
                } else {
                    if (--*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x18) == 0) {
                        FUN_1421aca00(rcx);
                    }
                }
            }
            --rbx;
        } while (--count != 0);
    }
    void* rcx = DAT_146577eb0;
    void* rdx = self->data;
    void** rax = *static_cast<void***>(rcx);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(rax[0x60 / 8]);
    fn(rcx, rdx);
}
}   // namespace f4m_142067630

// @f4 0x1420676a0
namespace f4m_1420676a0 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void* DAT_146577eb0;

struct Array_1420676a0 {
    void** data;
    uint64_t size;
};

extern "C" void FUN_1420676a0(Array_1420676a0* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        FUN_1420c6790(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = DAT_146577eb0;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace f4m_1420676a0

// @f4 0x142067720
namespace f4m_142067720 {
struct Object
{
    void* dispatch;
    void* owner;
    void* previous;
    void* next;
    uint32_t referenceState;
};

struct ObjectArray
{
    uintptr_t* entries;
    size_t size;
};

struct Heap
{
    void** dispatch;
};

extern Heap* DAT_146577eb0;
void FUN_1420c6790(Object* object);

void FUN_142067720(ObjectArray* array)
{
    size_t remaining = array->size;
    uintptr_t cursor = reinterpret_cast<uintptr_t>(array->entries) + (remaining - 1) * sizeof(uintptr_t);
    if (remaining)
    {
        do
        {
            uintptr_t* entry = reinterpret_cast<uintptr_t*>(cursor);
            uintptr_t reference = *entry;
            if (reference)
            {
                if (reference & 1)
                {
                    *entry = reference - 1;
                }
                else
                {
                    Object* object = reinterpret_cast<Object*>(reference);
                    const uint32_t state = object->referenceState;
                    if (state & 0x3fffff)
                    {
                        object->referenceState = state - 1;
                        FUN_1420c6790(object);
                    }
                }
            }
            cursor -= sizeof(uintptr_t);
        } while (--remaining);
    }
    Heap* heap = DAT_146577eb0;
    typedef void (*Free)(Heap*, void*);
    reinterpret_cast<Free>(heap->dispatch[12])(heap, array->entries);
}
}   // namespace f4m_142067720

// @f4 0x1420677a0
namespace f4m_1420677a0 {
struct ManagedValue
{
    uint8_t valueState[0x20];
    uint32_t referenceFlags;
};

void FUN_1420c6790(ManagedValue* value);

struct ValueArray
{
    uintptr_t* entries;
    size_t size;
};

struct ValueAllocator;

struct ValueAllocatorDispatch
{
    void (*allocationOperations[12])();
    void (*free)(ValueAllocator* allocator, void* storage);
};

struct ValueAllocator
{
    const ValueAllocatorDispatch* dispatch;
};

extern ValueAllocator* DAT_146577eb0;

void FUN_1420677a0(ValueArray* array)
{
    size_t remaining = array->size;
    uintptr_t address = reinterpret_cast<uintptr_t>(array->entries + remaining) - sizeof(uintptr_t);
    while (remaining != 0)
    {
        uintptr_t& entry = *reinterpret_cast<uintptr_t*>(address);
        const uintptr_t value = entry;
        if (value)
        {
            if (value & 1)
            {
                entry = value - 1;
            }
            else
            {
                ManagedValue* managed = reinterpret_cast<ManagedValue*>(value);
                const uint32_t flags = managed->referenceFlags;
                if (flags & 0x3fffff)
                {
                    managed->referenceFlags = flags - 1;
                    FUN_1420c6790(managed);
                }
            }
        }
        address -= sizeof(uintptr_t);
        --remaining;
    }

    ValueAllocator* allocator = DAT_146577eb0;
    allocator->dispatch->free(allocator, array->entries);
}
}   // namespace f4m_1420677a0

// @f4 0x142067820
namespace f4m_142067820 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void* DAT_146577eb0;

struct Array_1420676a0 {
    void** data;
    uint64_t size;
};

extern "C" void FUN_142067820(Array_1420676a0* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        FUN_1420c6790(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = DAT_146577eb0;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace f4m_142067820

// @f4 0x1420678a0
namespace f4m_1420678a0 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void* DAT_146577eb0;

struct Array_1420676a0 {
    void** data;
    uint64_t size;
};

extern "C" void FUN_1420678a0(Array_1420676a0* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        FUN_1420c6790(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = DAT_146577eb0;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace f4m_1420678a0

// @f4 0x142067920
namespace f4m_142067920 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void* DAT_146577eb0;

struct Array_1420676a0 {
    void** data;
    uint64_t size;
};

extern "C" void FUN_142067920(Array_1420676a0* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        FUN_1420c6790(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = DAT_146577eb0;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace f4m_142067920

// @f4 0x1420679a0
namespace f4m_1420679a0 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void* DAT_146577eb0;

struct Array_1420676a0 {
    void** data;
    uint64_t size;
};

extern "C" void FUN_1420679a0(Array_1420676a0* self)
{
    uint64_t count = self->size;
    void** p = self->data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if ((reinterpret_cast<uintptr_t>(obj) & 1) != 0) {
                    *p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) - 1);
                } else {
                    uint32_t refs = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
                    if ((refs & 0x3fffff) != 0) {
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x20) = refs - 1;
                        FUN_1420c6790(obj);
                    }
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = DAT_146577eb0;
    void* data = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(mgr, data);
}
}   // namespace f4m_1420679a0

// @f4 0x142067a20
namespace f4m_142067a20 {
extern "C" void* DAT_146577eb0;

struct FUN_142067a20_Array {
    void** data;
    uint64_t size;
};

extern "C" void FUN_142067a20(FUN_142067a20_Array* self)
{
    void** data = self->data;
    uint64_t count = self->size;
    void** p = data + (count - 1);
    if (count != 0) {
        do {
            void* obj = *p;
            if (obj != nullptr) {
                if (--*reinterpret_cast<int32_t*>(obj) == 0) {
                    void* mgr = DAT_146577eb0;
                    void** vtable = *reinterpret_cast<void***>(mgr);
                    reinterpret_cast<void(*)(void*, void*)>(vtable[0xc])(mgr, obj);
                }
            }
            --p;
        } while (--count);
    }
    void* mgr = DAT_146577eb0;
    void* block = self->data;
    void** vtable = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtable[0xc])(mgr, block);
}
}   // namespace f4m_142067a20

// @f4 0x142067af0
namespace f4m_142067af0 {
extern "C" void FUN_14206ccf0(void* self);
extern "C" void* DAT_146577eb0;

struct Container_142066610 {
    void* data;
    uint64_t count;
};

extern "C" void FUN_142067af0(Container_142066610* self)
{
    uint64_t count = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            FUN_14206ccf0(p);
            p -= 0x30;
        } while (--count);
    }
    void** vtable = *reinterpret_cast<void***>(DAT_146577eb0);
    void* data = self->data;
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(DAT_146577eb0, data);
}
}   // namespace f4m_142067af0

// @f4 0x142067be0
namespace f4m_142067be0 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142067be0(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142067be0

// @f4 0x142067c10
namespace f4m_142067c10 {
void FUN_14208f620(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* DAT_146577eb0;

void FUN_142067c10(ObjectData* object)
{
    FUN_14208f620(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        DAT_146577eb0->unknown060(entry);
}
}   // namespace f4m_142067c10

// @f4 0x142067c50
namespace f4m_142067c50 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142067c50(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142067c50

// @f4 0x142067c80
namespace f4m_142067c80 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142067c80(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142067c80

// @f4 0x142067cb0
namespace f4m_142067cb0 {
void FUN_14208ecc0(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* DAT_146577eb0;

void FUN_142067cb0(ObjectData* object)
{
    FUN_14208ecc0(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        DAT_146577eb0->unknown060(entry);
}
}   // namespace f4m_142067cb0

// @f4 0x142067dc0
namespace f4m_142067dc0 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142067dc0(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142067dc0

// @f4 0x142067ef0
namespace f4m_142067ef0 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;
extern "C" void FUN_14210ec90(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void FUN_142067ef0(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            FUN_14210ec90(*p);
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_142067ef0

// @f4 0x142067f50
namespace f4m_142067f50 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;
extern "C" void FUN_14210ecb0(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void FUN_142067f50(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            FUN_14210ecb0(*p);
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_142067f50
