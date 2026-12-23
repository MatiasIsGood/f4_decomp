// src/f4staging/f4blk_140b50000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140b5e000
namespace f4m_140b5e000 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20118;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e000(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20118;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e000

// @f4 0x140b5e070
namespace f4m_140b5e070 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20198;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e070(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20198;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e070

// @f4 0x140b5e0e0
namespace f4m_140b5e0e0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20158;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e0e0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20158;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e0e0

// @f4 0x140b5e150
namespace f4m_140b5e150 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20098;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e150(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20098;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e150

// @f4 0x140b5e1c0
namespace f4m_140b5e1c0 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct FUN_140b5e1c0_Callable {
    void** vtable;
    void* function;
};

void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);

extern void* DAT_142d201d8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Clones the callable into the given storage (allocating it when none is supplied) and returns the copy.
FUN_140b5e1c0_Callable* FUN_140b5e1c0(FUN_140b5e1c0_Callable* source, FUN_140b5e1c0_Callable* destination)
{
    if (!destination) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        destination = (FUN_140b5e1c0_Callable*)FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
        if (!destination) {
            std::_Xbad_alloc();
        }
    }
    destination->vtable = DAT_142d201d8;
    destination->function = source->function;
    return destination;
}
}   // namespace f4m_140b5e1c0

// @f4 0x140b5e230
namespace f4m_140b5e230 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5e230(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5e230

// @f4 0x140b5e270
namespace f4m_140b5e270 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct BNetResultCallbackFuncImpl
{
    virtual BNetResultCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetResultCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetResultCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetResultCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e270

// @f4 0x140b5e2d0
namespace f4m_140b5e2d0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct BNetStringArrayCallbackFuncImpl
{
    virtual BNetStringArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetStringArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* strings) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetStringArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetStringArrayCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e2d0

// @f4 0x140b5e330
namespace f4m_140b5e330 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct BNetCreationArrayCallbackFuncImpl
{
    virtual BNetCreationArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetCreationArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* creations) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetCreationArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetCreationArrayCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e330

// @f4 0x140b5e390
namespace f4m_140b5e390 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct BNetLegalDocumentArrayCallbackFuncImpl
{
    virtual BNetLegalDocumentArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetLegalDocumentArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* documents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetLegalDocumentArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetLegalDocumentArrayCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e390

// @f4 0x140b5e3f0
namespace f4m_140b5e3f0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct BNetCreationCallbackFuncImpl
{
    virtual BNetCreationCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetCreationCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* creation) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetCreationCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetCreationCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e3f0

// @f4 0x140b5e450
namespace f4m_140b5e450 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, int)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, int)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct BNetIntCallbackFuncImpl
{
    virtual BNetIntCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetIntCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, int value) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetIntCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetIntCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e450

// @f4 0x140b5e4b0
namespace f4m_140b5e4b0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const char*)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct BNetStringCallbackFuncImpl
{
    virtual BNetStringCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetStringCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetStringCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetStringCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b5e4b0

// @f4 0x140b5e510
namespace f4m_140b5e510 {
// Reasoned: a stored callback (function pointer at 0x08); calls it with the dereferenced arguments.
struct FUN_140b5e510_Callback
{
    void* unk00;
    void* (*function)(uint32_t id, void* object); // 0x08

    void* FUN_140b5e510(const uint32_t* id, void* const* object) const;
};

void* FUN_140b5e510_Callback::FUN_140b5e510(const uint32_t* id, void* const* object) const
{
    return function(*id, *object);
}
}   // namespace f4m_140b5e510

// @f4 0x140b5e520
namespace f4m_140b5e520 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void FUN_140b5e520(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b5e520

// @f4 0x140b5e540
namespace f4m_140b5e540 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void FUN_140b5e540(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b5e540

// @f4 0x140b5e560
namespace f4m_140b5e560 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void FUN_140b5e560(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b5e560

// @f4 0x140b5e580
namespace f4m_140b5e580 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void FUN_140b5e580(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b5e580

// @f4 0x140b5e5a0
namespace f4m_140b5e5a0 {
// Reasoned: a stored callback (function pointer at 0x08); calls it with the dereferenced arguments.
struct FUN_140b5e5a0_Callback
{
    void* unk00;
    void* (*function)(uint32_t id, void* object, uint32_t value); // 0x08

    void* FUN_140b5e5a0(const uint32_t* id, void* const* object, const uint32_t* value) const;
};

void* FUN_140b5e5a0_Callback::FUN_140b5e5a0(const uint32_t* id, void* const* object, const uint32_t* value) const
{
    return function(*id, *object, *value);
}
}   // namespace f4m_140b5e5a0

// @f4 0x140b5e5c0
namespace f4m_140b5e5c0 {
// Reasoned: a stored callback (function pointer at 0x08); calls it with the dereferenced arguments.
struct FUN_140b5e5c0_Callback
{
    void* unk00;
    void* (*function)(uint32_t id, void* object, void* value); // 0x08

    void* FUN_140b5e5c0(const uint32_t* id, void* const* object, void* const* value) const;
};

void* FUN_140b5e5c0_Callback::FUN_140b5e5c0(const uint32_t* id, void* const* object, void* const* value) const
{
    return function(*id, *object, *value);
}
}   // namespace f4m_140b5e5c0

// @f4 0x140b5e5e0
namespace f4m_140b5e5e0 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* FUN_140b5e5e0(void* object)
{
    return object;
}
}   // namespace f4m_140b5e5e0

// @f4 0x140b5e5f0
namespace f4m_140b5e5f0 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* FUN_140b5e5f0(void* object)
{
    return object;
}
}   // namespace f4m_140b5e5f0

// @f4 0x140b5e600
namespace f4m_140b5e600 {
// Returns the object pointer it is given.
void* FUN_140b5e600(void* object)
{
    return object;
}
}   // namespace f4m_140b5e600

// @f4 0x140b5e610
namespace f4m_140b5e610 {
// Returns the object it was handed unchanged.
void* FUN_140b5e610(void* object)
{
    return object;
}
}   // namespace f4m_140b5e610

// @f4 0x140b5e620
namespace f4m_140b5e620 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140b5e620;

UnkObject_140b5e620* FUN_140b5e620(UnkObject_140b5e620* self)
{
    return self;
}
}   // namespace f4m_140b5e620

// @f4 0x140b5e630
namespace f4m_140b5e630 {
struct UnkObject_140b5e620;

// Returns the object it was called on.
UnkObject_140b5e620* FUN_140b5e630(UnkObject_140b5e620* self)
{
    return self;
}
}   // namespace f4m_140b5e630

// @f4 0x140b5e640
namespace f4m_140b5e640 {
struct UnkObject_140b5e620;

// Returns the object it was called on.
UnkObject_140b5e620* FUN_140b5e640(UnkObject_140b5e620* self)
{
    return self;
}
}   // namespace f4m_140b5e640

// @f4 0x140b5e650
namespace f4m_140b5e650 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140b5e650(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e650

// @f4 0x140b5e660
namespace f4m_140b5e660 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140b5e660(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e660

// @f4 0x140b5e670
namespace f4m_140b5e670 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140b5e670(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e670

// @f4 0x140b5e680
namespace f4m_140b5e680 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140b5e680(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e680

// @f4 0x140b5e690
namespace f4m_140b5e690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140b5e690(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e690

// @f4 0x140b5e6a0
namespace f4m_140b5e6a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140b5e6a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e6a0

// @f4 0x140b5e6b0
namespace f4m_140b5e6b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140b5e6b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b5e6b0

// @f4 0x140b5e6c0
namespace f4m_140b5e6c0 {
class NiPointer {
public:
    bool FUN_140b5e6c0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_140b5e6c0()
{
    return pointer == this;
}
}   // namespace f4m_140b5e6c0

// @f4 0x140b5e6d0
namespace f4m_140b5e6d0 {
class NiPointer {
public:
    bool FUN_140b5e6d0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_140b5e6d0()
{
    return pointer == this;
}
}   // namespace f4m_140b5e6d0

// @f4 0x140b5e6e0
namespace f4m_140b5e6e0 {
class NiPointer {
public:
    bool FUN_140b5e6e0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_140b5e6e0()
{
    return pointer == this;
}
}   // namespace f4m_140b5e6e0

// @f4 0x140b5e6f0
namespace f4m_140b5e6f0 {
class NiPointer {
public:
    bool FUN_140b5e6f0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_140b5e6f0()
{
    return pointer == this;
}
}   // namespace f4m_140b5e6f0

// @f4 0x140b5e700
namespace f4m_140b5e700 {
class NiPointer {
public:
    bool FUN_140b5e700();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_140b5e700()
{
    return pointer == this;
}
}   // namespace f4m_140b5e700

// @f4 0x140b5e710
namespace f4m_140b5e710 {
class NiPointer {
public:
    bool FUN_140b5e710();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_140b5e710()
{
    return pointer == this;
}
}   // namespace f4m_140b5e710

// @f4 0x140b5e720
namespace f4m_140b5e720 {
class NiPointer {
public:
    bool FUN_140b5e720();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_140b5e720()
{
    return pointer == this;
}
}   // namespace f4m_140b5e720

// @f4 0x140b5e730
namespace f4m_140b5e730 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d200d8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e730(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d200d8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e730

// @f4 0x140b5e7a0
namespace f4m_140b5e7a0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20058;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e7a0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20058;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e7a0

// @f4 0x140b5e810
namespace f4m_140b5e810 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20118;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e810(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20118;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e810

// @f4 0x140b5e880
namespace f4m_140b5e880 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20198;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e880(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20198;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e880

// @f4 0x140b5e8f0
namespace f4m_140b5e8f0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20158;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e8f0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20158;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e8f0

// @f4 0x140b5e960
namespace f4m_140b5e960 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_142d20098[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* cbuffer, unsigned* initFence);                          // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int align, bool zeroed); // src: PDB 1.10.155

// Callable stored by the std::function wrapper: vftable pointer, then the wrapped
// function pointer at offset eight.  // src: PDB 1.10.155
struct FuncImpl
{
    const void* vftable;        // 0x00
    const void* callableObject; // 0x08
};

// std::_Func_impl<...>::_Move  // src: PDB 1.10.155
// Moves the wrapped callable into a heap storage block, allocating one when needed.
void* FUN_140b5e960(FuncImpl* self, FuncImpl* where)
{
    if (where == nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        where = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
        if (where == nullptr)
        {
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    where->vftable = DAT_142d20098;
    where->callableObject = self->callableObject;
    return where;
}
}   // namespace f4m_140b5e960

// @f4 0x140b5e9d0
namespace f4m_140b5e9d0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d201d8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b5e9d0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d201d8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b5e9d0

// @f4 0x140b5eab0
namespace f4m_140b5eab0 {
extern char DAT_14377ea18;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b5eab0() const;
};

const void* BGSProcedureRangeExecState::FUN_140b5eab0() const
{
    return &DAT_14377ea18;
}
}   // namespace f4m_140b5eab0

// @f4 0x140b5eac0
namespace f4m_140b5eac0 {
extern char DAT_14377e950;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b5eac0() const;
};

const void* BGSProcedureRangeExecState::FUN_140b5eac0() const
{
    return &DAT_14377e950;
}
}   // namespace f4m_140b5eac0

// @f4 0x140b5ead0
namespace f4m_140b5ead0 {
extern char DAT_14377ea50;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b5ead0() const;
};

const void* BGSProcedureRangeExecState::FUN_140b5ead0() const
{
    return &DAT_14377ea50;
}
}   // namespace f4m_140b5ead0

// @f4 0x140b5eae0
namespace f4m_140b5eae0 {
extern char DAT_14377eb20;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b5eae0() const;
};

const void* BGSProcedureRangeExecState::FUN_140b5eae0() const
{
    return &DAT_14377eb20;
}
}   // namespace f4m_140b5eae0

// @f4 0x140b5eaf0
namespace f4m_140b5eaf0 {
extern char DAT_14377ead0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b5eaf0() const;
};

const void* BGSProcedureRangeExecState::FUN_140b5eaf0() const
{
    return &DAT_14377ead0;
}
}   // namespace f4m_140b5eaf0

// @f4 0x140b5eb00
namespace f4m_140b5eb00 {
extern char DAT_14377e9e0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b5eb00() const;
};

const void* BGSProcedureRangeExecState::FUN_140b5eb00() const
{
    return &DAT_14377e9e0;
}
}   // namespace f4m_140b5eb00

// @f4 0x140b5eb10
namespace f4m_140b5eb10 {
extern char DAT_14377eba0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b5eb10() const;
};

const void* BGSProcedureRangeExecState::FUN_140b5eb10() const
{
    return &DAT_14377eba0;
}
}   // namespace f4m_140b5eb10

// @f4 0x140b5eb20
namespace f4m_140b5eb20 {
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
void FUN_140b5eb20(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5eb20

// @f4 0x140b5eb50
namespace f4m_140b5eb50 {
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
void FUN_140b5eb50(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5eb50

// @f4 0x140b5eb80
namespace f4m_140b5eb80 {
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
void FUN_140b5eb80(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5eb80

// @f4 0x140b5ebb0
namespace f4m_140b5ebb0 {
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
void FUN_140b5ebb0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ebb0

// @f4 0x140b5ebe0
namespace f4m_140b5ebe0 {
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
void FUN_140b5ebe0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ebe0

// @f4 0x140b5ec10
namespace f4m_140b5ec10 {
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
void FUN_140b5ec10(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ec10

// @f4 0x140b5ec40
namespace f4m_140b5ec40 {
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
void FUN_140b5ec40(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ec40

// @f4 0x140b5ec70
namespace f4m_140b5ec70 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5ec70(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ec70

// @f4 0x140b5ece0
namespace f4m_140b5ece0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5ece0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ece0

// @f4 0x140b5ed50
namespace f4m_140b5ed50 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5ed50(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ed50

// @f4 0x140b5edc0
namespace f4m_140b5edc0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5edc0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5edc0

// @f4 0x140b5ee30
namespace f4m_140b5ee30 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5ee30(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ee30

// @f4 0x140b5eea0
namespace f4m_140b5eea0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b5eea0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5eea0

// @f4 0x140b5ef10
namespace f4m_140b5ef10 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_140b5ef10

// @f4 0x140b5efe0
namespace f4m_140b5efe0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5efe0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b5efe0(Owner_140b5efe0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5efe0
