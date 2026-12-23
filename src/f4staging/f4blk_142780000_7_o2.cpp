// src/f4staging/f4blk_142780000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <utility>

// @f4 0x1427870c0
namespace f4m_1427870c0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14277bba0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427870c0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14277bba0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427870c0

// @f4 0x1427872a0
namespace f4m_1427872a0 {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_1430808a8;
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_142b57d10();
int FUN_142936bcc(void (*function)());
void FUN_141b41e70(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, FixedString* source);
void FUN_14270ac20(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* FUN_1427872a0(MessageObject* cached, FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (cached->message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FUN_14270ac20(cached->holder->context->sink, &DAT_1430808a8, 2, buffer, 1024);
        FUN_141b41e70(&cached->message, buffer);
    }
    return FUN_141b41ed0(result, &cached->message);
}
}   // namespace f4m_1427872a0

// @f4 0x1427873f0
namespace f4m_1427873f0 {
bool FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

namespace BSScript
{
    class ObjectTypeInfo;

    struct TypeInfo
    {
        union
        {
            int eRawType;
            ObjectTypeInfo* pComplexTypeInfo;
        } uData;

        TypeInfo() throw() { uData.pComplexTypeInfo = 0; uData.eRawType = 0; }
    };

    class Variable
    {
    public:
        Variable() throw() : uiValue(0) {}
        Variable(Variable&& aRhs) throw() : uiValue(0)
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uiValue, uiValue);
        }

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    class BSIntrusiveRefCounted
    {
    public:
        volatile long uiRefCount;
    };

    class Array : public BSIntrusiveRefCounted
    {
    public:
        void InsertElement(unsigned int auiPos, Variable&& arNewValue);

        struct VariableArray
        {
            BSTArrayHeapAllocator allocator;
            BSTArrayBase base;

            bool InsertUninitialized(uint32_t index) throw()
            {
                uint32_t cap = allocator.capacity;
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
                return FUN_141b10e10(&base, functor, allocator.data, cap, index, sizeof(Variable));
            }
        };

        TypeInfo ElementType;               // 0x08
        BSSpinLock ElementsLock;            // 0x10
        VariableArray ElementsA;            // 0x18
    };
}

// src: PC_PDB_2019 0x1427873f0
void BSScript::Array::InsertElement(unsigned int auiPos, Variable&& arNewValue)
{
    if (ElementsA.InsertUninitialized(auiPos))
    {
        Variable* slot = static_cast<Variable*>(ElementsA.allocator.data) + auiPos;
        if (slot)
        {
            new (slot) Variable(std::move(arNewValue));
        }
    }
}
}   // namespace f4m_1427873f0

// @f4 0x142787480
namespace f4m_142787480 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_142787480(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_142787480(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_142787480

// @f4 0x1427874e0
namespace f4m_1427874e0 {
struct BSScript_Variable;  // BSScript::Variable

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSScript_VariableArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_1427874e0

// @f4 0x142787580
namespace f4m_142787580 {
struct Value_142787580 {
    uint32_t type;   // 00
    char pad04[4];
    void* data;      // 08
};
struct Object_142787580 {
    char pad00[0x70];
    char member[1];  // 70
};
void FUN_1426f0fb0(Value_142787580* value, void* member);

// Builds the value from the member at +0x70.
Value_142787580* FUN_142787580(Object_142787580* object, Value_142787580* value)
{
    *reinterpret_cast<uint64_t*>(value) = 0;
    value->type = 0;
    value->data = 0;
    FUN_1426f0fb0(value, object->member);
    return value;
}
}   // namespace f4m_142787580

// @f4 0x1427875b0
namespace f4m_1427875b0 {
// One script value: its type (a raw type id or a pointer to a complex type) and the raw value.  src: PDB 1.10.155
namespace BSScript
{
	struct Variable
	{
		struct TypeInfo
		{
			void* uData; // union of a raw type enum and a complex type pointer
		};

		TypeInfo VarType;
		uint64_t uiValue;
	};
}

// The engine's dynamic array of script values: the heap block first, then the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* pBuffer() { return static_cast<T*>(data); }
};

// Releases one script value's contents.  src: PDB 1.10.155
void FUN_1426f0960(BSScript::Variable* value);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void FUN_1427875b0(BSTArray<BSScript::Variable, BSTArrayHeapAllocator>* array, unsigned int aiIndex, unsigned int aiHowMany)
{
	unsigned int iSize = array->size;
	if (aiHowMany == iSize) {
		BSScript::Variable* pBuffer = array->pBuffer();
		if (pBuffer != nullptr) {
			if (iSize != 0) {
				for (__int64 i = iSize; i != 0; --i)
					FUN_1426f0960(pBuffer++);
			}
			array->size = 0;
		}
	} else {
		BSScript::Variable* pBuffer = array->pBuffer() + aiIndex;
		if (aiHowMany != 0) {
			for (__int64 j = aiHowMany; j != 0; --j)
				FUN_1426f0960(pBuffer++);
		}
		array->MoveItems(array->pBuffer(), aiIndex, aiIndex + aiHowMany, array->size - aiIndex - aiHowMany, sizeof(BSScript::Variable));
		array->size -= aiHowMany;
	}
}
}   // namespace f4m_1427875b0

// @f4 0x142787680
namespace f4m_142787680 {
struct Entry_142787680 {
    char data[0x10];
};
struct Array_142787680 {
    Entry_142787680* data;  // 00
    char pad08[8];
    uint32_t count;         // 10
};
void FUN_1426f0960(Entry_142787680* entry);

// Destroys the last entry and drops it.
void FUN_142787680(Array_142787680* array)
{
    FUN_1426f0960(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace f4m_142787680

// @f4 0x1427876b0
namespace f4m_1427876b0 {
struct ScriptValue {
    uint64_t type;
    uint64_t payload;
};

void FUN_1426f0960(ScriptValue*);

struct ScriptValueStack {
    uint64_t stackState[3];
    ScriptValue* values;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t size;

    void FUN_1427876b0();
};

void ScriptValueStack::FUN_1427876b0()
{
    FUN_1426f0960(&values[size - 1]);
    --size;
}
}   // namespace f4m_1427876b0

// @f4 0x1427876e0
namespace f4m_1427876e0 {
struct BSScript_Variable;  // BSScript::Variable
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSScript_VariableArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_1427876e0

// @f4 0x142787810
namespace f4m_142787810 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081648;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_14bc8f35ebd88d5bb2deba19bd34df54>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_14bc8f35_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_143081648;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_142787810

// @f4 0x1427878a0
namespace f4m_1427878a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081608;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_16114c1d_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_143081608;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1427878a0

// @f4 0x142787930
namespace f4m_142787930 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081548;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4651b87c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143081548;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142787930

// @f4 0x1427879b0
namespace f4m_1427879b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_1430816c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435
{
};

struct Lambda76127435FuncImpl
{
    template <class Other>
    Lambda76127435FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_1430816c8), callee(func), allocator(al)
    {
    }
    Lambda76127435FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda76127435 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda76127435FuncImpl* Lambda76127435FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda76127435FuncImpl(callee);
    return static_cast<Lambda76127435FuncImpl*>(where);
}
}   // namespace f4m_1427879b0

// @f4 0x142787a20
namespace f4m_142787a20 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_1430815c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbea
{
};

struct Lambdaa448cbeaFuncImpl
{
    template <class Other>
    Lambdaa448cbeaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_1430815c8), callee(func), allocator(al)
    {
    }
    Lambdaa448cbeaFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdaa448cbea callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa448cbeaFuncImpl* Lambdaa448cbeaFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaa448cbeaFuncImpl(callee);
    return static_cast<Lambdaa448cbeaFuncImpl*>(where);
}
}   // namespace f4m_142787a20

// @f4 0x142787a90
namespace f4m_142787a90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081688;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b39e63306dfe21c8d851a1aba608fa50>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_b39e6330_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143081688;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142787a90

// @f4 0x142787b10
namespace f4m_142787b10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_143081588;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031e
{
};

struct Lambdac295031eFuncImpl
{
    template <class Other>
    Lambdac295031eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_143081588), callee(func), allocator(al)
    {
    }
    Lambdac295031eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdac295031e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdac295031eFuncImpl* Lambdac295031eFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdac295031eFuncImpl(callee);
    return static_cast<Lambdac295031eFuncImpl*>(where);
}
}   // namespace f4m_142787b10

// @f4 0x142787b80
namespace f4m_142787b80 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_143081708;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfd
{
};

struct Lambdad2f89bfdFuncImpl
{
    template <class Other>
    Lambdad2f89bfdFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_143081708), callee(func), allocator(al)
    {
    }
    Lambdad2f89bfdFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdad2f89bfd callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdad2f89bfdFuncImpl* Lambdad2f89bfdFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdad2f89bfdFuncImpl(callee);
    return static_cast<Lambdad2f89bfdFuncImpl*>(where);
}
}   // namespace f4m_142787b80

// @f4 0x142787bf0
namespace f4m_142787bf0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_14bc8f35...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda14bc8f35FuncImpl
{
    virtual Lambda14bc8f35FuncImpl* _Copy(void* where) = 0;
    virtual Lambda14bc8f35FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda14bc8f35FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda14bc8f35FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787bf0

// @f4 0x142787c50
namespace f4m_142787c50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_16114c1d...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda16114c1dFuncImpl
{
    virtual Lambda16114c1dFuncImpl* _Copy(void* where) = 0;
    virtual Lambda16114c1dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda16114c1dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda16114c1dFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787c50

// @f4 0x142787cb0
namespace f4m_142787cb0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4651b87c...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda4651b87cFuncImpl
{
    virtual Lambda4651b87cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda4651b87cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4651b87cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4651b87cFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787cb0

// @f4 0x142787d10
namespace f4m_142787d10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda76127435FuncImpl
{
    virtual Lambda76127435FuncImpl* _Copy(void* where) = 0;
    virtual Lambda76127435FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda76127435FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda76127435FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787d10

// @f4 0x142787d70
namespace f4m_142787d70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaa448cbeaFuncImpl
{
    virtual Lambdaa448cbeaFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa448cbeaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa448cbeaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa448cbeaFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787d70

// @f4 0x142787dd0
namespace f4m_142787dd0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b39e6330...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdab39e6330FuncImpl
{
    virtual Lambdab39e6330FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab39e6330FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab39e6330FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab39e6330FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787dd0

// @f4 0x142787e30
namespace f4m_142787e30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdac295031eFuncImpl
{
    virtual Lambdac295031eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac295031eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac295031eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac295031eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787e30

// @f4 0x142787e90
namespace f4m_142787e90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdad2f89bfdFuncImpl
{
    virtual Lambdad2f89bfdFuncImpl* _Copy(void* where) = 0;
    virtual Lambdad2f89bfdFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad2f89bfdFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad2f89bfdFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142787e90

// @f4 0x142787ef0
namespace f4m_142787ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14277b750(void*);

void FUN_142787ef0(Object* apArg1)
{
    FUN_14277b750(&apArg1->m8);
}
}   // namespace f4m_142787ef0

// @f4 0x142787f00
namespace f4m_142787f00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14277b460(void*);

void FUN_142787f00(Object* apArg1)
{
    FUN_14277b460(&apArg1->m8);
}
}   // namespace f4m_142787f00

// @f4 0x142787f10
namespace f4m_142787f10 {
// src: reasoned (the captured form)
struct Form_142787f10
{
    uint64_t unk00;
    uint32_t formID; // 0x08
};

int32_t FUN_1404de1a0(Form_142787f10* form);                                            // the form's kind
void    FUN_142779580(void* vm, void* variable, uint32_t formID, void** result);       // binds the variable

// src: reasoned (the lambda object of a std::function: captures at 0x08 and 0x10)
struct BindLambda_142787f10
{
    void* FUN_142787f10(void* variable);

    void*           vtable;
    Form_142787f10* form; // 0x08
    void*           vm;   // 0x10
};

// The std::function call: binds the variable to the captured form (id 0 unless the form is of kind 3).
void* BindLambda_142787f10::FUN_142787f10(void* variable)
{
    Form_142787f10* f = form;
    uint32_t formID = FUN_1404de1a0(f) == 3 ? f->formID : 0;
    void* result = NULL;
    FUN_142779580(vm, variable, formID, &result);
    return result;
}
}   // namespace f4m_142787f10

// @f4 0x142787f70
namespace f4m_142787f70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14277c190(void*);

void FUN_142787f70(Object* apArg1)
{
    FUN_14277c190(&apArg1->m8);
}
}   // namespace f4m_142787f70

// @f4 0x142787f80
namespace f4m_142787f80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14277b270(void*);

void FUN_142787f80(Object* apArg1)
{
    FUN_14277b270(&apArg1->m8);
}
}   // namespace f4m_142787f80

// @f4 0x142787f90
namespace f4m_142787f90 {
// An interned engine string: just the pointer to its shared block.  src: RTTI
class BSFixedString {
public:
    ~BSFixedString() throw();

private:
    void* m_data;
};

// Builds the default (empty) string.  src: traced callee
extern "C" void* FUN_141b41ca0(BSFixedString* string);

// Assigns the string stored in a tagged source record.  src: traced callee
extern "C" void FUN_142788e70(void* source, BSFixedString* string);

// Looks the name up in the owner's table and returns the record.  src: traced callee
extern "C" void FUN_142779830(void* table, void* key, BSFixedString* name, void** result);

// The object that owns the name source and the lookup table.  src: reasoned name
struct NameOwner {
    char pad00[8];
    void* source;   // +0x08
    void* table;    // +0x10
};

// Resolves a key to the record stored under its name.  src: reasoned name
void* FUN_142787f90(NameOwner* self, void* key)
{
    void* result;
    {
        BSFixedString name;
        FUN_141b41ca0(&name);

        FUN_142788e70(self->source, &name);

        result = NULL;
        FUN_142779830(self->table, key, &name, &result);
    }

    return result;
}
}   // namespace f4m_142787f90
