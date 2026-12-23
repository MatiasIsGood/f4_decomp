// src/f4staging/f4blk_142590000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdexcept>
#include <cstdint>
#include <vector>

// @f4 0x142598160
namespace f4m_142598160 {
// A linked node whose second link field sits at offset 0x08.
struct LinkedObjectC {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's second link field.
void** FUN_142598160(LinkedObjectC* self)
{
    return &self->unk08;
}
}   // namespace f4m_142598160

// @f4 0x142598170
namespace f4m_142598170 {
// A linked node whose forward link sits at offset 0x08.
struct LinkedObjectD {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's link field.
void** FUN_142598170(LinkedObjectD* self)
{
    return &self->unk08;
}
}   // namespace f4m_142598170

// @f4 0x142598180
namespace f4m_142598180 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl_142598180 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** FUN_142598180(StdFuncImpl_142598180* self) {
    return &self->m_value;
}
}   // namespace f4m_142598180

// @f4 0x142598190
namespace f4m_142598190 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl_142598190 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** FUN_142598190(StdFuncImpl_142598190* self) {
    return &self->m_value;
}
}   // namespace f4m_142598190

// @f4 0x1425981a0
namespace f4m_1425981a0 {
// The callable node whose data pointer sits at offset 0x08.
struct FuncImplHolder {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's second field.
void** FUN_1425981a0(FuncImplHolder* self)
{
    return &self->unk08;
}
}   // namespace f4m_1425981a0

// @f4 0x1425981b0
namespace f4m_1425981b0 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl_1425981b0 {
    void* m_vftable;  // 0x00
    void* m_value;  // 0x08
};

void** FUN_1425981b0(StdFuncImpl_1425981b0* self) {
    return &self->m_value;
}
}   // namespace f4m_1425981b0

// @f4 0x1425981c0
namespace f4m_1425981c0 {
void* FUN_1425981c0(void* value)
{
    return value;
}
}   // namespace f4m_1425981c0

// @f4 0x1425981d0
namespace f4m_1425981d0 {
void* FUN_1425981d0(void* value)
{
    return value;
}
}   // namespace f4m_1425981d0

// @f4 0x1425981e0
namespace f4m_1425981e0 {
// Returns its argument unchanged.
void* FUN_1425981e0(void* object)
{
    return object;
}
}   // namespace f4m_1425981e0

// @f4 0x1425981f0
namespace f4m_1425981f0 {
void* FUN_1425981f0(void* value)
{
    return value;
}
}   // namespace f4m_1425981f0

// @f4 0x142598200
namespace f4m_142598200 {
void* FUN_142598200(void* value)
{
    return value;
}
}   // namespace f4m_142598200

// @f4 0x142598210
namespace f4m_142598210 {
void* FUN_142598210(void* value)
{
    return value;
}
}   // namespace f4m_142598210

// @f4 0x142598220
namespace f4m_142598220 {
// Returns its argument unchanged.
void* FUN_142598220(void* object)
{
    return object;
}
}   // namespace f4m_142598220

// @f4 0x142598230
namespace f4m_142598230 {
// Returns its argument unchanged.
void* FUN_142598230(void* object)
{
    return object;
}
}   // namespace f4m_142598230

// @f4 0x142598240
namespace f4m_142598240 {
// Returns its argument unchanged.
void* FUN_142598240(void* object)
{
    return object;
}
}   // namespace f4m_142598240

// @f4 0x142598250
namespace f4m_142598250 {
// Returns its argument unchanged.
void* FUN_142598250(void* object)
{
    return object;
}
}   // namespace f4m_142598250

// @f4 0x142598260
namespace f4m_142598260 {
// Returns its argument unchanged.
void* FUN_142598260(void* object)
{
    return object;
}
}   // namespace f4m_142598260

// @f4 0x142598270
namespace f4m_142598270 {
void* FUN_142598270(void* value)
{
    return value;
}
}   // namespace f4m_142598270

// @f4 0x142598280
namespace f4m_142598280 {
void* FUN_142598280(void* value)
{
    return value;
}
}   // namespace f4m_142598280

// @f4 0x142598290
namespace f4m_142598290 {
void* FUN_142598290(void* value)
{
    return value;
}
}   // namespace f4m_142598290

// @f4 0x1425982a0
namespace f4m_1425982a0 {
// Returns its argument unchanged.
void* FUN_1425982a0(void* object)
{
    return object;
}
}   // namespace f4m_1425982a0

// @f4 0x1425982b0
namespace f4m_1425982b0 {
void* FUN_1425982b0(void* value)
{
    return value;
}
}   // namespace f4m_1425982b0

// @f4 0x1425982c0
namespace f4m_1425982c0 {
void* FUN_1425982c0(void* value)
{
    return value;
}
}   // namespace f4m_1425982c0

// @f4 0x1425982d0
namespace f4m_1425982d0 {
void* FUN_1425982d0(void* value)
{
    return value;
}
}   // namespace f4m_1425982d0

// @f4 0x1425982e0
namespace f4m_1425982e0 {
// Returns its argument unchanged.
void* FUN_1425982e0(void* object)
{
    return object;
}
}   // namespace f4m_1425982e0

// @f4 0x1425982f0
namespace f4m_1425982f0 {
void* FUN_1425982f0(void* value)
{
    return value;
}
}   // namespace f4m_1425982f0

// @f4 0x142598300
namespace f4m_142598300 {
void* FUN_142598300(void* value)
{
    return value;
}
}   // namespace f4m_142598300

// @f4 0x142598310
namespace f4m_142598310 {
// Returns its argument unchanged.
void* FUN_142598310(void* object)
{
    return object;
}
}   // namespace f4m_142598310

// @f4 0x142598320
namespace f4m_142598320 {
void* FUN_142598320(void* value)
{
    return value;
}
}   // namespace f4m_142598320

// @f4 0x142598330
namespace f4m_142598330 {
void* FUN_142598330(void* value)
{
    return value;
}
}   // namespace f4m_142598330

// @f4 0x142598340
namespace f4m_142598340 {
void* FUN_142598340(void* value)
{
    return value;
}
}   // namespace f4m_142598340

// @f4 0x142598350
namespace f4m_142598350 {
// Returns its argument unchanged.
void* FUN_142598350(void* object)
{
    return object;
}
}   // namespace f4m_142598350

// @f4 0x142598360
namespace f4m_142598360 {
void* FUN_142598360(void* value)
{
    return value;
}
}   // namespace f4m_142598360

// @f4 0x142598370
namespace f4m_142598370 {
void* FUN_142598370(void* value)
{
    return value;
}
}   // namespace f4m_142598370

// @f4 0x142598380
namespace f4m_142598380 {
void* FUN_142598380(void* value)
{
    return value;
}
}   // namespace f4m_142598380

// @f4 0x142598390
namespace f4m_142598390 {
// Returns its argument unchanged.
void* FUN_142598390(void* object)
{
    return object;
}
}   // namespace f4m_142598390

// @f4 0x1425983a0
namespace f4m_1425983a0 {
void* FUN_1425983a0(void* value)
{
    return value;
}
}   // namespace f4m_1425983a0

// @f4 0x1425983b0
namespace f4m_1425983b0 {
void* FUN_1425983b0(void* value)
{
    return value;
}
}   // namespace f4m_1425983b0

// @f4 0x1425983c0
namespace f4m_1425983c0 {
void* FUN_1425983c0(void* value)
{
    return value;
}
}   // namespace f4m_1425983c0

// @f4 0x1425983d0
namespace f4m_1425983d0 {
// Returns its argument unchanged.
void* FUN_1425983d0(void* object)
{
    return object;
}
}   // namespace f4m_1425983d0

// @f4 0x1425983e0
namespace f4m_1425983e0 {
void* FUN_1425983e0(void* value)
{
    return value;
}
}   // namespace f4m_1425983e0

// @f4 0x1425983f0
namespace f4m_1425983f0 {
void* FUN_1425983f0(void* value)
{
    return value;
}
}   // namespace f4m_1425983f0

// @f4 0x142598400
namespace f4m_142598400 {
// Returns its argument unchanged.
void* FUN_142598400(void* object)
{
    return object;
}
}   // namespace f4m_142598400

// @f4 0x142598410
namespace f4m_142598410 {
void* FUN_142598410(void* value)
{
    return value;
}
}   // namespace f4m_142598410

// @f4 0x142598420
namespace f4m_142598420 {
void* FUN_142598420(void* value)
{
    return value;
}
}   // namespace f4m_142598420

// @f4 0x142598430
namespace f4m_142598430 {
void* FUN_142598430(void* value)
{
    return value;
}
}   // namespace f4m_142598430

// @f4 0x142598440
namespace f4m_142598440 {
// Returns its argument unchanged.
void* FUN_142598440(void* object)
{
    return object;
}
}   // namespace f4m_142598440

// @f4 0x142598450
namespace f4m_142598450 {
void* FUN_142598450(void* value)
{
    return value;
}
}   // namespace f4m_142598450

// @f4 0x142598460
namespace f4m_142598460 {
void* FUN_142598460(void* value)
{
    return value;
}
}   // namespace f4m_142598460

// @f4 0x142598470
namespace f4m_142598470 {
void* FUN_142598470(void* value)
{
    return value;
}
}   // namespace f4m_142598470

// @f4 0x142598480
namespace f4m_142598480 {
// Returns its argument unchanged.
void* FUN_142598480(void* object)
{
    return object;
}
}   // namespace f4m_142598480

// @f4 0x142598490
namespace f4m_142598490 {
void* FUN_142598490(void* value)
{
    return value;
}
}   // namespace f4m_142598490

// @f4 0x1425984a0
namespace f4m_1425984a0 {
void* FUN_1425984a0(void* value)
{
    return value;
}
}   // namespace f4m_1425984a0

// @f4 0x1425984b0
namespace f4m_1425984b0 {
void* FUN_1425984b0(void* value)
{
    return value;
}
}   // namespace f4m_1425984b0

// @f4 0x1425984c0
namespace f4m_1425984c0 {
// Returns its argument unchanged.
void* FUN_1425984c0(void* object)
{
    return object;
}
}   // namespace f4m_1425984c0

// @f4 0x1425984d0
namespace f4m_1425984d0 {
void* FUN_1425984d0(void* value)
{
    return value;
}
}   // namespace f4m_1425984d0

// @f4 0x1425984e0
namespace f4m_1425984e0 {
void* FUN_1425984e0(void* value)
{
    return value;
}
}   // namespace f4m_1425984e0

// @f4 0x1425984f0
namespace f4m_1425984f0 {
// Returns its argument unchanged.
void* FUN_1425984f0(void* object)
{
    return object;
}
}   // namespace f4m_1425984f0

// @f4 0x142598500
namespace f4m_142598500 {
void* FUN_142598500(void* value)
{
    return value;
}
}   // namespace f4m_142598500

// @f4 0x142598510
namespace f4m_142598510 {
void* FUN_142598510(void* value)
{
    return value;
}
}   // namespace f4m_142598510

// @f4 0x142598520
namespace f4m_142598520 {
void* FUN_142598520(void* value)
{
    return value;
}
}   // namespace f4m_142598520

// @f4 0x142598530
namespace f4m_142598530 {
// Returns its argument unchanged.
void* FUN_142598530(void* object)
{
    return object;
}
}   // namespace f4m_142598530

// @f4 0x142598540
namespace f4m_142598540 {
void* FUN_142598540(void* value)
{
    return value;
}
}   // namespace f4m_142598540

// @f4 0x142598550
namespace f4m_142598550 {
void* FUN_142598550(void* value)
{
    return value;
}
}   // namespace f4m_142598550

// @f4 0x142598560
namespace f4m_142598560 {
void* FUN_142598560(void* value)
{
    return value;
}
}   // namespace f4m_142598560

// @f4 0x142598570
namespace f4m_142598570 {
// Returns its argument unchanged.
void* FUN_142598570(void* object)
{
    return object;
}
}   // namespace f4m_142598570

// @f4 0x142598580
namespace f4m_142598580 {
void* FUN_142598580(void* value)
{
    return value;
}
}   // namespace f4m_142598580

// @f4 0x142598590
namespace f4m_142598590 {
void* FUN_142598590(void* value)
{
    return value;
}
}   // namespace f4m_142598590

// @f4 0x1425985a0
namespace f4m_1425985a0 {
void* FUN_1425985a0(void* value)
{
    return value;
}
}   // namespace f4m_1425985a0

// @f4 0x1425985b0
namespace f4m_1425985b0 {
// Returns its argument unchanged.
void* FUN_1425985b0(void* object)
{
    return object;
}
}   // namespace f4m_1425985b0

// @f4 0x1425985c0
namespace f4m_1425985c0 {
void* FUN_1425985c0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425985c0

// @f4 0x1425985d0
namespace f4m_1425985d0 {
void* FUN_1425985d0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425985d0

// @f4 0x1425985e0
namespace f4m_1425985e0 {
// Returns its second argument unchanged.
void* FUN_1425985e0(void* object, void* value)
{
    return value;
}
}   // namespace f4m_1425985e0

// @f4 0x1425985f0
namespace f4m_1425985f0 {
void* FUN_1425985f0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425985f0

// @f4 0x142598600
namespace f4m_142598600 {
void* FUN_142598600(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_142598600

// @f4 0x142598610
namespace f4m_142598610 {
void* FUN_142598610(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_142598610

// @f4 0x142598620
namespace f4m_142598620 {
struct ByteBuffer
{
    const unsigned char* begin;
    const unsigned char* end;
    const unsigned char* limit;

    size_t FUN_142598620(size_t minimum) const;
};

size_t ByteBuffer::FUN_142598620(size_t minimum) const
{
    size_t capacity = static_cast<size_t>(limit - begin);
    const size_t extra = capacity / 2;
    capacity = size_t(-1) - extra < capacity ? 0 : capacity + extra;
    if (capacity < minimum)
        capacity = minimum;
    return capacity;
}
}   // namespace f4m_142598620

// @f4 0x142598660
namespace f4m_142598660 {
size_t FUN_142598660(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 96);
    const size_t maxSize = 0x2aaaaaaaaaaaaaaULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_142598660

// @f4 0x1425986c0
namespace f4m_1425986c0 {
struct Buffer
{
    uint32_t* begin;
    uint8_t unknown008[0x8];
    uint32_t* end;
};

uint64_t FUN_1425986c0(const Buffer* buffer, uint64_t value)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x3fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < value)
        capacity = value;
    return capacity;
}
}   // namespace f4m_1425986c0

// @f4 0x142598700
namespace f4m_142598700 {
struct Range
{
    uint64_t lower;
    uint64_t upper;
};

bool FUN_142598700(const Range* range, uint64_t value)
{
    if (value < range->upper && range->lower <= value)
        return true;
    return false;
}
}   // namespace f4m_142598700

// @f4 0x142598720
namespace f4m_142598720 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142598720(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142598720

// @f4 0x142598740
namespace f4m_142598740 {
// An eight-byte result returned through memory.
struct Result_142598740
{
    Result_142598740(void* value) : value(value) {}

    void* value;
};

struct Object_142598740
{
    Result_142598740 FUN_142598740(void* value);
};

// Wraps the value.
Result_142598740 Object_142598740::FUN_142598740(void* value)
{
    return Result_142598740(value);
}
}   // namespace f4m_142598740

// @f4 0x142598750
namespace f4m_142598750 {
// Opaque handle wrapping a single pointer.
struct Handle
{
    void* value;
};

struct HandleFactory
{
    Handle FUN_142598750(void* value);
};

// Wraps the given pointer in a handle.
Handle HandleFactory::FUN_142598750(void* value)
{
    Handle handle;
    handle.value = value;
    return handle;
}
}   // namespace f4m_142598750

// @f4 0x142598760
namespace f4m_142598760 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303bb38[];

Object* FUN_142598760(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303bb38;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_142598760

// @f4 0x1425987f0
namespace f4m_1425987f0 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_14303baf8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* cbuffer, unsigned* initFence);                         // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate       // src: PDB 1.10.155

// Layout of the callable object stored by a std::function wrapper.
struct BoundCallable
{
    const void* vftable;          // 0x00
    const void* memberFunction;   // 0x08
    const void* firstBoundArg;    // 0x10
    const void* secondBoundArg;   // 0x18
    unsigned char reserved[0x18]; // 0x20 - 0x37
    const void* thirdBoundArg;    // 0x38
};

// Moves the wrapped callable into a heap storage block, allocating one when needed.
void* FUN_1425987f0(BoundCallable* self, BoundCallable* where)
{
    if (where == nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        where = (BoundCallable*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, false);
        if (where == nullptr)
        {
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    where->vftable = DAT_14303baf8;
    where->memberFunction = self->memberFunction;
    where->firstBoundArg = self->firstBoundArg;
    where->secondBoundArg = self->secondBoundArg;
    where->thirdBoundArg = self->thirdBoundArg;
    return where;
}
}   // namespace f4m_1425987f0

// @f4 0x142598880
namespace f4m_142598880 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303ba78[];

Object* FUN_142598880(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303ba78;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_142598880

// @f4 0x142598910
namespace f4m_142598910 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* DAT_14303ba38[];

Object* FUN_142598910(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x38, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303ba38;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace f4m_142598910

// @f4 0x142598990
namespace f4m_142598990 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
	char pad38[0x8];
};
extern void* DAT_14303bab8[];

Object* FUN_142598990(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x40, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303bab8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u30 = apThis->u30;
	return pObject;
}
}   // namespace f4m_142598990

// @f4 0x142598a10
namespace f4m_142598a10 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* DAT_14303b9f8[];

Object* FUN_142598a10(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_14303b9f8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace f4m_142598a10

// @f4 0x142598ad0
namespace f4m_142598ad0 {
extern char* (*DAT_1465a34b8)(unsigned __int64 count);
extern void (*DAT_1465a34c0)(char* block);

namespace bnet { namespace _impl {
    template <class T> class StdAllocator {
    public:
        T* allocate(unsigned __int64 count) { return (T*)DAT_1465a34b8(count); }
        void deallocate(T* block, unsigned __int64) { DAT_1465a34c0((char*)block); }
    };
}}

namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
    struct _Nonscalar_ptr_iterator_tag {};
    template <class A> struct _Wrap_alloc : public A {};

    template <class InIt, class FwdIt, class Alloc, class Val>
    FwdIt _Uninit_move(InIt first, InIt last, FwdIt dest, _Wrap_alloc<Alloc>& al, Val*, _Nonscalar_ptr_iterator_tag);

    template <class T, class A> class vector;

    template <> class vector<char, bnet::_impl::StdAllocator<char> > : public _Container_base0 {
    public:
        void _Reallocate(unsigned __int64 _Count);
    private:
        char* _Myfirst;
        char* _Mylast;
        char* _Myend;
    };
}

// src: PC_PDB_2019 0x142598ad0
void std::vector<char, bnet::_impl::StdAllocator<char> >::_Reallocate(unsigned __int64 _Count)
{
    _Wrap_alloc<bnet::_impl::StdAllocator<char> > _Alval;
    char* _Ptr = _Alval.allocate(_Count);
    try {
        std::_Uninit_move<char*, char*, bnet::_impl::StdAllocator<char>, char>(_Myfirst, _Mylast, _Ptr, _Alval, (char*)0, std::_Nonscalar_ptr_iterator_tag());
    } catch (...) {
        _Alval.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0)
        _Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    _Orphan_all();
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_142598ad0

// @f4 0x142598b60
namespace f4m_142598b60 {
namespace std
{
// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator>
class FixedString
{
public:
    char storage[96];   // inline text buffer plus its length bookkeeping
};
}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator> FixedString64;

// std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedString64> >, an empty allocator wrapper  // src: PDB 1.10.155
struct VectorAllocator
{
};

// std::_Nonscalar_ptr_iterator_tag, an empty iterator-category tag  // src: PDB 1.10.155
struct NonscalarPtrIteratorTag
{
};

// The vector's three-past-the-store layout.  // src: PDB 1.10.155
class FixedStringVector : public std::_Container_base0
{
public:
    FixedString64* _Myfirst;
    FixedString64* _Mylast;
    FixedString64* _Myend;
};

typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
typedef void (__cdecl* DeallocateFn)(void* pBlock);

extern AllocateFn DAT_1465a34b8;      // allocator entry that hands out raw blocks
extern DeallocateFn DAT_1465a34c0;    // allocator entry that takes them back

extern "C"
{
// std::_Uninit_move<FixedString64 *, FixedString64 *, StdAllocator<FixedString64>, FixedString64>
FixedString64* FUN_14258a7e0(FixedString64* first, FixedString64* last, FixedString64* dest,
    void* allocator, FixedString64* valueType, NonscalarPtrIteratorTag tag);

// std::vector<FixedString64>::_Destroy
void FUN_142597e10(FixedStringVector* self, FixedString64* first, FixedString64* last);
}

// std::_Ptr_cat: pointers to elements that are not scalars report the non-scalar category.
inline NonscalarPtrIteratorTag PtrCategory(FixedString64* first, FixedString64* dest)
{
    NonscalarPtrIteratorTag category;
    return category;
}

// std::_Umove: moves an element range into raw storage using the vector's allocator.
inline FixedString64* Umove(FixedString64* first, FixedString64* last, FixedString64* dest,
    VectorAllocator& allocator)
{
    return FUN_14258a7e0(first, last, dest, &allocator, nullptr, PtrCategory(first, dest));
}

// Grows the vector to a store of count elements: the live range is moved into a fresh block,
// the old block is destroyed and freed, and the vector is repointed at the new one.
void FUN_142598b60(FixedStringVector* self, unsigned __int64 count)
{
    FixedString64* newBlock = (FixedString64*)DAT_1465a34b8(count * sizeof(FixedString64));
    VectorAllocator allocator;
    try
    {
        Umove(self->_Myfirst, self->_Mylast, newBlock, allocator);
    }
    catch (...)
    {
        DAT_1465a34c0(newBlock);
        throw;
    }

    __int64 liveCount = self->_Mylast - self->_Myfirst;
    if (self->_Myfirst != nullptr)
    {
        FUN_142597e10(self, self->_Myfirst, self->_Mylast);
        DAT_1465a34c0(self->_Myfirst);
    }
    self->_Orphan_all();
    self->_Myend = newBlock + count;
    self->_Mylast = newBlock + liveCount;
    self->_Myfirst = newBlock;
}
}   // namespace f4m_142598b60

// @f4 0x142598c40
namespace f4m_142598c40 {
namespace std {
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
}

extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct PlatformAllocator {};
struct NonscalarPointerIteratorTag {};

bnet::Platform* FUN_14258a840(bnet::Platform* first, bnet::Platform* last,
    bnet::Platform* destination, PlatformAllocator& allocator, bnet::Platform*,
    NonscalarPointerIteratorTag);

class PlatformVector : public std::_Container_base0
{
public:
    void FUN_142598c40(size_t count);

private:
    bnet::Platform* first;
    bnet::Platform* last;
    bnet::Platform* capacityEnd;
};

// src: PC_PDB_2019 0x142598c40
void PlatformVector::FUN_142598c40(size_t count)
{
    bnet::Platform* storage = static_cast<bnet::Platform*>(DAT_1465a34b8(count * sizeof(bnet::Platform)));
    try {
        PlatformAllocator allocator;
        FUN_14258a840(first, last, storage, allocator, 0, NonscalarPointerIteratorTag());
    } catch (...) {
        DAT_1465a34c0(storage);
        throw;
    }

    const size_t size = last - first;
    if (first)
        DAT_1465a34c0(first);
    _Orphan_all();
    capacityEnd = storage + count;
    last = storage + size;
    first = storage;
}
}   // namespace f4m_142598c40

// @f4 0x142598ce0
namespace f4m_142598ce0 {
// std::vector<char,bnet::_impl::StdAllocator<char>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct char_bnet_impl_StdAllocator_char_Vector {
    // char,bnet::_impl::StdAllocator<char>: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_142598ad0(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void char_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_142598ad0(_Grow_to(size() + count));
    }
}
}   // namespace f4m_142598ce0

// @f4 0x142598d60
namespace f4m_142598d60 {
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>: 96 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[96];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_142598660(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_142598b60(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_142598b60(FUN_142598660(size() + count));
    }
}
}   // namespace f4m_142598d60

// @f4 0x142598e00
namespace f4m_142598e00 {
extern "C" void FUN_142598c40(void* vec, uint64_t newCap);

struct _VectorBuffer_142598e00 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void ReserveCapacity_142598e00(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void _VectorBuffer_142598e00::ReserveCapacity_142598e00(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x3fffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3fffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        FUN_142598c40(this, cap);
    }
}
}   // namespace f4m_142598e00

// @f4 0x142598e90
namespace f4m_142598e90 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void FUN_142598e90(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142598e90

// @f4 0x142598f10
namespace f4m_142598f10 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void FUN_142598f10(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142598f10

// @f4 0x142598f90
namespace f4m_142598f90 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void FUN_142598f90(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142598f90
