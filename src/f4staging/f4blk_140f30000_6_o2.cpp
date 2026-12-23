// src/f4staging/f4blk_140f30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f36190
namespace f4m_140f36190 {
void FUN_141b41d70(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_140f36190(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_141b41d70(current, argument);
        ++current;
    }
}
}   // namespace f4m_140f36190

// @f4 0x140f361f0
namespace f4m_140f361f0 {
void FUN_141b41d70(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_140f361f0(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_141b41d70(current, argument);
        ++current;
    }
}
}   // namespace f4m_140f361f0

// @f4 0x140f36250
namespace f4m_140f36250 {
// An interned, reference-counted string; the object is one pointer to the string pool entry.  src: CommonLibF4
class BSFixedString
{
public:
    const void* _data;
};

// The callee: BSFixedString's copy constructor (keeps the shared string pool entry alive).  src: PDB 1.10.155
void FUN_141b41d70(BSFixedString* pThis, const BSFixedString* aOther);

// The buffer of a small array (BSTSmallArrayHeapAllocatorCore, 24 in-object bytes here):
// while uiUsingInternalBuffer is set the elements live in Buffer's own storage, otherwise
// Buffer.pExternal is the heap block.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    union Buffer
    {
        BSFixedString* pExternal;
        BSFixedString internalBuffer[3];
    };

    unsigned int uiCapacity : 31;            // elements the current buffer holds
    unsigned int uiUsingInternalBuffer : 1;  // set: the elements are in Buffer's own storage
    Buffer Buffer;
};

// BSTSmallArrayHeapAllocator<24>  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocator24
{
    BSTSmallArrayHeapAllocatorCore Core;
};

// BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>  src: PDB 1.10.155
struct BSTArray24
{
    BSTSmallArrayHeapAllocator24 ExtendedBuffer;

    // ConstructItems<const BSFixedString&>: copy-constructs aiCount strings into the buffer
    // starting at element aiStartIndex.  src: PDB 1.10.155
    void FUN_140f36250(unsigned int aiStartIndex, unsigned int aiCount, const BSFixedString* aP0);
};

void BSTArray24::FUN_140f36250(unsigned int aiStartIndex, unsigned int aiCount, const BSFixedString* aP0)
{
    BSFixedString* pItems;
    if (this->ExtendedBuffer.Core.uiUsingInternalBuffer != 0)
        pItems = this->ExtendedBuffer.Core.Buffer.internalBuffer;
    else
        pItems = this->ExtendedBuffer.Core.Buffer.pExternal;

    BSFixedString* pDest = pItems + aiStartIndex;
    if (aiCount != 0)
    {
        __int64 i = aiCount;
        do
        {
            if (pDest != nullptr)
                FUN_141b41d70(pDest, aP0);
            ++pDest;
            --i;
        } while (i != 0);
    }
}
}   // namespace f4m_140f36250

// @f4 0x140f362b0
namespace f4m_140f362b0 {
void FUN_141b41d70(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_140f362b0(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_141b41d70(current, argument);
        ++current;
    }
}
}   // namespace f4m_140f362b0

// @f4 0x140f36310
namespace f4m_140f36310 {
void FUN_141b41d70(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_140f36310(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_141b41d70(current, argument);
        ++current;
    }
}
}   // namespace f4m_140f36310

// @f4 0x140f36410
namespace f4m_140f36410 {
void FUN_141b10d00(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x104];
    uint8_t unknown108;
};

Object* FUN_140f36410(Object* object)
{
    object->unknown000 = 0x80000000;
    FUN_141b10d00(&object->unknown108);
    return object;
}
}   // namespace f4m_140f36410

// @f4 0x140f36440
namespace f4m_140f36440 {
void FUN_141b10d00(void*);

void* FUN_140f36440(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_140f36440

// @f4 0x140f36470
namespace f4m_140f36470 {
void FUN_141b10d00(void*);

void* FUN_140f36470(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140f36470

// @f4 0x140f364a0
namespace f4m_140f364a0 {
void FUN_141b10d00(void*);

void* FUN_140f364a0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_140f364a0

// @f4 0x140f364d0
namespace f4m_140f364d0 {
void FUN_141b10d00(void*);

void* FUN_140f364d0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_140f364d0

// @f4 0x140f36500
namespace f4m_140f36500 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* FUN_140f36500(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_140f36500

// @f4 0x140f36530
namespace f4m_140f36530 {
void FUN_141b10d00(void*);

void* FUN_140f36530(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140f36530

// @f4 0x140f36a00
namespace f4m_140f36a00 {
void FUN_141b10d00(void*);

void* FUN_140f36a00(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_140f36a00

// @f4 0x140f36a30
namespace f4m_140f36a30 {
void FUN_141b10d00(void*);

void* FUN_140f36a30(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_140f36a30

// @f4 0x140f36a60
namespace f4m_140f36a60 {
void FUN_141b10d00(void*);

void* FUN_140f36a60(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140f36a60

// @f4 0x140f36a90
namespace f4m_140f36a90 {
// BSTArrayBase constructor (not declared in BSTArray.h yet).
void FUN_141b10d00(BSTArrayBase* base);

// A BSTSmallArray with 0x18 bytes of inline storage: capacity (top bit = inline storage in use), storage, size.
struct SmallArray140f36a90 {
    uint32_t capacity;   // 00
    char pad04[4];
    char local[0x18];    // 08
    BSTArrayBase base;   // 20

    SmallArray140f36a90* FUN_140f36a90();
};

// Constructor: start empty, using the inline storage.
SmallArray140f36a90* SmallArray140f36a90::FUN_140f36a90()
{
    capacity = 0x80000000;
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_140f36a90

// @f4 0x140f36ac0
namespace f4m_140f36ac0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* FUN_140f36ac0(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_140f36ac0

// @f4 0x140f36af0
namespace f4m_140f36af0 {
void FUN_141b10d00(void*);

void* FUN_140f36af0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140f36af0

// @f4 0x140f36b20
namespace f4m_140f36b20 {
void FUN_141b10d00(void*);

void* FUN_140f36b20(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_140f36b20

// @f4 0x140f36b70
namespace f4m_140f36b70 {
struct Part_141b41d70
{
    void* a;
};

Part_141b41d70* FUN_141b41d70(Part_141b41d70* self, const Part_141b41d70* src);

struct Pair_140f36b70
{
    Part_141b41d70 first;   // 0x00
    Part_141b41d70 second;  // 0x08
    void* field10;          // 0x10
    uint32_t field18;       // 0x18
};

Pair_140f36b70* FUN_140f36b70(Pair_140f36b70* self, const Pair_140f36b70* src)
{
    FUN_141b41d70(&self->first, &src->first);
    FUN_141b41d70(&self->second, &src->second);
    self->field10 = src->field10;
    self->field18 = src->field18;
    return self;
}
}   // namespace f4m_140f36b70

// @f4 0x140f36bb0
namespace f4m_140f36bb0 {
// Container whose two array members are constructed in place by the ctor below.
struct ArraySlot {
    uint64_t storage;
};

// Object built by FUN_140f36bb0; stand-in fields are named at their byte offsets.
struct TargetObject {
    uint32_t indexA;   // +0x000
    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;  // +0x008..+0x0ff
    uint64_t unk100;   // +0x100
    ArraySlot slotA;   // +0x108
    uint32_t indexB;   // +0x110
    uint64_t unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190;
    uint64_t unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210;
    uint64_t unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290;
    uint64_t unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310;
    uint64_t unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388, unk390;
    uint64_t unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410;
    uint64_t unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490;
    uint64_t unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510;
    ArraySlot slotB;   // +0x518
};

void FUN_141b10d00(ArraySlot* slot);

TargetObject* FUN_140f36bb0(TargetObject* self) {
    self->indexA = 0x80000000u;
    FUN_141b10d00(&self->slotA);
    self->indexB = 0x80000000u;
    FUN_141b10d00(&self->slotB);
    return self;
}
}   // namespace f4m_140f36bb0

// @f4 0x140f36bf0
namespace f4m_140f36bf0 {
struct Member48
{
	char data[0x8];
};

struct Member158
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x44];
	Member48 k48;
	unsigned int u50;
	char pad54[0x104];
	Member158 k158;
};
void FUN_141b10d00(void* apThis);

Object* FUN_140f36bf0(Object* apThis)
{
	apThis->u0 = 0x80000000;
	FUN_141b10d00(&apThis->k48);
	apThis->u50 = 0x80000000;
	FUN_141b10d00(&apThis->k158);
	return apThis;
}
}   // namespace f4m_140f36bf0

// @f4 0x140f36c30
namespace f4m_140f36c30 {
extern "C" {
void FUN_141b41e60(void* elem);
void FUN_141b11be0(void* arr);
void FUN_141b10fc0(void* member);
}

struct _140f36c30_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_140f36c30 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[16];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140f36c30();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140f36c30::Clear_140f36c30() {
    if (Data()) {
        uint32_t n = size;
        _140f36c30_Elem* p = (_140f36c30_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b41e60(&p[i]);
        }
        FUN_141b11be0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_140f36c30

// @f4 0x140f36cb0
namespace f4m_140f36cb0 {
// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { FUN_141b41e60(this); }
    static void FUN_141b41e60(BSFixedString* string);
};

// Small-buffer allocator: inline storage while the top bit of the capacity word is set.
struct SmallArrayAllocator
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        void* heap;
        uint8_t local[0x18];
    };  // 0x08

    void* GetData() { return (capacity >> 31) ? local : heap; }
};

void FUN_141b11be0(SmallArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);

// BSTSmallArray<BSFixedString>.
struct SmallStringArray : SmallArrayAllocator, BSTArrayBase
{
    void FUN_140f36cb0();
};

// Destroys the array: releases every string, frees the block, then destroys the base.
void SmallStringArray::FUN_140f36cb0()
{
    if (GetData())
    {
        uint32_t count = size;
        BSFixedString* string = static_cast<BSFixedString*>(GetData());
        for (uint32_t i = 0; i < count; ++i, ++string)
            string->~BSFixedString();
        FUN_141b11be0(this);
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140f36cb0

// @f4 0x140f36d30
namespace f4m_140f36d30 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

// The trailing array header (size field) with its own destructor FUN_141b10fc0.
struct ArrayHeader_140f36d30
{
    uint32_t size;
    void FUN_141b10fc0() throw();
};

struct SmallArray_140f36d30
{
    uint32_t flags;                 // 0x00: bit 31 = elements are stored inline
    uint32_t pad04;
    BSFixedString_FUN_141b41e60* storage;   // 0x08: pointer, or the inline elements
    char pad10[0x30 - 0x10];
    ArrayHeader_140f36d30 header;   // 0x30

    void FUN_141b11be0() throw();
    void FUN_140f36d30() throw();
};

void SmallArray_140f36d30::FUN_140f36d30() throw()
{
    uint32_t local = flags >> 31;
    BSFixedString_FUN_141b41e60* first = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
    if (first)
    {
        uint32_t count = header.size;
        BSFixedString_FUN_141b41e60* it = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].~BSFixedString_FUN_141b41e60();
        FUN_141b11be0();
        header.size = 0;
    }
    header.FUN_141b10fc0();
}
}   // namespace f4m_140f36d30

// @f4 0x140f36e90
namespace f4m_140f36e90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140f36e90(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f36e90

// @f4 0x140f36ee0
namespace f4m_140f36ee0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamWrite, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamWrite
{
public:
	virtual ~BSPathingStreamWrite() {}

	void* FUN_140f36ee0(unsigned int flags);
};

void* BSPathingStreamWrite::FUN_140f36ee0(unsigned int flags)
{
	this->BSPathingStreamWrite::~BSPathingStreamWrite();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f36ee0

// @f4 0x140f36f30
namespace f4m_140f36f30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamWrite, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamWrite
{
public:
	virtual ~BSPathingStreamWrite() {}

	void* FUN_140f36f30(unsigned int flags);
};

void* BSPathingStreamWrite::FUN_140f36f30(unsigned int flags)
{
	this->BSPathingStreamWrite::~BSPathingStreamWrite();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f36f30
