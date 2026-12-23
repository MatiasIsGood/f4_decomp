// src/f4staging/f4blk_141460000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>

// @f4 0x14146a030
namespace f4m_14146a030 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_20bd48cc...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda20bd48ccFuncImpl
{
    virtual Lambda20bd48ccFuncImpl* _Copy(void* where) = 0;
    virtual Lambda20bd48ccFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda20bd48ccFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda20bd48ccFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a030

// @f4 0x14146a090
namespace f4m_14146a090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2111e863...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda2111e863FuncImpl
{
    virtual Lambda2111e863FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2111e863FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2111e863FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2111e863FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a090

// @f4 0x14146a0f0
namespace f4m_14146a0f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2f5dbdab...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda2f5dbdabFuncImpl
{
    virtual Lambda2f5dbdabFuncImpl* _Copy(void* where) = 0;
    virtual Lambda2f5dbdabFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2f5dbdabFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2f5dbdabFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a0f0

// @f4 0x14146a150
namespace f4m_14146a150 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_88f19725...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda88f19725FuncImpl
{
    virtual Lambda88f19725FuncImpl* _Copy(void* where) = 0;
    virtual Lambda88f19725FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda88f19725FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda88f19725FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a150

// @f4 0x14146a1b0
namespace f4m_14146a1b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_92df1e71...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda92df1e71FuncImpl
{
    virtual Lambda92df1e71FuncImpl* _Copy(void* where) = 0;
    virtual Lambda92df1e71FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda92df1e71FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda92df1e71FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a1b0

// @f4 0x14146a210
namespace f4m_14146a210 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a7f34831...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaa7f34831FuncImpl
{
    virtual Lambdaa7f34831FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa7f34831FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa7f34831FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa7f34831FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a210

// @f4 0x14146a270
namespace f4m_14146a270 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ba86ef1f...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaba86ef1fFuncImpl
{
    virtual Lambdaba86ef1fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaba86ef1fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaba86ef1fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaba86ef1fFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a270

// @f4 0x14146a2d0
namespace f4m_14146a2d0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c442c15a...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdac442c15aFuncImpl
{
    virtual Lambdac442c15aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac442c15aFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac442c15aFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac442c15aFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a2d0

// @f4 0x14146a330
namespace f4m_14146a330 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_de53ae05...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdade53ae05FuncImpl
{
    virtual Lambdade53ae05FuncImpl* _Copy(void* where) = 0;
    virtual Lambdade53ae05FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdade53ae05FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdade53ae05FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a330

// @f4 0x14146a390
namespace f4m_14146a390 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ebb41638...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaebb41638FuncImpl
{
    virtual Lambdaebb41638FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaebb41638FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaebb41638FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaebb41638FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a390

// @f4 0x14146a3f0
namespace f4m_14146a3f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ebeec7fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaebeec7fcFuncImpl
{
    virtual Lambdaebeec7fcFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaebeec7fcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaebeec7fcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaebeec7fcFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a3f0

// @f4 0x14146a450
namespace f4m_14146a450 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eccc8916...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaeccc8916FuncImpl
{
    virtual Lambdaeccc8916FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeccc8916FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeccc8916FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeccc8916FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a450

// @f4 0x14146a4b0
namespace f4m_14146a4b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct SingleSimpleArgumentBoolFuncImpl
{
    virtual SingleSimpleArgumentBoolFuncImpl* _Copy(void* where) = 0;
    virtual SingleSimpleArgumentBoolFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleSimpleArgumentBoolFuncImpl() {}

    bool argument;           // the wrapped SingleSimpleArgument<bool>
    BSTThreadScrapSTLAllocator allocator;
};

void SingleSimpleArgumentBoolFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a4b0

// @f4 0x14146a510
namespace f4m_14146a510 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145fb30(void*);

void FUN_14146a510(Object* apArg1)
{
    FUN_14145fb30(&apArg1->m8);
}
}   // namespace f4m_14146a510

// @f4 0x14146a520
namespace f4m_14146a520 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145f030(void*);

void FUN_14146a520(Object* apArg1)
{
    FUN_14145f030(&apArg1->m8);
}
}   // namespace f4m_14146a520

// @f4 0x14146a530
namespace f4m_14146a530 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145ffd0(void*);

void FUN_14146a530(Object* apArg1)
{
    FUN_14145ffd0(&apArg1->m8);
}
}   // namespace f4m_14146a530

// @f4 0x14146a540
namespace f4m_14146a540 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145ed70(void*);

void FUN_14146a540(Object* apArg1)
{
    FUN_14145ed70(&apArg1->m8);
}
}   // namespace f4m_14146a540

// @f4 0x14146a550
namespace f4m_14146a550 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145f480(void*);

void FUN_14146a550(Object* apArg1)
{
    FUN_14145f480(&apArg1->m8);
}
}   // namespace f4m_14146a550

// @f4 0x14146a560
namespace f4m_14146a560 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145eb90(void*);

void FUN_14146a560(Object* apArg1)
{
    FUN_14145eb90(&apArg1->m8);
}
}   // namespace f4m_14146a560

// @f4 0x14146a570
namespace f4m_14146a570 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145f220(void*);

void FUN_14146a570(Object* apArg1)
{
    FUN_14145f220(&apArg1->m8);
}
}   // namespace f4m_14146a570

// @f4 0x14146a580
namespace f4m_14146a580 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145ea50(void*);

void FUN_14146a580(Object* apArg1)
{
    FUN_14145ea50(&apArg1->m8);
}
}   // namespace f4m_14146a580

// @f4 0x14146a590
namespace f4m_14146a590 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141460460(void*);

void FUN_14146a590(Object* apArg1)
{
    FUN_141460460(&apArg1->m8);
}
}   // namespace f4m_14146a590

// @f4 0x14146a5a0
namespace f4m_14146a5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145fa30(void*);

void FUN_14146a5a0(Object* apArg1)
{
    FUN_14145fa30(&apArg1->m8);
}
}   // namespace f4m_14146a5a0

// @f4 0x14146a5b0
namespace f4m_14146a5b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145eea0(void*);

void FUN_14146a5b0(Object* apArg1)
{
    FUN_14145eea0(&apArg1->m8);
}
}   // namespace f4m_14146a5b0

// @f4 0x14146a5c0
namespace f4m_14146a5c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145ec90(void*);

void FUN_14146a5c0(Object* apArg1)
{
    FUN_14145ec90(&apArg1->m8);
}
}   // namespace f4m_14146a5c0

// @f4 0x14146a5d0
namespace f4m_14146a5d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145f660(void*);

void FUN_14146a5d0(Object* apArg1)
{
    FUN_14145f660(&apArg1->m8);
}
}   // namespace f4m_14146a5d0

// @f4 0x14146a5e0
namespace f4m_14146a5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141460590(void*);

void FUN_14146a5e0(Object* apArg1)
{
    FUN_141460590(&apArg1->m8);
}
}   // namespace f4m_14146a5e0

// @f4 0x14146a5f0
namespace f4m_14146a5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145fec0(void*);

void FUN_14146a5f0(Object* apArg1)
{
    FUN_14145fec0(&apArg1->m8);
}
}   // namespace f4m_14146a5f0

// @f4 0x14146a600
namespace f4m_14146a600 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145f7a0(void*);

void FUN_14146a600(Object* apArg1)
{
    FUN_14145f7a0(&apArg1->m8);
}
}   // namespace f4m_14146a600

// @f4 0x14146a610
namespace f4m_14146a610 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14145f8e0(void*);

void FUN_14146a610(Object* apArg1)
{
    FUN_14145f8e0(&apArg1->m8);
}
}   // namespace f4m_14146a610

// @f4 0x14146a620
namespace f4m_14146a620 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141467c50(void*);

void FUN_14146a620(Object* apArg1)
{
    FUN_141467c50(&apArg1->m8);
}
}   // namespace f4m_14146a620

// @f4 0x14146a630
namespace f4m_14146a630 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* FUN_14146a630(void* self)
{
    return self;
}
}   // namespace f4m_14146a630

// @f4 0x14146a640
namespace f4m_14146a640 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* FUN_14146a640(void* self)
{
    return self;
}
}   // namespace f4m_14146a640

// @f4 0x14146a650
namespace f4m_14146a650 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* FUN_14146a650(void* self)
{
    return self;
}
}   // namespace f4m_14146a650

// @f4 0x14146a660
namespace f4m_14146a660 {
void* FUN_14146a660(void* value)
{
    return value;
}
}   // namespace f4m_14146a660

// @f4 0x14146a670
namespace f4m_14146a670 {
void* FUN_14146a670(void* value)
{
    return value;
}
}   // namespace f4m_14146a670

// @f4 0x14146a680
namespace f4m_14146a680 {
void* FUN_14146a680(void* value)
{
    return value;
}
}   // namespace f4m_14146a680

// @f4 0x14146a690
namespace f4m_14146a690 {
void* FUN_14146a690(void* value)
{
    return value;
}
}   // namespace f4m_14146a690

// @f4 0x14146a6a0
namespace f4m_14146a6a0 {
void* FUN_14146a6a0(void* value)
{
    return value;
}
}   // namespace f4m_14146a6a0

// @f4 0x14146a6b0
namespace f4m_14146a6b0 {
void* FUN_14146a6b0(void* value)
{
    return value;
}
}   // namespace f4m_14146a6b0

// @f4 0x14146a6c0
namespace f4m_14146a6c0 {
void* FUN_14146a6c0(void* value)
{
    return value;
}
}   // namespace f4m_14146a6c0

// @f4 0x14146a6d0
namespace f4m_14146a6d0 {
void* FUN_14146a6d0(void* value)
{
    return value;
}
}   // namespace f4m_14146a6d0

// @f4 0x14146a6e0
namespace f4m_14146a6e0 {
void* FUN_14146a6e0(void* value)
{
    return value;
}
}   // namespace f4m_14146a6e0

// @f4 0x14146a6f0
namespace f4m_14146a6f0 {
void* FUN_14146a6f0(void* value)
{
    return value;
}
}   // namespace f4m_14146a6f0

// @f4 0x14146a700
namespace f4m_14146a700 {
void* FUN_14146a700(void* value)
{
    return value;
}
}   // namespace f4m_14146a700

// @f4 0x14146a710
namespace f4m_14146a710 {
void* FUN_14146a710(void* value)
{
    return value;
}
}   // namespace f4m_14146a710

// @f4 0x14146a720
namespace f4m_14146a720 {
void* FUN_14146a720(void* value)
{
    return value;
}
}   // namespace f4m_14146a720

// @f4 0x14146a730
namespace f4m_14146a730 {
void* FUN_14146a730(void* value)
{
    return value;
}
}   // namespace f4m_14146a730

// @f4 0x14146a740
namespace f4m_14146a740 {
void* FUN_14146a740(void* value)
{
    return value;
}
}   // namespace f4m_14146a740

// @f4 0x14146a750
namespace f4m_14146a750 {
void* FUN_14146a750(void* value)
{
    return value;
}
}   // namespace f4m_14146a750

// @f4 0x14146a760
namespace f4m_14146a760 {
void* FUN_14146a760(void* value)
{
    return value;
}
}   // namespace f4m_14146a760

// @f4 0x14146a770
namespace f4m_14146a770 {
void* FUN_14146a770(void* value)
{
    return value;
}
}   // namespace f4m_14146a770

// @f4 0x14146a780
namespace f4m_14146a780 {
void* FUN_14146a780(void* value)
{
    return value;
}
}   // namespace f4m_14146a780

// @f4 0x14146a790
namespace f4m_14146a790 {
void* FUN_14146a790(void* value)
{
    return value;
}
}   // namespace f4m_14146a790

// @f4 0x14146a7a0
namespace f4m_14146a7a0 {
void* FUN_14146a7a0(void* value)
{
    return value;
}
}   // namespace f4m_14146a7a0

// @f4 0x14146a7b0
namespace f4m_14146a7b0 {
void* FUN_14146a7b0(void* value)
{
    return value;
}
}   // namespace f4m_14146a7b0

// @f4 0x14146a7c0
namespace f4m_14146a7c0 {
void* FUN_14146a7c0(void* value)
{
    return value;
}
}   // namespace f4m_14146a7c0

// @f4 0x14146a7d0
namespace f4m_14146a7d0 {
void* FUN_14146a7d0(void* value)
{
    return value;
}
}   // namespace f4m_14146a7d0

// @f4 0x14146a7e0
namespace f4m_14146a7e0 {
void* FUN_14146a7e0(void* value)
{
    return value;
}
}   // namespace f4m_14146a7e0

// @f4 0x14146a7f0
namespace f4m_14146a7f0 {
void* FUN_14146a7f0(void* value)
{
    return value;
}
}   // namespace f4m_14146a7f0

// @f4 0x14146a800
namespace f4m_14146a800 {
void* FUN_14146a800(void* value)
{
    return value;
}
}   // namespace f4m_14146a800

// @f4 0x14146a810
namespace f4m_14146a810 {
void* FUN_14146a810(void* value)
{
    return value;
}
}   // namespace f4m_14146a810

// @f4 0x14146a820
namespace f4m_14146a820 {
void* FUN_14146a820(void* value)
{
    return value;
}
}   // namespace f4m_14146a820

// @f4 0x14146a830
namespace f4m_14146a830 {
void* FUN_14146a830(void* value)
{
    return value;
}
}   // namespace f4m_14146a830

// @f4 0x14146a840
namespace f4m_14146a840 {
void* FUN_14146a840(void* value)
{
    return value;
}
}   // namespace f4m_14146a840

// @f4 0x14146a850
namespace f4m_14146a850 {
void* FUN_14146a850(void* value)
{
    return value;
}
}   // namespace f4m_14146a850

// @f4 0x14146a860
namespace f4m_14146a860 {
void* FUN_14146a860(void* value)
{
    return value;
}
}   // namespace f4m_14146a860

// @f4 0x14146a870
namespace f4m_14146a870 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a870(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a870

// @f4 0x14146a880
namespace f4m_14146a880 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a880(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a880

// @f4 0x14146a890
namespace f4m_14146a890 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a890(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a890

// @f4 0x14146a8a0
namespace f4m_14146a8a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a8a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8a0

// @f4 0x14146a8b0
namespace f4m_14146a8b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a8b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8b0

// @f4 0x14146a8c0
namespace f4m_14146a8c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a8c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8c0

// @f4 0x14146a8d0
namespace f4m_14146a8d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a8d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8d0

// @f4 0x14146a8e0
namespace f4m_14146a8e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a8e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8e0

// @f4 0x14146a8f0
namespace f4m_14146a8f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a8f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8f0

// @f4 0x14146a900
namespace f4m_14146a900 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a900(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a900

// @f4 0x14146a910
namespace f4m_14146a910 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a910(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a910

// @f4 0x14146a920
namespace f4m_14146a920 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a920(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a920

// @f4 0x14146a930
namespace f4m_14146a930 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a930(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a930

// @f4 0x14146a940
namespace f4m_14146a940 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a940(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a940

// @f4 0x14146a950
namespace f4m_14146a950 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a950(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a950

// @f4 0x14146a960
namespace f4m_14146a960 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a960(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a960

// @f4 0x14146a970
namespace f4m_14146a970 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a970(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a970

// @f4 0x14146a980
namespace f4m_14146a980 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14146a980(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a980

// @f4 0x14146a990
namespace f4m_14146a990 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5278;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_00842126f1bbffa3508825ec58c727d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_00842126_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5278;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146a990

// @f4 0x14146aa10
namespace f4m_14146aa10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db50b8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc91e0ed7f0805edf36c7aa85993e84>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_0bc91e0e_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db50b8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146aa10

// @f4 0x14146aa90
namespace f4m_14146aa90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db52f8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_184a234d8f4f5896e118ec502d1c0a8a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_184a234d_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db52f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146aa90

// @f4 0x14146ab10
namespace f4m_14146ab10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4ff8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1a447c76d8c737033622fe11b6950011>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1a447c76_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4ff8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ab10

// @f4 0x14146ab90
namespace f4m_14146ab90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5138;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1e19f6a5_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5138;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ab90

// @f4 0x14146ac10
namespace f4m_14146ac10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4f78;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_20bd48cc4695620b1b9bf55287c67586>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_20bd48cc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4f78;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ac10

// @f4 0x14146ac90
namespace f4m_14146ac90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db50f8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2111e863258cf77e7ca2cbf1665b88c4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2111e863_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db50f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ac90

// @f4 0x14146ad10
namespace f4m_14146ad10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4f38;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5dbdab527b375862b772755a0f8758>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5dbdab_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4f38;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ad10

// @f4 0x14146ad90
namespace f4m_14146ad90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5338;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_88f19725b3d7fe760b64ee2fd2821de0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_88f19725_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5338;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ad90

// @f4 0x14146ae10
namespace f4m_14146ae10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5238;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_92df1e715e43ea341101b09934dbe1ee>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_92df1e71_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5238;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ae10

// @f4 0x14146ae90
namespace f4m_14146ae90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5038;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a7f34831f1a4f8719fb3c49ce8627133>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_a7f34831_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5038;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ae90

// @f4 0x14146af10
namespace f4m_14146af10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4fb8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ba86ef1f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4fb8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146af10

// @f4 0x14146af90
namespace f4m_14146af90 {
// FuncImpl_Copy: copy thunk (virtual slot 1) of the std::_Func_impl holding the
// lambda that walks a BSScript::BSScrapArray<Variable>.  src: RTTI (the owner type
// and this implementation's vftable name).
extern "C" {
    void  FUN_141b0f450(void*, void*);
    void* FUN_141b0e470(void*);
    void* FUN_141b13f70(void*, unsigned int, unsigned int);
    extern unsigned int DAT_1438cce00;
    extern char         DAT_1438cc980[];
    extern char         DAT_142db5178[]; // this _Func_impl's vftable, src: RTTI
}

struct FuncImplStorage {
    void* vftable;
    void* callable0;
    void* callable1;
};

FuncImplStorage* FuncImpl_Copy(FuncImplStorage* self, void* where)
{
    // Zero-initialize the allocator's state word before the lazy setup below.
    unsigned int allocState;
    ((std::atomic<unsigned int>*)&allocState)->store(0, std::memory_order_relaxed);

    if (!where) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* alloc = FUN_141b0e470(&DAT_1438cc980);
        const unsigned int bytes = 0x20;
        where = FUN_141b13f70(alloc, bytes, bytes - 0x18);
    }
    if (where) {
        FuncImplStorage* copy = (FuncImplStorage*)where;
        copy->vftable = &DAT_142db5178;
        copy->callable0 = self->callable0;
        copy->callable1 = self->callable1;
    }
    return (FuncImplStorage*)where;
}
}   // namespace f4m_14146af90
