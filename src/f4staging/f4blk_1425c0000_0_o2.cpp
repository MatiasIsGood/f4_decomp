// src/f4staging/f4blk_1425c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <vector>
#include "BSSpinLock.h"
#include <stdint.h>
#include <utility>

// @f4 0x1425c0000
namespace f4m_1425c0000 {
// src: PC_PDB_2019 0x1425c0000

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

class Callback_1425c0000 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425c0000> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425c0000::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425c0000

// @f4 0x1425c0070
namespace f4m_1425c0070 {
// src: PC_PDB_2019 0x1425c0070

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

class Callback_1425c0070 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425c0070> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425c0070::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425c0070

// @f4 0x1425c00e0
namespace f4m_1425c00e0 {
// src: PC_PDB_2019 0x1425c00e0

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

class Callback_1425c00e0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425c00e0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425c00e0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425c00e0

// @f4 0x1425c0150
namespace f4m_1425c0150 {
bool FUN_14259b540(const char* apExpression, const char* apMessage, const char* apFile, int aiLine);

namespace BSPlatform { class BSBNetAccountManager; }

struct AccountCallbackBind
{
    void* vtable;
    int64_t iOperationId;
    char cPad10;
    char kResult[7];
    void* pUserData;
    char kResponse[0x448 - 0x20];
    BSPlatform::BSBNetAccountManager* pTarget;
    void (*pfnCallback)(BSPlatform::BSBNetAccountManager* apTarget, int64_t aiOperationId, const char* apResult, void* apUserData, const char* apResponse);

    void FUN_1425c0150();
};

void AccountCallbackBind::FUN_1425c0150()
{
    if (iOperationId == -1)
    {
        if (FUN_14259b540("this->GetOperationId() != INVALID_OPERATION_ID", "OperationId not set.", "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/CallbackBind.h", 0x3c))
            __debugbreak();
    }
    pfnCallback(pTarget, iOperationId, kResult, pUserData, kResponse);
}
}   // namespace f4m_1425c0150

// @f4 0x1425c01b0
namespace f4m_1425c01b0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425c01b0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425c01b0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425c01b0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425c01b0 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425c01b0
void CallbackBind_1425c01b0::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425c01b0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425c01b0

// @f4 0x1425c0270
namespace f4m_1425c0270 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425c0270 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425c0270() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425c0270() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425c0270 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425c0270
void CallbackBind_1425c0270::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425c0270 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425c0270

// @f4 0x1425c0330
namespace f4m_1425c0330 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425c0330 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425c0330() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425c0330() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425c0330 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425c0330
void CallbackBind_1425c0330::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425c0330 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425c0330

// @f4 0x1425c03f0
namespace f4m_1425c03f0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425c03f0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425c03f0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425c03f0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425c03f0 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0xbb8];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425c03f0
void CallbackBind_1425c03f0::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425c03f0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425c03f0

// @f4 0x1425c04b0
namespace f4m_1425c04b0 {
struct OperationResult
{
    uint8_t payload[0x428];
};

typedef void (*OperationCallback)(void* context, uint64_t operationId,
    bool success, void* userData, const OperationResult& result);

struct OnlineOperation
{
    const void* dispatch;
    uint64_t operationId;
    bool hasResult;
    bool success;
    void* userData;
    OperationResult result;
    void* callbackContext;
    OperationCallback callback;

    void FUN_1425c04b0();
};

extern const char DAT_143038710[];
bool FUN_14259b540(const char* expression, const char* message, const char* filename, int line);

void OnlineOperation::FUN_1425c04b0()
{
    if (operationId == static_cast<uint64_t>(-1) &&
        FUN_14259b540("this->GetOperationId() != INVALID_OPERATION_ID",
            "OperationId not set.", DAT_143038710, 60))
    {
        __debugbreak();
    }

    if (!hasResult)
        success = false;
    callback(callbackContext, operationId, success, userData, result);
}
}   // namespace f4m_1425c04b0

// @f4 0x1425c0520
namespace f4m_1425c0520 {
extern "C" void FUN_1425be300(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1425c0520(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1425be300(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1425c0520

// @f4 0x1425c05a0
namespace f4m_1425c05a0 {
class CallbackBind_1425c05a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c05a0Ptr
{
public:
    ~CallbackBind_1425c05a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c05a0* m_ptr;
    void (*m_deleter)(CallbackBind_1425c05a0*);
};

CallbackBind_1425c05a0Ptr FUN_1425b8590(const CallbackBind_1425c05a0& source);
FUN_142590ef0 FUN_1425b9c80(CallbackBind_1425c05a0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c05a0.
class CallbackBind_1425c05a0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PC_PDB_2019 0x1425c05a0
FUN_142590ef0 CallbackBind_1425c05a0::Clone() const
{
    return FUN_1425b9c80(FUN_1425b8590(*this));
}
}   // namespace f4m_1425c05a0

// @f4 0x1425c0600
namespace f4m_1425c0600 {
class CallbackBind_1425c0600;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdce0
{
public:
    ~FUN_1425bdce0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0600Ptr
{
public:
    ~CallbackBind_1425c0600Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0600* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0600*);
};

CallbackBind_1425c0600Ptr FUN_1425b8750(const CallbackBind_1425c0600& source);
FUN_1425bdce0 FUN_1425b9ce0(CallbackBind_1425c0600Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0600.
class CallbackBind_1425c0600
{
public:
    virtual FUN_1425bdce0 Clone() const;
};

// src: PC_PDB_2019 0x1425c0600
FUN_1425bdce0 CallbackBind_1425c0600::Clone() const
{
    return FUN_1425b9ce0(FUN_1425b8750(*this));
}
}   // namespace f4m_1425c0600

// @f4 0x1425c0660
namespace f4m_1425c0660 {
class CallbackBind_1425c0660;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdd20
{
public:
    ~FUN_1425bdd20();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0660Ptr
{
public:
    ~CallbackBind_1425c0660Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0660* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0660*);
};

CallbackBind_1425c0660Ptr FUN_1425b8880(const CallbackBind_1425c0660& source);
FUN_1425bdd20 FUN_1425b9d40(CallbackBind_1425c0660Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0660.
class CallbackBind_1425c0660
{
public:
    virtual FUN_1425bdd20 Clone() const;
};

// src: PC_PDB_2019 0x1425c0660
FUN_1425bdd20 CallbackBind_1425c0660::Clone() const
{
    return FUN_1425b9d40(FUN_1425b8880(*this));
}
}   // namespace f4m_1425c0660

// @f4 0x1425c06c0
namespace f4m_1425c06c0 {
class CallbackBind_1425c06c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdd60
{
public:
    ~FUN_1425bdd60();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c06c0Ptr
{
public:
    ~CallbackBind_1425c06c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c06c0* m_ptr;
    void (*m_deleter)(CallbackBind_1425c06c0*);
};

CallbackBind_1425c06c0Ptr FUN_1425b89b0(const CallbackBind_1425c06c0& source);
FUN_1425bdd60 FUN_1425b9da0(CallbackBind_1425c06c0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c06c0.
class CallbackBind_1425c06c0
{
public:
    virtual FUN_1425bdd60 Clone() const;
};

// src: PC_PDB_2019 0x1425c06c0
FUN_1425bdd60 CallbackBind_1425c06c0::Clone() const
{
    return FUN_1425b9da0(FUN_1425b89b0(*this));
}
}   // namespace f4m_1425c06c0

// @f4 0x1425c0720
namespace f4m_1425c0720 {
class CallbackBind_1425c0720;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdda0
{
public:
    ~FUN_1425bdda0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0720Ptr
{
public:
    ~CallbackBind_1425c0720Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0720* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0720*);
};

CallbackBind_1425c0720Ptr FUN_1425b8ae0(const CallbackBind_1425c0720& source);
FUN_1425bdda0 FUN_1425b9e00(CallbackBind_1425c0720Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0720.
class CallbackBind_1425c0720
{
public:
    virtual FUN_1425bdda0 Clone() const;
};

// src: PC_PDB_2019 0x1425c0720
FUN_1425bdda0 CallbackBind_1425c0720::Clone() const
{
    return FUN_1425b9e00(FUN_1425b8ae0(*this));
}
}   // namespace f4m_1425c0720

// @f4 0x1425c0780
namespace f4m_1425c0780 {
class CallbackBind_1425c0780;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdde0
{
public:
    ~FUN_1425bdde0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0780Ptr
{
public:
    ~CallbackBind_1425c0780Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0780* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0780*);
};

CallbackBind_1425c0780Ptr FUN_1425b8c80(const CallbackBind_1425c0780& source);
FUN_1425bdde0 FUN_1425b9e60(CallbackBind_1425c0780Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0780.
class CallbackBind_1425c0780
{
public:
    virtual FUN_1425bdde0 Clone() const;
};

// src: PC_PDB_2019 0x1425c0780
FUN_1425bdde0 CallbackBind_1425c0780::Clone() const
{
    return FUN_1425b9e60(FUN_1425b8c80(*this));
}
}   // namespace f4m_1425c0780

// @f4 0x1425c07e0
namespace f4m_1425c07e0 {
extern void* (*DAT_1465a34b8)(size_t);   // bnet allocation hook

namespace bnet {

// src: PC_PDB_2019 (layout: m_ptr, m_deleter)
template <class T>
class UniquePtr
{
public:
    template <class U>
    UniquePtr(UniquePtr<U>&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
    {
        arOther.m_ptr = 0;
        arOther.m_deleter = 0;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    T* m_ptr;                       // 0x00
    void (*m_deleter)(void*);       // 0x08
};

// bnet::UniquePtr of the base class, named after its destructor.
class FUN_1425bdc60
{
public:
    template <class U>
    FUN_1425bdc60(UniquePtr<U>&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
    {
        arOther.m_ptr = 0;
        arOther.m_deleter = 0;
    }
    ~FUN_1425bdc60();

    void* m_ptr;                    // 0x00
    void (*m_deleter)(void*);       // 0x08
};

namespace _impl {
struct UniquePtrFactory
{
    template <class T>
    static UniquePtr<T> Create(T* apObject);
};
}

// src: PC_PDB_2019 (class key, size 0x430); only what this function needs
struct ExternalAuthInfo
{

    virtual ~ExternalAuthInfo();
    virtual FUN_1425bdc60 Clone() const = 0;

protected:
    ExternalAuthInfo(const ExternalAuthInfo& arOther);

    char acData[0x428];
};

// src: PC_PDB_2019 (class key, size 0x430)
struct SteamExternalAuthInfo : public ExternalAuthInfo
{
    virtual FUN_1425bdc60 Clone() const;
};

// src: PC_PDB_2019 0x1425c07e0
FUN_1425bdc60 SteamExternalAuthInfo::Clone() const
{
    // allocated through the bnet allocation hook, then handed to a UniquePtr
    return _impl::UniquePtrFactory::Create(new (DAT_1465a34b8(sizeof(SteamExternalAuthInfo))) SteamExternalAuthInfo(*this));
}

}
}   // namespace f4m_1425c07e0

// @f4 0x1425c0890
namespace f4m_1425c0890 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void ConstructDefaultItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            new (pItem) T();
    }
};

namespace BSPlatform
{
class BSEntitlement
{
public:
    BSEntitlement();
    ~BSEntitlement();
    char cData[0x30];
};
}

// src: PC_PDB_2019 0x1425c0890
template class BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>;
}   // namespace f4m_1425c0890

// @f4 0x1425c08f0
namespace f4m_1425c08f0 {
// Copies the fixed list of 32-bit ids into the owner's growable id vector, reserving room for all of them first.
// The vector follows the Visual C++ 2012 std::vector<unsigned int> layout and inline growth code; its out-of-line
// reallocation helpers are FUN_1425c2090 (reallocate to a capacity) and FUN_1425c2130 (reserve room for more).

struct IdVector
{
	void FUN_1425c2090(size_t a_capacity);
	void FUN_1425c2130(size_t a_count);

	size_t capacity() const { return end - first; }
	size_t max_size() const { return (size_t)-1 / sizeof(uint32_t); }

	void reserve(size_t a_count)
	{
		if (capacity() < a_count) {
			if (max_size() < a_count)
				std::_Xlength_error("vector<T> too long");
			FUN_1425c2090(a_count);
		}
	}

	bool inside(const uint32_t* a_value) const { return a_value < last && first <= a_value; }

	void push_back(const uint32_t& a_value)
	{
		if (inside(&a_value)) {
			size_t index = &a_value - first;
			if (last == end)
				FUN_1425c2130(1);
			if (last)
				*last = first[index];
			++last;
		} else {
			if (last == end)
				FUN_1425c2130(1);
			if (last)
				*last = a_value;
			++last;
		}
	}

	uint32_t* first;  // 00
	uint32_t* last;   // 08
	uint32_t* end;    // 10
};

struct IdListCopier
{
	void FUN_1425c08f0(size_t a_reserve);

	IdVector ids;      // 00
	size_t count;      // 18
	uint32_t list[1];  // 20
};

void IdListCopier::FUN_1425c08f0(size_t a_reserve)
{
	ids.reserve(a_reserve);
	for (size_t i = 0; i < count; ++i)
		ids.push_back(list[i]);
}
}   // namespace f4m_1425c08f0

// @f4 0x1425c09e0
namespace f4m_1425c09e0 {
extern "C" bool FUN_14259b540(const char* a, const char* b, void* c, uint32_t d);
extern "C" void* DAT_1430370d0;
extern "C" const char DAT_143037160[];

struct Cls_14257abf0 {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" void FUN_1425c09e0(Cls_14257abf0* self)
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
}   // namespace f4m_1425c09e0

// @f4 0x1425c0a80
namespace f4m_1425c0a80 {
// BSPlatform::BSEntitlement (48 bytes)
struct BSPlatform_BSEntitlement {
    // BSPlatform::BSEntitlement::~BSEntitlement  // src: modding community (Buffout 4 PDB)
    void FUN_1425be300();

    uint8_t bytes[48];
};

// BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>
struct BSPlatform_BSEntitlementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPlatform_BSEntitlementArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPlatform_BSEntitlement* item = &static_cast<BSPlatform_BSEntitlement*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1425be300();
        ++item;
    }
}
}   // namespace f4m_1425c0a80

// @f4 0x1425c0ad0
namespace f4m_1425c0ad0 {
struct Source_1425c0ad0 {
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
    uint32_t value; 
    uint8_t flag;   
};

struct Result_1425c0ad0 {
    uint32_t value; 
    uint8_t flag;   
};

struct Scratch_1425c0ad0 {
    decltype(((BSSpinLock*)0)->lockCount) value; 
    uint64_t unk08; 
};

Result_1425c0ad0* FUN_1425c0ad0(Source_1425c0ad0* source, Result_1425c0ad0* result)
{
    Scratch_1425c0ad0 scratch;
    uint8_t flag = source->flag;
    scratch.value = 0;
    result->flag = flag;
    if (source->flag) {
        result->value = source->value;
    }
    return result;
}
}   // namespace f4m_1425c0ad0

// @f4 0x1425c0b20
namespace f4m_1425c0b20 {
extern const char DAT_1430370d0[];      // source file name used by the asserts
extern const char DAT_143037118[];      // assert message
extern const char DAT_143037160[];      // assert message

// Assertion handler: returns true to break into the debugger.
bool FUN_14259b540(const char* expression, const char* message, const char* file, int line);

struct Holder_1425c0b20
{
    uint32_t pad00;
    uint8_t hasData;    // 0x04

    Holder_1425c0b20* FUN_1425c0b20();
};

Holder_1425c0b20* Holder_1425c0b20::FUN_1425c0b20()
{
    if (!hasData)
    {
        if (FUN_14259b540("HasData()", DAT_143037118, DAT_1430370d0, 0xca))
            __debugbreak();
    }
    if (!hasData)
    {
        if (FUN_14259b540("HasData()", DAT_143037160, DAT_1430370d0, 0x142))
            __debugbreak();
    }
    if (!hasData)
    {
        if (FUN_14259b540("HasData()", DAT_143037160, DAT_1430370d0, 0x147))
            __debugbreak();
    }
    return this;
}
}   // namespace f4m_1425c0b20

// @f4 0x1425c0be0
namespace f4m_1425c0be0 {
struct CallbackView1425c0be0
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

void *FUN_1425c0be0(const CallbackView1425c0be0 *callback)
{
    return callback->value;
}
}   // namespace f4m_1425c0be0

// @f4 0x1425c0bf0
namespace f4m_1425c0bf0 {
// A block whose fifth pointer slot sits at offset 0x28.
struct OwnedBlockD {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the block's pointer field at 0x28.
void* FUN_1425c0bf0(OwnedBlockD* self)
{
    return self->unk28;
}
}   // namespace f4m_1425c0bf0

// @f4 0x1425c0c00
namespace f4m_1425c0c00 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    void* unk28;
};

void* FUN_1425c0c00(C* self)
{
    return self->unk28;
}
}   // namespace f4m_1425c0c00

// @f4 0x1425c0c10
namespace f4m_1425c0c10 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    void* unk28;
};

void* FUN_1425c0c10(C* self)
{
    return self->unk28;
}
}   // namespace f4m_1425c0c10

// @f4 0x1425c0c20
namespace f4m_1425c0c20 {
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockK {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* FUN_1425c0c20(OwnedBlockK* self)
{
    return self->unk18;
}
}   // namespace f4m_1425c0c20

// @f4 0x1425c0c30
namespace f4m_1425c0c30 {
// Answers the block's secondary link.
void* FUN_1425c0c30(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c30

// @f4 0x1425c0c40
namespace f4m_1425c0c40 {
// Answers the block's secondary link.
void* FUN_1425c0c40(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c40

// @f4 0x1425c0c50
namespace f4m_1425c0c50 {
// Answers the block's secondary link.
void* FUN_1425c0c50(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c50

// @f4 0x1425c0c60
namespace f4m_1425c0c60 {
// Answers the block's secondary link.
void* FUN_1425c0c60(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c60

// @f4 0x1425c0c70
namespace f4m_1425c0c70 {
// Answers the block's secondary link.
void* FUN_1425c0c70(void** block)
{
    return block[1];
}
}   // namespace f4m_1425c0c70

// @f4 0x1425c0c80
namespace f4m_1425c0c80 {
struct BethesdaNetOptionalData32 {
    uint32_t data;
    bool hasData;
};

extern const char DAT_1430370d0[];
extern const char DAT_143037160[];

bool FUN_14259b540(const char* expression, const char* message, const char* sourceFile, int line);

// src: reasoned name from the HasData assertions and the 32-bit optional payload.
uint32_t* GetBethesdaNetOptionalData32(BethesdaNetOptionalData32* optional)
{
    if (!optional->hasData && FUN_14259b540("HasData()", DAT_143037160, DAT_1430370d0, 322)) {
        __debugbreak();
    }
    if (!optional->hasData && FUN_14259b540("HasData()", DAT_143037160, DAT_1430370d0, 327)) {
        __debugbreak();
    }
    return &optional->data;
}
}   // namespace f4m_1425c0c80

// @f4 0x1425c0cf0
namespace f4m_1425c0cf0 {
extern "C" bool FUN_14259b540(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_14257ae30 {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" Cls_14257ae30* FUN_1425c0cf0(Cls_14257ae30* self)
{
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_1425c0cf0

// @f4 0x1425c0e10
namespace f4m_1425c0e10 {
namespace bnet {
struct SteamExternalAuthInfo;

bool FUN_1425c0e10(const SteamExternalAuthInfo*)
{
    return false;
}
}
}   // namespace f4m_1425c0e10

// @f4 0x1425c0e20
namespace f4m_1425c0e20 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_1425c0e20() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_1425c0e20() const
{
    return current - start != 0;
}
}   // namespace f4m_1425c0e20

// @f4 0x1425c0e30
namespace f4m_1425c0e30 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_1425c0e30() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_1425c0e30() const
{
    return current - start != 0;
}
}   // namespace f4m_1425c0e30

// @f4 0x1425c0e40
namespace f4m_1425c0e40 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_1425c0e40() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_1425c0e40() const
{
    return current - start != 0;
}
}   // namespace f4m_1425c0e40

// @f4 0x1425c0e50
namespace f4m_1425c0e50 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_1425c0e50() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_1425c0e50() const
{
    return current - start != 0;
}
}   // namespace f4m_1425c0e50

// @f4 0x1425c0e60
namespace f4m_1425c0e60 {
class TESForm {
public:
    bool FUN_1425c0e60();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425c0e60()
{
    return vtable != unk08;
}
}   // namespace f4m_1425c0e60

// @f4 0x1425c0e70
namespace f4m_1425c0e70 {
class TESForm {
public:
    bool FUN_1425c0e70();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425c0e70()
{
    return vtable != unk08;
}
}   // namespace f4m_1425c0e70

// @f4 0x1425c0e80
namespace f4m_1425c0e80 {
// FUN_1425c0e80: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0e80 {
    Result_1425c0e80();
    Result_1425c0e80(const Result_1425c0e80& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0e80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0e80 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0e80 FUN_1425c0e80(void* a_arg1, void* a_arg2);
};

Result_1425c0e80 Object_1425c0e80::FUN_1425c0e80(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0e80

// @f4 0x1425c0ea0
namespace f4m_1425c0ea0 {
// FUN_1425c0ea0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0ea0 {
    Result_1425c0ea0();
    Result_1425c0ea0(const Result_1425c0ea0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0ea0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0ea0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0ea0 FUN_1425c0ea0(void* a_arg1, void* a_arg2);
};

Result_1425c0ea0 Object_1425c0ea0::FUN_1425c0ea0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0ea0

// @f4 0x1425c0ec0
namespace f4m_1425c0ec0 {
// FUN_1425c0ec0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0ec0 {
    Result_1425c0ec0();
    Result_1425c0ec0(const Result_1425c0ec0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0ec0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0ec0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0ec0 FUN_1425c0ec0(void* a_arg1, void* a_arg2);
};

Result_1425c0ec0 Object_1425c0ec0::FUN_1425c0ec0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0ec0

// @f4 0x1425c0ee0
namespace f4m_1425c0ee0 {
// FUN_1425c0ee0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0ee0 {
    Result_1425c0ee0();
    Result_1425c0ee0(const Result_1425c0ee0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0ee0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0ee0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0ee0 FUN_1425c0ee0(void* a_arg1, void* a_arg2);
};

Result_1425c0ee0 Object_1425c0ee0::FUN_1425c0ee0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0ee0

// @f4 0x1425c0f00
namespace f4m_1425c0f00 {
// FUN_1425c0f00: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425c0f00 {
    Result_1425c0f00();
    Result_1425c0f00(const Result_1425c0f00& a_other);

    uint64_t unk00;  // 00
};

class Object_1425c0f00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425c0f00 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425c0f00 FUN_1425c0f00(void* a_arg1, void* a_arg2);
};

Result_1425c0f00 Object_1425c0f00::FUN_1425c0f00(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425c0f00

// @f4 0x1425c0f20
namespace f4m_1425c0f20 {
class CallbackBind_1425c0f20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0f20Ptr
{
public:
    ~CallbackBind_1425c0f20Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0f20* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0f20*);
};

CallbackBind_1425c0f20Ptr FUN_1425b8630(CallbackBind_1425c0f20& source);
FUN_142590ef0 FUN_1425b9c80(CallbackBind_1425c0f20Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c0f20.
class CallbackBind_1425c0f20
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PC_PDB_2019 0x1425c0f20
FUN_142590ef0 CallbackBind_1425c0f20::MakePtr()
{
    return FUN_1425b9c80(FUN_1425b8630(*this));
}
}   // namespace f4m_1425c0f20

// @f4 0x1425c0f80
namespace f4m_1425c0f80 {
namespace BSPlatform { class BSBNetAccountManager; }
namespace bnet {
class HttpResponseInfo;
class LegalDocument;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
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
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSBNetAccountManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425c0f80
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::MakePtr() {
    return bnet::_impl::UniquePtrFactory::StaticCast<LegalCallback>(bnet::CallbackFactory::Create<LegalCallbackBind, LegalCallbackBind>(std::move(*this)));
}
}   // namespace f4m_1425c0f80

// @f4 0x1425c0fe0
namespace f4m_1425c0fe0 {
class CallbackBind_1425c0fe0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdd20
{
public:
    ~FUN_1425bdd20();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425c0fe0Ptr
{
public:
    ~CallbackBind_1425c0fe0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425c0fe0* m_ptr;
    void (*m_deleter)(CallbackBind_1425c0fe0*);
};

CallbackBind_1425c0fe0Ptr FUN_1425b8920(CallbackBind_1425c0fe0& source);
FUN_1425bdd20 FUN_1425b9d40(CallbackBind_1425c0fe0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c0fe0.
class CallbackBind_1425c0fe0
{
public:
    virtual FUN_1425bdd20 MakePtr();
};

// src: PC_PDB_2019 0x1425c0fe0
FUN_1425bdd20 CallbackBind_1425c0fe0::MakePtr()
{
    return FUN_1425b9d40(FUN_1425b8920(*this));
}
}   // namespace f4m_1425c0fe0
