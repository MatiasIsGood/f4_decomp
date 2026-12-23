// src/f4staging/f4blk_142620000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>

// @f4 0x142620100
namespace f4m_142620100 {
struct Object {
    uint8_t pad0[0x3c0];
    long value;
};

long FUN_142620100(Object* obj)
{
    return _InterlockedOr(&obj->value, 0);
}
}   // namespace f4m_142620100

// @f4 0x142620120
namespace f4m_142620120 {
struct Obj {
    char m_pad_0x0[0x3a0];
    void* m_value;
};

void* FUN_142620120(Obj* self) { return self->m_value; }
}   // namespace f4m_142620120

// @f4 0x142620130
namespace f4m_142620130 {
struct Owner_142620130
{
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
    uint16_t* begin; 
    uint64_t unk170; 
    uint16_t* end; 
    uint64_t unk180; 
    uint16_t fallback; 
};

uint16_t* FUN_142620130(Owner_142620130* self)
{
    uint16_t* begin = self->begin;
    uint16_t* end = self->end;
    if ((uint64_t)(end - begin) > 0)
        return begin;
    return &self->fallback;
}
}   // namespace f4m_142620130

// @f4 0x142620150
namespace f4m_142620150 {
void* FUN_142620150(void* value)
{
    return value;
}
}   // namespace f4m_142620150

// @f4 0x142620160
namespace f4m_142620160 {
// Always true (a trivial override).
bool FUN_142620160()
{
    return true;
}
}   // namespace f4m_142620160

// @f4 0x142620170
namespace f4m_142620170 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_142620170(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_142620170

// @f4 0x142620180
namespace f4m_142620180 {
uint32_t FUN_142620180(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x242);
}
}   // namespace f4m_142620180

// @f4 0x142620190
namespace f4m_142620190 {
uint32_t FUN_14264bd50(uint32_t* out);

// Reasoned: calls FUN_14264bd50 with a scratch output (its argument is not used).
uint32_t FUN_142620190(void*)
{
    uint32_t scratch;
    return FUN_14264bd50(&scratch);
}
}   // namespace f4m_142620190

// @f4 0x1426201c0
namespace f4m_1426201c0 {
// FUN_1426201c0: a member of bnet::FileDownloader (it sits among the FileDownloader functions and is called from
// one). Creates a request through the client, marks it and hands it the completion callback, then gives the request
// to the executor if there is one, else starts it directly.

namespace bnet
{
    // src: reasoned (an owning pointer with a deleter function: {object, deleter})
    template <class T>
    struct UniquePtr
    {
        typedef void (*Deleter)(T*);

        UniquePtr() : pObject(0), pDeleter(0) {}

        template <class U>
        UniquePtr(UniquePtr<U>&& arOther) : pObject(arOther.pObject), pDeleter((Deleter)arOther.pDeleter)
        {
            arOther.pObject = 0;
            arOther.pDeleter = 0;
        }

        ~UniquePtr()
        {
            if (pDeleter)
                pDeleter(pObject);
        }

        UniquePtr& operator=(UniquePtr&& arOther)
        {
            Deleter pOldDeleter = pDeleter;
            pDeleter = arOther.pDeleter;
            arOther.pDeleter = pOldDeleter;
            T* pOldObject = pObject;
            pObject = arOther.pObject;
            arOther.pObject = pOldObject;
            arOther.Reset();
            return *this;
        }

        void Reset()
        {
            if (pDeleter)
                pDeleter(pObject);
            pObject = 0;
        }

        T* operator->() const { return pObject; }

        T* pObject;          // 00
        Deleter pDeleter;    // 08
    };

    struct Callback;

    // src: reasoned (the client's request object, reduced)
    class Request
    {
    public:
        virtual ~Request();
        virtual void Start();

        char unk08[8];
        bool bOwnedByDownloader;           // 10
        UniquePtr<Callback> spCallback;    // 18
    };

    class DownloadRequest : public Request
    {
    };

    // src: reasoned (the HTTP client interface: slot 4 creates a request)
    class Client
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual UniquePtr<DownloadRequest> CreateRequest();
    };

    // src: reasoned (the request executor: slot 3 runs a request)
    class Executor
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Execute(UniquePtr<Request>& arRequest);
    };

    // src: reasoned (bnet::FileDownloader: its neighbouring functions are members; reduced)
    class FileDownloader
    {
    public:
        void FUN_1426201c0(UniquePtr<Callback>&& arCallback);

        char unk000[0x3A8];
        Client* pClient;          // 3A8
        char unk3B0[8];
        Executor* pExecutor;      // 3B8
    };

    void FileDownloader::FUN_1426201c0(UniquePtr<Callback>&& arCallback)
    {
        UniquePtr<DownloadRequest> spRequest = pClient->CreateRequest();
        DownloadRequest* pRequest = spRequest.pObject;
        pRequest->bOwnedByDownloader = true;
        pRequest->spCallback = std::move(arCallback);
        UniquePtr<Request> spBase(std::move(spRequest));
        if (pExecutor)
            pExecutor->Execute(spBase);
        else
            spBase->Start();
    }
}
}   // namespace f4m_1426201c0

// @f4 0x1426202a0
namespace f4m_1426202a0 {
extern "C" __declspec(dllimport) int __stdcall WinHttpReadData(void* request, void* buffer, unsigned long toRead, unsigned long* bytesRead);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

struct HttpRequest_1426202a0;
void FUN_14261f5a0(HttpRequest_1426202a0* self);

static const uint32_t& Min_1426202a0(const uint32_t& a, const uint32_t& b)
{
    return a < b ? a : b;
}

struct HttpRequest_1426202a0
{
    char pad0[0x388];
    char* buffer;           // 0x388
    uint32_t expected;      // 0x390
    char pad1[0x3e0 - 0x394];
    void* request;          // 0x3e0
    uint32_t received;      // 0x3e8
    uint32_t error;         // 0x3ec

    void FUN_1426202a0(uint32_t count);
};

void HttpRequest_1426202a0::FUN_1426202a0(uint32_t count)
{
    if (expected - received != 0)
    {
        uint32_t remaining = expected - received;
        if (!WinHttpReadData(request, buffer + received, Min_1426202a0(remaining, count), 0))
        {
            unsigned long err = GetLastError();
            if (error == 0 && err != 0)
            {
                error = err;
                FUN_14261f5a0(this);
            }
        }
    }
}
}   // namespace f4m_1426202a0

// @f4 0x142620320
namespace f4m_142620320 {
// src: PDB 1.10.155
// bnet::ta::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>::OnError(Job*, ErrorPropagation)
//
// Reads the job's 64-bit state word twice under a full barrier: the first read decides whether the
// error has to be reported at all, the second hands the observed value to the sequence's error handler.
// Reproducing the two hand-written barrier loops (an interlocked OR with an empty mask) is what keeps
// the compare-exchange shape and the handler call's vtable slot.

namespace bnet
{
namespace ta
{

struct NonThreadSafe { };
struct ErrorPropagation { };

class Job
{
public:
    long long pad0;
    volatile __int64 state;     // 0x08
};

class Sequence
{
public:
    virtual void OnJobStarted();
    virtual void OnJobFinished();
    virtual void OnJobCancelled();
    virtual void OnJobSucceeded();
    virtual void OnErrorReported(__int64 state);
};

} // namespace ta
} // namespace bnet

void FUN_142620320(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace f4m_142620320

// @f4 0x142620370
namespace f4m_142620370 {
// src: reasoned name unknown; kept as the placeholder.
// Starts the object's job once: makes a task, hands it the argument, notifies the object, then gives the task
// to the executor (or runs it in place when there is none).

class Task142620370
{
public:
    virtual void v00();
    virtual void Run();

    uint8_t unk08[0x28 - 0x08];
    void* pArg;
};

typedef void (*TaskDeleter142620370)(Task142620370* p);

// A task pointer that owns the task through its deleter.
struct TaskPtr142620370
{
    TaskPtr142620370(TaskPtr142620370& other) : pTask(other.pTask), pDeleter(other.pDeleter)
    {
        other.pTask = 0;
        other.pDeleter = 0;
    }
    ~TaskPtr142620370()
    {
        if (pDeleter)
            pDeleter(pTask);
    }

    Task142620370* pTask;
    TaskDeleter142620370 pDeleter;
};

// The same handle, seen through its base type.
struct TaskBasePtr142620370
{
    TaskBasePtr142620370(TaskPtr142620370& other) : pTask(other.pTask), pDeleter(other.pDeleter)
    {
        other.pTask = 0;
        other.pDeleter = 0;
    }
    ~TaskBasePtr142620370()
    {
        if (pDeleter)
            pDeleter(pTask);
    }

    Task142620370* pTask;
    TaskDeleter142620370 pDeleter;
};

class TaskFactory142620370
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual TaskPtr142620370 Create();
};

class TaskExecutor142620370
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void Submit(TaskBasePtr142620370& arTask);
};

class Job142620370
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void OnStart(void* apArg);

    void FUN_142620370(void* apArg);

    uint8_t unk08[0x160 - 0x08];
    volatile long iStarted;
    uint8_t unk164[0x3a8 - 0x164];
    TaskFactory142620370* pFactory;
    uint8_t unk3b0[0x3b8 - 0x3b0];
    TaskExecutor142620370* pExecutor;
};

void Job142620370::FUN_142620370(void* apArg)
{
    if (_InterlockedExchange(&iStarted, 1) == 0)
    {
        TaskPtr142620370 task = pFactory->Create();
        task.pTask->pArg = apArg;
        OnStart(apArg);
        TaskBasePtr142620370 moved(task);
        if (pExecutor)
            pExecutor->Submit(moved);
        else
            moved.pTask->Run();
    }
}
}   // namespace f4m_142620370

// @f4 0x142620460
namespace f4m_142620460 {
struct Object;

struct Object
{
    uint8_t pad0[0x3e0];
    void* m3e0; // +0x3e0
    uint8_t pad3e8[0x4];
    int m3ec; // +0x3ec
};

void FUN_14261f5a0(void*);
extern "C" __declspec(dllimport) int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void*, int);

void FUN_142620460(Object* apArg1)
{
    int result = WinHttpQueryDataAvailable(apArg1->m3e0, 0);
    if (result == 0)
    {
        int result2 = GetLastError();
        if (apArg1->m3ec == 0 && result2 != 0)
        {
            apArg1->m3ec = result2;
            FUN_14261f5a0(apArg1);
            return;
        }
    }
}
}   // namespace f4m_142620460

// @f4 0x1426204b0
namespace f4m_1426204b0 {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* request, unsigned long* bytes);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

extern uint64_t DAT_14306bc58;

struct HttpRequest_1426204b0;
void FUN_14261f5a0(HttpRequest_1426204b0* self);
void FUN_142620370(HttpRequest_1426204b0* self, uint64_t code);
void FUN_1426209b0(HttpRequest_1426204b0* self, uint64_t count);

struct HttpRequest_1426204b0
{
    char pad0[0x390];
    uint32_t expected;      // 0x390
    char pad1[4];
    uint64_t pending;       // 0x398
    uint64_t owner;         // 0x3a0
    char pad2[0x3c0 - 0x3a8];
    long state;             // 0x3c0
    char pad3[0x3e0 - 0x3c4];
    void* request;          // 0x3e0
    uint32_t received;      // 0x3e8
    uint32_t error;         // 0x3ec
    char pad5[0x3fc - 0x3f0];
    long done;              // 0x3fc

    void FUN_1426204b0(uint32_t count);
};

void HttpRequest_1426204b0::FUN_1426204b0(uint32_t count)
{
    if (count != 0)
    {
        received += count;
        FUN_1426209b0(this, count);
        if (expected - received != 0)
        {
            if (!WinHttpQueryDataAvailable(request, 0))
            {
                unsigned long err = GetLastError();
                if (error == 0 && err != 0)
                {
                    error = err;
                    FUN_14261f5a0(this);
                }
            }
        }
        else
        {
            _InterlockedExchange(&done, 1);
            if (pending == 0)
            {
                _InterlockedExchange(&state, 4);
                FUN_14261f5a0(this);
            }
        }
    }
    else if (owner == DAT_14306bc58)
    {
        pending = received;
        _InterlockedExchange(&done, 1);
    }
    else if (pending > 0)
    {
        FUN_142620370(this, 0x17000000000005ULL);
    }
    else
    {
        _InterlockedExchange(&done, 1);
    }
}
}   // namespace f4m_1426204b0

// @f4 0x1426205b0
namespace f4m_1426205b0 {
typedef void* HINTERNET;
extern "C" __declspec(dllimport) int __stdcall WinHttpReceiveResponse(HINTERNET hRequest, void* lpReserved);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

namespace bnet {

// src: PDB 1.10.155
class FileDownloader {
public:
    void FUN_14261f5a0();

private:
    void OnSendRequestComplete();

    char pad[0x3e0];
    HINTERNET m_hRequest;       // src: reasoned
    char pad2[4];
    unsigned long m_errorCode;  // src: reasoned
};

void FileDownloader::OnSendRequestComplete()
{
    if (!WinHttpReceiveResponse(m_hRequest, NULL)) {
        unsigned long error = GetLastError();
        if (m_errorCode == 0 && error != 0) {
            m_errorCode = error;
            FUN_14261f5a0();
        }
    }
}

}
}   // namespace f4m_1426205b0

// @f4 0x142620600
namespace f4m_142620600 {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* request, unsigned long* bytesAvailable);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;

// Logs a formatted message on the "BDK Network" channel.
void FUN_14261f040(int level, const wchar_t* format, ...);

// L"Reading file: %ls"
extern const wchar_t DAT_143052678[];

// Wide-character buffer with its storage range.
struct WideBuffer
{
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    size_t Capacity() const { return end - first; }
};

class HttpFileRequest
{
public:
    virtual ~HttpFileRequest();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Fail(uint64_t error);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    WideBuffer path;
    uint64_t unk180;
    wchar_t emptyPath[4];
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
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
    void* file;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    void* request;
    uint32_t unk3e8;
    uint32_t lastError;
    uint32_t unk3f0;
    long closing;
    long unk3f8;

    // Closes the request handle once.
    void FUN_14261f5a0();

    const wchar_t* GetPath() const { return path.Capacity() > 0 ? path.first : emptyPath; }

    void SetError(unsigned long error)
    {
        if (lastError == 0 && error != 0)
        {
            lastError = error;
            FUN_14261f5a0();
        }
    }

    void FUN_142620600();
};

// Starts reading the response data, logging the file name; fails when no file is open.
void HttpFileRequest::FUN_142620600()
{
    if (!file)
    {
        Fail(0x17000000000002);
        return;
    }
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 2 && DAT_1438b09d8 >= 1)
        FUN_14261f040(2, DAT_143052678, GetPath());
    if (!WinHttpQueryDataAvailable(request, 0))
        SetError(GetLastError());
}
}   // namespace f4m_142620600

// @f4 0x1426206e0
namespace f4m_1426206e0 {
struct Buffer_1426206e0;

size_t FUN_14259b760(const char* string);
void FUN_142620720(Buffer_1426206e0* buffer, const char* data, size_t size);

void FUN_1426206e0(Buffer_1426206e0* buffer, const char* string)
{
    FUN_142620720(buffer, string, FUN_14259b760(string) + 1);
}
}   // namespace f4m_1426206e0

// @f4 0x142620900
namespace f4m_142620900 {
namespace bnet {

class FileDownloader
{
public:
    static void CALLBACK FUN_142620900(HINTERNET internet, DWORD_PTR context, DWORD status, LPVOID information, DWORD informationLength);

private:
    void OnSendRequestComplete();
    void FUN_1426202a0(uint32_t bytesAvailable);
    void FUN_142620460();
    void FUN_1426204b0(uint32_t bytesRead);
    void FUN_14261f5a0();

    void Fail(uint32_t newError)
    {
        if (!error && newError)
        {
            error = newError;
            FUN_14261f5a0();
        }
    }

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380;
    uint8_t* buffer;                // 0x388
    uint32_t bufferSize;            // 0x390
    uint32_t unk394;
    uint64_t unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8;
    HINTERNET connection;           // 0x3d0
    uint64_t unk3d8;
    HINTERNET request;              // 0x3e0
    uint32_t bytesReceived;         // 0x3e8
    uint32_t error;                 // 0x3ec
    uint32_t unk3f0;
    volatile long closing;          // 0x3f4
    volatile long busy;             // 0x3f8
};

// Status callback of the download's HTTP request (set with WinHttpSetStatusCallback).
void CALLBACK FileDownloader::FUN_142620900(HINTERNET, DWORD_PTR context, DWORD status, LPVOID information, DWORD informationLength)
{
    FileDownloader* downloader = reinterpret_cast<FileDownloader*>(context);
    switch (status)
    {
    case WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE:
        downloader->OnSendRequestComplete();
        break;
    case WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE:
        downloader->FUN_142620460();
        break;
    case WINHTTP_CALLBACK_STATUS_DATA_AVAILABLE:
        downloader->FUN_1426202a0(*static_cast<DWORD*>(information));
        break;
    case WINHTTP_CALLBACK_STATUS_READ_COMPLETE:
        downloader->FUN_1426204b0(informationLength);
        break;
    case WINHTTP_CALLBACK_STATUS_REQUEST_ERROR:
        downloader->Fail(static_cast<WINHTTP_ASYNC_RESULT*>(information)->dwError);
        break;
    case WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING:
        if (*static_cast<HINTERNET*>(information) == downloader->request)
        {
            _InterlockedExchange(&downloader->busy, 0);
            downloader->request = NULL;
        }
        break;
    }
}

}
}   // namespace f4m_142620900

// @f4 0x1426209b0
namespace f4m_1426209b0 {
extern unsigned char DAT_143052510[];
extern unsigned char DAT_14306bc58[];
extern unsigned char DAT_1438b09d4[];
extern unsigned char DAT_1438b09d8[];
extern unsigned char DAT_1465a22c8[];
void FUN_14261f040(int, __int64, __int64);

__int64 FUN_1426209b0(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 t12;
    v1002 = (__int64)((__int64)(*(__int64*)DAT_14306bc58));
    v1003 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 928) != v1002) {
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 920));
        if ((unsigned __int64)(v1004) < (unsigned __int64)((__int64)(a1))) {
            if ((__int64)(*(__int64*)DAT_1465a22c8) != (__int64)0) {
                if ((int)(*(int*)DAT_1438b09d4) <= (int)2) {
                    if ((int)(*(int*)DAT_1438b09d8) >= (int)1) {
                        auto t2 = *(__int64*)((char*)((__int64)(a0)) + 360);
                        v1005 = (__int64)(t2);
                        auto t1 = *(__int64*)((char*)((__int64)(a0)) + 376);
                        v1006 = (__int64)(t1);
                        v1007 = (__int64)(v1006 - v1005);
                        v1008 = (__int64)(v1007 >> (__int64)1);
                        if (v1008 <= 0 && v1008 >= 0) {
                            v1005 = (__int64)((__int64)(a0) + (__int64)392);
                        }
                        v1009 = (__int64)((__int64)DAT_143052510);
                        v1010 = (unsigned int)((int)2);
                        FUN_14261f040((int)((int)(v1010)), (__int64)(v1009), (__int64)(v1005));
                    }
                }
            }
            v1024 = (__int64)(*(__int64*)((char*)(v1003)));
            v1025 = (__int64)((__int64)562949953421313);
            v1026 = (__int64)(v1003);
            t12 = (__int64)((__int64 (*)(__int64, __int64))(*(__int64*)((char*)(v1024) + 32)))((__int64)(v1026), (__int64)(v1025));
            return (__int64)(t12);
        } else {
          v1002 = (__int64)(v1004 - (__int64)(a1));
          *(__int64*)((char*)((__int64)(a0)) + 920) = (__int64)(v1002);
        }
    }
    return (__int64)(v1002);
}
}   // namespace f4m_1426209b0

// @f4 0x142620b30
namespace f4m_142620b30 {
extern "C" void* memcpy(void* dst, const void* src, size_t n);
extern "C" void* memset(void* dst, int value, size_t n);

namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std {
template <class T, class Allocator>
class vector
{
public:
    void resize(size_t newSize);
    size_t capacity() const { return end - first; }

    T* first;           // 0x00
    T* last;            // 0x08
    T* end;             // 0x10
};
}

// A byte string that keeps its first 0xff characters in an inline buffer until it outgrows it.
class SmallString_142620b30
{
public:
    void FUN_142620b30(size_t length);

    std::vector<char, bnet::_impl::StdAllocator<char> > heap;   // 0x00
    size_t length;                                              // 0x18
    char buffer[0x100];                                         // 0x20
};

void SmallString_142620b30::FUN_142620b30(size_t newLength)
{
    if (heap.capacity())
    {
        heap.resize(newLength + 1);
        length = newLength;
        return;
    }
    if (newLength > 0xff)
    {
        heap.resize(newLength + 1);
        memcpy(heap.first, buffer, length + 1);
        length = newLength;
        return;
    }
    if (newLength > length)
    {
        memset(buffer + length, 0, newLength - length + 1);
        length = newLength;
        return;
    }
    buffer[newLength] = 0;
    length = newLength;
}
}   // namespace f4m_142620b30

// @f4 0x142620c40
namespace f4m_142620c40 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142620d30(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142620c40(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142620d30);
}
}   // namespace f4m_142620c40

// @f4 0x142620c70
namespace f4m_142620c70 {
struct CallbackRecord;
void FUN_142620d60(CallbackRecord* record);

typedef std::unique_ptr<CallbackRecord, void (*)(CallbackRecord*)> CallbackRecordPtr;

CallbackRecordPtr FUN_142620c70(CallbackRecord* record)
{
    return CallbackRecordPtr(record, FUN_142620d60);
}
}   // namespace f4m_142620c70

// @f4 0x142620cc0
namespace f4m_142620cc0 {
struct Resource;

void FUN_142622320(Resource* resource);

// Imported memory release routine.
extern void (*DAT_1465a34c0)(void* memory);

// Releases what the resource holds, then frees the resource itself.
void FUN_142620cc0(Resource* resource)
{
    if (resource)
    {
        FUN_142622320(resource);
        DAT_1465a34c0(resource);
    }
}
}   // namespace f4m_142620cc0

// @f4 0x142620cf0
namespace f4m_142620cf0 {
extern "C" void* DAT_1465a34c0;

struct FUN_142620cf0_Struct {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" void FUN_142620cf0(FUN_142620cf0_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void (*callback)(void*) = self->unk08;
    if (callback != nullptr) {
        callback(self->unk00);
    }
    self->unk00 = nullptr;
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_142620cf0

// @f4 0x142620d30
namespace f4m_142620d30 {
extern void* DAT_1465a34c0;

void FUN_142622320(void* apArg1);

void FUN_142620d30(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142622320(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142620d30

// @f4 0x142620d60
namespace f4m_142620d60 {
extern "C" void* DAT_1465a34c0;

struct FUN_142620cf0_Struct {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" void FUN_142620d60(FUN_142620cf0_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void (*callback)(void*) = self->unk08;
    if (callback != nullptr) {
        callback(self->unk00);
    }
    self->unk00 = nullptr;
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_142620d60

// @f4 0x142620da0
namespace f4m_142620da0 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x12bd00-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* FUN_142620da0()
{
    void* memory = DAT_1465a34b8(0x12bd00);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142620da0

// @f4 0x142620de0
namespace f4m_142620de0 {
extern void* (*DAT_1465a34b8)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Pair2 {
    void* a; void* b;
    Pair2(Pair2& o) : a(o.a), b(o.b) { o.a = 0; o.b = 0; }
};

// src: reasoned
class Node28 {
public:
    Pair2 head;
    void* v0;
    void* v1;
    void* v2;
    Node28(Pair2& h, void* x, void* y, void* z) : head(h), v0(x), v1(y), v2(z) {}
    static void* operator new(size_t size) throw() { return DAT_1465a34b8(size); }
};

// src: reasoned
Node28* FUN_142620de0(Pair2* h, void** x, void** y, void** z) throw() {
    return new Node28(*h, *x, *y, *z);
}
}   // namespace f4m_142620de0

// @f4 0x142620e60
namespace f4m_142620e60 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void FUN_142620e60(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf0);
        if (!(value131 == 0)) {
            DAT_1465a34c0(value131);
            *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x100) = static_cast<uint64_t>(0);
        }
        const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value591 == 0)) {
            DAT_1465a34c0(value591);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
        }
    }
}
}   // namespace f4m_142620e60

// @f4 0x142620ee0
namespace f4m_142620ee0 {
struct OwnedBlock_142620ee0
{
    void* data;       
    void* unk08;      
    void* unk10;      
};

extern void (*DAT_1465a34c0)(void*);

void FUN_142620ee0(OwnedBlock_142620ee0* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            DAT_1465a34c0(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace f4m_142620ee0

// @f4 0x142620f10
namespace f4m_142620f10 {
extern "C" void* DAT_1465a34c0;

struct Cls_142620f10 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    uint8_t unk18[0x58];
    void* ptr70;
    void* ptr78;
    void* ptr80;
};

extern "C" void FUN_142620f10(Cls_142620f10* self)
{
    if (self == nullptr) {
        return;
    }
    void* p70 = self->ptr70;
    if (p70 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p70);
        self->ptr70 = nullptr;
        self->ptr78 = nullptr;
        self->ptr80 = nullptr;
    }
    void* p00 = self->ptr00;
    if (p00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace f4m_142620f10

// @f4 0x142620fb0
namespace f4m_142620fb0 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142620fb0 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142620fb0 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142620fb0 inner;         // 0x18
};

void FUN_142620fb0(Outer142620fb0* self, Inner142620fb0* other)
{
    self->hasValue = true;

    Inner142620fb0& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142620fb0* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_142620fb0
