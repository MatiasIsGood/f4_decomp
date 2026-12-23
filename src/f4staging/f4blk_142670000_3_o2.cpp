// src/f4staging/f4blk_142670000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>
#include <cstring>

// @f4 0x142673110
namespace f4m_142673110 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void FUN_142673110(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142673110

// @f4 0x142673140
namespace f4m_142673140 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void FUN_142673140(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142673140

// @f4 0x142673170
namespace f4m_142673170 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void FUN_142673170(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142673170

// @f4 0x1426731a0
namespace f4m_1426731a0 {
void FUN_14257a230(void*, void*, void*);

void* FUN_1426731a0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_14257a230(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1426731a0

// @f4 0x1426731d0
namespace f4m_1426731d0 {
// A text buffer with 50 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426731d0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[50];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142673c00(const char* a_text, unsigned long long a_length);
	TextBuffer_1426731d0* FUN_1426731d0(const TextBuffer_1426731d0& a_other);
};

TextBuffer_1426731d0* TextBuffer_1426731d0::FUN_1426731d0(const TextBuffer_1426731d0& a_other)
{
	Clear();
	FUN_142673c00(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426731d0

// @f4 0x142673220
namespace f4m_142673220 {
struct BnetBuffer_142673220;
void FUN_142612520(BnetBuffer_142673220* self, const char* data, size_t size);
struct BnetBuffer_142673220 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_142673220& Assign(const BnetBuffer_142673220& o);
};
BnetBuffer_142673220& BnetBuffer_142673220::Assign(const BnetBuffer_142673220& o) { Clear(); size_t n = o.size; FUN_142612520(this, o.Data(), n); return *this; }
}   // namespace f4m_142673220

// @f4 0x142673270
namespace f4m_142673270 {
// A text buffer with 200 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142673270
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[200];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1426715f0(const char* a_text, unsigned long long a_length);
	TextBuffer_142673270* FUN_142673270(const TextBuffer_142673270& a_other);
};

TextBuffer_142673270* TextBuffer_142673270::FUN_142673270(const TextBuffer_142673270& a_other)
{
	Clear();
	FUN_1426715f0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142673270

// @f4 0x1426732c0
namespace f4m_1426732c0 {
void FUN_14257a230(void*, void*, void*);

void* FUN_1426732c0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_14257a230(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1426732c0

// @f4 0x1426732f0
namespace f4m_1426732f0 {
// A text buffer with 50 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426732f0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[50];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142673c00(const char* a_text, unsigned long long a_length);
	TextBuffer_1426732f0* FUN_1426732f0(const TextBuffer_1426732f0& a_other);
};

TextBuffer_1426732f0* TextBuffer_1426732f0::FUN_1426732f0(const TextBuffer_1426732f0& a_other)
{
	Clear();
	FUN_142673c00(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426732f0

// @f4 0x142673340
namespace f4m_142673340 {
// A text buffer with 80 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142673340
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[80];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142612520(const char* a_text, unsigned long long a_length);
	TextBuffer_142673340* FUN_142673340(const TextBuffer_142673340& a_other);
};

TextBuffer_142673340* TextBuffer_142673340::FUN_142673340(const TextBuffer_142673340& a_other)
{
	Clear();
	FUN_142612520(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142673340

// @f4 0x142673390
namespace f4m_142673390 {
// A text buffer with 200 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142673390
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[200];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1426715f0(const char* a_text, unsigned long long a_length);
	TextBuffer_142673390* FUN_142673390(const TextBuffer_142673390& a_other);
};

TextBuffer_142673390* TextBuffer_142673390::FUN_142673390(const TextBuffer_142673390& a_other)
{
	Clear();
	FUN_1426715f0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142673390

// @f4 0x1426733e0
namespace f4m_1426733e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
    void* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x37];
    unsigned char m68; // +0x68
    uint8_t pad69[0x4cf];
    void* m538; // +0x538
    uint8_t pad540[0x8];
    void* m548; // +0x548
    void* m550; // +0x550
    unsigned char m558; // +0x558
    uint8_t pad559[0x27];
    int m580; // +0x580
    uint8_t pad584[0x4];
    void* m588; // +0x588
    uint8_t pad590[0x8];
    void* m598; // +0x598
    void* m5a0; // +0x5a0
    unsigned char m5a8; // +0x5a8
    uint8_t pad5a9[0x27];
    void* m5d0; // +0x5d0
    uint8_t pad5d8[0x8];
    void* m5e0; // +0x5e0
    void* m5e8; // +0x5e8
    unsigned char m5f0; // +0x5f0
    uint8_t pad5f1[0x2f];
    void* m620; // +0x620
    unsigned char m628; // +0x628
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x57];
    unsigned char m68; // +0x68
    uint8_t pad69[0x4cf];
    unsigned char m538; // +0x538
    uint8_t pad539[0x47];
    int m580; // +0x580
    uint8_t pad584[0x4];
    unsigned char m588; // +0x588
    uint8_t pad589[0x47];
    unsigned char m5d0; // +0x5d0
    uint8_t pad5d1[0x47];
    unsigned char m618; // +0x618
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object5
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object6
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object7
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void FUN_14257a230(Object7*, void*, void*);
void FUN_1425ab850(Object4*, void*, void*);
void FUN_14263ebe0(void*, void*, void*);
void FUN_142673680(void*, void*);
void FUN_142673c00(Object3*, void*, void*);

Object2* FUN_1426733e0(Object2* apArg1, Object* apArg2)
{
    (&apArg1->m0)[0] = (&apArg2->m0)[0];
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m18 = 0;
    sub->m20 = 0;
    sub->m8 = (&sub->m0)[0];
    void* value3 = apArg2->m10;
    if ((void*)apArg2->m20 == (void*)apArg2->m10)
    {
        value3 = &apArg2->m30;
    }
    FUN_142673c00(sub, value3, apArg2->m28);
    FUN_142673680(&apArg1->m68, &apArg2->m68);
    Object4* sub2 = (Object4*)&apArg1->m538;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    void* value5 = apArg2->m538;
    if ((void*)apArg2->m548 == (void*)apArg2->m538)
    {
        value5 = &apArg2->m558;
    }
    FUN_1425ab850(sub2, value5, apArg2->m550);
    apArg1->m580 = apArg2->m580;
    Object5* sub3 = (Object5*)&apArg1->m588;
    sub3->m18 = 0;
    sub3->m20 = 0;
    sub3->m8 = (&sub3->m0)[0];
    void* value8 = apArg2->m588;
    if ((void*)apArg2->m598 == (void*)apArg2->m588)
    {
        value8 = &apArg2->m5a8;
    }
    FUN_14263ebe0(sub3, value8, apArg2->m5a0);
    Object6* sub4 = (Object6*)&apArg1->m5d0;
    sub4->m18 = 0;
    sub4->m20 = 0;
    sub4->m8 = (&sub4->m0)[0];
    void* value10 = apArg2->m5d0;
    if ((void*)apArg2->m5e0 == (void*)apArg2->m5d0)
    {
        value10 = &apArg2->m5f0;
    }
    FUN_14263ebe0(sub4, value10, apArg2->m5e8);
    Object7* sub5 = (Object7*)&apArg1->m618;
    sub5->m8 = 0;
    sub5->m10 = 0;
    FUN_14257a230(sub5, &apArg2->m628, apArg2->m620);
    return apArg1;
}
}   // namespace f4m_1426733e0

// @f4 0x142673530
namespace f4m_142673530 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* FUN_142673530(const EntitlementData& other);
};

EntitlementData* EntitlementData::FUN_142673530(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_142673530

// @f4 0x142673580
namespace f4m_142673580 {
extern "C" void FUN_1426733e0(void* self, void* other);
extern "C" void FUN_14263ebe0(void* self, void* a, void* b);
extern "C" void FUN_1425ab850(void* self, void* a, void* b);

struct Cls_142673580 {
    uint8_t unk00[0x728];
    uint8_t unk728;
    uint8_t unk729[7];
    uint8_t unk730[0x48];
    uint8_t unk778[0x48];
};

struct Src_142673580 {
    uint8_t unk00[0x728];
    uint8_t unk728;
    uint8_t unk729[7];
    uint8_t unk730[0x10];
    void* unk740;
    void* unk748;
    uint8_t unk750[0x28];
    uint8_t unk778[0x10];
    void* unk788;
    void* unk790;
    uint8_t unk798[0x28];
};

extern "C" Cls_142673580* FUN_142673580(Cls_142673580* self, Src_142673580* other)
{
    FUN_1426733e0(self, other);
    self->unk728 = other->unk728;

    uint8_t* dst1 = self->unk730;
    *reinterpret_cast<void**>(dst1 + 0x18) = nullptr;
    dst1[0x20] = 0;
    *reinterpret_cast<void**>(dst1 + 8) = *reinterpret_cast<void**>(dst1);

    void* rdx1 = *reinterpret_cast<void**>(other->unk730);
    if (other->unk740 == rdx1) {
        rdx1 = other->unk750;
    }
    FUN_14263ebe0(dst1, rdx1, other->unk748);

    uint8_t* dst2 = self->unk778;
    *reinterpret_cast<void**>(dst2 + 0x18) = nullptr;
    dst2[0x20] = 0;
    *reinterpret_cast<void**>(dst2 + 8) = *reinterpret_cast<void**>(dst2);

    void* rdx2 = *reinterpret_cast<void**>(other->unk778);
    void* r8b = other->unk790;
    if (other->unk788 != rdx2) {
        FUN_1425ab850(dst2, rdx2, r8b);
    } else {
        FUN_1425ab850(dst2, other->unk798, r8b);
    }

    return self;
}
}   // namespace f4m_142673580

// @f4 0x142673630
namespace f4m_142673630 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* FUN_142673630(const EntitlementData& other);
};

EntitlementData* EntitlementData::FUN_142673630(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_142673630

// @f4 0x142673680
namespace f4m_142673680 {
template <size_t N> struct BNetText {
  std::vector<char> buffer;
  size_t length;
  char local[N];
  const char *text() const { return buffer.capacity() ? buffer.data() : local; }
  void append(const char *, size_t);
  BNetText &operator=(const BNetText &rhs) {
    length = 0;
    local[0] = 0;
    buffer.clear();
    append(rhs.text(), rhs.length);
    return *this;
  }
};
void FUN_142673c00(BNetText<50> *, const char *, size_t);
void FUN_1426715f0(BNetText<200> *, const char *, size_t);
void FUN_142612520(BNetText<80> *, const char *, size_t);
template <> inline void BNetText<50>::append(const char *s, size_t n) {
  FUN_142673c00(this, s, n);
}
template <> inline void BNetText<200>::append(const char *s, size_t n) {
  FUN_1426715f0(this, s, n);
}
template <> inline void BNetText<80>::append(const char *s, size_t n) {
  FUN_142612520(this, s, n);
}
struct EntitlementIdentifier {
  unsigned status, id;
  BNetText<50> name;
};
struct BNetFixedString {
  void *type;
  size_t used;
  char text[256];
  void FUN_14257a230(const char *, size_t);
  BNetFixedString &operator=(const BNetFixedString &rhs) {
    used = 0;
    text[0] = 0;
    FUN_14257a230(rhs.text, rhs.used);
    return *this;
  }
};
struct RecordList {
  void *first, *last, *limit;
  size_t count;
  char storage[32];
};
void FUN_142671080(RecordList *, const RecordList *);
void FUN_142671100(RecordList *, const RecordList *);
struct Entitlement {
  EntitlementIdentifier entitlementID;
  BNetText<200> description;
  EntitlementIdentifier categoryID, publisherID, productID, franchiseID;
  BNetText<80> businessID;
  BNetFixedString inGameID;
  unsigned status;
  bool stackable, consumable, expired;
  RecordList platformIDs, platforms;
};
Entitlement *FUN_142673680(Entitlement *dest, const Entitlement *src) {
  dest->entitlementID = src->entitlementID;
  dest->description = src->description;
  dest->categoryID = src->categoryID;
  dest->publisherID = src->publisherID;
  dest->productID = src->productID;
  dest->franchiseID = src->franchiseID;
  dest->businessID = src->businessID;
  dest->inGameID = src->inGameID;
  dest->status = src->status;
  dest->stackable = src->stackable;
  dest->consumable = src->consumable;
  dest->expired = src->expired;
  FUN_142671080(&dest->platformIDs, &src->platformIDs);
  FUN_142671100(&dest->platforms, &src->platforms);
  return dest;
}
}   // namespace f4m_142673680

// @f4 0x142673910
namespace f4m_142673910 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* FUN_142673910(const EntitlementData& other);
};

EntitlementData* EntitlementData::FUN_142673910(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_142673910

// @f4 0x142673960
namespace f4m_142673960 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* FUN_142673960(const EntitlementData& other);
};

EntitlementData* EntitlementData::FUN_142673960(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_142673960

// @f4 0x1426739b0
namespace f4m_1426739b0 {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString_142673c00
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString_142673c00& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString_142673c00 name;  // 08

    EntitlementData* FUN_1426739b0(const EntitlementData& other);
};

EntitlementData* EntitlementData::FUN_1426739b0(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace f4m_1426739b0

// @f4 0x142673a20
namespace f4m_142673a20 {
extern "C" {
    extern void* DAT_14305ffd8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142673a20 {
    ~Member_142673a20() {
        FUN_14260c2a0(this);
    }
};

struct Base_142673a20 {
    void* vftable;
    ~Base_142673a20() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142673a20 : public Base_142673a20 {
    char unk08[0x215d0];
    Member_142673a20 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142673a20() {
        vftable = &DAT_14305ffd8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142673a20(HttpRequest_142673a20* p, unsigned int flags) {
    p->~HttpRequest_142673a20();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142673a20

// @f4 0x142673aa0
namespace f4m_142673aa0 {
extern "C" {
    extern void* DAT_14305ffd8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142673aa0 {
    ~Member_142673aa0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142673aa0 {
    void* vftable;
    ~Base_142673aa0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142673aa0 : public Base_142673aa0 {
    char unk08[0x215d0];
    Member_142673aa0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142673aa0() {
        vftable = &DAT_14305ffd8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142673aa0(HttpRequest_142673aa0* p, unsigned int flags) {
    p->~HttpRequest_142673aa0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142673aa0

// @f4 0x142673c00
namespace f4m_142673c00 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_142673c00 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x32];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x31);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_142673c00* self, size_t needed);

void DynFixedString_142673c00::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            FUN_14259b0e0(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_142673c00
