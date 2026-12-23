// src/f4staging/f4blk_142600000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426043e0
namespace f4m_1426043e0 {
// bnet::Account::GameAccountExternalLink -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace FUN_14266d5e0 {
class GameAccountExternalLinkFlow;
}
using FUN_14266d5e0::GameAccountExternalLinkFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x14266d5e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace FUN_14266d5e0 {
class GameAccountExternalLinkFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                const ExternalAuthInfo& auth, Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace FUN_14266d5e0
using FUN_14266d5e0::GameAccountExternalLinkFlow;

// _impl::UniquePtrFactory::Create<GameAccountExternalLinkFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<GameAccountExternalLinkFlow> FUN_1426016b0(GameAccountExternalLinkFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform FUN_1425de000();

class Account {
public:
    static AsyncOperationProxy GameAccountExternalLink(
        const User& user, const ExternalAuthInfo& auth,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* DAT_1466a3978;


bnet::AsyncOperationProxy bnet::Account::GameAccountExternalLink(
    const User& user, const ExternalAuthInfo& auth,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = FUN_1425de000();
    Service* service = DAT_1466a3978;
    Service* jobsOwner = DAT_1466a3978;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkFlow* flow = new (DAT_1465a34b8(sizeof(GameAccountExternalLinkFlow))) GameAccountExternalLinkFlow(gi, service ? &service->m_http : 0, user, auth, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkFlow> owned = FUN_1426016b0(flow);
    GameAccountExternalLinkFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = DAT_1466a3978->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_1426043e0

// @f4 0x142604530
namespace f4m_142604530 {
// bnet::Account::FUN_142604530 -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace FUN_14266a1d0 {
class GameAccountExternalLinkFlow;
}
using FUN_14266a1d0::GameAccountExternalLinkFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x14266d5e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace FUN_14266a1d0 {
class GameAccountExternalLinkFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                const ExternalAuthInfo& auth, Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace FUN_14266a1d0
using FUN_14266a1d0::GameAccountExternalLinkFlow;

// _impl::UniquePtrFactory::Create<GameAccountExternalLinkFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<GameAccountExternalLinkFlow> FUN_142601680(GameAccountExternalLinkFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform FUN_1425de000();

class Account {
public:
    static AsyncOperationProxy FUN_142604530(
        const User& user, const ExternalAuthInfo& auth,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* DAT_1466a3978;


bnet::AsyncOperationProxy bnet::Account::FUN_142604530(
    const User& user, const ExternalAuthInfo& auth,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = FUN_1425de000();
    Service* service = DAT_1466a3978;
    Service* jobsOwner = DAT_1466a3978;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkFlow* flow = new (DAT_1465a34b8(sizeof(GameAccountExternalLinkFlow))) GameAccountExternalLinkFlow(gi, service ? &service->m_http : 0, user, auth, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkFlow> owned = FUN_142601680(flow);
    GameAccountExternalLinkFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = DAT_1466a3978->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142604530

// @f4 0x142604680
namespace f4m_142604680 {
// bnet::Account::FUN_142604680 -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace FUN_14266e0a0 {
class AnonymousAuthenticationFlow;
}
using FUN_14266e0a0::AnonymousAuthenticationFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<AnonymousAuthenticationFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x142654240) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace FUN_14266e0a0 {
class AnonymousAuthenticationFlow : public FlowBase, public Source {
public:
    AnonymousAuthenticationFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const char* name,
                                Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace FUN_14266e0a0
using FUN_14266e0a0::AnonymousAuthenticationFlow;

// _impl::UniquePtrFactory::Create<AnonymousAuthenticationFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<AnonymousAuthenticationFlow> FUN_1426016e0(AnonymousAuthenticationFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform FUN_1425de000();

class Account {
public:
    static AsyncOperationProxy FUN_142604680(
        const char* name,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* DAT_1466a3978;


bnet::AsyncOperationProxy bnet::Account::FUN_142604680(
    const char* name,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = FUN_1425de000();
    Service* service = DAT_1466a3978;
    Service* jobsOwner = DAT_1466a3978;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    AnonymousAuthenticationFlow* flow = new (DAT_1465a34b8(sizeof(AnonymousAuthenticationFlow))) AnonymousAuthenticationFlow(gi, service ? &service->m_http : 0, name, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<AnonymousAuthenticationFlow> owned = FUN_1426016e0(flow);
    AnonymousAuthenticationFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = DAT_1466a3978->m_jobs;
    jobs.Add(UniquePtr<AnonymousAuthenticationFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142604680

// @f4 0x1426047c0
namespace f4m_1426047c0 {
// bnet::Account::GameAccountExternalLink -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace FUN_142668cb0 {
class GameAccountExternalLinkExtraFlow;
}
using FUN_142668cb0::GameAccountExternalLinkExtraFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkExtraFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow this overload starts (constructor 0x142668cb0, not in the shared symbol map): the sibling's flow
// arguments plus one extra after the authentication info. The class sits in a scope named with that address
// placeholder so its undefined constructor symbol binds there.
namespace FUN_142668cb0 {
class GameAccountExternalLinkExtraFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkExtraFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                     const ExternalAuthInfo& auth, const void* extra, Platform platform,
                                     IJobCollection& jobs, const OnOperationCompleted& done,
                                     const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace FUN_142668cb0
using FUN_142668cb0::GameAccountExternalLinkExtraFlow;

// _impl::UniquePtrFactory::Create<...> for that flow (not in the shared symbol map)
UniquePtr<GameAccountExternalLinkExtraFlow> FUN_142601740(GameAccountExternalLinkExtraFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform FUN_1425de000();

class Account {
public:
    static AsyncOperationProxy FUN_1426047c0(
        const User& user, const ExternalAuthInfo& auth, const void* extra,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* DAT_1466a3978;


// FUN_1426047c0: the Account::GameAccountExternalLink overload (sibling 0x142604920) that passes one extra argument
// through to its flow.
bnet::AsyncOperationProxy bnet::Account::FUN_1426047c0(
    const User& user, const ExternalAuthInfo& auth, const void* extra,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = FUN_1425de000();
    Service* service = DAT_1466a3978;
    Service* jobsOwner = DAT_1466a3978;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkExtraFlow* flow = new (DAT_1465a34b8(sizeof(GameAccountExternalLinkExtraFlow))) GameAccountExternalLinkExtraFlow(gi, service ? &service->m_http : 0, user, auth, extra, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkExtraFlow> owned = FUN_142601740(flow);
    GameAccountExternalLinkExtraFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = DAT_1466a3978->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkExtraFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_1426047c0

// @f4 0x142604920
namespace f4m_142604920 {
// bnet::Account::FUN_142604920 -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace FUN_142669760 {
class GameAccountExternalLinkFlow;
}
using FUN_142669760::GameAccountExternalLinkFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x14266d5e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace FUN_142669760 {
class GameAccountExternalLinkFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                const ExternalAuthInfo& auth, Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace FUN_142669760
using FUN_142669760::GameAccountExternalLinkFlow;

// _impl::UniquePtrFactory::Create<GameAccountExternalLinkFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<GameAccountExternalLinkFlow> FUN_142601710(GameAccountExternalLinkFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform FUN_1425de000();

class Account {
public:
    static AsyncOperationProxy FUN_142604920(
        const User& user, const ExternalAuthInfo& auth,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* DAT_1466a3978;


bnet::AsyncOperationProxy bnet::Account::FUN_142604920(
    const User& user, const ExternalAuthInfo& auth,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = FUN_1425de000();
    Service* service = DAT_1466a3978;
    Service* jobsOwner = DAT_1466a3978;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkFlow* flow = new (DAT_1465a34b8(sizeof(GameAccountExternalLinkFlow))) GameAccountExternalLinkFlow(gi, service ? &service->m_http : 0, user, auth, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkFlow> owned = FUN_142601710(flow);
    GameAccountExternalLinkFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = DAT_1466a3978->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142604920

// @f4 0x142604a70
namespace f4m_142604a70 {
// bnet::Account::FUN_142604a70 -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace FUN_14265a790 {
class AnonymousAuthenticationFlow;
}
using FUN_14265a790::AnonymousAuthenticationFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<AnonymousAuthenticationFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x142654240) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace FUN_14265a790 {
class AnonymousAuthenticationFlow : public FlowBase, public Source {
public:
    AnonymousAuthenticationFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const char* name,
                                Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace FUN_14265a790
using FUN_14265a790::AnonymousAuthenticationFlow;

// _impl::UniquePtrFactory::Create<AnonymousAuthenticationFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<AnonymousAuthenticationFlow> FUN_142601770(AnonymousAuthenticationFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform FUN_1425de000();

class Account {
public:
    static AsyncOperationProxy FUN_142604a70(
        const char* name,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* DAT_1466a3978;


bnet::AsyncOperationProxy bnet::Account::FUN_142604a70(
    const char* name,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = FUN_1425de000();
    Service* service = DAT_1466a3978;
    Service* jobsOwner = DAT_1466a3978;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    AnonymousAuthenticationFlow* flow = new (DAT_1465a34b8(sizeof(AnonymousAuthenticationFlow))) AnonymousAuthenticationFlow(gi, service ? &service->m_http : 0, name, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<AnonymousAuthenticationFlow> owned = FUN_142601770(flow);
    AnonymousAuthenticationFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = DAT_1466a3978->m_jobs;
    jobs.Add(UniquePtr<AnonymousAuthenticationFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142604a70

// @f4 0x142604bb0
namespace f4m_142604bb0 {
// src: RTTI AccountInfoRequest in 0x142604bb0
struct CbBase_1426603d0;

namespace bnet
{
    struct GlobalInfo
    {
    };

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class AccountInfoRequest
    {
    public:
        AccountInfoRequest(const void* globalInfo, void* requestData,
            const CbBase_1426603d0& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        AccountInfoRequest* request;
        void (*destroy)(AccountInfoRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy FUN_1425f5910(OwnedRequest&& request);
    };

    extern RequestDispatcher* DAT_1466a3978;
    OwnedRequest FUN_1425e0700(AccountInfoRequest* request);

    AsyncOperationProxy FUN_142604bb0(void* requestData, const CbBase_1426603d0& callback)
    {
        GlobalInfo globalInfo;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(AccountInfoRequest::RequestStorageSize))
                AccountInfoRequest(&globalInfo, requestData, callback)));
    }
}
}   // namespace f4m_142604bb0

// @f4 0x142604c60
namespace f4m_142604c60 {
// src: RTTI TwitchAccountInfoRequest in 0x142604c60
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class TwitchAccountInfoRequest_FUN_14265db00
    {
    public:
        TwitchAccountInfoRequest_FUN_14265db00(const GlobalInfo& globalInfo, const char* account,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        TwitchAccountInfoRequest_FUN_14265db00* request;
        void (*destroy)(TwitchAccountInfoRequest_FUN_14265db00* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy FUN_1425f5910(OwnedRequest&& request);
    };

    extern RequestDispatcher* DAT_1466a3978;
    OwnedRequest FUN_1425e0700(TwitchAccountInfoRequest_FUN_14265db00* request);

    AsyncOperationProxy FUN_142604c60(const char* account, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(TwitchAccountInfoRequest_FUN_14265db00::RequestStorageSize))
                TwitchAccountInfoRequest_FUN_14265db00(globalInfo, account, callback)));
    }
}
}   // namespace f4m_142604c60

// @f4 0x142604d10
namespace f4m_142604d10 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);
extern int FUN_1425de000();

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace FUN_142656110
    {
        struct Job
        {
            Job(Tag akTag, Session* apSession, int aiArg1, int aiPrelude, const void* apArg2);

            char data[0x22668];
        };
    }
    using FUN_142656110::Job;

    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy FUN_142604d10(Session* apSession, int aiArg1, const void* apArg2)
{
    int nPrelude = FUN_1425de000();
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(Tag(), apSession, aiArg1, nPrelude, apArg2)));
}
}
}   // namespace f4m_142604d10

// @f4 0x142604de0
namespace f4m_142604de0 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t val;
    ~AsyncOperationProxy();
};
}

typedef void* (*BnetAllocFn)(size_t size);
typedef void (*BnetFreeFn)(void* ptr);
extern BnetAllocFn DAT_1465a34b8;
extern BnetFreeFn DAT_1465a34c0;
extern int32_t FUN_1425de000();

namespace FUN_142650410 {
struct RequestObj {
    uint8_t data[0x22668];
    void* operator new(size_t, void* p) { return p; }
    RequestObj(void* a1, void* a2, void* a3, int32_t a4, void* a5);
};
}

namespace FUN_1425e0700 {
struct SmartPtr {
    void* ptr;
    void (*deleter)(void*);

    SmartPtr(void* p);
    ~SmartPtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}



struct RequestMgr {
    bnet::AsyncOperationProxy FUN_1425f5910(const FUN_1425e0700::SmartPtr& sp);
};

extern RequestMgr* DAT_1466a3978;

bnet::AsyncOperationProxy FUN_142604de0(void* a1, void* a2, void* a3) {
    int32_t id = FUN_1425de000();
    uint8_t tag;
    void* mem = DAT_1465a34b8(sizeof(FUN_142650410::RequestObj));
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::SmartPtr(new (mem) FUN_142650410::RequestObj(&tag, a1, a2, id, a3)));
}
}   // namespace f4m_142604de0

// @f4 0x142604fc0
namespace f4m_142604fc0 {
// src: RTTI RecoverPasswordRequest in 0x142604fc0
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class RecoverPasswordRequest
    {
    public:
        RecoverPasswordRequest(const char* host, const char* username, const char* token);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        RecoverPasswordRequest* request;
        void (*destroy)(RecoverPasswordRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy FUN_1425f5910(OwnedRequest&& request);
    };

    extern RequestDispatcher* DAT_1466a3978;
    OwnedRequest FUN_1425e0700(RecoverPasswordRequest* request);

    AsyncOperationProxy FUN_142604fc0(const char* username, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(RecoverPasswordRequest::RequestStorageSize))
                RecoverPasswordRequest(reinterpret_cast<const char*>(&globalInfo), username, reinterpret_cast<const char*>(&callback))));
    }
}
}   // namespace f4m_142604fc0
