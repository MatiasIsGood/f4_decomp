// src/f4staging/f4blk_1425f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include <atomic>

// @f4 0x1425ff040
namespace f4m_1425ff040 {
struct Block_1425ff040 {
    void* data;
    void* end;
    void* capacity;
};

struct Holder_1425ff040 {
    Block_1425ff040 blockA;           // 0x00
    uint8_t unk18[0x7e8];
    uint8_t unk800[0x134];
    uint8_t flag;                     // 0x934
    Block_1425ff040 blockB;           // 0x938
    uint8_t unk950[0x30];
    Block_1425ff040 blockC;           // 0x980
    uint8_t unk998[0x30];
    Block_1425ff040 blockD;           // 0x9c8
};

extern void (*DAT_1465a34c0)(void*);
void FUN_1425df560(void* part);

static inline void Release_1425ff040(Block_1425ff040* block)
{
    if (block->data != 0) {
        DAT_1465a34c0(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}

void FUN_1425ff040(Holder_1425ff040* holder)
{
    Release_1425ff040(&holder->blockD);
    Release_1425ff040(&holder->blockC);
    Release_1425ff040(&holder->blockB);
    if (holder->flag != 0)
        holder->flag = 0;
    FUN_1425df560(holder->unk800);
    Release_1425ff040(&holder->blockA);
}
}   // namespace f4m_1425ff040

// @f4 0x1425ff110
namespace f4m_1425ff110 {
struct BnetBuffer_1425ff110;
void FUN_1425bf7b0(BnetBuffer_1425ff110* self, const char* data, size_t size);
struct BnetBuffer_1425ff110 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_1425ff110& Assign(const BnetBuffer_1425ff110& o);
};
BnetBuffer_1425ff110& BnetBuffer_1425ff110::Assign(const BnetBuffer_1425ff110& o) { Clear(); size_t n = o.size; FUN_1425bf7b0(this, o.Data(), n); return *this; }
}   // namespace f4m_1425ff110

// @f4 0x1425ff160
namespace f4m_1425ff160 {
void FUN_1425fc510(void*, void*, void*);

void* FUN_1425ff160(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_1425fc510(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425ff160

// @f4 0x1425ff190
namespace f4m_1425ff190 {
// A text buffer with 40 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff190
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[40];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1425ab850(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff190* FUN_1425ff190(const TextBuffer_1425ff190& a_other);
};

TextBuffer_1425ff190* TextBuffer_1425ff190::FUN_1425ff190(const TextBuffer_1425ff190& a_other)
{
	Clear();
	FUN_1425ab850(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff190

// @f4 0x1425ff1e0
namespace f4m_1425ff1e0 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff1e0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142594c00(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff1e0* FUN_1425ff1e0(const TextBuffer_1425ff1e0& a_other);
};

TextBuffer_1425ff1e0* TextBuffer_1425ff1e0::FUN_1425ff1e0(const TextBuffer_1425ff1e0& a_other)
{
	Clear();
	FUN_142594c00(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff1e0

// @f4 0x1425ff230
namespace f4m_1425ff230 {
struct StringBuffer
{
    char* first;
    char* current;
    char* limit;
    uint64_t length;
    char buf[0x7d0];

    void Clear() { length = 0; buf[0] = 0; current = first; }
    bool IsHeap() const { return (limit - first) != 0; }
    const char* Data() const { return IsHeap() ? first : buf; }
    StringBuffer* FUN_1425ff230(const StringBuffer& other);
    void FUN_1425ffab0(const char* data, uint64_t length);
};



StringBuffer* StringBuffer::FUN_1425ff230(const StringBuffer& other)
{
    Clear();
    uint64_t len = other.length;
    FUN_1425ffab0(other.Data(), len);
    return this;
}
}   // namespace f4m_1425ff230

// @f4 0x1425ff280
namespace f4m_1425ff280 {
// A text buffer with 32 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff280
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[32];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1425bf7b0(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff280* FUN_1425ff280(const TextBuffer_1425ff280& a_other);
};

TextBuffer_1425ff280* TextBuffer_1425ff280::FUN_1425ff280(const TextBuffer_1425ff280& a_other)
{
	Clear();
	FUN_1425bf7b0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff280

// @f4 0x1425ff2d0
namespace f4m_1425ff2d0 {
void FUN_1425fc510(void*, void*, void*);

void* FUN_1425ff2d0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_1425fc510(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425ff2d0

// @f4 0x1425ff300
namespace f4m_1425ff300 {
// A text buffer with 40 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff300
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[40];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1425ab850(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff300* FUN_1425ff300(const TextBuffer_1425ff300& a_other);
};

TextBuffer_1425ff300* TextBuffer_1425ff300::FUN_1425ff300(const TextBuffer_1425ff300& a_other)
{
	Clear();
	FUN_1425ab850(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff300

// @f4 0x1425ff350
namespace f4m_1425ff350 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff350
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142594c00(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff350* FUN_1425ff350(const TextBuffer_1425ff350& a_other);
};

TextBuffer_1425ff350* TextBuffer_1425ff350::FUN_1425ff350(const TextBuffer_1425ff350& a_other)
{
	Clear();
	FUN_142594c00(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff350

// @f4 0x1425ff3a0
namespace f4m_1425ff3a0 {
// A text buffer with 2000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1425ffab0(const char* a_text, unsigned long long a_length);
	TextBuffer* FUN_1425ff3a0(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::FUN_1425ff3a0(const TextBuffer& a_other)
{
	Clear();
	FUN_1425ffab0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff3a0

// @f4 0x1425ff450
namespace f4m_1425ff450 {
extern "C" void FUN_1425fc510(void* self, void* src, void* r8);

struct Cls_1425ff450 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x210];
    uint8_t unk218[0x10];
};

extern "C" Cls_1425ff450* FUN_1425ff450(Cls_1425ff450* self, uint8_t* src)
{
    self->unk00 = *reinterpret_cast<uint32_t*>(src);
    self->unk04 = *reinterpret_cast<uint32_t*>(src + 4);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self) + 8;
    *reinterpret_cast<void**>(dst + 8) = nullptr;
    dst[0x10] = 0;
    void* r8 = *reinterpret_cast<void**>(src + 0x10);
    FUN_1425fc510(dst, src + 0x18, r8);
    uint8_t* dst2 = reinterpret_cast<uint8_t*>(self) + 0x218;
    *reinterpret_cast<void**>(dst2 + 8) = nullptr;
    dst2[0x10] = 0;
    void* r8b = *reinterpret_cast<void**>(src + 0x220);
    FUN_1425fc510(dst2, src + 0x228, r8b);
    return self;
}
}   // namespace f4m_1425ff450

// @f4 0x1425ff4c0
namespace f4m_1425ff4c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x7cf];
    void* m7f0;
    void* m7f8;
    unsigned char m800;
    uint8_t pad801[0x12f];
    int m930;
    unsigned char m934;
    uint8_t pad935[0x3];
    unsigned char m938;
    uint8_t pad939[0x47];
    unsigned char m980;
    uint8_t pad981[0x47];
    unsigned char m9c8;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x7cf];
    void* m7f0;
    void* m7f8;
    unsigned char m800;
    uint8_t pad801[0x12f];
    int m930;
    unsigned char m934;
    uint8_t pad935[0x3];
    void* m938;
    uint8_t pad940[0x8];
    void* m948;
    void* m950;
    unsigned char m958;
    uint8_t pad959[0x27];
    void* m980;
    uint8_t pad988[0x8];
    void* m990;
    void* m998;
    unsigned char m9a0;
    uint8_t pad9a1[0x27];
    void* m9c8;
    uint8_t pad9d0[0x8];
    void* m9d8;
    void* volatile m9e0;
    unsigned char m9e8;
};

struct Object3
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object4
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object5
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

extern "C" void* FUN_142594c00(Object5*, void*, void*);
extern "C" void* FUN_1425ab850(void*, void*, void*);
extern "C" void* FUN_1425ff630(void*, void*);
extern "C" void* FUN_1425ffab0(Object*, void*, void*);

void* FUN_1425ff4c0(Object* apArg1, Object2* apArg2)
{
    void* value;
    void* result;
    void* result2;
    int value4;
    Object3* sub;
    void* value6;
    void* result3;
    Object4* sub2;
    void* value9;
    void* result4;
    Object5* sub3;
    void* value12;
    void* value13;
    void* result5;

    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m8 = (&apArg1->m0)[0];
    value = (&apArg2->m0)[0];
    if ((void*)apArg2->m10 == (void*)apArg2->m0)
    {
        value = &apArg2->m20;
    }
    result = FUN_1425ffab0(apArg1, value, apArg2->m18);
    apArg1->m7f0 = apArg2->m7f0;
    apArg1->m7f8 = apArg2->m7f8;
    result2 = FUN_1425ff630(&apArg1->m800, &apArg2->m800);
    if (apArg1->m934 != 0)
    {
        if (apArg2->m934 != 0)
        {
            apArg1->m930 = apArg2->m930;
            goto L_b0;
        }
        apArg1->m934 = 0;
    }
    else
    {
        if (apArg2->m934 != 0)
        {
            (&apArg1->m930)[0] = apArg2->m930;
            value4 = apArg2->m930;
            apArg1->m934 = 1;
        }
    }
L_b0:
    sub = (Object3*)&apArg1->m938;
    sub->m18 = 0;
    sub->m20 = 0;
    sub->m8 = (&sub->m0)[0];
    value6 = apArg2->m938;
    if ((void*)apArg2->m948 == (void*)apArg2->m938)
    {
        value6 = &apArg2->m958;
    }
    result3 = FUN_1425ab850(sub, value6, apArg2->m950);
    sub2 = (Object4*)&apArg1->m980;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    value9 = apArg2->m980;
    if ((void*)apArg2->m990 == (void*)apArg2->m980)
    {
        value9 = &apArg2->m9a0;
    }
    result4 = FUN_1425ab850(sub2, value9, apArg2->m998);
    sub3 = (Object5*)&apArg1->m9c8;
    sub3->m18 = 0;
    sub3->m20 = 0;
    (&sub3->m8)[0] = (&sub3->m0)[0];
    value12 = apArg2->m9c8;
    value13 = apArg2->m9e0;
    if ((void*)apArg2->m9d8 == (void*)value12)
    {
        value12 = &apArg2->m9e8;
    }
    result5 = FUN_142594c00(sub3, value12, value13);
    return apArg1;
}
}   // namespace f4m_1425ff4c0

// @f4 0x1425ff630
namespace f4m_1425ff630 {
struct Object_1425ff630;
struct Object2_1425ff630;
struct Object3_1425ff630;
struct Object4_1425ff630;
struct Object5_1425ff630;

struct Object_1425ff630
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x8];
    void* m18; 
    unsigned char m20; 
    uint8_t pad21[0x3f];
    unsigned char m60; 
    uint8_t pad61[0x17];
    void* m78; 
    uint8_t pad80[0x20];
    unsigned char ma0; 
    uint8_t pada1[0x47];
    unsigned char me8; 
};

struct Object2_1425ff630
{
    void* m0; 
    uint8_t pad8[0x8];
    void* m10; 
    void* m18; 
    unsigned char m20; 
    uint8_t pad21[0x3f];
    void* m60; 
    uint8_t pad68[0x8];
    void* m70; 
    void* m78; 
    unsigned char m80; 
    uint8_t pad81[0x1f];
    void* ma0; 
    uint8_t pada8[0x8];
    void* mb0; 
    void* mb8; 
    unsigned char mc0; 
    uint8_t padc1[0x27];
    void* me8; 
    uint8_t padf0[0x8];
    void* mf8; 
    void* m100; 
    unsigned char m108; 
};

struct Object3_1425ff630
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x10];
    unsigned char m20; 
};

struct Object4_1425ff630
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x8];
    void* m18; 
    unsigned char m20; 
};

struct Object5_1425ff630
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x8];
    void* m18; 
    unsigned char m20; 
};

void FUN_142594c00(Object_1425ff630*, void*, void*);
void FUN_1425ab850(void*, void*, void*);
void FUN_1425bf7b0(Object3_1425ff630*, void*, void*);

void* FUN_1425ff630(Object_1425ff630* apArg1, Object2_1425ff630* apArg2)
{
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m8 = (&apArg1->m0)[0];
    void* value = (&apArg2->m0)[0];
    if ((void*)apArg2->m10 == (void*)apArg2->m0)
    {
        value = &apArg2->m20;
    }
    FUN_142594c00(apArg1, value, apArg2->m18);
    apArg1->m78 = 0;
    Object3_1425ff630* sub = (Object3_1425ff630*)&apArg1->m60;
    sub->m20 = 0;
    sub->m8 = (&sub->m0)[0];
    void* value3 = apArg2->m60;
    if ((void*)apArg2->m70 == (void*)apArg2->m60)
    {
        value3 = &apArg2->m80;
    }
    FUN_1425bf7b0(sub, value3, apArg2->m78);
    Object4_1425ff630* sub2 = (Object4_1425ff630*)&apArg1->ma0;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    void* value5 = apArg2->ma0;
    if ((void*)apArg2->mb0 == (void*)apArg2->ma0)
    {
        value5 = &apArg2->mc0;
    }
    FUN_1425ab850(sub2, value5, apArg2->mb8);
    Object5_1425ff630* sub3 = (Object5_1425ff630*)&apArg1->me8;
    sub3->m18 = 0;
    sub3->m20 = 0;
    sub3->m8 = (&sub3->m0)[0];
    void* value7 = apArg2->me8;
    void* arg7;
    if ((void*)apArg2->mf8 == (void*)apArg2->me8)
    {
        arg7 = apArg2->m100;
        value7 = &apArg2->m108;
    }
    else
    {
        arg7 = apArg2->m100;
    }
    FUN_1425ab850(sub3, value7, arg7);
    return apArg1;
}
}   // namespace f4m_1425ff630

// @f4 0x1425ff720
namespace f4m_1425ff720 {
struct Buffer_1425ff720
{
	char* first;            // 0x00
	char* current;          // 0x08
	char* limit;            // 0x10
	uint64_t length;        // 0x18
	char buf[0x7f0 - 0x20]; // 0x20
	uint64_t extra0;        // 0x7f0
	uint64_t extra1;        // 0x7f8

	void Clear() { length = 0; buf[0] = 0; current = first; }
	const char* Data() const { return limit == first ? buf : first; }
	Buffer_1425ff720& FUN_1425ff720(const Buffer_1425ff720& other);
};

void FUN_1425ffab0(Buffer_1425ff720* self, const char* data, uint64_t length) throw();
Buffer_1425ff720& Buffer_1425ff720::FUN_1425ff720(const Buffer_1425ff720& other)
{
	Clear();
	FUN_1425ffab0(this, other.Data(), other.length);
	extra0 = other.extra0;
	extra1 = other.extra1;
	return *this;
}
}   // namespace f4m_1425ff720

// @f4 0x1425ff960
namespace f4m_1425ff960 {
// src: placeholder name FUN_1425ff960 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *DAT_14304e2d8;
extern void *DAT_143038348;
void FUN_1425ff040(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { FUN_1425ff040(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *FUN_1425ff960(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1425ff960

// @f4 0x1425ff9c0
namespace f4m_1425ff9c0 {
struct DispatchReleaser1425ff9c0 { const void* dispatch; };
extern const char DAT_143038348[];
void FUN_140003110(DispatchReleaser1425ff9c0* self);

DispatchReleaser1425ff9c0* FUN_1425ff9c0(DispatchReleaser1425ff9c0* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425ff9c0

// @f4 0x1425ff9f0
namespace f4m_1425ff9f0 {
struct DispatchReleaser1425ff9f0 { const void* dispatch; };
extern const char DAT_143038348[];
void FUN_140003110(DispatchReleaser1425ff9f0* self);

DispatchReleaser1425ff9f0* FUN_1425ff9f0(DispatchReleaser1425ff9f0* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425ff9f0

// @f4 0x1425ffa20
namespace f4m_1425ffa20 {
// src: placeholder name FUN_1425ffa20 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *DAT_14304e2d8;
extern void *DAT_143038348;
void FUN_1425ff040(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { FUN_1425ff040(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *FUN_1425ffa20(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1425ffa20

// @f4 0x1425ffa80
namespace f4m_1425ffa80 {
void FUN_1425fef70(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425ffa80(void* apArg1, int apArg2)
{
    FUN_1425fef70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425ffa80

// @f4 0x1425ffab0
namespace f4m_1425ffab0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1999;
    }

    void FUN_1425ffab0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[2000];
};

void FixedString::FUN_1425ffab0(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425ffab0

// @f4 0x1425ffce0
namespace f4m_1425ffce0 {
// src: PC_PDB_2019 0x1425ffce0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425ffce0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425ffce0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425ffce0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425ffce0

// @f4 0x1425ffd50
namespace f4m_1425ffd50 {
struct Value
{
    uint8_t unknown000[0x160];
    float unknown160;
    float unknown164;
    long unknown168;
};

struct Holder
{
    uint8_t unknown000[0x448];
    Value* unknown448;
};

long FUN_1425ffd50(Holder* object)
{
    object->unknown448->unknown160 = object->unknown448->unknown164 + object->unknown448->unknown160;
    return _InterlockedExchangeAdd(&object->unknown448->unknown168, -1);
}
}   // namespace f4m_1425ffd50

// @f4 0x1425ffd90
namespace f4m_1425ffd90 {
struct Value
{
    uint8_t unknown000[0x160];
    float unknown160;
    float unknown164;
    long unknown168;
};

struct Holder
{
    uint8_t unknown000[0x448];
    Value* unknown448;
};

long FUN_1425ffd90(Holder* object)
{
    object->unknown448->unknown160 = object->unknown448->unknown164 + object->unknown448->unknown160;
    return _InterlockedExchangeAdd(&object->unknown448->unknown168, -1);
}
}   // namespace f4m_1425ffd90

// @f4 0x1425ffdd0
namespace f4m_1425ffdd0 {
struct SessionAuthResult {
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
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
};

struct HttpResponseInfo {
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
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};

// The stored function of a callback wrapper.
struct StoredCallback {
    void FUN_1425ff790(void* context, SessionAuthResult* result, void* owner, HttpResponseInfo* response);
};

// A callback together with the arguments it is to be called with.
struct CallbackWrapper {
    virtual ~CallbackWrapper();
    virtual void FUN_1425ffdd0();

    void FUN_1425fd700();

    void* context;
    bool prepared;
    SessionAuthResult result;
    void* owner;
    HttpResponseInfo response;
    StoredCallback callback;
};

// Calls the stored callback with the stored arguments, preparing them first if that has not been done.
void CallbackWrapper::FUN_1425ffdd0()
{
    void* callbackOwner = owner;
    if (!prepared) {
        FUN_1425fd700();
    }
    callback.FUN_1425ff790(context, &result, callbackOwner, &response);
}
}   // namespace f4m_1425ffdd0

// @f4 0x1425ffe20
namespace f4m_1425ffe20 {
// The record that holds this part at 0x120 (virtual 0x20).
class FUN_1425ffe20_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct FUN_1425ffe20_Inner
{
    void FUN_1425ffe20();
};

// Sends message 0x3000000000008 to the record.
void FUN_1425ffe20_Inner::FUN_1425ffe20()
{
    reinterpret_cast<FUN_1425ffe20_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}
}   // namespace f4m_1425ffe20

// @f4 0x1425ffe40
namespace f4m_1425ffe40 {
class CallbackWrapper_1425ffe40;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425ffe40Ptr
{
public:
    ~CallbackWrapper_1425ffe40Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425ffe40* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425ffe40*);
};

CallbackWrapper_1425ffe40Ptr FUN_1425fd290(const CallbackWrapper_1425ffe40& source);
FUN_142590ef0 FUN_1425fdd40(CallbackWrapper_1425ffe40Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425ffe40.
class CallbackWrapper_1425ffe40
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1425ffe40
FUN_142590ef0 CallbackWrapper_1425ffe40::Clone() const
{
    return FUN_1425fdd40(FUN_1425fd290(*this));
}
}   // namespace f4m_1425ffe40

// @f4 0x1425ffea0
namespace f4m_1425ffea0 {
class CallbackWrapper_1425ffea0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425ffea0Ptr
{
public:
    ~CallbackWrapper_1425ffea0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425ffea0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425ffea0*);
};

CallbackWrapper_1425ffea0Ptr FUN_1425fd420(const CallbackWrapper_1425ffea0& source);
FUN_142590ef0 FUN_1425fdda0(CallbackWrapper_1425ffea0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425ffea0.
class CallbackWrapper_1425ffea0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1425ffea0
FUN_142590ef0 CallbackWrapper_1425ffea0::Clone() const
{
    return FUN_1425fdda0(FUN_1425fd420(*this));
}
}   // namespace f4m_1425ffea0

// @f4 0x1425fff00
namespace f4m_1425fff00 {
class CallbackWrapper_1425fff00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425fff00Ptr
{
public:
    ~CallbackWrapper_1425fff00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425fff00* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425fff00*);
};

CallbackWrapper_1425fff00Ptr FUN_1425fd5b0(const CallbackWrapper_1425fff00& source);
FUN_1425fee70 FUN_1425fde00(CallbackWrapper_1425fff00Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425fff00.
class CallbackWrapper_1425fff00
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x1425fff00
FUN_1425fee70 CallbackWrapper_1425fff00::Clone() const
{
    return FUN_1425fde00(FUN_1425fd5b0(*this));
}
}   // namespace f4m_1425fff00

// @f4 0x1425fff70
namespace f4m_1425fff70 {
extern "C" {
    bool FUN_1425ecc30(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_148;
};

bool FUN_1425fff70(TargetObject* self) {
    if (FUN_1425ecc30(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425fff70

// @f4 0x1425fffa0
namespace f4m_1425fffa0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet {

struct LogoutResult {
    virtual void VFunc0();
    virtual void Release();
    virtual void VFunc2();
    virtual uint64_t GetResult();

    uint64_t pad08;
    uint64_t pad10;
    uint64_t m_status;
};

struct LogoutGuard {
    LogoutResult* m_ptr;
    void (*m_dtor)(LogoutResult*);

    ~LogoutGuard() {
        if (m_dtor) {
            m_dtor(m_ptr);
        }
    }
};

struct LogoutHandler {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void OnComplete(const LogoutGuard& guard);
};

extern "C" void FUN_1425fc720(void* self);
LogoutGuard FUN_1425fbba0(LogoutResult** ppResult);

class LogoutFlow {
public:
    virtual ~LogoutFlow();
    virtual void VFunc1();
    virtual void Update_1425fffa0();

    __forceinline void Dispatch(const LogoutGuard& guard) {
        if (m_handler != nullptr) {
            m_handler->OnComplete(guard);
        } else {
            guard.m_ptr->Release();
        }
    }

    std::atomic<uint64_t> m_state;
    uint8_t pad10[0x130];
    uint64_t m_result;
    LogoutResult* m_logoutResult;
    uint64_t pad150;
    LogoutHandler* m_handler;
    uint64_t pad160;
    std::atomic<uint32_t> m_completed;
};

// src: reasoned name 0x142614f10
void LogoutFlow::Update_1425fffa0() {
    FUN_1425fc720(this);
    if (m_completed.load() == 0 && m_logoutResult != nullptr) {
        if (m_state.load() == 0x3000000000008ULL) {
            m_logoutResult->m_status = 0x3000000000008ULL;
        }
        m_result = m_logoutResult->GetResult();
        Dispatch(FUN_1425fbba0(&m_logoutResult));
    }
}

} // namespace bnet
}   // namespace f4m_1425fffa0
