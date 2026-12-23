// src/f4staging/f4blk_1425f0000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <vector>
#include <new>
#include <random>
#include <chrono>

// @f4 0x1425f9730
namespace f4m_1425f9730 {
extern const char DAT_142c4bb83[];               // empty string
extern const unsigned char DAT_14304d668[];      // UserProcessorCollection vftable (Job)
extern const unsigned char DAT_14304d6b8[];      // UserProcessorCollection vftable (IJobCollection)
extern const unsigned char DAT_14304d6c8[];      // JobProcessorCollection vftable (Job)
extern const unsigned char DAT_14304d718[];      // JobProcessorCollection vftable (IJobCollection)
extern const char DAT_14304d720[];               // "User Processor thread creation failed"
extern void* (*DAT_1465a34b8)(unsigned __int64); // operator new



void FUN_14257a330(void* string, const char* text, unsigned __int64 length);
unsigned __int64 FUN_14259b740(const char* text);
void* FUN_1425ed840(void* thread);
void FUN_1425f12a0(void* network, void* connectionInfo, void* option, void* internalErrorCB, void* terminatedCB);
void FUN_1425f24f0(void* element);
void FUN_1425f5a30(void* network, void* errorResult);
void FUN_1425f92f0(void* composite);
void FUN_1425f9ac0(void* product, void* source);
void FUN_1425fa380(void* string, const char* text);
void FUN_1425fa6f0(void* string, const char* text);
void FUN_1426482a0(void* fingerprint);
void FUN_14264ad50(void* guid);
void FUN_1429372a8(void* array, unsigned __int64 elementSize, int count, void (*destructor)(void*));

// src: PDB 1.10.155
struct ConnectionInfo
{
    unsigned char m_state[2664];
};

extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator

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
    template <class U> void destroy(U* apWhere) { if (apWhere)
            apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

// src: PDB 1.10.155
template <int kPart>
class FixedString40
{
public:
    FixedString40(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        Clear();
        FUN_1425fa380(this, text);
    }

    FixedString40() : m_length(0)
    {
        m_buffer[0] = 0;
        Clear();
    }

    ~FixedString40();

    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

private:
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;  // 0x00
    unsigned __int64 m_length;          // 0x18
    char m_buffer[4];                   // 0x20
};

// src: PDB 1.10.155
class FixedString104
{
public:
    FixedString104(const char* const& text) : m_length(0)
    {
        m_buffer[0] = 0;
        Clear();
        FUN_1425fa6f0(this, text);
    }

    ~FixedString104();

    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

private:
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;  // 0x00
    unsigned __int64 m_length;          // 0x18
    char m_buffer[65];                  // 0x20
};

// src: PDB 1.10.155
struct FixedString256
{
    void* m_dynamicBuffer;     // 0x00
    unsigned __int64 m_length; // 0x08
    char m_buffer[256];        // 0x10
};

// src: PDB 1.10.155
struct BNetOptionValues
{
    unsigned char m_00[0x14];               // 0x000
    int m_userActivationSettings;           // 0x014
    unsigned char m_18[0x1c8 - 0x18];       // 0x018
    int m_systemActivationSettings;         // 0x1c8
    unsigned short m_1cc;                   // 0x1cc
    unsigned char m_1ce[0x1d8 - 0x1ce];     // 0x1ce
    unsigned __int64 m_consoleLogLength;    // 0x1d8
    char m_consoleLog[0x208 - 0x1e0];       // 0x1e0
    int m_jobThreadCount;                   // 0x208
    unsigned char m_20c[0x350 - 0x20c];     // 0x20c
    int m_350;                              // 0x350
};

// src: PDB 1.10.155
struct ServerInfoData
{
    unsigned char m_00[0x2bc0];             // 0x00000
    unsigned char m_2bc0;                   // 0x02bc0
};

// src: PDB 1.10.155
// Text kept in place.
struct ProductName
{
    const char* c_str() const { return m_buffer; }

    unsigned __int64 m_reserved;            // 0x00
    unsigned __int64 m_length;              // 0x08
    char m_buffer[1];                       // 0x10
};

struct ProductData
{
    const char* GetName() const { return m_nameString.m_buffer; }

    unsigned char m_00[0xa0];               // 0x000
    ProductName m_nameString;               // 0x0a0
};


// src: reasoned
struct BNetErrorResult
{
    void* m_error;                          // 0x00
    FixedString256 m_message;               // 0x08
};

// src: reasoned
struct ConnectionInfoArray
{
    ConnectionInfoArray()
    {
    }

    ~ConnectionInfoArray()
    {
        FUN_1429372a8(m_items, sizeof(ConnectionInfo), 20, FUN_1425f24f0);
    }

    ConnectionInfo m_items[20];             // 0x0000
    unsigned __int64 m_reserved[2];         // the temporary's own tail
};

struct ServerInfoData;
ConnectionInfoArray FUN_142643e10(ServerInfoData* serverInfo);   // the server's connection list

// src: reasoned
class NetworkSubobject
{
public:
    NetworkSubobject(ConnectionInfoArray&& connections, BNetOptionValues* option,
                     void* internalErrorCB, void* terminatedCB)
    {
        FUN_1425f12a0(this, (void*)&connections, option, internalErrorCB, terminatedCB);
    }

    ~NetworkSubobject();

private:
    unsigned char m_state[0x1a948];
};

// src: reasoned
class UserProcessorCollection
{
public:
    UserProcessorCollection()
    {
        FUN_1425f92f0(this);
        m_vftableJob = DAT_14304d668;
        m_vftableCollection = DAT_14304d6b8;
    }

    ~UserProcessorCollection();

private:
    const void* m_vftableJob;              // 0x00
    unsigned char m_08[0x10];              // 0x08
    const void* m_vftableCollection;       // 0x18
    unsigned char m_state[0x158];          // 0x20
};

// src: reasoned
class JobProcessorCollection
{
public:
    JobProcessorCollection()
    {
        FUN_1425f92f0(this);
        m_vftableJob = DAT_14304d6c8;
        m_vftableCollection = DAT_14304d718;
    }

    ~JobProcessorCollection();

private:
    const void* m_vftableJob;              // 0x00
    unsigned char m_08[0x10];              // 0x08
    const void* m_vftableCollection;       // 0x18
    unsigned char m_state[0x158];          // 0x20
};

// src: PDB 1.10.155
class ProductHolder
{
public:
    ProductHolder(ProductData* product)
    {
        FUN_1425f9ac0(this, product);
    }


private:
    unsigned char m_state[0x638];
};

// src: PDB 1.10.155
class Fingerprint
{
public:
    Fingerprint()
    {
        FUN_1426482a0(this);
    }

    ~Fingerprint();

private:
    unsigned char m_state[0xa8];
};

// src: PDB 1.10.155
class SessionId
{
public:
    SessionId()
    {
        FUN_14264ad50(this);
    }

    ~SessionId();

private:
    unsigned char m_state[0x48];
};


namespace bnet {

class InternalBNet;
void FUN_1425fb1e0(InternalBNet* apOwner);   // the update thread's body

// Something a thread runs.
class Runnable {
public:
    virtual ~Runnable() {}
    virtual void Run() = 0;
};

// Runs a function with one argument.
template <class F, class A>
class Caller : public Runnable {
public:
    Caller(F afFunction, A akArgument) : m_function(afFunction), m_argument(akArgument) {}
    virtual void Run() { m_function(m_argument); }

private:
    F m_function;
    A m_argument;
};

typedef Caller<void (*)(InternalBNet*), InternalBNet*> InternalBNetCaller;

}  // namespace bnet

// src: reasoned
class UpdateThread
{
public:
    explicit UpdateThread(bnet::InternalBNet* owner) : m_caller(new (DAT_1465a34b8(sizeof(bnet::InternalBNetCaller))) bnet::InternalBNetCaller(bnet::FUN_1425fb1e0, owner)), m_threadPending(0), m_threadState(0)
    {
        m_handle = Start();
    }
    ~UpdateThread();
    void* GetHandle() const { return m_handle; }

    void* Start()
    {
        return FUN_1425ed840(this);
    }

private:
    bnet::Runnable* m_caller;   // 0x00
    void* m_threadPending;  // 0x08
    int m_threadState;      // 0x10
    void* m_handle;         // 0x18
};

// src: reasoned
class RandomState
{
public:
    RandomState()
    {
        m_state[0] = (unsigned int)_Xtime_get_ticks();
        unsigned int uiPrev = m_state[0];
        for (size_t i = 1; i < 624; ++i) {
            uiPrev = (unsigned int)(i + 1812433253 * (uiPrev ^ (uiPrev >> 30)));
            m_state[i] = uiPrev;
        }
        m_index = 624;
    }

private:
    int m_index;                // 0x00
    unsigned int m_state[624];  // 0x04
};

// src: reasoned
class TickState
{
public:
    TickState(BNetOptionValues* option)
    {
        m_startTicks = _Xtime_get_ticks();
        _InterlockedExchange(&m_interlockedState, 0);
        m_lastTicks = _Xtime_get_ticks();
        m_350 = option->m_350;
    }

private:
    unsigned __int64 m_startTicks;  // 0x00
    long m_interlockedState;        // 0x08
    int m_pad_0c;                   // 0x0c
    unsigned __int64 m_lastTicks;   // 0x10
    int m_350;                      // 0x18
    int m_pad_1c;                   // 0x1c
};


namespace bnet {

// src: PDB 1.10.155
class InternalBNet
{
public:
    InternalBNet(ProductData* product, int language, ServerInfoData* serverInfo, BNetOptionValues* option,
                 void* serverOption, void* internalErrorCB, void* terminatedCB);

private:
    NetworkSubobject m_network;              // 0x00000
    int m_userActivationSettings;            // 0x1a948
    int m_systemActivationSettings;          // 0x1a94c
    UserProcessorCollection m_userProcessors; // 0x1a950
    UpdateThread m_updateThreadState;        // 0x1aac8
    ProductHolder m_product;                 // 0x1aae8
    int m_language;                          // 0x1b120
    int m_jobThreadCount;                    // 0x1b124
    FixedString40<0> m_processorName;           // 0x1b128
    FixedString104 m_hostName;               // 0x1b150
    Fingerprint m_fingerprint;               // 0x1b1b8
    int m_buildNumber;                       // 0x1b260
    std::mt19937 m_random;                   // 0x1b264
    unsigned short m_serverFlags;            // 0x1c5ec
    JobProcessorCollection m_jobProcessors;  // 0x1c5f0
    unsigned char m_1c768;                   // 0x1c768
    unsigned char m_terminated;              // 0x1c769
    unsigned char m_1c76a[6];                // 0x1c76a
    SessionId m_sessionId;                   // 0x1c770
    TickState m_ticks;                       // 0x1c7b8
    FixedString40<1> m_errorName;               // 0x1c7d8
};

InternalBNet::InternalBNet(ProductData* product, int language, ServerInfoData* serverInfo, BNetOptionValues* option,
                           void* serverOption, void* internalErrorCB, void* terminatedCB)
    : m_network(FUN_142643e10(serverInfo), option, internalErrorCB, terminatedCB)
    , m_userActivationSettings(option->m_userActivationSettings)
    , m_systemActivationSettings(option->m_systemActivationSettings)
    , m_userProcessors()
    , m_updateThreadState(this)
    , m_product(product)
    , m_language(language)
    , m_jobThreadCount(option->m_jobThreadCount)
    , m_processorName(option->m_consoleLogLength > 0 ? option->m_consoleLog : DAT_142c4bb83)
    , m_hostName(product->m_nameString.m_buffer)
    , m_fingerprint()
    , m_buildNumber(0)
    , m_random(static_cast<unsigned long>(std::chrono::system_clock::now().time_since_epoch().count()))
    , m_serverFlags(option->m_1cc)
    , m_jobProcessors()
    , m_terminated(serverInfo->m_2bc0)
    , m_sessionId()
    , m_ticks(option)
    , m_errorName()
{
    if (m_updateThreadState.GetHandle() != 0)
    {
        BNetErrorResult result;

        result.m_error = m_updateThreadState.GetHandle();
        result.m_message.m_length = 0;
        result.m_message.m_buffer[0] = 0;

        unsigned __int64 length = FUN_14259b740(DAT_14304d720);

        FUN_14257a330(&result.m_message, DAT_14304d720, length);
        FUN_1425f5a30(this, &result);
    }
}

}  // namespace bnet
}   // namespace f4m_1425f9730
