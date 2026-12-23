// src/f4staging/f4blk_142680000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>
#include <type_traits>

// @f4 0x14268b010
namespace f4m_14268b010 {

extern void (*DAT_1465a34c0)(void* handle);

struct Details {
    ~Details();

    char data[0x250];
};

struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            DAT_1465a34c0(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

void FUN_14268b010(Element* first, Element* last)
{
    for (; first != last; ++first) {
        if (first)
            first->~Element();
    }
}

}   // namespace f4m_14268b010

// @f4 0x14268b0a0
namespace f4m_14268b0a0 {
extern "C" void* DAT_1465a34c0;

struct Cls_14268b0a0 {
    void* p00;
    void* p08;
    void* p10;
    uint8_t unk18[0x30];
    void* p48;
    void* p50;
    void* p58;
};

extern "C" void FUN_14268b0a0(Cls_14268b0a0* self, void* a2, Cls_14268b0a0* a3)
{
    if (a3 == nullptr) {
        return;
    }
    void* p = a3->p48;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        a3->p48 = nullptr;
        a3->p50 = nullptr;
        a3->p58 = nullptr;
    }
    void* q = a3->p00;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        a3->p00 = nullptr;
        a3->p08 = nullptr;
        a3->p10 = nullptr;
    }
}
}   // namespace f4m_14268b0a0

// @f4 0x14268b100
namespace f4m_14268b100 {
extern void (*DAT_1465a34c0)(void* handle);

class Member_FUN_142612120
{
public:
    ~Member_FUN_142612120();
    char data[0x250];
};

struct HandleHolder_14268b100
{
    ~HandleHolder_14268b100()
    {
        if (handle)
        {
            DAT_1465a34c0(handle);
            handle = 0;
            res10 = 0;
            res18 = 0;
        }
    }
    void* handle;                       // 0x08
    void* res10;                        // 0x10
    void* res18;                        // 0x18
};

class Elem_14268b100
{
public:
    ~Elem_14268b100()
    {
        if (active)
            active = false;
    }
    char pad00[8];
    HandleHolder_14268b100 holder;      // 0x08
    char pad20[0x38 - 0x20];
    Member_FUN_142612120 member;        // 0x38
    char pad288[0x290 - 0x38 - 0x250];
    bool active;                        // 0x290
};

void FUN_14268b100(void* unused0, void* unused1, Elem_14268b100* p)
{
    if (p)
        p->~Elem_14268b100();
}
}   // namespace f4m_14268b100

// @f4 0x14268b180
namespace f4m_14268b180 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426649e0_Struct
{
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

extern "C" void FUN_14268b180(FUN_1426649e0_Struct* self, FUN_1426649e0_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        DAT_1465a34c0(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace f4m_14268b180

// @f4 0x14268b1e0
namespace f4m_14268b1e0 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426649e0_Struct
{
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

extern "C" void FUN_14268b1e0(FUN_1426649e0_Struct* self, FUN_1426649e0_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        DAT_1465a34c0(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace f4m_14268b1e0

// @f4 0x14268b240
namespace f4m_14268b240 {

extern void (*DAT_1465a34c0)(void* handle);

struct Details {
    ~Details();

    char data[0x250];
};

struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            DAT_1465a34c0(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

// FUN_14268b240: forwards a request to the object's subobject, then releases
// the object's held data pointers. // src: reasoned name (cleanup path).
void FUN_14268b240(void* unused, Element* object, uint64_t arg3, uint64_t arg4)
{
    if (object)
        object->~Element();
}

}   // namespace f4m_14268b240

// @f4 0x14268b2a0
namespace f4m_14268b2a0 {

extern void (*DAT_1465a34c0)(void* handle);

struct Details {
    ~Details();

    char data[0x250];
};

struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            DAT_1465a34c0(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

// FUN_14268b2a0: forwards a request to the object's subobject, then releases
// the object's held data pointers. // src: reasoned name (cleanup path).
void FUN_14268b2a0(void* unused, Element* object, uint64_t arg3, uint64_t arg4)
{
    if (object)
        object->~Element();
}

}   // namespace f4m_14268b2a0

// @f4 0x14268b3b0
namespace f4m_14268b3b0 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142625850;
void FUN_14260e0f0(SmallVec_142625850* self, size_t cap);
void FUN_142610640(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void FUN_142674c80(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { FUN_142674c80(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void FUN_14267e320(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14268c3f0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_14268b3b0 {};
}
class HttpResponseInfo;
class CCS { public: class Wallet { public: class Balance; };
class Catalog { public: class Item; }; };
extern const void* DAT_143068ff8;
struct VtStore_142684db0 { VtStore_142684db0(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase_142625850, public VtStore_142684db0 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Catalog::Item>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , VtStore_142684db0(this, &DAT_143068ff8)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14268c3f0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14268b3b0

// @f4 0x14268bbf0
namespace f4m_14268bbf0 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + N-char inline buffer.
template <size_t N>
struct FixedString_14268bbf0
{
    FixedString_14268bbf0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[N];               // 0x20
};

// Small-buffer vector of the same family (as the FixedString<128> vector deleted by FUN_142634d90):
// std::vector storage + element count + raw inline element storage (element type unknown).
template <size_t Bytes>
struct FixedVector_14268bbf0
{
    FixedVector_14268bbf0() : m_size(0) {}

    std::vector<char> m_data;       // 0x00
    size_t m_size;                  // 0x18
    char m_storage[Bytes];          // 0x20
};

class Context_14268bbf0
{
public:
    Context_14268bbf0();

    uint64_t m_header;                          // 0x0000 (not initialised here)
    FixedString_14268bbf0<0x50> m_string0;      // 0x0008
    FixedString_14268bbf0<0x38> m_string1;      // 0x0078
    FixedString_14268bbf0<0x130> m_string2;     // 0x00d0
    FixedString_14268bbf0<0x28> m_string3;      // 0x0220
    FixedVector_14268bbf0<0x3880> m_list0;      // 0x0268
    FixedString_14268bbf0<0xc8> m_string4;      // 0x3b08
    FixedVector_14268bbf0<0x298> m_list1;       // 0x3bf0
    FixedVector_14268bbf0<0x4f8> m_list2;       // 0x3ea8
    FixedVector_14268bbf0<8> m_list3;           // 0x43c0
};

Context_14268bbf0::Context_14268bbf0()
{
}
}   // namespace f4m_14268bbf0

// @f4 0x14268bd40
namespace f4m_14268bd40 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_14268bd40(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_14268bd40

// @f4 0x14268bd60
namespace f4m_14268bd60 {
// FUN_14268bd60: destructor of a bnet HTTP response/context container.
// src: reasoned from disassembly + PDB RTTI neighborhood (Context_14268bbf0 ctor).

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
struct _Elem_14268cd80;
void FUN_14268c8c0(HeapVector* self, _Elem_14268cd80* first, _Elem_14268cd80* last);
void DestroyRange_14268cd80(HeapVector* self, _Elem_14268cd80* first, _Elem_14268cd80* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DestroyRange_14268cd80(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    _Elem_14268cd80* first;
    _Elem_14268cd80* last;
    _Elem_14268cd80* limit;
};

struct Target
{
    ~Target();

    HeapVector heap;
    uint64_t count;
};

Target::~Target()
{
    _Elem_14268cd80* first = heap.first;
    _Elem_14268cd80* last = heap.last;
    if (first == last)
        FUN_14268c8c0(&heap, first, last);
    else
    {
        DestroyRange_14268cd80(&heap, first, last);
        heap.last = heap.first;
    }
    count = 0;
}
}   // namespace f4m_14268bd60

// @f4 0x14268bde0
namespace f4m_14268bde0 {

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
struct Element;
void FUN_14268c940(HeapVector* self);
void FUN_14268ce10(HeapVector* self, Element* first, Element* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            FUN_14268ce10(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Element* first;
    Element* last;
    Element* limit;
};

struct ObjList
{
    __forceinline ~ObjList()
    {
        Element* first = heap.first;
        Element* last = heap.last;
        if (first == last)
            FUN_14268c940(&heap);
        else
        {
            FUN_14268ce10(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void FUN_14268bde0(ObjList* self)
{
    self->~ObjList();
}

}   // namespace f4m_14268bde0

// @f4 0x14268be60
namespace f4m_14268be60 {
struct Member_14268be60 {
    ~Member_14268be60();   // 0x14260c2a0
};

struct Base_14268be60 {
    virtual ~Base_14268be60();   // 0x14260c030
};

struct HttpRequest_14268be60 : public Base_14268be60 {
    char unk08[0x215d0];
    Member_14268be60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268be60();
};

// src: PDB 1.10.155
HttpRequest_14268be60::~HttpRequest_14268be60() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268be60

// @f4 0x14268bec0
namespace f4m_14268bec0 {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void FUN_14268bec0();
};

// Clears the flag if it is set.
void Object::FUN_14268bec0()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_14268bec0

// @f4 0x14268bed0
namespace f4m_14268bed0 {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void FUN_14268bed0();
};

// Clears the flag if it is set.
void Object::FUN_14268bed0()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_14268bed0

// @f4 0x14268bee0
namespace f4m_14268bee0 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void FUN_14268bee0();
};

// Clears the flag if it is set.
void Object::FUN_14268bee0()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_14268bee0

// @f4 0x14268bef0
namespace f4m_14268bef0 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void FUN_14268bef0();
};

// Clears the flag if it is set.
void Object::FUN_14268bef0()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_14268bef0

// @f4 0x14268bf00
namespace f4m_14268bf00 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_14268cd80(void* apThis, void* apFirst, void* apLast);

void FUN_14268bf00(void** apThis)
{
	if (apThis[0])
	{
		FUN_14268cd80(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_14268bf00

// @f4 0x14268bf40
namespace f4m_14268bf40 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_14268ce10(void* apThis, void* apFirst, void* apLast);

void FUN_14268bf40(void** apThis)
{
	if (apThis[0])
	{
		FUN_14268ce10(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_14268bf40

// @f4 0x14268bf80
namespace f4m_14268bf80 {
extern void (*DAT_1465a34c0)(void*);

struct ScratchArray {
    void* data;
    size_t size;
    size_t capacity;

    void Release()
    {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct ScratchBuffers {
    ScratchArray primary;
    std::aligned_storage<0x30, 8>::type bufferState;
    ScratchArray secondary;
};

void FUN_14268bf80(ScratchBuffers* buffers)
{
    buffers->secondary.Release();
    buffers->primary.Release();
}
}   // namespace f4m_14268bf80

// @f4 0x14268bfd0
namespace f4m_14268bfd0 {
struct Member_14268bfd0 {
    ~Member_14268bfd0();   // 0x14260c2a0
};

struct Base_14268bfd0 {
    virtual ~Base_14268bfd0();   // 0x14260c030
};

struct HttpRequest_14268bfd0 : public Base_14268bfd0 {
    char unk08[0x215d0];
    Member_14268bfd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268bfd0();
};

// src: PDB 1.10.155
HttpRequest_14268bfd0::~HttpRequest_14268bfd0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268bfd0
