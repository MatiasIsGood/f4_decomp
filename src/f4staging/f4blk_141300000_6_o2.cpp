// src/f4staging/f4blk_141300000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141306010
namespace f4m_141306010 {
struct HashMap_141306010
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1412fc550(HashMap_141306010* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141303c60(HashMap_141306010* map);

void FUN_141306010(HashMap_141306010* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412fc550(map, map->entries, keyHash, key, value, &result))
        FUN_141303c60(map);
}
}   // namespace f4m_141306010

// @f4 0x1413060a0
namespace f4m_1413060a0 {
struct HashMap_1413060a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1412fc6f0(HashMap_1413060a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141303d70(HashMap_1413060a0* map);

void FUN_1413060a0(HashMap_1413060a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412fc6f0(map, map->entries, keyHash, key, value, &result))
        FUN_141303d70(map);
}
}   // namespace f4m_1413060a0

// @f4 0x141306310
namespace f4m_141306310 {
// The scrap allocator std::function uses for its stored callable.  src: RTTI
// (BSTThreadScrapSTLAllocator<void> is in the target's _Func_impl type).
template <class T>
class BSTThreadScrapSTLAllocator {
public:
    BSTThreadScrapSTLAllocator() {}
    ~BSTThreadScrapSTLAllocator() {}
};

// The shared scrap heap and its one-time initialisation state.  src: reasoned name
// (the lazy singleton and heap helpers used across this family).
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
// The std::_Func_impl vtable this callable is stamped with.  src: RTTI
extern "C" char DAT_142d8ec78;

extern "C" void FUN_141b0f450(void* memory, uint32_t* state);
extern "C" void* FUN_141b0e470(void* memory);
extern "C" void* FUN_141b13f70(void* memory, uint64_t size, uint64_t align);

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)>:
// a vptr, three captured words and the (empty) scrap allocator.  src: RTTI
struct FuncImpl_141306310 {
    FuncImpl_141306310(const FuncImpl_141306310& other,
                       const BSTThreadScrapSTLAllocator<FuncImpl_141306310>& allocator)
        : vtable(&DAT_142d8ec78),
          capture08(other.capture08),
          capture10(other.capture10),
          capture18(other.capture18)
    {
    }
    void* vtable;
    uint64_t capture08;
    uint64_t capture10;
    uint64_t capture18;
    BSTThreadScrapSTLAllocator<FuncImpl_141306310> allocator;
};

// Virtual slot 0: clone this callable into _Where, or into a fresh block taken
// from this thread's scrap heap when _Where is null.  src: RTTI (slot 0).
void* FUN_141306310(FuncImpl_141306310* self, void* where)
{
    void* result = where;
    if (!result) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0e470(&DAT_1438cc980);
        result = FUN_141b13f70(memory, sizeof(FuncImpl_141306310), __alignof(FuncImpl_141306310));
    }
    if (result)
        ::new (result) FuncImpl_141306310(*self, BSTThreadScrapSTLAllocator<FuncImpl_141306310>());
    return result;
}
}   // namespace f4m_141306310

// @f4 0x1413063a0
namespace f4m_1413063a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ecf8;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6ceeec5bb504410218d413efc75d68ec>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_6ceeec5b_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ecf8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_1413063a0

// @f4 0x141306430
namespace f4m_141306430 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d8ecb8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return FUN_141b13f70(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d8ecb8), kCallable(a) {}
};

void* FUN_141306430(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_141306430

// @f4 0x1413064f0
namespace f4m_1413064f0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ed38;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_898abd29_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ed38;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1413064f0

// @f4 0x141306580
namespace f4m_141306580 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ec38;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b3fc61b57caa2aa63196986f3e8b20fc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b3fc61b5_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ec38;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_141306580

// @f4 0x141306610
namespace f4m_141306610 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d8ebf8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return FUN_141b13f70(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d8ebf8), kCallable(a) {}
};

void* FUN_141306610(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_141306610

// @f4 0x1413066d0
namespace f4m_1413066d0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_39ffcfa6...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda39ffcfa6FuncImpl
{
    virtual Lambda39ffcfa6FuncImpl* _Copy(void* where) = 0;
    virtual Lambda39ffcfa6FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda39ffcfa6FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda39ffcfa6FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413066d0

// @f4 0x141306730
namespace f4m_141306730 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6ceeec5b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda6ceeec5bFuncImpl
{
    virtual Lambda6ceeec5bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda6ceeec5bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6ceeec5bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda6ceeec5bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141306730

// @f4 0x141306790
namespace f4m_141306790 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_7afa60fa...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda7afa60faFuncImpl
{
    virtual Lambda7afa60faFuncImpl* _Copy(void* where) = 0;
    virtual Lambda7afa60faFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda7afa60faFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda7afa60faFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141306790

// @f4 0x1413067f0
namespace f4m_1413067f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_898abd29...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda898abd29FuncImpl
{
    virtual Lambda898abd29FuncImpl* _Copy(void* where) = 0;
    virtual Lambda898abd29FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda898abd29FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda898abd29FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413067f0

// @f4 0x141306850
namespace f4m_141306850 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b3fc61b5...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdab3fc61b5FuncImpl
{
    virtual Lambdab3fc61b5FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab3fc61b5FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab3fc61b5FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab3fc61b5FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141306850

// @f4 0x1413068b0
namespace f4m_1413068b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c09462a9...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdac09462a9FuncImpl
{
    virtual Lambdac09462a9FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac09462a9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac09462a9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac09462a9FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413068b0

// @f4 0x141306910
namespace f4m_141306910 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1412f01c0(void*);

void FUN_141306910(Object* apArg1)
{
    FUN_1412f01c0(&apArg1->m8);
}
}   // namespace f4m_141306910

// @f4 0x141306920
namespace f4m_141306920 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1412f0c20(void*);

void FUN_141306920(Object* apArg1)
{
    FUN_1412f0c20(&apArg1->m8);
}
}   // namespace f4m_141306920

// @f4 0x141306930
namespace f4m_141306930 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1412f0af0(void*);

void FUN_141306930(Object* apArg1)
{
    FUN_1412f0af0(&apArg1->m8);
}
}   // namespace f4m_141306930

// @f4 0x141306940
namespace f4m_141306940 {
void FUN_1412efd70(void*, void*, void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_1412efd70).
void FUN_141306940(void* p0, void* p1)
{
    FUN_1412efd70(*static_cast<void**>(p1), *reinterpret_cast<void**>(static_cast<char*>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8)) + 0x20), *reinterpret_cast<void**>(static_cast<char*>(p0) + 0x10), *reinterpret_cast<uint8_t*>(static_cast<char*>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x18)) + 0x8));
}
}   // namespace f4m_141306940

// @f4 0x141306960
namespace f4m_141306960 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1412ef8b0(void*);

void FUN_141306960(Object* apArg1)
{
    FUN_1412ef8b0(&apArg1->m8);
}
}   // namespace f4m_141306960

// @f4 0x141306970
namespace f4m_141306970 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1412eed60(void*);

void FUN_141306970(Object* apArg1)
{
    FUN_1412eed60(&apArg1->m8);
}
}   // namespace f4m_141306970

// @f4 0x141306980
namespace f4m_141306980 {
// Returns the object it was given (src: reasoned name).
void* FUN_141306980(void* object)
{
    return object;
}
}   // namespace f4m_141306980

// @f4 0x141306990
namespace f4m_141306990 {
void* FUN_141306990(void* value)
{
    return value;
}
}   // namespace f4m_141306990

// @f4 0x1413069a0
namespace f4m_1413069a0 {
void* FUN_1413069a0(void* value)
{
    return value;
}
}   // namespace f4m_1413069a0

// @f4 0x1413069b0
namespace f4m_1413069b0 {
void* FUN_1413069b0(void* value)
{
    return value;
}
}   // namespace f4m_1413069b0

// @f4 0x1413069c0
namespace f4m_1413069c0 {
void* FUN_1413069c0(void* value)
{
    return value;
}
}   // namespace f4m_1413069c0

// @f4 0x1413069d0
namespace f4m_1413069d0 {
void* FUN_1413069d0(void* value)
{
    return value;
}
}   // namespace f4m_1413069d0

// @f4 0x1413069e0
namespace f4m_1413069e0 {
void* FUN_1413069e0(void* value)
{
    return value;
}
}   // namespace f4m_1413069e0

// @f4 0x1413069f0
namespace f4m_1413069f0 {
void* FUN_1413069f0(void* value)
{
    return value;
}
}   // namespace f4m_1413069f0

// @f4 0x141306a00
namespace f4m_141306a00 {
void* FUN_141306a00(void* value)
{
    return value;
}
}   // namespace f4m_141306a00

// @f4 0x141306a10
namespace f4m_141306a10 {
void* FUN_141306a10(void* value)
{
    return value;
}
}   // namespace f4m_141306a10

// @f4 0x141306a20
namespace f4m_141306a20 {
void* FUN_141306a20(void* value)
{
    return value;
}
}   // namespace f4m_141306a20

// @f4 0x141306a30
namespace f4m_141306a30 {
void* FUN_141306a30(void* value)
{
    return value;
}
}   // namespace f4m_141306a30

// @f4 0x141306a40
namespace f4m_141306a40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141306a40(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a40

// @f4 0x141306a50
namespace f4m_141306a50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141306a50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a50

// @f4 0x141306a60
namespace f4m_141306a60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141306a60(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a60

// @f4 0x141306a70
namespace f4m_141306a70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141306a70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a70

// @f4 0x141306a80
namespace f4m_141306a80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141306a80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a80

// @f4 0x141306a90
namespace f4m_141306a90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141306a90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141306a90

// @f4 0x141306aa0
namespace f4m_141306aa0 {
class NiPointer {
public:
    bool FUN_141306aa0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_141306aa0()
{
    return pointer == this;
}
}   // namespace f4m_141306aa0

// @f4 0x141306ab0
namespace f4m_141306ab0 {
class NiPointer {
public:
    bool FUN_141306ab0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_141306ab0()
{
    return pointer == this;
}
}   // namespace f4m_141306ab0

// @f4 0x141306ac0
namespace f4m_141306ac0 {
class NiPointer {
public:
    bool FUN_141306ac0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_141306ac0()
{
    return pointer == this;
}
}   // namespace f4m_141306ac0

// @f4 0x141306ad0
namespace f4m_141306ad0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ec78;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_39ffcfa6da85b565c1035d777af94bf4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_39ffcfa6_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ec78;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_141306ad0

// @f4 0x141306b60
namespace f4m_141306b60 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ecf8;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6ceeec5bb504410218d413efc75d68ec>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_6ceeec5b_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ecf8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_141306b60

// @f4 0x141306bf0
namespace f4m_141306bf0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d8ecb8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return FUN_141b13f70(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d8ecb8), kCallable(a) {}
};

void* FUN_141306bf0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_141306bf0

// @f4 0x141306cb0
namespace f4m_141306cb0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ed38;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_898abd29_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ed38;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_141306cb0

// @f4 0x141306d40
namespace f4m_141306d40 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8ec38;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b3fc61b57caa2aa63196986f3e8b20fc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b3fc61b5_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8ec38;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_141306d40

// @f4 0x141306dd0
namespace f4m_141306dd0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d8ebf8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return FUN_141b13f70(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
	void* f28;
	void* f30;
	void* f38;
	void* f40;
	void* f48;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d8ebf8), kCallable(a) {}
};

void* FUN_141306dd0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_141306dd0

// @f4 0x141306ec0
namespace f4m_141306ec0 {
// src: reasoned name

extern unsigned char DAT_14380b5b0[];

void* FUN_141306ec0()
{
    return DAT_14380b5b0;
}
}   // namespace f4m_141306ec0

// @f4 0x141306ed0
namespace f4m_141306ed0 {
// src: reasoned name

extern unsigned char DAT_14380b630[];

void* FUN_141306ed0()
{
    return DAT_14380b630;
}
}   // namespace f4m_141306ed0

// @f4 0x141306ee0
namespace f4m_141306ee0 {
// src: reasoned name

extern unsigned char DAT_14380b5f0[];

void* FUN_141306ee0()
{
    return DAT_14380b5f0;
}
}   // namespace f4m_141306ee0

// @f4 0x141306ef0
namespace f4m_141306ef0 {
// src: reasoned name

extern unsigned char DAT_14380b670[];

void* FUN_141306ef0()
{
    return DAT_14380b670;
}
}   // namespace f4m_141306ef0

// @f4 0x141306f00
namespace f4m_141306f00 {
// src: reasoned name

extern unsigned char DAT_14380b570[];

void* FUN_141306f00()
{
    return DAT_14380b570;
}
}   // namespace f4m_141306f00

// @f4 0x141306f10
namespace f4m_141306f10 {
// src: reasoned name

extern unsigned char DAT_14380b530[];

void* FUN_141306f10()
{
    return DAT_14380b530;
}
}   // namespace f4m_141306f10

// @f4 0x141306f20
namespace f4m_141306f20 {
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
void FUN_141306f20(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_141306f20

// @f4 0x141306f50
namespace f4m_141306f50 {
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
void FUN_141306f50(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_141306f50

// @f4 0x141306f80
namespace f4m_141306f80 {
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
void FUN_141306f80(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_141306f80

// @f4 0x141306fb0
namespace f4m_141306fb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141306fb0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141306fb0
