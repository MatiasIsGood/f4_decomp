// src/f4staging/f4blk_142710000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14271d060
namespace f4m_14271d060 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_7f4e4e03...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda7f4e4e03FuncImpl
{
    virtual Lambda7f4e4e03FuncImpl* _Copy(void* where) = 0;
    virtual Lambda7f4e4e03FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda7f4e4e03FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda7f4e4e03FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14271d060

// @f4 0x14271d0c0
namespace f4m_14271d0c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14271c950(void*);

void FUN_14271d0c0(Object* apArg1)
{
    FUN_14271c950(&apArg1->m8);
}
}   // namespace f4m_14271d0c0

// @f4 0x14271d0d0
namespace f4m_14271d0d0 {
struct Obj;

Obj* FUN_14271d0d0(Obj* self)
{
    return self;
}
}   // namespace f4m_14271d0d0

// @f4 0x14271d0e0
namespace f4m_14271d0e0 {
// Returns its argument unchanged.
void* FUN_14271d0e0(void* object)
{
    return object;
}
}   // namespace f4m_14271d0e0

// @f4 0x14271d0f0
namespace f4m_14271d0f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14271d0f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14271d0f0

// @f4 0x14271d100
namespace f4m_14271d100 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307c098;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_7f4e4e03826a9abe37163875e4a1e5f3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_7f4e4e03_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_14307c098;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14271d100

// @f4 0x14271d190
namespace f4m_14271d190 {
// src: reasoned name

extern unsigned char DAT_1438be030[];

void* FUN_14271d190()
{
    return DAT_1438be030;
}
}   // namespace f4m_14271d190

// @f4 0x14271d1a0
namespace f4m_14271d1a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14271d1a0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_14271d1a0

// @f4 0x14271d1f0
namespace f4m_14271d1f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14271d1f0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14271d1f0

// @f4 0x14271d270
namespace f4m_14271d270 {
// The engine's spin lock, created unlocked.
struct UnlockedSpinLock : BSSpinLock
{
    UnlockedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace BSScript
{
    class IMemoryPagePolicy
    {
    public:
        virtual ~IMemoryPagePolicy();
    };

    class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy
    {
    public:
        SimpleAllocMemoryPagePolicy(unsigned int aMinPageSize, unsigned int aMaxPageSize, unsigned int aMaxAllocatedMemory, unsigned int aMaxStackDepth);
        virtual ~SimpleAllocMemoryPagePolicy();

        const unsigned int uiMinPageSizeC;          // 0x08
        const unsigned int uiMaxPageSizeC;          // 0x0C
        const unsigned int uiMaxAllocatedMemoryC;   // 0x10
        const unsigned int MaxStackDepthC;          // 0x14
        bool bIgnoreMemoryLimit;                    // 0x18
        bool bOutOfMemory;                          // 0x19
        UnlockedSpinLock kDataLock;                     // 0x1C
        unsigned int uiCurrentMemorySize;           // 0x24
        unsigned int uiMaxAdditionalAllocations;    // 0x28
    };

    static inline unsigned int ClampValue(unsigned int aValue, unsigned int aMin, unsigned int aMax)
    {
        if (aValue > aMax)
            return aMax;
        if (aValue < aMin)
            return aMin;
        return aValue;
    }

    // Keeps the page sizes, memory budget and stack depth inside their supported ranges.
    // src: PC_PDB_2019 0x14271d270
    SimpleAllocMemoryPagePolicy::SimpleAllocMemoryPagePolicy(unsigned int aMinPageSize, unsigned int aMaxPageSize, unsigned int aMaxAllocatedMemory, unsigned int aMaxStackDepth)
        : uiMinPageSizeC(ClampValue(aMinPageSize, 0x40, 0x2000)),
          uiMaxPageSizeC(ClampValue(aMaxPageSize, 0x40, 0x2000)),
          uiMaxAllocatedMemoryC(ClampValue(aMaxAllocatedMemory, 0x12c00, 0x100000)),
          MaxStackDepthC(ClampValue(aMaxStackDepth, 0x32, 0x1f4)),
          bIgnoreMemoryLimit(false),
          bOutOfMemory(false),
          uiCurrentMemorySize(0),
          uiMaxAdditionalAllocations(0)
    {
    }
}
}   // namespace f4m_14271d270

// @f4 0x14271d310
namespace f4m_14271d310 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307c0d8[];
}

void FUN_14271d310(void* self)
{
    *(void**)self = DAT_14307c0d8;
}
}   // namespace f4m_14271d310

// @f4 0x14271d330
namespace f4m_14271d330 {
// Returns the signed integer in the fourth slot of the block.
int FUN_14271d330(int* block)
{
    return block[3];
}
}   // namespace f4m_14271d330

// @f4 0x14271d340
namespace f4m_14271d340 {
struct Obj
{
    void* unk00;
    void* unk08;
    int unk10;
    int value14;
};

int FUN_14271d340(const Obj* self)
{
    return self->value14;
}
}   // namespace f4m_14271d340

// @f4 0x14271d5a0
namespace f4m_14271d5a0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw(); // lock

extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// Holds a spin lock until the scope ends.
struct Locker_14271d5a0
{
    Locker_14271d5a0(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, NULL); }
    ~Locker_14271d5a0()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: the import's mangled name
class MemoryManager
{
public:
    void Deallocate(void* block, bool aligned) throw();
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// A block whose first word is its size.
struct FUN_14271d5a0_Block
{
    uint32_t size;
};

// Reasoned: a pool that tracks the bytes it has handed out (lock at 0x1c, total at 0x24).
struct FUN_14271d5a0_Pool
{
    void FUN_14271d5a0(FUN_14271d5a0_Block** block);

    uint8_t    unk00[0x1c];
    BSSpinLock lock;      // 0x1c
    uint32_t   allocated; // 0x24
};

// Returns a block to the pool: subtracts its size, clears it and frees it.
void FUN_14271d5a0_Pool::FUN_14271d5a0(FUN_14271d5a0_Block** block)
{
    MemoryContextScope context(0x12);
    if (*block)
    {
        Locker_14271d5a0 locker(&lock);
        allocated -= (*block)->size;
        if (*block)
            (*block)->size = 0;
        FUN_14271d5a0_Block* freed = *block;
        if (freed)
        {
            *block = NULL;
            MemoryManager::GetSingleton().Deallocate(freed, false);
        }
    }
}
}   // namespace f4m_14271d5a0

// @f4 0x14271d6a0
namespace f4m_14271d6a0 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

uint64_t FUN_14271d6a0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = static_cast<uint32_t>(arg2);
    FUN_142936d38((arg1 + 4), 0, static_cast<uint32_t>(arg2));
    return arg1;
}
}   // namespace f4m_14271d6a0

// @f4 0x14271d6d0
namespace f4m_14271d6d0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// Allocates base + extra bytes on the engine heap.
void* FUN_14271d6d0(size_t base, uint32_t extra)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, base + extra, 0, false);
}
}   // namespace f4m_14271d6d0

// @f4 0x14271d720
namespace f4m_14271d720 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// Replaces the held block, freeing the old one on the engine heap.
void** FUN_14271d720(void** holder, void* block)
{
    void* old = *holder;
    if (block != old) {
        *holder = block;
        if (old) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return holder;
}
}   // namespace f4m_14271d720

// @f4 0x14271d7d0
namespace f4m_14271d7d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

namespace BSScript
{
    class IMemoryPagePolicy
    {
    public:
        virtual ~IMemoryPagePolicy() {}
        virtual void Reset() = 0;
    };
}

BSScript::IMemoryPagePolicy* FUN_14271d7d0(BSScript::IMemoryPagePolicy* policy, uint32_t deleteFlags)
{
    policy->BSScript::IMemoryPagePolicy::~IMemoryPagePolicy();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, policy, false);
    }
    return policy;
}
}   // namespace f4m_14271d7d0

// @f4 0x14271d820
namespace f4m_14271d820 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307c0d8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14271d820(void** self, uint32_t flags) {
    *self = DAT_14307c0d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14271d820

// @f4 0x14271d880
namespace f4m_14271d880 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void FUN_141b0f2e0(void* manager, void* mem, bool aligned) throw();

struct ScopedMemoryContext_14271d880
{
    explicit ScopedMemoryContext_14271d880(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14271d880() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct SizedBuffer_14271d880
{
    uint32_t size;
    char data[1];
};

bool FUN_14271d880(uint32_t size, SizedBuffer_14271d880** out) throw()
{
    ScopedMemoryContext_14271d880 scope(0x12);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    SizedBuffer_14271d880* mem = (SizedBuffer_14271d880*)FUN_141b0efd0(&DAT_1438cc980, (size_t)size + 4, 0, false);
    SizedBuffer_14271d880* buf;
    if (mem)
    {
        mem->size = size;
        memset(mem->data, 0, (size_t)size);
        buf = mem;
    }
    else
    {
        buf = 0;
    }
    SizedBuffer_14271d880* old = *out;
    if (buf != old)
    {
        *out = buf;
        if (old)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, old, false);
        }
    }
    return *out != 0;
}
}   // namespace f4m_14271d880

// @f4 0x14271d990
namespace f4m_14271d990 {
// src: PC_PDB_2019 0x14271d990

namespace BSScript {
    class ErrorLogger;
    class IStore;

    struct ILoader {
        virtual ~ILoader();
    };

    template <class T, class RefCount = void>
    class BSTSmartPointer {
    public:
        T* m_ptr;
        BSTSmartPointer() : m_ptr(0) {}
    };

    namespace Internal {
        class ReadableStringTable {
        public:
            char pad[24];
            ReadableStringTable() throw();
        };
    }

    class CompiledScriptLoader : public ILoader {
    public:
        ErrorLogger& rErrorHandler;
        BSTSmartPointer<IStore> pScriptStore;
        Internal::ReadableStringTable StringTable;
        unsigned char ucFileMajorVersion;
        unsigned char ucFileMinorVersion;
        unsigned char ucLoadFlags;

        CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings);
    };

    CompiledScriptLoader::CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings)
        : rErrorHandler(arErrorHandler),
          pScriptStore(),
          StringTable(),
          ucFileMajorVersion(0),
          ucFileMinorVersion(0),
          ucLoadFlags(0)
    {
        if (abLoadDebugInfo) {
            ucLoadFlags |= 1;
        }
        if (abLoadDocStrings) {
            ucLoadFlags |= 2;
        }
    }
}
}   // namespace f4m_14271d990

// @f4 0x14271db30
namespace f4m_14271db30 {
struct RefCounted_14271db30
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_14271db30* object;         
};

void FUN_14271db30(Holder* holder, RefCounted_14271db30** source)
{
    RefCounted_14271db30* incoming = *source;
    RefCounted_14271db30* previous = holder->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_14271db30

// @f4 0x14271dd40
namespace f4m_14271dd40 {
// ReadableStringTable subobject of the loader (src: PDB 1.10.155)
struct ReadableStringTable {
    char pad[0x1a];
};

// BSScript::CompiledScriptLoader layout (src: PDB 1.10.155)
struct BSScript_CompiledScriptLoader {
    char pad0[0x10];                        // +0x00
    void* pScriptStore;                     // +0x10
    ReadableStringTable StringTable;        // +0x18
    unsigned char ucLoadFlags;              // +0x32
};

// Data declarations from DECLS.txt
extern const unsigned char DAT_142c4bb83[]; // empty string literal (src: STRING "")
extern unsigned char DAT_1458d4170[];       // static BSFixedString empty (src: PDB 1.10.155)
extern unsigned int DAT_1458d4178;          // static guard (src: PDB 1.10.155)

// BSScript::Internal::ReadableStringTable::ReadString  // src: PDB 1.10.155
extern char __fastcall FUN_14270e130(void* a_this, void* a_pScriptStore, BSFixedString* a_arsString);
// BSScript::Internal::ReadableStringTable::SkipString  // src: PDB 1.10.155
extern char __fastcall FUN_14270e220(void* a_this, void* a_pScriptStore);

// Function declarations (using a_this instead of 'this' to avoid reserved keyword)
extern BSFixedString& __fastcall FUN_141b41d40(BSFixedString* a_this, const char* src);       // BSFixedString::BSFixedString
extern BSFixedString& __fastcall FUN_141b41ed0(BSFixedString* a_this, BSFixedString* a_rhs); // BSFixedString::operator=
extern void __fastcall FUN_142936bcc(void (__cdecl *)(void));                              // atexit
extern void __cdecl FUN_142b57d10(void);                                                     // atexit destructor thunk

// BSScript::CompiledScriptLoader::ReadDocString  // src: PDB 1.10.155
char __fastcall FUN_14271dd40(char* a_this, BSFixedString* a_arString)
{
    unsigned char ucLoadFlags = ((BSScript_CompiledScriptLoader*)a_this)->ucLoadFlags;
    if ((ucLoadFlags & 1) != 0 && (ucLoadFlags & 2) != 0)
    {
        // ReadString(&this->StringTable, this->pScriptStore, arsString)
        return FUN_14270e130(&((BSScript_CompiledScriptLoader*)a_this)->StringTable, ((BSScript_CompiledScriptLoader*)a_this)->pScriptStore, a_arString);
    }

    unsigned char v5 = FUN_14270e220(&((BSScript_CompiledScriptLoader*)a_this)->StringTable, ((BSScript_CompiledScriptLoader*)a_this)->pScriptStore);

    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40((BSFixedString*)DAT_1458d4170, (const char*)DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }

    FUN_141b41ed0(a_arString, (BSFixedString*)DAT_1458d4170);
    return v5;
}
}   // namespace f4m_14271dd40
