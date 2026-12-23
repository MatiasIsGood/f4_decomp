// src/f4staging/f4blk_141370000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14137f030
namespace f4m_14137f030 {
void FUN_1426f0960(char*);
void FUN_142701ac0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14137f030(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    FUN_1426f0960((arg0 + 0x20));
    FUN_142701ac0(arg0);
}
}   // namespace f4m_14137f030

// @f4 0x14137f070
namespace f4m_14137f070 {
// Body of GameScript::ObjectBindPolicy's destructor (called from the scalar deleting destructor in vtable slot 0 of
// ??_7ObjectBindPolicy@GameScript@@6B@); it tears down the members, then runs the BSScript::ObjectBindPolicy
// destructor.  src: RTTI

void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141382cf0(void* entry);

// Scatter table member whose entries are released through a callback.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* unk18;        // 18
    void* entries;      // 20

    void FUN_14137ad90(void (*release)(void*), bool freeEntries);
};

// Second scatter table member, destroyed out of line.
struct HandleTable {
    uint32_t unk00;
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* unk18;        // 18
    void* entries;      // 20

    void FUN_1400767c0();
};

// A BSTArray of plain elements.
struct PlainArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

namespace BSScript {
// The script VM's policy for binding script objects to game objects; its members are not modelled here.  src: RTTI
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

    uint8_t unk08[0x60];
};
}

// BSScript::ObjectBindPolicy's destructor body.
void FUN_1426e2180(BSScript::ObjectBindPolicy* policy);

namespace GameScript {
// The game's object bind policy.  src: RTTI
class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    ScatterTable unk68; // 68
    PlainArray unk90;   // 90
    void* unkA8;        // A8
    HandleTable unkB0;  // B0

    void FUN_14137f070();
};
}

void GameScript::ObjectBindPolicy::FUN_14137f070()
{
    unkB0.FUN_1400767c0();
    unk90.Destroy();
    unk68.FUN_14137ad90(FUN_141382cf0, true);
    FUN_1426e2180(this);
}
}   // namespace f4m_14137f070

// @f4 0x14137f0f0
namespace f4m_14137f0f0 {
extern "C" void FUN_14137f470(void* a, void* b);
extern "C" void FUN_14137e5a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14137f0f0 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_14137f0f0(Cls_14137f0f0* self)
{
    void* rdx = self->unk08;
    if (rdx != nullptr) {
        FUN_14137f470(&self->unk08, rdx);
    }
    void* rbx = self->unk00;
    if (rbx != nullptr) {
        FUN_14137e5a0(rbx);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
    }
}
}   // namespace f4m_14137f0f0

// @f4 0x14137f160
namespace f4m_14137f160 {
void FUN_14054a210(void* member);
extern char DAT_142d92988[];
extern char DAT_142d92248[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d92988, destroys the member at offset 0x18
// with FUN_14054a210, then restores the base vtable DAT_142d92248).
void FUN_14137f160(void** object)
{
    object[0] = DAT_142d92988;
    FUN_14054a210(reinterpret_cast<char*>(object) + 0x18);
    object[0] = DAT_142d92248;
}
}   // namespace f4m_14137f160

// @f4 0x14137f1c0
namespace f4m_14137f1c0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14137f1c0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14137f1c0 {
    RefCounted14137f1c0* object;

    SmartPointer14137f1c0* FUN_14137f1c0(const SmartPointer14137f1c0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14137f1c0* SmartPointer14137f1c0::FUN_14137f1c0(const SmartPointer14137f1c0& other)
{
    RefCounted14137f1c0* newObject = other.object;
    RefCounted14137f1c0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14137f1c0

// @f4 0x14137f430
namespace f4m_14137f430 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_14137f430(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14137f430

// @f4 0x14137f450
namespace f4m_14137f450 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_14137f450(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14137f450

// @f4 0x14137f470
namespace f4m_14137f470 {
extern void FUN_141b41e60(void* value);
extern void FUN_141b114b0(void* allocator);
extern void FUN_141b10fc0(BSTArrayBase* base);
extern void FUN_141b14580(void* allocator, void* allocation);
struct StringPairEntry { void* key; void* value; };
// src: reasoned name; destroys pair values and releases their owning allocation.
void DestroyAllocatedStringPairs(void* context, void* pairs)
{
    if (pairs) {
        char* state = static_cast<char*>(pairs);
        StringPairEntry* entry = *reinterpret_cast<StringPairEntry**>(state + 8);
        if (entry) {
            unsigned int count = *reinterpret_cast<unsigned int*>(state + 0x18);
            if (count) {
                unsigned __int64 remaining = count;
                do {
                    FUN_141b41e60(&entry->value);
                    ++entry;
                } while (--remaining);
            }
            FUN_141b114b0(pairs);
            *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
        }
        FUN_141b10fc0(reinterpret_cast<BSTArrayBase*>(state + 0x18));
        FUN_141b14580(*reinterpret_cast<void**>(state - 8), state - 8);
    }
}
}   // namespace f4m_14137f470

// @f4 0x14137f4f0
namespace f4m_14137f4f0 {
struct ObjectPool;

// Allocator instance used for the block and the lock word that guards it.
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14137e5a0(void* object);
void FUN_141b0f450(ObjectPool*,int32_t*);
void FUN_141b0f2e0(ObjectPool*,void*,uint32_t);

// Runs the finaliser and hands the block to the default allocator.
void FUN_14137f4f0(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_14137e5a0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);

    FUN_141b0f2e0((ObjectPool*)&DAT_1438cc980, object, false);
}
}   // namespace f4m_14137f4f0

// @f4 0x14137f570
namespace f4m_14137f570 {
// Stand-ins (Q5 flagged until include/ has the classes).
struct RefSub14137f570 {
    long f00;           // +0x00
    long f04;           // +0x04
};

class Adapter14137f570 {
public:
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    RefSub14137f570 s10; // +0x10
    void* unk18;        // +0x18
    void* f20;          // +0x20

    void FUN_14137f570(void* a2);
};

extern void FUN_1400244d0(RefSub14137f570*, int);
extern void FUN_1426f0fb0(void*, void*);
extern void FUN_141378220(Adapter14137f570*);
extern void FUN_1426f0960(void*);

void Adapter14137f570::FUN_14137f570(void* a2)
{
    RefSub14137f570* s = &s10;
    FUN_1400244d0(s, 0);
    FUN_1426f0fb0(&f20, a2);
    if (s) {
        long v = s->f04;
        long n = v - 1;
        if (n == 0) {
            s->f00 = n;
            _mm_mfence();
            _InterlockedCompareExchange(&s->f04, n, v);
        } else {
            _InterlockedDecrement(&s->f04);
        }
    }
    FUN_141378220(this);
    FUN_1426f0960(a2);
}
}   // namespace f4m_14137f570

// @f4 0x14137f5e0
namespace f4m_14137f5e0 {
struct NativeObject {
    uint8_t objectState[0x8c];
    uint16_t bindingCount;
};

struct ObjectHandlePolicy;
struct ScriptVm;
struct ScriptVisitor;
struct ScriptEvent;
struct EventArguments;
struct EventDispatchState;

struct HandlePolicyDispatch {
    void (*operations[7])();
    uint64_t (*GetHandle)(ObjectHandlePolicy* policy, uint32_t type, NativeObject* object);
};

struct ObjectHandlePolicy {
    const HandlePolicyDispatch* dispatch;
};

struct ScriptVmDispatch {
    void (*bindingOperations[43])();
    void (*DispatchEvent)(ScriptVm* vm, uint64_t handle, ScriptVisitor* sender,
                          const ScriptEvent* event, EventArguments* arguments,
                          EventDispatchState* state);
    void (*eventOperations[7])();
    ObjectHandlePolicy* (*GetHandlePolicy)(ScriptVm* vm);
};

struct ScriptVm {
    const ScriptVmDispatch* dispatch;
};

struct EventDispatchState {
    void* pendingCall;
};

struct ScriptVisitor {
    const void* dispatch;
    const ScriptEvent* event;
    ScriptVm* vm;
    EventArguments* arguments;
    EventDispatchState state;

    uint32_t FUN_14137f5e0(NativeObject* const& object);
};

uint32_t ScriptVisitor::FUN_14137f5e0(NativeObject* const& object) {
    if (object && object->bindingCount) {
        ObjectHandlePolicy* policy = vm->dispatch->GetHandlePolicy(vm);
        const uint64_t handle = policy->dispatch->GetHandle(policy, 0xa3, object);
        ScriptVm* runtime = vm;
        runtime->dispatch->DispatchEvent(runtime, handle, this, event, arguments, &state);
    }
    return 1;
}
}   // namespace f4m_14137f5e0

// @f4 0x14137f660
namespace f4m_14137f660 {
struct FixedString {
    const void* data;
};

struct CallbackPointer {
    void* object;
};

// Type record returned by a script object; its first word identifies the type.
struct ScriptTypeInfo {
    const void* id;
};

extern const void* DAT_1458e29a8;

struct ScriptObject {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual ScriptTypeInfo* GetTypeInfo();
};

// Converts game objects to script handles.
struct HandlePolicy {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandle(uint32_t type, const void* object);
};

// Base of a stored callable; slot 4 destroys it (freeing heap storage when asked).
struct FunctionImpl {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void DeleteThis(bool deallocate);
};

// Empty allocator object handed to the callable's storage.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}
};

extern const void* DAT_142d934b8[];

// The stored callable: it keeps the sending object.
struct ArgsImpl {
    const void* const* vtable;
    const void* capture;
    ScrapAllocator allocator;

    ArgsImpl(const void* owner, const ScrapAllocator& a = ScrapAllocator()) : vtable(DAT_142d934b8), capture(owner), allocator(a) {}
};

// Callable that fills a script argument array, with its small-object storage.
struct ScriptArgsFunction {
    const void* const* vtable;
    const void* capture;
    uint64_t unk10;
    FunctionImpl* impl;
};

struct VirtualMachine {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual bool DispatchMethodCall(uint64_t handle, const FixedString& objectName, const ScriptArgsFunction& arguments, const void* functionName, const CallbackPointer& callback);
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual HandlePolicy* GetObjectHandlePolicy();
};

struct ScriptEventSender {
    void* unk00;
    FixedString objectName;
    const ScriptArgsFunction* arguments;
    uint64_t unk18;
    VirtualMachine* vm;
    const void* functionName;
    CallbackPointer callback;

    uint32_t FUN_14137f660(ScriptObject* object);
};

// Sends the event to the script attached to object; typed objects get arguments built from this sender.
uint32_t ScriptEventSender::FUN_14137f660(ScriptObject* object) {
    ScriptObject* typed = 0;
    if (object && object->GetTypeInfo()->id == DAT_1458e29a8) typed = object;
    HandlePolicy* policy = vm->GetObjectHandlePolicy();
    uint64_t handle = policy->EmptyHandle();
    if (typed) {
        handle = policy->GetHandle(0xA5, object);
        if (handle != policy->EmptyHandle()) {
            ScriptArgsFunction builder;
            ::new (static_cast<void*>(&builder)) ArgsImpl(this);
            builder.impl = reinterpret_cast<FunctionImpl*>(&builder);
            vm->DispatchMethodCall(handle, objectName, builder, functionName, callback);
            if (builder.impl) builder.impl->DeleteThis(builder.impl != reinterpret_cast<FunctionImpl*>(&builder));
        }
    } else {
        handle = policy->GetHandle(0xA1, object);
        if (handle != policy->EmptyHandle()) vm->DispatchMethodCall(handle, objectName, *arguments, functionName, callback);
    }
    return 1;
}
}   // namespace f4m_14137f660

// @f4 0x14137f7b0
namespace f4m_14137f7b0 {
struct Type_145aa4278;

struct Type_145aa4278
{
	char pad00[0x25];
	unsigned char u25;
};

extern Type_145aa4278* DAT_145aa4278;

void FUN_14137f7b0()
{
	Type_145aa4278* v0 = DAT_145aa4278;
	DAT_145aa4278->u25 = 1;
}
}   // namespace f4m_14137f7b0

// @f4 0x14137f7c0
namespace f4m_14137f7c0 {
class BSStorage;

namespace GameScript
{
    class DelayFunctor
    {
    public:
        bool Save(BSStorage& arStorage) const;
    };
}

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// Stand-in for `anonymous namespace'::SaveDelayedFunctorsFunctor (BGSGameVM.cpp)
struct SaveDelayedFunctorsFunctor_14137f7c0
{
    bool bSuccess;
    BSStorage* pStorage;

    BSContainer::ForEachResult FUN_14137f7c0(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& arkFunctor);
};

// src: PC_PDB_2019 0x14137f7c0 (`anonymous namespace'::SaveDelayedFunctorsFunctor::operator())
BSContainer::ForEachResult SaveDelayedFunctorsFunctor_14137f7c0::FUN_14137f7c0(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& arkFunctor)
{
    bSuccess = bSuccess && arkFunctor->Save(*pStorage);
    return bSuccess ? BSContainer::FER_CONTINUE : BSContainer::FER_STOP;
}
}   // namespace f4m_14137f7c0

// @f4 0x14137f800
namespace f4m_14137f800 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes)
class BSFixedString
{
public:
    const char* QString() const;

    void* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into: its start, its size and the write position (names assumed).
    struct StreamBuffer
    {
        char* pBuffer;                 // 0x00
        unsigned __int64 uiSize;       // 0x08
        char* pPos;                    // 0x10

        // Writes a string: its length, then its characters.
        __forceinline void WriteString(const char* apString)
        {
            const unsigned int uiLength = apString ? static_cast<unsigned int>(strlen(apString)) : 0;
            *reinterpret_cast<unsigned int*>(pPos) = uiLength;
            pPos += sizeof(unsigned int);
            if (uiLength)
            {
                memcpy_s(pPos, pBuffer + uiSize - pPos, apString, uiLength);
                pPos += uiLength;
            }
        }
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

    // Writes a string: its length, then its characters (straight into the stream buffer when streaming). True when
    // it was written.
    __forceinline bool WriteString(const char* apString)
    {
        const unsigned int uiLength = apString ? static_cast<unsigned int>(strlen(apString)) : 0;
        if (UseStreamBuffer && upStreamBuffer)
        {
            if (PrepareStreamBuffer(uiLength + sizeof(unsigned int)) != BSStorageDefs::kSuccess)
                return false;
            upStreamBuffer->WriteString(apString);
            return true;
        }
        if (Write(uiLength) != BSStorageDefs::kSuccess)
            return false;
        if (uiLength && WriteBytes(uiLength, apString) != BSStorageDefs::kSuccess)
            return false;
        return true;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

namespace BSScript
{
    class ErrorLogger;
}

namespace
{
    // Saves the names of the user logs while every write succeeds.
    // src: PC_PDB_2019 (anonymous SaveUserLogFunctor)
    class SaveUserLogFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const BSFixedString& arName, const BSScript::ErrorLogger* apLogger);

        bool bSuccess;          // 0x00
        BSStorage* pStorage;    // 0x08
    };

    // src: PC_PDB_2019 0x14137f800
    BSContainer::ForEachResult SaveUserLogFunctor::operator()(const BSFixedString& arName, const BSScript::ErrorLogger* apLogger)
    {
        bSuccess = bSuccess && pStorage->WriteString(arName.QString());
        return bSuccess ? BSContainer::Continue : BSContainer::Stop;
    }
}
}   // namespace f4m_14137f800

// @f4 0x14137fa10
namespace f4m_14137fa10 {
struct Obj_14137fa10
{
    virtual void* Destroy(uint32_t flags);
};

int FUN_14137fa10(void* a, void* b, Obj_14137fa10* obj)
{
    if (obj)
        obj->Destroy(1);
    return 1;
}
}   // namespace f4m_14137fa10

// @f4 0x14137faa0
namespace f4m_14137faa0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class BSMemStorageHeapAllocator
{
};

class Base_FUN_141b58f10
{
public:
    ~Base_FUN_141b58f10() throw();
    virtual void Dummy0();

    char pad08[0x30 - 0x8];
    void* storage;                  // 0x30
};

inline void FreeMemory_14137faa0(void* memory) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

template <class Allocator>
class BSMemStorageAllocated : public Base_FUN_141b58f10
{
public:
    virtual ~BSMemStorageAllocated() throw()
    {
        FreeMemory_14137faa0(storage);
    }

    static void operator delete(void* memory)
    {
        FreeMemory_14137faa0(memory);
    }

    void* FUN_14137faa0(uint32_t flags);
};

template <class Allocator>
void* BSMemStorageAllocated<Allocator>::FUN_14137faa0(uint32_t flags)
{
    this->BSMemStorageAllocated<Allocator>::~BSMemStorageAllocated();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class BSMemStorageAllocated<BSMemStorageHeapAllocator>;
}   // namespace f4m_14137faa0

// @f4 0x14137fb40
namespace f4m_14137fb40 {
struct BSFixedString { void* data; ~BSFixedString(); };
struct Entry { void* key; BSFixedString name; };
void FUN_141b114b0(void*);
void FUN_141b10fc0(void*);
void FUN_141b14580(void*, void*);
struct EntryArray {
    void* vt; Entry* data; char pad[8]; unsigned int size;
    EntryArray* FUN_14137fb40(unsigned int flags);
};
EntryArray* EntryArray::FUN_14137fb40(unsigned int flags) {
    Entry* e = data;
    if (e) {
        unsigned int n = size;
        if (n) {
            unsigned __int64 count = n;
            BSFixedString* s = &e->name;
            do { s->~BSFixedString(); s = (BSFixedString*)((char*)s + sizeof(Entry)); } while (--count);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
    if (flags & 1) {
        void** block = (void**)this - 1;
        FUN_141b14580(*block, block);
    }
    return this;
}
}   // namespace f4m_14137fb40

// @f4 0x14137fbd0
namespace f4m_14137fbd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14137e0b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14137fbd0(void* apArg1, int apArg2)
{
    FUN_14137e0b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14137fbd0

// @f4 0x14137fc30
namespace f4m_14137fc30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTCommonMessageQueue;

template <class T> class BSTMessageQueue;

template <class T0, class T1> class BSTSmartPointer;

// src: RTTI (.?AV?$BSTMessageQueue@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (.?AV?$BSTCommonMessageQueue@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> : public BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTCommonMessageQueue() {}
};

// src: RTTI (slot 0 of BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>* object, unsigned int flags)
{
    object->BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>::~BSTCommonMessageQueue();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14137fc30

// @f4 0x14137fc80
namespace f4m_14137fc80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSScript {
    struct StatsEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStatsEvent@BSScript@@@@)
template <>
class BSTEventSink<BSScript::StatsEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSScript::StatsEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSScript::StatsEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSScript::StatsEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14137fc80

// @f4 0x14137fcd0
namespace f4m_14137fcd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESFormDeleteEvent;

// src: RTTI (BSTEventSink<TESFormDeleteEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14137fcd0(unsigned int flags);
};

template <>
void* BSTEventSink<TESFormDeleteEvent>::FUN_14137fcd0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fcd0

// @f4 0x14137fd20
namespace f4m_14137fd20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESFormIDRemapEvent;

// src: RTTI (BSTEventSink<TESFormIDRemapEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14137fd20(unsigned int flags);
};

template <>
void* BSTEventSink<TESFormIDRemapEvent>::FUN_14137fd20(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fd20

// @f4 0x14137fd70
namespace f4m_14137fd70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESInitScriptEvent;

// src: RTTI (BSTEventSink<TESInitScriptEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14137fd70(unsigned int flags);
};

template <>
void* BSTEventSink<TESInitScriptEvent>::FUN_14137fd70(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fd70

// @f4 0x14137fdc0
namespace f4m_14137fdc0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESResolveNPCTemplatesEvent;

// src: RTTI (BSTEventSink<TESResolveNPCTemplatesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14137fdc0(unsigned int flags);
};

template <>
void* BSTEventSink<TESResolveNPCTemplatesEvent>::FUN_14137fdc0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fdc0

// @f4 0x14137fe10
namespace f4m_14137fe10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TESUniqueIDChangeEvent;

// src: RTTI (BSTEventSink<TESUniqueIDChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_14137fe10(unsigned int flags);
};

template <>
void* BSTEventSink<TESUniqueIDChangeEvent>::FUN_14137fe10(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14137fe10

// @f4 0x14137fe60
namespace f4m_14137fe60 {
// vftable of BSTEventSink<InputEnableLayerDestroyedEvent>.  src: RTTI
extern const void* const DAT_142d925d8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for BSTEventSink<InputEnableLayerDestroyedEvent>.
struct EventSink14137fe60 {
    const void* const* vftable;

    EventSink14137fe60* FUN_14137fe60(uint32_t flags);
};

// src: RTTI - BSTEventSink<InputEnableLayerDestroyedEvent>, virtual function slot 0: scalar deleting destructor.
EventSink14137fe60* EventSink14137fe60::FUN_14137fe60(uint32_t flags)
{
    vftable = DAT_142d925d8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14137fe60

// @f4 0x14137feb0
namespace f4m_14137feb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTFreeList;

template <class T0, class T1> class BSTSmartPointer;

// src: RTTI (.?AV?$BSTFreeList@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTFreeList() {}
};

// src: RTTI (slot 0 of BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>* object, unsigned int flags)
{
    object->BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>::~BSTFreeList();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14137feb0

// @f4 0x14137ff00
namespace f4m_14137ff00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
    class DelayFunctor;
}

template <class T> class BSTMessageQueue;

template <class T0, class T1> class BSTSmartPointer;

// src: RTTI (.?AV?$BSTMessageQueue@V?$BSTSmartPointer@VDelayFunctor@GameScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@)
template <>
class BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>> {
public:
    virtual ~BSTMessageQueue() {}
};

// src: RTTI (slot 0 of BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>* object, unsigned int flags)
{
    object->BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>::~BSTMessageQueue();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14137ff00

// @f4 0x14137ff50
namespace f4m_14137ff50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14137e5a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14137ff50(void* apArg1, int apArg2)
{
    FUN_14137e5a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14137ff50

// @f4 0x14137ffb0
namespace f4m_14137ffb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14137ffb0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14137ffb0
