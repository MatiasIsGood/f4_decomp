// src/f4staging/f4blk_1425e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e6000
namespace f4m_1425e6000 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void FUN_1425e6740();
void FUN_142592610(uint64_t, uint64_t);

int64_t FUN_1425e6000(int64_t argument1,int64_t argument2)



{

  int64_t *destination1;

  int64_t *destination2;

  uint64_t *value3;

  uint64_t *value4;

  

  if (argument1 != argument2) {

    FUN_1425e6740();

    destination1 = (int64_t *)(argument2 + 0x60);

    destination2 = (int64_t *)(argument1 + 0x60);

    if (destination2 != destination1) {

      value3 = (uint64_t *)*destination1;

      *destination1 = 0;

      value4 = (uint64_t *)*destination2;

      if (value3 != value4) {

        if (value4 != (uint64_t *)0x0) {

          (*reinterpret_cast<const StoredCallback1*>(*value4))((uint64_t)(value4), (uint64_t)(1));

        }

        *destination2 = (int64_t)value3;

      }

    }

    *(uint64_t *)(argument1 + 0x68) = *(uint64_t *)(argument2 + 0x68);

    *(uint64_t *)(argument2 + 0x68) = 0;

    FUN_142592610((uint64_t)(argument1 + 0x70),(uint64_t)(argument2 + 0x70));

    *(uint64_t *)(argument1 + 0x78) = *(uint64_t *)(argument2 + 0x78);

    *(uint64_t *)(argument2 + 0x78) = 0;

    *(uint64_t *)(argument1 + 0x80) = *(uint64_t *)(argument2 + 0x80);

    *(uint64_t *)(argument2 + 0x80) = 0;

    *(uint64_t *)(argument1 + 0x88) = *(uint64_t *)(argument2 + 0x88);

    *(uint64_t *)(argument2 + 0x88) = 0;

    *(uint64_t *)(argument1 + 0x90) = *(uint64_t *)(argument2 + 0x90);

    *(uint64_t *)(argument2 + 0x90) = 0;

  }

  return argument1;

}
}   // namespace f4m_1425e6000

// @f4 0x1425e60f0
namespace f4m_1425e60f0 {
struct Target_1425e60f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int unk20(uint64_t step, void* handle);
};

struct Source_1425e60f0 {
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
    Target_1425e60f0* callback;     
    uint64_t total;                 
    void* handle;                   
    uint64_t step;                  
    uint64_t count;                 
    uint64_t progress;              
    uint64_t current;               
};

bool FUN_1425e60f0(Source_1425e60f0* source)
{
    Target_1425e60f0* callback = source->callback;
    bool result = false;
    if (callback != 0)
    {
        void* handle = source->handle;
        if (handle != 0)
        {
            uint64_t step = source->step;
            ++source->current;
            source->progress += step;
            if (source->current == source->count - 1)
                source->step = source->total - source->progress;
            if (!callback->unk20(source->step, handle))
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_1425e60f0

// @f4 0x1425e6170
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425e6170 {
#define _VARIADIC_MAX 10

extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks(void);

void FUN_1425ada40(void* apThis, void* apRhs);

// src: PDB 1.10.155
class DynamicMemoryManagementPol;

// src: PDB 1.10.155
template <class T, int SIZE, class ALLOC>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    bool Set(const T* apString, uint64_t aLen = 0);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PDB 1.10.155
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* data;
};

namespace bnet
{
// src: PDB 1.10.155
class AsyncOperationProxy
{
public:
    AsyncOperationProxy(AsyncOperationProxy&& aRhs) { FUN_1425ada40(this, &aRhs); }
    ~AsyncOperationProxy();

private:
    unsigned char m_observer[0x18];
    uint64_t m_operationId;
};
} // namespace bnet

namespace BSPlatform
{
enum BNetResult
{
    kBNetResult_Success = 0
};

// src: PDB 1.10.155
class BSAsyncRequestBase
{
public:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy);
    virtual ~BSAsyncRequestBase();

    bnet::AsyncOperationProxy asyncProxy;
    int64_t iCreateTime;
    BSFixedString sName;
    uint32_t uNameCrc32;
};

inline BSAsyncRequestBase::BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
    : asyncProxy(std::move(aAsyncProxy)), iCreateTime(0), sName(), uNameCrc32(0)
{
    iCreateTime = _Xtime_get_ticks() / 10000;
}

// src: PDB 1.10.155
template <class T>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, T&& aCallback)
        : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback))
    {
    }

    virtual ~BSAsyncRequest();

    T callback;
};

typedef std::function<void(BNetResult, unsigned __int64, const char*)> DownloadCallback;

// src: PDB 1.10.155
// Two owned blocks: the download buffer and where the caller wants it.
struct DownloadBuffer
{
    void* pData;

    DownloadBuffer() : pData(0) {}
    ~DownloadBuffer();
};

struct StorageTarget
{
    void* pData;

    StorageTarget() : pData(0) {}
    ~StorageTarget();
};

class BSDownloadRequest : public BSAsyncRequest<DownloadCallback>
{
public:
    BSDownloadRequest(bnet::AsyncOperationProxy&& aAsyncProxy, DownloadCallback&& aCallback);
    virtual ~BSDownloadRequest();

    DownloadBuffer upBuffer;
    uint64_t uiBufferSize;
    uint64_t uiDownloadSize;
    StorageTarget upStorageOut;
    BSStringT<char, -1, DynamicMemoryManagementPol> sFileName;
};

// src: PC_PDB_2019 0x1425e6170
BSDownloadRequest::BSDownloadRequest(bnet::AsyncOperationProxy&& aAsyncProxy, DownloadCallback&& aCallback)
    : BSAsyncRequest<DownloadCallback>(std::move(aAsyncProxy), std::move(aCallback))
    , upBuffer()
    , uiBufferSize(0)
    , uiDownloadSize(0)
    , upStorageOut()
    , sFileName()
{
    sFileName.Set("");
}
} // namespace BSPlatform
}   // namespace f4m_1425e6170
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425e6250
namespace f4m_1425e6250 {
uint64_t FUN_1425e64c0();

extern unsigned char DAT_14304af48[];

uint64_t FUN_1425e6250(uint64_t arg1, uint64_t arg2)
{
    FUN_1425e64c0();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14304af48);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x60);
    *reinterpret_cast<uint64_t*>(arg2 + 0x60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x68);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x70) = value8;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x78);
    *reinterpret_cast<uint64_t*>(arg2 + 0x78) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = value10;
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    const uint16_t value14 = *reinterpret_cast<const uint16_t*>(arg2 + 0x88);
    *reinterpret_cast<uint16_t*>(arg1 + 0x88) = static_cast<uint16_t>(static_cast<uint32_t>(value14));
    const uint16_t value16 = *reinterpret_cast<const uint16_t*>(arg2 + 0x8a);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8a) = static_cast<uint16_t>(static_cast<uint32_t>(value16));
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x80);
    *reinterpret_cast<uint64_t*>(arg2 + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = value18;
    *reinterpret_cast<uint32_t*>(arg2 + 0x88) = 0;
    *reinterpret_cast<uint64_t*>(arg2 + 0x68) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg2 + 0x70) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_1425e6250

// @f4 0x1425e6300
namespace f4m_1425e6300 {
// A reference-counted object whose first virtual method drops one reference.
struct Counted {
    virtual void Release(uint32_t count) = 0;
};

// A slot holding a counted pointer that can take the reference from another slot.
struct CountedSlot {
    Counted* ptr;

    void takeFrom(CountedSlot& src) {
        if (this == &src)
            return;
        Counted* incoming = src.ptr;
        src.ptr = nullptr;
        Counted* held = ptr;
        if (incoming != held) {
            if (held)
                held->Release(1);
            ptr = incoming;
        }
    }
};

inline void exchangeFlags(uint16_t& a, uint16_t& b) {
    uint16_t held = b;
    b = a;
    a = held;
}

// Storage ahead of the managed fields.
struct Header {
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
};

class SwapTarget;

void FUN_1425e67e0(SwapTarget* a, SwapTarget* b);
void FUN_142592610(BSSpinLock* a, BSSpinLock* b);

// The managed object: a lock plus a handful of pointer and flag fields.
class SwapTarget {
public:
    // src: reasoned name - transfers one object's managed state into another.
    SwapTarget* relocate(SwapTarget* other);

    Header header;
    BSSpinLock lock;
    void* first;
    void* second;
    CountedSlot counted;
    void* link;
    uint16_t flags;
    uint16_t flags2;
};

SwapTarget* SwapTarget::relocate(SwapTarget* other) {
    if (this != other) {
        FUN_1425e67e0(this, other);
        FUN_142592610(&this->lock, &other->lock);

        this->first = other->first;
        other->first = nullptr;
        this->second = other->second;
        other->second = nullptr;

        this->counted.takeFrom(other->counted);

        void* savedLink = other->link;
        other->link = this->link;
        this->link = savedLink;

        exchangeFlags(this->flags, other->flags);
        exchangeFlags(this->flags2, other->flags2);
    }
    return this;
}
}   // namespace f4m_1425e6300

// @f4 0x1425e6440
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425e6440 {
// Move constructor of an async request that carries a std::function completion callback:
// moves the request base (sub-object, id, name, flag) then the callback.
// src: names from shared map: BSPlatform::BSAsyncRequest<std::function<void(BNetResult,unsigned __int64)>> move ctor, BSAsyncRequestBase vtable,
// BSFixedString move ctor, std::function; reasoned: Sub_FUN_1425ada40 (unnamed copy ctor), member names
#define _VARIADIC_MAX 10
struct Sub_FUN_1425ada40 {
    __int64 data[4];
    Sub_FUN_1425ada40(const Sub_FUN_1425ada40& o);
    ~Sub_FUN_1425ada40();
};
class BSFixedString {
public:
    BSFixedString(BSFixedString&& o);
    void* pStr;
};
namespace BSPlatform {
enum BNetResult { BNetResult_None };
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    BSAsyncRequestBase(BSAsyncRequestBase&& o) : sub(o.sub), id(o.id), name(static_cast<BSFixedString&&>(o.name)), flag(o.flag) {}
protected:
    Sub_FUN_1425ada40 sub;
    __int64 id;
    BSFixedString name;
    int flag;
};
template <class F> class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(BSAsyncRequest&& o);
    F callback;
};
template <class F> BSAsyncRequest<F>::BSAsyncRequest(BSAsyncRequest<F>&& o)
    : BSAsyncRequestBase(static_cast<BSAsyncRequestBase&&>(o)), callback(static_cast<F&&>(o.callback)) {}
template class BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> >;
}
}   // namespace f4m_1425e6440
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425e64c0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425e64c0 {
// Move constructor of an async request that carries a std::function completion callback:
// moves the request base (sub-object, id, name, flag) then the callback.
// src: names from shared map: BSPlatform::BSAsyncRequest<std::function<void(BNetResult,unsigned __int64)>> move ctor, BSAsyncRequestBase vtable,
// BSFixedString move ctor, std::function; reasoned: Sub_FUN_1425ada40 (unnamed copy ctor), member names
#define _VARIADIC_MAX 10
struct Sub_FUN_1425ada40 {
    __int64 data[4];
    Sub_FUN_1425ada40(const Sub_FUN_1425ada40& o);
    ~Sub_FUN_1425ada40();
};
class BSFixedString {
public:
    BSFixedString(BSFixedString&& o);
    void* pStr;
};
namespace BSPlatform {
enum BNetResult { BNetResult_None };
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    BSAsyncRequestBase(BSAsyncRequestBase&& o) : sub(o.sub), id(o.id), name(static_cast<BSFixedString&&>(o.name)), flag(o.flag) {}
protected:
    Sub_FUN_1425ada40 sub;
    __int64 id;
    BSFixedString name;
    int flag;
};
template <class F> class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(BSAsyncRequest&& o);
    F callback;
};
template <class F> BSAsyncRequest<F>::BSAsyncRequest(BSAsyncRequest<F>&& o)
    : BSAsyncRequestBase(static_cast<BSAsyncRequestBase&&>(o)), callback(static_cast<F&&>(o.callback)) {}
template class BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char*)> >;
}
}   // namespace f4m_1425e64c0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425e65b0
namespace f4m_1425e65b0 {
// BSPlatform::BSAsyncRequestBase's move constructor: moves the bnet operation proxy and the name, copies the rest.
// src: the class and constructor names are from the shared map; member names are reasoned.
class BSFixedString { public: BSFixedString(); BSFixedString(BSFixedString&& other); ~BSFixedString(); const char* data; };
template <class T> inline T&& move_1425e65b0(T& v) { return static_cast<T&&>(v); }
namespace bnet {
class AsyncOperationProxy_FUN_1425ada40 {
public:
    AsyncOperationProxy_FUN_1425ada40(AsyncOperationProxy_FUN_1425ada40&& other);
    ~AsyncOperationProxy_FUN_1425ada40();
    void* observer[3];
    void* operation;
};
typedef AsyncOperationProxy_FUN_1425ada40 AsyncOperationProxy;
}
namespace BSPlatform {
class BSAsyncRequestBase {
public:
    BSAsyncRequestBase(BSAsyncRequestBase&& other);
    virtual ~BSAsyncRequestBase();
protected:
    bnet::AsyncOperationProxy operation;
    __int64 startTime;
    BSFixedString name;
    int state;
};
BSAsyncRequestBase::BSAsyncRequestBase(BSAsyncRequestBase&& other)
    : operation(move_1425e65b0(other.operation)), startTime(other.startTime), name(move_1425e65b0(other.name)),
      state(other.state)
{
}
}
}   // namespace f4m_1425e65b0

// @f4 0x1425e66d0
namespace f4m_1425e66d0 {
struct Object;
class Type1_60;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
	char pad68[0x8];
	unsigned __int64 u70;
};

class Type1_60
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_142590050(Object*);

void FUN_1425e66d0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u70;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	Type1_60* v1 = apThis->p60;
	if (v1)
	{
	v1->V0(1);
	}
	FUN_142590050(apThis);
}
}   // namespace f4m_1425e66d0

// @f4 0x1425e6740
namespace f4m_1425e6740 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned int pad0[0x2];
    unsigned char m8;
    uint8_t pad9[0x1f];
    void* m28;
    unsigned char m30;
    uint8_t pad31[0x7];
    int m38;
    uint8_t pad3c[0x4];
    unsigned char m40;
};

struct Object2
{
    uint8_t pad0[0x8];
    uint8_t m8;
    uint8_t pad9[0x1f];
    void* m28;
    unsigned char m30;
    uint8_t pad31[0x7];
    int m38;
    uint8_t pad3c[0x4];
    unsigned char m40;
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(bool);
};

void FUN_141b41fc0(void*, void*);
void FUN_142599090(Object3*, void*);
void FUN_1425adbc0(void*, void*);

Object2* FUN_1425e6740(Object2* apArg1, Object* apArg2)
{
    if ((void*)apArg1 != (void*)apArg2)
    {
        FUN_1425adbc0(&apArg1->m8, &apArg2->m8);
        apArg1->m28 = apArg2->m28;
        FUN_141b41fc0(&apArg1->m30, &apArg2->m30);
        apArg1->m38 = apArg2->m38;
        Object3* rhsCallback = (Object3*)&apArg2->m40;
        Object3* lhsCallback = (Object3*)&apArg1->m40;
        if ((void*)lhsCallback != (void*)rhsCallback)
        {
            if (lhsCallback->m18 != 0)
            {
                Object4* owner = lhsCallback->m18;
                owner->vf4(owner != (Object4*)lhsCallback);
                lhsCallback->m18 = 0;
            }
            FUN_142599090(lhsCallback, rhsCallback);
        }
    }
    return apArg1;
}
}   // namespace f4m_1425e6740

// @f4 0x1425e67e0
namespace f4m_1425e67e0 {
struct Callable_1425e67e0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Release(bool isInline);        // 0x20
};

struct Function_1425e67e0
{
    char storage[0x18];
    Callable_1425e67e0* impl;       // 0x18
};

void FUN_1425adbc0(void* dst, const void* src);
void FUN_141b41fc0(void* dst, const void* src);
void FUN_142599010(void* dst, const void* src);

struct Object_1425e67e0
{
    char pad00[8];
    char first[0x20];               // 0x08
    uint64_t field28;               // 0x28
    char name[8];                   // 0x30
    uint32_t field38;               // 0x38
    char pad3c[4];
    Function_1425e67e0 callable;    // 0x40

    Object_1425e67e0* FUN_1425e67e0(const Object_1425e67e0& other);
};

Object_1425e67e0* Object_1425e67e0::FUN_1425e67e0(const Object_1425e67e0& other)
{
    if (this != &other) {
        FUN_1425adbc0(first, other.first);
        field28 = other.field28;
        FUN_141b41fc0(name, other.name);
        field38 = other.field38;
        const Function_1425e67e0* src = &other.callable;
        Function_1425e67e0* dst = &callable;
        if (dst != src) {
            if (dst->impl) {
                dst->impl->Release((void*)dst->impl != (void*)dst);
                dst->impl = 0;
            }
            FUN_142599010(dst, src);
        }
    }
    return this;
}
}   // namespace f4m_1425e67e0

// @f4 0x1425e6880
namespace f4m_1425e6880 {
extern "C" void FUN_142599090(void* self, void* other);

struct Cls_1425e6880 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" Cls_1425e6880* FUN_1425e6880(Cls_1425e6880* self, Cls_1425e6880* other)
{
    if (self != other) {
        void* p = self->ptr18;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            bool flag = (p != self);
            reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(p, flag);
            self->ptr18 = nullptr;
        }
        FUN_142599090(self, other);
    }
    return self;
}
}   // namespace f4m_1425e6880

// @f4 0x1425e68d0
namespace f4m_1425e68d0 {
extern "C" void FUN_142599010(void* self, void* other);

struct Cls_1425e6880 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" Cls_1425e6880* FUN_1425e68d0(Cls_1425e6880* self, Cls_1425e6880* other)
{
    if (self != other) {
        void* p = self->ptr18;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            bool flag = (p != self);
            reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(p, flag);
            self->ptr18 = nullptr;
        }
        FUN_142599010(self, other);
    }
    return self;
}
}   // namespace f4m_1425e68d0

// @f4 0x1425e6920
namespace f4m_1425e6920 {
extern "C" void FUN_1425adbc0(void* a, void* b);
extern "C" void FUN_141b41fc0(void* a, void* b);

struct Cls_1425e6920 {
    uint8_t unk00[0x28];
    uint64_t f28;
    uint8_t unk30[8];
    uint32_t f38;
};

extern "C" Cls_1425e6920* FUN_1425e6920(Cls_1425e6920* self, Cls_1425e6920* other)
{
    if (self != other) {
        FUN_1425adbc0(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<uint8_t*>(other) + 8);
        self->f28 = other->f28;
        FUN_141b41fc0(&self->unk30, &other->unk30);
        self->f38 = other->f38;
    }
    return self;
}
}   // namespace f4m_1425e6920

// @f4 0x1425e6970
namespace f4m_1425e6970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425e6610(void*, int);

void* FUN_1425e6970(void* apArg1, int apArg2)
{
    FUN_1425e6610(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425e6970

// @f4 0x1425e6a90
namespace f4m_1425e6a90 {
// src: Server path literals
const char* FUN_1425e6a90(int server, bool useServicePath)
{
    switch (server) {
    case 1: if (useServicePath) return "/beam"; return "/agora_beam";
    case 2: if (useServicePath) return "/session"; return "";
    case 6: if (useServicePath) return "/mods"; return "";
    case 10: if (useServicePath) return "/vccs"; return "";
    case 11: if (useServicePath) return "/oauth"; return "";
    case 19: if (useServicePath) return "/cds"; return "";
    case 0: case 3: case 4: case 5: case 7: case 8: case 9:
    case 12: case 13: case 14: case 15: case 16: case 17: case 18:
        return "";
    default: return "Invalid Server";
    }
}
}   // namespace f4m_1425e6a90

// @f4 0x1425e6b60
namespace f4m_1425e6b60 {
namespace BSPlatform {
    // src: reasoned name from neighboring BSPlatform::BNetResult async request handlers
    std::bitset<32> ClassifyBNetResult(int aiResult)
    {
        std::bitset<32> flags;
        
        switch (aiResult)
        {
        case 6:
            flags.set(5);
        case 5:
        case 11:
            flags.set(1);
            break;
        case 8:
            flags.set(7);
        case 3:
        case 4:
        case 7:
        case 9:
        case 10:
        case 17:
        case 18:
            flags.set(2);
            break;
        case 2:
            flags.set(1);
        case 1:
            flags.set(0);
            break;
        }

        return flags;
    }
}
}   // namespace f4m_1425e6b60

// @f4 0x1425e6bf0
namespace f4m_1425e6bf0 {
// Returns the name of an online service from its id (the Bethesda.net service list: Main, Beam, Session, ...),
// or an empty string for an id outside the list. Name unknown; the enum's real name is not known either.
const char* FUN_1425e6bf0(int aiService)
{
    switch (aiService)
    {
    case 0:  return "Main";
    case 1:  return "Beam";
    case 2:  return "Session";
    case 3:  return "Presence";
    case 4:  return "Entitlements";
    case 17: return "CloudSave";
    case 5:  return "Cdp";
    case 6:  return "Ugc";
    case 7:  return "Notification_REST";
    case 8:  return "Notification";
    case 9:  return "Friends";
    case 10: return "VCCS";
    case 11: return "OAuth";
    case 12: return "TitleStorage";
    case 13: return "Services";
    case 14: return "EventLogging";
    case 15: return "CMS";
    case 19: return "CDS";
    case 16: return "ProfanityFilter";
    case 18: return "Gsp";
    default: return "";
    }
}
}   // namespace f4m_1425e6bf0

// @f4 0x1425e6d10
namespace f4m_1425e6d10 {
struct Object
{
    void* buffer;
};

extern void* (*DAT_1466a3990)(uint64_t size);
extern void FUN_14263fdf0(void* buffer);

Object* FUN_1425e6d10(Object* object)
{
    object->buffer = 0;
    void* buffer = DAT_1466a3990(0x110);
    object->buffer = buffer;
    FUN_14263fdf0(buffer);
    return object;
}
}   // namespace f4m_1425e6d10

// @f4 0x1425e6d40
namespace f4m_1425e6d40 {
struct Object
{
    void* buffer;
};

extern void* (*DAT_1466a3990)(uint64_t size);
extern void FUN_142641e00(void* buffer);

Object* FUN_1425e6d40(Object* object)
{
    object->buffer = 0;
    void* buffer = DAT_1466a3990(0x110);
    object->buffer = buffer;
    FUN_142641e00(buffer);
    return object;
}
}   // namespace f4m_1425e6d40

// @f4 0x1425e6d70
namespace f4m_1425e6d70 {
struct Object
{
    void* buffer;
};

extern void* (*DAT_1466a3990)(uint64_t size);
extern void FUN_142641bb0(void* buffer);

Object* FUN_1425e6d70(Object* object)
{
    object->buffer = 0;
    void* buffer = DAT_1466a3990(0x110);
    object->buffer = buffer;
    FUN_142641bb0(buffer);
    return object;
}
}   // namespace f4m_1425e6d70

// @f4 0x1425e6db0
namespace f4m_1425e6db0 {
extern void (*DAT_1466a3998)(void* object);  // the registered release function

// Releases the object the holder points to through the registered function DAT_1466a3998.
void FUN_1425e6db0(void** holder)
{
    DAT_1466a3998(*holder);
}
}   // namespace f4m_1425e6db0

// @f4 0x1425e6dc0
namespace f4m_1425e6dc0 {
extern void (*DAT_1466a3998)(void* handle); // an imported function, called through its pointer

// Reasoned: releases the handle this wrapper holds.
struct FUN_1425e6dc0_Wrapper
{
    void* handle;
    void FUN_1425e6dc0();
};

void FUN_1425e6dc0_Wrapper::FUN_1425e6dc0()
{
    DAT_1466a3998(handle);
}
}   // namespace f4m_1425e6dc0

// @f4 0x1425e6dd0
namespace f4m_1425e6dd0 {
void FUN_14263fe60(void*);

void FUN_1425e6dd0(void* apArg1)
{
    FUN_14263fe60(*(void**)apArg1);
}
}   // namespace f4m_1425e6dd0

// @f4 0x1425e6de0
namespace f4m_1425e6de0 {
void FUN_142641e60(void*);

void FUN_1425e6de0(void* apArg1)
{
    FUN_142641e60(*(void**)apArg1);
}
}   // namespace f4m_1425e6de0

// @f4 0x1425e6df0
namespace f4m_1425e6df0 {
void FUN_14263fe60(void*);

void FUN_1425e6df0(void* apArg1)
{
    FUN_14263fe60(*(void**)apArg1);
}
}   // namespace f4m_1425e6df0

// @f4 0x1425e6e00
namespace f4m_1425e6e00 {
// A callback slot whose function pointer sits at +0x0.
struct Callback_1425e6e00
{
	void (*m_function)(void* a_argument);  // 00

	void FUN_1425e6e00(void* a_argument);
};

// Calls the stored function with the argument.
void Callback_1425e6e00::FUN_1425e6e00(void* a_argument)
{
	m_function(a_argument);
}
}   // namespace f4m_1425e6e00
