// src/f4staging/f4blk_142680000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1426814b0
namespace f4m_1426814b0 {
// FUN_1426814b0: passes its four arguments on to FUN_142681450 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426814b0 {
};

void FUN_142681450(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426814b0 a_tag);

void FUN_1426814b0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426814b0 tag;
    FUN_142681450(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426814b0

// @f4 0x142681630
namespace f4m_142681630 {
void* FUN_142680660(void* a, void* b, void* c, void* d, void* e);

// Calls FUN_142680660 with a null fifth argument.
void* FUN_142681630(void* a, void* b, void* c, void* d)
{
    return FUN_142680660(a, b, c, d, 0);
}
}   // namespace f4m_142681630

// @f4 0x142681790
namespace f4m_142681790 {
void FUN_142682310(void*, void*, void*);

void* FUN_142681790(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_142682310(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_142681790

// @f4 0x1426817c0
namespace f4m_1426817c0 {
struct FUN_1426817c0;
void FUN_142682310(FUN_1426817c0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1426817c0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1426817c0();
};

FUN_1426817c0::FUN_1426817c0() :
	bFlag(false)
{
	FUN_142682310(this);
}
}   // namespace f4m_1426817c0

// @f4 0x142681800
namespace f4m_142681800 {
// src: PC_PDB_2019 0x142681800
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142681800 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142681800();
};

void FUN_1425bf7b0(void* apThis);

FixedVectorImpl2_142681800::FixedVectorImpl2_142681800()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425bf7b0(this);
}
}   // namespace f4m_142681800

// @f4 0x142681840
namespace f4m_142681840 {
// src: PC_PDB_2019 0x142681840
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142681840 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142681840();
};

void FUN_142594c00(void* apThis);

FixedVectorImpl2_142681840::FixedVectorImpl2_142681840()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142594c00(this);
}
}   // namespace f4m_142681840

// @f4 0x142681880
namespace f4m_142681880 {
void FUN_142682310(void*, void*, void*);

void* FUN_142681880(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_142682310(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_142681880

// @f4 0x1426818b0
namespace f4m_1426818b0 {
struct FUN_1426818b0;
void FUN_142682310(FUN_1426818b0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1426818b0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1426818b0();
};

FUN_1426818b0::FUN_1426818b0() :
	bFlag(false)
{
	FUN_142682310(this);
}
}   // namespace f4m_1426818b0

// @f4 0x1426818f0
namespace f4m_1426818f0 {
// src: PC_PDB_2019 0x1426818f0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426818f0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426818f0();
};

void FUN_1425bf7b0(void* apThis);

FixedVectorImpl2_1426818f0::FixedVectorImpl2_1426818f0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425bf7b0(this);
}
}   // namespace f4m_1426818f0

// @f4 0x142681930
namespace f4m_142681930 {
// src: PC_PDB_2019 0x142681930
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142681930 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142681930();
};

void FUN_142594c00(void* apThis);

FixedVectorImpl2_142681930::FixedVectorImpl2_142681930()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142594c00(this);
}
}   // namespace f4m_142681930

// @f4 0x142681a70
namespace f4m_142681a70 {
// src: reasoned name (no PDB entry). Copy constructor of a Bethesda.net record made of fixed-size strings: five small
// strings and two growable FixedString<char,32>/<char,64> fields, each copied by Append(source text, length).

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    };

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced): inline buffer, heap
    // storage once it outgrows it
    // src: reasoned (the heap storage of a growable FixedString: begin / last / end of the allocation)
    template <class CharT>
    class FixedStringStorage
    {
    public:
        FixedStringStorage() : m_pBegin(0), m_pLast(0), m_pEnd(0) {}
        ~FixedStringStorage();

        CharT* m_pBegin;  // 00
        CharT* m_pLast;   // 08
        CharT* m_pEnd;    // 10
    };

    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString(const FixedString& other) : m_length(0)
        {
            m_buffer[0] = 0;
            m_storage.m_pLast = m_storage.m_pBegin;
            Append(other.c_str(), other.m_length);
        }
        ~FixedString();

        const CharT* c_str() const { return m_storage.m_pEnd != m_storage.m_pBegin ? m_storage.m_pBegin : m_buffer; }

    private:
        void Append(const CharT* str, unsigned __int64 count);

        FixedStringStorage<CharT> m_storage;  // 00
        unsigned __int64 m_length;    // 18
        CharT m_buffer[N];            // 20
    };
}
}
}

// src: reasoned (the small bnet fixed string the record uses; its Append is unnamed)
class FixedString_142682310
{
public:
    FixedString_142682310(const FixedString_142682310& other) : m_length(0)
    {
        m_buffer[0] = 0;
        Append(other.m_buffer, other.m_length);
    }

    void Append(const char* str, unsigned __int64 count);

private:
    bnet::_impl::StdAllocator<char> m_allocator;  // 00
    unsigned __int64 m_length;                    // 08
    char m_buffer[8];                             // 10
};

namespace FUN_142681a70
{
    // src: reasoned (record of seven strings; its copy constructor is the target)
    struct StringRecord
    {
        StringRecord(const StringRecord& other);

        FixedString_142682310 sField00;                                                                   // 000
        bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > sField18;    // 018
        FixedString_142682310 sField58;                                                                   // 058
        FixedString_142682310 sField70;                                                                   // 070
        FixedString_142682310 sField88;                                                                   // 088
        bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > sFieldA0;    // 0A0
        FixedString_142682310 sField100;                                                                  // 100
    };
}

FUN_142681a70::StringRecord::StringRecord(const StringRecord& other)
    : sField00(other.sField00), sField18(other.sField18), sField58(other.sField58), sField70(other.sField70),
      sField88(other.sField88), sFieldA0(other.sFieldA0), sField100(other.sField100)
{
}
}   // namespace f4m_142681a70

// @f4 0x142681c50
namespace f4m_142681c50 {
// Stand-in for bnet::DataMap; the shared symbol map binds its constructor name to 0x1426cd9f0.  // src: PC_PDB_2019 0x1426cd9f0
class Request_1426cd9f0
{
public:
    Request_1426cd9f0(const char* data, unsigned __int64 size, void* const& allocator);

    unsigned char m_data[0x17e0];
};

namespace bnet {

template <class T>
struct StdAllocator
{
};

namespace _impl {

namespace _detail {

// bnet::_impl::_detail::FixedString<char,512,0,0,bnet::_impl::StdAllocator<char>>  // src: PDB 1.10.155
template <class C, int N, int A, int B, class Alloc>
struct FixedString
{
    struct FakeVector
    {
        void* m_data;
    };

    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }
    ~FixedString();

    FakeVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];
};

}

template <int N, int A, int B, class Alloc>
struct FixedString : _detail::FixedString<char, N, A, B, Alloc>
{
};

}

struct ElementNode
{
};

template <class T>
class CustomArrayAllocator
{
};

// bnet::HttpResponse  // src: PDB 1.10.155
class HttpResponse
{
public:
    HttpResponse(char* statusLine, unsigned char* body, unsigned __int64 bodySize,
                 CustomArrayAllocator<ElementNode>& allocator);

    unsigned __int64 m_state;        // 0x00
    void* m_field08;                 // 0x08
    void* m_field10;                 // 0x10
    int m_status;                    // 0x18
    _impl::FixedString<512, 0, 0, StdAllocator<char> > m_message;  // 0x20
    void* m_field230;                // 0x230
    void* m_field238;                // 0x238
    void* m_field240;                // 0x240
    void* m_field248;                // 0x248
    unsigned char m_pad250[0x400];   // 0x250
    Request_1426cd9f0 m_map;         // 0x650
    unsigned char* m_body;           // 0x1e30
    unsigned __int64 m_bodySize;     // 0x1e38
};

}

// bnet::HttpResponse::ParseResponseString(char*)  // src: PDB 1.10.155
void FUN_142683450(void* self, char* statusLine);

// bnet::HttpResponse::HttpResponse(char*,uchar*,unsigned __int64,bnet::CustomArrayAllocator<bnet::ElementNode>&)  // src: PDB 1.10.155
bnet::HttpResponse::HttpResponse(char* statusLine, unsigned char* body, unsigned __int64 bodySize,
                                 bnet::CustomArrayAllocator<bnet::ElementNode>& allocator)
    : m_state(5),
      m_field08(nullptr),
      m_field10(nullptr),
      m_status(-1),
      m_field230(nullptr),
      m_field238(nullptr),
      m_field240(nullptr),
      m_field248(nullptr),
      m_map((const char*)body, bodySize, *(void* const*)&allocator)
{
    __nop();
    m_body = body;
    m_bodySize = bodySize;
    FUN_142683450(this, statusLine);
}
}   // namespace f4m_142681c50

// @f4 0x142681d20
namespace f4m_142681d20 {
extern "C" void FUN_142681d20_28(void* self);

struct Cls_142681d20 {
    void* unk00;
    uint64_t count;
    uint8_t* data;
};

extern "C" void FUN_142681d20(Cls_142681d20* self)
{
    uint8_t* rbp = self->data;
    if (rbp != nullptr) {
        uint64_t rdi = self->count;
        if (rdi != 0) {
            uint8_t* rbx = rbp;
            do {
                if (rbx != nullptr) {
                    FUN_142681d20_28(rbx + 0x28);
                }
                rbx += 0x48;
            } while (--rdi);
        }
        void** vtbl = *reinterpret_cast<void***>(self->unk00);
        reinterpret_cast<void(*)(void*, uint8_t*)>(vtbl[1])(self->unk00, rbp);
        self->data = nullptr;
        self->count = 0;
        return;
    }
    self->data = nullptr;
    self->count = 0;
}
}   // namespace f4m_142681d20

// @f4 0x142681db0
namespace f4m_142681db0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142681db0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142681db0

// @f4 0x142681de0
namespace f4m_142681de0 {
typedef void (*FreeFunction)(void* memory);

extern FreeFunction DAT_1465a34c0;  // installed memory release hook

// Vector-like buffer: begin, end and capacity end.
struct Buffer
{
    void* first;
    void* last;    // 0x08
    void* end;     // 0x10

    void FUN_142681de0();
};

// Releases the storage through the installed hook and empties the buffer.
void Buffer::FUN_142681de0()
{
    if (first)
    {
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142681de0

// @f4 0x142681e10
namespace f4m_142681e10 {
extern unsigned __int64 DAT_1465a34c0;

struct FixedVectorHeader
{
    void *begin;
    void *end;
    void *capacity;
    __int64 size;
};

void FUN_142681e10(FixedVectorHeader *thisPtr)
{
    void *begin = thisPtr->begin;
    if (begin != thisPtr->end)
        thisPtr->end = begin;
    thisPtr->size = 0;
    if (begin != nullptr)
    {
        ((void(*)(void *))DAT_1465a34c0)(begin);
        thisPtr->begin = nullptr;
        thisPtr->end = nullptr;
        thisPtr->capacity = nullptr;
    }
}
}   // namespace f4m_142681e10

// @f4 0x142681e60
namespace f4m_142681e60 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142681e60(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142681e60

// @f4 0x142681e90
namespace f4m_142681e90 {
struct ManagedObject_142681e90
{
    void* data;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x17a0];
    uint64_t subObject;
    volatile unsigned char catchFlag;
};

extern void (*DAT_1465a34c0)(void*);

void FUN_142681d20(uint64_t* subObject, uint64_t first, uint64_t second, uint64_t third);

void FUN_142681e90(ManagedObject_142681e90* object, uint64_t first, uint64_t second, uint64_t third)
{
    try
    {
        FUN_142681d20(&object->subObject, first, second, third);
    }
    catch (...)
    {
        (void)object->catchFlag;
        throw;
    }
    if (object->data != nullptr)
    {
        DAT_1465a34c0(object->data);
        object->data = nullptr;
        object->unk08 = nullptr;
        object->unk10 = nullptr;
    }
}
}   // namespace f4m_142681e90

// @f4 0x142681ee0
namespace f4m_142681ee0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_142681d20(void*);

void FUN_142681ee0(Object* apArg1)
{
    FUN_142681d20(&apArg1->m28);
}
}   // namespace f4m_142681ee0

// @f4 0x142681ef0
namespace f4m_142681ef0 {
// src: reasoned name -- releases two three-pointer blocks held by the object
// through the registered cleanup callback, clearing each block afterwards.
typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

struct Holder {
    void* field00;
    void* field08;
    void* field10;
    void* block18;
    void* block20;
    void* block28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* blockA0;
    void* blockA8;
    void* blockB0;

    void FUN_142681ef0();
};

void Holder::FUN_142681ef0()
{
    if (this->blockA0) {
        DAT_1465a34c0(this->blockA0);
        this->blockA0 = nullptr;
        this->blockA8 = nullptr;
        this->blockB0 = nullptr;
    }
    if (this->block18) {
        DAT_1465a34c0(this->block18);
        this->block18 = nullptr;
        this->block20 = nullptr;
        this->block28 = nullptr;
    }
}
}   // namespace f4m_142681ef0

// @f4 0x142681f70
namespace f4m_142681f70 {
extern "C" void FUN_142682310(void* dst, const char* src, void* ptr);

struct _Base_142681f70 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_142681f70 : _Base_142681f70 {
    char buf[8];

    _MoveObj_142681f70* MoveConstruct_142681f70(_MoveObj_142681f70* rhs);
};

// Move-constructs by zeroing destination, transferring payload via FUN_142682310, and clearing source.
// src: reasoned name
_MoveObj_142681f70* _MoveObj_142681f70::MoveConstruct_142681f70(_MoveObj_142681f70* rhs) {
    ptr = 0;
    buf[0] = 0;
    FUN_142682310(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_142681f70

// @f4 0x142681fc0
namespace f4m_142681fc0 {
struct FUN_142681fc0;
void FUN_14260caf0(FUN_142681fc0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142681fc0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142681fc0();
};

FUN_142681fc0::FUN_142681fc0() :
	bFlag(false)
{
	FUN_14260caf0(this);
}
}   // namespace f4m_142681fc0

// @f4 0x142681ff0
namespace f4m_142681ff0 {
extern "C" void FUN_142682310(void* dst, const char* src, void* ptr);

struct _Base_142681ff0 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_142681ff0 : _Base_142681ff0 {
    char buf[8];

    _MoveObj_142681ff0* MoveConstruct_142681ff0(_MoveObj_142681ff0* rhs);
};

// Move-constructs by zeroing destination, transferring payload via FUN_142682310, and clearing source.
// src: reasoned name
_MoveObj_142681ff0* _MoveObj_142681ff0::MoveConstruct_142681ff0(_MoveObj_142681ff0* rhs) {
    ptr = 0;
    buf[0] = 0;
    FUN_142682310(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_142681ff0
