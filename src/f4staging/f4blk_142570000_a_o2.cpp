// src/f4staging/f4blk_142570000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <intrin.h>
#include <new>

// @f4 0x14257a040
namespace f4m_14257a040 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425c3fb0(void*, int);

void* FUN_14257a040(void* apArg1, int apArg2)
{
    FUN_1425c3fb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14257a040

// @f4 0x14257a0a0
namespace f4m_14257a0a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14257cc20(void*, int);

void* FUN_14257a0a0(void* apArg1, int apArg2)
{
    FUN_14257cc20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14257a0a0

// @f4 0x14257a100
namespace f4m_14257a100 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    BaseCallback* FUN_14257a100(uint32_t deleteFlags);
};

BaseCallback* BaseCallback::FUN_14257a100(uint32_t deleteFlags)
{
    this->BaseCallback::~BaseCallback();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}
}   // namespace f4m_14257a100

// @f4 0x14257a150
namespace f4m_14257a150 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14257a150(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14257a150

// @f4 0x14257a1b0
namespace f4m_14257a1b0 {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*DAT_1465a34b8)(void);

void FUN_14257a1b0(void)
{
    DAT_1465a34b8();
    return;
}
}   // namespace f4m_14257a1b0

// @f4 0x14257a1c0
namespace f4m_14257a1c0 {
struct FixedString;

extern FixedString* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern unsigned char DAT_1430383c0[];

size_t FUN_14259b740(const FixedString* source);
void FUN_14257a230(FixedString* object, const FixedString* source, size_t length);
void FUN_142577820(int code, const void* location, const char* message);

void FUN_14257a1c0(FixedString* object, const FixedString* source)
{
    if (source == NULL)
    {
        if (DAT_1465a22c8 == source)
            return;
        if (DAT_1438b09d4 > 4)
            return;
        if (DAT_1438b09d8 < 0)
            return;
        FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        return;
    }

    size_t length = FUN_14259b740(source);
    FUN_14257a230(object, source, length);
}
}   // namespace f4m_14257a1c0

// @f4 0x14257a230
namespace f4m_14257a230 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* category, const char* message);

__forceinline void LogWarning(const char* message) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, message);
    }
}

struct FixedStringBuffer {
    void FUN_14257a230(const char* source, size_t length);

    uint64_t unk00;
    size_t size;
    char buffer[0x100];
};

// Appends up to length characters of source.
void FixedStringBuffer::FUN_14257a230(const char* source, size_t length) {
    if (source) {
        if (length) {
            if (size + length > 0xff) {
                LogWarning("Source is bigger than available space on buffer");
            }
            size_t available = 0xff - size;
            size_t count = std::min(available, length);
            memcpy(buffer + size, source, count);
            size += count;
            buffer[size] = 0;
        }
    } else if (length) {
        LogWarning("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14257a230

// @f4 0x14257a330
namespace f4m_14257a330 {
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0;

void FUN_142577820(int level, const void* channel, const char* message);

template <class T>
inline const T& Min_14257a330(const T& a, const T& b)
{
    return a < b ? a : b;
}

struct FixedString_14257a330
{
    void* unknown00;            // 0x00
    size_t length;              // 0x08
    char text[0x100];           // 0x10

    void FUN_14257a330(const char* string, size_t count);
};

// Appends up to count characters, clamped to the 255-character capacity
// (src: STRING "Appending FixedString with nullptr").
void FixedString_14257a330::FUN_14257a330(const char* string, size_t count)
{
    if (string)
    {
        if (count)
        {
            size_t space = 0xff - length;
            size_t copied = Min_14257a330(count, space);
            memcpy(text + length, string, copied);
            length += copied;
            text[length] = 0;
        }
    }
    else if (count && DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
    {
        FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14257a330

// @f4 0x14257a3e0
namespace f4m_14257a3e0 {
extern "C" uint64_t FUN_14259b740(const char* str);
extern "C" void FUN_14257a450(void* self, const char* str, uint64_t len);
extern "C" void FUN_142577820(uint32_t level, const char* file, const char* msg);

extern "C" uint64_t DAT_1465a22c8;
extern "C" int32_t DAT_1438b09d4;
extern "C" int32_t DAT_1438b09d8;
extern "C" const char DAT_1430383c0[];
extern "C" const char DAT_143038368[];

extern "C" void FUN_14257a3e0(void* self, const char* str)
{
    if (str == nullptr) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, DAT_143038368);
        }
        return;
    }
    uint64_t len = FUN_14259b740(str);
    FUN_14257a450(self, str, len);
}
}   // namespace f4m_14257a3e0

// @f4 0x14257a450
namespace f4m_14257a450 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct FixedString_14257a450 {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x21];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void FixedString_14257a450::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x20)) {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
                FUN_142577820(4, DAT_1430383c0, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x20) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_14257a450

// @f4 0x14257a560
namespace f4m_14257a560 {
extern "C" uint64_t FUN_14259b740(const char* str);
extern "C" void FUN_14257a5d0(void* self, const char* str, uint64_t len);
extern "C" void FUN_142577820(uint32_t level, const char* file, const char* msg);

extern "C" uint64_t DAT_1465a22c8;
extern "C" int32_t DAT_1438b09d4;
extern "C" int32_t DAT_1438b09d8;
extern "C" const char DAT_1430383c0[];
extern "C" const char DAT_143038368[];

extern "C" void FUN_14257a560(void* self, const char* str)
{
    if (str == nullptr) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, DAT_143038368);
        }
        return;
    }
    uint64_t len = FUN_14259b740(str);
    FUN_14257a5d0(self, str, len);
}
}   // namespace f4m_14257a560

// @f4 0x14257a5d0
namespace f4m_14257a5d0 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern uint8_t DAT_1430383c0[];
void FUN_142577820(int32_t level, const void* category, const char* message);

// A string in a fixed 128-byte buffer.
struct FixedString128 {
    void FUN_14257a5d0(const char* source, size_t length);

    uint64_t unk00;
    size_t length;
    char data[0x81];
};

// Appends length characters of source, truncating at the buffer size.
void FixedString128::FUN_14257a5d0(const char* source, size_t count) {
    if (source) {
        if (count) {
            if (length + count > 0x80 && DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
                FUN_142577820(4, DAT_1430383c0, "Source is bigger than available space on buffer");
            }
            size_t available = 0x80 - length;
            size_t copied = std::min(available, count);
            memcpy(data + length, source, copied);
            length += copied;
            data[length] = 0;
        }
    } else if (count && DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14257a5d0

// @f4 0x14257a7d0
namespace f4m_14257a7d0 {
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

extern "C" int FUN_14257a7d0(const wchar_t* lpWideCharStr, char* lpMultiByteStr, int cbMultiByte)
{
    return WideCharToMultiByte(0xFDE9, 0, lpWideCharStr, -1, lpMultiByteStr, cbMultiByte, nullptr, nullptr);
}
}   // namespace f4m_14257a7d0

// @f4 0x14257a830
namespace f4m_14257a830 {
// src: PC_PDB_2019 0x14257a830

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

class Callback_14257a830 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14257a830> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14257a830::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14257a830

// @f4 0x14257a8a0
namespace f4m_14257a8a0 {
// src: PC_PDB_2019 0x14257a8a0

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

class Callback_14257a8a0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14257a8a0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14257a8a0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14257a8a0

// @f4 0x14257a910
namespace f4m_14257a910 {
struct ResultText
{
    size_t capacity;
    size_t length;
    char text[256];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct OperationResult
{
    uint64_t status;
    ResultText message;
};

typedef void (*OperationCallback)(uint64_t operationId, const OperationResult& result,
    void* userData, const uint64_t& requestToken);

struct OnlineOperation
{
    const void* dispatch;
    uint64_t operationId;
    bool hasResult;
    OperationResult result;
    void* userData;
    struct Request
    {
        uint64_t token;
        OperationCallback callback;

        void Notify(uint64_t id, const OperationResult& result, void* context) const
        {
            return callback(id, result, context, token);
        }
    } request;

    void FUN_14257a910();
};

extern const char DAT_143038710[];
bool FUN_14259b540(const char* expression, const char* message, const char* filename, int line);
void FUN_14257a330(ResultText* destination, const char* text, size_t length);

void OnlineOperation::FUN_14257a910()
{
    if (operationId == static_cast<uint64_t>(-1) &&
        FUN_14259b540("this->GetOperationId() != INVALID_OPERATION_ID",
            "OperationId not set.", DAT_143038710, 131))
    {
        __debugbreak();
    }

    void* context = userData;
    if (!hasResult)
    {
        OperationResult empty;
        result.status = 0;
        result.message.Clear();
        empty.status = 0;
        empty.message.Clear();
        FUN_14257a330(&result.message, empty.message.text, empty.message.length);
    }
    return request.Notify(operationId, result, context);
}
}   // namespace f4m_14257a910

// @f4 0x14257a9c0
namespace f4m_14257a9c0 {
// The part's setting at +0xa.  src: reasoned name
struct Part {
    char unknown000[0xa];
    uint8_t setting;
};

// An object with an optional part at +0x450.  src: reasoned name
struct Owner {
    char unknown000[0x450];
    Part* part;

    void FUN_14257a9c0();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_14257a9c0()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_14257a9c0

// @f4 0x14257a9e0
namespace f4m_14257a9e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425adc40(void*);

void FUN_14257a9e0(Object* apArg1)
{
    FUN_1425adc40(&apArg1->m8);
}
}   // namespace f4m_14257a9e0

// @f4 0x14257a9f0
namespace f4m_14257a9f0 {
// Does nothing (an empty override or callback).
void FUN_14257a9f0()
{
}
}   // namespace f4m_14257a9f0

// @f4 0x14257aa00
namespace f4m_14257aa00 {
// Does nothing (an empty override or callback).
void FUN_14257aa00()
{
}
}   // namespace f4m_14257aa00

// @f4 0x14257aa10
namespace f4m_14257aa10 {
struct Cb_14257aa10 {};
struct FUN_142579150 {
    Cb_14257aa10* ptr;
    void (*deleter)(Cb_14257aa10*);
    ~FUN_142579150();
};
struct Wrapper_14257aa10 {
    typedef FUN_142579150 UniquePtrCb;
    struct UniquePtrWrap {
        Wrapper_14257aa10* ptr;
        void (*deleter)(Wrapper_14257aa10*);
        ~UniquePtrWrap() {
            if (deleter) {
                deleter(ptr);
            }
        }
    };
    UniquePtrCb FUN_14257aa10() const;
};

Wrapper_14257aa10::UniquePtrWrap FUN_142577480(const Wrapper_14257aa10&);
Wrapper_14257aa10::UniquePtrCb FUN_142577a20(Wrapper_14257aa10::UniquePtrWrap&&);

// src: PC_PDB_2019 0x14257aa10
Wrapper_14257aa10::UniquePtrCb Wrapper_14257aa10::FUN_14257aa10() const {
    return FUN_142577a20(FUN_142577480(*this));
}
}   // namespace f4m_14257aa10

// @f4 0x14257aa70
namespace f4m_14257aa70 {
namespace BSPlatform
{
class BSBethesdaPlatform;
class BSTerminatedCallback;
}

namespace bnet
{
template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    T* m_ptr;
    void (*m_deleter)(void*);
};
}

// bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>>, named after its destructor.
class FUN_142579190
{
public:
    template <class U>
    FUN_142579190(bnet::UniquePtr<U>&& other)
    {
        m_ptr = other.m_ptr;
        m_deleter = other.m_deleter;
        other.m_ptr = 0;
        other.m_deleter = 0;
    }
    ~FUN_142579190();

    void* m_ptr;
    void (*m_deleter)(void*);
};

namespace bnet
{
class CallbackFactory
{
public:
    template <class CallbackType, class Arg1>
    static UniquePtr<CallbackType> Create(Arg1&& arg1);
};

enum BNetError;
class HttpResponseInfo;

template <class Result, class Status>
class Callback
{
public:
    virtual ~Callback();
    virtual FUN_142579190 Clone() const = 0;

    unsigned char storage[1096];
};
}

namespace BSPlatform
{
class BSTerminatedCallback : public bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>
{
public:
    virtual FUN_142579190 Clone() const;

    BSBethesdaPlatform* pBethesdaPlatform;
};

// src: PC_PDB_2019 0x14257aa70
FUN_142579190 BSTerminatedCallback::Clone() const
{
    return bnet::CallbackFactory::Create<BSTerminatedCallback>(pBethesdaPlatform);
}
}
}   // namespace f4m_14257aa70

// @f4 0x14257aae0
namespace f4m_14257aae0 {
namespace BSPlatform {

class BSBethesdaPlatform {
public:
    BSBethesdaPlatform();
    virtual ~BSBethesdaPlatform();
    char data[384];
};

}

template <class T>
struct BSTSingletonSDMOpStaticBuffer {
    static T* Create();
};

extern unsigned char DAT_146595360[392];

// src: PC_PDB_2019 0x14257aae0
BSPlatform::BSBethesdaPlatform* BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::Create()
{
    void* buffer = DAT_146595360;
    return ::new (buffer) BSPlatform::BSBethesdaPlatform();
}
}   // namespace f4m_14257aae0

// @f4 0x14257ab30
namespace f4m_14257ab30 {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*DAT_1465a34c0)(void);

void FUN_14257ab30(void)
{
    DAT_1465a34c0();
    return;
}
}   // namespace f4m_14257ab30

// @f4 0x14257ab50
namespace f4m_14257ab50 {
extern "C" bool FUN_14259b540(const char* a, const char* b, void* c, uint32_t d);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_14257ab50 {
    uint8_t unk00[8];
    uint8_t hasData;
};

extern "C" void FUN_14257ab50(Cls_14257ab50* self)
{
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    self->hasData = 0;
}
}   // namespace f4m_14257ab50

// @f4 0x14257abf0
namespace f4m_14257abf0 {
extern "C" bool FUN_14259b540(const char* a, const char* b, void* c, uint32_t d);
extern "C" void* DAT_1430370d0;
extern "C" const char DAT_143037160[];

struct Cls_14257abf0 {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" void FUN_14257abf0(Cls_14257abf0* self)
{
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", DAT_143037160, &DAT_1430370d0, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", DAT_143037160, &DAT_1430370d0, 0x142)) {
            __debugbreak();
        }
        if (self->hasData == 0) {
            if (FUN_14259b540("HasData()", DAT_143037160, &DAT_1430370d0, 0x147)) {
                __debugbreak();
            }
        }
    }
    self->hasData = 0;
}
}   // namespace f4m_14257abf0

// @f4 0x14257aca0
namespace f4m_14257aca0 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* FUN_14257aca0(Obj* self) { return self->m_value; }
}   // namespace f4m_14257aca0

// @f4 0x14257acb0
namespace f4m_14257acb0 {
// A node with four leading pointers and a payload pointer at offset 0x20.
struct PayloadHolderE {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* FUN_14257acb0(PayloadHolderE* self)
{
    return self->payload;
}
}   // namespace f4m_14257acb0

// @f4 0x14257acc0
namespace f4m_14257acc0 {
namespace bnet {
class BaseCallback;

int FUN_14257acc0(const BaseCallback*)
{
    return 0;
}
}
}   // namespace f4m_14257acc0

// @f4 0x14257acd0
namespace f4m_14257acd0 {
extern "C" {
    extern void* DAT_142c4bb83;
}

struct FUN_14257acd0_Struct {
    uint8_t unk00[0x90];
    void* unk90;
};

extern "C" void* FUN_14257acd0(FUN_14257acd0_Struct* self)
{
    void* p = self->unk90;
    void* fallback = (void*)&DAT_142c4bb83;

    if (p != nullptr)
    {
        fallback = p;
    }

    return fallback;
}
}   // namespace f4m_14257acd0

// @f4 0x14257acf0
namespace f4m_14257acf0 {
// src: reasoned name

extern unsigned char DAT_143038330[];

void* FUN_14257acf0()
{
    return DAT_143038330;
}
}   // namespace f4m_14257acf0

// @f4 0x14257ad00
namespace f4m_14257ad00 {
// A node whose payload pointer sits at offset 8.
struct PayloadHolderF {
    void* unk00;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* FUN_14257ad00(PayloadHolderF* self)
{
    return self->payload;
}
}   // namespace f4m_14257ad00

// @f4 0x14257ad10
namespace f4m_14257ad10 {
extern "C" bool FUN_14259b540(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" const char DAT_1430370d0[];
extern "C" const char DAT_143037160[];

struct FUN_14257ad10_Struct
{
    uint64_t unk00;
    uint8_t hasData;
};

extern "C" FUN_14257ad10_Struct* FUN_14257ad10(FUN_14257ad10_Struct* self)
{
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", DAT_143037160, (void*)DAT_1430370d0, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", DAT_143037160, (void*)DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_14257ad10

// @f4 0x14257ad80
namespace f4m_14257ad80 {
extern "C" uint8_t FUN_14259b540(const char* expr, const char* msg, const char* file, uint32_t line);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;
extern "C" char DAT_143037150;

struct FUN_14257ad80_Struct {
    uint64_t unk00;
    uint8_t hasData;
};

extern "C" FUN_14257ad80_Struct* FUN_14257ad80(FUN_14257ad80_Struct* self)
{
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_14257ad80

// @f4 0x14257adc0
namespace f4m_14257adc0 {
extern "C" bool FUN_14259b540(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_14257adc0 {
    uint32_t unk00;
    uint8_t hasData;
};

extern "C" Cls_14257adc0* FUN_14257adc0(Cls_14257adc0* self)
{
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_14257adc0

// @f4 0x14257ae30
namespace f4m_14257ae30 {
extern "C" bool FUN_14259b540(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_14257ae30 {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" Cls_14257ae30* FUN_14257ae30(Cls_14257ae30* self)
{
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_14257ae30

// @f4 0x14257af20
namespace f4m_14257af20 {
namespace BSPlatform
{
class BSBethesdaPlatform
{
public:
	BSBethesdaPlatform();
};
}

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Buffer>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase :
	public Traits,
	public BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>
{
	static void InitSDM();
};

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern char DAT_146595360[];

// src: PC_PDB_2019 0x14257af20
template <>
void BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform> > >::InitSDM()
{
	if (DAT_145a679f0 == 0) {
		void* buf = DAT_146595360;
		DAT_145a679f0 = new (buf) BSPlatform::BSBethesdaPlatform();
	}
}
}   // namespace f4m_14257af20

// @f4 0x14257af60
namespace f4m_14257af60 {
namespace BSPlatform
{
    class BSBethesdaPlatform
    {
    public:
        BSBethesdaPlatform();
    };
}

template<class T0>
struct BSTSingletonSDMOpStaticBuffer
{
};

template<class T0, class T1>
struct BSTSDMTraits
{
};

template<class T0>
struct BSTSingletonSDMBase;

template<class T0, class T1>
struct BSTSingletonSDMBase<BSTSDMTraits<T0, T1> > : public BSTSDMTraits<T0, T1>, public T1
{
};

template<class T0, template<class> class T1>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >
{
    static void InitSDM();
};

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern BSPlatform::BSBethesdaPlatform DAT_146595360[1];

// src: twin of 0x14257af20, RTTI 0x1438ada90
template<class T0, template<class> class T1>
void BSTSingletonSDM<T0, T1>::InitSDM()
{
    if (DAT_145a679f0 == nullptr)
    {
        T0* pBuffer = DAT_146595360;
        DAT_145a679f0 = new (pBuffer) T0;
    }
}

template struct BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>;
}   // namespace f4m_14257af60
