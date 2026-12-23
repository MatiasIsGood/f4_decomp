// src/f4staging/f4blk_1425d0000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1425dfcd0
namespace f4m_1425dfcd0 {
// src: PC_PDB_2019 0x1425dfcd0
// Target: bnet::InternalUser::Logout(class bnet::User const &)  [FUN_1425dfcd0]

namespace bnet_std { struct void_t; }

namespace bnet {

class HttpResponseInfo;
class User;
enum BNetError {};

template <typename T1, typename T2> class Callback {
public:
    virtual ~Callback() {}
    char _pad[0x8];
};

template <typename C, typename F> class CallbackWrapper : public C {
public:
    char _pad[0x440];
};

namespace _impl {
class AsyncOperation;
template <typename A, typename E> class Observable { char _pad[0x20]; };
template <typename O> class Observer {
public:
    ~Observer() { Release(); }
    void Release();
    void* _pad[4];
};
}

class AsyncOperationProxy : public _impl::Observer< _impl::Observable<_impl::AsyncOperation, BNetError> > {
public:
    AsyncOperationProxy() {}
    AsyncOperationProxy(const AsyncOperationProxy& r) : _impl::Observer< _impl::Observable<_impl::AsyncOperation, BNetError> >(r) {}
};

class InternalUser {
public:
    AsyncOperationProxy FUN_1425dfaf0(const User& user, const Callback<bnet_std::void_t, HttpResponseInfo>& callback);
};

}

struct LogoutFunctor {
    LogoutFunctor() {}
};
bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, LogoutFunctor> FUN_1425de660(LogoutFunctor&& functor);

void __cdecl FUN_1425dfcd0(bnet::InternalUser* pthis, const bnet::User& user)
{
    pthis->FUN_1425dfaf0(user, FUN_1425de660(LogoutFunctor()));
}
}   // namespace f4m_1425dfcd0

// @f4 0x1425dfd90
namespace f4m_1425dfd90 {
extern uint8_t* DAT_1466a3978;
extern uint64_t FUN_14259b740(const char*);

// The text the request is made from. Its destructor has nothing to do.
struct RequestText
{
    virtual ~RequestText() {}

    uint8_t data[1096];
};

extern RequestText FUN_1425de6b0(void*);

struct Request;
extern void FUN_142597100(Request*);

// Sent as soon as it is made.
struct Request
{
    Request(int64_t* a1, int kind, const RequestText& text);
    ~Request() { FUN_142597100(this); }

    uint8_t data[32];
};

extern void FUN_1425dfcd0(void*, void*);

void FUN_1425dfd90(int64_t* a1)
{
    uint64_t s498;
    long n = _InterlockedOr((long*)((uint8_t*)(uintptr_t)a1[0] + 0x15d0), 0);
    if (n == 0 &&
        DAT_1466a3978 != 0 &&
        *(char*)(DAT_1466a3978 + 0x1b11c) != 0 &&
        FUN_14259b740((const char*)(DAT_1466a3978 + 0x1b090)) != 0)
    {
        Request(a1, 0, FUN_1425de6b0(&s498));
    }
    FUN_1425dfcd0((void*)(uintptr_t)a1[0], (void*)a1);
}
}   // namespace f4m_1425dfd90
