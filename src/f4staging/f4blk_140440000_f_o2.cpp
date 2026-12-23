// src/f4staging/f4blk_140440000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14044f1c0
namespace f4m_14044f1c0 {
struct CountedObject
{
    virtual void unknown000(int flag);
    long refCount;
};

struct HandleRefObject
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct HandleOwner
{
    uint8_t unknown000[0x20];
    HandleRefObject unknown020;
};

struct FunctionObject
{
    HandleOwner* unknown000;
    CountedObject* unknown008;
};

void FUN_14044f1c0(FunctionObject* object)
{
    CountedObject* counted = object->unknown008;
    if (counted)
    {
        if (_InterlockedDecrement(&counted->refCount) == 0)
            counted->unknown000(1);
    }
    HandleOwner* handleOwner = object->unknown000;
    if (handleOwner)
    {
        HandleRefObject* handle = &handleOwner->unknown020;
        if ((_InterlockedDecrement(&handle->refCount) & 0x3FF) == 0)
            handle->unknown008();
    }
}
}   // namespace f4m_14044f1c0

// @f4 0x14044f230
namespace f4m_14044f230 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044f230(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044f230

// @f4 0x14044f290
namespace f4m_14044f290 {
class ReferenceCount
{
public:
    virtual ~ReferenceCount();
    virtual void DeleteReference();

    volatile long packedCount;
};

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    ReferenceCount handle;
};

struct ReferencePtr
{
    ObjectReference* object;

    void Release()
    {
        if (object)
        {
            ReferenceCount& handle = object->handle;
            const long count = _InterlockedExchangeAdd(&handle.packedCount, -1) - 1;
            if ((count & 0x3ff) == 0)
                handle.DeleteReference();
        }
    }
};

struct ReferencePair
{
    ReferencePtr first;
    ReferencePtr second;
};

void FUN_14044f290(ReferencePair* pair)
{
    pair->second.Release();
    pair->first.Release();
}
}   // namespace f4m_14044f290

// @f4 0x14044f2f0
namespace f4m_14044f2f0 {
class HandleRefObject
{
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long referenceState;
};

struct ReferenceForm
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t formType;
    HandleRefObject handle;
};

struct ReferencePointer
{
    ReferenceForm* form;

    void Release() const
    {
        if (form)
        {
            HandleRefObject* reference = &form->handle;
            if ((_InterlockedDecrement(&reference->referenceState) & 0x3ff) == 0)
                reference->DeleteThis();
        }
    }
};

struct ReferencePair
{
    ReferencePointer first;
    ReferencePointer second;
};

void FUN_14044f2f0(ReferencePair* pair)
{
    pair->second.Release();
    pair->first.Release();
}
}   // namespace f4m_14044f2f0

// @f4 0x14044f350
namespace f4m_14044f350 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_14044f350(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_14044f350

// @f4 0x14044f400
namespace f4m_14044f400 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_14044f400(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_14044f400(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_14044f400
