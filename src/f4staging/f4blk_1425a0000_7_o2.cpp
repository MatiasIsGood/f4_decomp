// src/f4staging/f4blk_1425a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7090
namespace f4m_1425a7090 {
struct FUN_1425a7090;
void FUN_1425a71c0(FUN_1425a7090* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1425a7090
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1425a7090();
};

FUN_1425a7090::FUN_1425a7090() :
	bFlag(false)
{
	FUN_1425a71c0(this);
}
}   // namespace f4m_1425a7090

// @f4 0x1425a70d0
namespace f4m_1425a70d0 {
struct FUN_1425a70d0;
void FUN_1425a71c0(FUN_1425a70d0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1425a70d0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1425a70d0();
};

FUN_1425a70d0::FUN_1425a70d0() :
	bFlag(false)
{
	FUN_1425a71c0(this);
}
}   // namespace f4m_1425a70d0

// @f4 0x1425a7130
namespace f4m_1425a7130 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned short u10;
};

struct Member1_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x1];
	Member1_Result0 k1;
};

Result0* FUN_14259b740(unsigned __int64);
void FUN_1425a75e0(Object*, unsigned __int64, void*);

Object* FUN_1425a7130(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	Result0* r0 = FUN_14259b740(auiArg1);
	FUN_1425a75e0(apThis, auiArg1, &r0->k1);
	return apThis;
}
}   // namespace f4m_1425a7130

// @f4 0x1425a7180
namespace f4m_1425a7180 {
struct Object;

uint64_t FUN_14259b740(const char* source);
void FUN_1425a75e0(Object* object, const char* source, uint64_t count);

Object* FUN_1425a7180(Object* object, const char* source)
{
    uint64_t count = FUN_14259b740(source);
    FUN_1425a75e0(object, source, count + 1);
    return object;
}
}   // namespace f4m_1425a7180

// @f4 0x1425a71c0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425a71c0 {
#define _VARIADIC_MAX 10

// src: REASONED 0x1425a71c0
//
// FixedString::Append appends a bounded C string to a 40-byte fixed string: the copy is
// clamped to the space left before the terminating NUL, and a null source is reported
// through the fixed-string warning channel instead (the diagnostics string in the image
// names the message this function logs).

extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_1430383c0[];

void FUN_142577820(int aeSeverity, const char* apFormat, const char* apMessage);

class FixedString_1425a71c0
{
public:
	char pad_0000[8];
	size_t m_uiLength;       // 0x08
	char m_szBuffer[0x28];   // 0x10

	void Append(const char* apData, size_t aSize);
};

void FixedString_1425a71c0::Append(const char* apData, size_t aSize)
{
	if (apData)
	{
		if (aSize == 0)
			return;

		size_t uiAvailable = 0x27 - m_uiLength;
		size_t uiCount = std::min(uiAvailable, aSize);
		memcpy(m_szBuffer + m_uiLength, apData, uiCount);
		m_uiLength += uiCount;
		m_szBuffer[m_uiLength] = 0;
		return;
	}

	if (aSize != 0 && DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
		return FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
}
}   // namespace f4m_1425a71c0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425a75a0
namespace f4m_1425a75a0 {
uint64_t FUN_14259b740(void* source);
uint64_t FUN_1425a75e0(void* object, void* source, uint64_t count);

uint64_t FUN_1425a75a0(void* object, void* source)
{
    uint64_t count = FUN_14259b740(source);
    return FUN_1425a75e0(object, source, count + 1);
}
}   // namespace f4m_1425a75a0

// @f4 0x1425a7700
namespace f4m_1425a7700 {
extern const char DAT_142c4bb83[];

// Name of a log level (0 to 6); anything else gives the shared default string.
const char* FUN_1425a7700(int a_level)
{
	switch (a_level)
	{
	case 0: return "None";
	case 1: return "Trace";
	case 2: return "Debug";
	case 3: return "Info";
	case 4: return "Warning";
	case 5: return "Error";
	case 6: return "Critical";
	}
	return DAT_142c4bb83;
}
}   // namespace f4m_1425a7700

// @f4 0x1425a7780
namespace f4m_1425a7780 {
// A block whose second pointer slot sits at offset 0x10.
struct OwnedBlockB {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the address of the block's pointer slot at 0x10.
void** FUN_1425a7780(OwnedBlockB* self)
{
    return &self->unk10;
}
}   // namespace f4m_1425a7780

// @f4 0x1425a7790
namespace f4m_1425a7790 {
// src: reasoned name: accessor returning the address of the member at offset 0x10.

struct Accessor_1425a7790 {
    void* m_vftable;  // 0x00
    void* m_field08;  // 0x08
    void* m_state;  // 0x10
};

void** FUN_1425a7790(Accessor_1425a7790* self) {
    return &self->m_state;
}
}   // namespace f4m_1425a7790

// @f4 0x1425a77a0
namespace f4m_1425a77a0 {
// src: reasoned name: accessor returning the address of the member at offset 0x10.

struct Accessor_1425a77a0 {
    void* m_vftable;  // 0x00
    void* m_field08;  // 0x08
    void* m_state;  // 0x10
};

void** FUN_1425a77a0(Accessor_1425a77a0* self) {
    return &self->m_state;
}
}   // namespace f4m_1425a77a0

// @f4 0x1425a77b0
namespace f4m_1425a77b0 {
// FUN_1425a77b0: returns address of the sub-object at offset 0x10.
// src: reasoned name from the field-address-return shape.
struct Self1425a77b0 {
    void* f00;
    void* f08;
    char  value10;
};

void* FUN_1425a77b0(Self1425a77b0* self) {
    return &self->value10;
}
}   // namespace f4m_1425a77b0

// @f4 0x1425a77c0
namespace f4m_1425a77c0 {
int FUN_1425a77c0(void* self) { return 39; }
}   // namespace f4m_1425a77c0

// @f4 0x1425a77d0
namespace f4m_1425a77d0 {
// Returns a fixed constant.
int FUN_1425a77d0()
{
    return 0x63;
}
}   // namespace f4m_1425a77d0

// @f4 0x1425a77e0
namespace f4m_1425a77e0 {
int FUN_1425a77e0(void* self) { return 39; }
}   // namespace f4m_1425a77e0

// @f4 0x1425a77f0
namespace f4m_1425a77f0 {
int FUN_1425a77f0()
{
    return 99;
}
}   // namespace f4m_1425a77f0

// @f4 0x1425a7800
namespace f4m_1425a7800 {
// Returns zero.
int FUN_1425a7800() { return 0; }
}   // namespace f4m_1425a7800

// @f4 0x1425a7810
namespace f4m_1425a7810 {
// Returns zero.
int FUN_1425a7810() { return 0; }
}   // namespace f4m_1425a7810

// @f4 0x1425a7820
namespace f4m_1425a7820 {
// Returns zero.
int FUN_1425a7820() { return 0; }
}   // namespace f4m_1425a7820

// @f4 0x1425a7830
namespace f4m_1425a7830 {
// Returns zero.
int FUN_1425a7830() { return 0; }
}   // namespace f4m_1425a7830

// @f4 0x1425a7840
namespace f4m_1425a7840 {
// Does nothing (an empty override or callback).
void FUN_1425a7840()
{
}
}   // namespace f4m_1425a7840

// @f4 0x1425a7850
namespace f4m_1425a7850 {
// Does nothing (an empty override or callback).
void FUN_1425a7850()
{
}
}   // namespace f4m_1425a7850

// @f4 0x1425a7860
namespace f4m_1425a7860 {
// Does nothing (an empty override or callback).
void FUN_1425a7860()
{
}
}   // namespace f4m_1425a7860

// @f4 0x1425a7870
namespace f4m_1425a7870 {
// Does nothing (an empty override or callback).
void FUN_1425a7870()
{
}
}   // namespace f4m_1425a7870

// @f4 0x1425a7880
namespace f4m_1425a7880 {
struct C {
    long long unk00;
    long long unk08;
    char unk10;
};

void* FUN_1425a7880(C* self)
{
    return &self->unk10;
}
}   // namespace f4m_1425a7880

// @f4 0x1425a7890
namespace f4m_1425a7890 {
// A block whose third pointer slot sits at offset 0x10.
struct OwnedBlockD {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the address of the block's pointer slot at 0x10.
void** FUN_1425a7890(OwnedBlockD* self)
{
    return &self->unk10;
}
}   // namespace f4m_1425a7890

// @f4 0x1425a78a0
namespace f4m_1425a78a0 {
// A block whose third pointer slot sits at offset 0x10.
struct OwnedBlockE {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the address of the block's pointer slot at 0x10.
void** FUN_1425a78a0(OwnedBlockE* self)
{
    return &self->unk10;
}
}   // namespace f4m_1425a78a0

// @f4 0x1425a78b0
namespace f4m_1425a78b0 {
// Returns zero.
int FUN_1425a78b0() { return 0; }
}   // namespace f4m_1425a78b0

// @f4 0x1425a78c0
namespace f4m_1425a78c0 {
// Returns zero.
int FUN_1425a78c0() { return 0; }
}   // namespace f4m_1425a78c0

// @f4 0x1425a78d0
namespace f4m_1425a78d0 {
// Returns zero.
int FUN_1425a78d0() { return 0; }
}   // namespace f4m_1425a78d0

// @f4 0x1425a78e0
namespace f4m_1425a78e0 {
// Returns zero.
int FUN_1425a78e0() { return 0; }
}   // namespace f4m_1425a78e0

// @f4 0x1425a78f0
namespace f4m_1425a78f0 {
// Returns zero.
int FUN_1425a78f0() { return 0; }
}   // namespace f4m_1425a78f0

// @f4 0x1425a7900
namespace f4m_1425a7900 {
// Returns zero.
int FUN_1425a7900() { return 0; }
}   // namespace f4m_1425a7900

// @f4 0x1425a7910
namespace f4m_1425a7910 {
// Returns zero.
int FUN_1425a7910() { return 0; }
}   // namespace f4m_1425a7910

// @f4 0x1425a7920
namespace f4m_1425a7920 {
// Returns zero.
int FUN_1425a7920() { return 0; }
}   // namespace f4m_1425a7920

// @f4 0x1425a7930
namespace f4m_1425a7930 {
void FUN_1425a7b50(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1425a7930(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1425a7b50(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1425a7930

// @f4 0x1425a7960
namespace f4m_1425a7960 {
void FUN_1425a7bd0(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1425a7960(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1425a7bd0(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1425a7960

// @f4 0x1425a7a00
namespace f4m_1425a7a00 {
// A wide string with a fixed inline buffer of 39 characters plus the terminator.
struct FixedWideString_1425a7a00 {
    void* pHeap;
    size_t length;
    wchar_t buffer[40];
};

// Sets the length, clamped to the buffer: growing clears the new characters, shrinking terminates early.
void FUN_1425a7a00(FixedWideString_1425a7a00* self, size_t newLength)
{
    const size_t clamped = std::min(newLength, size_t(39));
    if (clamped > 39) {
        memcpy(0, self->buffer, self->length + 1);
    } else if (clamped > self->length) {
        memset(&self->buffer[self->length], 0, clamped - self->length + 1);
    } else {
        self->buffer[clamped] = 0;
    }
    self->length = clamped;
}
}   // namespace f4m_1425a7a00

// @f4 0x1425a7b50
namespace f4m_1425a7b50 {
int FUN_14259bb30(void* object, int count, void* source, void* extra);

struct Result
{
    uint8_t unknown000[8];
    uint64_t value;
    uint8_t unknown010;
};

int FUN_1425a7b50(Result* result, void* source, void* extra)
{
    int status = FUN_14259bb30(0, 0, source, extra);
    if (status < 0)
    {
        return status;
    }

    int index = FUN_14259bb30(&result->unknown010, 0x64, source, extra);
    if (index < 0 || (uint64_t)index > 0x63)
    {
        result->value = 0x63;
        return -1;
    }

    result->value = index;
    return index;
}
}   // namespace f4m_1425a7b50

// @f4 0x1425a7bd0
namespace f4m_1425a7bd0 {
int FUN_14259bb60(void* object, int count, void* source, void* extra);

struct Result
{
    uint8_t unknown000[8];
    uint64_t value;
    uint8_t unknown010;
};

int FUN_1425a7bd0(Result* result, void* source, void* extra)
{
    int status = FUN_14259bb60(0, 0, source, extra);
    if (status < 0)
    {
        return status;
    }

    int index = FUN_14259bb60(&result->unknown010, 0x64, source, extra);
    if (index < 0 || (uint64_t)index > 0x63)
    {
        result->value = 0x63;
        return -1;
    }

    result->value = index;
    return index;
}
}   // namespace f4m_1425a7bd0

// @f4 0x1425a7e40
namespace f4m_1425a7e40 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_1425a7e40(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_1425a7e40

// @f4 0x1425a7e60
namespace f4m_1425a7e60 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1425a7e60(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1425a7e60

// @f4 0x1425a7e70
namespace f4m_1425a7e70 {
// The no-op callback stored in the object's first slot.
extern int FUN_1425a7ed0();

// Small object whose first slot is a callback pointer and whose second slot is a zeroed qword.
struct CallbackHolder {
    int (*callback)();
    int64_t unk08;
};

// FUN_1425a7e70: initialise a CallbackHolder in place and return it.
CallbackHolder* FUN_1425a7e70(CallbackHolder* self) {
    self->callback = &FUN_1425a7ed0;
    self->unk08 = 0;
    return self;
}
}   // namespace f4m_1425a7e70

// @f4 0x1425a7e90
namespace f4m_1425a7e90 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_1425a7e90(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_1425a7e90

// @f4 0x1425a7eb0
namespace f4m_1425a7eb0 {
struct Value
{
    uint64_t component1;
    uint64_t component2;
};

bool FUN_1425a7eb0(const Value& left, const Value& right)
{
    return (left.component1 == right.component1)
        && (left.component2 == right.component2);
}
}   // namespace f4m_1425a7eb0

// @f4 0x1425a7ed0
namespace f4m_1425a7ed0 {
// Returns zero.
int FUN_1425a7ed0() { return 0; }
}   // namespace f4m_1425a7ed0

// @f4 0x1425a7ee0
namespace f4m_1425a7ee0 {
void FUN_1425a7ed0(void* context);

// A callback with its context.
struct Callback
{
    void (*function)(void* context);
    void* context;
};

// Sets the callback to the default handler with no context.
void FUN_1425a7ee0(Callback* callback)
{
    callback->context = 0;
    callback->function = FUN_1425a7ed0;
}
}   // namespace f4m_1425a7ee0

// @f4 0x1425a7f00
namespace f4m_1425a7f00 {
struct Entry {
    uint64_t first;
    uint64_t second;
};

struct Container {
    uint64_t count;
    Entry items[1];
};

void FUN_1425a89c0(Entry* begin, Entry* end, int64_t count, int32_t flag);

void FUN_1425a7f00(Container* self)
{
    uint64_t count = self->count;
    Entry* end = (Entry*)((uint8_t*)self + 8) + count;
    self = (Container*)((uint8_t*)self + 8);
    FUN_1425a89c0((Entry*)self, end, end - (Entry*)self, 0);
}
}   // namespace f4m_1425a7f00

// @f4 0x1425a7f30
namespace f4m_1425a7f30 {
int FUN_14259b780(const void* first, const void* second);

// Answers whether the first held value orders before the second (FUN_14259b780 is negative).
bool FUN_1425a7f30(void* const* first, void* const* second)
{
    return FUN_14259b780(*first, *second) < 0;
}
}   // namespace f4m_1425a7f30

// @f4 0x1425a7f90
namespace f4m_1425a7f90 {
struct FUN_1425a7f90_Key;
int32_t FUN_14259b780(FUN_1425a7f90_Key* a, FUN_1425a7f90_Key* b);

// Reasoned: compares a key with the key field (at the stored offset) of an item.
struct FUN_1425a7f90_Compare
{
    bool FUN_1425a7f90(FUN_1425a7f90_Key* const* key, const uint8_t* item) const;

    int32_t offset; // 0x00
};

bool FUN_1425a7f90_Compare::FUN_1425a7f90(FUN_1425a7f90_Key* const* key, const uint8_t* item) const
{
    return FUN_14259b780(*key, *(FUN_1425a7f90_Key* const*)(item + offset)) < 0;
}
}   // namespace f4m_1425a7f90

// @f4 0x1425a7fb0
namespace f4m_1425a7fb0 {
struct FUN_1425a7fb0_Key;
int32_t FUN_14259b780(FUN_1425a7fb0_Key* a, FUN_1425a7fb0_Key* b);

// Reasoned: compares the key field (at the stored offset) of an item with a key.
struct FUN_1425a7fb0_Compare
{
    bool FUN_1425a7fb0(const uint8_t* item, FUN_1425a7fb0_Key* const* key) const;

    int32_t offset; // 0x00
};

bool FUN_1425a7fb0_Compare::FUN_1425a7fb0(const uint8_t* item, FUN_1425a7fb0_Key* const* key) const
{
    return FUN_14259b780(*(FUN_1425a7fb0_Key* const*)(item + offset), *key) < 0;
}
}   // namespace f4m_1425a7fb0

// @f4 0x1425a7fd0
namespace f4m_1425a7fd0 {
int FUN_14259b780(__int64, __int64);
__int64 FUN_1425a83d0(__int64, __int64, __int64, int, __int64);

__int64 FUN_1425a7fd0(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1019;
    
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1040;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a2))));
    v1007 = (__int64)((__int64)(a1));
    v1008 = (__int64)((__int64)(a0) + (__int64)8);
    v1009 = (__int64)(v1005 << (unsigned char)4);
    v1010 = (__int64)((__int64)(a2));
    v1011 = (__int64)((__int64)(a0));
    {
        __int64& v1012_in1 = v1012;
        __int64 v1008_in1 = v1008;
        __int64 v1009_in1 = v1009;
        __int64& v1013_in1 = v1013;
        __int64 a0_in1 = a0;
        __int64& v1014_in1 = v1014;
        __int64& v1019_in1 = v1019;
        unsigned int v1006_in1 = v1006;
        v1012_in1 = (__int64)(v1008_in1 + v1009_in1);
        v1013_in1 = (__int64)((__int64)(a0_in1) + (__int64)8);
        v1014_in1 = (__int64)((v1007));
        v1019_in1 = (__int64)FUN_1425a83d0((__int64)(v1013_in1), (__int64)(v1012_in1), (__int64)(v1014_in1), (int)((int)(v1006_in1)), (__int64)((__int64)0));
    }
    __int64 v1028 = (__int64)(*(__int64*)((char*)(v1011)));
    v1029 = (__int64)(v1011 + (__int64)8);
    v1030 = (__int64)(v1028 << (unsigned char)4);
    v1031 = (__int64)(v1019);
    v1032 = (__int64)(v1029 + v1030);
    if (v1019 != v1032) {
        v1033 = (__int64)(*(int*)((char*)(v1010)));
        v1034 = (__int64)(*(__int64*)((char*)(v1007)));
        v1035 = (__int64)(*(__int64*)((char*)(v1033) + v1019));
        v1040 = (int)FUN_14259b780((__int64)(v1034), (__int64)(v1035));
        if ((int)(v1040) < (int)0) {
            v1049 = (__int64)(*(__int64*)((char*)(v1011)));
            v1050 = (__int64)(v1049 << (unsigned char)4);
            v1051 = (__int64)(v1050 + (__int64)8);
            v1052 = (__int64)(v1051 + v1011);
            return (__int64)(v1052);
        }
    }
    v1052 = (__int64)(v1031);
    return (__int64)(v1052);
}
}   // namespace f4m_1425a7fd0
