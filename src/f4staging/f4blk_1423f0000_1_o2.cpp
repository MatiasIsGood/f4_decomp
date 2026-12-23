// src/f4staging/f4blk_1423f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423f1330
namespace f4m_1423f1330 {
uint64_t FUN_1423f0e00(uint64_t, uint64_t);

uint64_t FUN_1423f1330(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg4);
    localState1.value1 = arg2;
    localState1.value3 = value1;
    localState1.value2 = arg3;
    const uint64_t callResult1 = FUN_1423f0e00(arg1, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_1423f1330

// @f4 0x1423f1360
namespace f4m_1423f1360 {
// Reference-counted string: the pointer's low two bits hold the heap type.
struct StringData
{
    size_t size;
    int refCount;
    char data[1];
};

struct String
{
    size_t heapTypeBits;

    StringData* GetData() const { return reinterpret_cast<StringData*>(heapTypeBits & ~static_cast<size_t>(3)); }
    size_t GetSize() const { return GetData()->size & ~(static_cast<size_t>(1) << 63); }
    const char* ToCStr() const { return GetData()->data; }

    void FUN_142123730(const String& source);
};

struct TextEntry
{
    void* unk00;
    void* unk08;
    void* unk10;
    String text;
};

struct TextOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    TextEntry* entry;

    bool FUN_1423efe00(const char* text, size_t length);
    bool FUN_1423f1360(const String& text);
};

// Parses the text, then keeps a copy of it in the current entry.
bool TextOwner::FUN_1423f1360(const String& text)
{
    bool result = FUN_1423efe00(text.ToCStr(), text.GetSize());
    entry->text.FUN_142123730(text);
    return result;
}
}   // namespace f4m_1423f1360

// @f4 0x1423f13c0
namespace f4m_1423f13c0 {
struct Target_1423f13c0;

class Object_1423f13c0
{
public:
    virtual void v00();
    virtual void v01();
    virtual bool Query();               // 0x10

    void FUN_1423f13c0(void* a, void* b);
    bool Flag() const { return (flags >> 1) & 1; }

    char pad08[8];
    Target_1423f13c0* target;           // 0x10
    char pad18[0x88];
    uint16_t flags;                      // 0xa0
};

void FUN_1423f0b30(Object_1423f13c0* self, void* b, bool flag);
void FUN_14228d860(Target_1423f13c0* target, void* a, void* b, bool flag);

void Object_1423f13c0::FUN_1423f13c0(void* a, void* b)
{
    if (!Query() || Flag())
        FUN_1423f0b30(this, b, Flag());
    FUN_14228d860(target, a, b, Flag());
}
}   // namespace f4m_1423f13c0

// @f4 0x1423f1450
namespace f4m_1423f1450 {
class Object;

struct Member28_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned __int64 V5();
	char pad08[0x8];
	unsigned __int64 u10;
	char pad18[0x10];
	Member28_Object k28;
	unsigned __int64 u30;
};

void FUN_1423edac0();
void FUN_142279070(void*);
void FUN_142280be0(void*, unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_142280d60(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
void FUN_142278e60(void*, unsigned __int64, unsigned __int64);
void FUN_1423f04c0(Object*);

void FUN_1423f1450(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_1423edac0();
	FUN_142279070(&apThis->k28);
	unsigned __int64 r2 = apThis->V5();
	FUN_142280be0(&apThis->k28, r2, auiArg1, auiArg2);
	unsigned __int64 v0 = apThis->u30;
	unsigned __int64 v1 = apThis->u10;
	unsigned __int64 r4 = apThis->V5();
	FUN_142280d60(&apThis->k28, r4, v1, 0, v0);
	unsigned __int64 v2 = apThis->u10;
	unsigned __int64 r6 = apThis->V5();
	FUN_142278e60(&apThis->k28, r6, v2);
	FUN_1423f04c0(apThis);
}
}   // namespace f4m_1423f1450

// @f4 0x1423f1530
namespace f4m_1423f1530 {
struct Cls_1423f1530;

struct Vtbl_1423f1530 {
    void* pad00;
    void* pad08;
    void* pad10;
    bool (*fn18)(Cls_1423f1530* self);
};

struct InnerVtbl_1423f1530 {
    void* pad00;
    uint64_t (*fn08)(void* self);
    uint64_t (*fn10)(void* self);
};

struct Cls_1423f1530 {
    Vtbl_1423f1530* vtable;
    uint8_t unk08[0x20];
    void* inner;
};

extern "C" uint64_t FUN_1423f1530(Cls_1423f1530* self, uint64_t count)
{
    if (self->vtable->fn18(self)) {
        void* inner = self->inner;
        InnerVtbl_1423f1530* ivt = *reinterpret_cast<InnerVtbl_1423f1530**>(inner);
        if (count > ivt->fn08(inner)) {
            void* inner2 = self->inner;
            InnerVtbl_1423f1530* ivt2 = *reinterpret_cast<InnerVtbl_1423f1530**>(inner2);
            return ivt2->fn10(inner2) + count;
        }
    }
    return count;
}
}   // namespace f4m_1423f1530

// @f4 0x1423f1580
namespace f4m_1423f1580 {
class DispatchInterface1423f1580_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1423f1580_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1423f1580_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1423f1580(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423f1580_13*>(arg1)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface1423f1580_21*>(value3)->Invoke();
        if (!(arg2 < callResult2)) {
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
            const uint64_t callResult3 = reinterpret_cast<DispatchInterface1423f1580_30*>(value6)->Invoke();
            return (callResult3 + arg2);
        }
        return arg2;
    }
    return arg2;
}
}   // namespace f4m_1423f1580

// @f4 0x1423f15d0
namespace f4m_1423f15d0 {
namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int  UInt32;
typedef size_t        UPInt;

template <int Stat>
class NewOverrideBase
{
};

namespace Render {

class Color
{
public:
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
    UInt32 Raw;
};

namespace Text {

struct HighlightInfo
{
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    UByte Flags;
};

} // namespace Text
} // namespace Render

namespace GFx {
namespace Text {

struct IMEStyle : public NewOverrideBase<325>
{
    enum Category
    {
        SC_CompositionSegment = 0,
        SC_ClauseSegment      = 1,
        SC_ConvertedSegment   = 2,
        SC_PhraseLengthAdj    = 3,
        SC_LowConfSegment     = 4,
        SC_MaxNum
    };

    Render::Text::HighlightInfo HighlightStyles[SC_MaxNum];
    UByte                       PresenceMask;

    bool HasElement(UPInt idx) const { return (PresenceMask & (1 << idx)) != 0; }
    void SetElement(UPInt idx, const Render::Text::HighlightInfo& style)
    {
        PresenceMask |= (UByte)(1 << idx);
        HighlightStyles[idx] = style;
    }
    const Render::Text::HighlightInfo& GetElement(UPInt idx) const { return HighlightStyles[idx]; }

    void Unite(const IMEStyle& st);
};

// src: PC_PDB_2019 0x1423f15d0
void IMEStyle::Unite(const IMEStyle& st)
{
    for (unsigned i = 0; i < SC_MaxNum; ++i)
    {
        if (st.HasElement(i))
            SetElement(i, st.GetElement(i));
    }
}

} // namespace Text
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423f15d0

// @f4 0x1423f1660
namespace f4m_1423f1660 {
struct HighlightDesc_1423f1660
{
    uint64_t pos;
    uint64_t wide;
};

struct HighlightDescStorage_1423f1660
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38;

    HighlightDescStorage_1423f1660()
        : unk18(0), unk20(0), unk34(0)
    {
        unk00 = 0;
        unk08 = 0;
        unk10 = 0;
        unk28 = 0x7ffffffe;
        unk2c = 0xff000000;
        unk30 = 0xffffffff;
        unk38 = 0x18;
    }
};

struct EditorKit_1423f1660
{
    virtual void vf00();
    virtual void vf08();
    virtual bool vf10();
    uint8_t pad08[8];
    void* docView;
    uint8_t pad18[0x28];
    uint64_t cursorPos;
    uint8_t pad48[0x58];
    union
    {
        uint16_t flags;
        struct
        {
            uint8_t flagsA0;
            uint8_t flagsA1;
        };
    };
};

void* FUN_142284ab0(void* docView);
HighlightDesc_1423f1660* FUN_1423e8010(void* manager, uint32_t pos);
HighlightDesc_1423f1660* FUN_1423e7c50(void* manager, const HighlightDescStorage_1423f1660* desc);
void FUN_14228e4f0(void* docView, const HighlightDesc_1423f1660* desc);

namespace Scaleform
{
namespace GFx
{
namespace Text
{
class EditorKit
{
public:
    void UpdateWideCursor();
};
}
}
}

// src: PC_PDB_2019 0x1423f1660
void Scaleform::GFx::Text::EditorKit::UpdateWideCursor()
{
    EditorKit_1423f1660* kit = (EditorKit_1423f1660*)this;
    if (kit->vf10())
        return;
    if ((kit->flagsA1 & 1) == 0)
        return;

    void* manager = FUN_142284ab0(kit->docView);
    HighlightDesc_1423f1660* desc = FUN_1423e8010(manager, 0x7ffffffe);
    bool wide;
    if (!desc)
    {
        HighlightDescStorage_1423f1660 storage;
        desc = FUN_1423e7c50(manager, &storage);
        wide = false;
    }
    else
    {
        wide = desc->wide != 0;
    }

    if (desc->pos == kit->cursorPos && wide == ((kit->flagsA0 >> 3) & 1))
        return;

    desc->pos = kit->cursorPos;
    bool isWide = (kit->flags & 8) != 0;
    desc->wide = isWide ? 1 : 0;
    FUN_14228e4f0(kit->docView, desc);
}
}   // namespace f4m_1423f1660

// @f4 0x1423f1750
namespace f4m_1423f1750 {
uint64_t FUN_1423f19c0(uint64_t, uint64_t);

uint64_t FUN_1423f1750(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    if (!(arg1 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
        outputValue1 = value1;
        const uint64_t callResult1 = FUN_1423f19c0(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1423f1750

// @f4 0x1423f1790
namespace f4m_1423f1790 {
struct Factory;

// The factory's virtual interface; the allocation entry point is at +0x50.
// src: reasoned name
struct FactoryVtable {
    void* unused00[10];
    void* (*allocate)(Factory* self, uint32_t size, uint32_t flags);  // +0x50
};

// A factory object.  src: reasoned name
struct Factory {
    FactoryVtable* vtable;  // +0x00
};

// An owner whose first member is the factory.  src: reasoned name
struct FactoryOwner {
    Factory* factory;  // +0x00
};

// The argument record the new object is initialised from.  src: reasoned name
struct CreationArg {
    void* value;  // +0x00
};

// Initialises the newly allocated object from the argument.  src: reasoned name
extern "C" void FUN_1423f19c0(void* created, void** value);

// Finishes the creation through the owner.  src: reasoned name
extern "C" void FUN_142141270(FactoryOwner* self, void* created);

// Allocates a 0xb0-byte object and initialises it.  src: reasoned name
void CreateObject(FactoryOwner* self, CreationArg* arg)
{
    Factory* factory = self->factory;
    void* created = factory->vtable->allocate(factory, 0xB0, 0);

    if (created != NULL) {
        void* value = arg->value;
        FUN_1423f19c0(created, &value);
    }

    FUN_142141270(self, created);
}
}   // namespace f4m_1423f1790

// @f4 0x1423f17f0
namespace f4m_1423f17f0 {
// Scaleform copy constructor: calls base ctor, sets vftable, returns this // src: PDB 1.10.155

struct TreeNode_NodeData { // src: PDB 1.10.155
    void *vftable;
};

void *FUN_142061b30(void *thisptr, const void *that); // TreeNode::NodeData::NodeData // src: PDB 1.10.155

extern const unsigned char DAT_142f0f850[];

void *FUN_1423f17f0(void *thisptr, const void *that) { // ContextData_ImplMixin copy ctor // src: PDB 1.10.155
    FUN_142061b30(thisptr, that);
    *(void **)thisptr = (void *)&DAT_142f0f850;
    return thisptr;
}
}   // namespace f4m_1423f17f0

// @f4 0x1423f1820
namespace f4m_1423f1820 {
uint64_t FUN_1421cc890(uint64_t, uint64_t);

extern unsigned char DAT_142f0f850[];

uint64_t FUN_1423f1820(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    outputValue1 = value1;
    FUN_1421cc890(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f0f850);
    return arg1;
}
}   // namespace f4m_1423f1820

// @f4 0x1423f1850
namespace f4m_1423f1850 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142061c50(ConstructedObject* object);

extern const char DAT_142f0f850;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1423f1850(ConstructedObject* object)
{
    FUN_142061c50(object);
    object->vtable = &DAT_142f0f850;
    return object;
}
}   // namespace f4m_1423f1850

// @f4 0x1423f18b0
namespace f4m_1423f18b0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423f18b0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1423f18b0(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1423f18b0

// @f4 0x1423f18f0
namespace f4m_1423f18f0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423f18f0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1423f18f0(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1423f18f0

// @f4 0x1423f1940
namespace f4m_1423f1940 {
// A reference-counted object: the base subobject, two smart pointers and a flag.
// src: reasoned name
struct RefCountedThing {
    void** m_pVtable;           // 0x00
    uint8_t m_pad08[0x88];      // 0x08
    void* m_pRef90;             // 0x90
    void* m_pRef98;             // 0x98
    uint8_t m_bFlagA0;          // 0xa0
};

// Copies the base subobject.  src: traced callee
extern "C" void FUN_142061b30(void* self, const void* other);

// Takes a reference on the object.  src: traced callee
extern "C" void FUN_14210ebf0(void* object);

// The vtable of the copy.  src: RTTI
extern "C" char DAT_142f0f8a0[];

// Copies the object, keeping references on the two smart pointers.
// src: reasoned name
RefCountedThing* FUN_1423f1940(RefCountedThing* self, const RefCountedThing* other)
{
    FUN_142061b30(self, other);
    self->m_pVtable = (void**)DAT_142f0f8a0;

    if (other->m_pRef90)
        FUN_14210ebf0(other->m_pRef90);
    self->m_pRef90 = other->m_pRef90;

    if (other->m_pRef98)
        FUN_14210ebf0(other->m_pRef98);
    self->m_pRef98 = other->m_pRef98;

    self->m_bFlagA0 = other->m_bFlagA0;
    return self;
}
}   // namespace f4m_1423f1940

// @f4 0x1423f19c0
namespace f4m_1423f19c0 {
uint64_t FUN_1421cc890(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_14210ebf0(uint64_t);

extern unsigned char DAT_142f0f8a0[];

uint64_t FUN_1423f19c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    uint64_t result;
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    outputValue1 = value151;
    FUN_1421cc890(arg1, reinterpret_cast<uintptr_t>(&outputValue1), arg3, arg4);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f0f8a0);
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value491 + 0x90);
    if (!(value521 == 0)) {
        FUN_14210ebf0(value521);
    }
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value491 + 0x90);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = value691;
    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value831 + 0x98);
    if (!(value861 == 0)) {
        FUN_14210ebf0(value861);
    }
    const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(value831 + 0x98);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = value1031;
    const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value1251 = *reinterpret_cast<const uint8_t*>(value1171 + 0xa0);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa0) = static_cast<uint8_t>(static_cast<uint32_t>(value1251));
    result = arg1;
    return result;
}
}   // namespace f4m_1423f19c0

// @f4 0x1423f1a60
namespace f4m_1423f1a60 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned char ua0;
};

extern char DAT_142f0f8a0[];
void FUN_142061c50(Object*, unsigned int);

Object* FUN_1423f1a60(Object* apThis)
{
	FUN_142061c50(apThis, 5);
	apThis->p0 = DAT_142f0f8a0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	return apThis;
}
}   // namespace f4m_1423f1a60

// @f4 0x1423f1aa0
namespace f4m_1423f1aa0 {
extern "C" {
    void FUN_1421cc050(void* param);
    void FUN_14213e730(void* param);
}

void FUN_1423f1aa0(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        FUN_1421cc050(rcx_ptr);
    }
    FUN_14213e730(param);
}
}   // namespace f4m_1423f1aa0

// @f4 0x1423f1ae0
namespace f4m_1423f1ae0 {
extern "C" void* DAT_142f0f8a0;
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_1421cc050(void* self);
extern "C" void FUN_14213e730(void* self);

struct Cls_1423f1ae0 {
    void* vtable;
    uint8_t unk08[0x38];
    void* ptr40;
    uint8_t unk48[0x48];
    void* ptr90;
    void* ptr98;
};

extern "C" void FUN_1423f1ae0(Cls_1423f1ae0* self)
{
    self->vtable = &DAT_142f0f8a0;
    if (self->ptr98 != nullptr) {
        FUN_14210ec90(self->ptr98);
    }
    if (self->ptr90 != nullptr) {
        FUN_14210ec90(self->ptr90);
    }
    if (self->ptr40 != nullptr) {
        FUN_1421cc050(&self->ptr40);
    }
    FUN_14213e730(self);
}
}   // namespace f4m_1423f1ae0

// @f4 0x1423f1b40
namespace f4m_1423f1b40 {
void FUN_142071eb0(void* apThis);

void* FUN_1423f1b40(void* apThis)
{
	FUN_142071eb0(apThis);
	return apThis;
}
}   // namespace f4m_1423f1b40

// @f4 0x1423f1b60
namespace f4m_1423f1b60 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1423f1b60(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_14210ebf0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_14210ec90(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1423f1b60

// @f4 0x1423f1ba0
namespace f4m_1423f1ba0 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423f1ba0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1423f1ba0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1423f1ba0

// @f4 0x1423f1be0
namespace f4m_1423f1be0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423f1be0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1423f1be0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1423f1be0

// @f4 0x1423f1c20
namespace f4m_1423f1c20 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1423f1c20(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_14210ebf0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_14210ec90(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1423f1c20

// @f4 0x1423f1c60
namespace f4m_1423f1c60 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned char ua0;
};

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned char ua0;
};

void FUN_142071eb0();
void FUN_14210ebf0(unsigned __int64);
void FUN_14210ec90(unsigned __int64);

Object* FUN_1423f1c60(Object* apThis, Arg1* apArg1)
{
	FUN_142071eb0();
	unsigned __int64 v0 = apArg1->u90;
	if (v0)
	{
	FUN_14210ebf0(v0);
	}
	unsigned __int64 v1 = apThis->u90;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	apThis->u90 = apArg1->u90;
	unsigned __int64 v2 = apArg1->u98;
	if (v2)
	{
	FUN_14210ebf0(v2);
	}
	unsigned __int64 v3 = apThis->u98;
	if (v3)
	{
	FUN_14210ec90(v3);
	}
	apThis->u98 = apArg1->u98;
	apThis->ua0 = (unsigned char)apArg1->ua0;
	return apThis;
}
}   // namespace f4m_1423f1c60

// @f4 0x1423f1d20
namespace f4m_1423f1d20 {
extern "C" void FUN_1421cc050(void* self);
extern "C" void FUN_14213e730(void* self);
extern "C" void FUN_140003110(void* ptr);

struct Cls_1420fb200 {
    uint8_t unk00[0x40];
    void* unk40;
};

extern "C" Cls_1420fb200* FUN_1423f1d20(Cls_1420fb200* self, uint32_t flags)
{
    if (self->unk40 != nullptr) {
        FUN_1421cc050(&self->unk40);
    }
    FUN_14213e730(self);
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1423f1d20

// @f4 0x1423f1d70
namespace f4m_1423f1d70 {
struct ReferenceCounted;
struct ObjectContainer;

struct ManagedValue
{
    uintptr_t payload;
    void* owner;
};

extern const void* const DAT_142f0f8a0[];
void FUN_14210ec90(ReferenceCounted* value);
void FUN_1421cc050(ManagedValue* value);
void FUN_14213e730(ObjectContainer* object);
void FUN_140003110(void* memory);

struct ObjectContainer
{
    const void* const* vtable;
    uintptr_t baseState[7];
    ManagedValue managedValue;
    uintptr_t containerState[8];
    ReferenceCounted* source;
    ReferenceCounted* destination;

    ObjectContainer* FUN_1423f1d70(unsigned int destructionFlags);
};

ObjectContainer* ObjectContainer::FUN_1423f1d70(unsigned int destructionFlags)
{
    vtable = DAT_142f0f8a0;
    if (destination)
        FUN_14210ec90(destination);
    if (source)
        FUN_14210ec90(source);
    if (managedValue.payload)
        FUN_1421cc050(&managedValue);
    FUN_14213e730(this);

    if (destructionFlags & 1)
        FUN_140003110(this);
    return this;
}
}   // namespace f4m_1423f1d70

// @f4 0x1423f1de0
namespace f4m_1423f1de0 {
extern "C" void FUN_1423f28c0(void* self);
extern "C" void FUN_1423f3280(void* self, void* ptr, uint32_t flag);

extern "C" void FUN_1423f1de0(void* self)
{
    uint8_t local[0x20];
    *reinterpret_cast<uint32_t*>(local) = 0;
    FUN_1423f28c0(local);
    FUN_1423f3280(self, local, 1);
}
}   // namespace f4m_1423f1de0

// @f4 0x1423f1e80
namespace f4m_1423f1e80 {
extern uint32_t DAT_14657d40c;

void* FUN_14207ffe0(void*, int);
void FUN_1423f1940(void*, void*);

void FUN_1423f1e80(void* object, void* object2)
{
    DAT_14657d40c++;
    void* result = FUN_14207ffe0(object2, 176);
    if (result != 0) {
        FUN_1423f1940(result, object);
    }
}
}   // namespace f4m_1423f1e80

// @f4 0x1423f1ec0
namespace f4m_1423f1ec0 {
extern uint32_t DAT_14657d414;

void FUN_1423f1c60(void*, void*);

void FUN_1423f1ec0(void* object, void* object2)
{
    FUN_1423f1c60(object2, object);
    DAT_14657d414++;
}
}   // namespace f4m_1423f1ec0

// @f4 0x1423f1ee0
namespace f4m_1423f1ee0 {
class Object;

class Object
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_14657d410;

void FUN_1423f1ee0(Object* apThis)
{
	++DAT_14657d410;
	apThis->V0(0);
}
}   // namespace f4m_1423f1ee0

// @f4 0x1423f1ef0
namespace f4m_1423f1ef0 {
struct Node_1423f1ef0;

struct ChunkHeader_1423f1ef0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    struct ChunkTable_1423f1ef0* table;
};

struct ChunkTable_1423f1ef0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node_1423f1ef0* slots[1];
};

struct Config_1423f1ef0
{
    uint8_t unk00[0x148];
    uint8_t flags148;
};

struct Node_1423f1ef0
{
    uint8_t unk00[0x38];
    uint8_t unk38[0x58];
    Config_1423f1ef0* config;
};

bool FUN_1423f1ef0(Node_1423f1ef0* node)
{
    uintptr_t address = (uintptr_t)node;
    ChunkHeader_1423f1ef0* chunk = (ChunkHeader_1423f1ef0*)(address & 0xfffffffffffff000);
    int64_t offset = (int64_t)(address - (uintptr_t)chunk - 0x38);
    int64_t index = offset / 56;
    Node_1423f1ef0* entry = chunk->table->slots[(uint32_t)index];
    Config_1423f1ef0* config = entry->config;
    if (config != 0)
        return ((config->flags148 >> 6) & 1) != 0;
    return false;
}
}   // namespace f4m_1423f1ef0
