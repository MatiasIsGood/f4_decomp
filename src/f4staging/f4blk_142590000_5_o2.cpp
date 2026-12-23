// src/f4staging/f4blk_142590000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1425951d0
namespace f4m_1425951d0 {
// src: PC_PDB_2019 0x1425951d0

namespace bnet_std {
    struct void_t {};
}

namespace bnet {

class HttpResponseInfo {
    uint8_t pad[0x428];
};

class BNetError {
    uint8_t pad[8];
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(void*);

    template <class U>
    UniquePtr(UniquePtr<U>&& other)
        : m_ptr(other.m_ptr)
        , m_deleter(other.m_deleter) {
        other.m_ptr = nullptr;
        other.m_deleter = nullptr;
    }

    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
    }

    T* m_ptr;
    Deleter m_deleter;
};

class BaseCallback {
public:
    virtual ~BaseCallback();
    virtual void Slot1();
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;
    virtual void Slot3();
};

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback<T, U>> Clone() const = 0;

    uint64_t m_operationId;
    bool m_dataSet;
    T m_data;
    BNetError m_error;
    U m_status;
};

template <class T, class U>
UniquePtr<BaseCallback> Callback<T, U>::BaseClone() const {
    return Clone();
}

template UniquePtr<BaseCallback> Callback<bnet_std::void_t, HttpResponseInfo>::BaseClone() const;

} // namespace bnet
}   // namespace f4m_1425951d0

// @f4 0x142595240
namespace f4m_142595240 {
// src: PC_PDB_2019 0x142595240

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

class Callback_142595240 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595240> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595240::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595240

// @f4 0x1425952b0
namespace f4m_1425952b0 {
// src: PC_PDB_2019 0x1425952b0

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

class Callback_1425952b0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425952b0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425952b0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425952b0

// @f4 0x142595320
namespace f4m_142595320 {
// src: PC_PDB_2019 0x142595320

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

class Callback_142595320 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595320> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595320::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595320

// @f4 0x142595390
namespace f4m_142595390 {
// src: PC_PDB_2019 0x142595390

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

class Callback_142595390 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595390> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595390::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595390

// @f4 0x142595400
namespace f4m_142595400 {
// src: PC_PDB_2019 0x142595400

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

class Callback_142595400 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595400> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595400::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595400

// @f4 0x142595470
namespace f4m_142595470 {
// src: PC_PDB_2019 0x142595470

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

class Callback_142595470 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595470> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595470::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595470

// @f4 0x1425954e0
namespace f4m_1425954e0 {
// src: PC_PDB_2019 0x1425954e0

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

class Callback_1425954e0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425954e0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425954e0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425954e0

// @f4 0x142595550
namespace f4m_142595550 {
// src: PC_PDB_2019 0x142595550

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

class Callback_142595550 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142595550> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142595550::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142595550

// @f4 0x1425955c0
namespace f4m_1425955c0 {
bool FUN_14259b540(const char* apExpression, const char* apMessage, const char* apFile, int aiLine);

namespace BSPlatform { class BSModsManager; }

struct ModsCallbackBind
{
    void* vtable;
    int64_t iOperationId;
    char cPad10;
    char kResult[7];
    void* pUserData;
    char kResponse[0x448 - 0x20];
    BSPlatform::BSModsManager* pTarget;
    void (*pfnCallback)(BSPlatform::BSModsManager* apTarget, int64_t aiOperationId, const char* apResult, void* apUserData, const char* apResponse);

    void FUN_1425955c0();
};

void ModsCallbackBind::FUN_1425955c0()
{
    if (iOperationId == -1)
    {
        if (FUN_14259b540("this->GetOperationId() != INVALID_OPERATION_ID", "OperationId not set.", "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/CallbackBind.h", 0x3c))
            __debugbreak();
    }
    pfnCallback(pTarget, iOperationId, kResult, pUserData, kResponse);
}
}   // namespace f4m_1425955c0

// @f4 0x142595620
namespace f4m_142595620 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595620 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595620() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595620() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595620 {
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

// src: PC_PDB_2019 0x142595620
void CallbackBind_142595620::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595620 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595620

// @f4 0x1425956e0
namespace f4m_1425956e0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425956e0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425956e0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425956e0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425956e0 {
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

// src: PC_PDB_2019 0x1425956e0
void CallbackBind_1425956e0::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425956e0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425956e0

// @f4 0x1425957a0
namespace f4m_1425957a0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425957a0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425957a0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425957a0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425957a0 {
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

// src: PC_PDB_2019 0x1425957a0
void CallbackBind_1425957a0::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425957a0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425957a0

// @f4 0x142595860
namespace f4m_142595860 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595860 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595860() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595860() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595860 {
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

// src: PC_PDB_2019 0x142595860
void CallbackBind_142595860::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595860 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595860

// @f4 0x142595920
namespace f4m_142595920 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595920 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595920() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595920() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595920 {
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

// src: PC_PDB_2019 0x142595920
void CallbackBind_142595920::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595920 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595920

// @f4 0x1425959e0
namespace f4m_1425959e0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425959e0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425959e0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425959e0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425959e0 {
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

// src: PC_PDB_2019 0x1425959e0
void CallbackBind_1425959e0::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425959e0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425959e0

// @f4 0x142595aa0
namespace f4m_142595aa0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595aa0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595aa0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595aa0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595aa0 {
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

// src: PC_PDB_2019 0x142595aa0
void CallbackBind_142595aa0::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595aa0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595aa0

// @f4 0x142595b60
namespace f4m_142595b60 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_142595b60 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_142595b60() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_142595b60() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_142595b60 {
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

// src: PC_PDB_2019 0x142595b60
void CallbackBind_142595b60::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_142595b60 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_142595b60

// @f4 0x142595c20
namespace f4m_142595c20 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// The release hook the vectors' storage goes back through (a global function pointer).
typedef void (*FreeHook_142595c20)(void* a_block);
extern FreeHook_142595c20 DAT_1465a34c0;

// A vector laid out as the runtime's vector: first, last, end of storage.
struct HookVector_142595c20 : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void Tidy()
	{
		if (m_first) {
			_Orphan_all();
			DAT_1465a34c0(m_first);
			m_first = 0;
			m_last = 0;
			m_end = 0;
		}
	}
};

// One entry: a vector and three more words.
struct Entry_142595c20
{
	HookVector_142595c20 m_vector;  // 00
	void* m_unk18;                  // 18
	void* m_unk20;                  // 20
	void* m_unk28;                  // 28
};

// A count of entries followed by the entries themselves (the capacity is not known here).
struct EntryTable_142595c20
{
	void* m_unk00;                  // 00
	void* m_unk08;                  // 08
	void* m_unk10;                  // 10
	unsigned long long m_count;     // 18
	Entry_142595c20 m_entries[1];   // 20

	void FUN_142595c20();
};

// Frees every entry's vector storage (the count is left as it is).
void EntryTable_142595c20::FUN_142595c20()
{
	for (unsigned long long i = 0; i < m_count; ++i)
		m_entries[i].m_vector.Tidy();
}
}   // namespace f4m_142595c20

// @f4 0x142595c90
namespace f4m_142595c90 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142595c90 {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x40];
};

struct Sub_142595c90 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_142595c90(Cls_142595c90* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            Sub_142595c90* sub = reinterpret_cast<Sub_142595c90*>(p);
            if (sub->ptr != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(sub);
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(sub->ptr);
                sub->ptr = nullptr;
                sub->unk08 = 0;
                sub->unk10 = 0;
            }
            ++i;
            p += 0x40;
        } while (i < self->count);
    }
}
}   // namespace f4m_142595c90

// @f4 0x142595d00
namespace f4m_142595d00 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// The release hook the vectors' storage goes back through (a global function pointer).
typedef void (*FreeHook_142595c20)(void* a_block);
extern FreeHook_142595c20 DAT_1465a34c0;

// A vector laid out as the runtime's vector: first, last, end of storage.
struct HookVector_142595c20 : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void Tidy()
	{
		if (m_first) {
			_Orphan_all();
			DAT_1465a34c0(m_first);
			m_first = 0;
			m_last = 0;
			m_end = 0;
		}
	}
};

// One entry: a vector and nine more words.
struct Entry_142595d00
{
	HookVector_142595c20 m_vector;  // 00
	void* m_unk18;                  // 18
	void* m_unk20;                  // 20
	void* m_unk28;                  // 28
	void* m_unk30;                  // 30
	void* m_unk38;                  // 38
	void* m_unk40;                  // 40
	void* m_unk48;                  // 48
	void* m_unk50;                  // 50
	void* m_unk58;                  // 58
};

// A count of entries followed by the entries themselves (the capacity is not known here).
struct EntryTable_142595d00
{
	void* m_unk00;                  // 00
	void* m_unk08;                  // 08
	void* m_unk10;                  // 10
	unsigned long long m_count;     // 18
	Entry_142595d00 m_entries[1];   // 20

	void FUN_142595d00();
};

// Frees every entry's vector storage (the count is left as it is).
void EntryTable_142595d00::FUN_142595d00()
{
	for (unsigned long long i = 0; i < m_count; ++i)
		m_entries[i].m_vector.Tidy();
}
}   // namespace f4m_142595d00

// @f4 0x142595d70
namespace f4m_142595d70 {
// Frees the buffer of the vector at the start of every entry (through the module's free hook) and leaves each vector
// empty.

extern void (*DAT_1465a34c0)(void* a_memory);  // free hook

namespace std
{
	// The C++ runtime's container base as the game links it: _Orphan_all comes from the runtime DLL.
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

// The storage part of a std::vector with the module's allocator.
struct HookedVector : std::_Container_base0
{
	void Tidy()
	{
		if (first) {
			_Orphan_all();
			DAT_1465a34c0(first);
			first = 0;
			last = 0;
			end = 0;
		}
	}

	void* first;  // 00
	void* last;   // 08
	void* end;    // 10
};

struct VectorEntry
{
	HookedVector values;  // 00
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
};

struct VectorEntryTable
{
	void FUN_142595d70();

	uint64_t unk00;          // 00
	uint64_t unk08;          // 08
	uint64_t unk10;          // 10
	uint64_t count;          // 18
	VectorEntry entries[1];  // 20 (count entries)
};

void VectorEntryTable::FUN_142595d70()
{
	for (uint64_t i = 0; i < count; ++i)
		entries[i].values.Tidy();
}
}   // namespace f4m_142595d70

// @f4 0x142595df0
namespace f4m_142595df0 {
class CallbackBind_142595df0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595df0Ptr
{
public:
    ~CallbackBind_142595df0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595df0* m_ptr;
    void (*m_deleter)(CallbackBind_142595df0*);
};

CallbackBind_142595df0Ptr FUN_1425862f0(const CallbackBind_142595df0& source);
FUN_142590ef0 FUN_142588580(CallbackBind_142595df0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595df0.
class CallbackBind_142595df0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PC_PDB_2019 0x142595df0
FUN_142590ef0 CallbackBind_142595df0::Clone() const
{
    return FUN_142588580(FUN_1425862f0(*this));
}
}   // namespace f4m_142595df0

// @f4 0x142595e50
namespace f4m_142595e50 {
class CallbackBind_142595e50;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590f30
{
public:
    ~FUN_142590f30();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595e50Ptr
{
public:
    ~CallbackBind_142595e50Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595e50* m_ptr;
    void (*m_deleter)(CallbackBind_142595e50*);
};

CallbackBind_142595e50Ptr FUN_1425864b0(const CallbackBind_142595e50& source);
FUN_142590f30 FUN_1425885e0(CallbackBind_142595e50Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595e50.
class CallbackBind_142595e50
{
public:
    virtual FUN_142590f30 Clone() const;
};

// src: PC_PDB_2019 0x142595e50
FUN_142590f30 CallbackBind_142595e50::Clone() const
{
    return FUN_1425885e0(FUN_1425864b0(*this));
}
}   // namespace f4m_142595e50

// @f4 0x142595eb0
namespace f4m_142595eb0 {
class CallbackBind_142595eb0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590f70
{
public:
    ~FUN_142590f70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595eb0Ptr
{
public:
    ~CallbackBind_142595eb0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595eb0* m_ptr;
    void (*m_deleter)(CallbackBind_142595eb0*);
};

CallbackBind_142595eb0Ptr FUN_1425865e0(const CallbackBind_142595eb0& source);
FUN_142590f70 FUN_142588640(CallbackBind_142595eb0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595eb0.
class CallbackBind_142595eb0
{
public:
    virtual FUN_142590f70 Clone() const;
};

// src: PC_PDB_2019 0x142595eb0
FUN_142590f70 CallbackBind_142595eb0::Clone() const
{
    return FUN_142588640(FUN_1425865e0(*this));
}
}   // namespace f4m_142595eb0

// @f4 0x142595f10
namespace f4m_142595f10 {
class CallbackBind_142595f10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590fb0
{
public:
    ~FUN_142590fb0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595f10Ptr
{
public:
    ~CallbackBind_142595f10Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595f10* m_ptr;
    void (*m_deleter)(CallbackBind_142595f10*);
};

CallbackBind_142595f10Ptr FUN_142586710(const CallbackBind_142595f10& source);
FUN_142590fb0 FUN_1425886a0(CallbackBind_142595f10Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595f10.
class CallbackBind_142595f10
{
public:
    virtual FUN_142590fb0 Clone() const;
};

// src: PC_PDB_2019 0x142595f10
FUN_142590fb0 CallbackBind_142595f10::Clone() const
{
    return FUN_1425886a0(FUN_142586710(*this));
}
}   // namespace f4m_142595f10

// @f4 0x142595f70
namespace f4m_142595f70 {
class CallbackBind_142595f70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ff0
{
public:
    ~FUN_142590ff0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142595f70Ptr
{
public:
    ~CallbackBind_142595f70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595f70* m_ptr;
    void (*m_deleter)(CallbackBind_142595f70*);
};

CallbackBind_142595f70Ptr FUN_142586840(const CallbackBind_142595f70& source);
FUN_142590ff0 FUN_142588700(CallbackBind_142595f70Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595f70.
class CallbackBind_142595f70
{
public:
    virtual FUN_142590ff0 Clone() const;
};

// src: PC_PDB_2019 0x142595f70
FUN_142590ff0 CallbackBind_142595f70::Clone() const
{
    return FUN_142588700(FUN_142586840(*this));
}
}   // namespace f4m_142595f70

// @f4 0x142595fd0
namespace f4m_142595fd0 {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x142595fd0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSModsManager>::Clone() const;

}
}   // namespace f4m_142595fd0
