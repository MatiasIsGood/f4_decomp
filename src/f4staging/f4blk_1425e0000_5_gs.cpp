// src/f4staging/f4blk_1425e0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1425e50d0
namespace f4m_1425e50d0 {
extern void* (*DAT_1465a34b8)(size_t);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void*);     // bnet free hook
extern void* DAT_1465a22c8;              // logger instance
extern int32_t DAT_1438b09d4;            // minimum logged severity
extern int32_t DAT_1438b09d8;            // meaning unknown, tested against 0 before logging

__int64 FUN_14259b740(const char* pText);   // string length

namespace bnet_std { struct void_t; }

namespace bnet {
enum LoggerSeverity { severity4 = 4 };   // enumerator name unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};

namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Heap range of the string; used once the text outgrows the inline buffer.
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector() { if (pFirst) DAT_1465a34c0(pFirst); }
    size_t capacity() const { return pEnd - pFirst; }
};

template <class Char, uint32_t N, bool B1, bool B2, class Allocator>
class FixedString {
public:
    explicit FixedString(const Char* pText) : uiSize(0)
    {
        aStorage[0] = 0;
        (&kVector.pLast)[0] = (&kVector.pFirst)[0];
        Append(pText);
    }

    void Append(const Char* pText)
    {
        if (!pText) {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                Logger::Log<BdkMemoryLogT>(severity4,
                    "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.",
                    "Appending FixedString with nullptr");
        } else {
            __int64 len = FUN_14259b740(pText);
            Append(pText, len);
        }
    }

    const Char* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }

private:
    void Append(const Char* pText, uint64_t uiLength);

    CharVector kVector;
    uint64_t uiSize;
    Char aStorage[N];   // real inline buffer
};
}
}

class Context {};   // used as the context argument to BaseHttpRequest
class User;
class HttpResponseInfo;
template <class T, class Info> class Callback;
typedef Callback<bnet_std::void_t, HttpResponseInfo> UgcCallback;
class AsyncOperationProxy {
public:
    ~AsyncOperationProxy();
};
}

// The map binds the UgcQueryRequest constructor under this alias.
class C_14263de70 {
public:
    C_14263de70(__int64 user, __int64 context, __int64 path, int mode, __int64 callback);
};

namespace bnet {
typedef C_14263de70 UgcQueryRequest;
class BaseHttpRequest;

template <class T> class UniquePtr {
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(object);
        object = 0;
    }
    T* object;
    void (*deleter)(T*);
};

class Network {
public:
    AsyncOperationProxy FUN_1425f5910(UniquePtr<BaseHttpRequest>&& request);
};
}

bnet::UniquePtr<bnet::BaseHttpRequest> FUN_1425e0700(bnet::UgcQueryRequest* request);
extern bnet::Network* __restrict DAT_1466a3978;
typedef bnet::_impl::_detail::FixedString<char, 1024, true, true, bnet::_impl::StdAllocator<char> > UrlString;

// src: reasoned name 0x1425e50d0, from "/ugc-content/author-unfollow" and "?user_id="
bnet::AsyncOperationProxy UnfollowUgcAuthorById(bnet::User& user, const char* userId, const bnet::UgcCallback& callback)
{
    UrlString url("/ugc-content/author-unfollow");
    url.Append("?user_id=");
    const char* path;
    url.Append(userId);
    path = url.c_str();
    bnet::Context context;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(new (DAT_1465a34b8(0x22668))
        bnet::UgcQueryRequest((__int64)&user, (__int64)&context, (__int64)path, 3, (__int64)&callback)));
}
}   // namespace f4m_1425e50d0

// @f4 0x1425e5290
namespace f4m_1425e5290 {
extern void* (*DAT_1465a34b8)(size_t);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void*);     // bnet free hook
extern void* DAT_1465a22c8;              // logger instance
extern int32_t DAT_1438b09d4;            // minimum logged severity
extern int32_t DAT_1438b09d8;            // meaning unknown, tested against 0 before logging

__int64 FUN_14259b740(const char* pText);   // string length

namespace bnet_std { struct void_t; }

namespace bnet {
enum LoggerSeverity { severity4 = 4 };   // enumerator name unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};

namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Heap range of the string; used once the text outgrows the inline buffer.
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector() { if (pFirst) DAT_1465a34c0(pFirst); }
    size_t capacity() const { return pEnd - pFirst; }
};

template <class Char, uint32_t N, bool B1, bool B2, class Allocator>
class FixedString {
public:
    explicit FixedString(const Char* pText) : uiSize(0)
    {
        aStorage[0] = 0;
        (&kVector.pLast)[0] = (&kVector.pFirst)[0];
        Append(pText);
    }

    void Append(const Char* pText)
    {
        if (!pText) {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                Logger::Log<BdkMemoryLogT>(severity4,
                    "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.",
                    "Appending FixedString with nullptr");
        } else {
            __int64 len = FUN_14259b740(pText);
            Append(pText, len);
        }
    }

    const Char* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }

private:
    void Append(const Char* pText, uint64_t uiLength);

    CharVector kVector;
    uint64_t uiSize;
    Char aStorage[N];   // real inline buffer
};
}
}

class Context {};   // used as the context argument to BaseHttpRequest
class User;
class HttpResponseInfo;
template <class T, class Info> class Callback;
typedef Callback<bnet_std::void_t, HttpResponseInfo> UgcCallback;
class AsyncOperationProxy {
public:
    ~AsyncOperationProxy();
};
}

// The map binds the UgcQueryRequest constructor under this alias.
class C_14263de70 {
public:
    C_14263de70(__int64 user, __int64 context, __int64 path, int mode, __int64 callback);
};

namespace bnet {
typedef C_14263de70 UgcQueryRequest;
class BaseHttpRequest;

template <class T> class UniquePtr {
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(object);
        object = 0;
    }
    T* object;
    void (*deleter)(T*);
};

class Network {
public:
    AsyncOperationProxy FUN_1425f5910(UniquePtr<BaseHttpRequest>&& request);
};
}

bnet::UniquePtr<bnet::BaseHttpRequest> FUN_1425e0700(bnet::UgcQueryRequest* request);
extern bnet::Network* __restrict DAT_1466a3978;
typedef bnet::_impl::_detail::FixedString<char, 1024, true, true, bnet::_impl::StdAllocator<char> > UrlString;

// src: reasoned name 0x1425e5290, from "/ugc-content/author-unfollow" and "?user_name="
bnet::AsyncOperationProxy UnfollowUgcAuthorByName(bnet::User& user, const char* userName, const bnet::UgcCallback& callback)
{
    UrlString url("/ugc-content/author-unfollow");
    url.Append("?user_name=");
    const char* path;
    url.Append(userName);
    path = url.c_str();
    bnet::Context context;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(new (DAT_1465a34b8(0x22668))
        bnet::UgcQueryRequest((__int64)&user, (__int64)&context, (__int64)path, 3, (__int64)&callback)));
}
}   // namespace f4m_1425e5290
