// src/f4staging/f4blk_142660000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <stddef.h>
#include <algorithm>
#include <cstring>

// @f4 0x142665030
namespace f4m_142665030 {
// Bethesda.net client: copy constructor of a record holding two fixed-capacity strings (bnet::_impl::FixedString:
// heap overflow vector, length, local buffer). Each string starts empty and appends the other's text.
// The record type is unknown.

// src: reasoned (bnet fixed string whose Append is FUN_1425ab850)
class DynFixedString_1425ab850
{
public:
    DynFixedString_1425ab850(const DynFixedString_1425ab850& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        FUN_1425ab850(arOther.c_str(), arOther.m_uiLength);
    }
    ~DynFixedString_1425ab850();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void FUN_1425ab850(const char* apText, size_t auiLength);   // Append

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (bnet fixed string whose Append is FUN_142690f50)
class DynFixedString_142665bb0
{
public:
    DynFixedString_142665bb0(const DynFixedString_142665bb0& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        size_t uiLength = arOther.m_uiLength;
        Append(arOther.c_str(), uiLength);
    }
    ~DynFixedString_142665bb0();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void Append(const char* apText, size_t auiLength);

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (the record; its copy constructor is the target, 0x14268ed30)
struct StringPair_142665030
{
    StringPair_142665030(const StringPair_142665030& arOther);

    DynFixedString_1425ab850 kFirst;     // 00
    DynFixedString_142665bb0 kSecond;    // 48
};

StringPair_142665030::StringPair_142665030(const StringPair_142665030& arOther) :
    kFirst(arOther.kFirst),
    kSecond(arOther.kSecond)
{
}
}   // namespace f4m_142665030

// @f4 0x142665370
namespace f4m_142665370 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142665370(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142665370

// @f4 0x1426653a0
namespace f4m_1426653a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426653a0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426653a0

// @f4 0x1426653d0
namespace f4m_1426653d0 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void FUN_1426653d0(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1426653d0

// @f4 0x142665420
namespace f4m_142665420 {
// FUN_142665420: destroy the live element range, then release the backing block.
// The catch keeps a cleared state if element destruction throws.
// src: the RTTI-named DestroyRange_14260f460 callee and the field layout of its element stride.

struct Elem_14260f460;

struct VectorState_14260bba0 {
    Elem_14260f460* first;
    Elem_14260f460* last;
    Elem_14260f460* limit;
    uint64_t count;
};

extern "C" void FUN_1426661a0(void*);
extern "C" void FUN_1426667f0(void*, Elem_14260f460*, Elem_14260f460*);

typedef void (*ReleaseFn)(void*);
extern "C" ReleaseFn DAT_1465a34c0;

void FUN_142665420(VectorState_14260bba0* self)
{
    try {
        if (self->first == self->last) {
            FUN_1426661a0(self);
        } else {
            FUN_1426667f0(self, self->first, self->last);
            self->last = self->first;
        }
        self->count = 0;
        if (self->first != nullptr) {
            FUN_1426667f0(self, self->first, self->last);
            DAT_1465a34c0(self->first);
            self->first = nullptr;
            self->last = nullptr;
            self->limit = nullptr;
        }
    } catch (...) {
        self->count = 0;
    }
}
}   // namespace f4m_142665420

// @f4 0x1426654a0
namespace f4m_1426654a0 {
extern void FUN_14260c030(void* self);
extern void FUN_14260c2a0(void* member);

struct __declspec(novtable) HttpRequestBase {
    virtual void vfn0();
    ~HttpRequestBase() {
        FUN_14260c030(this);
    }
    uint8_t pad08[0x215d0];
};

struct HttpRequestMember {
    ~HttpRequestMember() {
        FUN_14260c2a0(this);
    }
    uint8_t pad00[0x1070];
};

namespace bnet {
class ExternalIdAccountInfo;
class HttpResponseInfo;

namespace _impl {
template <typename T>
class StdAllocator {};

template <typename T, int N, int M, typename Alloc>
class FixedVector {};
} // namespace _impl

template <typename T>
class UniquePtr {};

template <typename T1, typename T2>
class Callback {};

template <typename CallbackT>
class HttpRequest : public HttpRequestBase {
public:
    HttpRequestMember member;
    void* callbackCtx;
    void (*callbackDestroy)(void*);

    virtual ~HttpRequest();
};
} // namespace bnet

// src: RTTI (vtable at 0x1426654b6)
template <>
bnet::HttpRequest<
    bnet::Callback<
        bnet::UniquePtr<
            bnet::_impl::FixedVector<
                bnet::ExternalIdAccountInfo,
                4,
                1,
                bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>
            >
        >,
        bnet::HttpResponseInfo
    >
>::~HttpRequest() {
    if (callbackDestroy != 0) {
        callbackDestroy(callbackCtx);
    }
    callbackCtx = 0;
}
}   // namespace f4m_1426654a0

// @f4 0x142665500
namespace f4m_142665500 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142665500(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142665500

// @f4 0x142665540
namespace f4m_142665540 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142665540(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142665540

// @f4 0x142665580
namespace f4m_142665580 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_1426667f0(void* apThis, void* apFirst, void* apLast);

void FUN_142665580(void** apThis)
{
	if (apThis[0])
	{
		FUN_1426667f0(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142665580

// @f4 0x1426655c0
namespace f4m_1426655c0 {
extern void (*DAT_1465a34c0)(void*);

struct Object
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint8_t unknown018[0x30];
    void* unknown048;
    void* unknown050;
    void* unknown058;
};

void FUN_1426655c0(Object* object)
{
    void* first = object->unknown048;
    if (first)
    {
        DAT_1465a34c0(first);
        object->unknown048 = nullptr;
        object->unknown050 = nullptr;
        object->unknown058 = nullptr;
    }
    void* second = object->unknown000;
    if (second)
    {
        DAT_1465a34c0(second);
        object->unknown000 = nullptr;
        object->unknown008 = nullptr;
        object->unknown010 = nullptr;
    }
}
}   // namespace f4m_1426655c0

// @f4 0x142665610
namespace f4m_142665610 {
extern "C" {
    extern void* DAT_14305ddb8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142665610 {
    ~Member_142665610() {
        FUN_14260c2a0(this);
    }
};

struct Base_142665610 {
    void* vftable;
    ~Base_142665610() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142665610 : public Base_142665610 {
    char unk08[0x215d0];
    Member_142665610 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142665610();
};

// src: PDB 1.10.155
HttpRequest_142665610::~HttpRequest_142665610() {
    vftable = &DAT_14305ddb8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142665610

// @f4 0x142665670
namespace f4m_142665670 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142665670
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

	void FUN_142665bb0(const char* a_text, unsigned long long a_length);
	TextBuffer_142665670* FUN_142665670(const TextBuffer_142665670& a_other);
};

TextBuffer_142665670* TextBuffer_142665670::FUN_142665670(const TextBuffer_142665670& a_other)
{
	Clear();
	FUN_142665bb0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142665670

// @f4 0x1426656c0
namespace f4m_1426656c0 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426656c0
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

	void FUN_142665bb0(const char* a_text, unsigned long long a_length);
	TextBuffer_1426656c0* FUN_1426656c0(const TextBuffer_1426656c0& a_other);
};

TextBuffer_1426656c0* TextBuffer_1426656c0::FUN_1426656c0(const TextBuffer_1426656c0& a_other)
{
	Clear();
	FUN_142665bb0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426656c0

// @f4 0x142665710
namespace f4m_142665710 {
struct CallbackOwnedPointer142665710 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142665710* MoveCallbackOwnedPointer_142665710(CallbackOwnedPointer142665710* destination, CallbackOwnedPointer142665710* source)
{
    const CallbackOwnedPointer142665710::Release sourceRelease = source->release;
    const CallbackOwnedPointer142665710::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142665710::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142665710

// @f4 0x142665780
namespace f4m_142665780 {
// String with a fixed inline buffer that may spill to the heap.
struct InlineString_142665780 {
    char* pBegin;
    char* pEnd;
    char* pInline;
    size_t uLength;
    char acBuffer[0x28];
};

void FUN_1425ab850(InlineString_142665780*, const char*, size_t);

struct DynFixedString_142665bb0 {
    char* pBegin;
    char* pEnd;
    char* pInline;
    size_t uLength;
    char acBuffer[0x40];

    void Append(const char* apText, size_t auLength);

    void Assign(const DynFixedString_142665bb0& arOther)
    {
        pEnd = pBegin;
        // Two calls, one per buffer: this keeps the length load ahead of the inline-buffer test.
        if (arOther.pInline == arOther.pBegin)
            Append(arOther.acBuffer, arOther.uLength);
        else
            Append(arOther.pBegin, arOther.uLength);
    }
};

// Pair of strings copied together.
struct StringPair_142665780 {
    InlineString_142665780 First;
    DynFixedString_142665bb0 Second;
};

StringPair_142665780* FUN_142665780(StringPair_142665780* apThis, const StringPair_142665780* apOther)
{
    apThis->First.uLength = 0;
    apThis->First.acBuffer[0] = 0;
    apThis->First.pEnd = apThis->First.pBegin;
    FUN_1425ab850(&apThis->First,
                  apOther->First.pInline == apOther->First.pBegin ? apOther->First.acBuffer : apOther->First.pBegin,
                  apOther->First.uLength);
    apThis->Second.uLength = 0;
    apThis->Second.acBuffer[0] = 0;
    apThis->Second.Assign(apOther->Second);
    return apThis;
}
}   // namespace f4m_142665780

// @f4 0x1426658d0
namespace f4m_1426658d0 {
// src: PC_PDB_2019 0x1426658d0 (declaration types; members are read and written at byte offsets)

int FUN_14259b780(const char*, const char*);

struct DynFixedString1426658d0
{
    char* m_dynBegin;
    uint64_t m_size;
    char* m_dynEnd;
    uint64_t m_reserved;
    char m_fixed[8];

    const char* c_str() const { return m_dynEnd - m_dynBegin == 0 ? m_fixed : m_dynBegin; }
};

struct Entry1426658d0
{
    uint8_t pad0[0x48];
    DynFixedString1426658d0 m_name;
};

bool FUN_1426658d0(const Entry1426658d0* a, const Entry1426658d0* b)
{
    return FUN_14259b780(a->m_name.c_str(), b->m_name.c_str()) < 0;
}
}   // namespace f4m_1426658d0

// @f4 0x142665930
namespace f4m_142665930 {
void FUN_142665420(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142665930(void* apArg1, int apArg2)
{
    FUN_142665420(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142665930

// @f4 0x142665960
namespace f4m_142665960 {
void FreeDefaultAlignedAllocation(void* memory);

extern const void* DAT_14305ddb8[];

namespace bnet {

void FUN_14260c030(void* request);
void FUN_14260c2a0(void* response);

// The request state shared by every HTTP request type (destroyed out of line).
struct BaseHttpRequestState {
    ~BaseHttpRequestState() { FUN_14260c030(this); }

    const void* const* vtable; // +0x00
    uint8_t requestData[0x215d0]; // +0x08
};

// The parsed response (destroyed out of line).
struct HttpResponseState {
    ~HttpResponseState() { FUN_14260c2a0(this); }

    uint8_t responseData[0x1070]; // +0x00
};

// The completion callback: the release function is called with the user data when the request goes away.
struct HttpCompletionCallback {
    ~HttpCompletionCallback() {
        if (release) {
            release(userData);
        }
        userData = 0;
    }

    void* userData;             // +0x00
    void (*release)(void* data); // +0x08
};

struct HttpRequestExternalIdAccounts : BaseHttpRequestState {
    ~HttpRequestExternalIdAccounts() { vtable = DAT_14305ddb8; }
    void* FUN_142665960(unsigned int flags);

    HttpResponseState response;       // +0x215D8
    HttpCompletionCallback callback;  // +0x22648
};

// Scalar deleting destructor.
void* HttpRequestExternalIdAccounts::FUN_142665960(unsigned int flags)
{
    this->~HttpRequestExternalIdAccounts();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}

} // namespace bnet
}   // namespace f4m_142665960

// @f4 0x1426659e0
namespace f4m_1426659e0 {
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_1465a34c0;

struct Cls_1426659e0 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" Cls_1426659e0* FUN_1426659e0(Cls_1426659e0* self, uint32_t flags)
{
    void* p48 = self->unk48;
    if (p48 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p48);
        self->unk48 = nullptr;
        self->unk50 = nullptr;
        self->unk58 = nullptr;
    }
    void* p00 = self->unk00;
    if (p00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1426659e0

// @f4 0x142665a50
namespace f4m_142665a50 {
extern "C" {
    extern void* DAT_14305ddb8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142665a50 {
    ~Member_142665a50() {
        FUN_14260c2a0(this);
    }
};

struct Base_142665a50 {
    void* vftable;
    ~Base_142665a50() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142665a50 : public Base_142665a50 {
    char unk08[0x215d0];
    Member_142665a50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142665a50() {
        vftable = &DAT_14305ddb8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142665a50(HttpRequest_142665a50* p, unsigned int flags) {
    p->~HttpRequest_142665a50();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142665a50

// @f4 0x142665bb0
namespace f4m_142665bb0 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_142665bb0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x40];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_142665bb0* self, size_t needed);

void DynFixedString_142665bb0::Append(const char* src, size_t count) {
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
}   // namespace f4m_142665bb0
