// src/f4staging/f4blk_142480000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x142489070
namespace f4m_142489070 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}

    float x;
    float y;
    float z;
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();

    volatile long uiRefCount;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    T* pPtr;
};

class BSNavmeshInfo {
public:
    uint32_t NavMeshID;                                 // 0x00
    NiPoint3 ApproxLocation;                            // 0x04
    void* pConnectedDoorsA;                             // 0x10
    uint32_t* pAdjacentMeshesA;                         // 0x18
    uint8_t AdjacentDynamicMeshesA[0x18];               // 0x20
    uint16_t usConnectedDoorCount;                      // 0x38
    uint16_t usAdjacentMeshCount;                       // 0x3a
    float fPreferredPercent;                            // 0x3c
    void* pNavMesh;                                     // 0x40
    void* pBounds;                                      // 0x48
    BSTSmartPointer<BSPathingCell> spCell;              // 0x50
    uint16_t usPreferredStartIndex;                     // 0x58
    uint8_t uiFlags;                                    // 0x5a
};

struct NavmeshInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMeshInfo);

    NiPoint3 Location;                                  // 0x00
    const BSNavmeshInfo* pNavMesh;                      // 0x10
    const NavmeshInfoArray* pNavMeshes;                 // 0x18
    BSTSmartPointer<BSPathingCell> spCell;              // 0x20
    uint16_t usTriangle;                                // 0x28
    uint8_t uiFlags;                                    // 0x2a
    uint8_t uiClientData;                               // 0x2b
};

// src: PC_PDB_2019 0x142489070
BSPathingLocation::BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMeshInfo)
    : Location(arLocation),
      pNavMesh(apNavMeshInfo),
      pNavMeshes(0),
      spCell(apNavMeshInfo->spCell),
      usTriangle(0xffff),
      uiFlags(1),
      uiClientData(0)
{
}
}   // namespace f4m_142489070

// @f4 0x1424890c0
namespace f4m_1424890c0 {
struct Point_1424890c0
{
    void Set(const Point_1424890c0& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }

    int32_t x, y, z;
};

struct RefCounted_1424890c0
{
    void*         vtable;
    volatile long refCount; // 0x08
};

struct Source_1424890c0
{
    uint8_t               unk00[0x50];
    RefCounted_1424890c0* model; // 0x50
};

struct Object_1424890c0
{
    Object_1424890c0* FUN_1424890c0(const Point_1424890c0& point, Source_1424890c0* source, uint16_t id); // constructor

    Point_1424890c0       point;  // 0x00
    uint8_t               unk0C[4];
    Source_1424890c0*     source; // 0x10
    void*                 unk18;  // 0x18
    RefCounted_1424890c0* model;  // 0x20
    uint16_t              id;     // 0x28
    uint8_t               active; // 0x2a
    uint8_t               unk2B;  // 0x2b
};

Object_1424890c0* Object_1424890c0::FUN_1424890c0(const Point_1424890c0& p, Source_1424890c0* s, uint16_t i)
{
    point.Set(p);
    source = s;
    unk18 = NULL;
    model = s->model;
    if (s->model)
    {
        _InterlockedIncrement(&s->model->refCount);
    }
    id = i;
    active = 1;
    unk2B = 0;
    return this;
}
}   // namespace f4m_1424890c0

// @f4 0x142489110
namespace f4m_142489110 {
extern uint64_t DAT_1458ceb18;
void FUN_14248b3f0(uint64_t, uint64_t, uint64_t);

uint32_t * FUN_142489110(uint32_t *argument1,uint32_t *argument2,uint64_t argument3)



{

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = 0;

  argument1[10] = 0xffff;

  FUN_14248b3f0((uint64_t)(argument1),(uint64_t)(argument3),(uint64_t)(DAT_1458ceb18 + 8));

  return argument1;

}
}   // namespace f4m_142489110

// @f4 0x142489170
namespace f4m_142489170 {
void FUN_14248b3f0(uint64_t, uint64_t, uint64_t);

uint32_t *

FUN_142489170(uint32_t *argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4)



{

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = 0;

  argument1[10] = 0xffff;

  FUN_14248b3f0((uint64_t)(argument1),(uint64_t)(argument3),(uint64_t)(argument4));

  return argument1;

}
}   // namespace f4m_142489170

// @f4 0x1424891c0
namespace f4m_1424891c0 {
struct Counted_14253cdf0 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Drops the reference the object holds at +0x20; the last reference destroys the pointee (deleting destructor).
void FUN_1424891c0(char* object)
{
    Counted_14253cdf0* released = *reinterpret_cast<Counted_14253cdf0**>(object + 0x20);
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        released->DeletingDestructor(1);
    }
}
}   // namespace f4m_1424891c0

// @f4 0x1424891f0
namespace f4m_1424891f0 {
struct Object_1424891f0 {
    virtual void unk00(int flags) = 0;

    long refCount;
    uint32_t unk0c;
};

struct CopyableRecord_1424891f0 {
    uint32_t field00;                 
    uint32_t unk04;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    Object_1424891f0* object;       
    uint16_t unk28;                 
    uint8_t unk2a;                  
    uint8_t unk2b;                  
};

CopyableRecord_1424891f0* FUN_1424891f0(CopyableRecord_1424891f0* dest, const CopyableRecord_1424891f0* src)
{
    dest->field00 = src->field00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;
    dest->unk28 = src->unk28;
    dest->unk2a = src->unk2a;

    Object_1424891f0* incoming = src->object;
    Object_1424891f0* previous = dest->object;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        dest->object = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    dest->unk2b = src->unk2b;
    return dest;
}
}   // namespace f4m_1424891f0

// @f4 0x142489280
namespace f4m_142489280 {
struct RefCounted_142489280 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_142489280 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint64_t unk18;
    RefCounted_142489280* ptr20;
    uint16_t unk28;
    uint8_t unk2a;
};

extern "C" void FUN_142489280(Cls_142489280* self, void* arg)
{
    self->unk18 = 0;
    self->ptr10 = arg;
    RefCounted_142489280* rax = *reinterpret_cast<RefCounted_142489280**>(static_cast<uint8_t*>(arg) + 0x50);
    RefCounted_142489280* rcx = self->ptr20;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr20 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk2a |= 1;
    self->unk28 = 0xFFFF;
}
}   // namespace f4m_142489280

// @f4 0x1424892e0
namespace f4m_1424892e0 {
class RefObject_1424892e0
{
public:
    virtual void DeleteThis(uint32_t flags);   // 0x00
    volatile long refCount;                    // 0x08
};

struct Manager_1424892e0
{
    virtual void v0();
    virtual bool FUN_Lookup(void* key, RefObject_1424892e0** current, RefObject_1424892e0** found);   // 0x08
};

extern Manager_1424892e0* DAT_145a060e0;

class Record_1424892e0
{
public:
    void FUN_1424892e0(const Record_1424892e0* other);

    uint32_t a;                     // 0x00
    uint32_t b;                     // 0x04
    uint32_t c;                     // 0x08
    char pad0c[0x20 - 0x0c];
    RefObject_1424892e0* object;    // 0x20
    uint16_t id;                    // 0x28
};

void FUN_14248b320(Record_1424892e0* self, const Record_1424892e0* other, RefObject_1424892e0** object);

void Record_1424892e0::FUN_1424892e0(const Record_1424892e0* other)
{
    RefObject_1424892e0* found = 0;
    a = other->a;
    b = other->b;
    c = other->c;
    id = 0xffff;
    bool ok = DAT_145a060e0->FUN_Lookup(this, &object, &found);
    RefObject_1424892e0* newObj = found;
    if (ok && newObj != object)
    {
        RefObject_1424892e0* old = object;
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        object = newObj;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
        FUN_14248b320(this, other, &object);
    }
    RefObject_1424892e0* p = found;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->DeleteThis(1);
}
}   // namespace f4m_1424892e0

// @f4 0x1424893c0
namespace f4m_1424893c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
};

void FUN_1424893c0(UnkObject* self, uint16_t value) {
    self->unk28 = value;
}
}   // namespace f4m_1424893c0

// @f4 0x1424893d0
namespace f4m_1424893d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    int m0;
    int m4;
    int m8;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    Object5* m20;
    unsigned short m28;
    unsigned char m2a;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    virtual void vf0(int, Object3*);
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual Object7* vf1(void*);
};

struct Object7
{
    Object8* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object8
{
    void* m0;
};

extern Object6* DAT_1458ceb18;

void* FUN_1424893d0(Object2* apArg1, Object* apArg2, Object3* apArg3)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m4 = apArg2->m4;
    (&apArg1->m8)[0] = apArg2->m8;
    apArg1->m2a = 0;
    apArg1->m28 = 0xffff;
    if ((void*)apArg3->m0 != (void*)apArg1->m20)
    {
        void* value3 = apArg3->m0;
        Object5* value4 = apArg1->m20;
        if (apArg3->m0 != 0)
        {
            void* value = apArg3->m0;
            void* value2 = apArg1->m20;
            _InterlockedIncrement((long*)&apArg3->m0->m8);
            value3 = value;
            value4 = (Object5*)value2;
        }
        apArg1->m20 = (Object5*)value3;
        if (value4 != 0)
        {
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->vf0(1, apArg3);
            }
        }
    }
    Object7* result2 = (Object7*)DAT_1458ceb18->vf1(apArg3->m0);
    apArg1->m18 = result2;
    if (result2 != 0 && result2->m10 == 1)
    {
        void* value7 = result2->m0;
        void* value8 = result2->m0->m0;
        apArg1->m2a |= 1;
        apArg1->m18 = 0;
        apArg1->m10 = value8;
        return value7;
    }
    apArg1->m2a &= -2;
    apArg1->m10 = 0;
    return result2;
}
}   // namespace f4m_1424893d0

// @f4 0x142489760
namespace f4m_142489760 {
uint64_t FUN_142489760(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x2a);
            if (!((value3 & 1) == 0)) {
                const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
                return value5;
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return value1;
}
}   // namespace f4m_142489760

// @f4 0x142489790
namespace f4m_142489790 {
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_14248b9a0(void* p);

class Source {
public:
    bool Fill(ScrapArray* out);

    void* pad0;
    void* pad1;
    void* item;
    void* other;
};

bool Source::Fill(ScrapArray* out)
{
    if (out->data) {
        out->size = 0;
    }
    if (item) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(out);
        uint32_t index = out->AddUninitialized(functor, out->capacity, 8);
        if (index != 0xffffffff) {
            void** slot = (void**)((uint8_t*)out->data + (uint64_t)index * 8);
            if (slot) {
                *slot = item;
            }
        }
    } else {
        if (other) {
            FUN_14248b9a0(other);
        }
    }
    return out->size != 0;
}
}   // namespace f4m_142489790

// @f4 0x142489830
namespace f4m_142489830 {
extern "C" void FUN_14250edb0(void* self, void* ptr);

struct RefCounted_142489830 {
    void* vtable;
    volatile long refCount;
    uint32_t pad0c;
};

struct Cls_142489830 {
    uint8_t unk00[0x10];
    void* field10;
};

extern "C" bool FUN_142489830(Cls_142489830* self, RefCounted_142489830** slot)
{
    RefCounted_142489830* obj = *slot;
    if (obj != nullptr) {
        *slot = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DeletingDtor)(RefCounted_142489830*, int);
            DeletingDtor dtor = *reinterpret_cast<DeletingDtor*>(obj->vtable);
            dtor(obj, 1);
        }
    }
    if (self->field10 != nullptr) {
        FUN_14250edb0(self->field10, slot);
    }
    return *slot != nullptr;
}
}   // namespace f4m_142489830

// @f4 0x142489890
namespace f4m_142489890 {
extern "C" bool FUN_14250ee00(void* self);

struct Cls_142489890 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x10];
    uint16_t field28;
};

extern "C" bool FUN_142489890(Cls_142489890* self, uint64_t param2, uint16_t* out)
{
    void* p = self->ptr10;
    if (p != nullptr && self->field28 != 0xFFFF) {
        if (FUN_14250ee00(p)) {
            *out = self->field28;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142489890

// @f4 0x1424898f0
namespace f4m_1424898f0 {
extern "C" bool FUN_14250edb0(void* self);

struct Cls_142489890 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x10];
    uint16_t field28;
};

extern "C" bool FUN_1424898f0(Cls_142489890* self, uint64_t param2, uint16_t* out)
{
    void* p = self->ptr10;
    if (p != nullptr && self->field28 != 0xFFFF) {
        if (FUN_14250edb0(p)) {
            *out = self->field28;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424898f0

// @f4 0x142489990
namespace f4m_142489990 {
extern "C" bool FUN_14250edb0(void* self, void** out);

struct Cls_142489990 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint8_t unk18[0x10];
    uint16_t unk28;
};

struct RefCounted_142489990 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Out_142489990 {
    void* unk00;
    uint16_t unk08;
    uint8_t unk0a[6];
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" bool FUN_142489990(Cls_142489990* self, Out_142489990* out)
{
    void* rcx = self->unk10;
    bool bl = false;
    if (rcx != nullptr && self->unk28 != 0xffff) {
        void* result = nullptr;
        bool ok = FUN_14250edb0(rcx, &result);
        rcx = result;
        if (ok) {
            out->unk00 = rcx;
            out->unk08 = self->unk28;
            bl = true;
            out->unk10 = self->unk00;
            out->unk14 = self->unk04;
            out->unk18 = self->unk08;
        }
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_142489990*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    return bl;
}
}   // namespace f4m_142489990

// @f4 0x142489a30
namespace f4m_142489a30 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void* FUN_142489a30(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x40) : 0; }
}   // namespace f4m_142489a30

// @f4 0x142489a50
namespace f4m_142489a50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_142489a50(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_142489a50

// @f4 0x142489a60
namespace f4m_142489a60 {
struct Object;
struct Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	char pad18[0x10];
	unsigned short u28;
};

struct Type1_10
{
	char pad00[0x40];
	unsigned __int64 u40;
};



unsigned char FUN_142489a60(Object* apThis)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	if (v0->u40)
	{
	if (apThis->u28 != 0xffff)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_142489a60

// @f4 0x142489a90
namespace f4m_142489a90 {
// The object the global at 0x1458ceb18 points to; only its member at +8 is used here.
struct Global_1458ceb18
{
	void* m_00;  // 00
	void* m_08;  // 08
};

extern Global_1458ceb18* DAT_1458ceb18;

void FUN_142489ab0(void* a_object, void** a_entry);

// Calls FUN_142489ab0 with the member at +8 of the object the global points to.
void FUN_142489a90(void* a_object)
{
	FUN_142489ab0(a_object, &DAT_1458ceb18->m_08);
}
}   // namespace f4m_142489a90

// @f4 0x142489f70
namespace f4m_142489f70 {
void FUN_142489ab0(void* self);

// src: reasoned - sets field +0x28 to 0xffff then tail-calls FUN_142489ab0
void FUN_142489f70(void* self)
{
    *(unsigned short*)((char*)self + 0x28) = 0xffff;
    FUN_142489ab0(self);
}
}   // namespace f4m_142489f70

// @f4 0x142489f90
namespace f4m_142489f90 {
// The object the global at 0x1458ceb18 points to; only its member at +8 is used here.
struct Global_1458ceb18
{
	void* m_00;  // 00
	void* m_08;  // 08
};

extern Global_1458ceb18* DAT_1458ceb18;

void FUN_142489fb0(void* a_object, void** a_entry);

// Calls FUN_142489fb0 with the member at +8 of the object the global points to.
void FUN_142489f90(void* a_object)
{
	FUN_142489fb0(a_object, &DAT_1458ceb18->m_08);
}
}   // namespace f4m_142489f90
