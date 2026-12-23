// src/f4staging/f4blk_142700000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x142709010
namespace f4m_142709010 {
// The heap block of a BSTSmallArray with N bytes of local storage.  src: RTTI (the functor's class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;  // bit 31: the items are in the local storage
    char pad04[4];
    union {
        void* heap;
        char local[N];
    } data;
};

struct Array_142709010 : public BSTSmallArrayHeapAllocator<48>, public BSTArrayBase {
};

// Grows the array by one uninitialized 16-byte item (BSTArrayBase::AddUninitialized).
uint32_t FUN_142709010(Array_142709010* array)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48> > functor(array);
    return array->AddUninitialized(functor, array->capacity & 0x7FFFFFFF, 0x10);
}
}   // namespace f4m_142709010

// @f4 0x142709050
namespace f4m_142709050 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142709050(bool enable);
};

void NiCamera::FUN_142709050(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142709050

// @f4 0x142709080
namespace f4m_142709080 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct OwnedBuffer
{
    void* data;
    size_t size;
};

struct BufferArray
{
    uint32_t capacityAndStorage;
    union
    {
        OwnedBuffer* heapEntries;
        OwnedBuffer inlineEntries[3];
    };
    uint32_t size;

    OwnedBuffer* Entries()
    {
        return (capacityAndStorage >> 31) ? inlineEntries : heapEntries;
    }

    void FUN_142709080(bool releaseStorage);
};

void FUN_141b11be0(BufferArray* array);

void BufferArray::FUN_142709080(bool releaseStorage)
{
    if (Entries())
    {
        const uint32_t count = size;
        OwnedBuffer* entry = Entries();
        if (count)
        {
            size_t remaining = count;
            do
            {
                void* buffer = entry->data;
                if (buffer)
                {
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
                }
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
        {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_142709080

// @f4 0x142709440
namespace f4m_142709440 {
// 16-byte element owning a block from the default memory pool.
struct PooledBlockEntry {
    void* block;
    uint64_t extra;
};

// Array with small-buffer storage: the high bit of the header says the elements live inline.
struct SmallPooledBlockArray {
    uint32_t header;
    uint32_t pad04;
    union {
        PooledBlockEntry* heapData;
        PooledBlockEntry localData[1];
    };

    PooledBlockEntry* GetData() { return (header & 0x80000000) ? localData : heapData; }
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// src: reasoned name; frees the pooled blocks of `count` elements starting at `index`.
void SmallPooledBlockArray_FreeRange(SmallPooledBlockArray* array, uint32_t index, uint32_t count)
{
    PooledBlockEntry* entry = &array->GetData()[index];
    if (count) {
        uint64_t remaining = count;
        do {
            void* block = entry->block;
            if (block) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, block, 0);
            }
            ++entry;
        } while (--remaining);
    }
}
}   // namespace f4m_142709440

// @f4 0x1427094e0
namespace f4m_1427094e0 {
class BSFixedString {
    void* pData;
public:
    BSFixedString();
    BSFixedString(BSFixedString const&);
    BSFixedString& operator=(BSFixedString const&);
    ~BSFixedString();
};

// src: PC_PDB_2019 0x1427094e0
namespace BSScript {
class TypeInfo {
public:
    union { void* ptr; unsigned int dword; } uData;
    TypeInfo() { uData.ptr = 0; uData.dword = 0; }
};
namespace Internal {
struct EmptyEntry {
    BSFixedString name;
    BSScript::TypeInfo type;
};
typedef struct {
    EmptyEntry* pEntries;
    unsigned short usParamCount;
    unsigned short usTotalEntries;
    void GetLocal(unsigned int auiLocal, BSFixedString& arsLocalName, BSScript::TypeInfo& arkLocalType) const throw();
} VDescTable;
}}
// src: PC_PDB_2019 0x1427094e0
extern "C" BSScript::Internal::EmptyEntry DAT_14671e6e8;
extern "C" unsigned int DAT_14671e6f8;
extern "C" void DAT_142c074e0();

void BSScript::Internal::VDescTable::GetLocal(unsigned int auiLocal,
    BSFixedString& arsLocalName, BSScript::TypeInfo& arkLocalType) const throw()
{
    unsigned int index = usParamCount + auiLocal;
    EmptyEntry const* ent;
    if (index < usTotalEntries) {
        ent = &pEntries[index];
    } else {
        if (!(DAT_14671e6f8 & 1)) {
            DAT_14671e6f8 |= 1;
            new (&DAT_14671e6e8.name) BSFixedString();
            DAT_14671e6e8.type.uData.ptr = 0;
            DAT_14671e6e8.type.uData.dword = 0;
            atexit((void (*)())DAT_142c074e0);
        }
        ent = &DAT_14671e6e8;
    }
    arsLocalName = *(BSFixedString const*)ent;
    arkLocalType.uData = ent->type.uData;
}
}   // namespace f4m_1427094e0

// @f4 0x142709580
namespace f4m_142709580 {
extern "C" void FUN_142705c00(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

struct Tail_142709580 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint32_t flags;  
    uint32_t unk2c;  
    uint64_t data;   
};

int64_t FUN_142709580(Tail_142709580** arg1, uint32_t arg2, uint32_t arg3)
{
    Tail_142709580* value1 = *arg1;
    Tail_142709580* tail = (Tail_142709580*)((char*)value1 - 0x10);
    uint32_t value3 = 0;
    uint32_t value4 = arg3;
    FUN_142705c00((uint64_t)value1, (uint64_t)arg1, (uint32_t)arg2, (uint64_t)&value4, (uint64_t)&value3);
    int64_t value2 = (int64_t)value1 + 0x20;
    if ((tail->flags & 0x80000000) == 0)
        value2 = (int64_t)tail->data;
    return *(int64_t*)(value2 + (uint64_t)value4 * 0x10) + value3 + 4;
}
}   // namespace f4m_142709580

// @f4 0x1427095e0
namespace f4m_1427095e0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1427095e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1427095e0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1427095e0::FUN_1427095e0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1427095e0

// @f4 0x142709620
namespace f4m_142709620 {
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

void FUN_142709620(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10d50(arg1 + 0x18, reinterpret_cast<uintptr_t>(&localState1), (arg2 > arg3) ? arg2 : arg3, 8);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(arg3 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x18) = arg3;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_142709620

// @f4 0x142709680
namespace f4m_142709680 {
// Does nothing (an empty override or callback).
void FUN_142709680()
{
}
}   // namespace f4m_142709680

// @f4 0x142709690
namespace f4m_142709690 {
namespace BSScript
{
    class TypeInfo
    {
    public:
        union
        {
            unsigned __int64 raw;
            unsigned int low;
        };
    };

    class BSFixedString
    {
    public:
        const void* data;
    };

    template<class A, class B>
    class BSTTuple
    {
    public:
        A First;
        B Second;
    };

    namespace Internal
    {
        class VDescTable
        {
            static BSTTuple<BSFixedString, TypeInfo> const& QEmpty();
        };
    }
}

// src: PC_PDB_2019 0x142709690
// Original source file: BSScript/BSScriptStack.cpp
extern BSScript::BSTTuple<BSScript::BSFixedString, BSScript::TypeInfo> DAT_14671e6e8;
extern unsigned int DAT_14671e6f8;

extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_142c074e0();
extern "C" void __cdecl FUN_142936bcc(void (__cdecl*)());

BSScript::BSTTuple<BSScript::BSFixedString, BSScript::TypeInfo> const&
BSScript::Internal::VDescTable::QEmpty()
{
    if ((DAT_14671e6f8 & 1) == 0)
    {
        DAT_14671e6f8 |= 1;
        FUN_141b41ca0(&DAT_14671e6e8.First);
        DAT_14671e6e8.Second.raw = 0;
        DAT_14671e6e8.Second.low = 0;
        FUN_142936bcc(FUN_142c074e0);
    }
    return DAT_14671e6e8;
}
}   // namespace f4m_142709690

// @f4 0x142709880
namespace f4m_142709880 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142709880(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_142709880

// @f4 0x1427098f0
namespace f4m_1427098f0 {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

static MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct Entry_FUN_1427098f0 {
    void* memory;
    uint64_t unk08;
};

// Small-buffer stack: the top bit of flags says the entries live inside the object.
struct Stack_FUN_1427098f0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        Entry_FUN_1427098f0* heapEntries;  // +0x08
        Entry_FUN_1427098f0 localEntries[3];
    };
    uint32_t count;  // +0x38

    Entry_FUN_1427098f0* Entries() { return (flags & 0x80000000) ? localEntries : heapEntries; }
};

void FUN_1427098f0(Stack_FUN_1427098f0* stack)
{
    uint32_t last = stack->count - 1;
    void* memory = stack->Entries()[last].memory;
    if (memory) {
        GetMemoryManager()->Deallocate(memory, false);
    }
    --stack->count;
}
}   // namespace f4m_1427098f0

// @f4 0x142709960
namespace f4m_142709960 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b5f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_07eb95b259b64dbe637196df0095a500>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_07eb95b2_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b5f8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_142709960

// @f4 0x1427099e0
namespace f4m_1427099e0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b678;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_299489c7fc39f925edd3aa5540d66d13>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_299489c7_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b678;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_1427099e0

// @f4 0x142709a80
namespace f4m_142709a80 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b638;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c1f664d5de6418541cd3f8f73d60d6>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_95c1f664_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b638;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_142709a80

// @f4 0x142709b00
namespace f4m_142709b00 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_07eb95b2...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda07eb95b2FuncImpl
{
    virtual Lambda07eb95b2FuncImpl* _Copy(void* where) = 0;
    virtual Lambda07eb95b2FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda07eb95b2FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda07eb95b2FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142709b00

// @f4 0x142709b60
namespace f4m_142709b60 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_299489c7...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda299489c7FuncImpl
{
    virtual Lambda299489c7FuncImpl* _Copy(void* where) = 0;
    virtual Lambda299489c7FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda299489c7FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda299489c7FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142709b60

// @f4 0x142709bc0
namespace f4m_142709bc0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_95c1f664...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda95c1f664FuncImpl
{
    virtual Lambda95c1f664FuncImpl* _Copy(void* where) = 0;
    virtual Lambda95c1f664FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda95c1f664FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda95c1f664FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142709bc0

// @f4 0x142709c20
namespace f4m_142709c20 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void FUN_1427107c0(unsigned __int64, void*);
void FUN_142709c20(Obj* self, unsigned __int64 a) { FUN_1427107c0(a, self->m_v); }
}   // namespace f4m_142709c20

// @f4 0x142709c30
namespace f4m_142709c30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1427076c0(void*);

void FUN_142709c30(Object* apArg1)
{
    FUN_1427076c0(&apArg1->m8);
}
}   // namespace f4m_142709c30

// @f4 0x142709c40
namespace f4m_142709c40 {
extern "C" {
    uint64_t FUN_1426ec110(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

bool FUN_142709c40(TargetObject* self, void* param) {
    uint64_t result = FUN_1426ec110(param);
    return result == self->unk_field_2;
}
}   // namespace f4m_142709c40

// @f4 0x142709cc0
namespace f4m_142709cc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142709cc0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142709cc0

// @f4 0x142709cd0
namespace f4m_142709cd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142709cd0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142709cd0

// @f4 0x142709ce0
namespace f4m_142709ce0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142709ce0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142709ce0

// @f4 0x142709cf0
namespace f4m_142709cf0 {
class NiPointer {
public:
    bool FUN_142709cf0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_142709cf0()
{
    return pointer == this;
}
}   // namespace f4m_142709cf0

// @f4 0x142709d00
namespace f4m_142709d00 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b5f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_07eb95b259b64dbe637196df0095a500>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_07eb95b2_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b5f8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_142709d00

// @f4 0x142709d80
namespace f4m_142709d80 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b678;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_299489c7fc39f925edd3aa5540d66d13>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_299489c7_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b678;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_142709d80

// @f4 0x142709e20
namespace f4m_142709e20 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307b638;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c1f664d5de6418541cd3f8f73d60d6>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_95c1f664_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_14307b638;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_142709e20

// @f4 0x142709eb0
namespace f4m_142709eb0 {
// src: reasoned name

extern unsigned char DAT_1438bd5c0[];

void* FUN_142709eb0()
{
    return DAT_1438bd5c0;
}
}   // namespace f4m_142709eb0

// @f4 0x142709ec0
namespace f4m_142709ec0 {
// src: reasoned name

extern unsigned char DAT_1438bd640[];

void* FUN_142709ec0()
{
    return DAT_1438bd640;
}
}   // namespace f4m_142709ec0

// @f4 0x142709ed0
namespace f4m_142709ed0 {
// src: reasoned name

extern unsigned char DAT_1438bd600[];

void* FUN_142709ed0()
{
    return DAT_1438bd600;
}
}   // namespace f4m_142709ed0

// @f4 0x142709ee0
namespace f4m_142709ee0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_142709ee0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142709ee0

// @f4 0x142709f10
namespace f4m_142709f10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142709f10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_142709f10

// @f4 0x142709f60
namespace f4m_142709f60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142709f60(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_142709f60

// @f4 0x142709fb0
namespace f4m_142709fb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142709fb0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_142709fb0
