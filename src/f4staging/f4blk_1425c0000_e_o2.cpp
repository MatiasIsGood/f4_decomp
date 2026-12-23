// src/f4staging/f4blk_1425c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <vector>
#include <xutility>
#include <xmemory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <functional>
#include <new>

// @f4 0x1425ce000
namespace f4m_1425ce000 {
struct Request1425ce000;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1425cdfd0(Request1425ce000* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425ce000 {
    Request1425ce000* FUN_1425ce000(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request1425ce000* Request1425ce000::FUN_1425ce000(void* name, void* unused, void* context)
{
    FUN_1425cdfd0(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_1425ce000

// @f4 0x1425ce030
namespace f4m_1425ce030 {
// src: PC_PDB_2019 0x1425ce030
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

class UgcContent;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > UgcContentVector;
typedef Callback<UniquePtr<UgcContentVector>, HttpResponseInfo> UgcContentCallback;
typedef CallbackBind<UgcContentCallback, BSPlatform::BSCreationClubManager> UgcContentCallbackBind;

template UniquePtr<UgcContentCallback> UniquePtr<UgcContentCallbackBind>::StaticCast<UgcContentCallback, UgcContentCallbackBind>(
    UniquePtr<UgcContentCallbackBind>&& ptr,
    void (*newDeleter)(UgcContentCallback*));

} // namespace bnet
}   // namespace f4m_1425ce030

// @f4 0x1425ce060
namespace f4m_1425ce060 {
extern const char DAT_142587580[];
void FUN_1425ce030(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425ce060(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425ce030(self, input, DAT_142587580, key, 0);
    return self;
}
}   // namespace f4m_1425ce060

// @f4 0x1425ce090
namespace f4m_1425ce090 {
// src: PC_PDB_2019 0x1425ce090
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

namespace VCCS {
namespace Wallet {
class Balance;
} // namespace Wallet
} // namespace VCCS

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<VCCS::Wallet::Balance>, HttpResponseInfo> BalanceCallback;
typedef CallbackBind<BalanceCallback, BSPlatform::BSCreationClubManager> BalanceCallbackBind;

template UniquePtr<BalanceCallback> UniquePtr<BalanceCallbackBind>::StaticCast<BalanceCallback, BalanceCallbackBind>(
    UniquePtr<BalanceCallbackBind>&& ptr,
    void (*newDeleter)(BalanceCallback*));

} // namespace bnet
}   // namespace f4m_1425ce090

// @f4 0x1425ce0c0
namespace f4m_1425ce0c0 {
extern const char DAT_1425cd220[];
void FUN_1425ce090(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425ce0c0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425ce090(self, input, DAT_1425cd220, key, 0);
    return self;
}
}   // namespace f4m_1425ce0c0

// @f4 0x1425ce0f0
namespace f4m_1425ce0f0 {
// src: PC_PDB_2019 0x1425ce0f0
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

namespace VCCS {
namespace Catalog {
class Item;
} // namespace Catalog
} // namespace VCCS

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<VCCS::Catalog::Item>, HttpResponseInfo> ItemCallback;
typedef CallbackBind<ItemCallback, BSPlatform::BSCreationClubManager> ItemCallbackBind;

template UniquePtr<ItemCallback> UniquePtr<ItemCallbackBind>::StaticCast<ItemCallback, ItemCallbackBind>(
    UniquePtr<ItemCallbackBind>&& ptr,
    void (*newDeleter)(ItemCallback*));

} // namespace bnet
}   // namespace f4m_1425ce0f0

// @f4 0x1425ce120
namespace f4m_1425ce120 {
void FUN_1425cd250();
void FUN_1425ce0f0(void *object, void *argument, void (*callback)(), void *context, int flags);

void *FUN_1425ce120(void *object, void *argument, void *, void *context)
{
    FUN_1425ce0f0(object, argument, FUN_1425cd250, context, 0);
    return object;
}
}   // namespace f4m_1425ce120

// @f4 0x1425ce150
namespace f4m_1425ce150 {
// src: PC_PDB_2019 0x1425ce150
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

namespace VCCS {
namespace Wallet {
class PurchaseResult;
} // namespace Wallet
} // namespace VCCS

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo> PurchaseResultCallback;
typedef CallbackBind<PurchaseResultCallback, BSPlatform::BSCreationClubManager> PurchaseResultCallbackBind;

template UniquePtr<PurchaseResultCallback> UniquePtr<PurchaseResultCallbackBind>::StaticCast<PurchaseResultCallback, PurchaseResultCallbackBind>(
    UniquePtr<PurchaseResultCallbackBind>&& ptr,
    void (*newDeleter)(PurchaseResultCallback*));

} // namespace bnet
}   // namespace f4m_1425ce150

// @f4 0x1425ce180
namespace f4m_1425ce180 {
extern const char DAT_1425cd280[];
void FUN_1425ce150(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425ce180(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425ce150(self, input, DAT_1425cd280, key, 0);
    return self;
}
}   // namespace f4m_1425ce180

// @f4 0x1425ce1b0
namespace f4m_1425ce1b0 {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet {
class UgcContent;
class HttpResponseInfo;
template <class A, class B> class Callback {};
template <class A, class B> class CallbackBind : public A {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }
protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));
public:
    T* m_ptr;
    DeleterFn m_deleter;
};

typedef Callback<UniquePtr<UgcContent>, HttpResponseInfo> CbT;
typedef CallbackBind<CbT, BSPlatform::BSCreationClubManager> BindT;

// src: PC_PDB_2019 0x1425ce1b0
template <>
template <>
UniquePtr<CbT> UniquePtr<BindT>::StaticCast<CbT, BindT>(UniquePtr<BindT>&& ptr, void (*newDeleter)(CbT*))
{
    UniquePtr<BindT> tmp(static_cast<UniquePtr<BindT>&&>(ptr));
    return UniquePtr<CbT>(static_cast<CbT*>(tmp.Release()), newDeleter);
}
}
}   // namespace f4m_1425ce1b0

// @f4 0x1425ce1e0
namespace f4m_1425ce1e0 {
extern const char DAT_142587610[];
void FUN_1425ce1b0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425ce1e0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425ce1b0(self, input, DAT_142587610, key, 0);
    return self;
}
}   // namespace f4m_1425ce1e0

// @f4 0x1425ce210
namespace f4m_1425ce210 {
// src: PC_PDB_2019 0x1425ce210
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> UgcCreationCallback;
typedef CallbackBind<UgcCreationCallback, BSPlatform::BSCreationClubManager> UgcCreationCallbackBind;

template UniquePtr<UgcCreationCallback> UniquePtr<UgcCreationCallbackBind>::StaticCast<UgcCreationCallback, UgcCreationCallbackBind>(
    UniquePtr<UgcCreationCallbackBind>&& ptr,
    void (*newDeleter)(UgcCreationCallback*));

} // namespace bnet
}   // namespace f4m_1425ce210

// @f4 0x1425ce240
namespace f4m_1425ce240 {
extern const char DAT_142587640[];
void FUN_1425ce210(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425ce240(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425ce210(self, input, DAT_142587640, key, 0);
    return self;
}
}   // namespace f4m_1425ce240

// @f4 0x1425ce270
namespace f4m_1425ce270 {
// src: PC_PDB_2019 0x1425ce270
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcListCategoriesResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcListCategoriesResult>, HttpResponseInfo> UgcListCategoriesCallback;
typedef CallbackBind<UgcListCategoriesCallback, BSPlatform::BSCreationClubManager> UgcListCategoriesCallbackBind;

template UniquePtr<UgcListCategoriesCallback> UniquePtr<UgcListCategoriesCallbackBind>::StaticCast<UgcListCategoriesCallback, UgcListCategoriesCallbackBind>(
    UniquePtr<UgcListCategoriesCallbackBind>&& ptr,
    void (*newDeleter)(UgcListCategoriesCallback*));

} // namespace bnet
}   // namespace f4m_1425ce270

// @f4 0x1425ce2a0
namespace f4m_1425ce2a0 {
extern const char DAT_142587670[];
void FUN_1425ce270(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425ce2a0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425ce270(self, input, DAT_142587670, key, 0);
    return self;
}
}   // namespace f4m_1425ce2a0

// @f4 0x1425ce2d0
namespace f4m_1425ce2d0 {
// src: PC_PDB_2019 0x1425ce2d0
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcPagedContentListResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo> UgcPagedContentListCallback;
typedef CallbackBind<UgcPagedContentListCallback, BSPlatform::BSCreationClubManager> UgcPagedContentListCallbackBind;

template UniquePtr<UgcPagedContentListCallback> UniquePtr<UgcPagedContentListCallbackBind>::StaticCast<UgcPagedContentListCallback, UgcPagedContentListCallbackBind>(
    UniquePtr<UgcPagedContentListCallbackBind>&& ptr,
    void (*newDeleter)(UgcPagedContentListCallback*));

} // namespace bnet
}   // namespace f4m_1425ce2d0

// @f4 0x1425ce300
namespace f4m_1425ce300 {
extern const char DAT_1425876a0[];
void FUN_1425ce2d0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425ce300(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425ce2d0(self, input, DAT_1425876a0, key, 0);
    return self;
}
}   // namespace f4m_1425ce300

// @f4 0x1425ce330
namespace f4m_1425ce330 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element_1425ce330
{
    char data[32];
};

Element_1425ce330* FUN_1425ce330(size_t count)
{
    Element_1425ce330* result = 0;
    if (count != 0)
    {
        if (count <= 0x7ffffffffffffffULL)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            result = (Element_1425ce330*)FUN_141b0efd0(&DAT_1438cc980, count * sizeof(Element_1425ce330), 0, false);
        }
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace f4m_1425ce330

// @f4 0x1425ce3a0
namespace f4m_1425ce3a0 {
// FUN_1425ce3a0: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce3a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce3a0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce3a0* FUN_1425ce3a0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce3a0) < a_count ||
               (block = HeapAllocate_1425ce3a0(a_count * sizeof(Item_1425ce3a0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce3a0*>(block);
}
}   // namespace f4m_1425ce3a0

// @f4 0x1425ce410
namespace f4m_1425ce410 {
// FUN_1425ce410: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce410 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce410(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce410* FUN_1425ce410(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce410) < a_count ||
               (block = HeapAllocate_1425ce410(a_count * sizeof(Item_1425ce410))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce410*>(block);
}
}   // namespace f4m_1425ce410

// @f4 0x1425ce480
namespace f4m_1425ce480 {
struct MemoryManager;
struct AllocatedEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* Allocate(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}

AllocatedEntry* FUN_1425ce480(size_t count)
{
    const size_t entrySize = 0x38;
    AllocatedEntry* entries = 0;
    if (count != 0)
    {
        if (count > SIZE_MAX / entrySize
            || !(entries = static_cast<AllocatedEntry*>(Allocate(count * entrySize))))
        {
            std::_Xbad_alloc();
        }
    }
    return entries;
}
}   // namespace f4m_1425ce480

// @f4 0x1425ce4f0
namespace f4m_1425ce4f0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425ce4f0(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce4f0

// @f4 0x1425ce560
namespace f4m_1425ce560 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425ce560(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce560

// @f4 0x1425ce5d0
namespace f4m_1425ce5d0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425ce5d0(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce5d0

// @f4 0x1425ce640
namespace f4m_1425ce640 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425ce640(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce640

// @f4 0x1425ce6b0
namespace f4m_1425ce6b0 {
extern "C" {
    extern char DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    void FUN_141b0f450(void* heap, uint32_t* state);
    void* FUN_141b0efd0(void* heap, size_t bytes, uint32_t alignment, bool aligned);
}

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// A 24-byte item in the global engine heap.
struct HeapItem {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
};

// src: reasoned name — allocates an array of 24-byte items from the global heap.
void* FUN_1425ce6b0(size_t count)
{
    void* block = 0;
    if (count) {
        if (count > (size_t)-1 / sizeof(HeapItem))
            goto bad_alloc;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        block = FUN_141b0efd0(DAT_1438cc980, count * sizeof(HeapItem), 0, false);
        if (!block)
            goto bad_alloc;
    }
    return block;

bad_alloc:
    std::_Xbad_alloc();
}
}   // namespace f4m_1425ce6b0

// @f4 0x1425ce720
namespace f4m_1425ce720 {
struct MemoryManager;
struct CallableStorage
{
    void* inlineWords[3];
    void* callable;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCallableStorage(size_t count)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, count * sizeof(CallableStorage), 0, false);
}

CallableStorage* FUN_1425ce720(size_t count)
{
    void* storage = 0;
    if (count)
    {
        if (count > SIZE_MAX / sizeof(CallableStorage) ||
            !(storage = AllocateCallableStorage(count)))
        {
            std::_Xbad_alloc();
        }
    }
    return static_cast<CallableStorage*>(storage);
}
}   // namespace f4m_1425ce720

// @f4 0x1425ce790
namespace f4m_1425ce790 {
// FUN_1425ce790: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce790 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce790(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce790* FUN_1425ce790(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce790) < a_count ||
               (block = HeapAllocate_1425ce790(a_count * sizeof(Item_1425ce790))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce790*>(block);
}
}   // namespace f4m_1425ce790

// @f4 0x1425ce800
namespace f4m_1425ce800 {
// FUN_1425ce800: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce800 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce800(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce800* FUN_1425ce800(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce800) < a_count ||
               (block = HeapAllocate_1425ce800(a_count * sizeof(Item_1425ce800))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce800*>(block);
}
}   // namespace f4m_1425ce800

// @f4 0x1425ce870
namespace f4m_1425ce870 {
// FUN_1425ce870: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce870 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce870(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce870* FUN_1425ce870(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce870) < a_count ||
               (block = HeapAllocate_1425ce870(a_count * sizeof(Item_1425ce870))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce870*>(block);
}
}   // namespace f4m_1425ce870

// @f4 0x1425ce8e0
namespace f4m_1425ce8e0 {
// FUN_1425ce8e0: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce8e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce8e0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce8e0* FUN_1425ce8e0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce8e0) < a_count ||
               (block = HeapAllocate_1425ce8e0(a_count * sizeof(Item_1425ce8e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce8e0*>(block);
}
}   // namespace f4m_1425ce8e0

// @f4 0x1425ce950
namespace f4m_1425ce950 {
// FUN_1425ce950: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ce950 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ce950(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ce950* FUN_1425ce950(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ce950) < a_count ||
               (block = HeapAllocate_1425ce950(a_count * sizeof(Item_1425ce950))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ce950*>(block);
}
}   // namespace f4m_1425ce950

// @f4 0x1425ce9c0
namespace f4m_1425ce9c0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425ce9c0(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ce9c0

// @f4 0x1425cea30
namespace f4m_1425cea30 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425cea30(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425cea30

// @f4 0x1425ceaa0
namespace f4m_1425ceaa0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425ceaa0(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ceaa0

// @f4 0x1425ceb10
namespace f4m_1425ceb10 {
// FUN_1425ceb10: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425ceb10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425ceb10(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425ceb10* FUN_1425ceb10(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425ceb10) < a_count ||
               (block = HeapAllocate_1425ceb10(a_count * sizeof(Item_1425ceb10))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425ceb10*>(block);
}
}   // namespace f4m_1425ceb10

// @f4 0x1425ceb80
namespace f4m_1425ceb80 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425ceb80(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ceb80

// @f4 0x1425cede0
namespace f4m_1425cede0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048938;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425cede0(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048938;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cede0

// @f4 0x1425ceec0
namespace f4m_1425ceec0 {
namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;
}

class BSTArrayHeapAllocator;

template <class T, class A>
class BSTArray;

typedef BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> BSCreationArray;

// std::_Func_base<void, BNetResult, uint64_t, const BSTArray<BSCreation>&>
class __declspec(novtable) CreationListFunctionImplBase
{
public:
    virtual CreationListFunctionImplBase* _Copy(void* apWhere);
    virtual CreationListFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const BSCreationArray& arCreations);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    CreationListFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// std::_Func_class<void, BNetResult, uint64_t, const BSTArray<BSCreation>&>: storage of the callback
class CreationListCallbackBase
{
public:
    CreationListCallbackBase() {}
    ~CreationListCallbackBase() { _Tidy(); }

    bool _Local() const { return (const void*)_Impl == (const void*)&_Space; }
    void _Tidy()
    {
        if (_Impl != 0)
        {
            _Impl->_Delete_this(!_Local());
            _Impl = 0;
        }
    }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    CreationListFunctionImplBase* _Impl;
};

// std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation>&)>: the callback the lambda captures
class CreationListCallback : public CreationListCallbackBase
{
public:
    CreationListCallback(const CreationListCallback& arRight)
    {
        _Reset(arRight);
    }

    void _Reset(const CreationListCallback& arRight)
    {
        if (arRight._Impl == 0)
            _Impl = 0;
        else if (arRight._Local())
            _Impl = arRight._Impl->_Copy(&_Space);
        else
            _Impl = arRight._Impl->_Copy(0);
    }
};

// the lambda: captures the caller's callback and a value by copy
struct CreationListLambda
{
    CreationListCallback fCallback;
    uint64_t uiValue;
};

// vftable of the _Func_impl holding the lambda
extern const void* const DAT_143048cf8[];

class CreationListLambdaImpl;

// std::allocator<_Func_class<...>>: the game's operator new
template <class T>
struct CreationListAllocator
{
    CreationListAllocator() {}
    template <class U>
    CreationListAllocator(const CreationListAllocator<U>&)
    {
    }

    T* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * sizeof(T), 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return (T*)pMemory;
    }
};

// the _Func_impl holding the lambda
class __declspec(novtable) CreationListLambdaImpl : public CreationListFunctionImplBase
{
public:
    CreationListLambdaImpl(CreationListLambda&& arLambda, const CreationListAllocator<CreationListLambdaImpl>& arAllocator)
        : CreationListFunctionImplBase(DAT_143048cf8), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    CreationListLambda kLambda;
    CreationListAllocator<CreationListLambdaImpl> kAllocator;
};

// std::_Func_class<void, BNetResult, uint64_t, const BSTArray<BSCreation>&>
class CreationListFuncClass
{
public:
    void FUN_1425ceec0(CreationListLambda&& _Val, CreationListAllocator<CreationListFuncClass> _Ax);

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    CreationListFunctionImplBase* _Impl;
};

// _Do_alloc: stores a copy of the lambda on the heap
void CreationListFuncClass::FUN_1425ceec0(CreationListLambda&& _Val, CreationListAllocator<CreationListFuncClass> _Ax)
{
    CreationListLambdaImpl* _Ptr = 0;
    CreationListAllocator<CreationListLambdaImpl> _Al = _Ax;
    _Ptr = _Al.allocate(1);
    ::new (_Ptr) CreationListLambdaImpl(std::forward<CreationListLambda>(_Val), _Al);
    _Impl = _Ptr;
}
}   // namespace f4m_1425ceec0

// @f4 0x1425cef90
namespace f4m_1425cef90 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048bb8;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425cef90(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048bb8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425cef90
