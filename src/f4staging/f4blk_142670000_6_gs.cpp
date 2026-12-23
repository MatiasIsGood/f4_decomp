// src/f4staging/f4blk_142670000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x142676b30
namespace f4m_142676b30 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

// Text with inline storage for N chars: the heap vector, the length and the characters in place.
template <unsigned N, bool B1, bool B2, class A>
class FixedString {
public:
    FixedString() : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }

    std::vector<char, A> kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// Writes JSON text into its buffer.
class JsonBuilder {
public:
    void AddSeparator();   // the comma before the next member
    const char* c_str() const { return kText.c_str(); }

    FixedString<0x1070, true, true, StdAllocator<char> > kText;
};

}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<0x708, true, true, bnet::_impl::StdAllocator<char> > String_142676b30;
typedef bnet::_impl::FixedString<0x20, true, true, bnet::_impl::StdAllocator<char> > ShortString_142676b30;

// The JSON writer of a request body.
class JsonWriter : public bnet::_impl::JsonBuilder {
public:
    void BeginObject();
};

// The map's DynFixedString: a FixedString of 0xfb0 characters.
class DynFixedString_142684670 {
public:
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[0xfb0];
};

unsigned __int64 FUN_14259b740(const char* apText);   // std::char_traits<char>::length

// The map's FixedWString: wide text with inline storage, assigned from narrow text.
class FixedWString_14260edc0 {
public:
    FixedWString_14260edc0() : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    void AssignChar_14260edc0(const char* apText, unsigned __int64 auiLength);
    // Assigns narrow text with its terminator.
    void Assign(const char* apText) { AssignChar_14260edc0(apText, FUN_14259b740(apText) + 1); }

    std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > kHeap;
    unsigned __int64 uiLength;
    wchar_t acBuffer[1];
};

struct CbBase_142625850;
namespace bnet_std { struct void_t; }

namespace bnet {

class HttpResponseInfo;
template <class T, class U> class Callback;

// An HTTP request of the library (layout only; its constructor is the library's).
template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int auiMethod, const void* apContext, const void* apPath, unsigned int auiFlags, const CbBase_142625850& arCallback, bool abFlag);
    virtual ~HttpRequest();

    unsigned char acStorage[0x215d0];
    JsonWriter m_kBody;                     // 0x215d8: the request body
};

namespace EventLog {

// Posts an event to the log service.
class LogEventRequest : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> > {
public:
    LogEventRequest(const void* apContext, unsigned __int64 auiProductId, unsigned __int64 auiPathArg, unsigned __int64 auiEventType,
        unsigned __int64 auiReason, unsigned __int64 auiTime, const char* apPersistentUuid, const char* apBuid, const CbBase_142625850& arCallback);
    virtual ~LogEventRequest();

    FixedWString_14260edc0 kPath;           // 0x22668
};

}  // namespace EventLog
}  // namespace bnet

struct Telemetry_142676b30 {
    unsigned char acReserved[0x1c769];
    unsigned char ucEnvironment;            // 0x1c769
};

extern Telemetry_142676b30* DAT_1466a3978;
extern const char DAT_142c4bb83[];   // ""

void FUN_14267e800(bnet::EventLog::LogEventRequest* apRequest);                                          // sets the request up
void FUN_14267e8d0(bnet::EventLog::LogEventRequest* apRequest, const char* apContentType);               // sets the content type
void FUN_142606be0(bnet::_impl::JsonBuilder* apBuilder, const char* apKey, unsigned __int64 auiValue);   // adds a number member
const char* FUN_142607980(unsigned __int64 auiEventType);                                                // the event type's name
const char* FUN_142607960(unsigned int auiProduction);                                                   // the environment's name
void FUN_142606a30(bnet::_impl::JsonBuilder* apBuilder, const char* apKey, const char* apValue);         // adds a string member
void FUN_142675d90(bnet::_impl::JsonBuilder* apBuilder, const char* apKey);                              // opens an object member
void FUN_142606f50(const void* apContext, bnet::_impl::JsonBuilder* apBuilder, unsigned __int64 auiEventType,
    unsigned __int64 auiProductId, unsigned __int64 auiTime);                                            // writes the event header
void FUN_142675300(bnet::_impl::JsonBuilder* apBuilder, const char* apKey);                              // writes a member's key
String_142676b30 FUN_142674cd0(int aiValue);                                                             // the text of an absent value ("null")
void FUN_142607250(bnet::_impl::JsonBuilder* apBuilder, const char* apValue);                            // writes a string value
double* FUN_1425fada0(Telemetry_142676b30* apTelemetry, double* apInterval);                             // the heartbeat interval in seconds
void FUN_142676060(bnet::_impl::JsonBuilder* apBuilder);                                                 // closes an object
bool FUN_14264bcb0(const void* apContext);                                                               // whether paths name the product
int FUN_1426773f0(ShortString_142676b30* apText, const char* apFormat, unsigned __int64 auiValue);       // formats into a string
bnet::_impl::FixedString<0x708, true, false, bnet::_impl::StdAllocator<char> > FUN_1426771a0(const char* apBody, unsigned __int64 auiPathArg);                         // the log path's prefix
DynFixedString_142684670 BuildCollectLogDataPath(const char* apPrefix, const char* apProductId);

// src: RTTI bnet::EventLog::LogEventRequest (its constructor, 0x142676b30)
bnet::EventLog::LogEventRequest::LogEventRequest(const void* apContext, unsigned __int64 auiProductId, unsigned __int64 auiPathArg,
    unsigned __int64 auiEventType, unsigned __int64 auiReason, unsigned __int64 auiTime, const char* apPersistentUuid,
    const char* apBuid, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >(14, apContext, DAT_142c4bb83, 1, arCallback, false)
{
    FUN_14267e800(this);
    FUN_14267e8d0(this, "application/json");

    const unsigned int uiProduction = static_cast<unsigned char>(DAT_1466a3978->ucEnvironment - 3) <= 2;
    m_kBody.BeginObject();
    if (auiProductId)
        FUN_142606be0(&m_kBody, "product_id", auiProductId);
    FUN_142606a30(&m_kBody, "event_type", FUN_142607980(auiEventType));
    FUN_142606a30(&m_kBody, "environment", FUN_142607960(uiProduction));
    FUN_142675d90(&m_kBody, "logdata");
    FUN_142606f50(apContext, &m_kBody, auiEventType, auiProductId, auiTime);
    FUN_142675d90(&m_kBody, "payload");

    if (apPersistentUuid && *apPersistentUuid) {
        FUN_142606a30(&m_kBody, "persistent_uuid", apPersistentUuid);
    } else {
        m_kBody.AddSeparator();
        FUN_142675300(&m_kBody, "persistent_uuid");
        FUN_142607250(&m_kBody, FUN_142674cd0(0).c_str());
    }

    if (apBuid && *apBuid) {
        FUN_142606a30(&m_kBody, "buid", apBuid);
    } else {
        m_kBody.AddSeparator();
        FUN_142675300(&m_kBody, "buid");
        FUN_142607250(&m_kBody, FUN_142674cd0(0).c_str());
    }

    if (auiEventType == 4) {
        double dInterval;
        FUN_142606be0(&m_kBody, "interval", static_cast<unsigned __int64>(*FUN_1425fada0(DAT_1466a3978, &dInterval) * 1000.0));
        FUN_142606be0(&m_kBody, "heartbeat_type", auiReason);
    } else if (auiEventType == 0) {
        FUN_142606be0(&m_kBody, "start_reason", auiReason);
    } else if (auiEventType == 1) {
        FUN_142606be0(&m_kBody, "stop_reason", auiReason);
    }

    FUN_142676060(&m_kBody);
    FUN_142676060(&m_kBody);
    FUN_142676060(&m_kBody);
    FUN_14259b740(m_kBody.c_str());

    const char* pProductId = 0;
    ShortString_142676b30 kProductId;
    if (FUN_14264bcb0(apContext) && auiProductId) {
        FUN_1426773f0(&kProductId, "%llu", auiProductId);
        pProductId = kProductId.c_str();
    }
    kPath.Assign(BuildCollectLogDataPath(FUN_1426771a0(m_kBody.c_str(), auiPathArg).c_str(), pProductId).c_str());
}
}   // namespace f4m_142676b30
