// src/f4staging/f4blk_1425d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <functional>
#include <new>

// @f4 0x1425d7060
namespace f4m_1425d7060 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048bf8;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425d7060(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d7060(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048bf8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d7060

// @f4 0x1425d70e0
namespace f4m_1425d70e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048df8;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425d70e0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d70e0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048df8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d70e0

// @f4 0x1425d7160
namespace f4m_1425d7160 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_1430489b8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

__int64 FUN_141b0efd0(__int64, int, int, int);  // MemoryManager::Allocate
void FUN_141b0f450(__int64, __int64);  // MemoryManager::UpdateInitState

// A bound functor holds its vftable followed by the captured call arguments.
struct BoundFunctor
{
    __int64 vftable;
    __int64 result;
    __int64 balance;
};

void* FUN_1425d7160(BoundFunctor* source, void* where)
{
    void* dest = where;
    if (!dest)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((__int64)(void*)DAT_1438cc980, (__int64)(void*)&DAT_1438cce00);
        dest = (void*)FUN_141b0efd0((__int64)(void*)DAT_1438cc980, 0x20, 0, 0);
        if (!dest)
            std::_Xbad_alloc();
    }
    // The vftable identifies this functor implementation.
    *(void**)dest = (void*)DAT_1430489b8;
    BoundFunctor* target = (BoundFunctor*)dest;
    target->result = source->result;
    target->balance = source->balance;
    return dest;
}
}   // namespace f4m_1425d7160

// @f4 0x1425d71e0
namespace f4m_1425d71e0 {
// src: RTTI
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
class BSCreationClubManager;
}

template <class T, class Allocator>
class BSTArray;

typedef BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> CreationList;
typedef std::function<void(BSPlatform::BNetResult, uint64_t, const CreationList&)> CreationListCallback;

// src: reasoned name, the type-erased callable and its captures.
struct CallbackImplBase {
    CallbackImplBase() {}
    virtual ~CallbackImplBase();
};

struct CreationClubCallbackImpl : CallbackImplBase {
    virtual ~CreationClubCallbackImpl();

    BSPlatform::BSCreationClubManager* receiver;
    CreationListCallback continuation;
    std::allocator<CreationClubCallbackImpl> allocator;

    inline CreationClubCallbackImpl(const CreationClubCallbackImpl& source,
        const std::allocator<CreationClubCallbackImpl>& allocator)
        : receiver(source.receiver), continuation(source.continuation),
          allocator(allocator)
    {
    }
};

// src: reasoned name, the engine allocation path used by the callback allocator.
inline void* AllocateCallback(size_t size)
{
    void* memory = MemoryManager::Instance().Allocate(size, 0, false);
    if (!memory)
        std::_Xbad_alloc();
    return memory;
}

// src: PC_PDB_2019 0x1425d71e0
CreationClubCallbackImpl* FUN_1425d71e0(const CreationClubCallbackImpl* source, void* where)
{
    std::allocator<CreationClubCallbackImpl> allocator(source->allocator);
    if (!where)
        where = AllocateCallback(sizeof(CreationClubCallbackImpl));

    allocator.construct(static_cast<CreationClubCallbackImpl*>(where), *source, allocator);
    return static_cast<CreationClubCallbackImpl*>(where);
}
}   // namespace f4m_1425d71e0

// @f4 0x1425d72b0
namespace f4m_1425d72b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048c78;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425d72b0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d72b0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048c78;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d72b0

// @f4 0x1425d7330
namespace f4m_1425d7330 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0334f482...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda0334f482FuncImpl
{
    virtual Lambda0334f482FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0334f482FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0334f482FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0334f482FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7330

// @f4 0x1425d7390
namespace f4m_1425d7390 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_07bd1a2a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda07bd1a2aFuncImpl
{
    virtual Lambda07bd1a2aFuncImpl* _Copy(void* where) = 0;
    virtual Lambda07bd1a2aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda07bd1a2aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda07bd1a2aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7390

// @f4 0x1425d73f0
namespace f4m_1425d73f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0bac696f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda0bac696fFuncImpl
{
    virtual Lambda0bac696fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0bac696fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0bac696fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0bac696fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d73f0

// @f4 0x1425d7450
namespace f4m_1425d7450 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0fb5607c...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda0fb5607cFuncImpl
{
    virtual Lambda0fb5607cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0fb5607cFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0fb5607cFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0fb5607cFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7450

// @f4 0x1425d74b0
namespace f4m_1425d74b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_19d063ef...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda19d063efFuncImpl
{
    virtual Lambda19d063efFuncImpl* _Copy(void* where) = 0;
    virtual Lambda19d063efFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda19d063efFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda19d063efFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d74b0

// @f4 0x1425d7510
namespace f4m_1425d7510 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4af6dde3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda4af6dde3FuncImpl
{
    virtual Lambda4af6dde3FuncImpl* _Copy(void* where) = 0;
    virtual Lambda4af6dde3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4af6dde3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda4af6dde3FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7510

// @f4 0x1425d7570
namespace f4m_1425d7570 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5168267b...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda5168267bFuncImpl
{
    virtual Lambda5168267bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda5168267bFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5168267bFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda5168267bFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7570

// @f4 0x1425d75d0
namespace f4m_1425d75d0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5e1d7808...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda5e1d7808FuncImpl
{
    virtual Lambda5e1d7808FuncImpl* _Copy(void* where) = 0;
    virtual Lambda5e1d7808FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5e1d7808FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda5e1d7808FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d75d0

// @f4 0x1425d7630
namespace f4m_1425d7630 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_686312c7...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda686312c7FuncImpl
{
    virtual Lambda686312c7FuncImpl* _Copy(void* where) = 0;
    virtual Lambda686312c7FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda686312c7FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda686312c7FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7630

// @f4 0x1425d7690
namespace f4m_1425d7690 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_72b2a867...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda72b2a867FuncImpl
{
    virtual Lambda72b2a867FuncImpl* _Copy(void* where) = 0;
    virtual Lambda72b2a867FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda72b2a867FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda72b2a867FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7690

// @f4 0x1425d76f0
namespace f4m_1425d76f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_7f629fda...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda7f629fdaFuncImpl
{
    virtual Lambda7f629fdaFuncImpl* _Copy(void* where) = 0;
    virtual Lambda7f629fdaFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda7f629fdaFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda7f629fdaFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d76f0

// @f4 0x1425d7750
namespace f4m_1425d7750 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_95f5adb3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda95f5adb3FuncImpl
{
    virtual Lambda95f5adb3FuncImpl* _Copy(void* where) = 0;
    virtual Lambda95f5adb3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda95f5adb3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda95f5adb3FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7750

// @f4 0x1425d77b0
namespace f4m_1425d77b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a48f425a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdaa48f425aFuncImpl
{
    virtual Lambdaa48f425aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa48f425aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa48f425aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa48f425aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d77b0

// @f4 0x1425d7810
namespace f4m_1425d7810 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a4dff8ae...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdaa4dff8aeFuncImpl
{
    virtual Lambdaa4dff8aeFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa4dff8aeFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa4dff8aeFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa4dff8aeFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7810

// @f4 0x1425d7870
namespace f4m_1425d7870 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a9ebd384...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdaa9ebd384FuncImpl
{
    virtual Lambdaa9ebd384FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa9ebd384FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa9ebd384FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa9ebd384FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7870

// @f4 0x1425d78d0
namespace f4m_1425d78d0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ac270bf7...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdaac270bf7FuncImpl
{
    virtual Lambdaac270bf7FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaac270bf7FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaac270bf7FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaac270bf7FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d78d0

// @f4 0x1425d7930
namespace f4m_1425d7930 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d0a2a575...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdad0a2a575FuncImpl
{
    virtual Lambdad0a2a575FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad0a2a575FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad0a2a575FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdad0a2a575FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7930

// @f4 0x1425d7990
namespace f4m_1425d7990 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_e3889e3f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdae3889e3fFuncImpl
{
    virtual Lambdae3889e3fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdae3889e3fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdae3889e3fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdae3889e3fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7990

// @f4 0x1425d79f0
namespace f4m_1425d79f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f0b55f18...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdaf0b55f18FuncImpl
{
    virtual Lambdaf0b55f18FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf0b55f18FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf0b55f18FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaf0b55f18FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d79f0

// @f4 0x1425d7a50
namespace f4m_1425d7a50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fe01bf3e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdafe01bf3eFuncImpl
{
    virtual Lambdafe01bf3eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafe01bf3eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafe01bf3eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdafe01bf3eFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425d7a50

// @f4 0x1425d7ab0
namespace f4m_1425d7ab0 {
struct Captures_1425d7ab0 {
    void* vtable;
    int* result;
    void* target;
};

void FUN_14256f4a0(void* target, void* value);

// Stores the result code; on success (0) also hands the value to the captured target (FUN_14256f4a0).
void FUN_1425d7ab0(Captures_1425d7ab0* captures, const int* code, void* unused, void* value)
{
    int result = *code;
    *captures->result = result;
    if (result == 0) {
        FUN_14256f4a0(captures->target, value);
    }
}
}   // namespace f4m_1425d7ab0

// @f4 0x1425d7ad0
namespace f4m_1425d7ad0 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* unknown008;
};

void FUN_1425d7ad0(Object* object, const uint32_t& value)
{
    *object->unknown008 = value;
}
}   // namespace f4m_1425d7ad0

// @f4 0x1425d7ae0
namespace f4m_1425d7ae0 {
struct Object_1425d7ae0
{
    void FUN_1425d7ae0(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7ae0::FUN_1425d7ae0(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7ae0

// @f4 0x1425d7af0
namespace f4m_1425d7af0 {
void FUN_1425ca490(void* self, int value, void* ptr);

void FUN_1425d7af0(void* self, int* arg1, void** arg2)
{
    FUN_1425ca490((char*)self + 8, *arg1, *arg2);
}
}   // namespace f4m_1425d7af0

// @f4 0x1425d7b00
namespace f4m_1425d7b00 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void FUN_140b581b0(void* context, void* data);

void FUN_1425d7b00(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        FUN_140b581b0(context, object->unknown010);
}
}   // namespace f4m_1425d7b00

// @f4 0x1425d7b20
namespace f4m_1425d7b20 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void FUN_140b581b0(void* context, void* data);

void FUN_1425d7b20(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        FUN_140b581b0(context, object->unknown010);
}
}   // namespace f4m_1425d7b20

// @f4 0x1425d7b40
namespace f4m_1425d7b40 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void FUN_140b581b0(void* context, void* data);

void FUN_1425d7b40(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        FUN_140b581b0(context, object->unknown010);
}
}   // namespace f4m_1425d7b40

// @f4 0x1425d7b60
namespace f4m_1425d7b60 {
struct FUN_1425d7b60_Target;
void FUN_140044040(FUN_1425d7b60_Target* target, void* value, void* extra);

// Reasoned: stores the result code; on success (0) forwards the value to the target (0x10).
struct FUN_1425d7b60_Object
{
    void FUN_1425d7b60(const int32_t* result, void* unused, void* const* value);

    uint64_t              unk00;
    int32_t*              out;    // 0x08
    FUN_1425d7b60_Target* target; // 0x10
};

void FUN_1425d7b60_Object::FUN_1425d7b60(const int32_t* result, void* unused, void* const* value)
{
    void* v = *value;
    int32_t r = *result;
    *out = r;
    if (r == 0)
        FUN_140044040(target, v, NULL);
}
}   // namespace f4m_1425d7b60

// @f4 0x1425d7b90
namespace f4m_1425d7b90 {
struct Object_1425d7b90
{
    void FUN_1425d7b90(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7b90::FUN_1425d7b90(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7b90

// @f4 0x1425d7ba0
namespace f4m_1425d7ba0 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void FUN_140b581b0(void* context, void* data);

void FUN_1425d7ba0(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        FUN_140b581b0(context, object->unknown010);
}
}   // namespace f4m_1425d7ba0

// @f4 0x1425d7bc0
namespace f4m_1425d7bc0 {
struct Object_1425d7bc0
{
    void FUN_1425d7bc0(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7bc0::FUN_1425d7bc0(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7bc0

// @f4 0x1425d7bd0
namespace f4m_1425d7bd0 {
void FUN_1425d7bd0(void *object, const uint32_t *source) {
  char *bytes = static_cast<char *>(object);
  uint32_t *destination = *reinterpret_cast<uint32_t **>(bytes + 8);
  *destination = *source;
}
}   // namespace f4m_1425d7bd0

// @f4 0x1425d7be0
namespace f4m_1425d7be0 {
struct Object_1425d7be0
{
    void FUN_1425d7be0(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7be0::FUN_1425d7be0(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7be0

// @f4 0x1425d7bf0
namespace f4m_1425d7bf0 {
struct Object_1425d7bf0
{
    void FUN_1425d7bf0(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7bf0::FUN_1425d7bf0(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7bf0

// @f4 0x1425d7c00
namespace f4m_1425d7c00 {
struct Object_1425d7c00
{
    void FUN_1425d7c00(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object_1425d7c00::FUN_1425d7c00(const uint32_t& value) const
{
    *target = value;
}
}   // namespace f4m_1425d7c00

// @f4 0x1425d7c10
namespace f4m_1425d7c10 {
struct Context1425d7c10 {
    void* unk00;
    int32_t* result;
    void* target;
};

void FUN_14256f970(void* owner, void* target);

// Stores the result and, when it is zero, hands the target on to the owner.
void FUN_1425d7c10(Context1425d7c10* context, const int32_t* result, void* unused, void* owner)
{
    int32_t value = *result;
    *context->result = value;
    if (value == 0)
        FUN_14256f970(owner, context->target);
}
}   // namespace f4m_1425d7c10

// @f4 0x1425d7c30
namespace f4m_1425d7c30 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void FUN_140b581b0(void* context, void* data);

void FUN_1425d7c30(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        FUN_140b581b0(context, object->unknown010);
}
}   // namespace f4m_1425d7c30

// @f4 0x1425d7c50
namespace f4m_1425d7c50 {
// Virtual slot 2 (call) of a std::function holding a lambda that records a BNet result through its first capture
// and, on success, the reported value through its second.

struct ResultLambda
{
	void operator()(int32_t a_result, uint64_t, int32_t a_value) const
	{
		*resultOut = a_result;
		if (a_result == 0)
			*valueOut = a_value;
	}

	int32_t* resultOut;  // 00
	int32_t* valueOut;   // 08
};

struct ResultCallback
{
	virtual void Unk00();

	void FUN_1425d7c50(const int32_t& a_result, const uint64_t& a_unused, const int32_t& a_value);

	ResultLambda callable;  // 08
};

void ResultCallback::FUN_1425d7c50(const int32_t& a_result, const uint64_t& a_unused, const int32_t& a_value)
{
	callable(a_result, a_unused, a_value);
}
}   // namespace f4m_1425d7c50

// @f4 0x1425d7c70
namespace f4m_1425d7c70 {
void FUN_1425ca2b0(void* self, int value, void* ptr);

void FUN_1425d7c70(void* self, int* arg1, void** arg2)
{
    FUN_1425ca2b0((char*)self + 8, *arg1, *arg2);
}
}   // namespace f4m_1425d7c70

// @f4 0x1425d7c80
namespace f4m_1425d7c80 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void FUN_1425cc170(void* context, void* data);

void FUN_1425d7c80(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        FUN_1425cc170(context, object->unknown010);
}
}   // namespace f4m_1425d7c80

// @f4 0x1425d7ca0
namespace f4m_1425d7ca0 {
class NiRefObject {
public:
    bool FUN_1425d7ca0();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_1425d7ca0()
{
    return reference == 0;
}
}   // namespace f4m_1425d7ca0

// @f4 0x1425d7cb0
namespace f4m_1425d7cb0 {
class NiRefObject {
public:
    bool FUN_1425d7cb0();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_1425d7cb0()
{
    return reference == 0;
}
}   // namespace f4m_1425d7cb0

// @f4 0x1425d7cc0
namespace f4m_1425d7cc0 {
class NiRefObject {
public:
    bool FUN_1425d7cc0();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_1425d7cc0()
{
    return reference == 0;
}
}   // namespace f4m_1425d7cc0

// @f4 0x1425d7cd0
namespace f4m_1425d7cd0 {
class NiRefObject {
public:
    bool FUN_1425d7cd0();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_1425d7cd0()
{
    return reference == 0;
}
}   // namespace f4m_1425d7cd0

// @f4 0x1425d7ce0
namespace f4m_1425d7ce0 {
struct Holder;

Holder *FUN_1425d7ce0(Holder *self)
{
    return self;
}
}   // namespace f4m_1425d7ce0

// @f4 0x1425d7cf0
namespace f4m_1425d7cf0 {
struct Holder;

Holder *FUN_1425d7cf0(Holder *self)
{
    return self;
}
}   // namespace f4m_1425d7cf0

// @f4 0x1425d7d00
namespace f4m_1425d7d00 {
void* FUN_1425d7d00(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d00

// @f4 0x1425d7d10
namespace f4m_1425d7d10 {
void* FUN_1425d7d10(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d10

// @f4 0x1425d7d20
namespace f4m_1425d7d20 {
void* FUN_1425d7d20(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d20

// @f4 0x1425d7d30
namespace f4m_1425d7d30 {
// Returns its argument unchanged.
void* FUN_1425d7d30(void* object)
{
    return object;
}
}   // namespace f4m_1425d7d30

// @f4 0x1425d7d40
namespace f4m_1425d7d40 {
void* FUN_1425d7d40(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d40

// @f4 0x1425d7d50
namespace f4m_1425d7d50 {
void* FUN_1425d7d50(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d50

// @f4 0x1425d7d60
namespace f4m_1425d7d60 {
// Returns its argument unchanged.
void* FUN_1425d7d60(void* object)
{
    return object;
}
}   // namespace f4m_1425d7d60

// @f4 0x1425d7d70
namespace f4m_1425d7d70 {
void* FUN_1425d7d70(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d70

// @f4 0x1425d7d80
namespace f4m_1425d7d80 {
void* FUN_1425d7d80(void* value)
{
    return value;
}
}   // namespace f4m_1425d7d80

// @f4 0x1425d7d90
namespace f4m_1425d7d90 {
// Returns the pointer it is given (an identity accessor).
void* FUN_1425d7d90(void* object)
{
    return object;
}
}   // namespace f4m_1425d7d90

// @f4 0x1425d7da0
namespace f4m_1425d7da0 {
void* FUN_1425d7da0(void* value)
{
    return value;
}
}   // namespace f4m_1425d7da0

// @f4 0x1425d7db0
namespace f4m_1425d7db0 {
// Returns its argument unchanged.
void* FUN_1425d7db0(void* object)
{
    return object;
}
}   // namespace f4m_1425d7db0

// @f4 0x1425d7dc0
namespace f4m_1425d7dc0 {
struct Holder;

// Returns the object pointer unchanged.
Holder* FUN_1425d7dc0(Holder* self)
{
    return self;
}
}   // namespace f4m_1425d7dc0

// @f4 0x1425d7dd0
namespace f4m_1425d7dd0 {
void* FUN_1425d7dd0(void* value)
{
    return value;
}
}   // namespace f4m_1425d7dd0

// @f4 0x1425d7de0
namespace f4m_1425d7de0 {
void* FUN_1425d7de0(void* value)
{
    return value;
}
}   // namespace f4m_1425d7de0

// @f4 0x1425d7df0
namespace f4m_1425d7df0 {
void* FUN_1425d7df0(void* value)
{
    return value;
}
}   // namespace f4m_1425d7df0

// @f4 0x1425d7e00
namespace f4m_1425d7e00 {
// Returns its argument unchanged.
void* FUN_1425d7e00(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e00

// @f4 0x1425d7e10
namespace f4m_1425d7e10 {
void* FUN_1425d7e10(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e10

// @f4 0x1425d7e20
namespace f4m_1425d7e20 {
// src: reasoned name unavailable; returns its argument unchanged
void* FUN_1425d7e20(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e20

// @f4 0x1425d7e30
namespace f4m_1425d7e30 {
void* FUN_1425d7e30(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e30

// @f4 0x1425d7e40
namespace f4m_1425d7e40 {
// Returns its argument unchanged.
void* FUN_1425d7e40(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e40

// @f4 0x1425d7e50
namespace f4m_1425d7e50 {
void* FUN_1425d7e50(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e50

// @f4 0x1425d7e60
namespace f4m_1425d7e60 {
// Returns the pointer it is handed, unchanged: an identity accessor.  src: reasoned name
void* IdentityPointer(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e60

// @f4 0x1425d7e70
namespace f4m_1425d7e70 {
void* FUN_1425d7e70(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e70

// @f4 0x1425d7e80
namespace f4m_1425d7e80 {
void* FUN_1425d7e80(void* value)
{
    return value;
}
}   // namespace f4m_1425d7e80

// @f4 0x1425d7e90
namespace f4m_1425d7e90 {
// Returns its argument unchanged.
void* FUN_1425d7e90(void* object)
{
    return object;
}
}   // namespace f4m_1425d7e90

// @f4 0x1425d7ea0
namespace f4m_1425d7ea0 {
void* FUN_1425d7ea0(void* value)
{
    return value;
}
}   // namespace f4m_1425d7ea0

// @f4 0x1425d7eb0
namespace f4m_1425d7eb0 {
void* FUN_1425d7eb0(void* value)
{
    return value;
}
}   // namespace f4m_1425d7eb0

// @f4 0x1425d7ec0
namespace f4m_1425d7ec0 {
void* FUN_1425d7ec0(void* value)
{
    return value;
}
}   // namespace f4m_1425d7ec0

// @f4 0x1425d7ed0
namespace f4m_1425d7ed0 {
// Returns its argument unchanged.
void* FUN_1425d7ed0(void* object)
{
    return object;
}
}   // namespace f4m_1425d7ed0

// @f4 0x1425d7ee0
namespace f4m_1425d7ee0 {
void* FUN_1425d7ee0(void* value)
{
    return value;
}
}   // namespace f4m_1425d7ee0

// @f4 0x1425d7ef0
namespace f4m_1425d7ef0 {
void* FUN_1425d7ef0(void* value)
{
    return value;
}
}   // namespace f4m_1425d7ef0

// @f4 0x1425d7f00
namespace f4m_1425d7f00 {
// Returns its argument unchanged.
void* FUN_1425d7f00(void* object)
{
    return object;
}
}   // namespace f4m_1425d7f00

// @f4 0x1425d7f10
namespace f4m_1425d7f10 {
void* FUN_1425d7f10(void* value)
{
    return value;
}
}   // namespace f4m_1425d7f10

// @f4 0x1425d7f20
namespace f4m_1425d7f20 {
void* FUN_1425d7f20(void* value)
{
    return value;
}
}   // namespace f4m_1425d7f20

// @f4 0x1425d7f30
namespace f4m_1425d7f30 {
void* FUN_1425d7f30(void* value)
{
    return value;
}
}   // namespace f4m_1425d7f30

// @f4 0x1425d7f40
namespace f4m_1425d7f40 {
// Returns its argument unchanged.
void* FUN_1425d7f40(void* object)
{
    return object;
}
}   // namespace f4m_1425d7f40

// @f4 0x1425d7f50
namespace f4m_1425d7f50 {
void* FUN_1425d7f50(void* value)
{
    return value;
}
}   // namespace f4m_1425d7f50

// @f4 0x1425d7f60
namespace f4m_1425d7f60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7f60(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7f60

// @f4 0x1425d7f70
namespace f4m_1425d7f70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7f70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7f70

// @f4 0x1425d7f80
namespace f4m_1425d7f80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7f80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7f80

// @f4 0x1425d7f90
namespace f4m_1425d7f90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7f90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7f90

// @f4 0x1425d7fa0
namespace f4m_1425d7fa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7fa0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fa0

// @f4 0x1425d7fb0
namespace f4m_1425d7fb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7fb0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fb0

// @f4 0x1425d7fc0
namespace f4m_1425d7fc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7fc0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fc0

// @f4 0x1425d7fd0
namespace f4m_1425d7fd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7fd0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fd0

// @f4 0x1425d7fe0
namespace f4m_1425d7fe0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7fe0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7fe0

// @f4 0x1425d7ff0
namespace f4m_1425d7ff0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d7ff0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d7ff0
