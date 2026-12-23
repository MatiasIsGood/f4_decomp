// src/f4staging/f4blk_1402f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1402f0000
namespace f4m_1402f0000 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402ef7a0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402f0000(void* object, uint32_t flags)
{
    FUN_1402ef7a0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402f0000

// @f4 0x1402f0070
namespace f4m_1402f0070 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_1402f0070(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1402f0070

// @f4 0x1402f00b0
namespace f4m_1402f00b0 {
struct RefBase_1402f00b0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1402f00b0 {
    RefBase_1402f00b0* obj;
};
struct Elem16_1402f00b0 {
    RefBase_1402f00b0* obj;
    uint64_t unk08;
};

struct ScrapArr_1402f00b0 {
    Elem8_1402f00b0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1402f00b0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1402f00b0::FUN_1402f00b0(bool freeMem) {
    Elem8_1402f00b0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1402f00b0

// @f4 0x1402f0130
namespace f4m_1402f0130 {
// MemoryManager globals  // src: PDB 1.10.155
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;
// BGSLensFlare's vftable  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c70bd8[];

extern "C" void FUN_140151e30(void* self);                                                        // TESForm::TESForm
extern "C" void* FUN_141b0efd0(void* buffer, unsigned __int64 size, unsigned int align, bool zeroed);  // MemoryManager::Allocate
extern "C" void FUN_141b0f450(void* buffer, unsigned int* fence);                                 // MemoryManager::UpdateInitState
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);                                  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern "C" void FUN_141b10d00(BSTArrayBase* arrayBase);                                           // BSTArrayBase::BSTArrayBase

// One BSTArray<NiPointer<BSLensFlareSpriteRenderData>,BSTArrayHeapAllocator> subobject.  // src: PDB 1.10.155
struct LensFlareSpriteArray {
    __forceinline LensFlareSpriteArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// src: PDB 1.10.155 - TESForm, the fields a lens flare form touches
struct TESForm {
    __forceinline TESForm() { FUN_140151e30(this); }

    const void* __vftable;                 // 0x00
    void* SourceFiles;                     // 0x08  TESFileContainer
    unsigned int iFormFlags;               // 0x10
    unsigned int iFormID;                  // 0x14
    unsigned short sInGameFormFlags;       // 0x18
    unsigned char cFormType;               // 0x1a
    unsigned char pad_1b[5];               // 0x1b
};

// src: PDB 1.10.155
struct BSLensFlareRenderData {
    __forceinline BSLensFlareRenderData() {
        Lock.owningThread = 0;
        Lock.lockCount = 0;
        (void)lockPair;
        uiRefCount = 0;
    }

    float FadeDistRadiusScale;             // 0x00
    float ColorInfluence;                  // 0x04
    LensFlareSpriteArray Sprites;          // 0x08
    union {
        BSSpinLock Lock;
        volatile unsigned __int64 lockPair;
    };                                     // 0x20
    unsigned int uiRefCount;               // 0x28
};

// src: PDB 1.10.155 - BGSLensFlare : TESForm, BSLensFlareRenderData
struct BGSLensFlare : TESForm, BSLensFlareRenderData {
    __forceinline BGSLensFlare() {
        cFormType = 0x9b;
        __vftable = DAT_142c70bd8;
        FadeDistRadiusScale = 1.0f;
        ColorInfluence = 0.0f;
    }
};

// ConcreteFormFactory<BGSLensFlare,155>::Create  // src: PC_PDB_2019 0x1402f0130
TESForm* FUN_1402f0130(void*)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    BGSLensFlare* pForm = (BGSLensFlare*)FUN_141b0efd0(DAT_1438cc980, sizeof(BGSLensFlare), 0, false);
    return pForm != nullptr ? new (pForm) BGSLensFlare : nullptr;
}
}   // namespace f4m_1402f0130

// @f4 0x1402f01d0
namespace f4m_1402f01d0 {
// A reference-counted object: vtable at offset 0, refcount at offset 8.
// Destroy is the second virtual function (vtable slot 1).
struct RefObject {
    virtual void Reserved() = 0;
    virtual void Destroy() = 0;
    volatile long refCount;
};

// An array-like holder whose first field points at the element array.
struct ArrayHolder {
    RefObject** data;
    uint32_t capacity;
};

// Release a range of intrusive-refcounted pointers held in an array.
// src: reasoned name - BSTArray-style release of a half-open index range
void FUN_1402f01d0(ArrayHolder* holder, uint32_t index, uint32_t count)
{
    RefObject** items = holder->data + index;
    for (uint32_t i = 0; i < count; ++i) {
        RefObject* obj = items[i];
        if (obj && _InterlockedDecrement(&obj->refCount) == 0)
            obj->Destroy();
    }
}
}   // namespace f4m_1402f01d0

// @f4 0x1402f0220
namespace f4m_1402f0220 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLensFlare factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLensFlareFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x9b);
}
}   // namespace f4m_1402f0220

// @f4 0x1402f0230
namespace f4m_1402f0230 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f0230(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f0230

// @f4 0x1402f0240
namespace f4m_1402f0240 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLensFlare factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLensFlareFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1402f0240

// @f4 0x1402f0250
namespace f4m_1402f0250 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f0250(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f0250

// @f4 0x1402f0260
namespace f4m_1402f0260 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSLensFlare factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSLensFlareFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x7b);
}
}   // namespace f4m_1402f0260

// @f4 0x1402f0270
namespace f4m_1402f0270 {
// FUN_1402f0270: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1402f0270 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1402f0270 {
    uint64_t unk00;  // 00

    void FUN_1402f0270(Inner_1402f0270* a_object);
};

void Object_1402f0270::FUN_1402f0270(Inner_1402f0270* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1402f0270

// @f4 0x1402f0290
namespace f4m_1402f0290 {
namespace record_detail {
struct Reader {
    uintptr_t unknown00;
    uintptr_t unknown08;
    const uint8_t* cursor;
    void ReadByte(uint8_t& destination) {
        destination = *cursor;
        ++cursor;
    }
};
struct Quartet {
    uint8_t bytes[4];

    void Read(Reader& stream) {
        uint8_t* destination = bytes;
        for (unsigned i = 0; i < sizeof(bytes); ++i)
            stream.ReadByte(*destination++);
    }
};
}

// src: reasoned from copying 36 consecutive bytes and advancing the input cursor.
void ReadNineByteQuartets(record_detail::Quartet* out, record_detail::Reader* reader) {
    out[0].Read(*reader);
    out[1].Read(*reader);
    out[2].Read(*reader);
    out[3].Read(*reader);
    out[4].Read(*reader);
    out[5].Read(*reader);
    out[6].Read(*reader);
    out[7].Read(*reader);
    out[8].Read(*reader);
}
}   // namespace f4m_1402f0290

// @f4 0x1402f04c0
namespace f4m_1402f04c0 {
struct Member50
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
};
void FUN_1402f06b0(Object* apThis);
extern void* DAT_142c70f00[];
void FUN_140169080(void* apThis);

Object* FUN_1402f04c0(Object* apThis)
{
	FUN_1402f06b0(apThis);
	apThis->pVtable = DAT_142c70f00;
	FUN_140169080(&apThis->k50);
	return apThis;
}
}   // namespace f4m_1402f04c0

// @f4 0x1402f04f0
namespace f4m_1402f04f0 {
struct Object;

struct Member38_Object
{
	char data[0x20];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
	Member58_Object k58;
};

void FUN_141b41ed0(void*, void*);
void FUN_142818510(Object*);

void FUN_1402f04f0(Object* apThis)
{
	FUN_141b41ed0(&apThis->k38, &apThis->k58);
	FUN_142818510(apThis);
}
}   // namespace f4m_1402f04f0

// @f4 0x1402f0520
namespace f4m_1402f0520 {
struct Object;

struct Member10_Object
{
	char data[0x40];
};

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member50_Object k50;
};

unsigned int FUN_1401316e0(unsigned __int64);
void FUN_140131730(unsigned __int64);
void FUN_140169570(void*, unsigned __int64);
void FUN_1402f05f0(unsigned __int64, void*);

unsigned char FUN_1402f0520(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int r0 = FUN_1401316e0(auiArg1);
	if ((unsigned int)r0 == 0x4d414e44)
	{
	FUN_140131730(auiArg1);
	}
	unsigned int r2 = FUN_1401316e0(auiArg1);
	if ((unsigned int)r2 == 0x4d414e46)
	{
	FUN_140169570(&apThis->k50, auiArg1);
	FUN_140131730(auiArg1);
	}
	unsigned int r5 = FUN_1401316e0(auiArg1);
	if ((unsigned int)r5 == 0x4453464c)
	{
	FUN_1402f05f0(auiArg1, &apThis->k10);
	FUN_140131730(auiArg1);
	}
	return 1;
}
}   // namespace f4m_1402f0520

// @f4 0x1402f05f0
namespace f4m_1402f05f0 {
struct Object_1402f05f0;

struct Object_1402f05f0
{
    uint8_t pad0[0x2b0];
    unsigned short m2b0; // +0x2b0
    uint8_t pad2b2[0x6];
    int m2b8; // +0x2b8
};

struct StackObj20_1402f05f0
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned short m18; // +0x18
};

unsigned char FUN_1401317f0(Object_1402f05f0*, void*, int);
void* FUN_1402f0290(void*, void*);
void* FUN_141b47f50(void*, void*);
void* FUN_141b47fb0(void*);

int FUN_1402f05f0(Object_1402f05f0* apArg1, void* apArg2)
{
    StackObj20_1402f05f0 tmp;
    tmp.m8 = apArg1->m2b8;
    FUN_141b47f50(&tmp, apArg2);
    int value2 = apArg1->m2b0;
    tmp.m10 = tmp.m0;
    tmp.m18 = value2;
    unsigned char result2 = FUN_1401317f0(apArg1, tmp.m0, tmp.m8);
    if (result2 != 0)
    {
        FUN_1402f0290(apArg2, &tmp);
    }
    FUN_141b47fb0(&tmp);
    return result2;
}
}   // namespace f4m_1402f05f0

// @f4 0x1402f0740
namespace f4m_1402f0740 {
// FUN_1402f0740: runs FUN_1401690c0 on its part at +0x50, then FUN_1402f0760 on itself.
// src: reasoned (name unknown)
struct Inner_1402f0740 {
    uint64_t unk00;  // 00

    void FUN_1401690c0();
};

struct Object_1402f0740 {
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
    Inner_1402f0740 part;  // 50

    void FUN_1402f0760();
    void FUN_1402f0740();
};

void Object_1402f0740::FUN_1402f0740()
{
    part.FUN_1401690c0();
    FUN_1402f0760();
}
}   // namespace f4m_1402f0740

// @f4 0x1402f07f0
namespace f4m_1402f07f0 {
extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap's start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* heap, int32_t* state);  // starts the heap on first use

void FUN_1401690c0(void* texture);  // TESTexture's destructor
void FUN_1402f0760(void* renderData);  // BSLensFlareSpriteRenderData's destructor

// One sprite of a lens flare; it extends BSLensFlareSpriteRenderData and holds its texture at +0x50.  src: RTTI
struct BGSLensFlareSprite {
    void* DeletingDestructor(uint32_t flags);
};

// Vtable slot 0: destroys the sprite and, when bit 0 of flags is set, returns its memory to the heap.
// src: RTTI (slot 0 of BGSLensFlareSprite's vtable, its scalar deleting destructor)
void* BGSLensFlareSprite::DeletingDestructor(uint32_t flags)
{
    FUN_1401690c0((char*)this + 0x50);
    FUN_1402f0760(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1402f07f0

// @f4 0x1402f0860
namespace f4m_1402f0860 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402f0760(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402f0860(void* object, uint32_t flags)
{
    FUN_1402f0760(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402f0860

// @f4 0x1402f0920
namespace f4m_1402f0920 {
struct Value
{
    char reserved1[8];
    float component1;
};

bool FUN_1402f0920(const Value& left, const Value& right)
{
    return !(left.component1 <= right.component1);
}
}   // namespace f4m_1402f0920

// @f4 0x1402f0930
namespace f4m_1402f0930 {
struct Record_1402f0930
{
    unsigned __int64 field00;
    float value;
};

// src: reasoned - reports whether the right float is not greater than the left, including unordered inputs.
bool IsRightFloatNotGreater(const Record_1402f0930* left, const Record_1402f0930* right)
{
    return !(right->value > left->value);
}
}   // namespace f4m_1402f0930

// @f4 0x1402f0940
namespace f4m_1402f0940 {
struct Value
{
    char reserved1[8];
    float component1;
};

bool FUN_1402f0940(const Value& left, const Value& right)
{
    return !(left.component1 >= right.component1);
}
}   // namespace f4m_1402f0940

// @f4 0x1402f0950
namespace f4m_1402f0950 {
struct Record_1402f0950
{
    unsigned __int64 field00;
    float value;
};

// src: reasoned - reports whether the left float is not greater than the right, including unordered inputs.
bool IsLeftFloatNotGreater(const Record_1402f0950* left, const Record_1402f0950* right)
{
    return !(left->value > right->value);
}
}   // namespace f4m_1402f0950

// @f4 0x1402f0980
namespace f4m_1402f0980 {
struct S1402f0980
{
    int unk00;
    int unk04;
    int unk08;
};

bool FUN_1402f0980(const S1402f0980 *a, const S1402f0980 *b)
{
    return b->unk08 == a->unk08;
}
}   // namespace f4m_1402f0980

// @f4 0x1402f0990
namespace f4m_1402f0990 {
// Item compared by the id at 0x08.
struct IdItem
{
    void* unk00;
    uint32_t id;  // 0x08
};

// Returns whether the two items have different ids.
bool FUN_1402f0990(const IdItem* first, const IdItem* second)
{
    return second->id != first->id;
}
}   // namespace f4m_1402f0990

// @f4 0x1402f09a0
namespace f4m_1402f09a0 {
struct Record_1402f09a0
{
    unsigned __int64 field00;
    int value;
};

// src: reasoned - compares the signed values in descending order.
bool IsRecordValueGreater(const Record_1402f09a0* left, const Record_1402f09a0* right)
{
    return right->value < left->value;
}
}   // namespace f4m_1402f09a0

// @f4 0x1402f09b0
namespace f4m_1402f09b0 {
struct Record_1402f09b0
{
    unsigned __int64 field00;
    int value;
};

// src: reasoned - compares the signed record values in descending inclusive order.
bool IsRecordValueGreaterOrEqual(const Record_1402f09b0* left, const Record_1402f09b0* right)
{
    return right->value <= left->value;
}
}   // namespace f4m_1402f09b0

// @f4 0x1402f09c0
namespace f4m_1402f09c0 {
struct Record_1402f09c0
{
    unsigned __int64 field00;
    int value;
};

// src: reasoned - compares the signed record values in ascending order.
bool IsRecordValueLess(const Record_1402f09c0* left, const Record_1402f09c0* right)
{
    return right->value > left->value;
}
}   // namespace f4m_1402f09c0

// @f4 0x1402f09d0
namespace f4m_1402f09d0 {
// A comparable engine record: the value tested by this routine sits at offset 8.
struct SortRecord {
    void* unk00;
    int32_t value;
};

// Returns true when the second record's value is not less than the first's.
bool FUN_1402f09d0(SortRecord* first, SortRecord* second) {
    return second->value >= first->value;
}
}   // namespace f4m_1402f09d0

// @f4 0x1402f09e0
namespace f4m_1402f09e0 {
struct FUN_1402f09e0_Range
{
    uint64_t unk00;
    int32_t  low;   // 0x08
    uint8_t  unk0C[0x1c];
    int32_t  high;  // 0x28
};

// Reasoned: whether the value at 0x08 lies within the range.
struct FUN_1402f09e0_Value
{
    bool FUN_1402f09e0(const FUN_1402f09e0_Range* range) const;

    uint64_t unk00;
    int32_t  value; // 0x08
};

bool FUN_1402f09e0_Value::FUN_1402f09e0(const FUN_1402f09e0_Range* range) const
{
    if (value >= range->low && value <= range->high)
        return true;
    return false;
}
}   // namespace f4m_1402f09e0

// @f4 0x1402f0a00
namespace f4m_1402f0a00 {
// Reasoned: an iterator (position at 0x08); compares two iterators (==).
struct FUN_1402f0a00_Iterator
{
    bool FUN_1402f0a00(const FUN_1402f0a00_Iterator& other) const;

    uint64_t unk00;
    void*    position; // 0x08
};

bool FUN_1402f0a00_Iterator::FUN_1402f0a00(const FUN_1402f0a00_Iterator& other) const
{
    return other.position == position;
}
}   // namespace f4m_1402f0a00

// @f4 0x1402f0a10
namespace f4m_1402f0a10 {
// Reasoned: an iterator (position at 0x08); compares two iterators (!=).
struct FUN_1402f0a10_Iterator
{
    bool FUN_1402f0a10(const FUN_1402f0a10_Iterator& other) const;

    uint64_t unk00;
    void*    position; // 0x08
};

bool FUN_1402f0a10_Iterator::FUN_1402f0a10(const FUN_1402f0a10_Iterator& other) const
{
    return other.position != position;
}
}   // namespace f4m_1402f0a10

// @f4 0x1402f0a20
namespace f4m_1402f0a20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1402f0a20(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402f0a20

// @f4 0x1402f0a30
namespace f4m_1402f0a30 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402f0a30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f0a30

// @f4 0x1402f0a80
namespace f4m_1402f0a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402f0a80(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402f0a80

// @f4 0x1402f0ad0
namespace f4m_1402f0ad0 {
// src: PC_PDB_2019 0x1402f0ad0

class TBO_InstanceData;

namespace BGSMod
{

namespace Filter
{
    // The code every filter value carries in its first field. A property value reports the kind of value it
    // holds (a float, an integer or a form); the operator entry of a condition carries the comparison instead.
    enum OP
    {
        kFloat = 0,
        kInt = 1,
        kForm = 2,
        kNone = 0xFF,
        kEqual = 0x80,
        kNotEqual = 0x81,
        kGreater = 0x82,
        kGreaterOrEqual = 0x83,
        kLess = 0x84,
        kLessOrEqual = 0x85,
        kRange = 0x86
    };

    union TypeUnion
    {
        bool     b;
        int32_t  i;
        float    f;
        void*    p;
        uint64_t u;
    };

    // One filter value: the code that tells how uValue is read, and the value itself. A condition is a run
    // of these entries: the value, the operator, and the upper bound of a range operator.
    class Value
    {
    public:
        OP        eOP;
        TypeUnion uValue;
    };

    typedef bool (*CompareFn)(Value arValue, Value const* apOther);
}

namespace Property
{

// The bridge interface: entry 3 is GetPropertyDisplayName and entry 10 GetPropertyValue in the game's
// bridge vtables. The entries this function never reaches are left out.
class BridgeI
{
public:
    virtual void Entry0() = 0;
    virtual void Entry1() = 0;
    virtual void Entry2() = 0;
    virtual char const* GetPropertyDisplayName(unsigned int auiProperty) const = 0;
    virtual void Entry4() = 0;
    virtual void Entry5() = 0;
    virtual void Entry6() = 0;
    virtual void Entry7() = 0;
    virtual void Entry8() = 0;
    virtual void Entry9() = 0;
    virtual bool GetPropertyValue(unsigned int auiProperty, TBO_InstanceData const& arInstance,
                                  BGSMod::Filter::Value& arValue) const = 0;

    bool Compare(unsigned int auiProperty, TBO_InstanceData const* apInstanceMin,
                 BGSMod::Filter::Value const* apItemA) const;
};

// The comparison handlers, by value kind (row) and by operator (column).
extern BGSMod::Filter::CompareFn const DAT_1436e1d20[3][7];

bool BridgeI::Compare(unsigned int auiProperty, TBO_InstanceData const* apInstanceMin,
                      BGSMod::Filter::Value const* apItemA) const
{
    BGSMod::Filter::Value utype;
    utype.eOP = BGSMod::Filter::kNone;
    utype.uValue.u = 0;
    if (GetPropertyValue(auiProperty, *apInstanceMin, utype))
    {
        bool bMatch = false;
        BGSMod::Filter::OP eType = apItemA[0].eOP;
        if (eType == utype.eOP)
        {
            unsigned int uiOp = apItemA[1].eOP;
            if (eType <= BGSMod::Filter::kForm &&
                uiOp >= BGSMod::Filter::kEqual && uiOp <= BGSMod::Filter::kRange)
            {
                BGSMod::Filter::CompareFn pfn = DAT_1436e1d20[eType][uiOp - BGSMod::Filter::kEqual];
                if (pfn)
                    bMatch = pfn(utype, apItemA);
            }
        }
        return bMatch;
    }
    return false;
}

}

}
}   // namespace f4m_1402f0ad0

// @f4 0x1402f0ba0
namespace f4m_1402f0ba0 {
namespace BGSMod {
struct Property
{
    struct Value
    {
        int32_t iType;
        uint32_t uiData0;
        uint64_t uiData1;
    };
    struct Mod
    {
        int32_t iType;
        uint32_t pad04;
        uint64_t uiData;
        uint32_t uiOp;
    };

    typedef bool (*CompareFunction)(Value aValue, const Mod* apItemA);

    static bool DoCompare(Value aValue, const Mod* apItemA);
};
}

extern BGSMod::Property::CompareFunction DAT_1436e1d20[3][7];

// src: PC_PDB_2019 0x1402f0ba0
bool BGSMod::Property::DoCompare(Value aValue, const Mod* apItemA)
{
    int iType = apItemA->iType;
    if (iType == aValue.iType)
    {
        uint32_t uiOp = apItemA->uiOp;
        if (iType <= 2 && uiOp >= 0x80 && uiOp <= 0x86)
        {
            CompareFunction pfn = DAT_1436e1d20[iType][uiOp - 0x80];
            if (pfn)
                return pfn(aValue, apItemA);
        }
    }
    return false;
}
}   // namespace f4m_1402f0ba0

// @f4 0x1402f0c20
namespace f4m_1402f0c20 {
extern uint8_t DAT_142c70f48[];
extern uint8_t DAT_142c71288[];
extern uint8_t DAT_142c712e8[];
extern uint8_t DAT_142c71328[];
extern uint8_t DAT_142c71368[];
extern uint8_t DAT_142c713a8[];
extern uint8_t DAT_142c713f0[];
void FUN_140346350();
void FUN_140139560(uint64_t);
void FUN_140140f00(uint64_t);

uint64_t * FUN_1402f0c20(uint64_t *argument1)

{
  FUN_140346350();
  FUN_140139560((uint64_t)(argument1 + 0x1d));
  FUN_140140f00((uint64_t)(argument1 + 0x1f));
  *argument1 = (uint64_t)DAT_142c70f48;
  argument1[0xd] = (uint64_t)DAT_142c71288;
  argument1[0x15] = (uint64_t)DAT_142c712e8;
  argument1[0x17] = (uint64_t)DAT_142c71328;
  argument1[0x1d] = (uint64_t)DAT_142c71368;
  argument1[0x1f] = (uint64_t)DAT_142c713a8;
  argument1[0x20] = (uint64_t)DAT_142c713f0;
  *(uint8_t *)(argument1 + 0x24) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x26;
  argument1[0x23] = 0;
  return argument1;
}
}   // namespace f4m_1402f0c20

// @f4 0x1402f0ce0
namespace f4m_1402f0ce0 {
// BGSMovableStatic (src: RTTI)
struct BGSMovableStatic {
    const void* const* vtable;
    char unknown08[0x60];
    const void* const* vtableBGSModelMaterialSwap;
    char unknown70[0x38];
    const void* const* vtableBGSPropertySheet;
    char unknownb0[0x08];
    const void* const* vtableBGSForcedLocRefType;
    char unknownc0[0x28];
    const void* const* vtableBGSDestructibleObjectForm;
    char unknownf0[0x08];
    const void* const* vtableBGSKeywordForm;
    const void* const* vtableIKeywordFormBase;
};

// src: RTTI vtable ??_7BGSMovableStatic@@6B@
extern const void* const DAT_142c70f48[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSModelMaterialSwap@@@
extern const void* const DAT_142c71288[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSPropertySheet@@@
extern const void* const DAT_142c712e8[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSForcedLocRefType@@@
extern const void* const DAT_142c71328[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSDestructibleObjectForm@@@
extern const void* const DAT_142c71368[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSKeywordForm@@@
extern const void* const DAT_142c713a8[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BIKeywordFormBase@@@
extern const void* const DAT_142c713f0[];
void FUN_140139580(void* object);
void FUN_140140f30(void* object);
void FUN_140346420(void* object);

// src: RTTI (destructor of BGSMovableStatic; the scalar deleting destructor in vtable slot 0 calls it)
void BGSMovableStatic_Destructor(BGSMovableStatic* object)
{
    object->vtable = DAT_142c70f48;
    object->vtableBGSModelMaterialSwap = DAT_142c71288;
    object->vtableBGSPropertySheet = DAT_142c712e8;
    object->vtableBGSForcedLocRefType = DAT_142c71328;
    object->vtableBGSDestructibleObjectForm = DAT_142c71368;
    object->vtableBGSKeywordForm = DAT_142c713a8;
    object->vtableIKeywordFormBase = DAT_142c713f0;
    FUN_140140f30(&object->vtableBGSKeywordForm);
    FUN_140139580(&object->vtableBGSDestructibleObjectForm);
    FUN_140346420(object);
}
}   // namespace f4m_1402f0ce0

// @f4 0x1402f0d80
namespace f4m_1402f0d80 {
// FUN_1402f0d80: clears the pointer at +0x118.
// src: reasoned (name unknown)
struct Object_1402f0d80 {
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
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    void*    value;  // 118

    void FUN_1402f0d80();
};

void Object_1402f0d80::FUN_1402f0d80()
{
    value = 0;
}
}   // namespace f4m_1402f0d80
