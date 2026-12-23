// src/f4staging/f4blk_142630000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <string.h>

// @f4 0x14263d000
namespace f4m_14263d000 {
// src: reasoned (Bethesda.net string template bnet::_impl::FixedString<500,...>, named in the RTTI of its siblings):
// copy constructor. Starts empty, then assigns the other string's text (heap vector or 499-character inline buffer).

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString;
}
}

typedef bnet::_impl::FixedString<500, true, true, bnet::_impl::StdAllocator<char> > FixedString500;

// Assigns count characters to the string (unbound member of the template).
void FUN_14263d5d0(FixedString500* self, const char* str, size_t count);

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString
    {
    public:
        FixedString(const FixedString& other);
        const char* c_str() const { return m_heap.capacity() != 0 ? m_heap.data() : m_local; }
        size_t length() const { return m_length; }

        std::vector<char, Alloc> m_heap;    // 00 used once the text no longer fits the inline buffer
        size_t m_length;                    // 18
        char m_local[N];                    // 20
    };

    template <>
    FixedString<500, true, true, StdAllocator<char> >::FixedString(const FixedString& other)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        FUN_14263d5d0(this, other.c_str(), other.length());
    }
}
}
}   // namespace f4m_14263d000

// @f4 0x14263d080
namespace f4m_14263d080 {
struct BufferFields
{
    char* pBegin;
    char* pEnd;
    char* pStorage;
    unsigned __int64 uiSize;
};

class BufferBase : public BufferFields
{
public:
    BufferBase()
    {
        memset(static_cast<BufferFields*>(this), 0, sizeof(BufferFields));
        acInline[0] = 0;
    }
    ~BufferBase();
    char acInline[0x1f8];
};

class Buffer : public BufferBase
{
public:
    Buffer(const Buffer& arOther)
    {
        pEnd = pBegin;
        FUN_14263d5d0(arOther.Data(), arOther.uiSize);
    }
    const char* Data() const
    {
        const char* p = pBegin;
        if (pStorage == p)
            p = acInline;
        return p;
    }
    void FUN_14263d5d0(const char* apData, unsigned __int64 auiSize);
};

class FUN_14263d080
{
public:
    FUN_14263d080(const FUN_14263d080& arOther);
    Buffer kBuffer;
    unsigned __int64 uiValue;
    bool bFlagA;
    bool bFlagB;
};

FUN_14263d080::FUN_14263d080(const FUN_14263d080& arOther)
    : kBuffer(arOther.kBuffer), uiValue(arOther.uiValue), bFlagA(arOther.bFlagA), bFlagB(arOther.bFlagB)
{
}
}   // namespace f4m_14263d080

// @f4 0x14263d340
namespace f4m_14263d340 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14263d340(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14263d340

// @f4 0x14263d370
namespace f4m_14263d370 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14263d370(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14263d370

// @f4 0x14263d3a0
namespace f4m_14263d3a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14263d3a0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14263d3a0

// @f4 0x14263d3d0
namespace f4m_14263d3d0 {
extern "C" {
    extern void* DAT_143054948;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263d3d0 {
    ~Member_14263d3d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263d3d0 {
    void* vftable;
    ~Base_14263d3d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263d3d0 : public Base_14263d3d0 {
    char unk08[0x215d0];
    Member_14263d3d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263d3d0();
};

// src: PDB 1.10.155
HttpRequest_14263d3d0::~HttpRequest_14263d3d0() {
    vftable = &DAT_143054948;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263d3d0

// @f4 0x14263d550
namespace f4m_14263d550 {
extern "C" {
    extern void* DAT_143054948;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263d550 {
    ~Member_14263d550() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263d550 {
    void* vftable;
    ~Base_14263d550() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263d550 : public Base_14263d550 {
    char unk08[0x215d0];
    Member_14263d550 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263d550() {
        vftable = &DAT_143054948;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263d550(HttpRequest_14263d550* p, unsigned int flags) {
    p->~HttpRequest_14263d550();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263d550

// @f4 0x14263d5d0
namespace f4m_14263d5d0 {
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
        return diff ? (diff - 1) : 499;
    }

    void FUN_14263d5d0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[500];
};

void FixedString::FUN_14263d5d0(const char* src, size_t count) {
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
}   // namespace f4m_14263d5d0

// @f4 0x14263db70
namespace f4m_14263db70 {
extern void* DAT_1438b8ce8;
extern "C" void* DAT_143056cf8[];

extern void FUN_14260aed0(void* self, int type, void* arg3, void* global, int count, uint64_t value, bool flag);
extern void FUN_14267e800(void* self);
extern void FUN_14267e8f0(void* self);
extern void FUN_14267eca0(void* self, void* target, bool enabled);
extern void FUN_14267e8d0(void* self, const char* contentType);
extern void FUN_142675f20(void* builder);
extern void FUN_142606a30(void* builder, const char* key, void* value);
extern void FUN_142676060(void* builder);

namespace bnet
{

class UgcRequestBase
{
public:
    UgcRequestBase(int type, void* arg3, void* global, int count, uint64_t value, bool flag)
    {
        FUN_14260aed0(this, type, arg3, global, count, value, flag);
    }
    ~UgcRequestBase();

    void* m_vtable;
    uint8_t m_baseData[0x215d0];
    uint64_t m_params;
};

class UgcNotificationAcknowledgeRequest : public UgcRequestBase
{
public:
    // src: RTTI 0x14263db70
    UgcNotificationAcknowledgeRequest(void* target, void* arg3, void* contentId, uint64_t value);
};

UgcNotificationAcknowledgeRequest::UgcNotificationAcknowledgeRequest(void* target, void* arg3, void* contentId, uint64_t value)
    : UgcRequestBase(6, arg3, DAT_1438b8ce8, 1, value, false)
{
    m_vtable = DAT_143056cf8;
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eca0(this, target, true);
    FUN_14267e8d0(this, "application/json");
    FUN_142675f20(&m_params);
    FUN_142606a30(&m_params, "content_id", contentId);
    FUN_142676060(&m_params);
}

}
}   // namespace f4m_14263db70

// @f4 0x14263dc40
namespace f4m_14263dc40 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263dc40 {
    ~Member_14263dc40() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263dc40 {
    void* vftable;
    ~Base_14263dc40() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263dc40 : public Base_14263dc40 {
    char unk08[0x215d0];
    Member_14263dc40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263dc40();
};

// src: PDB 1.10.155
HttpRequest_14263dc40::~HttpRequest_14263dc40() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263dc40

// @f4 0x14263dca0
namespace f4m_14263dca0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263dca0 {
    ~Member_14263dca0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263dca0 {
    void* vftable;
    ~Base_14263dca0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263dca0 : public Base_14263dca0 {
    char unk08[0x215d0];
    Member_14263dca0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263dca0() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263dca0(HttpRequest_14263dca0* p, unsigned int flags) {
    p->~HttpRequest_14263dca0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263dca0

// @f4 0x14263dd20
namespace f4m_14263dd20 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_14263dd20(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14263dd20

// @f4 0x14263ddc0
namespace f4m_14263ddc0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char DAT_143056de8[];
extern void* DAT_143056d78[];
void FUN_142627d20(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* FUN_14263ddc0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	FUN_142627d20(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, auiArg6, DAT_143056de8, auiArg7);
	apThis->pVtable = DAT_143056d78;
	return apThis;
}
}   // namespace f4m_14263ddc0

// @f4 0x14263de40
namespace f4m_14263de40 {
void FUN_142627f90(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14263de40(void* apArg1, int apArg2)
{
    FUN_142627f90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14263de40

// @f4 0x14263de70
namespace f4m_14263de70 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143056e88[];
void FUN_14260aed0(__int64, int, __int64, __int64, int, __int64, unsigned char);
void FUN_14267e800(__int64);
void FUN_14267e8d0(__int64, __int64);
void FUN_14267e8f0(__int64);
void FUN_14267eca0(__int64, __int64, unsigned char);

struct M0_14263de70_FUN_14260bd40 { __int64 d[1]; M0_14263de70_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { FUN_14260aed0((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14263de70_FUN_14260bd40(); };
struct C_14263de70 {
    M0_14263de70_FUN_14260bd40 m0;
    C_14263de70(__int64 value, __int64 arg2, __int64 arg3, int arg4, __int64 arg5);
};
C_14263de70::C_14263de70(__int64 value, __int64 arg2, __int64 arg3, int arg4, __int64 arg5)
    : m0(6, arg2, arg3, arg4, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143056e88;
    FUN_14267e800(self);
    FUN_14267e8f0(self);
    FUN_14267eca0(self, value, 1);
    FUN_14267e8d0(self, (__int64)DAT_1430501f8);
}
}   // namespace f4m_14263de70

// @f4 0x14263df00
namespace f4m_14263df00 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263df00 {
    ~Member_14263df00() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263df00 {
    void* vftable;
    ~Base_14263df00() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263df00 : public Base_14263df00 {
    char unk08[0x215d0];
    Member_14263df00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263df00();
};

// src: PDB 1.10.155
HttpRequest_14263df00::~HttpRequest_14263df00() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263df00

// @f4 0x14263df60
namespace f4m_14263df60 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263df60 {
    ~Member_14263df60() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263df60 {
    void* vftable;
    ~Base_14263df60() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263df60 : public Base_14263df60 {
    char unk08[0x215d0];
    Member_14263df60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263df60() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263df60(HttpRequest_14263df60* p, unsigned int flags) {
    p->~HttpRequest_14263df60();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263df60

// @f4 0x14263dfe0
namespace f4m_14263dfe0 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_14263dfe0(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14263dfe0
