// src/f4staging/f4blk_142600000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <algorithm>

// @f4 0x14260c030
namespace f4m_14260c030 {
extern const unsigned char DAT_143050188[];

typedef void (*Deallocator)(void*);
extern Deallocator DAT_1465a34c0;

extern "C" void FUN_14267d240(void*);
extern "C" void FUN_14260bba0(void*);
extern "C" void FUN_14267d1d0(void*);

struct Buffer
{
    void* begin;
    void* end;
    void* capacity;
};

struct BoolGuard
{
    bool flag;
    ~BoolGuard()
    {
        if (flag)
            flag = false;
    }
};

struct OwnedBuffer
{
    Buffer data;
    char pad[0xa0 - 0x18];
    bool flag;

    ~OwnedBuffer()
    {
        if (flag)
        {
            void* value = data.begin;
            if (value != nullptr)
            {
                DAT_1465a34c0(value);
                data.begin = nullptr;
                data.end = nullptr;
                data.capacity = nullptr;
            }
            flag = false;
        }
    }
};

struct Connection
{
    char storage[0x28];
    ~Connection()
    {
        FUN_14267d1d0(this);
    }
};

struct TailBuffer
{
    Buffer data;
    void* reserved;
};

struct HttpRequestLayout
{
    const unsigned char* vftable;
    char pad008[0x00c - 0x008];
    BoolGuard flagC;
    char pad00d[0x010 - 0x00d];
    OwnedBuffer owned10;
    char pad0b8[0x0c0 - 0x0b8];
    OwnedBuffer ownedC0;
    char pad168[0x178 - 0x168];
    Connection connection;
    Buffer owned1A0;
    char pad1b8[0x1160 - 0x1b8];
    TailBuffer tail;
    char pad1180[0x1198 - 0x1180];
    char headers[0x40];

    ~HttpRequestLayout();
};

// src: PDB 1.10.155 bnet::BaseHttpRequest::~BaseHttpRequest
HttpRequestLayout::~HttpRequestLayout()
{
    vftable = DAT_143050188;
    FUN_14267d240(&connection);
    __nop();
    FUN_14260bba0(headers);
    __nop();

    void* tailValue = tail.data.begin;
    if (tailValue != tail.data.end)
        tail.data.end = tailValue;
    tail.reserved = nullptr;
    if (tailValue != nullptr)
    {
        DAT_1465a34c0(tailValue);
        tail.data.begin = nullptr;
        tail.data.end = nullptr;
        tail.data.capacity = nullptr;
    }

    void* extraValue = owned1A0.begin;
    if (extraValue != nullptr)
    {
        DAT_1465a34c0(extraValue);
        owned1A0.begin = nullptr;
        owned1A0.end = nullptr;
        owned1A0.capacity = nullptr;
    }
}
}   // namespace f4m_14260c030

// @f4 0x14260c170
namespace f4m_14260c170 {
namespace bnet_std { struct void_t; }
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();
        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
        char pad2[0x22668 - 0x22658];
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    class HttpRequestOwner_FUN_14260c210 : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >
    {
    public:
        void FUN_14260c170();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_FUN_14260c210::FUN_14260c170()
    {
        if (extraBegin)
        {
            DAT_1465a34c0(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace f4m_14260c170

// @f4 0x14260c210
namespace f4m_14260c210 {
namespace bnet_std { struct void_t; }
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();
        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
        char pad2[0x22668 - 0x22658];
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    class HttpRequestOwner_FUN_14260c210 : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >
    {
    public:
        void FUN_14260c210();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_FUN_14260c210::FUN_14260c210()
    {
        if (extraBegin)
        {
            DAT_1465a34c0(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace f4m_14260c210

// @f4 0x14260c2a0
namespace f4m_14260c2a0 {
// src: PC_PDB_2019 0x14260c2a0
// Releases the two owned heap blocks of the request payload and empties them.

typedef void (*Deallocator)(void*);
extern "C" Deallocator DAT_1465a34c0;

struct HeapArray {
    void* data;
    void* finish;
    void* limit;
};

struct InlineBuffer {
    void* data;
    void* finish;
    void* limit;
    void* scratch;
};

struct RequestData {
    HeapArray head;
    uint8_t gap[0x1020 - sizeof(HeapArray)];
    InlineBuffer tail;
};

extern "C" void FUN_14260c2a0(RequestData* self)
{
    try {
        void* p = self->tail.data;
        if (p != self->tail.finish)
            self->tail.finish = p;
        self->tail.scratch = nullptr;
        if (p) {
            DAT_1465a34c0(p);
            self->tail.data = nullptr;
            self->tail.finish = nullptr;
            self->tail.limit = nullptr;
        }
        p = self->head.data;
        if (p) {
            DAT_1465a34c0(p);
            self->head.data = nullptr;
            self->head.finish = nullptr;
            self->head.limit = nullptr;
        }
    } catch (...) {
        DAT_1465a34c0(self);
    }
}
}   // namespace f4m_14260c2a0

// @f4 0x14260c320
namespace f4m_14260c320 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260c320(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260c320

// @f4 0x14260c350
namespace f4m_14260c350 {
struct FixedString48;
void FUN_14260cfb0(FixedString48*,const wchar_t*,size_t);
void FUN_14260c570(void*, void*);

// Wide string with heap range plus a small inline buffer
struct WideString_14260c350 {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString_14260c350* FUN_14260c350(WideString_14260c350* self, WideString_14260c350* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        FUN_14260c570(self, other);
        self->m_length = other->m_length;
    } else {
        FUN_14260cfb0((FixedString48*)self, other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace f4m_14260c350

// @f4 0x14260c3c0
namespace f4m_14260c3c0 {
struct FixedString4048;
void FUN_14260d230(FixedString4048*,const wchar_t*,size_t);
void FUN_14260c570(void*, void*);

// Wide string with heap range plus a large inline buffer
struct WideString_14260c3c0 {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString_14260c3c0* FUN_14260c3c0(WideString_14260c3c0* self, WideString_14260c3c0* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        FUN_14260c570(self, other);
        self->m_length = other->m_length;
    } else {
        FUN_14260d230((FixedString4048*)self, other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace f4m_14260c3c0

// @f4 0x14260c430
namespace f4m_14260c430 {
void FUN_14260c350(void* apThis);

void* FUN_14260c430(void* apThis)
{
	FUN_14260c350(apThis);
	return apThis;
}
}   // namespace f4m_14260c430

// @f4 0x14260c450
namespace f4m_14260c450 {
__int64 FUN_14259b740(const void* apString);
void FUN_14260edc0(void* apThis, const void* apString, __int64 aiLength);

void* FUN_14260c450(void* apThis, const void* apString)
{
	FUN_14260edc0(apThis, apString, FUN_14259b740(apString) + 1);
	return apThis;
}
}   // namespace f4m_14260c450

// @f4 0x14260c490
namespace f4m_14260c490 {
__int64 FUN_14259b740(const void* apString);
void FUN_14260efa0(void* apThis, const void* apString, __int64 aiLength);

void* FUN_14260c490(void* apThis, const void* apString)
{
	FUN_14260efa0(apThis, apString, FUN_14259b740(apString) + 1);
	return apThis;
}
}   // namespace f4m_14260c490

// @f4 0x14260c4d0
namespace f4m_14260c4d0 {
void FUN_14260c3c0(void* apThis);

void* FUN_14260c4d0(void* apThis)
{
	FUN_14260c3c0(apThis);
	return apThis;
}
}   // namespace f4m_14260c4d0

// @f4 0x14260c4f0
namespace f4m_14260c4f0 {
// Buffer object that is moved from another one by the out-of-line helper.
struct MovableBuffer
{
    void FUN_14260c350(MovableBuffer& source);
    MovableBuffer* FUN_14260c4f0(MovableBuffer& source);
};

// Moves source into this object and returns this object.
MovableBuffer* MovableBuffer::FUN_14260c4f0(MovableBuffer& source)
{
    FUN_14260c350(source);
    return this;
}
}   // namespace f4m_14260c4f0

// @f4 0x14260c510
namespace f4m_14260c510 {
struct String_14260c510
{
};

size_t FUN_14259b740(const char* s);
void FUN_14260edc0(String_14260c510* self, const char* s, size_t n);

String_14260c510* FUN_14260c510(String_14260c510* self, const char* s)
{
    FUN_14260edc0(self, s, FUN_14259b740(s) + 1);
    return self;
}
}   // namespace f4m_14260c510

// @f4 0x14260c550
namespace f4m_14260c550 {
void FUN_14260c3c0(void* apThis);

void* FUN_14260c550(void* apThis)
{
	FUN_14260c3c0(apThis);
	return apThis;
}
}   // namespace f4m_14260c550

// @f4 0x14260c570
namespace f4m_14260c570 {
struct Buffer
{
    void* data;
    void* end;
    void* capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

Buffer* FUN_14260c570(Buffer* object, Buffer* source)
{
    if (object != source)
    {
        void* data = object->data;
        if (data != NULL)
        {
            DAT_1465a34c0(data);
            object->data = NULL;
            object->end = NULL;
            object->capacity = NULL;
        }
        object->data = source->data;
        object->end = source->end;
        object->capacity = source->capacity;
        source->data = NULL;
        source->end = NULL;
        source->capacity = NULL;
    }
    return object;
}
}   // namespace f4m_14260c570

// @f4 0x14260c700
namespace f4m_14260c700 {
void FUN_14260d1c0(void* apThis);

void* FUN_14260c700(void* apThis)
{
	FUN_14260d1c0(apThis);
	return apThis;
}
}   // namespace f4m_14260c700

// @f4 0x14260c740
namespace f4m_14260c740 {
void FUN_140003110(void *object);

extern void *DAT_143038348;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_14260c740(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_143038348;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_14260c740

// @f4 0x14260c770
namespace f4m_14260c770 {
struct DispatchReleaser14260c770 { const void* dispatch; };
extern const char DAT_143038348[];
void FUN_140003110(DispatchReleaser14260c770* self);

DispatchReleaser14260c770* FUN_14260c770(DispatchReleaser14260c770* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14260c770

// @f4 0x14260c7a0
namespace f4m_14260c7a0 {
struct DispatchReleaser14260c7a0 { const void* dispatch; };
extern const char DAT_143038348[];
void FUN_140003110(DispatchReleaser14260c7a0* self);

DispatchReleaser14260c7a0* FUN_14260c7a0(DispatchReleaser14260c7a0* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14260c7a0

// @f4 0x14260c7d0
namespace f4m_14260c7d0 {
uint64_t FUN_140003110(uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);

uint64_t FUN_14260c7d0(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x80);
    if (!(value181 == 0)) {
        DAT_1465a34c0(value181);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    }
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value611 == 0)) {
        DAT_1465a34c0(value611);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_14260c7d0

// @f4 0x14260c850
namespace f4m_14260c850 {
// bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> > scalar deleting destructor
// (vtable slot 0, class name from RTTI): releases the callback context, destroys the response member and the
// bnet::BaseHttpRequest base, then frees the object when asked to.

extern const void* const DAT_143050228[];   // HttpRequest<Callback<void_t, HttpResponseInfo>> vtable

void FUN_14260c030(void* request);   // bnet::BaseHttpRequest::~BaseHttpRequest
void FUN_14260c2a0(void* member);    // destructor of the member at +0x215d8

// src: PC_PDB_2019 (operator delete)
void FreeDefaultAlignedAllocation(void* apMemory);

// bnet::BaseHttpRequest (destroyed out of line)
struct BaseHttpRequestPart
{
    ~BaseHttpRequestPart() { FUN_14260c030(this); }

    const void* const* vftable;   // 00
};

// the member at +0x215d8 (destroyed out of line)
struct HttpRequestResponsePart
{
    ~HttpRequestResponsePart() { FUN_14260c2a0(this); }

    char m_unk00[0x8];
};

// bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >
struct VoidHttpRequest : BaseHttpRequestPart
{
    ~VoidHttpRequest()
    {
        vftable = DAT_143050228;
        if (pfnReleaseContext)
            pfnReleaseContext(pContext);
        pContext = 0;
    }

    void* FUN_14260c850(unsigned int auiFlags);

    char m_unk00008[0x215d0];
    HttpRequestResponsePart response;    // 215d8
    char m_unk215e0[0x1068];
    void* pContext;                      // 22648
    void (*pfnReleaseContext)(void*);    // 22650
};

void* VoidHttpRequest::FUN_14260c850(unsigned int auiFlags)
{
    this->~VoidHttpRequest();
    if (auiFlags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_14260c850

// @f4 0x14260c8d0
namespace f4m_14260c8d0 {
void FUN_14260c030(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14260c8d0(void* apArg1, int apArg2)
{
    FUN_14260c030(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14260c8d0

// @f4 0x14260c900
namespace f4m_14260c900 {
void FUN_14260c170(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14260c900(void* apArg1, int apArg2)
{
    FUN_14260c170(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14260c900

// @f4 0x14260c930
namespace f4m_14260c930 {
void FUN_14260c210(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14260c930(void* apArg1, int apArg2)
{
    FUN_14260c210(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14260c930

// @f4 0x14260c960
namespace f4m_14260c960 {
void FUN_14260c210(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14260c960(void* apArg1, int apArg2)
{
    FUN_14260c210(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14260c960

// @f4 0x14260c9a0
namespace f4m_14260c9a0 {
struct SmallVec_14260c9a0 {
    uint64_t* first;
    uint64_t* last;
    uint64_t* end;
    uint64_t count;
    uint64_t inlineSlots[3];
};

void FUN_14260e0f0(SmallVec_14260c9a0* v, uint64_t n);
void FUN_142610640(SmallVec_14260c9a0* v, uint64_t* value);

struct Owner_14260c9a0 {
    char pad[0x1160];
    SmallVec_14260c9a0 vec;
    void FUN_14260c9a0(uint64_t value);
};

void Owner_14260c9a0::FUN_14260c9a0(uint64_t value) {
    SmallVec_14260c9a0* v = &vec;
    if (v->first == v->last) {
        uint64_t n = v->count + 1;
        if (n > 3) {
            FUN_14260e0f0(v, n);
        } else {
            uint64_t* slot = &v->inlineSlots[n - 1];
            if (slot)
                *slot = value;
            ++v->count;
            return;
        }
    }
    FUN_142610640(v, &value);
    v->count = v->last - v->first;
}
}   // namespace f4m_14260c9a0

// @f4 0x14260caf0
namespace f4m_14260caf0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425fc510(void* self, const char* src, size_t count);
}

void FUN_14260caf0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425fc510(self, src, len);
}
}   // namespace f4m_14260caf0

// @f4 0x14260cb60
namespace f4m_14260cb60 {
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
        return diff ? (diff - 1) : 1499;
    }

    void FUN_14260cb60(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1500];
};

void FixedString::FUN_14260cb60(const char* src, size_t count) {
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
}   // namespace f4m_14260cb60

// @f4 0x14260cd50
namespace f4m_14260cd50 {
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
        return diff ? (diff - 1) : 149;
    }

    void FUN_14260cd50(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[150];
};

void FixedString::FUN_14260cd50(const char* src, size_t count) {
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
}   // namespace f4m_14260cd50

// @f4 0x14260cf40
namespace f4m_14260cf40 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b760(const char* str);
void FUN_14260cfb0(void* self, const char* src, size_t count);
}

void FUN_14260cf40(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b760(src);
    FUN_14260cfb0(self, src, len);
}
}   // namespace f4m_14260cf40

// @f4 0x14260cfb0
namespace f4m_14260cfb0 {
// Logging switches and the category tag the string code reports under.
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void FUN_142577820(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return DAT_1465a22c8 != 0 && DAT_1438b09d4 <= level && DAT_1438b09d8 >= 0;
}

// A wide string with room for 48 characters in place; longer contents move to a heap block.
struct FixedString48
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x30];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x30 - 1;
    }
};

void FUN_142610b40(FixedString48* string, size_t capacity);

// Appends count characters from source.
void FUN_14260cfb0(FixedString48* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                FUN_142610b40(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        FUN_142577820(4, &DAT_1430383c0, DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14260cfb0
