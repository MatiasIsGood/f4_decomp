// src/f4staging/f4blk_141360000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14136e030
namespace f4m_14136e030 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefLocationLocationStoryEventArgumentsFuncImpl
{
    virtual RefLocationLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefLocationLocationStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e030

// @f4 0x14136e090
namespace f4m_14136e090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefLocationStoryEventArgumentsFuncImpl
{
    virtual RefLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefLocationStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e090

// @f4 0x14136e0f0
namespace f4m_14136e0f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefLocationFormStoryEventArgumentsFuncImpl
{
    virtual RefLocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefLocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e0f0

// @f4 0x14136e150
namespace f4m_14136e150 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefUIntStoryEventArgumentsFuncImpl
{
    virtual RefUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e150

// @f4 0x14136e1b0
namespace f4m_14136e1b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct UIntStoryEventArgumentsFuncImpl
{
    virtual UIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual UIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~UIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void UIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14136e1b0

// @f4 0x14136e210
namespace f4m_14136e210 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141367e90(void*);

void FUN_14136e210(Object* apArg1)
{
    FUN_141367e90(&apArg1->m8);
}
}   // namespace f4m_14136e210

// @f4 0x14136e220
namespace f4m_14136e220 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1413680e0(void*);

void FUN_14136e220(Object* apArg1)
{
    FUN_1413680e0(&apArg1->m8);
}
}   // namespace f4m_14136e220

// @f4 0x14136e230
namespace f4m_14136e230 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141368280(void*);

void FUN_14136e230(Object* apArg1)
{
    FUN_141368280(&apArg1->m8);
}
}   // namespace f4m_14136e230

// @f4 0x14136e240
namespace f4m_14136e240 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1413684d0(void*);

void FUN_14136e240(Object* apArg1)
{
    FUN_1413684d0(&apArg1->m8);
}
}   // namespace f4m_14136e240

// @f4 0x14136e250
namespace f4m_14136e250 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141368730(void*);

void FUN_14136e250(Object* apArg1)
{
    FUN_141368730(&apArg1->m8);
}
}   // namespace f4m_14136e250

// @f4 0x14136e260
namespace f4m_14136e260 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141368930(void*);

void FUN_14136e260(Object* apArg1)
{
    FUN_141368930(&apArg1->m8);
}
}   // namespace f4m_14136e260

// @f4 0x14136e270
namespace f4m_14136e270 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141368b20(void*);

void FUN_14136e270(Object* apArg1)
{
    FUN_141368b20(&apArg1->m8);
}
}   // namespace f4m_14136e270

// @f4 0x14136e280
namespace f4m_14136e280 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141368d40(void*);

void FUN_14136e280(Object* apArg1)
{
    FUN_141368d40(&apArg1->m8);
}
}   // namespace f4m_14136e280

// @f4 0x14136e290
namespace f4m_14136e290 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141368f20(void*);

void FUN_14136e290(Object* apArg1)
{
    FUN_141368f20(&apArg1->m8);
}
}   // namespace f4m_14136e290

// @f4 0x14136e2a0
namespace f4m_14136e2a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1413690b0(void*);

void FUN_14136e2a0(Object* apArg1)
{
    FUN_1413690b0(&apArg1->m8);
}
}   // namespace f4m_14136e2a0

// @f4 0x14136e2b0
namespace f4m_14136e2b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141369270(void*);

void FUN_14136e2b0(Object* apArg1)
{
    FUN_141369270(&apArg1->m8);
}
}   // namespace f4m_14136e2b0

// @f4 0x14136e2c0
namespace f4m_14136e2c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141369430(void*);

void FUN_14136e2c0(Object* apArg1)
{
    FUN_141369430(&apArg1->m8);
}
}   // namespace f4m_14136e2c0

// @f4 0x14136e2d0
namespace f4m_14136e2d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141369620(void*);

void FUN_14136e2d0(Object* apArg1)
{
    FUN_141369620(&apArg1->m8);
}
}   // namespace f4m_14136e2d0

// @f4 0x14136e2e0
namespace f4m_14136e2e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141369810(void*);

void FUN_14136e2e0(Object* apArg1)
{
    FUN_141369810(&apArg1->m8);
}
}   // namespace f4m_14136e2e0

// @f4 0x14136e2f0
namespace f4m_14136e2f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1413699d0(void*);

void FUN_14136e2f0(Object* apArg1)
{
    FUN_1413699d0(&apArg1->m8);
}
}   // namespace f4m_14136e2f0

// @f4 0x14136e300
namespace f4m_14136e300 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141369b60(void*);

void FUN_14136e300(Object* apArg1)
{
    FUN_141369b60(&apArg1->m8);
}
}   // namespace f4m_14136e300

// @f4 0x14136e310
namespace f4m_14136e310 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141369d20(void*);

void FUN_14136e310(Object* apArg1)
{
    FUN_141369d20(&apArg1->m8);
}
}   // namespace f4m_14136e310

// @f4 0x14136e320
namespace f4m_14136e320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141369ea0(void*);

void FUN_14136e320(Object* apArg1)
{
    FUN_141369ea0(&apArg1->m8);
}
}   // namespace f4m_14136e320

// @f4 0x14136e330
namespace f4m_14136e330 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14136a080(void*);

void FUN_14136e330(Object* apArg1)
{
    FUN_14136a080(&apArg1->m8);
}
}   // namespace f4m_14136e330

// @f4 0x14136e340
namespace f4m_14136e340 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14136a290(void*);

void FUN_14136e340(Object* apArg1)
{
    FUN_14136a290(&apArg1->m8);
}
}   // namespace f4m_14136e340

// @f4 0x14136e350
namespace f4m_14136e350 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14136a4a0(void*);

void FUN_14136e350(Object* apArg1)
{
    FUN_14136a4a0(&apArg1->m8);
}
}   // namespace f4m_14136e350

// @f4 0x14136e360
namespace f4m_14136e360 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14136a690(void*);

void FUN_14136e360(Object* apArg1)
{
    FUN_14136a690(&apArg1->m8);
}
}   // namespace f4m_14136e360

// @f4 0x14136e370
namespace f4m_14136e370 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14136a8b0(void*);

void FUN_14136e370(Object* apArg1)
{
    FUN_14136a8b0(&apArg1->m8);
}
}   // namespace f4m_14136e370

// @f4 0x14136e380
namespace f4m_14136e380 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14136aac0(void*);

void FUN_14136e380(Object* apArg1)
{
    FUN_14136aac0(&apArg1->m8);
}
}   // namespace f4m_14136e380

// @f4 0x14136e390
namespace f4m_14136e390 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14136ace0(void*);

void FUN_14136e390(Object* apArg1)
{
    FUN_14136ace0(&apArg1->m8);
}
}   // namespace f4m_14136e390

// @f4 0x14136e3a0
namespace f4m_14136e3a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14136aec0(void*);

void FUN_14136e3a0(Object* apArg1)
{
    FUN_14136aec0(&apArg1->m8);
}
}   // namespace f4m_14136e3a0

// @f4 0x14136e3b0
namespace f4m_14136e3b0 {
void* FUN_14136e3b0(void* value)
{
    return value;
}
}   // namespace f4m_14136e3b0

// @f4 0x14136e3c0
namespace f4m_14136e3c0 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* FUN_14136e3c0(void* self)
{
    return self;
}
}   // namespace f4m_14136e3c0

// @f4 0x14136e3d0
namespace f4m_14136e3d0 {
void* FUN_14136e3d0(void* value)
{
    return value;
}
}   // namespace f4m_14136e3d0

// @f4 0x14136e3e0
namespace f4m_14136e3e0 {
void* FUN_14136e3e0(void* value)
{
    return value;
}
}   // namespace f4m_14136e3e0

// @f4 0x14136e3f0
namespace f4m_14136e3f0 {
void* FUN_14136e3f0(void* value)
{
    return value;
}
}   // namespace f4m_14136e3f0

// @f4 0x14136e400
namespace f4m_14136e400 {
void* FUN_14136e400(void* value)
{
    return value;
}
}   // namespace f4m_14136e400

// @f4 0x14136e410
namespace f4m_14136e410 {
void* FUN_14136e410(void* value)
{
    return value;
}
}   // namespace f4m_14136e410

// @f4 0x14136e420
namespace f4m_14136e420 {
void* FUN_14136e420(void* value)
{
    return value;
}
}   // namespace f4m_14136e420

// @f4 0x14136e430
namespace f4m_14136e430 {
void* FUN_14136e430(void* value)
{
    return value;
}
}   // namespace f4m_14136e430

// @f4 0x14136e440
namespace f4m_14136e440 {
void* FUN_14136e440(void* value)
{
    return value;
}
}   // namespace f4m_14136e440

// @f4 0x14136e450
namespace f4m_14136e450 {
void* FUN_14136e450(void* value)
{
    return value;
}
}   // namespace f4m_14136e450

// @f4 0x14136e460
namespace f4m_14136e460 {
void* FUN_14136e460(void* value)
{
    return value;
}
}   // namespace f4m_14136e460

// @f4 0x14136e470
namespace f4m_14136e470 {
void* FUN_14136e470(void* value)
{
    return value;
}
}   // namespace f4m_14136e470

// @f4 0x14136e480
namespace f4m_14136e480 {
void* FUN_14136e480(void* value)
{
    return value;
}
}   // namespace f4m_14136e480

// @f4 0x14136e490
namespace f4m_14136e490 {
void* FUN_14136e490(void* value)
{
    return value;
}
}   // namespace f4m_14136e490

// @f4 0x14136e4a0
namespace f4m_14136e4a0 {
void* FUN_14136e4a0(void* value)
{
    return value;
}
}   // namespace f4m_14136e4a0

// @f4 0x14136e4b0
namespace f4m_14136e4b0 {
void* FUN_14136e4b0(void* value)
{
    return value;
}
}   // namespace f4m_14136e4b0

// @f4 0x14136e4c0
namespace f4m_14136e4c0 {
void* FUN_14136e4c0(void* value)
{
    return value;
}
}   // namespace f4m_14136e4c0

// @f4 0x14136e4d0
namespace f4m_14136e4d0 {
void* FUN_14136e4d0(void* value)
{
    return value;
}
}   // namespace f4m_14136e4d0

// @f4 0x14136e4e0
namespace f4m_14136e4e0 {
void* FUN_14136e4e0(void* value)
{
    return value;
}
}   // namespace f4m_14136e4e0

// @f4 0x14136e4f0
namespace f4m_14136e4f0 {
void* FUN_14136e4f0(void* value)
{
    return value;
}
}   // namespace f4m_14136e4f0

// @f4 0x14136e500
namespace f4m_14136e500 {
void* FUN_14136e500(void* value)
{
    return value;
}
}   // namespace f4m_14136e500

// @f4 0x14136e510
namespace f4m_14136e510 {
void* FUN_14136e510(void* value)
{
    return value;
}
}   // namespace f4m_14136e510

// @f4 0x14136e520
namespace f4m_14136e520 {
// Returns the given pointer unchanged.
void* FUN_14136e520(void* value)
{
    return value;
}
}   // namespace f4m_14136e520

// @f4 0x14136e530
namespace f4m_14136e530 {
// Returns the given pointer unchanged.
void* FUN_14136e530(void* value)
{
    return value;
}
}   // namespace f4m_14136e530

// @f4 0x14136e540
namespace f4m_14136e540 {
void* FUN_14136e540(void* value)
{
    return value;
}
}   // namespace f4m_14136e540

// @f4 0x14136e550
namespace f4m_14136e550 {
void* FUN_14136e550(void* value)
{
    return value;
}
}   // namespace f4m_14136e550

// @f4 0x14136e560
namespace f4m_14136e560 {
void* FUN_14136e560(void* value)
{
    return value;
}
}   // namespace f4m_14136e560

// @f4 0x14136e570
namespace f4m_14136e570 {
void* FUN_14136e570(void* value)
{
    return value;
}
}   // namespace f4m_14136e570

// @f4 0x14136e580
namespace f4m_14136e580 {
void* FUN_14136e580(void* value)
{
    return value;
}
}   // namespace f4m_14136e580

// @f4 0x14136e590
namespace f4m_14136e590 {
void* FUN_14136e590(void* value)
{
    return value;
}
}   // namespace f4m_14136e590

// @f4 0x14136e5a0
namespace f4m_14136e5a0 {
void* FUN_14136e5a0(void* value)
{
    return value;
}
}   // namespace f4m_14136e5a0

// @f4 0x14136e5b0
namespace f4m_14136e5b0 {
void* FUN_14136e5b0(void* value)
{
    return value;
}
}   // namespace f4m_14136e5b0

// @f4 0x14136e5c0
namespace f4m_14136e5c0 {
void* FUN_14136e5c0(void* value)
{
    return value;
}
}   // namespace f4m_14136e5c0

// @f4 0x14136e5d0
namespace f4m_14136e5d0 {
void* FUN_14136e5d0(void* value)
{
    return value;
}
}   // namespace f4m_14136e5d0

// @f4 0x14136e5e0
namespace f4m_14136e5e0 {
void* FUN_14136e5e0(void* value)
{
    return value;
}
}   // namespace f4m_14136e5e0

// @f4 0x14136e5f0
namespace f4m_14136e5f0 {
void* FUN_14136e5f0(void* value)
{
    return value;
}
}   // namespace f4m_14136e5f0

// @f4 0x14136e600
namespace f4m_14136e600 {
void* FUN_14136e600(void* value)
{
    return value;
}
}   // namespace f4m_14136e600

// @f4 0x14136e610
namespace f4m_14136e610 {
void* FUN_14136e610(void* value)
{
    return value;
}
}   // namespace f4m_14136e610

// @f4 0x14136e620
namespace f4m_14136e620 {
void* FUN_14136e620(void* value)
{
    return value;
}
}   // namespace f4m_14136e620

// @f4 0x14136e630
namespace f4m_14136e630 {
void* FUN_14136e630(void* value)
{
    return value;
}
}   // namespace f4m_14136e630

// @f4 0x14136e640
namespace f4m_14136e640 {
void* FUN_14136e640(void* value)
{
    return value;
}
}   // namespace f4m_14136e640

// @f4 0x14136e650
namespace f4m_14136e650 {
void* FUN_14136e650(void* value)
{
    return value;
}
}   // namespace f4m_14136e650

// @f4 0x14136e660
namespace f4m_14136e660 {
void* FUN_14136e660(void* value)
{
    return value;
}
}   // namespace f4m_14136e660

// @f4 0x14136e670
namespace f4m_14136e670 {
void* FUN_14136e670(void* value)
{
    return value;
}
}   // namespace f4m_14136e670

// @f4 0x14136e680
namespace f4m_14136e680 {
void* FUN_14136e680(void* value)
{
    return value;
}
}   // namespace f4m_14136e680

// @f4 0x14136e690
namespace f4m_14136e690 {
void* FUN_14136e690(void* value)
{
    return value;
}
}   // namespace f4m_14136e690

// @f4 0x14136e6a0
namespace f4m_14136e6a0 {
void* FUN_14136e6a0(void* value)
{
    return value;
}
}   // namespace f4m_14136e6a0

// @f4 0x14136e6b0
namespace f4m_14136e6b0 {
void* FUN_14136e6b0(void* value)
{
    return value;
}
}   // namespace f4m_14136e6b0

// @f4 0x14136e6c0
namespace f4m_14136e6c0 {
void* FUN_14136e6c0(void* value)
{
    return value;
}
}   // namespace f4m_14136e6c0

// @f4 0x14136e6d0
namespace f4m_14136e6d0 {
void* FUN_14136e6d0(void* value)
{
    return value;
}
}   // namespace f4m_14136e6d0

// @f4 0x14136e6e0
namespace f4m_14136e6e0 {
void* FUN_14136e6e0(void* value)
{
    return value;
}
}   // namespace f4m_14136e6e0

// @f4 0x14136e6f0
namespace f4m_14136e6f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e6f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e6f0

// @f4 0x14136e700
namespace f4m_14136e700 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e700(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e700

// @f4 0x14136e710
namespace f4m_14136e710 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e710(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e710

// @f4 0x14136e720
namespace f4m_14136e720 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e720(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e720

// @f4 0x14136e730
namespace f4m_14136e730 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e730(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e730

// @f4 0x14136e740
namespace f4m_14136e740 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e740(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e740

// @f4 0x14136e750
namespace f4m_14136e750 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e750(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e750

// @f4 0x14136e760
namespace f4m_14136e760 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e760(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e760

// @f4 0x14136e770
namespace f4m_14136e770 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e770(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e770

// @f4 0x14136e780
namespace f4m_14136e780 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e780(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e780

// @f4 0x14136e790
namespace f4m_14136e790 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e790(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e790

// @f4 0x14136e7a0
namespace f4m_14136e7a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e7a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7a0

// @f4 0x14136e7b0
namespace f4m_14136e7b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e7b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7b0

// @f4 0x14136e7c0
namespace f4m_14136e7c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e7c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7c0

// @f4 0x14136e7d0
namespace f4m_14136e7d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e7d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7d0

// @f4 0x14136e7e0
namespace f4m_14136e7e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e7e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7e0

// @f4 0x14136e7f0
namespace f4m_14136e7f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e7f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e7f0

// @f4 0x14136e800
namespace f4m_14136e800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e800(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e800

// @f4 0x14136e810
namespace f4m_14136e810 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e810(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e810

// @f4 0x14136e820
namespace f4m_14136e820 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e820(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e820

// @f4 0x14136e830
namespace f4m_14136e830 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e830(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e830

// @f4 0x14136e840
namespace f4m_14136e840 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e840(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e840

// @f4 0x14136e850
namespace f4m_14136e850 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e850(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e850

// @f4 0x14136e860
namespace f4m_14136e860 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e860(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e860

// @f4 0x14136e870
namespace f4m_14136e870 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e870(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e870

// @f4 0x14136e880
namespace f4m_14136e880 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14136e880(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14136e880

// @f4 0x14136e890
namespace f4m_14136e890 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91d28[];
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
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91d28), kCallable(a) {}
};

void* FUN_14136e890(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136e890

// @f4 0x14136e920
namespace f4m_14136e920 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* manager, int* state);
void* FUN_141b0e470(HeapManager* manager);
void* FUN_141b13f70(void* heap, uint32_t size, uint32_t alignment);

// std::_Func_impl<_Callable_obj<StoryEventArguments<Keyword, Location, Ref, Ref, UInt, UInt>>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&> vtable.
extern const void* DAT_142d91b68[];

// BSTThreadScrapSTLAllocator<void>: allocates from the thread's scrap heap.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}

    void* Allocate(uint32_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), size, 8);
    }
};

// The callable: the story event argument converters and their state.
struct StoryEventArguments {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    const void* unk18;
    const void* unk20;
    uint32_t unk28;

    StoryEventArguments(const StoryEventArguments& other)
        : unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10),
          unk14(other.unk14), unk18(other.unk18), unk20(other.unk20), unk28(other.unk28)
    {
    }
};

struct FuncBase {
    const void* const* vtable;

    FuncBase(const void* const* table) : vtable(table) {}
};

struct StoryEventFuncImpl : FuncBase {
    StoryEventArguments callee;
    ScrapAllocator allocator;

    StoryEventFuncImpl(const StoryEventArguments& value, const ScrapAllocator& alloc = ScrapAllocator())
        : FuncBase(DAT_142d91b68), callee(value), allocator(alloc)
    {
    }

    StoryEventFuncImpl* FUN_14136e920(void* where);
};

// _Copy: copies this function object into where, or into a new scrap-heap block when where is null.
StoryEventFuncImpl* StoryEventFuncImpl::FUN_14136e920(void* where)
{
    where = where ? where : ScrapAllocator().Allocate(sizeof(StoryEventFuncImpl));
    ::new (where) StoryEventFuncImpl(callee);
    return static_cast<StoryEventFuncImpl*>(where);
}
}   // namespace f4m_14136e920

// @f4 0x14136e9d0
namespace f4m_14136e9d0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91b28[];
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
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91b28), kCallable(a) {}
};

void* FUN_14136e9d0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136e9d0

// @f4 0x14136ea60
namespace f4m_14136ea60 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91f68[];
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
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91f68), kCallable(a) {}
};

void* FUN_14136ea60(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ea60

// @f4 0x14136eaf0
namespace f4m_14136eaf0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91f28[];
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
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91f28), kCallable(a) {}
};

void* FUN_14136eaf0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136eaf0

// @f4 0x14136eb90
namespace f4m_14136eb90 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91ba8[];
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
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91ba8), kCallable(a) {}
};

void* FUN_14136eb90(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136eb90

// @f4 0x14136ec30
namespace f4m_14136ec30 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91be8[];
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
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91be8), kCallable(a) {}
};

void* FUN_14136ec30(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ec30

// @f4 0x14136ecc0
namespace f4m_14136ecc0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91ca8[];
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
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91ca8), kCallable(a) {}
};

void* FUN_14136ecc0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ecc0

// @f4 0x14136ed50
namespace f4m_14136ed50 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91fa8[];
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
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91fa8), kCallable(a) {}
};

void* FUN_14136ed50(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ed50

// @f4 0x14136edf0
namespace f4m_14136edf0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91ea8[];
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
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91ea8), kCallable(a) {}
};

void* FUN_14136edf0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136edf0

// @f4 0x14136ee90
namespace f4m_14136ee90 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d92068[];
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
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d92068), kCallable(a) {}
};

void* FUN_14136ee90(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ee90

// @f4 0x14136ef30
namespace f4m_14136ef30 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91d68[];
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
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91d68), kCallable(a) {}
};

void* FUN_14136ef30(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136ef30

// @f4 0x14136efd0
namespace f4m_14136efd0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91fe8[];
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
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(DAT_142d91fe8), kCallable(a) {}
};

void* FUN_14136efd0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_14136efd0
