// src/f4staging/f4blk_142690000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>
#include <vector>

// @f4 0x142693070
namespace f4m_142693070 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142693070;
void FUN_14260e0f0(SmallVec_142693070* self, size_t cap);
void FUN_142610640(SmallVec_142693070* self, const char* const* val);

struct SmallVec_142693070 {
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

struct CbSlot_142693070 {
    uint8_t unk00[0x18];
    ~CbSlot_142693070();
};

struct CbBase_142693070 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142693070 Clone() const;
};

struct Member215d8_142693070;
void FUN_142674c80(Member215d8_142693070* self);
struct Member215d8_142693070 {
    uint8_t unk00[0x1070];
    Member215d8_142693070() { FUN_142674c80(this); }
    ~Member215d8_142693070();
};

struct HttpRequestBase_142693070;
void FUN_14267e320(HttpRequestBase_142693070* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142693070 {
    virtual ~HttpRequestBase_142693070();
    uint8_t unk08[0x1158];
    SmallVec_142693070 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142693070(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142693ca0 { void AddUserAgentHeader(const void* globalInfo); };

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
namespace CMS { class Message; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142693070 {
public:
    Member215d8_142693070 m_215d8;
    CbSlot_142693070 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142693070& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142693070& cb, bool a7)
    : HttpRequestBase_142693070(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142693ca0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142693070

// @f4 0x142693240
namespace f4m_142693240 {
extern const char DAT_1430501f8[];
extern const char DAT_143069e70[];
extern const unsigned char DAT_14306a208[];
extern const char DAT_14306a298[];
extern const char DAT_14306a2a8[];
extern const char DAT_14306a2b8[];
extern const char DAT_14306a2c8[];

void FUN_14267e800(void*);
void FUN_14267e8f0(void*);
void FUN_14267e8d0(void*, const char*);
void FUN_142675f20(void*);
void FUN_14262df80(void*, const char*, int);
int FUN_14264bbd0(void*);
const char* FUN_1425acaf0(int);
void FUN_142606a30(void*, const char*, const char*);
void FUN_142676060(void*);

struct _FUN_142693070
{
    const unsigned char* vftable;
    char pad[0x215D0];
    char json[8];

    _FUN_142693070(int, void*, const char*, int, void*, char);
    ~_FUN_142693070();
};

struct CmsListMessagesRequest : _FUN_142693070
{
    CmsListMessagesRequest(void*, int, int, int, void*);  // src: PDB 1.10.155
};

CmsListMessagesRequest::CmsListMessagesRequest(void* info, int platform,
                                               int productId, int typeId,
                                               void* callback)
    : _FUN_142693070(15, info, DAT_143069e70, 1, callback, 0)
{
    vftable = DAT_14306a208;
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, DAT_1430501f8);
    char* j = &json[0];
    FUN_142675f20(j);
    FUN_14262df80(j, DAT_14306a298, productId);
    FUN_14262df80(j, DAT_14306a2a8, typeId);
    int cmsPlatform = 0;
    switch (platform) { case 3: cmsPlatform = 0; break; case 2: --platform; cmsPlatform = 0; break; case 1: --platform; cmsPlatform = 0; break; case 0: cmsPlatform = 0; break; default: cmsPlatform = 0; break; }
    FUN_14262df80(j, DAT_14306a2b8, cmsPlatform);
    const char* lang = FUN_1425acaf0(FUN_14264bbd0(info));
    FUN_142606a30(j, DAT_14306a2c8, lang);
    FUN_142676060(j);
}
}   // namespace f4m_142693240

// @f4 0x142693360
namespace f4m_142693360 {
extern void FUN_14263d5d0(void *, const char *, size_t);
extern void FUN_14263ebe0(void *, const char *, size_t);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {
public:
  typedef T value_type;
  typedef T *pointer;
  typedef const T *const_pointer;
  typedef T &reference;
  typedef const T &const_reference;
  typedef size_t size_type;
  typedef ptrdiff_t difference_type;
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  StdAllocator() {}
  template <class U> StdAllocator(const StdAllocator<U> &) {}
  T *allocate(size_t count);
  void deallocate(T *data, size_t count);
};
namespace _detail {
template <class Char, unsigned N, int Resize = 1, int Terminate = 1,
          class Alloc = StdAllocator<Char>>
class FixedString {
  std::vector<Char, Alloc> m_dynamicBuffer;
  size_t m_length;
  Char m_buffer[N];
  void Append(const char *, size_t);

public:
  FixedString(const FixedString &source) : m_length(0) {
    m_buffer[0] = 0;
    m_dynamicBuffer.clear();
    const size_t length = source.m_length;
    const Char *data = source.m_dynamicBuffer.capacity()
                           ? source.m_dynamicBuffer.data()
                           : source.m_buffer;
    Append(data, length);
  }
};
template <>
inline void FixedString<char, 500>::Append(const char *src, size_t count) {
  FUN_14263d5d0(this, src, count);
}
template <>
inline void FixedString<char, 33>::Append(const char *src, size_t count) {
  FUN_14263ebe0(this, src, count);
}
} // namespace _detail
template <unsigned N, int Grow = 1, int Terminate = 1,
          class Alloc = StdAllocator<char>>
class FixedString
    : public _detail::FixedString<char, N, Grow, Terminate, Alloc> {};
} // namespace _impl
using _impl::FixedString;
enum Language : unsigned;
namespace CMS {
enum TypeId : unsigned;
enum MessageId : unsigned;
class Message {
  TypeId m_typeId;
  MessageId m_messageId;
  Language m_language;
  FixedString<64> m_title;
  FixedString<500> m_content;
  FixedString<32> m_version;
  FixedString<33> m_creationDate;
  FixedString<64> m_author;
  FixedString<33> m_modificationDate;
  FixedString<64> m_lastEditor;
  FixedString<10> m_languageCode;

public:
  Message(const Message &other);
};
// src: PC_PDB_2019 0x142693360
Message::Message(const Message &other)
    : m_typeId(other.m_typeId), m_messageId(other.m_messageId),
      m_language(other.m_language), m_title(other.m_title),
      m_content(other.m_content), m_version(other.m_version),
      m_creationDate(other.m_creationDate), m_author(other.m_author),
      m_modificationDate(other.m_modificationDate),
      m_lastEditor(other.m_lastEditor), m_languageCode(other.m_languageCode) {}
} // namespace CMS
} // namespace bnet
}   // namespace f4m_142693360

// @f4 0x1426935f0
namespace f4m_1426935f0 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Small { uint64_t v; uint8_t f; void Init() { v = 0; f = 0; } };
// src: reasoned
struct Quad { uint64_t a, b, c, d; void Init() { a = 0; b = 0; c = 0; d = 0; } };
// src: reasoned
struct Triple { uint64_t a, b, c; void Init() { a = 0; b = 0; c = 0; } };
// src: reasoned
struct Head { uint64_t a; uint32_t b; void Init() { a = (uint64_t)-1; b = 0xf; } };
struct Holder {
    Head m0;
    RangeBuf m1;
    char pad2[0x38];
    RangeBuf m2;
    char pad3[0x1f0];
    RangeBuf m3;
    char pad4[0x18];
    RangeBuf m4;
    char pad5[0x20];
    RangeBuf m5;
    char pad6[0x38];
    RangeBuf m6;
    char pad7[0x20];
    RangeBuf m7;
    char pad8[0x38];
    RangeBuf m8;
};
Holder* FUN_1426935f0(Holder* self) {
    self->m0.Init();
    self->m1.Init();
    self->m2.Init();
    self->m3.Init();
    self->m4.Init();
    self->m5.Init();
    self->m6.Init();
    self->m7.Init();
    self->m8.Init();
    return self;
}
}   // namespace f4m_1426935f0

// @f4 0x142693770
namespace f4m_142693770 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_142693770(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_142693770

// @f4 0x1426937c0
namespace f4m_1426937c0 {
extern "C" void FUN_142694930(void* self);
extern "C" void FUN_142693960(void* self);
extern "C" void* DAT_1465a34c0;

struct Cls_1426937c0 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* unk10;
};

extern "C" void FUN_1426937c0(Cls_1426937c0* self)
{
    FUN_142694930(self);
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    FUN_142693960(rbx);
                }
                rbx += 0x448;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1426937c0

// @f4 0x142693830
namespace f4m_142693830 {
extern "C" {
    extern void* DAT_14306a188;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142693830 {
    ~Member_142693830() {
        FUN_14260c2a0(this);
    }
};

struct Base_142693830 {
    void* vftable;
    ~Base_142693830() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142693830 : public Base_142693830 {
    char unk08[0x215d0];
    Member_142693830 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142693830();
};

// src: PDB 1.10.155
HttpRequest_142693830::~HttpRequest_142693830() {
    vftable = &DAT_14306a188;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142693830

// @f4 0x142693890
namespace f4m_142693890 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142693890 {
    uint64_t raw[0x448 / 8];
};

struct Vec_142693890 {
    Elem_142693890* first;
    Elem_142693890* last;
    Elem_142693890* end;

    void FUN_142693890();
};

void FUN_142693960(Elem_142693890* p);

// src: reasoned name (destroy and free element range)
void Vec_142693890::FUN_142693890() {
    Elem_142693890* p = first;
    if (p) {
        for (Elem_142693890* q = last; p != q; ++p) {
            if (p) {
                FUN_142693960(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142693890

// @f4 0x142693900
namespace f4m_142693900 {
extern "C" {
    extern void* DAT_14306a188;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142693900 {
    ~Member_142693900() {
        FUN_14260c2a0(this);
    }
};

struct Base_142693900 {
    void* vftable;
    ~Base_142693900() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142693900 : public Base_142693900 {
    char unk08[0x215d0];
    Member_142693900 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142693900();
};

// src: PDB 1.10.155
HttpRequest_142693900::~HttpRequest_142693900() {
    vftable = &DAT_14306a188;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142693900

// @f4 0x142693960
namespace f4m_142693960 {
extern void (*DAT_1465a34c0)(void*);

struct Holder_142693960 {
    uint8_t unk00[0x10];
    void* block10;   
    void* block18;
    void* block20;
    uint8_t unk28[0x48];
    void* block70;   
    void* block78;
    void* block80;
    uint8_t unk88[0x200];
    void* block288;  
    void* block290;
    void* block298;
    uint8_t unk2a0[0x28];
    void* block2c8;  
    void* block2d0;
    void* block2d8;
    uint8_t unk2e0[0x30];
    void* block310;  
    void* block318;
    void* block320;
    uint8_t unk328[0x48];
    void* block370;  
    void* block378;
    void* block380;
    uint8_t unk388[0x30];
    void* block3b8;  
    void* block3c0;
    void* block3c8;
    uint8_t unk3d0[0x48];
    void* block418;  
    void* block420;
    void* block428;
};

void FUN_142693960(Holder_142693960* holder)
{
    if (holder->block418) {
        DAT_1465a34c0(holder->block418);
        holder->block418 = 0;
        holder->block420 = 0;
        holder->block428 = 0;
    }
    if (holder->block3b8) {
        DAT_1465a34c0(holder->block3b8);
        holder->block3b8 = 0;
        holder->block3c0 = 0;
        holder->block3c8 = 0;
    }
    if (holder->block370) {
        DAT_1465a34c0(holder->block370);
        holder->block370 = 0;
        holder->block378 = 0;
        holder->block380 = 0;
    }
    if (holder->block310) {
        DAT_1465a34c0(holder->block310);
        holder->block310 = 0;
        holder->block318 = 0;
        holder->block320 = 0;
    }
    if (holder->block2c8) {
        DAT_1465a34c0(holder->block2c8);
        holder->block2c8 = 0;
        holder->block2d0 = 0;
        holder->block2d8 = 0;
    }
    if (holder->block288) {
        DAT_1465a34c0(holder->block288);
        holder->block288 = 0;
        holder->block290 = 0;
        holder->block298 = 0;
    }
    if (holder->block70) {
        DAT_1465a34c0(holder->block70);
        holder->block70 = 0;
        holder->block78 = 0;
        holder->block80 = 0;
    }
    if (holder->block10) {
        DAT_1465a34c0(holder->block10);
        holder->block10 = 0;
        holder->block18 = 0;
        holder->block20 = 0;
    }
}
}   // namespace f4m_142693960

// @f4 0x142693b40
namespace f4m_142693b40 {
void FUN_1426937c0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142693b40(void* apArg1, int apArg2)
{
    FUN_1426937c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142693b40

// @f4 0x142693b70
namespace f4m_142693b70 {
extern "C" {
    extern void* DAT_14306a188;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142693b70 {
    ~Member_142693b70() {
        FUN_14260c2a0(this);
    }
};

struct Base_142693b70 {
    void* vftable;
    ~Base_142693b70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142693b70 : public Base_142693b70 {
    char unk08[0x215d0];
    Member_142693b70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142693b70() {
        vftable = &DAT_14306a188;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142693b70(HttpRequest_142693b70* p, unsigned int flags) {
    p->~HttpRequest_142693b70();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142693b70

// @f4 0x142693bf0
namespace f4m_142693bf0 {
extern "C" {
    extern void* DAT_14306a188;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142693bf0 {
    ~Member_142693bf0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142693bf0 {
    void* vftable;
    ~Base_142693bf0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142693bf0 : public Base_142693bf0 {
    char unk08[0x215d0];
    Member_142693bf0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142693bf0() {
        vftable = &DAT_14306a188;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142693bf0(HttpRequest_142693bf0* p, unsigned int flags) {
    p->~HttpRequest_142693bf0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142693bf0

// @f4 0x142693c70
namespace f4m_142693c70 {
void FUN_142693960(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142693c70(void* apArg1, int apArg2)
{
    FUN_142693960(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142693c70

// @f4 0x142693f80
namespace f4m_142693f80 {
// A 0x448-byte element; FUN_142693960 is its per-element operation.
struct Element142693f80 {
    char data[0x448];
};
void FUN_142693960(Element142693f80* element);

struct ElementSet142693f80 {
    char pad00[0x18];
    uint64_t count;               // 18
    Element142693f80 elements[1]; // 20

    void FUN_142693f80();
};

// Apply FUN_142693960 to every element.
void ElementSet142693f80::FUN_142693f80()
{
    for (uint64_t i = 0; i < count; ++i)
    {
        FUN_142693960(&elements[i]);
    }
}
}   // namespace f4m_142693f80

// @f4 0x142693fd0
namespace f4m_142693fd0 {
// A vector of pointers, laid out and behaving as the standard vector of this compiler's library; its two growing
// functions are out of line in the game.
struct PointerVector {
    void FUN_142626b60(size_t count);
    void FUN_142626cf0(size_t count);

    size_t capacity() const { return end - first; }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(void*); }
    bool Inside(void* const* item) const { return item < last && first <= item; }

    void reserve(size_t count)
    {
        if (capacity() < count) {
            if (max_size() < count) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142626b60(count);
        }
    }

    void push_back(void* const& value)
    {
        if (Inside(&value)) {
            size_t index = &value - first;
            if (last == end) {
                FUN_142626cf0(1);
            }
            new (last) void*(first[index]);
            ++last;
        } else {
            if (last == end) {
                FUN_142626cf0(1);
            }
            new (last) void*(value);
            ++last;
        }
    }

    void** first;
    void** last;
    void** end;
};

// A list that keeps its first pointers inside itself and can move them into a vector.
struct SmallPointerList {
    void FUN_142693fd0(size_t capacity);

    PointerVector vector;
    size_t inlineCount;
    void* inlineItems[1];  // the first of the inline pointers; how many there is room for is not known
};

// Moves to vector storage: reserves room for the given number of pointers and appends the inline ones.
void SmallPointerList::FUN_142693fd0(size_t capacity)
{
    vector.reserve(capacity);
    for (size_t i = 0; i < inlineCount; ++i) {
        vector.push_back(inlineItems[i]);
    }
}
}   // namespace f4m_142693fd0
