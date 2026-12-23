// src/f4staging/f4blk_1413f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1413f0050
namespace f4m_1413f0050 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_1413f0050(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1413f0050

// @f4 0x1413f00d0
namespace f4m_1413f00d0 {
struct PoolBlock_1413f00d0
{
    void* items[32];
    PoolBlock_1413f00d0* next;
};

struct BlockPool_1413f00d0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1413f00d0** tailLink;
    PoolBlock_1413f00d0* current;
    PoolBlock_1413f00d0* freeList;
    void** cursor;
    PoolBlock_1413f00d0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_1413f00d0* pool, size_t size);

void** FUN_1413f00d0(BlockPool_1413f00d0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1413f00d0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1413f00d0*)FUN_141b138a0(pool, sizeof(PoolBlock_1413f00d0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1413f00d0

// @f4 0x1413f0170
namespace f4m_1413f0170 {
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
Cursor* FUN_1413f0170(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1413f0170

// @f4 0x1413f0220
namespace f4m_1413f0220 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 42 as "Furniture".  src: STRING "Furniture"
void FUN_1413f0220(Holder* holder)
{
    holder->sink->Report(42, "Furniture");
}
}   // namespace f4m_1413f0220

// @f4 0x1413f0390
namespace f4m_1413f0390 {
struct Record_1413f0390
{
    unsigned char unknown[0x180];
    unsigned __int64 value;
};

unsigned __int64 FUN_1413f0390(void*, void*, const Record_1413f0390* self)
{
    return self->value;
}
}   // namespace f4m_1413f0390

// @f4 0x1413f05d0
namespace f4m_1413f05d0 {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData_1413f05d0 {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData_1413f05d0* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx_1413f05d0 : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void FUN_1426e3bc0(void* manager, Owner* owner, void* item);

void FUN_1413f05d0(Owner* owner, void* key, Container* container, RegistryEx_1413f05d0* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            FUN_1426e3bc0(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace f4m_1413f05d0

// @f4 0x1413f0790
namespace f4m_1413f0790 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f0790(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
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
}   // namespace f4m_1413f0790

// @f4 0x1413f0890
namespace f4m_1413f0890 {
struct ScriptObjectRef_1413f0890 {
    void* obj;
};

struct HandlePolicy_1413f0890 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413f0890* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413f0890* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413f0890(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2a)
void* UnpackScriptForm_1413f0890(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413f0890(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x2au, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x2au, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413f0890

// @f4 0x1413f0950
namespace f4m_1413f0950 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413f0950(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413f0950

// @f4 0x1413f0960
namespace f4m_1413f0960 {
class NiObject {
public:
    bool FUN_1413f0960();

    void* vtable;
};

bool NiObject::FUN_1413f0960()
{
    return vtable != 0;
}
}   // namespace f4m_1413f0960

// @f4 0x1413f0970
namespace f4m_1413f0970 {
class TESForm;
class TESFurniture;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413f07f0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESFurniture, TESForm*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f07f0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESFurniture, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f0970

// @f4 0x1413f09d0
namespace f4m_1413f09d0 {
struct Variable;
struct Object;
struct TypeInfo;

int FUN_1404de1a0(const Variable* value);
Object** FUN_1426ef0f0(Variable* value);
TypeInfo* FUN_1426ec110(Object* object);

struct TypeRegistry
{
    virtual ~TypeRegistry();
    virtual bool IsType(uint32_t typeId, TypeInfo* info);
};

extern TypeRegistry* DAT_14671e578;

// True when the value holds an object (raw type 1).
inline bool IsObject(const Variable* value)
{
    bool result = false;
    if (&value)
        result = FUN_1404de1a0(value) == 1;
    return result;
}

// True when the value holds a non-null object whose type the registry
// accepts as type 0x2a.
bool FUN_1413f09d0(Variable* value)
{
    if (IsObject(value))
    {
        Object* object = *FUN_1426ef0f0(value);
        if (object && DAT_14671e578->IsType(0x2a, FUN_1426ec110(object)))
            return true;
    }
    return false;
}
}   // namespace f4m_1413f09d0

// @f4 0x1413f0a40
namespace f4m_1413f0a40 {
// The engine's fixed string (only its destructor is needed here).  src: reasoned name
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

// The flag word with the error bit.  src: reasoned name
struct ErrorFlags
{
    uint32_t m_uiUnk00  : 6;
    uint32_t m_bError   : 1;   // bit 6
    uint32_t m_uiUnk07  : 25;
};

// The object whose value is set or reported.  src: reasoned name
struct ValueObject
{
    uint8_t m_auUnk000[0x10];
    ErrorFlags m_kFlags;        // 0x10
    uint8_t m_auUnk014[0x1c];
    float m_fValue;             // 0x30
};

// Base cached-error-message constructor and destructor.  src: reasoned name
extern "C" void FUN_14270a120(void* pMessage);
extern "C" void FUN_14270a140(void* pMessage);
extern "C" void FUN_141b41ca0(void* pString);

// The CachedErrorMessageImpl<const char*> vtable and its message text.  src: reasoned name
extern "C" void* DAT_142d8dce0[];
extern "C" uint8_t DAT_142da4f18[];

// Reports one error through the object's error virtual.  src: reasoned name
typedef void (*ReportErrorFn)(void* pThis, void* pMessage, uint32_t uiId, uint32_t uiSeverity);

inline bool HasError(const ValueObject* pValue)
{
    return pValue->m_kFlags.m_bError;
}

void FUN_1413f0a40(void* pThis, uint32_t uiId, ValueObject* pValue, float fValue)
{
    if (!HasError(pValue))
    {
        pValue->m_fValue = fValue;
        return;
    }

    uint8_t kError[0x18];
    FUN_14270a120(kError);
    *(void**)kError = (void*)DAT_142d8dce0;
    *(void**)(kError + 8) = (void*)DAT_142da4f18;
    BSFixedString* pString = (BSFixedString*)(kError + 0x10);
    FUN_141b41ca0(pString);

    (*(ReportErrorFn*)((char*)*(void***)pThis + 0x1e0))(pThis, kError, uiId, 2);

    pString->~BSFixedString();
    FUN_14270a140(kError);
}
}   // namespace f4m_1413f0a40

// @f4 0x1413f0ae0
namespace f4m_1413f0ae0 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 11 as "GlobalVariable".  src: STRING "GlobalVariable"
void FUN_1413f0ae0(Holder* holder)
{
    holder->sink->Report(11, "GlobalVariable");
}
}   // namespace f4m_1413f0ae0

// @f4 0x1413f0cf0
namespace f4m_1413f0cf0 {
struct Record_1413f0cf0
{
    unsigned char unknown[0x30];
    float value;
};

float FUN_1413f0cf0(void*, void*, const Record_1413f0cf0* self)
{
    return self->value;
}
}   // namespace f4m_1413f0cf0

// @f4 0x1413f0d00
namespace f4m_1413f0d00 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da4f68[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413f0d00(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da4f68;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413f0d00

// @f4 0x1413f0d80
namespace f4m_1413f0d80 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context


struct ScopedMemoryContext_1413f0d80
{
    explicit ScopedMemoryContext_1413f0d80(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1413f0d80() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class TESGlobal;

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (0 = none, 3 = int, 4 = float, 5 = bool).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is FUN_14270da50.
    class NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~NativeFunctionBase_FUN_14270da50();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };


    // src: RTTI (vtable ??_7?$NativeFunction1@VObject@BSScript@@XMI@BSScript@@6B@)
    template <class Base, class R, class A1>
    class NativeFunction1 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunction1(const char* name, const char* className, void* function);
        virtual ~NativeFunction1();

        void* callback;              // 0x50
    };
}

template <>
BSScript::NativeFunction1<TESGlobal, void, float>::NativeFunction1(const char* name, const char* className, void* function)
    : NativeFunctionBase_FUN_14270da50(name, className, false, 1), callback(function)
{
    ScopedMemoryContext_1413f0d80 context(0x12);
    TypeInfo* ret = &returnType;
    *ret = TypeInfo(0);
    for (uint32_t i = 0; i < 1; ++i)
        parameters[i].type = TypeInfo(4);
}
}   // namespace f4m_1413f0d80

// @f4 0x1413f0e40
namespace f4m_1413f0e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f0e40(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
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
}   // namespace f4m_1413f0e40

// @f4 0x1413f0ea0
namespace f4m_1413f0ea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f0ea0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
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
}   // namespace f4m_1413f0ea0

// @f4 0x1413f0fc0
namespace f4m_1413f0fc0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413f0fc0: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void FUN_1426f0fb0(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void FUN_1426f0960(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; FUN_1426f0fb0(this, &source); }
    ~Variable() { FUN_1426f0960(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void FUN_142bd23c0();            // its destructor, run at exit
int FUN_142936bcc(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        FUN_142936bcc(FUN_142bd23c0);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* FUN_1413f10a0(ItemSource* source, void* context);

bool FUN_1413f0fc0(ItemSource* source, ItemCallback callback, float extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1413f10a0(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413f0fc0
