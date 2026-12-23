// src/f4staging/f4blk_140fc0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140fc9120
namespace f4m_140fc9120 {
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();
void FUN_140fdd050(void*) throw();
void FUN_140fdd2b0(void*) throw();
void FUN_1401ca040(void*) throw();
void FUN_140fd2080() throw();

extern void* DAT_1458d4bf0;
extern void* DAT_1458d32f0;

struct StoredArray_140fc9120 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_140fc9120() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

struct Part_140fc9120 {
    unsigned char data[0x18];
    ~Part_140fc9120() throw() { FUN_140fdd050(this); }
};

struct Tail_140fc9120 {
    unsigned char data[0x10];
    ~Tail_140fc9120() throw() { FUN_140fdd2b0(this); }
};

struct Owner_140fc9120 {
    unsigned char pad[8];
    Part_140fc9120 a;               // 0x08
    Part_140fc9120 b;               // 0x20
    Part_140fc9120 c;               // 0x38
    unsigned char pad50[8];
    StoredArray_140fc9120 array;    // 0x58
    Tail_140fc9120 tail;            // 0x70

    void FUN_140fc9120();
};

void Owner_140fc9120::FUN_140fc9120()
{
    if (DAT_1458d4bf0) {
        FUN_1401ca040(DAT_1458d4bf0);
        DAT_1458d4bf0 = 0;
    }
    FUN_140fd2080();
    tail.~Tail_140fc9120();
    array.~StoredArray_140fc9120();
    c.~Part_140fc9120();
    b.~Part_140fc9120();
    a.~Part_140fc9120();
    DAT_1458d32f0 = 0;
}
}   // namespace f4m_140fc9120

// @f4 0x140fc91c0
namespace f4m_140fc91c0 {
struct Object;
struct Type1_0;
struct Type2_b8;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xb8];
	Type2_b8* pb8;
};

struct Type2_b8
{
	char pad00[0x44];
	unsigned char u44;
};



unsigned char FUN_140fc91c0(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	Type2_b8* v1 = v0->pb8;
	if (v1)
	{
	if (v1->u44 == 8)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140fc91c0

// @f4 0x140fc92f0
namespace f4m_140fc92f0 {
struct Params { float value; float extra; void* p1; void* p2; };
void FUN_140fc9330(void*, Params*);
void FUN_140fc92f0(void* self, float value) {
    Params p;
    p.value = value;
    p.extra = 0.0f;
    p.p1 = 0;
    p.p2 = 0;
    FUN_140fc9330(self, &p);
}
}   // namespace f4m_140fc92f0

// @f4 0x140fc9700
namespace f4m_140fc9700 {
struct Object_1427dad70 {
    char pad00[0x58];
    char member[1];  // 58
};
void FUN_140fdaf60(void* member, void* argument);

// Calls FUN_140fdaf60 on the member at +0x58 when an argument is given.
void FUN_140fc9700(Object_1427dad70* object, void* argument)
{
    if (argument) {
        FUN_140fdaf60(object->member, argument);
    }
}
}   // namespace f4m_140fc9700

// @f4 0x140fc9720
namespace f4m_140fc9720 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void FUN_140fde930(void*);

void FUN_140fc9720(Object* apArg1)
{
    FUN_140fde930(&apArg1->m70);
}
}   // namespace f4m_140fc9720

// @f4 0x140fc9730
namespace f4m_140fc9730 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void FUN_140fdf3d0(void*);

void FUN_140fc9730(Object* apArg1)
{
    FUN_140fdf3d0(&apArg1->m70);
}
}   // namespace f4m_140fc9730

// @f4 0x140fc98a0
namespace f4m_140fc98a0 {
struct Mgr_140fc98a0;
struct Tmp_140fc98a0 { void* p; };

struct Obj_140fc98a0
{
    char pad00[0x14];
    uint32_t id;            // 0x14
    char pad18[0xb8 - 0x18];
    void* child;            // 0xb8
};

extern Mgr_140fc98a0* DAT_1458cf080;
extern void* DAT_145ac64f0;

bool FUN_14011b060(Mgr_140fc98a0* mgr, uint32_t id);
bool FUN_1403f4da0(Obj_140fc98a0* obj);
void FUN_1403b6420(void* child, Obj_140fc98a0* obj);
void FUN_140d5b420(void* mgr, Obj_140fc98a0* obj);
void* FUN_140411410(Obj_140fc98a0* obj, Tmp_140fc98a0* tmp);
void FUN_140d241c0(void* p);

void FUN_140fc98a0(void* unused, Obj_140fc98a0* obj)
{
    if (FUN_14011b060(DAT_1458cf080, obj->id) && !FUN_1403f4da0(obj))
    {
        if (obj->child)
            FUN_1403b6420(obj->child, obj);
        FUN_140d5b420(DAT_145ac64f0, obj);
        Tmp_140fc98a0 tmp;
        FUN_140d241c0(FUN_140411410(obj, &tmp));
    }
}
}   // namespace f4m_140fc98a0

// @f4 0x140fc9910
namespace f4m_140fc9910 {
void FUN_140fcb600(void* ptr);

int32_t FUN_140fc9910(void* unused, const void** value)
{
    if (*value != nullptr)
        FUN_140fcb600(const_cast<void*>(*value));
    return 1;
}
}   // namespace f4m_140fc9910

// @f4 0x140fc9940
namespace f4m_140fc9940 {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned DAT_1438cce04;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void FUN_140d21bd0(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool FUN_140fc9940(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = DAT_1438cce04;
        else
            FUN_140d21bd0(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == DAT_1438cce04) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace f4m_140fc9940
