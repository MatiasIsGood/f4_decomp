// src/f4staging/f4blk_142710000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142719060
namespace f4m_142719060 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bec8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142719060(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307bec8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142719060

// @f4 0x142719290
namespace f4m_142719290 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_142719290(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_142719290

// @f4 0x142719320
namespace f4m_142719320 {
extern void* DAT_14307bee0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142719320(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bee0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142719320

// @f4 0x142719360
namespace f4m_142719360 {
extern void* DAT_14307bec8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142719360(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bec8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142719360

// @f4 0x1427193e0
namespace f4m_1427193e0 {
extern void FUN_1426f0960(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_1427193e0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1426f0960(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_1427193e0

// @f4 0x142719470
namespace f4m_142719470 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142719470();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142719470()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142719470

// @f4 0x142719490
namespace f4m_142719490 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142719490();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142719490()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142719490

// @f4 0x1427194f0
namespace f4m_1427194f0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_abf18b61 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_abf18b61* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_abf18b61* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_abf18b61* CachedErrorMessageImpl_abf18b61::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427194f0

// @f4 0x142719560
namespace f4m_142719560 {
struct MemoryManager;
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* text;
    FixedString cachedText;

    CachedErrorMessage* FUN_142719560(uint32_t flags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(FixedString* string);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

CachedErrorMessage* CachedErrorMessage::FUN_142719560(uint32_t flags)
{
    FUN_141b41e60(&cachedText);
    FUN_14270a140(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142719560

// @f4 0x1427195d0
namespace f4m_1427195d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1427195d0(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427195d0

// @f4 0x1427196b0
namespace f4m_1427196b0 {
struct BSScript_Variable;  // BSScript::Variable

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_VariableArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_1427196b0

// @f4 0x1427196f0
namespace f4m_1427196f0 {
// Destructor run on one element of the array: releases whatever reference the
// element holds.  src: reasoned name (16-byte element, reference release)
void FUN_1426f0960(void* item);

// One element of the array; only its size is known here.
struct ArrayItem {
    uint64_t unk00;
    uint64_t unk08;
};

// An owning dynamic array: the heap block from BSTArrayHeapAllocator, the
// element count from BSTArrayBase.  src: reasoned name (layout from RTTI)
class ArrayHolder : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1427196f0(bool freeMemory);
};

// Destroys every element and, when asked, gives the block back to the heap.
void ArrayHolder::FUN_1427196f0(bool freeMemory)
{
    if (this->data != NULL) {
        if (this->size != 0) {
            ArrayItem* item = (ArrayItem*)this->data;
            uint64_t count = this->size;
            do {
                FUN_1426f0960(item);
                ++item;
            } while (--count != 0);
        }
        if (freeMemory) {
            this->Deallocate();
        }
        this->size = 0;
    }
}
}   // namespace f4m_1427196f0

// @f4 0x142719760
namespace f4m_142719760 {
void FUN_1426f0960(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void FUN_142719760(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_1426f0960(entry);
        ++entry;
    }
}
}   // namespace f4m_142719760

// @f4 0x1427197b0
namespace f4m_1427197b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
    Object6* m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    int m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(Object2*, void*);
void FUN_141b41ed0(void*, Object2*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_1427197b0(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    Object2* sub = (Object2*)&apArg1->m10;
    void* value8 = apArg1;
    {
        unsigned char tmp[1024];
        if ((void*)sub->m0 == (void*)DAT_1458d4170)
        {
            Object3* value4 = apArg1->m8;
            void* result3 = apArg1->m8->m0->vf15(apArg1->m8->m8->m0);
            FUN_1400431d0(tmp, 0x400, "Failed to read element data for element %u in array 0x%016llX from save", value4->m10->m0, result3);
            FUN_141b41e70(sub, tmp);
            value8 = value4;
        }
    }
    FUN_141b41ed0(apArg2, sub);
}
}   // namespace f4m_1427197b0

// @f4 0x142719870
namespace f4m_142719870 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
    Object5* m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object5
{
    int m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(Object2*, void*);
void FUN_141b41ed0(void*, Object2*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_142719870(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    Object2* sub = (Object2*)&apArg1->m10;
    void* value8 = apArg1;
    {
        unsigned char tmp[1024];
        if ((void*)sub->m0 == (void*)DAT_1458d4170)
        {
            Object3* value4 = apArg1->m8;
            void* result3 = apArg1->m8->m0->vf15(apArg1->m8->m8);
            FUN_1400431d0(tmp, 0x400, "Failed to write element %u on array 0x%016llX to save game", value4->m10->m0, result3);
            FUN_141b41e70(sub, tmp);
            value8 = value4;
        }
    }
    FUN_141b41ed0(apArg2, sub);
}
}   // namespace f4m_142719870

// @f4 0x142719930
namespace f4m_142719930 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_142719930(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_142719930(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_142719930

// @f4 0x142719970
namespace f4m_142719970 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307bef8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5407eb96d0a1b6dc937f3276f48c32>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5407eb_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_14307bef8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142719970

// @f4 0x1427199f0
namespace f4m_1427199f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2f5407eb...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda2f5407ebFuncImpl
{
    virtual Lambda2f5407ebFuncImpl* _Copy(void* where) = 0;
    virtual Lambda2f5407ebFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2f5407ebFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2f5407ebFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1427199f0

// @f4 0x142719a50
namespace f4m_142719a50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142718c80(void*);

void FUN_142719a50(Object* apArg1)
{
    FUN_142718c80(&apArg1->m8);
}
}   // namespace f4m_142719a50

// @f4 0x142719a60
namespace f4m_142719a60 {
// Returns the object it is handed unchanged.
void* FUN_142719a60(void* object)
{
    return object;
}
}   // namespace f4m_142719a60

// @f4 0x142719a70
namespace f4m_142719a70 {
struct Holder;

Holder* FUN_142719a70(Holder* self)
{
    return self;
}
}   // namespace f4m_142719a70

// @f4 0x142719a80
namespace f4m_142719a80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142719a80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142719a80

// @f4 0x142719a90
namespace f4m_142719a90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307bef8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5407eb96d0a1b6dc937f3276f48c32>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5407eb_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_14307bef8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142719a90

// @f4 0x142719b10
namespace f4m_142719b10 {
// src: reasoned name

extern unsigned char DAT_1438bde00[];

void* FUN_142719b10()
{
    return DAT_1438bde00;
}
}   // namespace f4m_142719b10

// @f4 0x142719b20
namespace f4m_142719b20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142719b20(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_142719b20

// @f4 0x142719bb0
namespace f4m_142719bb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142719bb0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142719bb0

// @f4 0x142719c50
namespace f4m_142719c50 {
extern "C" void* DAT_14307bf38;
extern "C" void FUN_141b4a410(void* self);
extern "C" void FUN_14271afb0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_1426fcdc0(void* self);

struct RefCounted_142719c50 {
    void** vtable;
    volatile long refCount;
};

struct StructTypeInfo_142719c50 {
    void* vtable;
    uint64_t unk08;
    RefCounted_142719c50* ref18;
    uint64_t unk20[4];
    uint64_t unk40;
};

extern "C" void FUN_142719c50(StructTypeInfo_142719c50* self)
{
    self->vtable = &DAT_14307bf38;
    FUN_141b4a410(reinterpret_cast<uint8_t*>(self) + 0x40);
    FUN_14271afb0(reinterpret_cast<uint8_t*>(self) + 0x20);
    RefCounted_142719c50* ref = *reinterpret_cast<RefCounted_142719c50**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(RefCounted_142719c50*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_1426fcdc0(self);
}
}   // namespace f4m_142719c50

// @f4 0x142719cb0
namespace f4m_142719cb0 {
namespace BSScript {
class StructTypeInfo;
class TypeInfo {
public:
    enum class RawType : uint32_t { kObject = 1, kStruct = 7 };
};

// src: RTTI and the modding community script type interface.
TypeInfo::RawType GetRawType(const StructTypeInfo*)
{
    return TypeInfo::RawType::kStruct;
}
}
}   // namespace f4m_142719cb0

// @f4 0x142719cc0
namespace f4m_142719cc0 {
struct Object142719cc0 {
    char pad00[0x18];
    void* child;       // 18
    char pad20[0x48];
    int32_t state;     // 68
    uint64_t FUN_142719cc0(void* unused, bool force);
};

uint64_t FUN_1426f3240(void* child);

uint64_t Object142719cc0::FUN_142719cc0(void* unused, bool force)
{
    if (state == 3 || !force) {
        void* c = child;
        if (c)
            return FUN_1426f3240(c);
    }
    return 0;
}
}   // namespace f4m_142719cc0

// @f4 0x142719cf0
namespace f4m_142719cf0 {
struct Object_142719cf0 {
    char pad00[0x40];
    char member[0x28];  // 40
    int32_t state;      // 68
};
bool FUN_14271b510(void* member, void* key, bool flag);

// False when not in state 3 and the flag is set; otherwise asks FUN_14271b510 for the member at +0x40.
bool FUN_142719cf0(Object_142719cf0* object, void* key, bool flag)
{
    if (object->state != 3 && flag) {
        return false;
    }
    return FUN_14271b510(object->member, key, flag);
}
}   // namespace f4m_142719cf0

// @f4 0x142719d10
namespace f4m_142719d10 {
// src: PC_PDB_2019 0x142719d10
// BSScript/BSScriptStructTypeInfo.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};
class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int uiIndex) const { return ((T*)this->data)[uiIndex]; }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;
    class IComplexType;

    // src: modding community (raw type values)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoneType,
            kObjectType,
            kStringType,
            kIntType,
            kFloatType,
            kBoolType,
            kVarType,
            kStructType
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = kNoneType;
        }

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: modding community (layout)
    class Variable
    {
    public:
        TypeInfo kVarType;
        union
        {
            int i;
            float f;
            bool b;
            void* p;
        } kValue;
    };

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        // src: modding community (layout)
        struct StructVar
        {
            Variable kInitialValue;
            TypeInfo kVarType;
            BSFixedString sDocString;
            unsigned int uiUserFlags;
            bool bConst;
        };
        enum LinkValidState
        {
            kLinkValidState_NotLinked,
            kLinkValidState_CurrentlyLinking,
            kLinkValidState_LinkedInvalid,
            kLinkValidState_LinkedValid
        };

        TypeInfo GetVariable(const BSFixedString& asName, bool abCheckValid) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

BSScript::TypeInfo BSScript::StructTypeInfo::GetVariable(const BSFixedString& asName, bool abCheckValid) const
{
    TypeInfo kResult;
    if (eLinkedValid == kLinkValidState_LinkedValid || !abCheckValid)
    {
        unsigned int uiIndex;
        if (VarNameIndexMap.GetValue(asName, uiIndex) && uiIndex < VariablesA.size)
            kResult = VariablesA[uiIndex].kVarType;
    }
    return kResult;
}
}   // namespace f4m_142719d10

// @f4 0x142719de0
namespace f4m_142719de0 {
// A bucket of the map: a 64-bit key, the index of the record it names, and the
// next bucket of the chain.  src: reasoned name
struct MapEntry
{
    uint64_t  m_uiKey;     // +0x00
    uint32_t  m_uiIndex;   // +0x08
    uint32_t  m_uiPad0c;
    MapEntry* m_pNext;     // +0x10
};

// The map header.  src: reasoned name
struct HashMap
{
    uint8_t   m_auGap00[0x20];
    void*     m_pArray;         // +0x20
    uint8_t   m_auGap28[0x08];
    uint32_t  m_uiArrayCount;   // +0x30
    uint8_t   m_auGap34[0x10];
    uint32_t  m_uiBucketCount;  // +0x44
    uint8_t   m_auGap48[0x08];
    MapEntry* m_pEnd;           // +0x50
    uint8_t   m_auGap58[0x08];
    MapEntry* m_pBuckets;       // +0x60
    uint32_t  m_uiState;        // +0x68
};

extern "C" void FUN_141b10830(uint32_t* pOut, uint64_t uiKey, uint32_t uiSeed);

// Walks one bucket chain and reports the matching bucket.  src: reasoned name
static __forceinline bool FindEntry(HashMap* self, uint32_t uiHash, const uint64_t* pKey,
                                    MapEntry** ppFound)
{
    MapEntry* pEntry = self->m_pBuckets;
    MapEntry* pMatch = 0;
    if (pEntry != 0)
    {
        pEntry += (self->m_uiBucketCount - 1) & uiHash;
        if (pEntry != 0 && pEntry->m_pNext != 0)
        {
            do
            {
                if (pEntry->m_uiKey == *pKey)
                {
                    pMatch = pEntry;
                    break;
                }
                pEntry = pEntry->m_pNext;
            } while (pEntry != 0 && pEntry != self->m_pEnd);
        }
    }

    bool bFound = pMatch != 0;
    if (bFound)
        *ppFound = pMatch;
    return bFound;
}

// One record of the array the map indexes into.  src: reasoned name
struct MapRecord
{
    uint64_t m_au000[4];    // +0x00
    uint32_t m_uiField20;   // +0x20
    uint32_t m_uiPad24;
};

// Looks the key up and returns the stride field of the record it names.
// src: reasoned name
uint32_t FUN_142719de0(HashMap* self, const uint64_t* pKey, bool bSkip)
{
    if (self->m_uiState == 3 || !bSkip)
    {
        uint32_t uiHash;
        FUN_141b10830(&uiHash, *pKey, 0);

        MapEntry* pFound = 0;
        if (FindEntry(self, uiHash, pKey, &pFound))
        {
            uint32_t uiIndex = pFound->m_uiIndex;
            if (uiIndex < self->m_uiArrayCount)
                return ((MapRecord*)self->m_pArray)[uiIndex].m_uiField20;
        }
    }

    return 0;
}
}   // namespace f4m_142719de0

// @f4 0x142719e90
namespace f4m_142719e90 {
// src: PC_PDB_2019 0x142719e90
// BSScript/BSScriptStructTypeInfo.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};
class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int uiIndex) const { return ((T*)this->data)[uiIndex]; }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;

    // src: modding community (layout)
    class TypeInfo
    {
    public:
        unsigned __int64 uiRawType;
    };

    // src: modding community (layout)
    class Variable
    {
    public:
        TypeInfo kVarType;
        union
        {
            int i;
            float f;
            bool b;
            void* p;
        } kValue;
    };

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        // src: modding community (layout)
        struct StructVar
        {
            Variable kInitialValue;
            TypeInfo kVarType;
            BSFixedString sDocString;
            unsigned int uiUserFlags;
            bool bConst;
        };
        enum LinkValidState
        {
            kLinkValidState_NotLinked,
            kLinkValidState_CurrentlyLinking,
            kLinkValidState_LinkedInvalid,
            kLinkValidState_LinkedValid
        };

        bool GetVariableIsConst(const BSFixedString& asName, bool abCheckValid) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

bool BSScript::StructTypeInfo::GetVariableIsConst(const BSFixedString& asName, bool abCheckValid) const
{
    if (eLinkedValid == kLinkValidState_LinkedValid || !abCheckValid)
    {
        unsigned int uiIndex;
        if (VarNameIndexMap.GetValue(asName, uiIndex) && uiIndex < VariablesA.size)
            return VariablesA[uiIndex].bConst;
    }
    return false;
}
}   // namespace f4m_142719e90

// @f4 0x142719f50
namespace f4m_142719f50 {
struct Entry_142719f50 {
    char pad00[0x24];
    bool flag;  // 24
    char pad25[3];
};
struct Object_142719f50 {
    char pad00[0x20];
    Entry_142719f50* entries;  // 20
    char pad28[8];
    uint32_t count;            // 30
    char pad34[0x34];
    int32_t state;             // 68
};

// The flag of entry index; false when out of range, or when "any" is set outside state 3.
bool FUN_142719f50(Object_142719f50* object, uint32_t index, bool any)
{
    if (object->state != 3 && any) {
        return false;
    }
    if (index < object->count) {
        return object->entries[index].flag;
    }
    return false;
}
}   // namespace f4m_142719f50

// @f4 0x142719f80
namespace f4m_142719f80 {
extern "C" int FUN_1426f3240(void* self, void* a, uint8_t b);
extern "C" int FUN_142719de0(void* self, void* a, uint8_t b);

struct Cls_142719f80 {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[0x48];
    int unk68;
};

extern "C" bool FUN_142719f80(Cls_142719f80* self, void* a, void* b, uint8_t c)
{
    int ebp = 0;
    if (self->unk68 != 3 && c != 0) {
        goto skip;
    }
    if (self->unk18 != nullptr) {
        ebp = FUN_1426f3240(self->unk18, b, c);
    }
skip:
    int eax = FUN_142719de0(self, a, c);
    return (ebp & eax) != 0;
}
}   // namespace f4m_142719f80
