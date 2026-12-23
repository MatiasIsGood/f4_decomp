// src/f4staging/f4blk_140240000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xutility>
#include "MemoryManager.h"
#include <functional>

// @f4 0x14024f000
namespace f4m_14024f000 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c669c8;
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

	FuncImpl* FUN_14024f000(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_14024f000(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_142c669c8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_14024f000

// @f4 0x14024f080
namespace f4m_14024f080 {
struct MemoryManager;
struct GridVisitorOperations;

struct GridVisitor
{
    const GridVisitorOperations* operations;
    uint8_t callable;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const GridVisitorOperations DAT_142c66848;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateVisitor(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

GridVisitor* FUN_14024f080(const GridVisitor* source, GridVisitor* destination)
{
    if (!destination)
    {
        destination = static_cast<GridVisitor*>(AllocateVisitor(sizeof(GridVisitor)));
        if (!destination)
            std::_Xbad_alloc();
    }

    destination->operations = &DAT_142c66848;
    return destination;
}
}   // namespace f4m_14024f080

// @f4 0x14024f0e0
namespace f4m_14024f0e0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142c66748;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_14024f0e0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142c66748;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_14024f0e0

// @f4 0x14024f150
namespace f4m_14024f150 {
struct MemoryManager;
struct GridVisitor;

struct GridVisitorOperations
{
    void (*copy)(GridVisitor*);
    void (*move)(GridVisitor*);
    void (*invoke)(GridVisitor*);
    void (*type)(GridVisitor*);
    void (*release)(GridVisitor*, bool);
    void (*destroy)(GridVisitor*, bool);
};

struct GridVisitor
{
    const GridVisitorOperations* operations;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_14024f150(GridVisitor* visitor, bool deallocate)
{
    visitor->operations->destroy(visitor, false);
    if (deallocate)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, visitor, false);
    }
}
}   // namespace f4m_14024f150

// @f4 0x14024f1b0
namespace f4m_14024f1b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0fbe6c20...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda0fbe6c20FuncImpl
{
    virtual Lambda0fbe6c20FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0fbe6c20FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0fbe6c20FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0fbe6c20FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f1b0

// @f4 0x14024f210
namespace f4m_14024f210 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_1e2e2f32...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda1e2e2f32FuncImpl
{
    virtual Lambda1e2e2f32FuncImpl* _Copy(void* where) = 0;
    virtual Lambda1e2e2f32FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda1e2e2f32FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda1e2e2f32FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f210

// @f4 0x14024f270
namespace f4m_14024f270 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct GridAdjacencyCallable
{
    virtual void Copy();
    virtual void Move();
    virtual void Invoke();
    virtual void TargetType();
    virtual void DestroyAndDeallocate();
    virtual void Destroy(bool deallocate);

    void FUN_14024f270(bool deallocate);
};

void GridAdjacencyCallable::FUN_14024f270(bool deallocate)
{
    Destroy(false);
    if (deallocate)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
}
}   // namespace f4m_14024f270

// @f4 0x14024f2d0
namespace f4m_14024f2d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct CallableImpl {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5(bool deallocate) = 0;
};

void FUN_14024f2d0(CallableImpl* object, bool deleting)
{
    object->Slot5(false);

    if (deleting)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_14024f2d0

// @f4 0x14024f330
namespace f4m_14024f330 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9656ec23...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda9656ec23FuncImpl
{
    virtual Lambda9656ec23FuncImpl* _Copy(void* where) = 0;
    virtual Lambda9656ec23FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda9656ec23FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda9656ec23FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f330

// @f4 0x14024f390
namespace f4m_14024f390 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_99b9e662...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda99b9e662FuncImpl
{
    virtual Lambda99b9e662FuncImpl* _Copy(void* where) = 0;
    virtual Lambda99b9e662FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda99b9e662FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda99b9e662FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f390

// @f4 0x14024f3f0
namespace f4m_14024f3f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a3113fde...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdaa3113fdeFuncImpl
{
    virtual Lambdaa3113fdeFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa3113fdeFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa3113fdeFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa3113fdeFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f3f0

// @f4 0x14024f450
namespace f4m_14024f450 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ad2bacf6...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdaad2bacf6FuncImpl
{
    virtual Lambdaad2bacf6FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaad2bacf6FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaad2bacf6FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaad2bacf6FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f450

// @f4 0x14024f4b0
namespace f4m_14024f4b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c29ad068...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdac29ad068FuncImpl
{
    virtual Lambdac29ad068FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac29ad068FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac29ad068FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac29ad068FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f4b0

// @f4 0x14024f510
namespace f4m_14024f510 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_e0e04721...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdae0e04721FuncImpl
{
    virtual Lambdae0e04721FuncImpl* _Copy(void* where) = 0;
    virtual Lambdae0e04721FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdae0e04721FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdae0e04721FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f510

// @f4 0x14024f570
namespace f4m_14024f570 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f84b8c60...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdaf84b8c60FuncImpl
{
    virtual Lambdaf84b8c60FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf84b8c60FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf84b8c60FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaf84b8c60FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14024f570

// @f4 0x14024f5d0
namespace f4m_14024f5d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140202e30(void*);

void FUN_14024f5d0(Object* apArg1)
{
    FUN_140202e30(&apArg1->m8);
}
}   // namespace f4m_14024f5d0

// @f4 0x14024f5e0
namespace f4m_14024f5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140203630(void*);

void FUN_14024f5e0(Object* apArg1)
{
    FUN_140203630(&apArg1->m8);
}
}   // namespace f4m_14024f5e0

// @f4 0x14024f5f0
namespace f4m_14024f5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140202d30(void*);

void FUN_14024f5f0(Object* apArg1)
{
    FUN_140202d30(&apArg1->m8);
}
}   // namespace f4m_14024f5f0

// @f4 0x14024f600
namespace f4m_14024f600 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140202fc0(void*);

void FUN_14024f600(Object* apArg1)
{
    FUN_140202fc0(&apArg1->m8);
}
}   // namespace f4m_14024f600

// @f4 0x14024f610
namespace f4m_14024f610 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140203760(void*);

void FUN_14024f610(Object* apArg1)
{
    FUN_140203760(&apArg1->m8);
}
}   // namespace f4m_14024f610

// @f4 0x14024f620
namespace f4m_14024f620 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14021c1e0(void*);

void FUN_14024f620(Object* apArg1)
{
    FUN_14021c1e0(&apArg1->m8);
}
}   // namespace f4m_14024f620

// @f4 0x14024f630
namespace f4m_14024f630 {
namespace BSContainer {
enum ForEachResult { FOR_EACH_RESULT_CONTINUE = 1 };
}

namespace PowerUtils {
struct GridConnection {
    uint32_t uiConnection;
    uint32_t uiConnector;
};

class PowerGrid;
}

namespace std {
struct _Nil {};
}

struct LambdaCallable {
    uint32_t node;
    uint8_t pad04[4];
    PowerUtils::PowerGrid* grid;
};

struct FuncImplLambda {
    uint8_t pad0[8];
    LambdaCallable* callable;
    PowerUtils::PowerGrid** gridPtr;
};

void FUN_14023f150(PowerUtils::PowerGrid* grid, uint32_t a, uint32_t b, uint32_t c);

// src: PC_PDB_2019 0x14024f630
BSContainer::ForEachResult FuncImplLambda_Do_call(FuncImplLambda* obj, const PowerUtils::GridConnection& _V0)
{
    LambdaCallable* callable = obj->callable;
    uint32_t node = callable->node;
    uint32_t connector = _V0.uiConnector;
    uint32_t connection = _V0.uiConnection;
    PowerUtils::PowerGrid* grid = *obj->gridPtr;
    if (node != connection)
    {
        FUN_14023f150(grid, node, connection, connector);
        FUN_14023f150(grid, connection, node, connector);
    }
    return BSContainer::FOR_EACH_RESULT_CONTINUE;
}
}   // namespace f4m_14024f630

// @f4 0x14024f6a0
namespace f4m_14024f6a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1402030e0(void*);

void FUN_14024f6a0(Object* apArg1)
{
    FUN_1402030e0(&apArg1->m8);
}
}   // namespace f4m_14024f6a0

// @f4 0x14024f6b0
namespace f4m_14024f6b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140202550(void*);

void FUN_14024f6b0(Object* apArg1)
{
    FUN_140202550(&apArg1->m8);
}
}   // namespace f4m_14024f6b0

// @f4 0x14024f6c0
namespace f4m_14024f6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14021c060(void*);

void FUN_14024f6c0(Object* apArg1)
{
    FUN_14021c060(&apArg1->m8);
}
}   // namespace f4m_14024f6c0

// @f4 0x14024f6d0
namespace f4m_14024f6d0 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" void* FUN_14006b1f0();
extern "C" float DAT_142c4b1f0;

extern "C" int32_t FUN_14024f6d0(void* self, uint32_t* idPtr)
{
    void* obj = FUN_140152c90(*idPtr);
    if (obj != nullptr) {
        void* mgr = FUN_14006b1f0();
        uint64_t* vtable = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
        float result = reinterpret_cast<float(*)(void*, void*)>(vtable[1])(
            reinterpret_cast<uint8_t*>(obj) + 0x58,
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x408));
        if (static_cast<int32_t>(result) != 0) {
            void* mgr2 = FUN_14006b1f0();
            uint64_t* vtable2 = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
            reinterpret_cast<void(*)(void*, void*, float)>(vtable2[9])(
                reinterpret_cast<uint8_t*>(obj) + 0x58,
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr2) + 0x410),
                DAT_142c4b1f0);
        }
    }
    return 1;
}
}   // namespace f4m_14024f6d0

// @f4 0x14024f730
namespace f4m_14024f730 {
enum class ForEachResult : int;
struct GridAdjacencyMapNode;
struct GridAdjacencyMap;

struct GridAdjacencyCallback
{
    GridAdjacencyMap* map;
};

ForEachResult FUN_140202050(GridAdjacencyCallback* callback, GridAdjacencyMapNode& node);

class GridAdjacencyVisitor
{
public:
    ForEachResult FUN_14024f730(GridAdjacencyMapNode& node);

private:
    const void* vtable;
    GridAdjacencyCallback callback;
};

ForEachResult GridAdjacencyVisitor::FUN_14024f730(GridAdjacencyMapNode& node)
{
    return FUN_140202050(&callback, node);
}
}   // namespace f4m_14024f730

// @f4 0x14024f740
namespace f4m_14024f740 {
// Returns the object itself.
void* FUN_14024f740(void* self) { return self; }
}   // namespace f4m_14024f740

// @f4 0x14024f750
namespace f4m_14024f750 {
// Returns the object itself.
void* FUN_14024f750(void* self) { return self; }
}   // namespace f4m_14024f750

// @f4 0x14024f760
namespace f4m_14024f760 {
// Returns the object itself.
void* FUN_14024f760(void* self) { return self; }
}   // namespace f4m_14024f760

// @f4 0x14024f770
namespace f4m_14024f770 {
// Returns the object itself.
void* FUN_14024f770(void* self) { return self; }
}   // namespace f4m_14024f770

// @f4 0x14024f780
namespace f4m_14024f780 {
// Returns the object itself.
void* FUN_14024f780(void* self) { return self; }
}   // namespace f4m_14024f780

// @f4 0x14024f790
namespace f4m_14024f790 {
// Returns the object itself.
void* FUN_14024f790(void* self) { return self; }
}   // namespace f4m_14024f790

// @f4 0x14024f7a0
namespace f4m_14024f7a0 {
// Returns the object itself.
void* FUN_14024f7a0(void* self) { return self; }
}   // namespace f4m_14024f7a0

// @f4 0x14024f7b0
namespace f4m_14024f7b0 {
// Returns the object itself.
void* FUN_14024f7b0(void* self) { return self; }
}   // namespace f4m_14024f7b0

// @f4 0x14024f7c0
namespace f4m_14024f7c0 {
// Returns the object itself.
void* FUN_14024f7c0(void* self) { return self; }
}   // namespace f4m_14024f7c0

// @f4 0x14024f7d0
namespace f4m_14024f7d0 {
// Returns the object itself.
void* FUN_14024f7d0(void* self) { return self; }
}   // namespace f4m_14024f7d0

// @f4 0x14024f7e0
namespace f4m_14024f7e0 {
// Returns the object itself.
void* FUN_14024f7e0(void* self) { return self; }
}   // namespace f4m_14024f7e0

// @f4 0x14024f7f0
namespace f4m_14024f7f0 {
// Returns the object itself.
void* FUN_14024f7f0(void* self) { return self; }
}   // namespace f4m_14024f7f0

// @f4 0x14024f800
namespace f4m_14024f800 {
// Returns the object itself.
void* FUN_14024f800(void* self) { return self; }
}   // namespace f4m_14024f800

// @f4 0x14024f810
namespace f4m_14024f810 {
// Returns the object itself.
void* FUN_14024f810(void* self) { return self; }
}   // namespace f4m_14024f810

// @f4 0x14024f820
namespace f4m_14024f820 {
// Returns the object itself.
void* FUN_14024f820(void* self) { return self; }
}   // namespace f4m_14024f820

// @f4 0x14024f830
namespace f4m_14024f830 {
// Returns the object itself.
void* FUN_14024f830(void* self) { return self; }
}   // namespace f4m_14024f830

// @f4 0x14024f840
namespace f4m_14024f840 {
// Returns the object itself.
void* FUN_14024f840(void* self) { return self; }
}   // namespace f4m_14024f840

// @f4 0x14024f850
namespace f4m_14024f850 {
// Returns the object itself.
void* FUN_14024f850(void* self) { return self; }
}   // namespace f4m_14024f850

// @f4 0x14024f860
namespace f4m_14024f860 {
// Returns the object itself.
void* FUN_14024f860(void* self) { return self; }
}   // namespace f4m_14024f860

// @f4 0x14024f870
namespace f4m_14024f870 {
// Returns the object itself.
void* FUN_14024f870(void* self) { return self; }
}   // namespace f4m_14024f870

// @f4 0x14024f880
namespace f4m_14024f880 {
// Returns the object itself.
void* FUN_14024f880(void* self) { return self; }
}   // namespace f4m_14024f880

// @f4 0x14024f890
namespace f4m_14024f890 {
// Returns the object itself.
void* FUN_14024f890(void* self) { return self; }
}   // namespace f4m_14024f890

// @f4 0x14024f8a0
namespace f4m_14024f8a0 {
// Returns the object itself.
void* FUN_14024f8a0(void* self) { return self; }
}   // namespace f4m_14024f8a0

// @f4 0x14024f8b0
namespace f4m_14024f8b0 {
// Returns the object itself.
void* FUN_14024f8b0(void* self) { return self; }
}   // namespace f4m_14024f8b0

// @f4 0x14024f8c0
namespace f4m_14024f8c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f8c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f8c0

// @f4 0x14024f8d0
namespace f4m_14024f8d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f8d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f8d0

// @f4 0x14024f8e0
namespace f4m_14024f8e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f8e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f8e0

// @f4 0x14024f8f0
namespace f4m_14024f8f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f8f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f8f0

// @f4 0x14024f900
namespace f4m_14024f900 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f900(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f900

// @f4 0x14024f910
namespace f4m_14024f910 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f910(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f910

// @f4 0x14024f920
namespace f4m_14024f920 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f920(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f920

// @f4 0x14024f930
namespace f4m_14024f930 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f930(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f930

// @f4 0x14024f940
namespace f4m_14024f940 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f940(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f940

// @f4 0x14024f950
namespace f4m_14024f950 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f950(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f950

// @f4 0x14024f960
namespace f4m_14024f960 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f960(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f960

// @f4 0x14024f970
namespace f4m_14024f970 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14024f970(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14024f970

// @f4 0x14024f980
namespace f4m_14024f980 {
class NiPointer {
public:
    bool FUN_14024f980();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_14024f980()
{
    return pointer == this;
}
}   // namespace f4m_14024f980

// @f4 0x14024f990
namespace f4m_14024f990 {
class NiPointer {
public:
    bool FUN_14024f990();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_14024f990()
{
    return pointer == this;
}
}   // namespace f4m_14024f990

// @f4 0x14024f9a0
namespace f4m_14024f9a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c66808;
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

	FuncImpl* FUN_14024f9a0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_14024f9a0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_142c66808;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_14024f9a0

// @f4 0x14024fa20
namespace f4m_14024fa20 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c66948;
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

	FuncImpl* FUN_14024fa20(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_14024fa20(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_142c66948;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_14024fa20

// @f4 0x14024faa0
namespace f4m_14024faa0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_142c667c8[];

Object* FUN_14024faa0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c667c8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_14024faa0

// @f4 0x14024fb20
namespace f4m_14024fb20 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142c66888;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_14024fb20(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142c66888;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_14024fb20

// @f4 0x14024fb90
namespace f4m_14024fb90 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_142c66988[];

Object* FUN_14024fb90(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c66988;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_14024fb90

// @f4 0x14024fc10
namespace f4m_14024fc10 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142c66a08;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_14024fc10(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142c66a08;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_14024fc10

// @f4 0x14024fc80
namespace f4m_14024fc80 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c66908;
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

	FuncImpl* FUN_14024fc80(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_14024fc80(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_142c66908;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_14024fc80

// @f4 0x14024fd00
namespace f4m_14024fd00 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142c668c8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_14024fd00(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142c668c8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_14024fd00

// @f4 0x14024fd70
namespace f4m_14024fd70 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	char pad28[0x8];
};
extern void* DAT_142c66788[];

Object* FUN_14024fd70(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x30, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c66788;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u20 = apThis->u20;
	return pObject;
}
}   // namespace f4m_14024fd70

// @f4 0x14024fe00
namespace f4m_14024fe00 {
struct MemoryManager;
struct GridVisitorOperations;
struct GridVisitorContext;
struct GridAdjacencyMap;

struct GridVisitor
{
    const GridVisitorOperations* operations;
    GridVisitorContext* context;
    GridAdjacencyMap* adjacencyMap;
    std::allocator<GridVisitor> allocator;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const GridVisitorOperations DAT_142c669c8;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

GridVisitor* FUN_14024fe00(const GridVisitor* source, GridVisitor* destination)
{
    if (!destination)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        destination = static_cast<GridVisitor*>(
            FUN_141b0efd0(&DAT_1438cc980, sizeof(GridVisitor), 0, false));
        if (!destination)
            std::_Xbad_alloc();
    }

    destination->operations = &DAT_142c669c8;
    destination->context = source->context;
    destination->adjacencyMap = source->adjacencyMap;
    return destination;
}
}   // namespace f4m_14024fe00

// @f4 0x14024fe80
namespace f4m_14024fe80 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142c66848[];

Object* FUN_14024fe80(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c66848;
	return pObject;
}
}   // namespace f4m_14024fe80

// @f4 0x14024fee0
namespace f4m_14024fee0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142c66748;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_14024fee0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142c66748;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_14024fee0

// @f4 0x14024ff70
namespace f4m_14024ff70 {
// src: reasoned name

extern unsigned char DAT_1436dc470[];

void* FUN_14024ff70()
{
    return DAT_1436dc470;
}
}   // namespace f4m_14024ff70

// @f4 0x14024ff80
namespace f4m_14024ff80 {
// src: reasoned name

extern unsigned char DAT_1436dc5b0[];

void* FUN_14024ff80()
{
    return DAT_1436dc5b0;
}
}   // namespace f4m_14024ff80

// @f4 0x14024ff90
namespace f4m_14024ff90 {
// src: reasoned name

extern unsigned char DAT_1436dc430[];

void* FUN_14024ff90()
{
    return DAT_1436dc430;
}
}   // namespace f4m_14024ff90

// @f4 0x14024ffa0
namespace f4m_14024ffa0 {
// src: reasoned name

extern unsigned char DAT_1436dc4f0[];

void* FUN_14024ffa0()
{
    return DAT_1436dc4f0;
}
}   // namespace f4m_14024ffa0

// @f4 0x14024ffb0
namespace f4m_14024ffb0 {
// src: reasoned name

extern unsigned char DAT_1436dc5f0[];

void* FUN_14024ffb0()
{
    return DAT_1436dc5f0;
}
}   // namespace f4m_14024ffb0

// @f4 0x14024ffc0
namespace f4m_14024ffc0 {
// src: reasoned name

extern unsigned char DAT_1436dc670[];

void* FUN_14024ffc0()
{
    return DAT_1436dc670;
}
}   // namespace f4m_14024ffc0

// @f4 0x14024ffd0
namespace f4m_14024ffd0 {
// src: reasoned name

extern unsigned char DAT_1436dc570[];

void* FUN_14024ffd0()
{
    return DAT_1436dc570;
}
}   // namespace f4m_14024ffd0

// @f4 0x14024ffe0
namespace f4m_14024ffe0 {
// src: reasoned name

extern unsigned char DAT_1436dc530[];

void* FUN_14024ffe0()
{
    return DAT_1436dc530;
}
}   // namespace f4m_14024ffe0

// @f4 0x14024fff0
namespace f4m_14024fff0 {
// src: reasoned name

extern unsigned char DAT_1436dc3f0[];

void* FUN_14024fff0()
{
    return DAT_1436dc3f0;
}
}   // namespace f4m_14024fff0
