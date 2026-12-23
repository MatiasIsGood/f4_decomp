// src/f4staging/f4blk_141380000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141384050
namespace f4m_141384050 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d934f8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_f3f42e8e_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d934f8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141384050

// @f4 0x1413840e0
namespace f4m_1413840e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_14137e5a0(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1413840e0(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        FUN_14137e5a0(arg1);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_1413840e0

// @f4 0x141384150
namespace f4m_141384150 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6d02d13e...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda6d02d13eFuncImpl
{
    virtual Lambda6d02d13eFuncImpl* _Copy(void* where) = 0;
    virtual Lambda6d02d13eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6d02d13eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda6d02d13eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141384150

// @f4 0x1413841b0
namespace f4m_1413841b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f3f42e8e...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaf3f42e8eFuncImpl
{
    virtual Lambdaf3f42e8eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf3f42e8eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf3f42e8eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaf3f42e8eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413841b0

// @f4 0x141384210
namespace f4m_141384210 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141378650(void*);

void FUN_141384210(Object* apArg1)
{
    FUN_141378650(&apArg1->m8);
}
}   // namespace f4m_141384210

// @f4 0x141384220
namespace f4m_141384220 {
char* FUN_141383a10(char*);
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141384220(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>(arg1);
    char* result3 = FUN_141383a10(value1);
    if (result3 != 0) {
        *reinterpret_cast<char**>(result3) = value2;
        if (value2 != 0) {
            FUN_1426ed160(value2);
        }
    }
    return 1;
}
}   // namespace f4m_141384220

// @f4 0x1413842b0
namespace f4m_1413842b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413842b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413842b0

// @f4 0x1413842c0
namespace f4m_1413842c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413842c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413842c0

// @f4 0x1413842d0
namespace f4m_1413842d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d934b8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6d02d13e57cb3dd99fefd56472403b09>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_6d02d13e_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d934b8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413842d0

// @f4 0x141384350
namespace f4m_141384350 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d934f8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_f3f42e8e_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d934f8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141384350

// @f4 0x1413843d0
namespace f4m_1413843d0 {
// src: reasoned name

extern unsigned char DAT_1438151b0[];

void* FUN_1413843d0()
{
    return DAT_1438151b0;
}
}   // namespace f4m_1413843d0

// @f4 0x1413843e0
namespace f4m_1413843e0 {
// src: reasoned name

extern unsigned char DAT_1438151f0[];

void* FUN_1413843e0()
{
    return DAT_1438151f0;
}
}   // namespace f4m_1413843e0

// @f4 0x1413843f0
namespace f4m_1413843f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1413843f0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1413843f0

// @f4 0x141384440
namespace f4m_141384440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_141384440(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_141384440

// @f4 0x1413844b0
namespace f4m_1413844b0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1413844b0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1413844b0

// @f4 0x141384520
namespace f4m_141384520 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141384520(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141384520

// @f4 0x141384570
namespace f4m_141384570 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141384570(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141384570

// @f4 0x1413846a0
namespace f4m_1413846a0 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void FUN_1413846a0(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_1413846a0

// @f4 0x141384750
namespace f4m_141384750 {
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
bool FUN_141384750(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141384750

// @f4 0x1413847a0
namespace f4m_1413847a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413847a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413847a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413847a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1413847a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1413847a0(void* context, Entry1413847a0** item)
{
    EntryManager1413847a0* manager = DAT_1458cd0a0;
    Entry1413847a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413847a0

// @f4 0x1413847f0
namespace f4m_1413847f0 {
struct Payload_1413847f0 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x08];
};

struct RefSubObject_1413847f0 {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

void FUN_140023870(uint32_t* key, Payload_1413847f0** out);

Payload_1413847f0* FUN_1413847f0(void* unused, void* unused2, uint8_t* source)
{
    uint32_t key = *(uint32_t*)(source + 0x38);
    Payload_1413847f0* payload = 0;
    FUN_140023870(&key, &payload);

    if (payload != 0) {
        RefSubObject_1413847f0* sub = (RefSubObject_1413847f0*)((uint8_t*)payload + 0x20);
        if ((_InterlockedDecrement(&sub->refCount) & 0x3ff) == 0) {
            sub->unk08();
        }
    }
    return payload;
}
}   // namespace f4m_1413847f0

// @f4 0x141384850
namespace f4m_141384850 {
namespace BSScript {
class IVirtualMachine;
}

class Actor;
class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};
class ActiveEffect
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    MagicTarget* pTarget;   // 0x58
};

namespace GameScript {

// src: STRING "GetTargetActor" (native function of the script class ActiveMagicEffect)
Actor* GetTargetActor(BSScript::IVirtualMachine*, unsigned int, ActiveEffect* apEffect)
{
    return apEffect->pTarget ? apEffect->pTarget->GetTargetAsActor() : 0;
}

}
}   // namespace f4m_141384850

// @f4 0x141384870
namespace f4m_141384870 {
// BSScript::Internal::CachedErrorMessageImpl<const char*> as it lies in memory: its constructor, the base's
// constructor and destructor and the cached string's routines are out of line, so they are called by address.
struct CachedErrorMessage
{
	void* m_vtable;
	const char* m_message;
	void* m_converted;
};

struct ProfileTarget
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06();
	virtual void* Query(unsigned int a_kind, void* a_name);
};

struct ProfileSource
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
	virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
	virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B();
	virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
	virtual void v30(); virtual void v31(); virtual void v32();
	virtual ProfileTarget* GetTarget();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B();
	virtual void TraceError(const CachedErrorMessage& a_message, unsigned int a_stack, int a_severity);

	void FUN_141384870(unsigned int a_stack, void* a_name);
};

extern void* DAT_1458d3308;
void* FUN_141374820(void* a_profiler);
void FUN_141343300(void* a_entry, void* a_target);
void FUN_14270a120(CachedErrorMessage* a_message);
void FUN_14270a140(CachedErrorMessage* a_message);
void FUN_141b41ca0(void** a_string);
void FUN_141b41e60(void** a_string);
extern void* DAT_142d8dce0[];

void ProfileSource::FUN_141384870(unsigned int a_stack, void* a_name)
{
	void* entry = FUN_141374820(DAT_1458d3308);
	if (entry) {
		FUN_141343300(entry, GetTarget()->Query(0xA3, a_name));
	} else {
		CachedErrorMessage message;
		FUN_14270a120(&message);
		message.m_vtable = DAT_142d8dce0;
		message.m_message = "Script profiling is disabled - profiling request ignored";
		FUN_141b41ca0(&message.m_converted);
		TraceError(message, a_stack, 1);
		FUN_141b41e60(&message.m_converted);
		FUN_14270a140(&message);
	}
}
}   // namespace f4m_141384870

// @f4 0x141384940
namespace f4m_141384940 {
// The object the virtual machine asks for the value.  src: reasoned name
struct ScriptValueHost;

struct ScriptValueHostVtable {
    unsigned char unused[0x38];
    void* (*GetValue)(ScriptValueHost* self, uint32_t kind, void* arg);   // 0x38
};

struct ScriptValueHost {
    ScriptValueHostVtable* vtable;   // 0x00
};

// The virtual machine object whose two virtual functions this call uses.
// src: reasoned name (BSScript::Internal::VirtualMachine)
struct VirtualMachine;

struct VirtualMachineVtable {
    unsigned char unused0[0x198];
    ScriptValueHost* (*GetValueHost)(VirtualMachine* self);               // 0x198
    unsigned char unused1[0x1e0 - 0x1a0];
    void (*ReportError)(VirtualMachine* self, void* error, uint32_t arg, uint32_t mode);  // 0x1e0
};

struct VirtualMachine {
    VirtualMachineVtable* vtable;    // 0x00
};

// The local error value handed to ReportError.  src: RTTI
// (BSScript::Internal::CachedErrorMessageImpl<const char*>)
struct CachedErrorMessage {
    void* vtable;                    // 0x00
    const char* message;             // 0x08
    void* text;                      // 0x10 (BSFixedString)
};

extern "C" void* DAT_1458d3308;      // the script system singleton
extern "C" void* DAT_142d8dce0[];    // CachedErrorMessageImpl<const char*> vtable

extern "C" void* FUN_141374820(void* apSystem);
extern "C" void FUN_141343680(void* apTarget, void* apValue);
extern "C" void FUN_14270a120(void* apError);
extern "C" void FUN_14270a140(void* apError);
extern "C" void FUN_141b41ca0(void* apString);
extern "C" void FUN_141b41e60(void* apString);

// Profiles the script request when profiling is enabled, otherwise reports
// that it is disabled.  src: reasoned name
void FUN_141384940(VirtualMachine* self, uint32_t arg, void* value)
{
    void* profiler = FUN_141374820(DAT_1458d3308);

    if (profiler) {
        ScriptValueHost* host = self->vtable->GetValueHost(self);
        FUN_141343680(profiler, host->vtable->GetValue(host, 0xa3, value));
    } else {
        CachedErrorMessage error;
        FUN_14270a120(&error);
        error.vtable = DAT_142d8dce0;
        error.message = "Script profiling is disabled - profiling request ignored";
        FUN_141b41ca0(&error.text);

        self->vtable->ReportError(self, &error, arg, 1);

        FUN_141b41e60(&error.text);
        FUN_14270a140(&error);
    }
}
}   // namespace f4m_141384940

// @f4 0x141384a10
namespace f4m_141384a10 {
// src: STRING "ActiveMagicEffect" (the script object type name it passes); reasoned name. It forwards the type id 0xA3 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_141384a10(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xA3, "ActiveMagicEffect");
}
}   // namespace f4m_141384a10

// @f4 0x141384a30
namespace f4m_141384a30 {
class ActiveEffect;
class Actor;
class EffectSetting;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d936b8;
extern void FUN_14270da50(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
    void (*nextMethod)();
    void (*setCallableFromTasklets)(PapyrusVM*, const char*, const char*, bool);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, size_t, bool) throw();

typedef Actor* (*ActorGetter)(PapyrusVM*, unsigned, ActiveEffect*);
typedef EffectSetting* (*EffectGetter)(PapyrusVM*, unsigned, ActiveEffect*);
extern void FUN_141384dd0(PapyrusVM*, unsigned, ActiveEffect*);
extern void FUN_141384870(PapyrusVM*, unsigned, ActiveEffect*);
extern void FUN_141384940(PapyrusVM*, unsigned, ActiveEffect*);
extern EffectSetting* FUN_141384de0(PapyrusVM*, unsigned, ActiveEffect*);
extern Actor* FUN_1413847f0(PapyrusVM*, unsigned, ActiveEffect*);
extern Actor* FUN_141384850(PapyrusVM*, unsigned, ActiveEffect*);
extern NativeFunctionBase* FUN_1413858d0(void*, const char*, const char*, EffectGetter, PapyrusVM**);
extern NativeFunctionBase* FUN_1413857f0(void*, const char*, const char*, ActorGetter, PapyrusVM**);

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    void restore() const { DAT_146a8c9c0 = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    unsigned char executionFlags[2];
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        FUN_14270da50(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
}

void FUN_141384a30(PapyrusVM** machine)
{
    typedef BSScript::NativeFunction0<ActiveEffect, void> Command;
    const char* object = "ActiveMagicEffect";
    MemoryContext registration(NativeRegistration);
    (*machine)->methods->bindNativeMethod(*machine, new Command("Dispel", object, FUN_141384dd0, DAT_142d936b8));
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413858d0(storage, "GetBaseObject", object, FUN_141384de0, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413857f0(storage, "GetCasterActor", object, FUN_1413847f0, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413857f0(storage, "GetTargetActor", object, FUN_141384850, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    (*machine)->methods->bindNativeMethod(*machine, new Command("StartObjectProfiling", object, FUN_141384870, DAT_142d936b8));
    (*machine)->methods->setCallableFromTasklets(*machine, object, "StartObjectProfiling", true);
    (*machine)->methods->bindNativeMethod(*machine, new Command("StopObjectProfiling", object, FUN_141384940, DAT_142d936b8));
    (*machine)->methods->setCallableFromTasklets(*machine, object, "StopObjectProfiling", true);
    registration.restore();
}
}   // namespace f4m_141384a30

// @f4 0x141384dd0
namespace f4m_141384dd0 {
class ActiveEffect { public: void Dispel(bool); };

void FUN_141384dd0(void*, void*, ActiveEffect* effect)
{
    effect->Dispel(false);
}
}   // namespace f4m_141384dd0

// @f4 0x141384de0
namespace f4m_141384de0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140c4eb80(void*, void*, void*);

void FUN_141384de0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140c4eb80(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141384de0

// @f4 0x141384e00
namespace f4m_141384e00 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141384e00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141384e00

// @f4 0x141384e80
namespace f4m_141384e80 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141384e80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141384e80

// @f4 0x141384f00
namespace f4m_141384f00 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141384f00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141384f00

// @f4 0x141384f90
namespace f4m_141384f90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141384f90(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141384f90

// @f4 0x141384fb0
namespace f4m_141384fb0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141384fb0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141384fb0
