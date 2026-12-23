// src/f4staging/f4blk_1420f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1420f8120
namespace f4m_1420f8120 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f8120(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1420f8120(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1420f8120

// @f4 0x1420f8160
namespace f4m_1420f8160 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f8160(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1420f8160(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1420f8160

// @f4 0x1420f82d0
namespace f4m_1420f82d0 {
void FUN_14210ecb0(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1420f82d0(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_14210ecb0(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1420f82d0

// @f4 0x1420f8380
namespace f4m_1420f8380 {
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

void FUN_1420f8380(GArray* self) {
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
}   // namespace f4m_1420f8380

// @f4 0x1420f83e0
namespace f4m_1420f83e0 {
void FUN_14210ecb0(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1420f83e0(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_14210ecb0(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1420f83e0

// @f4 0x1420f8450
namespace f4m_1420f8450 {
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

void FUN_1420f8450(GArray* self) {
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
}   // namespace f4m_1420f8450

// @f4 0x1420f84f0
namespace f4m_1420f84f0 {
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

void FUN_1420f84f0(GArray* self) {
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
}   // namespace f4m_1420f84f0

// @f4 0x1420f8580
namespace f4m_1420f8580 {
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

void FUN_1420f8580(GArray* self) {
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
}   // namespace f4m_1420f8580

// @f4 0x1420f8620
namespace f4m_1420f8620 {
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

void FUN_1420f8620(GArray* self) {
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
}   // namespace f4m_1420f8620

// @f4 0x1420f8680
namespace f4m_1420f8680 {
struct Counted1420f8680;

struct Allocator1420f8680 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* memory);
};

extern Allocator1420f8680* DAT_146577eb0;

struct PointerList1420f8680 {
    Counted1420f8680** items;
    size_t count;
};

void FUN_14210ecb0(Counted1420f8680* object);

// Releases every object from the last to the first, then frees the storage.
void FUN_1420f8680(PointerList1420f8680* list)
{
    size_t count = list->count;
    Counted1420f8680** item = &list->items[count - 1];
    while (count) {
        if (*item)
            FUN_14210ecb0(*item);
        --item;
        --count;
    }
    if (list->items)
        DAT_146577eb0->Free(list->items);
}
}   // namespace f4m_1420f8680

// @f4 0x1420f86f0
namespace f4m_1420f86f0 {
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

void FUN_1420f86f0(GArray* self) {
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
}   // namespace f4m_1420f86f0

// @f4 0x1420f8780
namespace f4m_1420f8780 {
extern "C" void FUN_142128e20(void* ptr);
extern "C" void* DAT_146577eb0;

struct Cls_1420f8780 {
    void* unk00;
    uint64_t unk08;
};

extern "C" void FUN_1420f8780(Cls_1420f8780* self)
{
    uint64_t count = self->unk08;
    uint8_t* block = static_cast<uint8_t*>(self->unk00) - 0x10;
    block += count << 4;
    if (count != 0) {
        do {
            void* a = *reinterpret_cast<void**>(block + 8);
            if (a != nullptr) {
                FUN_142128e20(a);
            }
            void* b = *reinterpret_cast<void**>(block);
            if (b != nullptr) {
                FUN_142128e20(b);
            }
            block -= 0x10;
            --count;
        } while (count != 0);
    }
    void* mgr = DAT_146577eb0;
    void* ptr = self->unk00;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, ptr);
}
}   // namespace f4m_1420f8780

// @f4 0x1420f8800
namespace f4m_1420f8800 {
extern "C" void FUN_14210ecb0(void* p);
extern "C" void FUN_142141350(void* p);
extern "C" void* DAT_146577eb0;

struct Cls_1420f8800 {
    void* data;
    uint64_t count;
};

struct Elem_1420f8800 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1420f8800(Cls_1420f8800* self)
{
    Elem_1420f8800* elem = reinterpret_cast<Elem_1420f8800*>(
        reinterpret_cast<uint8_t*>(self->data) - 0x20 + (self->count << 5));
    uint64_t n = self->count;
    if (n != 0) {
        do {
            void* p10 = elem->unk10;
            if (p10 != nullptr) {
                FUN_14210ecb0(p10);
            }
            void* p08 = elem->unk08;
            if (p08 != nullptr) {
                FUN_14210ecb0(p08);
            }
            void* p00 = elem->unk00;
            if (p00 != nullptr) {
                if (--*reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p00) + 8) == 0) {
                    FUN_142141350(p00);
                }
            }
            elem = reinterpret_cast<Elem_1420f8800*>(reinterpret_cast<uint8_t*>(elem) - 0x20);
            --n;
        } while (n != 0);
    }
    void* obj = DAT_146577eb0;
    void* arg = self->data;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(obj, arg);
}
}   // namespace f4m_1420f8800

// @f4 0x1420f8890
namespace f4m_1420f8890 {
struct RefObject;

// Heap interface with the release entry at slot 12.
struct Allocator
{
    virtual ~Allocator();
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

// A 16-byte element: a tag and an optional referenced object.
struct Element
{
    uint64_t tag;
    RefObject* object;  // 0x08
};

// Heap array of elements with its count.
struct ElementArray
{
    Element* data;
    uint64_t count;  // 0x08
};

extern Allocator* DAT_146577eb0;

void FUN_14210ecb0(RefObject* object);

// Releases every element's object back to front, then returns the storage to the allocator.
void FUN_1420f8890(ElementArray* array)
{
    uint64_t count = array->count;
    Element* element = &array->data[count - 1];
    while (count)
    {
        if (element->object)
            FUN_14210ecb0(element->object);
        --element;
        --count;
    }
    DAT_146577eb0->Free(array->data);
}
}   // namespace f4m_1420f8890

// @f4 0x1420f8900
namespace f4m_1420f8900 {
// src: Scaleform SDK (ArrayDataBase<T>::~ArrayDataBase shape): destroys the 16-byte entries from last to first
// (each releases its Ptr member at +8 through FUN_142128e20) and frees the block to Memory::pGlobalHeap. Entry type
// name unknown.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

struct Object1420f8900
{
    void FUN_142128e20() throw();   // Release
};

struct Entry1420f8900
{
    ~Entry1420f8900() throw()
    {
        if (object)
            object->FUN_142128e20();
    }

    void* key;                 // 00
    Object1420f8900* object;   // 08
};

// src: Scaleform SDK (Alg::DestructArray)
template <class T>
inline void DestructArray1420f8900(T* pobj, size_t count)
{
    pobj += count - 1;
    for (size_t i = 0; i < count; ++i, --pobj)
        pobj->~T();
}

// src: Scaleform SDK (ArrayDataBase<T>)
struct EntryArrayData1420f8900
{
    ~EntryArrayData1420f8900();

    Entry1420f8900* Data;   // 00
    size_t Size;            // 08
};

EntryArrayData1420f8900::~EntryArrayData1420f8900()
{
    DestructArray1420f8900(Data, Size);
    if (Data)
        DAT_146577eb0->Free(Data);
}

}   // Scaleform
}   // namespace f4m_1420f8900

// @f4 0x1420f8980
namespace f4m_1420f8980 {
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

void FUN_1420f8980(GArray* self) {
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
}   // namespace f4m_1420f8980

// @f4 0x1420f89e0
namespace f4m_1420f89e0 {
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

void FUN_1420f89e0(GArray* self) {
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
}   // namespace f4m_1420f89e0

// @f4 0x1420f8a40
namespace f4m_1420f8a40 {
void FUN_14210ecb0(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1420f8a40(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_14210ecb0(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1420f8a40

// @f4 0x1420f8ab0
namespace f4m_1420f8ab0 {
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

void FUN_1420f8ab0(GArray* self) {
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
}   // namespace f4m_1420f8ab0

// @f4 0x1420f8b10
namespace f4m_1420f8b10 {
extern "C" void* DAT_146577eb0;

struct FUN_142067a20_Array {
    void** data;
    uint64_t size;
};

extern "C" void FUN_1420f8b10(FUN_142067a20_Array* self)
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
}   // namespace f4m_1420f8b10

// @f4 0x1420f8b80
namespace f4m_1420f8b80 {
struct ScrapItem_1420f8b80;

struct ScrapItemRefCounted_1420f8b80
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct ScrapItemManager_1420f8b80
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* owner);
};

struct ScrapListOwner_1420f8b80
{
    ScrapItemRefCounted_1420f8b80** data;
    uint64_t count;
};

void FUN_1421aca00(ScrapItemRefCounted_1420f8b80* item);

extern ScrapItemManager_1420f8b80* DAT_146577eb0;

void FUN_1420f8b80(ScrapListOwner_1420f8b80* owner)
{
    uint64_t remaining = owner->count;
    ScrapItemRefCounted_1420f8b80** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        ScrapItemRefCounted_1420f8b80* item = *cursor;
        if (--item->refCount == 0)
            FUN_1421aca00(item);
        --cursor;
        --remaining;
    }
    DAT_146577eb0->unk60(owner->data);
}
}   // namespace f4m_1420f8b80

// @f4 0x1420f8be0
namespace f4m_1420f8be0 {
struct Shared_1420f8be0
{
	char pad00[0x18];
	int refs;                   // 0x18
	void Release();
};

void FUN_1421aca00(Shared_1420f8be0* shared);

inline void Shared_1420f8be0::Release()
{
	if (--refs == 0)
		FUN_1421aca00(this);
}

struct Heap_1420f8be0
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v0a();
	virtual void v0b();
	virtual void Free(void* memory);    // slot 12 (0x60)
};

struct ScrapItemManager_1420f8b80
{
	Shared_1420f8be0** items;   // 0x00
	uint64_t count;             // 0x08
	char pad10[8];
	Shared_1420f8be0* owner;    // 0x18
};

extern Heap_1420f8be0* DAT_146577eb0;

void FUN_1420f8be0(ScrapItemManager_1420f8b80* self)
{
	self->owner->Release();
	uint64_t n = self->count;
	Shared_1420f8be0** p = self->items + (n - 1);
	if (n)
	{
		do
		{
			(*p)->Release();
			--p;
			--n;
		} while (n != 0);
	}
	DAT_146577eb0->Free(self->items);
}
}   // namespace f4m_1420f8be0

// @f4 0x1420f8c70
namespace f4m_1420f8c70 {
// Destroys the owned objects of a pointer array from last to first, then frees the array storage to the heap at
// DAT_146577eb0.

struct Element
{
};

void FUN_14210ecb0(Element* a_element);

class IMemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Free(void* a_memory);  // 60
};

extern IMemoryHeap* DAT_146577eb0;

struct OwnedPointerArray
{
	void FUN_1420f8c70();

	Element** data;   // 00
	uint64_t count;   // 08
};

void OwnedPointerArray::FUN_1420f8c70()
{
	uint64_t remaining = count;
	Element** entry = data + (remaining - 1);
	for (; remaining; --remaining) {
		if (*entry)
			FUN_14210ecb0(*entry);
		--entry;
	}
	DAT_146577eb0->Free(data);
}
}   // namespace f4m_1420f8c70

// @f4 0x1420f8d00
namespace f4m_1420f8d00 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* DAT_146577eb0;
void FUN_14210ec90(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            FUN_14210ec90(*entry);
        --entry;
        --count;
    }
    DAT_146577eb0->functions[12](DAT_146577eb0, array->data);
}
}   // namespace f4m_1420f8d00

// @f4 0x1420f8d60
namespace f4m_1420f8d60 {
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

void FUN_1420f8d60(GArray* self) {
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
}   // namespace f4m_1420f8d60

// @f4 0x1420f8dd0
namespace f4m_1420f8dd0 {
extern "C" {
    void FUN_1421cc050(void* param);
    void FUN_14213e730(void* param);
}

void FUN_1420f8dd0(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        FUN_1421cc050(rcx_ptr);
    }
    FUN_14213e730(param);
}
}   // namespace f4m_1420f8dd0

// @f4 0x1420f8e00
namespace f4m_1420f8e00 {
extern "C" void FUN_1421cc050(void* self);
extern "C" void FUN_14213e730(void* self);
extern "C" void* DAT_146577eb0;

struct FUN_1420f8e00_Struct
{
    uint64_t unk00[8];
    uint64_t unk40;
    uint64_t unk48[9];
    uint64_t unk90;
};

extern "C" void FUN_1420f8e00(FUN_1420f8e00_Struct* self)
{
    if ((static_cast<uint8_t>(self->unk90) & 1) != 0) {
        long* refCount = reinterpret_cast<long*>(self->unk90 & 0xFFFFFFFFFFFFFFFEULL);
        if (_InterlockedDecrement(refCount) == 0) {
            void** vtable = *reinterpret_cast<void***>(DAT_146577eb0);
            typedef void (*FUN_VTABLE_FUNC)(void*);
            FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x60 / 8]);
            func(DAT_146577eb0);
        }
    }
    if (self->unk40 != 0) {
        FUN_1421cc050(&self->unk40);
    }
    FUN_14213e730(self);
}
}   // namespace f4m_1420f8e00

// @f4 0x1420f8ea0
namespace f4m_1420f8ea0 {
class Allocator_1420f8ea0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* block);
};

struct Entry_1420f8ea0
{
    int64_t key;            // 0x00
    char pad08[8];
    void* value;            // 0x10
};

struct Table_1420f8ea0
{
    char pad00[8];
    uint64_t count;         // 0x08
    Entry_1420f8ea0 entries[1]; // 0x10
};

extern Allocator_1420f8ea0* DAT_146577eb0;
void FUN_14210ec90(void* value);

struct Owner_1420f8ea0
{
    Table_1420f8ea0* table;

    void FUN_1420f8ea0();
};

void Owner_1420f8ea0::FUN_1420f8ea0()
{
    if (table)
    {
        uint64_t n = table->count;
        for (uint64_t i = 0; i <= n; ++i)
        {
            Entry_1420f8ea0* e = &table->entries[i];
            if (e->key != -2)
            {
                if (e->value)
                    FUN_14210ec90(e->value);
                e->key = -2;
            }
        }
        if (table)
            DAT_146577eb0->Free(table);
        table = 0;
    }
}
}   // namespace f4m_1420f8ea0

// @f4 0x1420f8f30
namespace f4m_1420f8f30 {
// src: PC_PDB_2019 0x1420f8f30
// Scaleform HashSetBase<Ptr<Render::Font>>::~HashSetBase: drops the fonts of all used entries, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
class Font
{
public:
    void FUN_14210ec90();   // drops a reference (not bound to its name)
};
}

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

template <class C>
class FixedSizeHash
{
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorGH
{
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Ptr<Render::Font> SetC;
typedef FixedSizeHash<SetC> SetHashF;
typedef SetHashF SetAltHashF;
typedef AllocatorGH<SetC, 2> SetAllocator;
typedef HashsetCachedEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1420f8f30
