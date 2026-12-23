// src/f4staging/f4blk_1413e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413e5360
namespace f4m_1413e5360 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142da2f68;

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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0b964dbed50845a5b080c9e8b152e95b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_0b964dbe_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142da2f68;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413e5360

// @f4 0x1413e53e0
namespace f4m_1413e53e0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142da2fa8;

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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6b0764d404d008b173edce8b25a702d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_6b0764d4_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142da2fa8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413e53e0

// @f4 0x1413e5460
namespace f4m_1413e5460 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0b964dbe...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda0b964dbeFuncImpl
{
    virtual Lambda0b964dbeFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0b964dbeFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0b964dbeFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda0b964dbeFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413e5460

// @f4 0x1413e54c0
namespace f4m_1413e54c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6b0764d4...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda6b0764d4FuncImpl
{
    virtual Lambda6b0764d4FuncImpl* _Copy(void* where) = 0;
    virtual Lambda6b0764d4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6b0764d4FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda6b0764d4FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413e54c0

// @f4 0x1413e5520
namespace f4m_1413e5520 {
void FUN_1413dde40(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t FUN_1413e5520(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>((p0 + 0x8));
    FUN_1413dde40(v2, p1, v1);
    return 1;
}
}   // namespace f4m_1413e5520

// @f4 0x1413e5540
namespace f4m_1413e5540 {
void FUN_1413dde40(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t FUN_1413e5540(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>((p0 + 0x8));
    FUN_1413dde40(v2, p1, v1);
    return 1;
}
}   // namespace f4m_1413e5540

// @f4 0x1413e55a0
namespace f4m_1413e55a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413e55a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413e55a0

// @f4 0x1413e55b0
namespace f4m_1413e55b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413e55b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413e55b0

// @f4 0x1413e55c0
namespace f4m_1413e55c0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142da2f68;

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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0b964dbed50845a5b080c9e8b152e95b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_0b964dbe_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142da2f68;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413e55c0

// @f4 0x1413e5640
namespace f4m_1413e5640 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142da2fa8;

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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6b0764d404d008b173edce8b25a702d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_6b0764d4_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142da2fa8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413e5640

// @f4 0x1413e56c0
namespace f4m_1413e56c0 {
// src: reasoned name

extern unsigned char DAT_14381ab90[];

void* FUN_1413e56c0()
{
    return DAT_14381ab90;
}
}   // namespace f4m_1413e56c0

// @f4 0x1413e56d0
namespace f4m_1413e56d0 {
// src: reasoned name

extern unsigned char DAT_14381abd0[];

void* FUN_1413e56d0()
{
    return DAT_14381abd0;
}
}   // namespace f4m_1413e56d0

// @f4 0x1413e56e0
namespace f4m_1413e56e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1413e56e0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1413e56e0

// @f4 0x1413e5730
namespace f4m_1413e5730 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1413e5730(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1413e5730

// @f4 0x1413e5780
namespace f4m_1413e5780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1413e5780(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1413e5780

// @f4 0x1413e57d0
namespace f4m_1413e57d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1413e57d0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1413e57d0

// @f4 0x1413e58b0
namespace f4m_1413e58b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1413e58b0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413e58b0

// @f4 0x1413e5900
namespace f4m_1413e5900 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e5900(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413e5900

// @f4 0x1413e5c10
namespace f4m_1413e5c10 {
struct Object;
struct Type1_10;

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Member18_Object k18;
	Member1c_Object k1c;
};

struct Type1_10
{
	char pad00[0x14];
	unsigned int u14;
};

unsigned char FUN_141359470(unsigned __int64, unsigned int);
unsigned char FUN_14135b960(unsigned __int64, void*);

unsigned char FUN_1413e5c10(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_10* v0 = apThis->p10;
	unsigned int v1;
	v1 = 0;
	if (v0)
	{
	v1 = v0->u14;
	}
	unsigned char r0 = FUN_141359470(auiArg1, v1);
	unsigned __int64 v3;
	v3 = r0;
	if ((unsigned char)r0)
	{
	unsigned char r1 = FUN_14135b960(auiArg1, &apThis->k18);
	unsigned __int64 v2;
	v2 = r1;
	if ((unsigned char)r1)
	{
	unsigned char r2 = FUN_14135b960(auiArg1, &apThis->k1c);
	if ((unsigned char)r2)
	{
	return 1;
	}
	v2 = r2;
	}
	v3 = v2;
	}
	return 0;
}
}   // namespace f4m_1413e5c10

// @f4 0x1413e5c80
namespace f4m_1413e5c80 {
struct SaveReader;
struct LoadContext;

struct TESForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t changeFlags;
    uint8_t formType;
};

struct ScriptState
{
    virtual ~ScriptState();

    long referenceCount;
};

struct ScriptSystem
{
    ScriptState* State()
    {
        const size_t stateOffset = 0xb0;
        return *reinterpret_cast<ScriptState**>(reinterpret_cast<char*>(this) + stateOffset);
    }
};

extern ScriptSystem* DAT_1458d3308;
TESForm* FUN_140152c90(uint32_t formId);
bool FUN_1413594c0(SaveReader* reader, uint32_t* formId);
bool FUN_14135ba10(SaveReader* reader, uint32_t* reference, bool* resolved);

struct ScrollCastFunctor
{
    void* vtable;
    uint64_t stackId;
    TESForm* scroll;
    uint32_t caster;
    uint32_t target;
    ScriptState* state;

    bool ReadPayload(SaveReader* reader, bool* resolved);
    bool FUN_1413e5c80(SaveReader* reader, LoadContext* context, bool* resolved);
};

__forceinline bool ScrollCastFunctor::ReadPayload(SaveReader* reader, bool* resolved)
{
    uint32_t formId = 0;
    if (!FUN_1413594c0(reader, &formId))
        return false;
    if (formId)
    {
        TESForm* form = FUN_140152c90(formId);
        bool isScroll;
        if (form && form->formType == 0x1a)
        {
            isScroll = true;
            scroll = form;
        }
        else
        {
            isScroll = false;
        }
        *resolved = *resolved && isScroll;
    }
    return FUN_14135ba10(reader, &caster, resolved)
        && FUN_14135ba10(reader, &target, resolved);
}

bool ScrollCastFunctor::FUN_1413e5c80(SaveReader* reader, LoadContext*, bool* resolved)
{
    const bool loaded = ReadPayload(reader, resolved);
    ScriptState* replacement = DAT_1458d3308->State();
    ScriptState* previous = state;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        state = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            delete previous;
    }
    return loaded;
}
}   // namespace f4m_1413e5c80

// @f4 0x1413e5d70
namespace f4m_1413e5d70 {
// src: PC_PDB_2019 0x1413e5d70
// The vtable of ScrollCastFunctor and the globals used by the latent cast function.
extern "C" {
    extern char DAT_142da3118;                 // ScrollCastFunctor vftable
    extern char DAT_1438cc980;                 // memory manager buffer
    extern unsigned int DAT_1438cce00;         // memory manager init fence
    extern void* DAT_1458d3308;                // GameVM singleton
    void FUN_141b0f450(char*, unsigned int*);
    void* FUN_141b0efd0(void*, size_t, unsigned int, bool);
    unsigned int* FUN_140411410(void*, unsigned int*);
    bool FUN_1413730b0(void*, void*);
}

namespace BSScript {
struct IVirtualMachine {
    void* vtable;
    long refCount;
};
}

struct ScrollItem;
struct TESObjectREFR;

struct DelayFunctor {
    void* vtable;
    long refCount;
};

struct FunctorPointer {
    DelayFunctor* ptr;
    FunctorPointer(DelayFunctor* p) : ptr(p) {
        if (p) _InterlockedIncrement(&p->refCount);
    }
    ~FunctorPointer() {
        DelayFunctor* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            (reinterpret_cast<void (__fastcall *)(DelayFunctor*, int)>(vt[0]))(p, 1);
        }
    }
};

struct ScrollCastFunctor {
    void* vtable;
    long refCount;
    unsigned int stackID;
    void* apSelf;
    unsigned int arg1Handle;
    unsigned int arg2Handle;
    void* apVM;
};

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1413e5d70
bool latentMem_Scroll_Cast(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                           ScrollItem* apSelf, TESObjectREFR* arg1, TESObjectREFR* arg2)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrollCastFunctor* functor = static_cast<ScrollCastFunctor*>(
        FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, false));

    if (functor) {
        unsigned int hArg2, hArg1;
        unsigned int* handle2 = FUN_140411410(arg2, &hArg2);
        unsigned int* handle1 = FUN_140411410(arg1, &hArg1);
        functor->refCount = 0;
        functor->stackID = auiStackID;
        functor->apSelf = apSelf;
        void** slot = &functor->vtable;
        slot[0] = &DAT_142da3118;
        functor->arg1Handle = *handle1;
        functor->arg2Handle = *handle2;
        void** vmSlot = &functor->apVM;
        *vmSlot = apVM;
        if (apVM) _InterlockedIncrement(&apVM->refCount);
    } else {
        functor = nullptr;
    }

    FunctorPointer smartPtr(reinterpret_cast<DelayFunctor*>(functor));
    return FUN_1413730b0(DAT_1458d3308, &smartPtr);
}

} // namespace
} // namespace GameScript
}   // namespace f4m_1413e5d70

// @f4 0x1413e5e80
namespace f4m_1413e5e80 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 26 as "Scroll".  src: STRING "Scroll"
void FUN_1413e5e80(Holder* holder)
{
    holder->sink->Report(26, "Scroll");
}
}   // namespace f4m_1413e5e80

// @f4 0x1413e5fc0
namespace f4m_1413e5fc0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e5fc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e5fc0
