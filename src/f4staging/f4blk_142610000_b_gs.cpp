// src/f4staging/f4blk_142610000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <new>
#include <intrin.h>

// @f4 0x14261b160
namespace f4m_14261b160 {
// FUN_14261b160: bnet::DownloadFlow constructor
// src: PDB 1.10.155

extern const unsigned char DAT_143052170[];
extern const unsigned char DAT_1430521a8[];
extern void* (*DAT_1465a34b8)(unsigned int);
void FUN_1425ddfa0(void*);

void FUN_14261c780(void*, __int64, void*);

void FUN_14264aed0(void*);
void FUN_14264c010(void*, void*);

void FUN_14261dbc0();

struct CdpBranchIds { unsigned char data[0xb0]; };
struct Record_14261b0e0 { CdpBranchIds ids; Record_14261b0e0(Record_14261b0e0&&); ~Record_14261b0e0(); };
struct CbBase_14269a500 {};
namespace bnet {
namespace ta { struct ThreadSafe; struct ErrorPropagation; }
class Job { public: virtual ~Job(); void* state[2]; };
class IJobCollection { public: virtual ~IJobCollection(); };
template<class T> class Composite : public Job, public IJobCollection
{
    unsigned char jobData[0x158];
public:
    Composite();
    virtual ~Composite();
};
template<class T, class E> class Sequence : public Composite<T>
{
public:
    Sequence() {}
    virtual ~Sequence();
};
enum BNetError : int;
namespace _impl {
class AsyncOperation;
template<class T, class E> class Observable
{
public:
    Observable();
    virtual ~Observable();
    void* operation;
    void* data[3];
};
}
class IDownloader { public: virtual ~IDownloader(); void* data; };
struct CallbackObject
{
    virtual ~CallbackObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void Copy(void*);
};
struct CallbackContext { void* data; void* operation; };

struct UserProviderMember
{
    unsigned char data[0x10];
    UserProviderMember(void* user);
    ~UserProviderMember();
};

struct CallbackTargetMember
{
    CallbackContext* data0;
    void* data8;
    CallbackTargetMember(CallbackObject* callback);
    ~CallbackTargetMember();
};

struct CompressorMember
{
    unsigned char data[0x40];
    CompressorMember()
    {
        FUN_14264aed0(data);
    }
    ~CompressorMember();
};

struct Option { void* data; Option(void* arg) : data(arg) {} };
struct OwnedPointer
{
    void* pointer;
    void (*dispose)(void*);
    
    OwnedPointer() {}
    OwnedPointer(OwnedPointer*& result, OwnedPointer& handle, Option option);
    OwnedPointer(OwnedPointer*& result, void* request);
    ~OwnedPointer()
    {
        if (dispose != 0)
            dispose(pointer);
        pointer = 0;
    }
};

struct JobHandle { void* ptr; void* deleter; };
void FUN_1425ecd40(void*, JobHandle&);
JobHandle& FUN_1425eede0(JobHandle&, OwnedPointer&);
OwnedPointer& FUN_1425e0700(OwnedPointer&, void*);
OwnedPointer& FUN_142647d80(OwnedPointer&, OwnedPointer&, Option);
inline OwnedPointer::OwnedPointer(OwnedPointer*& result, void* request) { result = &FUN_1425e0700(*this, request); }
inline OwnedPointer::OwnedPointer(OwnedPointer*& result, OwnedPointer& handle, Option option) { result = &FUN_142647d80(*this, handle, option); }
namespace _impl {
class RefCount
{
public:
    virtual ~RefCount();
    std::atomic<long> count;
    RefCount() : count(0) { count.store(1); }
};
class SharedMutex : public RefCount
{
    unsigned char mutexData[0x28];
public:
    SharedMutex() { FUN_1425ddfa0(mutexData); }
    virtual ~SharedMutex();
    static void* operator new(size_t,void* ptr) { return ptr; }
};
}

struct DownloadFlowFunctor
{
    void* function;
    unsigned int data;
    unsigned int pad;
};

struct CallbackBindLocal : CbBase_14269a500
{
    void* vtable;
    __int64 data8;
    unsigned char data10;
    unsigned char pad11[7];
    void* innerPointer;
    void (*innerDispose)(void*);
    void* data28;
    __int64 data30;
    unsigned char pad38[8];
    void* data40;
    unsigned char data48;
    unsigned char reserved49[0x250 - 0x49];
    void* data250;
    unsigned char data258;
    unsigned char reserved259[0x458 - 0x259];
    void* target;
    DownloadFlowFunctor functor;
    CallbackBindLocal() : vtable(0), data8(0), data10(0), innerPointer(0), innerDispose(0), data28(0), data30(0), data40(0), data48(0), data250(0), data258(0), target(0) {}
    ~CallbackBindLocal()
    {
        vtable = (void*)DAT_143052170;
        if (innerDispose != 0)
            innerDispose(innerPointer);
    }
};

struct HttpResponseInfoLocal
{
    __int64 data0;
    __int64 data8;
    void* data10;
    unsigned char data18;
    unsigned char reserved19[0x220 - 0x19];
    void* extra;
    char text[0x208];
};

class CdpFileInfoRequest
{
public:
    unsigned char storage[0x22668];
    static void* operator new(size_t,void* ptr) { return ptr; }
    CdpFileInfoRequest(const void*, const void*, const CdpBranchIds&, unsigned int, const CbBase_14269a500&);
};

struct Platform { unsigned int value; Platform() : value(0) {} };
class DownloadFlow : public Sequence<ta::ThreadSafe,ta::ErrorPropagation>,
                     public _impl::Observable<_impl::AsyncOperation,BNetError>, public IDownloader
{
public:
    virtual ~DownloadFlow();
    void* fixedWorkMemory;
    bool data1b8;
    bool data1b9;
    unsigned short pad1ba;
    void* httpConnectionProvider;
    UserProviderMember userProvider;
    Record_14261b0e0 cdpFileLocation;
    unsigned int platform;
    unsigned int pad28c;
    void* buffer;
    __int64 bufferSize;
    void* data2a0;
    void* onOperationCompletedData;
    CallbackTargetMember callbackTarget;
    unsigned int data2c0;
    unsigned int pad2c4;
    void* data2c8;
    void* data2d0;
    __int64 data2d8;
    void* data2e0;
    void* data2e8;
    unsigned char reserved2f0[0x14a8 - 0x2f0];
    void* data14a8;
    void* data14b0;
    void* data14b8;
    CompressorMember compressor;
    void* data1500;
    void* data1508;
    void* data1510;
    void* data1518;
    void* data1520;
    unsigned char reserved1528[0x101928 - 0x1528];
    void* dataAt101928;
    void* sharedMutex;
    unsigned char dataAt101938;

    DownloadFlow(void* globalInfo, void* fixedWorkMemoryValue, void* httpConnectionProviderValue, void* user, Record_14261b0e0&& cdpFileLocationValue, Platform platformValue, void* bufferValue, __int64 bufferSizeValue, __int64 dataSizeValue, void* onOperationCompleted, CallbackObject* callback);
};

inline UserProviderMember::UserProviderMember(void* user)
{
    FUN_14264c010(data, user);
}

inline CallbackTargetMember::CallbackTargetMember(CallbackObject* callback)
{
    callback->Copy(this);
}

DownloadFlow::DownloadFlow(void* globalInfo, void* fixedWorkMemoryValue, void* httpConnectionProviderValue, void* user, Record_14261b0e0&& cdpFileLocationValue, Platform platformValue, void* bufferValue, __int64 bufferSizeValue, __int64 dataSizeValue, void* onOperationCompleted, CallbackObject* callback)
    : fixedWorkMemory(fixedWorkMemoryValue),
      data1b8(false), data1b9(false),
      httpConnectionProvider(httpConnectionProviderValue),
      userProvider(user),
      cdpFileLocation(static_cast<Record_14261b0e0&&>(cdpFileLocationValue)),
      platform(platformValue.value),
      buffer(bufferValue),
      bufferSize(bufferSizeValue),
      data2a0(0),
      onOperationCompletedData(*(void**)onOperationCompleted),
      callbackTarget(callback),
      data2c0(0),
      data2c8(0),
      data2d0(0),
      data2d8(dataSizeValue),
      data2e0(0),
      data2e8(0),
      data14a8(0),
      data14b0(0),
      data14b8(0),
      data1500(0),
      data1508(0),
      data1510(0),
      data1518(0),
      data1520(0),
      dataAt101928(0)
{
    sharedMutex = new (DAT_1465a34b8(sizeof(_impl::SharedMutex))) _impl::SharedMutex;
    dataAt101938 = 0;
    void* currentOperation = operation;
    callbackTarget.data0->operation = currentOperation;

    if (!bufferSizeValue)
    {
        HttpResponseInfoLocal responseInfo;
        responseInfo.data0 = -1;
        responseInfo.data10 = 0;
        responseInfo.data18 = 0;
        responseInfo.extra = 0;
        responseInfo.text[0] = 0;
        FUN_14261c780(this, 0x17000000000006LL, &responseInfo);
    }
    else
    {
        DownloadFlowFunctor functor;
        functor.function = (void*)&FUN_14261dbc0;
        functor.data = 0;
        CallbackBindLocal callbackBind;

        callbackBind.data8 = -1;
        callbackBind.data10 = 0;
        callbackBind.innerPointer = 0;
        callbackBind.innerDispose = 0;
        callbackBind.data28 = 0;
        callbackBind.data30 = -1;
        callbackBind.data40 = 0;
        callbackBind.data48 = 0;
        callbackBind.data250 = 0;
        callbackBind.data258 = 0;
        callbackBind.vtable = (void*)DAT_1430521a8;
        callbackBind.target = this;
        callbackBind.functor = functor;
        CdpFileInfoRequest* request = new (DAT_1465a34b8(sizeof(CdpFileInfoRequest))) CdpFileInfoRequest(globalInfo,user,cdpFileLocation.ids,platformValue.value,callbackBind);
        OwnedPointer* handlePtr;
        OwnedPointer requestPtr(handlePtr, request);
        OwnedPointer& handle = *handlePtr;
        OwnedPointer* connectionPtr;
        OwnedPointer transport(connectionPtr, handle, 0);
        OwnedPointer& connection = *connectionPtr;
        JobHandle job;
        FUN_1425ecd40(static_cast<IJobCollection*>(this), FUN_1425eede0(job, connection));
    }
}
}
}   // namespace f4m_14261b160
