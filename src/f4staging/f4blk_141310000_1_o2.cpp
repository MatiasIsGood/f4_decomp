// src/f4staging/f4blk_141310000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141311050
namespace f4m_141311050 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SingleObjectRefrHandleArgument>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct SingleObjectRefrHandleArgumentFuncImpl
{
    virtual SingleObjectRefrHandleArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleObjectRefrHandleArgumentFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleObjectRefrHandleArgumentFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void SingleObjectRefrHandleArgumentFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141311050

// @f4 0x1413110b0
namespace f4m_1413110b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<TopicInfoEventArguments>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct TopicInfoEventArgumentsFuncImpl
{
    virtual TopicInfoEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual TopicInfoEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~TopicInfoEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void TopicInfoEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413110b0

// @f4 0x141311110
namespace f4m_141311110 {
extern "C" void FUN_14130c590(void* rcx, void* rdx, void* r8);

void FUN_141311110(void* rcx, void* rdx, void* r8) {
    void* r8_val = rdx;
    void* rdx_val = *(void**)((uint8_t*)rcx + 0x10);
    void* rcx_val = *(void**)((uint8_t*)rcx + 0x8);

    FUN_14130c590(rcx_val, rdx_val, r8_val);
}
}   // namespace f4m_141311110

// @f4 0x141311120
namespace f4m_141311120 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141309a60(void*);

void FUN_141311120(Object* apArg1)
{
    FUN_141309a60(&apArg1->m8);
}
}   // namespace f4m_141311120

// @f4 0x141311130
namespace f4m_141311130 {
// src: PDB 1.10.155
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_call

bool FUN_14130c930(void *arg0, void *arg1, void *arg2);

struct FuncImplStorage {
	void *unk0;
	void *infoArgs;
	void *fragmentArgs;
};

bool FUN_141311130(FuncImplStorage *func, void *args) {
	return FUN_14130c930(func->infoArgs, func->fragmentArgs, args);
}
}   // namespace f4m_141311130

// @f4 0x141311140
namespace f4m_141311140 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141308ed0(void*);

void FUN_141311140(Object* apArg1)
{
    FUN_141308ed0(&apArg1->m8);
}
}   // namespace f4m_141311140

// @f4 0x141311150
namespace f4m_141311150 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141309620(void*);

void FUN_141311150(Object* apArg1)
{
    FUN_141309620(&apArg1->m8);
}
}   // namespace f4m_141311150

// @f4 0x141311160
namespace f4m_141311160 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141309990(void*);

void FUN_141311160(Object* apArg1)
{
    FUN_141309990(&apArg1->m8);
}
}   // namespace f4m_141311160

// @f4 0x141311170
namespace f4m_141311170 {
extern "C" void FUN_14130c760(void* rcx, void* rdx, void* r8);

void FUN_141311170(void* rcx, void* rdx, void* r8) {
    void* r8_val = rdx;
    void* rdx_val = *(void**)((uint8_t*)rcx + 0x10);
    void* rcx_val = *(void**)((uint8_t*)rcx + 0x8);

    FUN_14130c760(rcx_val, rdx_val, r8_val);
}
}   // namespace f4m_141311170

// @f4 0x141311180
namespace f4m_141311180 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141309210(void*);

void FUN_141311180(Object* apArg1)
{
    FUN_141309210(&apArg1->m8);
}
}   // namespace f4m_141311180

// @f4 0x141311190
namespace f4m_141311190 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1413090f0(void*);

void FUN_141311190(Object* apArg1)
{
    FUN_1413090f0(&apArg1->m8);
}
}   // namespace f4m_141311190

// @f4 0x1413111a0
namespace f4m_1413111a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141309b10(void*);

void FUN_1413111a0(Object* apArg1)
{
    FUN_141309b10(&apArg1->m8);
}
}   // namespace f4m_1413111a0

// @f4 0x1413111b0
namespace f4m_1413111b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1413098e0(void*);

void FUN_1413111b0(Object* apArg1)
{
    FUN_1413098e0(&apArg1->m8);
}
}   // namespace f4m_1413111b0

// @f4 0x1413111c0
namespace f4m_1413111c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1413094d0(void*);

void FUN_1413111c0(Object* apArg1)
{
    FUN_1413094d0(&apArg1->m8);
}
}   // namespace f4m_1413111c0

// @f4 0x1413111d0
namespace f4m_1413111d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14130f740(void*);

void FUN_1413111d0(Object* apArg1)
{
    FUN_14130f740(&apArg1->m8);
}
}   // namespace f4m_1413111d0

// @f4 0x1413111e0
namespace f4m_1413111e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1412c59b0(void*);

void FUN_1413111e0(Object* apArg1)
{
    FUN_1412c59b0(&apArg1->m8);
}
}   // namespace f4m_1413111e0

// @f4 0x1413111f0
namespace f4m_1413111f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1412c58a0(void*);

void FUN_1413111f0(Object* apArg1)
{
    FUN_1412c58a0(&apArg1->m8);
}
}   // namespace f4m_1413111f0

// @f4 0x141311200
namespace f4m_141311200 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141308d90(void*);

void FUN_141311200(Object* apArg1)
{
    FUN_141308d90(&apArg1->m8);
}
}   // namespace f4m_141311200

// @f4 0x141311210
namespace f4m_141311210 {
void* FUN_141311210(void* value)
{
    return value;
}
}   // namespace f4m_141311210

// @f4 0x141311220
namespace f4m_141311220 {
void* FUN_141311220(void* value)
{
    return value;
}
}   // namespace f4m_141311220

// @f4 0x141311230
namespace f4m_141311230 {
void* FUN_141311230(void* value)
{
    return value;
}
}   // namespace f4m_141311230

// @f4 0x141311240
namespace f4m_141311240 {
void* FUN_141311240(void* value)
{
    return value;
}
}   // namespace f4m_141311240

// @f4 0x141311250
namespace f4m_141311250 {
void* FUN_141311250(void* value)
{
    return value;
}
}   // namespace f4m_141311250

// @f4 0x141311260
namespace f4m_141311260 {
void* FUN_141311260(void* value)
{
    return value;
}
}   // namespace f4m_141311260

// @f4 0x141311270
namespace f4m_141311270 {
void* FUN_141311270(void* value)
{
    return value;
}
}   // namespace f4m_141311270

// @f4 0x141311280
namespace f4m_141311280 {
void* FUN_141311280(void* value)
{
    return value;
}
}   // namespace f4m_141311280

// @f4 0x141311290
namespace f4m_141311290 {
void* FUN_141311290(void* value)
{
    return value;
}
}   // namespace f4m_141311290

// @f4 0x1413112a0
namespace f4m_1413112a0 {
void* FUN_1413112a0(void* value)
{
    return value;
}
}   // namespace f4m_1413112a0

// @f4 0x1413112b0
namespace f4m_1413112b0 {
void* FUN_1413112b0(void* value)
{
    return value;
}
}   // namespace f4m_1413112b0

// @f4 0x1413112c0
namespace f4m_1413112c0 {
void* FUN_1413112c0(void* value)
{
    return value;
}
}   // namespace f4m_1413112c0

// @f4 0x1413112d0
namespace f4m_1413112d0 {
void* FUN_1413112d0(void* value)
{
    return value;
}
}   // namespace f4m_1413112d0

// @f4 0x1413112e0
namespace f4m_1413112e0 {
void* FUN_1413112e0(void* value)
{
    return value;
}
}   // namespace f4m_1413112e0

// @f4 0x1413112f0
namespace f4m_1413112f0 {
void* FUN_1413112f0(void* value)
{
    return value;
}
}   // namespace f4m_1413112f0

// @f4 0x141311300
namespace f4m_141311300 {
void* FUN_141311300(void* value)
{
    return value;
}
}   // namespace f4m_141311300

// @f4 0x141311310
namespace f4m_141311310 {
void* FUN_141311310(void* value)
{
    return value;
}
}   // namespace f4m_141311310

// @f4 0x141311320
namespace f4m_141311320 {
void* FUN_141311320(void* value)
{
    return value;
}
}   // namespace f4m_141311320

// @f4 0x141311330
namespace f4m_141311330 {
void* FUN_141311330(void* value)
{
    return value;
}
}   // namespace f4m_141311330

// @f4 0x141311340
namespace f4m_141311340 {
void* FUN_141311340(void* value)
{
    return value;
}
}   // namespace f4m_141311340

// @f4 0x141311350
namespace f4m_141311350 {
void* FUN_141311350(void* value)
{
    return value;
}
}   // namespace f4m_141311350

// @f4 0x141311360
namespace f4m_141311360 {
void* FUN_141311360(void* value)
{
    return value;
}
}   // namespace f4m_141311360

// @f4 0x141311370
namespace f4m_141311370 {
void* FUN_141311370(void* value)
{
    return value;
}
}   // namespace f4m_141311370

// @f4 0x141311380
namespace f4m_141311380 {
void* FUN_141311380(void* value)
{
    return value;
}
}   // namespace f4m_141311380

// @f4 0x141311390
namespace f4m_141311390 {
void* FUN_141311390(void* value)
{
    return value;
}
}   // namespace f4m_141311390

// @f4 0x1413113a0
namespace f4m_1413113a0 {
void* FUN_1413113a0(void* value)
{
    return value;
}
}   // namespace f4m_1413113a0

// @f4 0x1413113b0
namespace f4m_1413113b0 {
void* FUN_1413113b0(void* value)
{
    return value;
}
}   // namespace f4m_1413113b0

// @f4 0x1413113c0
namespace f4m_1413113c0 {
void* FUN_1413113c0(void* value)
{
    return value;
}
}   // namespace f4m_1413113c0

// @f4 0x1413113d0
namespace f4m_1413113d0 {
void* FUN_1413113d0(void* value)
{
    return value;
}
}   // namespace f4m_1413113d0

// @f4 0x1413113e0
namespace f4m_1413113e0 {
void* FUN_1413113e0(void* value)
{
    return value;
}
}   // namespace f4m_1413113e0

// @f4 0x1413113f0
namespace f4m_1413113f0 {
void* FUN_1413113f0(void* value)
{
    return value;
}
}   // namespace f4m_1413113f0

// @f4 0x141311400
namespace f4m_141311400 {
void* FUN_141311400(void* value)
{
    return value;
}
}   // namespace f4m_141311400

// @f4 0x141311410
namespace f4m_141311410 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311410(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311410

// @f4 0x141311420
namespace f4m_141311420 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311420(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311420

// @f4 0x141311430
namespace f4m_141311430 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311430(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311430

// @f4 0x141311440
namespace f4m_141311440 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311440(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311440

// @f4 0x141311450
namespace f4m_141311450 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311450(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311450

// @f4 0x141311460
namespace f4m_141311460 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311460(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311460

// @f4 0x141311470
namespace f4m_141311470 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311470(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311470

// @f4 0x141311480
namespace f4m_141311480 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311480(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311480

// @f4 0x141311490
namespace f4m_141311490 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311490(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311490

// @f4 0x1413114a0
namespace f4m_1413114a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413114a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114a0

// @f4 0x1413114b0
namespace f4m_1413114b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413114b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114b0

// @f4 0x1413114c0
namespace f4m_1413114c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413114c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114c0

// @f4 0x1413114d0
namespace f4m_1413114d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413114d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114d0

// @f4 0x1413114e0
namespace f4m_1413114e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413114e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114e0

// @f4 0x1413114f0
namespace f4m_1413114f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413114f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114f0

// @f4 0x141311500
namespace f4m_141311500 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141311500(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141311500

// @f4 0x141311510
namespace f4m_141311510 {
class NiPointer {
public:
    bool FUN_141311510();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_141311510()
{
    return pointer == this;
}
}   // namespace f4m_141311510

// @f4 0x141311520
namespace f4m_141311520 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f158;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_099db766_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f158;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311520

// @f4 0x1413115a0
namespace f4m_1413115a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f418;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_10a9a02b0a42abae558918086ec73866>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_10a9a02b_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f418;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413115a0

// @f4 0x141311620
namespace f4m_141311620 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f258;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_443487bc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f258;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311620

// @f4 0x1413116a0
namespace f4m_1413116a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f118;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_44d85ecd_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f118;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413116a0

// @f4 0x141311720
namespace f4m_141311720 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f2d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_53c4cd4f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f2d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311720

// @f4 0x1413117a0
namespace f4m_1413117a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f398;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5b7ab3e59f7cb440b252086626e4a60d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_5b7ab3e5_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f398;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413117a0

// @f4 0x141311820
namespace f4m_141311820 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f318;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_672a9e28_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f318;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311820

// @f4 0x1413118a0
namespace f4m_1413118a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f218;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d293114f04ff81>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_74a5677d_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f218;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413118a0

// @f4 0x141311920
namespace f4m_141311920 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f1d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_79fdf6b8_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f1d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311920

// @f4 0x1413119a0
namespace f4m_1413119a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f4d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_837b3483dbbb15d73d817d68e2c44104>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_837b3483_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f4d8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413119a0

// @f4 0x141311a20
namespace f4m_141311a20 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f358;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c72710460c20a20e886a07d860aed384>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_c7271046_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f358;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141311a20

// @f4 0x141311aa0
namespace f4m_141311aa0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f298;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eaa26a7c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f298;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141311aa0

// @f4 0x141311ba0
namespace f4m_141311ba0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142d8f198;

extern "C" void FUN_141b0f450(void* pool, int* initState);
extern "C" void* FUN_141b0e470(void* pool);
extern "C" void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);
extern "C" void FUN_1412c5980(void* destination, const void* source);

struct ThreadScrapSTLAllocator_311ba0 {
    ThreadScrapSTLAllocator_311ba0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct SingleActorArgument {
    uint64_t actorHandle;
};

struct SingleActorArgumentFuncImpl {
    const void* vtable;
    SingleActorArgument callable;
    ThreadScrapSTLAllocator_311ba0 allocator;
    uint64_t pad28;
};

// src: PC_PDB_2019 0x141311ba0
SingleActorArgumentFuncImpl* FUN_141311ba0(SingleActorArgumentFuncImpl* self, void* _Where)
{
    ThreadScrapSTLAllocator_311ba0 allocator;
    SingleActorArgumentFuncImpl* result = static_cast<SingleActorArgumentFuncImpl*>(_Where);
    if (!result) {
        result = static_cast<SingleActorArgumentFuncImpl*>(allocator.allocate(sizeof(SingleActorArgumentFuncImpl)));
    }
    if (result) {
        result->vtable = &DAT_142d8f198;
        FUN_1412c5980(&result->callable, &self->callable);
    }
    return result;
}
}   // namespace f4m_141311ba0

// @f4 0x141311d90
namespace f4m_141311d90 {
// src: reasoned name

extern unsigned char DAT_14380c5b0[];

void* FUN_141311d90()
{
    return DAT_14380c5b0;
}
}   // namespace f4m_141311d90

// @f4 0x141311da0
namespace f4m_141311da0 {
// src: reasoned name

extern unsigned char DAT_14380c870[];

void* FUN_141311da0()
{
    return DAT_14380c870;
}
}   // namespace f4m_141311da0

// @f4 0x141311db0
namespace f4m_141311db0 {
// src: reasoned name

extern unsigned char DAT_14380c6b0[];

void* FUN_141311db0()
{
    return DAT_14380c6b0;
}
}   // namespace f4m_141311db0

// @f4 0x141311dc0
namespace f4m_141311dc0 {
// src: reasoned name

extern unsigned char DAT_14380c570[];

void* FUN_141311dc0()
{
    return DAT_14380c570;
}
}   // namespace f4m_141311dc0

// @f4 0x141311dd0
namespace f4m_141311dd0 {
// src: reasoned name

extern unsigned char DAT_14380c730[];

void* FUN_141311dd0()
{
    return DAT_14380c730;
}
}   // namespace f4m_141311dd0

// @f4 0x141311de0
namespace f4m_141311de0 {
// src: reasoned name

extern unsigned char DAT_14380c7f0[];

void* FUN_141311de0()
{
    return DAT_14380c7f0;
}
}   // namespace f4m_141311de0

// @f4 0x141311df0
namespace f4m_141311df0 {
// src: reasoned name

extern unsigned char DAT_14380c770[];

void* FUN_141311df0()
{
    return DAT_14380c770;
}
}   // namespace f4m_141311df0

// @f4 0x141311e00
namespace f4m_141311e00 {
// src: reasoned name

extern unsigned char DAT_14380c670[];

void* FUN_141311e00()
{
    return DAT_14380c670;
}
}   // namespace f4m_141311e00

// @f4 0x141311e10
namespace f4m_141311e10 {
// src: reasoned name

extern unsigned char DAT_14380c630[];

void* FUN_141311e10()
{
    return DAT_14380c630;
}
}   // namespace f4m_141311e10

// @f4 0x141311e20
namespace f4m_141311e20 {
// src: reasoned name

extern unsigned char DAT_14380c930[];

void* FUN_141311e20()
{
    return DAT_14380c930;
}
}   // namespace f4m_141311e20

// @f4 0x141311e30
namespace f4m_141311e30 {
// src: reasoned name

extern unsigned char DAT_14380c7b0[];

void* FUN_141311e30()
{
    return DAT_14380c7b0;
}
}   // namespace f4m_141311e30

// @f4 0x141311e40
namespace f4m_141311e40 {
// src: reasoned name

extern unsigned char DAT_14380c6f0[];

void* FUN_141311e40()
{
    return DAT_14380c6f0;
}
}   // namespace f4m_141311e40

// @f4 0x141311e50
namespace f4m_141311e50 {
// src: reasoned name

extern unsigned char DAT_14380c830[];

void* FUN_141311e50()
{
    return DAT_14380c830;
}
}   // namespace f4m_141311e50

// @f4 0x141311e60
namespace f4m_141311e60 {
// src: reasoned name

extern unsigned char DAT_14380c5f0[];

void* FUN_141311e60()
{
    return DAT_14380c5f0;
}
}   // namespace f4m_141311e60

// @f4 0x141311e70
namespace f4m_141311e70 {
// src: reasoned name

extern unsigned char DAT_14380c8b0[];

void* FUN_141311e70()
{
    return DAT_14380c8b0;
}
}   // namespace f4m_141311e70

// @f4 0x141311e80
namespace f4m_141311e80 {
// src: reasoned name

extern unsigned char DAT_14380c8f0[];

void* FUN_141311e80()
{
    return DAT_14380c8f0;
}
}   // namespace f4m_141311e80

// @f4 0x141311e90
namespace f4m_141311e90 {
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
void FUN_141311e90(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_141311e90

// @f4 0x141311ec0
namespace f4m_141311ec0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141311ec0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141311ec0

// @f4 0x141311f10
namespace f4m_141311f10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141311f10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141311f10

// @f4 0x141311f60
namespace f4m_141311f60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141311f60(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141311f60

// @f4 0x141311fb0
namespace f4m_141311fb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141311fb0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141311fb0
