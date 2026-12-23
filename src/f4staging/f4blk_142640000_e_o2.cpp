// src/f4staging/f4blk_142640000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14264ece0
namespace f4m_14264ece0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_14264ece0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14264ece0

// @f4 0x14264ecf0
namespace f4m_14264ecf0 {
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1,
// bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo>,
// bnet::ListLegalDocumentsFlow>::~CallbackBind  // src: PDB 1.10.155

namespace bnet
{
class LegalDocument;
class HttpResponseInfo;

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <class T, int N, int B, class A>
class FixedVector;
}  // namespace _impl

// Owns a heap object through its destroy function.  // src: PDB 1.10.155
template <class T>
class UniquePtr
{
public:
    T* object;               // 0x00
    void (*destroy)(void*);  // 0x08

    ~UniquePtr()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
};

// Common base of every callback.  // src: PDB 1.10.155
class BaseCallback
{
public:
    virtual ~BaseCallback()
    {
    }

    char pad08[0x10];  // 0x08
};

// A callback binding a callable to the object it was bound to.  // src: PDB 1.10.155
template <class R, class A>
class Callback : public BaseCallback
{
public:
    R payload;  // 0x18

    ~Callback();
};

template <class R, class A>
Callback<R, A>::~Callback()
{
}

typedef UniquePtr<_impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > > LegalDocsPayload;
typedef Callback<LegalDocsPayload, HttpResponseInfo> LegalDocsCallback;
}  // namespace bnet

// src: PDB 1.10.155
void FUN_14264ecf0(bnet::LegalDocsCallback* self)
{
    self->bnet::Callback<bnet::LegalDocsPayload, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace f4m_14264ecf0

// @f4 0x14264ed40
namespace f4m_14264ed40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14264ed40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264ed40

// @f4 0x14264ed80
namespace f4m_14264ed80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14264ed80(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264ed80

// @f4 0x14264edc0
namespace f4m_14264edc0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14264edc0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264edc0

// @f4 0x14264ee00
namespace f4m_14264ee00 {
extern void FUN_1425fc630(void*);
extern void FUN_1425fc150(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); __int64 field08; unsigned __int64 field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; };
struct JobBase_FUN_1425ec3a0 : JobStorage, JobCollectionStorage { virtual ~JobBase_FUN_1425ec3a0(); };
struct QueueEntry { unsigned __int64 field00,field08,field10; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425fc150);} };
// Never final classes, so they have no tables of their own.
struct __declspec(novtable) FlowStorage : JobBase_FUN_1425ec3a0 { virtual ~FlowStorage() {} };
struct __declspec(novtable) ImplStorage : FlowStorage { Queue queue; virtual ~ImplStorage() {} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { FUN_1425fc630(this); }
};
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class FUN_14264ee00 : public ImplStorage, public ObservableStorage { public: unsigned __int64 field148; CallbackHandle callback; virtual ~FUN_14264ee00(); };
// src: RTTI ListLegalDocumentsFlow destructor and its Job, IJobCollection and operation vtables, 0x14264ee00
FUN_14264ee00::~FUN_14264ee00(){ObservableStorage::field20=static_cast<unsigned __int64>(_InterlockedOr64(&this->JobStorage::field08,0));FUN_1425fc630(static_cast<ObservableStorage*>(this));}
}   // namespace f4m_14264ee00

// @f4 0x14264ef50
namespace f4m_14264ef50 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetListLegalDocumentsFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetListLegalDocumentsFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14264ef50

// @f4 0x14264eff0
namespace f4m_14264eff0 {
void FUN_14264ee00(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14264eff0(void* apArg1, int apArg2)
{
    FUN_14264ee00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14264eff0
