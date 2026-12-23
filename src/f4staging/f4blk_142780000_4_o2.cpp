// src/f4staging/f4blk_142780000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142784050
namespace f4m_142784050 {
// Deleting destructor: releases the fixed string at +0x10, runs the base destructor and frees the object on the
// engine heap when asked.
// src: reasoned name unknown; kept as the placeholder.

struct FixedString142784050 {
    const char* data;
};

struct Object142784050 {
    uint8_t unk00[0x10];
    FixedString142784050 name;
};

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void FUN_141b0f450(void* heap, int32_t* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);
void FUN_141b41e60(FixedString142784050* string);   // fixed-string release
void FUN_14270a140(Object142784050* object);         // base destructor

Object142784050* FUN_142784050(Object142784050* object, uint32_t flags)
{
    FUN_141b41e60(&object->name);
    FUN_14270a140(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142784050

// @f4 0x1427840c0
namespace f4m_1427840c0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f096702f25223fa3b599c8bf13f939fd>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f096702f : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f096702f* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f096702f...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f096702f* CachedErrorMessageImpl_f096702f::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f096702f::~CachedErrorMessageImpl_f096702f();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427840c0

// @f4 0x142784130
namespace f4m_142784130 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f264e7f2505fd732903c515b362a8149>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f264e7f2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f264e7f2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f264e7f2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f264e7f2* CachedErrorMessageImpl_f264e7f2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f264e7f2::~CachedErrorMessageImpl_f264e7f2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142784130

// @f4 0x1427841a0
namespace f4m_1427841a0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f2db2796f70b19f4c30c278bc3281ece>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f2db2796 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f2db2796* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f2db2796...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f2db2796* CachedErrorMessageImpl_f2db2796::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f2db2796::~CachedErrorMessageImpl_f2db2796();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427841a0

// @f4 0x142784210
namespace f4m_142784210 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* memory, bool aligned);

// Cached string handle released by its out-of-line destructor.
struct CachedString {
    const char* data;
};
void FUN_141b41e60(CachedString* text);

// Script error message holder: vtable, lambda capture, cached message text.
struct CachedErrorMessageImpl {
    const void* const* vtable;
    const void* capture;
    CachedString message;

    CachedErrorMessageImpl* FUN_142784210(uint32_t flags);
};
void FUN_14270a140(CachedErrorMessageImpl* message);

CachedErrorMessageImpl* CachedErrorMessageImpl::FUN_142784210(uint32_t flags) {
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142784210

// @f4 0x142784280
namespace f4m_142784280 {
// The event sink's virtual table.
extern const void* const DAT_143080e58[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_142784280(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_143080e58;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142784280

// @f4 0x1427842d0
namespace f4m_1427842d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427842d0(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427842d0

// @f4 0x142784320
namespace f4m_142784320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080ed8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142784320(void** self, uint32_t flags) {
    *self = DAT_143080ed8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784320

// @f4 0x142784370
namespace f4m_142784370 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080ed8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142784370(void** self, uint32_t flags) {
    *self = DAT_143080ed8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784370

// @f4 0x1427843c0
namespace f4m_1427843c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080ed8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427843c0(void** self, uint32_t flags) {
    *self = DAT_143080ed8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427843c0

// @f4 0x142784410
namespace f4m_142784410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e58[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142784410(void** self, uint32_t flags) {
    *self = DAT_143080e58;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784410

// @f4 0x142784460
namespace f4m_142784460 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142784460(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784460

// @f4 0x1427844b0
namespace f4m_1427844b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427844b0(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427844b0

// @f4 0x142784500
namespace f4m_142784500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e58[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142784500(void** self, uint32_t flags) {
    *self = DAT_143080e58;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784500

// @f4 0x142784550
namespace f4m_142784550 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142784550(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142784550

// @f4 0x1427845a0
namespace f4m_1427845a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143080e98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427845a0(void** self, uint32_t flags) {
    *self = DAT_143080e98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427845a0

// @f4 0x1427845f0
namespace f4m_1427845f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307d548[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427845f0(void** self, uint32_t flags) {
    *self = DAT_14307d548;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427845f0

// @f4 0x142784640
namespace f4m_142784640 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142784640Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A count of references kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

namespace BSScript {

// The type of a script value.  src: PC_PDB_2019 BSScript::TypeInfo
class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct
    };

    TypeInfo(RawType aType)
    {
        uData.uiRawType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(const TypeInfo& aType) : uData(aType.uData) {}

    union Data {
        RawType eRawType;
        uint64_t uiRawType;
    } uData;
};

// A script value.  src: PC_PDB_2019 BSScript::Variable
class Variable {
public:
    Variable() : VarType(TypeInfo::kNone), uiValue(0) {}

    void Swap(Variable& aOther)
    {
        TypeInfo type(VarType);
        VarType = aOther.VarType;
        aOther.VarType = type;
        uint64_t value = uiValue;
        uiValue = aOther.uiValue;
        aOther.uiValue = value;
    }

    TypeInfo VarType;
    uint64_t uiValue;
};

// A BSTArray<Variable> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown142784640Array {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A script array.  src: PC_PDB_2019 BSScript::Array
class Array : public BSIntrusiveRefCounted {
public:
    void AddElement(Variable&& arNewValue);

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    Unknown142784640Array ElementsA;
};

// Moves arNewValue to the end of the array.
// src: PC_PDB_2019 0x142784640
void Array::AddElement(Variable&& arNewValue)
{
    Unknown142784640Array& elements = ElementsA;
    Unknown142784640Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &elements.allocator;
    uint32_t index = elements.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), elements.allocator.capacity, sizeof(Variable));
    functor.vtable = DAT_142c496c8;
    Variable* slot = static_cast<Variable*>(elements.allocator.data) + index;
    if (slot) {
        Variable* added = new (slot) Variable();
        arNewValue.Swap(*added);
    }
}

}
}   // namespace f4m_142784640

// @f4 0x1427846e0
namespace f4m_1427846e0 {
namespace BSScript
{
    // A value's type: a small type code, or a pointer to a complex type.
    union TypeInfo_1427846e0
    {
        TypeInfo_1427846e0(uint32_t code)
        {
            raw = 0;
            this->code = code;
        }

        uint32_t code;
        uint64_t raw;
    };

    // src: RTTI
    class Variable
    {
    public:
        Variable(const Variable& other) : type(0), value(0) { FUN_1426f0fb0(other); }
        void FUN_1426f0fb0(const Variable& other) throw(); // assignment

        TypeInfo_1427846e0 type;  // 0x00
        uint64_t           value; // 0x08
    };
}

// Grows the array to hold at least count items.
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct VariableArray_1427846e0 : BSTArrayHeapAllocator, BSTArrayBase
{
    int32_t FUN_1427846e0(const BSScript::Variable& value, uint32_t count);
};

// Appends count copies of the value; returns the index of the first one, or -1 when the array cannot grow.
int32_t VariableArray_1427846e0::FUN_1427846e0(const BSScript::Variable& value, uint32_t count)
{
    uint32_t first = size;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (!FUN_141b10f40(this, functor, capacity, first + count, sizeof(BSScript::Variable)))
    {
        return -1;
    }
    BSScript::Variable* item = static_cast<BSScript::Variable*>(data) + size;
    if (count)
    {
        uint64_t remaining = count;
        do
        {
            new (item) BSScript::Variable(value);
            ++item;
        } while (--remaining);
    }
    size += count;
    return first;
}
}   // namespace f4m_1427846e0

// @f4 0x1427847b0
namespace f4m_1427847b0 {
// src: PC_PDB_2019 0x1427847b0
// void BSScript::Array::ClearElements() (BSScript/BSScriptInternalCodeTasklet.cpp): releases every element value and
// frees the element list.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;   // 00
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    uintptr_t uiRawType;
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    TypeInfo VarType;   // 00
    void* pValue;       // 08

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::Array)
class Array : public BSIntrusiveRefCounted
{
public:
    void ClearElements();

    TypeInfo ElementType;                                   // 08
    BSSpinLock ElementsLock;                                // 10
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;    // 18
};

void Array::ClearElements()
{
    ElementsA.Clear(true);
}

}   // namespace BSScript
}   // namespace f4m_1427847b0

// @f4 0x142784840
namespace f4m_142784840 {
namespace BSScript {

class Object {
public:
    uint64_t GetHandle() const;                 // 0x1426ec110
    bool GetBoundToSameCObject(const Object& akOther) const;
};

}  // namespace BSScript

// The binding table consulted through its virtual slot 6.  src: reasoned name
struct BindingHost {
    virtual uint64_t slot0() = 0;
    virtual uint64_t slot1() = 0;
    virtual uint64_t slot2() = 0;
    virtual uint64_t slot3() = 0;
    virtual uint64_t slot4() = 0;
    virtual uint64_t slot5() = 0;
    virtual uint64_t slot6() = 0;
};

extern "C" BindingHost* DAT_14671e578;

// src: PC_PDB_2019 0x142784840
bool BSScript::Object::GetBoundToSameCObject(const Object& akOther) const
{
    const uint64_t handle = GetHandle();
    const uint64_t bound = DAT_14671e578->slot6();
    if (handle != bound && handle == akOther.GetHandle())
        return true;
    return false;
}
}   // namespace f4m_142784840

// @f4 0x142784890
namespace f4m_142784890 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void FUN_14270ac20(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142784890 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Object values cannot be less than another")
void CachedErrorMessage_142784890::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Object values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142784890

// @f4 0x142784940
namespace f4m_142784940 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void FUN_14270ac20(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void DAT_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142784940 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Object values cannot be greater than another")
void CachedErrorMessage_142784940::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Object values cannot be greater than another", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142784940

// @f4 0x1427849f0
namespace f4m_1427849f0 {
struct FixedString
{
    const char* text;
};

struct DiagnosticContext;
struct DiagnosticOwner
{
    void* methods;
    void* owner;
    DiagnosticContext* diagnostics;
};

struct DiagnosticSource
{
    DiagnosticOwner* owner;
};

struct DiagnosticCache
{
    void* methods;
    DiagnosticSource* source;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(FixedString* text, const char* value);
void FUN_141b41e70(FixedString* text, const char* value);
FixedString* FUN_141b41ed0(FixedString* target, const FixedString* source);
void FUN_142b57d10();
int FUN_142936bcc(void (*cleanup)());
void FUN_14270ac20(DiagnosticContext* context, const char* message, uint32_t severity,
                   char* output, uint32_t capacity);

FixedString* FUN_1427849f0(DiagnosticCache* cache, FixedString* result)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }

    if (cache->message.text == DAT_1458d4170.text)
    {
        char diagnostic[1024];
        FUN_14270ac20(cache->source->owner->diagnostics,
            "Struct values cannot be greater than another", 2, diagnostic, sizeof(diagnostic));
        FUN_141b41e70(&cache->message, diagnostic);
    }

    return FUN_141b41ed0(result, &cache->message);
}
}   // namespace f4m_1427849f0

// @f4 0x142784aa0
namespace f4m_142784aa0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void FUN_14270ac20(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void DAT_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142784aa0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Arrays cannot be less than another")
void CachedErrorMessage_142784aa0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Arrays cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142784aa0

// @f4 0x142784b50
namespace f4m_142784b50 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080378;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142784b50(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_143080378, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142784b50

// @f4 0x142784c00
namespace f4m_142784c00 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080598;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142784c00(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_143080598, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142784c00

// @f4 0x142784cb0
namespace f4m_142784cb0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14277a520(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142784cb0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277a520(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142784cb0

// @f4 0x142784d30
namespace f4m_142784d30 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void FUN_14270ac20(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void DAT_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage_142784d30 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage_142784d30::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FUN_14270ac20((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142784d30

// @f4 0x142784de0
namespace f4m_142784de0 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080980;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142784de0(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_143080980, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142784de0

// @f4 0x142784e90
namespace f4m_142784e90 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14277b640(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142784e90(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277b640(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142784e90

// @f4 0x142784f10
namespace f4m_142784f10 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_143080938;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_142784f10(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_143080938, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_142784f10

// @f4 0x142784fc0
namespace f4m_142784fc0 {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
struct ScriptExecutionState;

struct ScriptErrorContext
{
    virtual ~ScriptErrorContext();
    ScriptExecutionState* state;
    ErrorFormatter* formatter;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, const FixedString* source);
void FUN_14270ac20(ErrorFormatter* formatter, const char* message, int32_t severity, char* buffer, uint32_t capacity);
void FUN_141b41e70(FixedString* destination, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    ScriptErrorContext* const* context;
    FixedString message;

    FixedString* FUN_142784fc0(FixedString* output);
};

FixedString* CachedErrorMessage::FUN_142784fc0(FixedString* output)
{
    if (message.text == EmptyMessage().text)
    {
        char buffer[1024];
        FUN_14270ac20((*context)->formatter, "Cannot add values to an array with a negative or zero count", 2, buffer, sizeof(buffer));
        FUN_141b41e70(&message, buffer);
    }

    return FUN_141b41ed0(output, &message);
}
}   // namespace f4m_142784fc0
