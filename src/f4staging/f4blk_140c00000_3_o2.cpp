// src/f4staging/f4blk_140c00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <atomic>
#include <stdint.h>

// @f4 0x140c03000
namespace f4m_140c03000 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c03000(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace f4m_140c03000

// @f4 0x140c03260
namespace f4m_140c03260 {
struct FUN_140b298e0_Struct {
    void* unk00;
};

extern "C" FUN_140b298e0_Struct* FUN_140c03260(FUN_140b298e0_Struct* self, void** other)
{
    void* incoming = *other;
    *other = nullptr;
    void* current = self->unk00;
    if (incoming != current) {
        if (current != nullptr) {
            void** vtable = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(current, 1);
        }
        self->unk00 = incoming;
    }
    return self;
}
}   // namespace f4m_140c03260

// @f4 0x140c032a0
namespace f4m_140c032a0 {
// UIMessageQueue::AddMessage<nsWS_Caravan::MessageData>  // src: PDB 1.10.155

extern const unsigned char DAT_142c894f8[];

void FUN_1400244d0(BSSpinLock* lock, const char* formal);  // BSSpinLock::Lock  // src: PDB 1.10.155
void FUN_142050280(void* message, const void* menu, uint32_t type);  // UIMessage::SetMenuAndType  // src: PDB 1.10.155

struct UIMessage
{
    virtual ~UIMessage() {}
};

struct CaravanMessageData : UIMessage
{
};

struct MessageHolder
{
    CaravanMessageData* message;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union Buffer
    {
        CaravanMessageData* internal[64];
        void* pExternal;
    } buffer;
};

struct SmallMessageArray
{
    SmallArrayCore core;
    BSTArrayBase base;
};

struct SmallArrayFunctor
{
    const void* vftable;
    SmallMessageArray* allocator;
};

struct UIMessageQueue
{
    char instanceData[8];
    SmallMessageArray messages;
    BSSpinLock uiMessagesLock;
};

struct ScopedLock
{
    BSSpinLock* lock;
    ScopedLock(UIMessageQueue* queue) : lock(&queue->uiMessagesLock) {}
};

void FUN_140c032a0(UIMessageQueue* this_, const void* arMenu, uint32_t aeType, MessageHolder* aspMessage)
{
    ScopedLock guard(this_);
    FUN_1400244d0(guard.lock, nullptr);

    FUN_142050280(aspMessage->message, arMenu, aeType);

    CaravanMessageData* myPtr = aspMessage->message;
    SmallMessageArray* pMessages = &this_->messages;
    aspMessage->message = nullptr;

    uint32_t uiAllocSize = pMessages->core.uiAllocSize;

    SmallArrayFunctor arFunctor;
    arFunctor.vftable = DAT_142c894f8;
    arFunctor.allocator = pMessages;

    uint32_t index = pMessages->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor), uiAllocSize, 8);

    CaravanMessageData** buffer = pMessages->core.uiUsingInternalBuffer != 0
        ? pMessages->core.buffer.internal
        : static_cast<CaravanMessageData**>(pMessages->core.buffer.pExternal);

    CaravanMessageData** slot = buffer + index;
    if (slot != nullptr) {
        *slot = myPtr;
    } else if (myPtr != nullptr) {
        delete myPtr;
    }

    if (guard.lock != nullptr)
    {
        long lockCount = static_cast<long>(guard.lock->lockCount);
        if (lockCount - 1 == 0)
        {
            guard.lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&guard.lock->lockCount, 0, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&guard.lock->lockCount);
        }
    }
}
}   // namespace f4m_140c032a0

// @f4 0x140c03390
namespace f4m_140c03390 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x24];
	unsigned __int64 u40;
	char pad48[0x8];
	unsigned __int64 u50;
	unsigned int u58;
};

struct Object
{
	Result1* p0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d29e08[];
void FUN_141b0f450(void*, void*);
void FUN_1420502b0(Result1*);
void FUN_140c03e30(Result1*);

Object* FUN_140c03390(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x68, 0, false));
	if (r1)
	{
	FUN_1420502b0(r1);
	r1->pVtable = DAT_142d29e08;
	r1->u18 = 0;
	r1->u40 = 0;
	r1->u50 = 0;
	r1->u58 = 0;
	FUN_140c03e30(r1);
	apThis->p0 = r1;
	return apThis;
	}
	apThis->p0 = r1;
	return apThis;
}
}   // namespace f4m_140c03390

// @f4 0x140c03430
namespace f4m_140c03430 {
// Predicate applied to one array element; returns 1 on success.
extern int FUN_140c02750(void* context, int32_t* item);

// The game's dynamic array: heap allocator block followed by the base count.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // data @ 0x00, capacity @ 0x08
    BSTArrayBase base;                // size @ 0x10

    int32_t* begin() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data); }
    int32_t* end() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data) + base.size; }
};

// FUN_140c03430: walks the array until the predicate reports a failure.
int FUN_140c03430(ItemArray* items, void* context)
{
    int32_t* it = items->begin();
    int32_t* end = items->end();
    int result = 1;
    while (it != end && (result = FUN_140c02750(context, it)) == 1)
        ++it;
    return result;
}
}   // namespace f4m_140c03430

// @f4 0x140c034a0
namespace f4m_140c034a0 {
int FUN_140c02260(void* visitor, uint32_t* item);

struct ItemList_140c034a0
{
    uint32_t* data;             // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    uint32_t* begin() { return size == 0 ? 0 : data; }
    uint32_t* end() { return size == 0 ? 0 : data + size; }
};

int FUN_140c034a0(ItemList_140c034a0* list, void* visitor)
{
    uint32_t* it = list->begin();
    uint32_t* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_140c02260(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c034a0

// @f4 0x140c03510
namespace f4m_140c03510 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void FUN_140c03510(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::FUN_140c03510(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace f4m_140c03510

// @f4 0x140c03590
namespace f4m_140c03590 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void FUN_140c03590(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::FUN_140c03590(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace f4m_140c03590

// @f4 0x140c03610
namespace f4m_140c03610 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void FUN_140c03610(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::FUN_140c03610(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace f4m_140c03610

// @f4 0x140c03690
namespace f4m_140c03690 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void FUN_140c03690(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::FUN_140c03690(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace f4m_140c03690

// @f4 0x140c03710
namespace f4m_140c03710 {
// nsWS_Caravan::ForEachValidWorkshop<<lambda_68481d895b0608c25fd6435dd0ff3933> >  // src: PC_PDB_2019 0x140c03710

extern "C" unsigned DAT_1438cce04;
extern "C" unsigned __int64 DAT_1458dffb0;

struct RefCounted_3710
{
    void** vtable;
    long refCount;
};

struct Target_3710
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    RefCounted_3710 ref;
};

struct Manager_3710
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned handle;
    unsigned unk1c;
};

struct SmartPointer_3710
{
    Target_3710* m_pObject;
};

struct CallArgs_3710
{
    Manager_3710* manager;
    void** result;
    unsigned* state;
    void** argument;
    Target_3710** target;
};

struct ValueList_3710 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ValueListSpan_3710 : ValueList_3710
{
    bool empty() const { return size == 0; }
    unsigned* begin() const { return empty() ? 0 : (unsigned*)data; }
    unsigned* end() const { return empty() ? 0 : (unsigned*)data + size; }
};

struct LambdaArg_3710
{
    void* p;
};

extern "C" bool FUN_14000ab60(unsigned* handle, SmartPointer_3710* result);
extern "C" void* FUN_1401f5800(void* object);
extern "C" void* FUN_14040eff0(void* object);
extern "C" void* FUN_14037f0b0(void* value, void* table);
extern "C" bool FUN_1401f2ce0(Target_3710* target);
extern "C" ValueList_3710* FUN_1401f65e0();
extern "C" int FUN_140c02260(CallArgs_3710* args, unsigned* value);

void FUN_140c03710(Manager_3710* manager, LambdaArg_3710 argument)
{
    unsigned state = DAT_1438cce04;
    SmartPointer_3710 spscriptNPCRef;
    spscriptNPCRef.m_pObject = nullptr;
    FUN_14000ab60(&manager->handle, &spscriptNPCRef);
    Target_3710* target = spscriptNPCRef.m_pObject;

    void* intermediate = nullptr;
    if (target != nullptr)
    {
        intermediate = FUN_1401f5800(target);
    }
    else
    {
        intermediate = nullptr;
    }

    void* result = nullptr;
    if (intermediate != nullptr && FUN_14040eff0(intermediate) != nullptr)
    {
        result = FUN_14037f0b0(FUN_14040eff0(intermediate), (void*)DAT_1458dffb0);
    }

    CallArgs_3710 args;
    args.manager = manager;
    args.result = &result;
    args.state = &state;
    args.argument = &argument.p;
    args.target = &spscriptNPCRef.m_pObject;

    if (FUN_1401f2ce0(spscriptNPCRef.m_pObject))
    {
        state = manager->handle;
    }

    ValueListSpan_3710* list = (ValueListSpan_3710*)FUN_1401f65e0();
    unsigned* it = list->begin();
    unsigned* endIt = list->end();
    while (it != endIt)
    {
        if (FUN_140c02260(&args, it) != 1)
        {
            break;
        }
        ++it;
    }

    if (spscriptNPCRef.m_pObject != nullptr)
    {
        RefCounted_3710* refObject = &spscriptNPCRef.m_pObject->ref;
        if ((_InterlockedDecrement(&refObject->refCount) & 0x3ff) == 0)
        {
            ((void (__fastcall *)(RefCounted_3710*))refObject->vtable[1])(refObject);
        }
    }
}
}   // namespace f4m_140c03710

// @f4 0x140c039e0
namespace f4m_140c039e0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140c03f60(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the Workshop_CaravanMenu creator with the UI, creating the UI on first use.  src: STRING "Workshop_CaravanMenu"
Registration* FUN_140c039e0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "Workshop_CaravanMenu", FUN_140c03f60, argument);
    return registration;
}
}   // namespace f4m_140c039e0

// @f4 0x140c03aa0
namespace f4m_140c03aa0 {
void FUN_140c03e30(char*);
void FUN_1420502b0(char*);
extern char DAT_142d29e08[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c03aa0(char* arg0)
{
    FUN_1420502b0(arg0);
    *reinterpret_cast<char**>(arg0) = DAT_142d29e08;
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x40)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x50)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x58)) = 0;
    FUN_140c03e30(arg0);
    return arg0;
}
}   // namespace f4m_140c03aa0

// @f4 0x140c03b20
namespace f4m_140c03b20 {
void FUN_1420f16d0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c03b20(char* arg0)
{
    FUN_1420f16d0((arg0 + 0x2C0));
    FUN_1420f16d0((arg0 + 0x210));
    FUN_1420f16d0((arg0 + 0x160));
    FUN_1420f16d0((arg0 + 0xB0));
    FUN_1420f16d0(arg0);
}
}   // namespace f4m_140c03b20

// @f4 0x140c03b70
namespace f4m_140c03b70 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" void FUN_142050260(void* self);
extern "C" uint8_t DAT_1438cce00[];
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint8_t DAT_142c9c110[];

struct Cls_140c03b70 {
    void* vftable;
    uint8_t unk08[0x38];
    void* unk40;
    uint8_t unk48[8];
    void* unk50;
};

struct RefCounted_140c03b70 {
    void** vtbl;
    volatile long refCount;
};

extern "C" void FUN_140c03b70(Cls_140c03b70* self)
{
    void* ptr = self->unk50;
    if (ptr != nullptr) {
        if (*reinterpret_cast<uint32_t*>(DAT_1438cce00) != 2U) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, ptr, false);
        self->unk50 = nullptr;
    }
    RefCounted_140c03b70* rc = static_cast<RefCounted_140c03b70*>(self->unk40);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vftable = DAT_142c9c110;
    FUN_142050260(self);
}
}   // namespace f4m_140c03b70

// @f4 0x140c03c00
namespace f4m_140c03c00 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140c03c00(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140c03c00(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140c03c00

// @f4 0x140c03cd0
namespace f4m_140c03cd0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0xb0];
};

struct Member210
{
	char data[0xb0];
};

struct Member2c0
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
	Member210 k210;
	Member2c0 k2c0;
};
void FUN_1420f16d0(void* apThis);

Object* FUN_140c03cd0(Object* apThis, unsigned int auiFlags)
{
	FUN_1420f16d0(&apThis->k2c0);
	FUN_1420f16d0(&apThis->k210);
	FUN_1420f16d0(&apThis->k160);
	FUN_1420f16d0(&apThis->kb0);
	FUN_1420f16d0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140c03cd0

// @f4 0x140c03d60
namespace f4m_140c03d60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace nsWS_Caravan {
    class MessageData;
}

void FUN_140c03b70(nsWS_Caravan::MessageData* object);  // nsWS_Caravan::MessageData's destructor

// src: RTTI (slot 0 of nsWS_Caravan::MessageData's vtable, .?AVMessageData@nsWS_Caravan@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsWS_Caravan::MessageData* object, unsigned int flags)
{
    FUN_140c03b70(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c03d60

// @f4 0x140c03dc0
namespace f4m_140c03dc0 {
struct Object;
class Type_146577eb0;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	Membere0_Object ke0;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type_146577eb0* DAT_146577eb0;
extern void* DAT_142d29e58[];
extern void* DAT_142d29f08[];
unsigned __int64 FUN_140a508c0();
void FUN_140ae2030(unsigned __int64);
void FUN_140c03b70(void*);
void FUN_140b325a0(Object*);

Object* FUN_140c03dc0(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142d29e58;
	apThis->pVtable10 = DAT_142d29f08;
	unsigned __int64 r0 = FUN_140a508c0();
	FUN_140ae2030(r0);
	FUN_140c03b70(&apThis->ke0);
	FUN_140b325a0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_140c03dc0

// @f4 0x140c03e30
namespace f4m_140c03e30 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);
class DispatchInterface140c03e30_50 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint32_t DAT_1438cce04;
extern unsigned char DAT_142c4bb83[];

uint64_t FUN_140c03e30(uint64_t arg1)
{
    const uint32_t value1 = DAT_1438cce04;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_140044040((arg1 + 0x50), reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (value7 == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x100;
        return callResult1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    const uint32_t atomicValue9 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue9 != 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x100;
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface140c03e30_50*>(value7)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x100;
    return callResult2;
}
}   // namespace f4m_140c03e30

// @f4 0x140c03ea0
namespace f4m_140c03ea0 {
extern "C" void FUN_140044040(void* self, void* str, uint32_t flags);
extern "C" uint8_t DAT_142c4bb83[];

struct Cls_140c03ea0 {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[0x1c];
    void* unk38;
    void* unk40;
    uint32_t unk48;
    uint8_t unk4c[0x14];
    uint8_t unk60;
    uint8_t unk61;
    uint8_t unk62;
    uint8_t unk63;
    uint8_t unk64;
};

struct RefCounted_140c03ea0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140c03ea0(Cls_140c03ea0* self, Cls_140c03ea0* other)
{
    self->unk18 = other->unk18;
    uint8_t* dst = reinterpret_cast<uint8_t*>(self) + 0x50;
    *reinterpret_cast<void**>(dst - 0x30) = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x20);
    *reinterpret_cast<void**>(dst - 0x28) = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x28);
    *reinterpret_cast<void**>(dst - 0x20) = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x30);
    void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x50);
    void* rdx = DAT_142c4bb83;
    if (rax != nullptr) {
        rdx = rax;
    }
    FUN_140044040(dst, rdx, 0);
    void* rax2 = other->unk40;
    void* rcx = self->unk40;
    if (rax2 != rcx) {
        if (rax2 != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_140c03ea0*>(rax2)->refCount);
        }
        self->unk40 = rax2;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140c03ea0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk48 = other->unk48;
    self->unk38 = other->unk38;
    self->unk60 = other->unk60;
    self->unk61 = other->unk61;
    self->unk62 = other->unk62;
    self->unk63 = other->unk63;
    self->unk64 = other->unk64;
}
}   // namespace f4m_140c03ea0

// @f4 0x140c03fe0
namespace f4m_140c03fe0 {
void FUN_140c01dd0(void* apThis);

void* FUN_140c03fe0(void* apThis)
{
	FUN_140c01dd0(apThis);
	return apThis;
}
}   // namespace f4m_140c03fe0
