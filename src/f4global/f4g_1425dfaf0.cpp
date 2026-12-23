#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <type_traits>

namespace bnet_std {
struct void_t {};
}

namespace bnet {
// src: PDB 1.10.155
class User;
class HttpResponseInfo;
template <class Result, class Info> class Callback;
typedef Callback<bnet_std::void_t, HttpResponseInfo> LogoutCallback;

enum BNetError : int;
namespace _impl {
class AsyncOperation;
template <class T, class Error> class Observable;

template <class T>
class Observer {
public:
    void Release();

private:
    void* context;
    T* source;
    Observer* previous;
    Observer* next;
};
}

class Allocator {
public:
    void* (*allocate)(size_t);
};

namespace _impl {
class Memory {
    static Allocator s_allocator;

public:
    static void* Allocate(size_t size) { return s_allocator.allocate(size); }
};
}
}

// src: reasoned from the observable base and the handle's release on scope exit
struct Source;
class Handle : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
    explicit Handle(Source*);
    ~Handle() { Release(); }
};

namespace bnet {
class AsyncOperationProxy;
extern "C" void FUN_1425ada40(AsyncOperationProxy*, const Handle*);

class AsyncOperationProxy {
public:
    explicit AsyncOperationProxy(const Handle& handle) { FUN_1425ada40(this, &handle); }
    ~AsyncOperationProxy();

private:
    _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > observer;
};
}

// src: reasoned from the job and operation subobjects shared by both flows
struct Source {
    std::aligned_storage<0x50, 8>::type operationState;
};

namespace bnet {
struct Job {
    std::aligned_storage<0x120, 8>::type jobState;
};

struct Flow : Job, Source {};
struct JobOwner;

class LogoutFlow : public Flow {
public:
    // Q14: The constructor does not retain the temporary argument addresses.
    __declspec(noalias) LogoutFlow(void*, void*, void*, void**, JobOwner*);
};
}

class LogoutFlow : public bnet::Flow {
public:
    LogoutFlow(void*, void**);
};

namespace bnet {
// src: reasoned from the ownership transfer to the job queue
struct FlowPtr {
    Flow* flow;
    void (*destroy)(Flow*);

    ~FlowPtr()
    {
        if (flow)
            destroy(flow);
    }
};

// Q14: The ownership factory keeps no reference to its return storage.
__declspec(noalias) FlowPtr FUN_1425de4e0(Flow*);

struct QueuedJob {
    Flow* flow;
    void (*destroy)(Flow*);

    QueuedJob(FlowPtr&& job) : flow(job.flow), destroy(job.destroy)
    {
        job.flow = nullptr;
        job.destroy = nullptr;
    }
};

struct JobQueue {
    virtual void Submit(QueuedJob&& job);
    std::aligned_storage<0x398, 8>::type queueState;
};

struct Service {
    void* context;
};

struct JobOwner {
    void* jobs;
};

struct Runtime : Service, JobOwner {
    JobQueue queue;
    _impl::AsyncOperation* operations;
};

extern "C" Runtime* DAT_1466a3978;

// src: PDB 1.10.155
class InternalUser {
public:
    AsyncOperationProxy Logout(const User& user, const LogoutCallback& callback);

private:
    std::aligned_storage<0x15d0, 8>::type userState;
    long logoutPending;
};

// src: PDB 1.10.155
AsyncOperationProxy InternalUser::Logout(const User& user, const LogoutCallback& callback)
{
    if (!_InterlockedExchange(&logoutPending, 1)) {
        Runtime* runtime = DAT_1466a3978;
        void* operations = &runtime->operations;
        bnet_std::void_t result;
        FlowPtr job = FUN_1425de4e0(new (_impl::Memory::Allocate(sizeof(LogoutFlow)))
            LogoutFlow(const_cast<User*>(&user), &result,
                static_cast<JobOwner*>(runtime), &operations,
                reinterpret_cast<JobOwner*>(const_cast<LogoutCallback*>(&callback))));
        Handle handle(job.flow);
        JobQueue& queue = DAT_1466a3978->queue;
        queue.Submit(static_cast<FlowPtr&&>(job));
        return AsyncOperationProxy(handle);
    } else {
        void* operations = &DAT_1466a3978->operations;
        FlowPtr job = FUN_1425de4e0(new (_impl::Memory::Allocate(sizeof(::LogoutFlow)))
            ::LogoutFlow(&operations,
                reinterpret_cast<void**>(const_cast<LogoutCallback*>(&callback))));
        Handle handle(job.flow);
        JobQueue& queue = DAT_1466a3978->queue;
        queue.Submit(static_cast<FlowPtr&&>(job));
        return AsyncOperationProxy(handle);
    }
}
}
