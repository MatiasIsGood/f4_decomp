// src/f4staging/f4blk_1425d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>

// @f4 0x1425d5000
namespace f4m_1425d5000 {
struct MemoryManager;
struct CallbackDispatch;

struct CreationResultsCallback
{
    const CallbackDispatch* dispatch;
};

extern const CallbackDispatch DAT_1430488b8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

CreationResultsCallback* FUN_1425d5000(CreationResultsCallback* callback, uint32_t flags)
{
    callback->dispatch = &DAT_1430488b8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, callback, false);
    }
    return callback;
}
}   // namespace f4m_1425d5000

// @f4 0x1425d5050
namespace f4m_1425d5050 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d5050(void** self, uint32_t flags) {
    *self = DAT_1430488b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5050

// @f4 0x1425d50a0
namespace f4m_1425d50a0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_1430488b8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1425d50a0 {
    const void* const* vftable;

    EventSink1425d50a0* FUN_1425d50a0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1425d50a0* EventSink1425d50a0::FUN_1425d50a0(uint32_t flags)
{
    vftable = DAT_1430488b8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1425d50a0

// @f4 0x1425d50f0
namespace f4m_1425d50f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d50f0(void** self, uint32_t flags) {
    *self = DAT_14303b8f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d50f0

// @f4 0x1425d5140
namespace f4m_1425d5140 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d5140(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5140

// @f4 0x1425d5190
namespace f4m_1425d5190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d5190(void** self, uint32_t flags) {
    *self = DAT_1430488b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5190

// @f4 0x1425d51e0
namespace f4m_1425d51e0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_14303b8b8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1425d51e0 {
    const void* const* vftable;

    EventSink1425d51e0* FUN_1425d51e0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1425d51e0* EventSink1425d51e0::FUN_1425d51e0(uint32_t flags)
{
    vftable = DAT_14303b8b8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1425d51e0

// @f4 0x1425d5230
namespace f4m_1425d5230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d5230(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5230

// @f4 0x1425d5280
namespace f4m_1425d5280 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d5280(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5280

// @f4 0x1425d52d0
namespace f4m_1425d52d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d52d0(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d52d0

// @f4 0x1425d5320
namespace f4m_1425d5320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d5320(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5320

// @f4 0x1425d5370
namespace f4m_1425d5370 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b9b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d5370(void** self, uint32_t flags) {
    *self = DAT_14303b9b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d5370

// @f4 0x1425d53c0
namespace f4m_1425d53c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d53c0(void** self, uint32_t flags) {
    *self = DAT_1430488b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d53c0

// @f4 0x1425d5410
namespace f4m_1425d5410 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143048878[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1425d5410 {
    const void* const* vftable;

    EventSink1425d5410* FUN_1425d5410(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1425d5410* EventSink1425d5410::FUN_1425d5410(uint32_t flags)
{
    vftable = DAT_143048878;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1425d5410

// @f4 0x1425d5460
namespace f4m_1425d5460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425d4170(void*, int);

void* FUN_1425d5460(void* apArg1, int apArg2)
{
    FUN_1425d4170(apArg1, apArg2);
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
}   // namespace f4m_1425d5460

// @f4 0x1425d54c0
namespace f4m_1425d54c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430488f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425d54c0(void** self, uint32_t flags) {
    *self = DAT_1430488f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425d54c0

// @f4 0x1425d5510
namespace f4m_1425d5510 {
class DynamicMemoryManagementPol;
template <class T, int N, class Policy>
class BSStringT {
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSPlatform {
    typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

    class BNetImage {
        String uiUnknown00;
        uint64_t uiUnknown10;
    };

    enum BNetPlatform : int;

    class BSCreation {
    public:
        BSCreation(const BSCreation&);
    private:
        bool bIsBrief;
        bool bIsOwned;
        bool bIsBundle;
        String sTitle;
        String sDescription;
        String sAuthorName;
        String sAuthorEmail;
        BNetImage PreviewImage;
        uint8_t pad_DetailedImages[0x18];
        BNetPlatform Platform;
        uint8_t pad_Categories[0x18];
        String sContentId;
        int iContentId;
        int iEntitlementId;
        String sCatalogItemId;
        bool bIsPublished;
        bool bIsPublic;
        String sLastUpdated;
        int iProjectId;
        int iBranchId;
        int iVersion;
        uint64_t uiFileSize;
        bool bOnSale;
        unsigned int uiPriceId;
        uint64_t uiOriginalPrice;
        uint64_t uiCurrentPrice;
    };
}

extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// Hands the array's allocator to the untyped base for the length of one call.
struct HeapFunctor {
    HeapFunctor(BSTArrayHeapAllocator* apAllocator) : vtable(DAT_142c4a948), allocator(apAllocator) {}
    ~HeapFunctor() { vtable = DAT_142c496c8; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(T&& amValue);
};

unsigned int FUN_1425d5510(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>* array, BSPlatform::BSCreation&& amValue)
{
    unsigned int index;
    {
        HeapFunctor functor(array);
        index = array->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), array->capacity, sizeof(BSPlatform::BSCreation));
    }
    BSPlatform::BSCreation* ploc = static_cast<BSPlatform::BSCreation*>(array->data) + index;
    new (ploc) BSPlatform::BSCreation(amValue);
    return index;
}
}   // namespace f4m_1425d5510

// @f4 0x1425d55a0
namespace f4m_1425d55a0 {
// src: PDB 1.10.155

namespace bnet { namespace VCCS { namespace Fulfillment { enum EntitlementId : uint64_t { kNone = 0 }; }}}

extern "C" void* DAT_142c4a948[];
extern "C" void* DAT_142c496c8[];

struct LocalFunctor_1425d55a0 {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor_1425d55a0(BSTArrayHeapAllocator* a) : vftable(DAT_142c4a948), allocator(a) {}
    __forceinline ~LocalFunctor_1425d55a0() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_1425d55a0(bnet::VCCS::Fulfillment::EntitlementId&& item);
};

template <>
uint32_t BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::Add_1425d55a0(bnet::VCCS::Fulfillment::EntitlementId&& item) {
    uint32_t idx;
    {
        LocalFunctor_1425d55a0 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(bnet::VCCS::Fulfillment::EntitlementId));
    }
    ::new (static_cast<bnet::VCCS::Fulfillment::EntitlementId*>(data) + idx) bnet::VCCS::Fulfillment::EntitlementId(item);
    return idx;
}
}   // namespace f4m_1425d55a0

// @f4 0x1425d5610
namespace f4m_1425d5610 {
// unsigned int BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::AddUninitialized()
// src: PC_PDB_2019 0x1425d5610

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor_1425d5610
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor_1425d5610(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor_1425d5610() { functor.allocator = 0; }
};

struct Array_1425d5610
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t FUN_1425d5610();
};

uint32_t Array_1425d5610::FUN_1425d5610()
{
    Functor_1425d5610 f(&allocator);
    return base.AddUninitialized(f.functor, allocator.capacity, 8);
}
}   // namespace f4m_1425d5610

// @f4 0x1425d5650
namespace f4m_1425d5650 {
// src: PC_PDB_2019 0x1425d5650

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

class Callback_1425d5650 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425d5650> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425d5650::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425d5650

// @f4 0x1425d56c0
namespace f4m_1425d56c0 {
// src: PC_PDB_2019 0x1425d56c0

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

class Callback_1425d56c0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425d56c0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425d56c0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425d56c0

// @f4 0x1425d5730
namespace f4m_1425d5730 {
// src: PC_PDB_2019 0x1425d5730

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

class Callback_1425d5730 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425d5730> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425d5730::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425d5730

// @f4 0x1425d57a0
namespace f4m_1425d57a0 {
// The assertion dispatcher.  src: reasoned name
extern "C" bool FUN_14259b540(const char* aExpression, const char* aMessage,
                              const char* aFile, unsigned int aLine);

// Assertion strings and the source file name.
// src: strings in the executable
extern "C" char DAT_143038710[];  // file path
extern "C" char DAT_143038768[];  // "OperationId not set."
extern "C" char DAT_143038780[];  // "this->GetOperationId() != INVALID_OPERATION_ID"

// The callback signature.  src: reasoned name
typedef int (*DispatchFn)(void* aContext, void* aOperationId, void* aRequest,
                          void* aCallback, void* aState);

// The network operation record.
// src: reasoned name
struct NetObject
{
    char pad0[0x08];
    void* m_pOperationId;   // +0x08
    char pad10[0x01];
    char m_request[0x07];   // +0x11
    void* m_pCallback;      // +0x18
    char m_state[0x08];     // +0x20
    char pad28[0x420];
    void* m_pContext;       // +0x448
    DispatchFn m_pfnDispatch;  // +0x450
};

// Fails the operation-id assertion and dispatches the request.
// src: reasoned name
void FUN_1425d57a0(NetObject* self)
{
    if (self->m_pOperationId == (void*)-1)
    {
        if (FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3C))
            __debugbreak();
    }

    self->m_pfnDispatch(self->m_pContext, self->m_pOperationId, self->m_request,
                        self->m_pCallback, self->m_state);
}
}   // namespace f4m_1425d57a0

// @f4 0x1425d5800
namespace f4m_1425d5800 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425d5800 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425d5800() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425d5800() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425d5800 {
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

// src: PC_PDB_2019 0x1425d5800
void CallbackBind_1425d5800::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425d5800 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425d5800

// @f4 0x1425d58c0
namespace f4m_1425d58c0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425d58c0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425d58c0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425d58c0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425d58c0 {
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

// src: PC_PDB_2019 0x1425d58c0
void CallbackBind_1425d58c0::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425d58c0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425d58c0

// @f4 0x1425d5980
namespace f4m_1425d5980 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425d5980 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425d5980() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425d5980() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425d5980 {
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

// src: PC_PDB_2019 0x1425d5980
void CallbackBind_1425d5980::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425d5980 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425d5980

// @f4 0x1425d5a40
namespace f4m_1425d5a40 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425d5a40 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425d5a40() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425d5a40() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425d5a40 {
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

// src: PC_PDB_2019 0x1425d5a40
void CallbackBind_1425d5a40::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425d5a40 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425d5a40

// @f4 0x1425d5b00
namespace f4m_1425d5b00 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425d5b00 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425d5b00() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425d5b00() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425d5b00 {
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

// src: PC_PDB_2019 0x1425d5b00
void CallbackBind_1425d5b00::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425d5b00 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425d5b00

// @f4 0x1425d5bc0
namespace f4m_1425d5bc0 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425d5bc0 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425d5bc0() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425d5bc0() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425d5bc0 {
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

// src: PC_PDB_2019 0x1425d5bc0
void CallbackBind_1425d5bc0::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425d5bc0 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425d5bc0

// @f4 0x1425d5c80
namespace f4m_1425d5c80 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425d5c80 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425d5c80() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425d5c80() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425d5c80 {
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

// src: PC_PDB_2019 0x1425d5c80
void CallbackBind_1425d5c80::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425d5c80 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425d5c80

// @f4 0x1425d5d40
namespace f4m_1425d5d40 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425d5d40 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425d5d40() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425d5d40() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425d5d40 {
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

// src: PC_PDB_2019 0x1425d5d40
void CallbackBind_1425d5d40::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425d5d40 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425d5d40

// @f4 0x1425d5e00
namespace f4m_1425d5e00 {
struct Bnet_VCCS_Fulfillment_EntitlementId;  // bnet::VCCS::Fulfillment::EntitlementId

// BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>
struct Bnet_VCCS_Fulfillment_EntitlementIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Bnet_VCCS_Fulfillment_EntitlementIdArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1425d5e00

// @f4 0x1425d5e30
namespace f4m_1425d5e30 {
class CallbackBind_1425d5e30;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d5e30Ptr
{
public:
    ~CallbackBind_1425d5e30Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d5e30* m_ptr;
    void (*m_deleter)(CallbackBind_1425d5e30*);
};

CallbackBind_1425d5e30Ptr FUN_1425cc350(const CallbackBind_1425d5e30& source);
FUN_142590ef0 FUN_1425ce000(CallbackBind_1425d5e30Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5e30.
class CallbackBind_1425d5e30
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PC_PDB_2019 0x1425d5e30
FUN_142590ef0 CallbackBind_1425d5e30::Clone() const
{
    return FUN_1425ce000(FUN_1425cc350(*this));
}
}   // namespace f4m_1425d5e30

// @f4 0x1425d5e90
namespace f4m_1425d5e90 {
class CallbackBind_1425d5e90;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590f70
{
public:
    ~FUN_142590f70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d5e90Ptr
{
public:
    ~CallbackBind_1425d5e90Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d5e90* m_ptr;
    void (*m_deleter)(CallbackBind_1425d5e90*);
};

CallbackBind_1425d5e90Ptr FUN_1425cc510(const CallbackBind_1425d5e90& source);
FUN_142590f70 FUN_1425ce060(CallbackBind_1425d5e90Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5e90.
class CallbackBind_1425d5e90
{
public:
    virtual FUN_142590f70 Clone() const;
};

// src: PC_PDB_2019 0x1425d5e90
FUN_142590f70 CallbackBind_1425d5e90::Clone() const
{
    return FUN_1425ce060(FUN_1425cc510(*this));
}
}   // namespace f4m_1425d5e90

// @f4 0x1425d5ef0
namespace f4m_1425d5ef0 {
class CallbackBind_1425d5ef0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425d3ab0
{
public:
    ~FUN_1425d3ab0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d5ef0Ptr
{
public:
    ~CallbackBind_1425d5ef0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d5ef0* m_ptr;
    void (*m_deleter)(CallbackBind_1425d5ef0*);
};

CallbackBind_1425d5ef0Ptr FUN_1425cc640(const CallbackBind_1425d5ef0& source);
FUN_1425d3ab0 FUN_1425ce0c0(CallbackBind_1425d5ef0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5ef0.
class CallbackBind_1425d5ef0
{
public:
    virtual FUN_1425d3ab0 Clone() const;
};

// src: PC_PDB_2019 0x1425d5ef0
FUN_1425d3ab0 CallbackBind_1425d5ef0::Clone() const
{
    return FUN_1425ce0c0(FUN_1425cc640(*this));
}
}   // namespace f4m_1425d5ef0

// @f4 0x1425d5f50
namespace f4m_1425d5f50 {
class CallbackBind_1425d5f50;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425d3af0
{
public:
    ~FUN_1425d3af0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d5f50Ptr
{
public:
    ~CallbackBind_1425d5f50Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d5f50* m_ptr;
    void (*m_deleter)(CallbackBind_1425d5f50*);
};

CallbackBind_1425d5f50Ptr FUN_1425cc770(const CallbackBind_1425d5f50& source);
FUN_1425d3af0 FUN_1425ce120(CallbackBind_1425d5f50Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5f50.
class CallbackBind_1425d5f50
{
public:
    virtual FUN_1425d3af0 Clone() const;
};

// src: PC_PDB_2019 0x1425d5f50
FUN_1425d3af0 CallbackBind_1425d5f50::Clone() const
{
    return FUN_1425ce120(FUN_1425cc770(*this));
}
}   // namespace f4m_1425d5f50

// @f4 0x1425d5fb0
namespace f4m_1425d5fb0 {
class CallbackBind_1425d5fb0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425d3b30
{
public:
    ~FUN_1425d3b30();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d5fb0Ptr
{
public:
    ~CallbackBind_1425d5fb0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d5fb0* m_ptr;
    void (*m_deleter)(CallbackBind_1425d5fb0*);
};

CallbackBind_1425d5fb0Ptr FUN_1425cc8a0(const CallbackBind_1425d5fb0& source);
FUN_1425d3b30 FUN_1425ce180(CallbackBind_1425d5fb0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5fb0.
class CallbackBind_1425d5fb0
{
public:
    virtual FUN_1425d3b30 Clone() const;
};

// src: PC_PDB_2019 0x1425d5fb0
FUN_1425d3b30 CallbackBind_1425d5fb0::Clone() const
{
    return FUN_1425ce180(FUN_1425cc8a0(*this));
}
}   // namespace f4m_1425d5fb0
