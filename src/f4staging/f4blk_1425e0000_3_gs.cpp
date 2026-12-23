// src/f4staging/f4blk_1425e0000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1425e34e0
namespace f4m_1425e34e0 {
extern void* (*DAT_1465a34b8)(size_t);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void*);     // bnet free hook
extern void* DAT_1465a22c8;              // logger instance
extern int32_t DAT_1438b09d4;            // minimum logged severity
extern int32_t DAT_1438b09d8;            // meaning unknown, tested against 0 before logging
extern const char DAT_1430383c0[];

uint64_t FUN_14259b740(const char* pText);   // string length

namespace bnet {
enum LoggerSeverity {};    // enumerator names unknown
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
    uint64_t capacity() const { return pEnd - pFirst; }
};

template <class Char, uint32_t N, bool B1, bool B2, class Allocator>
class FixedString {
public:
    explicit FixedString(const Char* pText) : uiSize(0)
    {
        aStorage[0] = 0;
        kVector.pLast = kVector.pFirst;
        Append(pText);
    }

    void Append(const Char* pText)
    {
        if (!pText) {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                Logger::Log<BdkMemoryLogT>((LoggerSeverity)4, DAT_1430383c0, "Appending FixedString with nullptr");
        } else {
            Append(pText, FUN_14259b740(pText));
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

namespace _impl { class AsyncOperation; template <class T> class Observer; }
enum BNetError : int;
}

// The symbol map binds the UgcQueryRequest constructor (0x14263de70, vtable ??_7UgcQueryRequest@bnet@@6B@)
// under this alias with integer parameters.
class C_14263de70 {
public:
    C_14263de70(__int64 iContext, __int64 iTag, __int64 iPath, int iMode, __int64 iCallback);
};

namespace bnet {
namespace _impl {
template <class T, class E> class Observable { public: virtual ~Observable(); };
template <class T> class Observer {
public:
    ~Observer() { Release(); }
    void Release();
    T* pSource;
    uint64_t uiUnknown08;   // meaning unknown
    void* pSharedBlock;
};
}
typedef _impl::Observable<_impl::AsyncOperation, BNetError> OperationSource;

// src: PC_PDB_2019 0x1425917c0 (AsyncOperationProxy destructor)
class AsyncOperationProxy : public _impl::Observer<OperationSource> {
public:
    _impl::AsyncOperation* pValue;
};

template <class T> class UniquePtr {
public:
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* pObject;
    void (*pDeleter)(T*);
};

class Network {
public:
    AsyncOperationProxy FUN_1425f5910(UniquePtr<C_14263de70>& kRequest);
};
}

struct RequestTag {};   // guessed: empty argument passed by address to the request constructor

extern bnet::Network* DAT_1466a3978;   // bnet network singleton
bnet::UniquePtr<C_14263de70> FUN_1425e0700(C_14263de70* pRequest);

typedef bnet::_impl::_detail::FixedString<char, 1024, true, true, bnet::_impl::StdAllocator<char> > UrlString;

// src: reasoned name 0x1425e34e0, from "/ugc-content/author-follow" and "?user_id=": queues a follow-author request by user id
bnet::AsyncOperationProxy FollowUgcAuthorById(__int64 iContext, const char* pUserId, __int64 iCallback)
{
    UrlString kPath("/ugc-content/author-follow");
    kPath.Append("?user_id=");
    kPath.Append(pUserId);
    const char* pPath = kPath.c_str();
    RequestTag kTag;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(new (DAT_1465a34b8(0x22668))
        C_14263de70(iContext, (__int64)&kTag, (__int64)pPath, 1, iCallback)));
}
}   // namespace f4m_1425e34e0

// @f4 0x1425e36a0
namespace f4m_1425e36a0 {
extern void* (*DAT_1465a34b8)(size_t);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void*);     // bnet free hook
extern void* DAT_1465a22c8;              // logger instance
extern int32_t DAT_1438b09d4;            // minimum logged severity
extern int32_t DAT_1438b09d8;            // meaning unknown, tested against 0 before logging
extern const char DAT_1430383c0[];

uint64_t FUN_14259b740(const char* pText);   // string length

namespace bnet {
enum LoggerSeverity {};    // enumerator names unknown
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
    uint64_t capacity() const { return pEnd - pFirst; }
};

template <class Char, uint32_t N, bool B1, bool B2, class Allocator>
class FixedString {
public:
    explicit FixedString(const Char* pText) : uiSize(0)
    {
        aStorage[0] = 0;
        kVector.pLast = kVector.pFirst;
        Append(pText);
    }

    void Append(const Char* pText)
    {
        if (!pText) {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                Logger::Log<BdkMemoryLogT>((LoggerSeverity)4, DAT_1430383c0, "Appending FixedString with nullptr");
        } else {
            Append(pText, FUN_14259b740(pText));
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

namespace _impl { class AsyncOperation; template <class T> class Observer; }
enum BNetError : int;
}

// The symbol map binds the UgcQueryRequest constructor (0x14263de70, vtable ??_7UgcQueryRequest@bnet@@6B@)
// under this alias with integer parameters.
class C_14263de70 {
public:
    C_14263de70(__int64 iContext, __int64 iTag, __int64 iPath, int iMode, __int64 iCallback);
};

namespace bnet {
namespace _impl {
template <class T, class E> class Observable { public: virtual ~Observable(); };
template <class T> class Observer {
public:
    ~Observer() { Release(); }
    void Release();
    T* pSource;
    uint64_t uiUnknown08;   // meaning unknown
    void* pSharedBlock;
};
}
typedef _impl::Observable<_impl::AsyncOperation, BNetError> OperationSource;

// src: PC_PDB_2019 0x1425917c0 (AsyncOperationProxy destructor)
class AsyncOperationProxy : public _impl::Observer<OperationSource> {
public:
    _impl::AsyncOperation* pValue;
};

template <class T> class UniquePtr {
public:
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* pObject;
    void (*pDeleter)(T*);
};

class Network {
public:
    AsyncOperationProxy FUN_1425f5910(UniquePtr<C_14263de70>& kRequest);
};
}

struct RequestTag {};   // guessed: empty argument passed by address to the request constructor

extern bnet::Network* DAT_1466a3978;   // bnet network singleton
bnet::UniquePtr<C_14263de70> FUN_1425e0700(C_14263de70* pRequest);

typedef bnet::_impl::_detail::FixedString<char, 1024, true, true, bnet::_impl::StdAllocator<char> > UrlString;

// src: reasoned name 0x1425e36a0, from "/ugc-content/author-follow" and "?user_name=": queues a follow-author request
bnet::AsyncOperationProxy FollowUgcAuthor(__int64 iContext, const char* pUserName, __int64 iCallback)
{
    UrlString kPath("/ugc-content/author-follow");
    kPath.Append("?user_name=");
    kPath.Append(pUserName);
    const char* pPath = kPath.c_str();
    RequestTag kTag;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(new (DAT_1465a34b8(0x22668))
        C_14263de70(iContext, (__int64)&kTag, (__int64)pPath, 1, iCallback)));
}
}   // namespace f4m_1425e36a0
