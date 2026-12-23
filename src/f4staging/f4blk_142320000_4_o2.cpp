// src/f4staging/f4blk_142320000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142324210
namespace f4m_142324210 {
struct Member28
{
	char data[0x28];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	void** pVtable50;
	char pad58[0x50];
	void** pVtablea8;
	char padb0[0xc8];
	void** pVtable178;
};
extern void* DAT_142eeade0[];
void FUN_14213f3f0(void* apThis);

void FUN_142324210(Object* apThis)
{
	apThis->pVtable178 = DAT_142eeade0;
	apThis->pVtablea8 = DAT_142eeade0;
	apThis->pVtable50 = DAT_142eeade0;
	FUN_14213f3f0(&apThis->k28);
	FUN_14213f3f0(apThis);
}
}   // namespace f4m_142324210

// @f4 0x142324330
namespace f4m_142324330 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142324330(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142324330(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142324330

// @f4 0x142324370
namespace f4m_142324370 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142324370(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142324370(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142324370

// @f4 0x1423243d0
namespace f4m_1423243d0 {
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
void FUN_14210ead0(void* apThis);

void* FUN_1423243d0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423243d0

// @f4 0x142324410
namespace f4m_142324410 {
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
void FUN_14210ead0(void* apThis);

void* FUN_142324410(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142324410

// @f4 0x142324450
namespace f4m_142324450 {
void FUN_140003110(void *object);

extern void *DAT_142eead58;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142324450(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eead58;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142324450

// @f4 0x142324480
namespace f4m_142324480 {
struct ScaleformHeap
{
    enum { kFreeSlot = 12 };
    const void* const* dispatch;

    void Free(void* memory)
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[kFreeSlot])(this, memory);
    }
};

struct ResourceState;

struct Resource
{
    const void* vtable;
    uintptr_t resourceFlags;

    ResourceState& State() { return *reinterpret_cast<ResourceState*>(this + 1); }
    Resource* FUN_142324480(uint32_t deleteFlags);
};

extern const void* DAT_142eeaee8;
extern ScaleformHeap* DAT_146577eb0;

void FUN_14236e0a0(Resource* resource);
void FUN_14211e360(ResourceState* state);
void FUN_14210ead0(Resource* resource);

Resource* Resource::FUN_142324480(uint32_t deleteFlags)
{
    vtable = &DAT_142eeaee8;
    FUN_14236e0a0(this);
    FUN_14211e360(&State());
    FUN_14210ead0(this);
    if (deleteFlags & 1)
    {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_142324480

// @f4 0x1423244e0
namespace f4m_1423244e0 {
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
void FUN_142323ff0(void* apThis);

void* FUN_1423244e0(void* apThis, unsigned int auiFlags)
{
	FUN_142323ff0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423244e0

// @f4 0x142324520
namespace f4m_142324520 {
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
void FUN_1423240c0(void* apThis);

void* FUN_142324520(void* apThis, unsigned int auiFlags)
{
	FUN_1423240c0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142324520

// @f4 0x142324560
namespace f4m_142324560 {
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
void FUN_14210ead0(void* apThis);

void* FUN_142324560(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142324560

// @f4 0x1423245a0
namespace f4m_1423245a0 {
extern void* DAT_142eeade0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1423245a0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeade0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423245a0

// @f4 0x1423245d0
namespace f4m_1423245d0 {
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
void FUN_1423242a0(void* apThis);

void* FUN_1423245d0(void* apThis, unsigned int auiFlags)
{
	FUN_1423242a0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423245d0

// @f4 0x142324610
namespace f4m_142324610 {
extern void* DAT_142eeade0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142324610(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeade0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142324610

// @f4 0x142324640
namespace f4m_142324640 {
void FUN_142324640(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>((arg1 + 0xe18));
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = (arg1 + 0xe18);
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>((arg1 + 0xe18));
        *reinterpret_cast<uint64_t*>(value5 + 0x8) = arg2;
        *reinterpret_cast<uint64_t*>((arg1 + 0xe18)) = arg2;
    }
}
}   // namespace f4m_142324640

// @f4 0x142324670
namespace f4m_142324670 {
uint64_t FUN_142324670(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value1;
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = arg1 + 0x10;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(value4 + 0x10) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    return value4;
}
}   // namespace f4m_142324670

// @f4 0x142324690
namespace f4m_142324690 {
// Array stored in pages of 16 pointer-sized items.
struct PagedArray
{
    void* unk00;
    size_t size;
    size_t unk10;
    size_t unk18;
    void*** pages;

    void*& FUN_142324690();
};

// Returns the last item.
void*& PagedArray::FUN_142324690()
{
    size_t index = size - 1;
    return pages[index >> 4][index & 15];
}
}   // namespace f4m_142324690

// @f4 0x1423246b0
namespace f4m_1423246b0 {
struct Handle_1423246b0
{
    uint32_t value;

    Handle_1423246b0(const Handle_1423246b0& other) : value(other.value) {}
};

struct Settings_1423246b0
{
    uint32_t values[11];
};

struct Owner_1423246b0
{
    char pad000[0x50];
    void* registry;             // 0x50
    char pad058[0xe28 - 0x58];
    Settings_1423246b0 settings;   // 0xE28
};

void FUN_1423316c0(void* registry, Handle_1423246b0 handle);

// Registers the handle and stores the settings block.
void FUN_1423246b0(Owner_1423246b0* owner, const Handle_1423246b0* handle, const Settings_1423246b0* settings)
{
    FUN_1423316c0(owner->registry, *handle);
    owner->settings = *settings;
}
}   // namespace f4m_1423246b0

// @f4 0x142324750
namespace f4m_142324750 {
extern "C" void FUN_14236e7e0(void* self);
extern "C" void FUN_142435570(void* self);

struct Cls_142324750 {
    uint8_t unk00[0x50];
    void* unk50;
    uint8_t unk58[0xdd0 - 0x58];
    void* unkdd0;
    void* unkdd8;
};

extern "C" void FUN_142324750(Cls_142324750* self)
{
    FUN_14236e7e0(self->unkdd0);
    if (self->unkdd8 != nullptr) {
        FUN_142435570(self->unkdd8);
    }
    void** vtbl = *reinterpret_cast<void***>(self->unk50);
    reinterpret_cast<void(*)(void*)>(vtbl[5])(self->unk50);
}
}   // namespace f4m_142324750

// @f4 0x142324b60
namespace f4m_142324b60 {
struct Object;

struct Memberd48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
	char pad58[0xcf0];
	Memberd48_Object kd48;
};

void FUN_142332c30(unsigned __int64);
void FUN_14233f7d0(void*, unsigned int);

void FUN_142324b60(Object* apThis)
{
	FUN_142332c30(apThis->u50);
	FUN_14233f7d0(&apThis->kd48, 0);
}
}   // namespace f4m_142324b60

// @f4 0x142324b90
namespace f4m_142324b90 {
struct Helper_142324b90
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void Shutdown(); // slot 6
};

struct Part_142324b90;

void FUN_1424355c0(Part_142324b90* part);

struct Object_142324b90
{
    void FUN_142324b90();
    void FUN_14213f610();

    uint8_t           unk000[0x50];
    Helper_142324b90* helper; // 0x50
    uint8_t           unk058[0xD80];
    Part_142324b90*   part;   // 0xDD8
};

// Shuts the helper down, then releases the part when there is one.
void Object_142324b90::FUN_142324b90()
{
    helper->Shutdown();
    FUN_14213f610();
    if (part)
    {
        FUN_1424355c0(part);
    }
}
}   // namespace f4m_142324b90

// @f4 0x142324e90
namespace f4m_142324e90 {
class DispatchInterface142324e90_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_142324e90(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface142324e90_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg2 + 0x18) = 0;
    return;
}
}   // namespace f4m_142324e90

// @f4 0x142324ec0
namespace f4m_142324ec0 {
namespace Scaleform {
namespace Render {
namespace ContextImpl {
    class Entry;
}

// src: PC_PDB_2019 0x142324ec0
class Renderer2DImpl
{
protected:
    // src: reasoned from the virtual dispatch order and entry lifetime.
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void EntryDestroy(ContextImpl::Entry* p);
    virtual void EntryFlush(ContextImpl::Entry* p);
};

// src: PC_PDB_2019 0x142324ec0
void Renderer2DImpl::EntryFlush(ContextImpl::Entry* p)
{
    EntryDestroy(p);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142324ec0

// @f4 0x142324ed0
namespace f4m_142324ed0 {
// FUN_142324ed0: calls virtual function 3 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_142324ed0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object_142324ed0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_142324ed0* inner;  // 10

    void FUN_142324ed0();
};

void Object_142324ed0::FUN_142324ed0()
{
    inner->Unk03();
}
}   // namespace f4m_142324ed0

// @f4 0x142324ee0
namespace f4m_142324ee0 {
// FUN_142324ee0: calls virtual function 7 of the object held at +0x50.
// src: reasoned (name unknown)
class Inner_142324ee0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_142324ee0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    Inner_142324ee0* inner;  // 50

    void FUN_142324ee0();
};

void Object_142324ee0::FUN_142324ee0()
{
    inner->Unk07();
}
}   // namespace f4m_142324ee0

// @f4 0x142324ef0
namespace f4m_142324ef0 {
struct ListedObject;

// The links of an intrusive list; they point at the listed objects themselves.
struct ListLinks {
    ListedObject* prev;
    ListedObject* next;
};

// The polymorphic part of a listed object.
struct ListedObjectBase {
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual void Function7();
    virtual void Function8();
    virtual void Function9();
    virtual void Function10();
    virtual void Function11();
    virtual void Function12();
};

// An object kept in the owner's list: vtable, list links, then its source.
struct ListedObject : ListedObjectBase, ListLinks {
    void* unk18;
    void* source;
};

void* FUN_14213f900(void* source);
void FUN_142360920(ListedObject* object);
void FUN_142362db0(ListedObject* object);

// The owner of the list.
struct ListedObjectOwner {
    void FUN_142324ef0(void* match);

    ListLinks& Objects() { return *reinterpret_cast<ListLinks*>(reinterpret_cast<char*>(this) + 0xe58); }
};

void FUN_142325550(ListedObjectOwner* owner, void* match);

// Shuts down every listed object whose source resolves to match (every object when match is null).
void ListedObjectOwner::FUN_142324ef0(void* match) {
    FUN_142325550(this, match);
    for (ListedObject* object = Objects().next; object != static_cast<ListedObject*>(&Objects());
         object = object->next) {
        if (!match || match == FUN_14213f900(object->source)) {
            object->Function12();
            FUN_142360920(object);
            FUN_142362db0(object);
        }
    }
}
}   // namespace f4m_142324ef0

// @f4 0x142324f90
namespace f4m_142324f90 {
namespace Scaleform
{

typedef unsigned int UInt32;

namespace Render
{

template<typename T>
class Rect
{
public:
    Rect() : x1(0), y1(0), x2(0), y2(0) {}

    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    void SetRect(T left, T top, T right, T bottom)
    {
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = bottom;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Viewport
{
public:
    template<typename T>
    bool GetClippedRect(Rect<T>* prect, bool orient) const;

    bool GetCullRectF(Rect<float>* prect, bool orient) const;

    int    BufferWidth;
    int    BufferHeight;
    int    Left;
    int    Top;
    int    Width;
    int    Height;
    int    ScissorLeft;
    int    ScissorTop;
    int    ScissorWidth;
    int    ScissorHeight;
    UInt32 Flags;
};

// The clipped viewport rectangle relative to the viewport's top-left corner, as floats; false when it is empty.
// src: PC_PDB_2019 0x142324f90
bool Viewport::GetCullRectF(Rect<float>* prect, bool orient) const
{
    Rect<int> r;
    if (!GetClippedRect(&r, orient))
    {
        return false;
    }
    prect->SetRect((float)(r.x1 - Left), (float)(r.y1 - Top), (float)(r.x2 - Left), (float)(r.y2 - Top));
    return true;
}

}
}
}   // namespace f4m_142324f90
