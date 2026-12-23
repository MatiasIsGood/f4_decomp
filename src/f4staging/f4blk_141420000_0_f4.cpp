// src/f4staging/f4blk_141420000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1414203e0
namespace f4m_1414203e0 {
// The vtables of two GameScript helper classes in an anonymous namespace (not reproducible by name).
// src: shared symbol map (??_7UniqueIDCompareFunctor@?A0x98048b72@GameScript@@6B@, ??_7WriteStackWrapper@...)
extern const void* DAT_142da6e10;  // UniqueIDCompareFunctor
extern const void* DAT_142da6e28;  // WriteStackWrapper

// What the callback lambda captured: two pointers, passed by value.
struct ScriptCallbackCapture_1414203e0
{
	void* unk00;  // 00
	void* unk08;  // 08
};

// The implementation object of a std::function (VC2012 _Func_base): _Delete_this is the fifth virtual.
class ScriptCallbackImpl_1414203e0
{
public:
	virtual void* Copy(void* a_where);
	virtual void* Move(void* a_where);
	virtual void DoCall();
	virtual const void* TargetType();
	virtual void DeleteThis(bool a_deallocate);
};

// A std::function in VC2012's layout: local storage, then the implementation pointer at +0x18.
struct ScriptCallback_1414203e0
{
	void* space00;                           // 00
	void* space08;                           // 08
	void* space10;                           // 10
	ScriptCallbackImpl_1414203e0* impl;      // 18

	ScriptCallback_1414203e0* FUN_14141a8f0(const ScriptCallbackCapture_1414203e0& a_capture);  // built from the lambda

	~ScriptCallback_1414203e0()
	{
		if (impl)
			impl->DeleteThis(impl != reinterpret_cast<ScriptCallbackImpl_1414203e0*>(this));
	}
};

// Compares a script object's unique ID.
struct UniqueIDCompareFunctor_1414203e0
{
	const void* vtable;  // 00
	uint16_t id;         // 08
};


// The base of the stack wrappers: vtable and a flag word the base sets to 1.
struct StackWrapperBase_1414203e0
{
	const void* vtable;                      // 00
	bool unk08;                              // 08
	bool unk09;                              // 09

	StackWrapperBase_1414203e0() : unk08(true), unk09(false) {}
};

// Runs a callback and writes its result to the script stack.
struct WriteStackWrapper_1414203e0 : public StackWrapperBase_1414203e0
{
	ScriptCallback_1414203e0 callback;       // 10

	WriteStackWrapper_1414203e0(const ScriptCallbackCapture_1414203e0& a_capture)
	{
		vtable = &DAT_142da6e28;
		callback.FUN_14141a8f0(a_capture);
		unk08 = true;
		unk09 = false;
	}
};

struct ScriptObjectList_1414203e0
{
	void FUN_1403fb460(UniqueIDCompareFunctor_1414203e0* a_compare, WriteStackWrapper_1414203e0* a_write, int a_unk);

	void FUN_1414203e0(uint16_t a_id, ScriptCallbackCapture_1414203e0 a_capture);
};

// Finds the entry with the unique ID a_id and runs the lambda on it, writing the result to the script stack.
void ScriptObjectList_1414203e0::FUN_1414203e0(uint16_t a_id, ScriptCallbackCapture_1414203e0 a_capture)
{
	UniqueIDCompareFunctor_1414203e0 compare;
	compare.vtable = &DAT_142da6e10;
	compare.id = a_id;
	WriteStackWrapper_1414203e0 write(a_capture);
	FUN_1403fb460(&compare, &write, 0);
}
}   // namespace f4m_1414203e0

// @f4 0x141420db0
namespace f4m_141420db0 {
class ScrapHeap;

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment);

// std::_Func_impl<lambda, BSTThreadScrapSTLAllocator<void>, void, ExtraDataList&> vtable
extern const void* DAT_142db0ea8[];

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    const char* data;
};

// Values captured by the extra-data callback lambda.
struct ExtraDataCapture {
    BSFixedString name;
    void* value;
};

// Per-thread scrap allocator used by the callback.
struct ScrapAllocator {
    ScrapAllocator() {}
    ~ScrapAllocator() {}
    void* Allocate(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), size, 8);
    }
};

// Heap-stored callable: vtable, the lambda and its allocator.
struct ExtraDataFunctionImpl {
    const void* const* vtable;
    ExtraDataCapture callee;
    ScrapAllocator allocator;

    ExtraDataFunctionImpl(const ExtraDataCapture& capture, const ScrapAllocator& source = ScrapAllocator())
        : vtable(DAT_142db0ea8), callee(capture), allocator(source) {}
};

// Function object with three words of inline space and the implementation pointer.
struct ExtraDataFunction {
    void* space[3];
    ExtraDataFunctionImpl* impl;

    void FUN_141420db0(const ExtraDataCapture& capture);
};

// Stores the lambda on the thread's scrap heap (it does not fit the inline space).
void ExtraDataFunction::FUN_141420db0(const ExtraDataCapture& capture) {
    ScrapAllocator allocator;
    void* memory = allocator.Allocate(sizeof(ExtraDataFunctionImpl));
    impl = memory ? ::new (memory) ExtraDataFunctionImpl(capture) : 0;
}
}   // namespace f4m_141420db0
