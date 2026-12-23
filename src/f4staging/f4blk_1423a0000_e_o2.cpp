// src/f4staging/f4blk_1423a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423ae070
namespace f4m_1423ae070 {
struct Object;
class Type_146577eb0;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	Member8_Object k8;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142f04b50[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_1423ac040(void*);

Object* FUN_1423ae070(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142f04b50;
	FUN_1423ac040(&apThis->k8);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423ae070

// @f4 0x1423ae0c0
namespace f4m_1423ae0c0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ae0c0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae0c0

// @f4 0x1423ae130
namespace f4m_1423ae130 {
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
void FUN_14206bcd0(void* apThis);

void* FUN_1423ae130(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae130

// @f4 0x1423ae170
namespace f4m_1423ae170 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423ae170(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae170

// @f4 0x1423ae1b0
namespace f4m_1423ae1b0 {
class MemoryHeap_1423ae1b0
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
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap_1423ae1b0* DAT_146577eb0;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad00[0x18];
    int32_t RefCount;           // 0x18
};

struct ASString
{
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

} }

using Scaleform::GFx::ASString;

struct RenderFont_1423ae1b0;
void FUN_14210ec90(RenderFont_1423ae1b0* font);   // Scaleform::RefCountVImpl::Release

// Stand-in for Instances::fl::Object; its destructor is FUN_14206c290.
class Object_FUN_14206c290
{
public:
    ~Object_FUN_14206c290() throw();
    char pad00[0x40];
};

struct FontPtr_1423ae1b0
{
    ~FontPtr_1423ae1b0() throw()
    {
        if (pObject)
            FUN_14210ec90(pObject);
    }
    RenderFont_1423ae1b0* pObject;
};

class Font_1423ae1b0 : public Object_FUN_14206c290
{
public:

    static void operator delete(void* memory)
    {
        DAT_146577eb0->Free(memory);
    }

    void* FUN_1423ae1b0(uint32_t flags);

    FontPtr_1423ae1b0 pFont;        // 0x40
    ASString fontName;              // 0x48
    ASString fontStyle;             // 0x50
    ASString fontType;              // 0x58
};

void* Font_1423ae1b0::FUN_1423ae1b0(uint32_t flags)
{
    this->Font_1423ae1b0::~Font_1423ae1b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1423ae1b0

// @f4 0x1423ae230
namespace f4m_1423ae230 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ae230(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae230

// @f4 0x1423ae2a0
namespace f4m_1423ae2a0 {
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
void FUN_14206bcd0(void* apThis);

void* FUN_1423ae2a0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae2a0

// @f4 0x1423ae2e0
namespace f4m_1423ae2e0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ae2e0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae2e0

// @f4 0x1423ae350
namespace f4m_1423ae350 {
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
void FUN_14206bcd0(void* apThis);

void* FUN_1423ae350(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae350

// @f4 0x1423ae390
namespace f4m_1423ae390 {
extern void* DAT_142eca150[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1423ae390(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eca150;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423ae390

// @f4 0x1423ae3c0
namespace f4m_1423ae3c0 {
extern void* DAT_142f042e0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1423ae3c0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f042e0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423ae3c0

// @f4 0x1423ae3f0
namespace f4m_1423ae3f0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ae3f0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae3f0

// @f4 0x1423ae460
namespace f4m_1423ae460 {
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
void FUN_14206bcd0(void* apThis);

void* FUN_1423ae460(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae460

// @f4 0x1423ae4a0
namespace f4m_1423ae4a0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ae4a0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae4a0

// @f4 0x1423ae510
namespace f4m_1423ae510 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423ae510(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae510

// @f4 0x1423ae550
namespace f4m_1423ae550 {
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
void FUN_14224aa70(void* apThis);

void* FUN_1423ae550(void* apThis, unsigned int auiFlags)
{
	FUN_14224aa70(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae550

// @f4 0x1423ae5f0
namespace f4m_1423ae5f0 {
void FUN_142454380(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1423ae5f0(void* apArg1, int apArg2)
{
    FUN_142454380(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1423ae5f0

// @f4 0x1423ae620
namespace f4m_1423ae620 {
extern void* DAT_142f04480[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1423ae620(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f04480;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423ae620

// @f4 0x1423ae650
namespace f4m_1423ae650 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ae650(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae650

// @f4 0x1423ae6c0
namespace f4m_1423ae6c0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423ae6c0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae6c0

// @f4 0x1423ae700
namespace f4m_1423ae700 {
struct Object;
class Type_146577eb0;

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x58];
	Member58_Object k58;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type_146577eb0* DAT_146577eb0;
void FUN_142454380(void*);
void FUN_142219160(Object*);

Object* FUN_1423ae700(Object* apThis, unsigned int auiArg1)
{
	FUN_142454380(&apThis->k58);
	FUN_142219160(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423ae700

// @f4 0x1423ae750
namespace f4m_1423ae750 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ae750(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae750

// @f4 0x1423ae7c0
namespace f4m_1423ae7c0 {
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
void FUN_14206bcd0(void* apThis);

void* FUN_1423ae7c0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae7c0

// @f4 0x1423ae800
namespace f4m_1423ae800 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ae800(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae800

// @f4 0x1423ae870
namespace f4m_1423ae870 {
// The Scaleform global memory heap; only the slot this file needs is named.
class ScaleformMemoryHeap {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void Free(void* block);  // 12
};

extern ScaleformMemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap

struct ScaleformAS3Object;

void FUN_14206bcd0(ScaleformAS3Object* object) throw();  // base class destructor

// src: reasoned; the class has no RTTI, so the placeholder name stays.
// Scalar deleting destructor: runs the base destructor, then frees the block from the Scaleform heap.
ScaleformAS3Object* FUN_1423ae870(ScaleformAS3Object* object, unsigned int flags)
{
    FUN_14206bcd0(object);
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae870

// @f4 0x1423ae8b0
namespace f4m_1423ae8b0 {
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct CollectedObject {
    void FUN_1420c6790();

    void Release()
    {
        if ((refCount & 0x3FFFFF) != 0) {
            --refCount;
            FUN_1420c6790();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

// A counted reference to a collected object; bit 0 of the pointer marks a reference that does not count.
struct CollectedPointer {
    void Release()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }

    CollectedObject* object;
};

// The library's memory heap.
class MemoryHeap {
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
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

struct ScriptInstance {
    ~ScriptInstance()
    {
        reference.Release();
        FUN_14206e3c0();
    }

    void FUN_14206e3c0();
    ScriptInstance* FUN_1423ae8b0(uint32_t flags);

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    CollectedPointer reference;
};

// Destroys the instance (its reference at 0xC8, then the base class's teardown) and, when bit 0 of `flags` is set,
// returns its memory to the global heap; returns the instance's address.
ScriptInstance* ScriptInstance::FUN_1423ae8b0(uint32_t flags)
{
    this->~ScriptInstance();
    if (flags & 1) {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_1423ae8b0

// @f4 0x1423ae920
namespace f4m_1423ae920 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423ae920(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae920

// @f4 0x1423ae960
namespace f4m_1423ae960 {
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
void FUN_14224b170(void* apThis);

void* FUN_1423ae960(void* apThis, unsigned int auiFlags)
{
	FUN_14224b170(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae960

// @f4 0x1423ae9a0
namespace f4m_1423ae9a0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ae9a0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ae9a0

// @f4 0x1423aea10
namespace f4m_1423aea10 {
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
void FUN_14206bcd0(void* apThis);

void* FUN_1423aea10(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aea10

// @f4 0x1423aea50
namespace f4m_1423aea50 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423aea50(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423aea50

// @f4 0x1423aeac0
namespace f4m_1423aeac0 {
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
void FUN_14206bcd0(void* apThis);

void* FUN_1423aeac0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aeac0

// @f4 0x1423aeb00
namespace f4m_1423aeb00 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423aeb00(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423aeb00

// @f4 0x1423aeb70
namespace f4m_1423aeb70 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423aeb70(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423aeb70

// @f4 0x1423aebb0
namespace f4m_1423aebb0 {
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::`scalar deleting destructor' // src: PDB 1.10.155

extern unsigned __int64 DAT_146577eb0; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void __fastcall FUN_1423ad330(void *thisPtr); // Scaleform::GFx::AS3::Instances::fl_text::TextFormat::~TextFormat // src: PDB 1.10.155

void * __fastcall FUN_1423aebb0(void *thisPtr, int shouldFree) // src: PDB 1.10.155
{
    FUN_1423ad330(thisPtr);
    if ((shouldFree & 1) != 0)
    {
        void *heapPtr = (void *)DAT_146577eb0;
        void **vtable = (void **)*(void **)heapPtr;
        ((void(__fastcall **)(void *, void *))vtable)[0x60 / 8](heapPtr, thisPtr);
    }
    return thisPtr;
}
}   // namespace f4m_1423aebb0

// @f4 0x1423aebf0
namespace f4m_1423aebf0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423aebf0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423aebf0

// @f4 0x1423aec60
namespace f4m_1423aec60 {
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
void FUN_14206bcd0(void* apThis);

void* FUN_1423aec60(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aec60

// @f4 0x1423aeca0
namespace f4m_1423aeca0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423aeca0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423aeca0

// @f4 0x1423aed10
namespace f4m_1423aed10 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423aed10(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423aed10

// @f4 0x1423aed50
namespace f4m_1423aed50 {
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
void FUN_14206c290(void* apThis);

void* FUN_1423aed50(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aed50

// @f4 0x1423aed90
namespace f4m_1423aed90 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423aed90(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423aed90

// @f4 0x1423aee00
namespace f4m_1423aee00 {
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
void FUN_14206bcd0(void* apThis);

void* FUN_1423aee00(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aee00

// @f4 0x1423aee40
namespace f4m_1423aee40 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423aee40(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423aee40

// @f4 0x1423aeeb0
namespace f4m_1423aeeb0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423aeeb0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423aeeb0

// @f4 0x1423aef60
namespace f4m_1423aef60 {
extern void* DAT_142f042e0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1423aef60(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f042e0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423aef60

// @f4 0x1423aef90
namespace f4m_1423aef90 {
struct Arg2;
struct Object;

struct Member20_Arg2
{
	char data[0x20];
};

struct Member40_Arg2
{
	char data[0x20];
};

struct Member60_Arg2
{
	char data[0x20];
};

struct Member80_Arg2
{
	char data[0x20];
};

struct Membera0_Arg2
{
	char data[0x20];
};

struct Memberc0_Arg2
{
	char data[0x20];
};

struct Membere0_Arg2
{
	char data[0x20];
};

struct Member100_Arg2
{
	char data[0x20];
};

struct Member120_Arg2
{
	char data[0x20];
};

struct Member140_Arg2
{
	char data[0x20];
};

struct Member160_Arg2
{
	char data[0x20];
};

struct Member180_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x20];
	Member20_Arg2 k20;
	Member40_Arg2 k40;
	Member60_Arg2 k60;
	Member80_Arg2 k80;
	Membera0_Arg2 ka0;
	Memberc0_Arg2 kc0;
	Membere0_Arg2 ke0;
	Member100_Arg2 k100;
	Member120_Arg2 k120;
	Member140_Arg2 k140;
	Member160_Arg2 k160;
	Member180_Arg2 k180;
};

struct Member40_Object
{
	char data[0x60];
};

struct Membera0_Object
{
	char data[0x20];
};

struct Memberc0_Object
{
	char data[0x20];
};

struct Membere0_Object
{
	char data[0x20];
};

struct Member100_Object
{
	char data[0x20];
};

struct Member120_Object
{
	char data[0x40];
};

struct Member160_Object
{
	char data[0x20];
};

struct Member180_Object
{
	char data[0x20];
};

struct Member1a0_Object
{
	char data[0x40];
};

struct Member1e0_Object
{
	char data[0x28];
};

struct Member208_Object
{
	char data[0x20];
};

struct Member228_Object
{
	char data[0x20];
};

struct Member248_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Membera0_Object ka0;
	Memberc0_Object kc0;
	Membere0_Object ke0;
	Member100_Object k100;
	Member120_Object k120;
	Member160_Object k160;
	Member180_Object k180;
	Member1a0_Object k1a0;
	Member1e0_Object k1e0;
	Member208_Object k208;
	Member228_Object k228;
	Member248_Object k248;
};

void FUN_142078110();
void FUN_142080fd0(void*, void*);

void FUN_1423aef90(Object* apThis, unsigned int auiArg1, Arg2* apArg2)
{
	FUN_142078110();
	if ((unsigned int)auiArg1 >= 1)
	{
	FUN_142080fd0(&apThis->ke0, apArg2);
	}
	if ((unsigned int)auiArg1 >= 2)
	{
	FUN_142080fd0(&apThis->k1e0, &apArg2->k20);
	}
	if ((unsigned int)auiArg1 >= 3)
	{
	FUN_142080fd0(&apThis->kc0, &apArg2->k40);
	}
	if ((unsigned int)auiArg1 >= 4)
	{
	FUN_142080fd0(&apThis->ka0, &apArg2->k60);
	}
	if ((unsigned int)auiArg1 >= 5)
	{
	FUN_142080fd0(&apThis->k100, &apArg2->k80);
	}
	if ((unsigned int)auiArg1 >= 6)
	{
	FUN_142080fd0(&apThis->k228, &apArg2->ka0);
	}
	if ((unsigned int)auiArg1 >= 7)
	{
	FUN_142080fd0(&apThis->k248, &apArg2->kc0);
	}
	if ((unsigned int)auiArg1 >= 8)
	{
	FUN_142080fd0(&apThis->k208, &apArg2->ke0);
	}
	if ((unsigned int)auiArg1 >= 9)
	{
	FUN_142080fd0(&apThis->k40, &apArg2->k100);
	}
	if ((unsigned int)auiArg1 >= 0xa)
	{
	FUN_142080fd0(&apThis->k180, &apArg2->k120);
	}
	if ((unsigned int)auiArg1 >= 0xb)
	{
	FUN_142080fd0(&apThis->k1a0, &apArg2->k140);
	}
	if ((unsigned int)auiArg1 >= 0xc)
	{
	FUN_142080fd0(&apThis->k120, &apArg2->k160);
	}
	if ((unsigned int)auiArg1 >= 0xd)
	{
	FUN_142080fd0(&apThis->k160, &apArg2->k180);
	}
}
}   // namespace f4m_1423aef90
