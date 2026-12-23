// src/f4staging/f4blk_142650000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426500f0
namespace f4m_1426500f0 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425bdb50
{
public:
    FUN_1425bdb50() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~FUN_1425bdb50();

    TextStorage storage;
    uint64_t length;
    char local[1024];
};
typedef FUN_1425bdb50 FixedString1024;

namespace bnet
{
class JsonSubString
{
public:
    void FUN_14264fa50(FixedString1024& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426500f0
template <>
FixedString1024 bnet::JsonSubString::str<FixedString1024>() const
{
    FixedString1024 result;
    FUN_14264fa50(result);
    return result;
}
}   // namespace f4m_1426500f0

// @f4 0x142650140
namespace f4m_142650140 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1100, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425df2a0
{
public:
    FUN_1425df2a0() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~FUN_1425df2a0();

    TextStorage storage;
    uint64_t length;
    char local[1100];
};
typedef FUN_1425df2a0 FixedString1100;

namespace bnet
{
class JsonSubString
{
public:
    void FUN_14264fb00(FixedString1100& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x142650140
template <>
FixedString1100 bnet::JsonSubString::str<FixedString1100>() const
{
    FixedString1100 result;
    FUN_14264fb00(result);
    return result;
}
}   // namespace f4m_142650140

// @f4 0x142650190
namespace f4m_142650190 {
void FUN_1426501b0(void* apThis);

void* FUN_142650190(void* apThis)
{
	FUN_1426501b0(apThis);
	return apThis;
}
}   // namespace f4m_142650190

// @f4 0x1426501b0
namespace f4m_1426501b0 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void FUN_142650980(void* self, const char* s, size_t n);

struct FixedString_1426501b0 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426501b0(FixedString_1426501b0&& other);
};

FixedString_1426501b0::FixedString_1426501b0(FixedString_1426501b0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_142650980(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426501b0

// @f4 0x142650240
namespace f4m_142650240 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142650240;
void FUN_14260e0f0(SmallVec_142650240* self, size_t cap);
void FUN_142610640(SmallVec_142650240* self, const char* const* val);

struct SmallVec_142650240 {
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

struct CbSlot_142650240 {
    uint8_t unk00[0x18];
    ~CbSlot_142650240();
};

struct CbBase_142650240 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142650240 Clone() const;
};

struct Member215d8_142650240;
void FUN_142674c80(Member215d8_142650240* self);
struct Member215d8_142650240 {
    uint8_t unk00[0x1070];
    Member215d8_142650240() { FUN_142674c80(this); }
    ~Member215d8_142650240();
};

struct HttpRequestBase_142650240;
void FUN_14267e320(HttpRequestBase_142650240* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142650240 {
    virtual ~HttpRequestBase_142650240();
    uint8_t unk08[0x1158];
    SmallVec_142650240 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142650240(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426508a0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class AccountLinkingResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_142650240 {
public:
    Member215d8_142650240 m_215d8;
    CbSlot_142650240 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142650240& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142650240& cb, bool a7)
    : HttpRequestBase_142650240(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426508a0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142650240

// @f4 0x142650350
namespace f4m_142650350 {
struct Codec {
    void FUN_1426501b0(void* source, uint32_t kind);
    Codec* FUN_142650350(void* source, uint32_t kind);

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
    uint32_t mode;
};

// Sets the object up through the shared step, then picks its mode from the kind code: 0x4F4C gives 5, 0x4F4D gives
// 4, 0x4F4E gives 3 and anything else 0. Returns the object.
Codec* Codec::FUN_142650350(void* source, uint32_t kind)
{
    FUN_1426501b0(source, kind);
    switch (kind) {
    case 0x4F4C:
        mode = 5;
        break;
    case 0x4F4D:
        mode = 4;
        break;
    case 0x4F4E:
        mode = 3;
        break;
    default:
        mode = 0;
        break;
    }
    return this;
}
}   // namespace f4m_142650350

// @f4 0x1426503e0
namespace f4m_1426503e0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x470];
	unsigned int u470;
};

struct Object
{
	char pad00[0x470];
	unsigned int u470;
};

void FUN_1426501b0();

Object* FUN_1426503e0(Object* apThis, Arg1* apArg1)
{
	FUN_1426501b0();
	apThis->u470 = apArg1->u470;
	return apThis;
}
}   // namespace f4m_1426503e0

// @f4 0x142650580
namespace f4m_142650580 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);
    ~FixedString();
    void* buf[0x80];
};
}}}

typedef bnet::_impl::_detail::FixedString<char, 1024, 1, 1, bnet::_impl::StdAllocator<char> > Str;

struct Base_FUN_1426501b0
{
    Base_FUN_1426501b0(const Base_FUN_1426501b0& o);
    ~Base_FUN_1426501b0();
    char pad[0x470];
};

struct MsgHeader_142650580 : Base_FUN_1426501b0
{
    uint32_t value;
};

struct Msg_142650580 : MsgHeader_142650580
{
    Msg_142650580(const Msg_142650580& other, Str&& s);
    Str str;
};

Msg_142650580::Msg_142650580(const Msg_142650580& other, Str&& s)
    : MsgHeader_142650580(other), str((Str&&)s)
{
}
}   // namespace f4m_142650580

// @f4 0x1426505e0
namespace f4m_1426505e0 {
extern "C" {
    extern void* DAT_143059d58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426505e0 {
    ~Member_1426505e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426505e0 {
    void* vftable;
    ~Base_1426505e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426505e0 : public Base_1426505e0 {
    char unk08[0x215d0];
    Member_1426505e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426505e0();
};

// src: PDB 1.10.155
HttpRequest_1426505e0::~HttpRequest_1426505e0() {
    vftable = &DAT_143059d58;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426505e0

// @f4 0x142650640
namespace f4m_142650640 {
extern "C" {
    extern void* DAT_143059d58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142650640 {
    ~Member_142650640() {
        FUN_14260c2a0(this);
    }
};

struct Base_142650640 {
    void* vftable;
    ~Base_142650640() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142650640 : public Base_142650640 {
    char unk08[0x215d0];
    Member_142650640 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142650640();
};

// src: PDB 1.10.155
HttpRequest_142650640::~HttpRequest_142650640() {
    vftable = &DAT_143059d58;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142650640

// @f4 0x1426506a0
namespace f4m_1426506a0 {
extern void (*DAT_1465a34c0)(void* allocation);

struct Buffer
{
    void* begin;
    void* end;
    void* capacityEnd;

    ~Buffer()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct WorkBuffers
{
    Buffer primary;
    Buffer& SecondaryBuffer()
    {
        const size_t secondaryBufferOffset = 0x478;
        return *reinterpret_cast<Buffer*>(reinterpret_cast<char*>(this) + secondaryBufferOffset);
    }

    void FUN_1426506a0();
};

void WorkBuffers::FUN_1426506a0()
{
    SecondaryBuffer().Buffer::~Buffer();
    primary.Buffer::~Buffer();
}
}   // namespace f4m_1426506a0

// @f4 0x142650720
namespace f4m_142650720 {
extern "C" {
    extern void* DAT_143059d58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142650720 {
    ~Member_142650720() {
        FUN_14260c2a0(this);
    }
};

struct Base_142650720 {
    void* vftable;
    ~Base_142650720() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142650720 : public Base_142650720 {
    char unk08[0x215d0];
    Member_142650720 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142650720() {
        vftable = &DAT_143059d58;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142650720(HttpRequest_142650720* p, unsigned int flags) {
    p->~HttpRequest_142650720();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142650720

// @f4 0x1426507a0
namespace f4m_1426507a0 {
extern "C" {
    extern void* DAT_143059d58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426507a0 {
    ~Member_1426507a0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426507a0 {
    void* vftable;
    ~Base_1426507a0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426507a0 : public Base_1426507a0 {
    char unk08[0x215d0];
    Member_1426507a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426507a0() {
        vftable = &DAT_143059d58;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426507a0(HttpRequest_1426507a0* p, unsigned int flags) {
    p->~HttpRequest_1426507a0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426507a0

// @f4 0x142650820
namespace f4m_142650820 {
extern void (*DAT_1465a34c0)(void* allocation);
void FUN_140003110(void* allocation);

struct Buffer
{
    void* storage;
    size_t size;
    size_t capacity;

    void Release()
    {
        if (storage)
        {
            DAT_1465a34c0(storage);
            storage = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Workspace
{
    Buffer primary;
    uint8_t workspaceState[0x460];
    Buffer scratch;

    Workspace* FUN_142650820(uint32_t deletionFlags);
};

Workspace* Workspace::FUN_142650820(uint32_t deletionFlags)
{
    scratch.Release();
    primary.Release();
    if (deletionFlags & 1)
        FUN_140003110(this);
    return this;
}
}   // namespace f4m_142650820

// @f4 0x142650980
namespace f4m_142650980 {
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
        return diff ? (diff - 1) : 1099;
    }

    void FUN_142650980(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1100];
};

void FixedString::FUN_142650980(const char* src, size_t count) {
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
}   // namespace f4m_142650980

// @f4 0x142650e40
namespace f4m_142650e40 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142650e40();
};

void* DataContainer::FUN_142650e40()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142650e40

// @f4 0x142650e60
namespace f4m_142650e60 {
const char* FUN_14267f480(void* a, int b, int c);

extern const char DAT_143059ea8[];
extern const char DAT_143059ef0[];
extern const char DAT_143059f60[];
extern const char DAT_143059fb0[];

struct SubData_142650e60
{
    uint8_t body[0x258];
};

struct DataOwner_142650e60
{
    uint8_t pad0[0x22648];
    SubData_142650e60* sub;
};

const char* FUN_142650e60(DataOwner_142650e60* self, int a, int b, int c)
{
    bool is19c = false;
    switch (a)
    {
    case 0x190:
        return DAT_143059ea8;
    case 0x191:
        return DAT_143059ef0;
    case 0x199:
        return DAT_143059f60;
    case 0x19c:
        is19c = true;
        break;
    }
    if (is19c)
        return DAT_143059fb0;
    if (self->sub != 0)
        return (const char*)(self->sub->body + 0x258);
    return (const char*)FUN_14267f480(self, a, b);
}
}   // namespace f4m_142650e60

// @f4 0x142650ec0
namespace f4m_142650ec0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142650ec0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142650ec0

// @f4 0x142650ee0
namespace f4m_142650ee0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142650ee0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142650ee0

// @f4 0x142650ef0
namespace f4m_142650ef0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142650ef0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142650ef0

// @f4 0x142650f00
namespace f4m_142650f00 {
struct Object_142650f00
{
    char pad[0x10];
    char* current;      // 0x10
    char pad2[8];
    char* limit;        // 0x20
    char pad3[8];
    char fallback[1];   // 0x30
};

char* FUN_142650f00(Object_142650f00* self)
{
    char* result = self->current;
    if (self->limit == result) {
        result = self->fallback;
    }
    return result;
}
}   // namespace f4m_142650f00

// @f4 0x142650f10
namespace f4m_142650f10 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142650f10(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142650f10

// @f4 0x142650f20
namespace f4m_142650f20 {
int32_t FUN_142650f20(uint32_t messageCode)
{
    switch (messageCode)
    {
    case 0x4f4c: return 5;
    case 0x4f4d: return 4;
    case 0x4f4e: return 3;
    default: return 0;
    }
}
}   // namespace f4m_142650f20

// @f4 0x142650f50
namespace f4m_142650f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142650f50(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142650f50

// @f4 0x142650f60
namespace f4m_142650f60 {
void FUN_14260caf0(void* apArg1);

void FUN_142650f60(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142650f60

// @f4 0x142650f90
namespace f4m_142650f90 {
struct Writer_142650f90
{
    void FUN_142675f20() throw();
    void FUN_142675d90(const char* name) throw();
    void FUN_142606a30(const char* name, void* value) throw();
    void FUN_142676060() throw();
};

struct Owner_142650f90
{
    char pad[0x215d8];
    Writer_142650f90 writer;    // 0x215d8

    void FUN_142650f90(void* token);
};

void Owner_142650f90::FUN_142650f90(void* token)
{
    writer.FUN_142675f20();
    writer.FUN_142675d90("payload");
    writer.FUN_142606a30("token", token);
    writer.FUN_142676060();
    writer.FUN_142676060();
}
}   // namespace f4m_142650f90
