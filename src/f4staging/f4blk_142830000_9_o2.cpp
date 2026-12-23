// src/f4staging/f4blk_142830000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <memory>
#include <stdint.h>
#include <vector>

// @f4 0x142839000
namespace f4m_142839000 {
// The one-time setup guard and the engine's scrap-heap manager.  src: modding community
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Game allocator: manager pointer, byte count, alignment, aligned flag.
extern "C" void* FUN_141b0efd0(void* mgr, uint32_t bytes, uint32_t align, uint32_t aligned);
// Local-static initializer: manager pointer and guard word.
extern "C" void FUN_141b0f450(void* mgr, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

// vtable of the std::function implementation that holds the callable.  src: RTTI/vtable
extern void* DAT_143097808;

// Clone the stored callable into dest, or into a fresh block when dest is null.
// src: RTTI (virtual slot 0 of std::_Func_impl for lambda_2e9353996ef31dba39c8029ef29317a4)
void* CloneStoredCallable(void* self, void* dest)
{
    if (!dest) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        dest = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
        if (!dest)
            std::_Xbad_alloc();
    }
    void** out = (void**)dest;
    out[0] = &DAT_143097808;
    out[1] = ((void**)self)[1];
    return dest;
}
}   // namespace f4m_142839000

// @f4 0x142839070
namespace f4m_142839070 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430977c8;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_142839070(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_142839070(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430977c8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_142839070

// @f4 0x1428390f0
namespace f4m_1428390f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143097748[];

Object* FUN_1428390f0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097748;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1428390f0

// @f4 0x142839170
namespace f4m_142839170 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143097708;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_142839170(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143097708;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_142839170

// @f4 0x1428391e0
namespace f4m_1428391e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143097788[];

Object* FUN_1428391e0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097788;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1428391e0

// @f4 0x142839260
namespace f4m_142839260 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_143097848[];

Object* FUN_142839260(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097848;
	return pObject;
}
}   // namespace f4m_142839260

// @f4 0x1428392c0
namespace f4m_1428392c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0130c5f5...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambda0130c5f5FuncImpl
{
    virtual Lambda0130c5f5FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0130c5f5FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0130c5f5FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0130c5f5FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1428392c0

// @f4 0x142839320
namespace f4m_142839320 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0f372fe2...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambda0f372fe2FuncImpl
{
    virtual Lambda0f372fe2FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0f372fe2FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0f372fe2FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0f372fe2FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142839320

// @f4 0x142839380
namespace f4m_142839380 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2e935399...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambda2e935399FuncImpl
{
    virtual Lambda2e935399FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2e935399FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2e935399FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda2e935399FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142839380

// @f4 0x1428393e0
namespace f4m_1428393e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2f6d6b02...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambda2f6d6b02FuncImpl
{
    virtual Lambda2f6d6b02FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2f6d6b02FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2f6d6b02FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda2f6d6b02FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1428393e0

// @f4 0x142839440
namespace f4m_142839440 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8e243b3f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambda8e243b3fFuncImpl
{
    virtual Lambda8e243b3fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda8e243b3fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda8e243b3fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda8e243b3fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142839440

// @f4 0x1428394a0
namespace f4m_1428394a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_caa16e10...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambdacaa16e10FuncImpl
{
    virtual Lambdacaa16e10FuncImpl* _Copy(void* where) = 0;
    virtual Lambdacaa16e10FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdacaa16e10FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdacaa16e10FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1428394a0

// @f4 0x142839500
namespace f4m_142839500 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_cc5f5a55...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambdacc5f5a55FuncImpl
{
    virtual Lambdacc5f5a55FuncImpl* _Copy(void* where) = 0;
    virtual Lambdacc5f5a55FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdacc5f5a55FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdacc5f5a55FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142839500

// @f4 0x142839560
namespace f4m_142839560 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Stored callable of a std::function kept on the game heap; the destructor is virtual slot 5.
class StoredCallable
{
public:
    virtual void Copy();
    virtual void Move();
    virtual void Call(uint32_t value);
    virtual void Target();
    virtual void DeleteThis(bool deallocate);
    virtual ~StoredCallable();

    void FUN_142839560(bool deallocate);
};

// Destroys the callable and, when asked to, returns its memory to the heap.
void StoredCallable::FUN_142839560(bool deallocate)
{
    this->~StoredCallable();
    if (deallocate)
        GameHeapFree(this);
}
}   // namespace f4m_142839560

// @f4 0x1428395c0
namespace f4m_1428395c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0130c5f5...>, std::allocator<...>,
// bool (NVFlex::DebrisInstanceNode&)>, virtual slot 2: _Do_call (VS2012 <functional>:
// invoke the stored lambda with the forwarded argument).

namespace NVFlex
{
    struct DebrisInstanceData
    {
        char   pad00[0xb0];
        char   key[1];          // B0
    };

    struct DebrisInstanceNode
    {
        char                pad000[0x148];
        DebrisInstanceData* data;   // 148
    };
}

// The object the lambda captured.
class DebrisVisitor
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
    virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
    virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B();
    virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual bool Visit(void* key);  // F8
};

struct Lambda0130c5f5
{
    DebrisVisitor* visitor;

    bool operator()(NVFlex::DebrisInstanceNode& node) const
    {
        return visitor->Visit(node.data->key);
    }
};

struct Lambda0130c5f5FuncImpl
{
    virtual Lambda0130c5f5FuncImpl* _Copy(void* where) const;
    virtual Lambda0130c5f5FuncImpl* _Move(void* where);
    virtual bool _Do_call(NVFlex::DebrisInstanceNode& node);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool deallocate);

    Lambda0130c5f5 callee;
};

bool Lambda0130c5f5FuncImpl::_Do_call(NVFlex::DebrisInstanceNode& node)
{
    return callee(node);
}
}   // namespace f4m_1428395c0

// @f4 0x1428395e0
namespace f4m_1428395e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142835fa0(void*);

void FUN_1428395e0(Object* apArg1)
{
    FUN_142835fa0(&apArg1->m8);
}
}   // namespace f4m_1428395e0

// @f4 0x1428395f0
namespace f4m_1428395f0 {
// Does nothing (an empty override or callback).
void FUN_1428395f0()
{
}
}   // namespace f4m_1428395f0

// @f4 0x142839600
namespace f4m_142839600 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142835e10(void*);

void FUN_142839600(Object* apArg1)
{
    FUN_142835e10(&apArg1->m8);
}
}   // namespace f4m_142839600

// @f4 0x142839610
namespace f4m_142839610 {
class RenderPassArray;

// The renderer this callback asks for passes.
class PassSource {
public:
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
    virtual RenderPassArray* GetPasses(void* geometry, uint32_t technique, void* material);
};

struct PassOwner;

inline PassSource* GetSource(PassOwner* owner) {
    return *reinterpret_cast<PassSource**>(reinterpret_cast<char*>(owner) + 0x138);
}

inline void* GetGeometry(PassOwner* owner) {
    return *reinterpret_cast<void**>(reinterpret_cast<char*>(owner) + 0x188);
}

// The captures of the callback: the owner, the technique and the material.
struct PassCallback {
    void* vtable;
    PassOwner* owner;
    uint32_t* technique;
    void** material;
};

// Runs the callback: asks the owner's renderer for the passes of its geometry.
RenderPassArray* FUN_142839610(PassCallback* callback) {
    return GetSource(callback->owner)->GetPasses(GetGeometry(callback->owner), *callback->technique, *callback->material);
}
}   // namespace f4m_142839610

// @f4 0x142839640
namespace f4m_142839640 {
struct Source_142839640 {
    char pad00[0x148];
    void* value;  // 148
};
struct Object_142839640 {
    char pad00[8];
    void* target;  // 08
};
void FUN_141ccbc70(void* target, void* value);

// Calls FUN_141ccbc70 with the target at +8 and the source's value at +0x148.
void FUN_142839640(Object_142839640* object, Source_142839640* source)
{
    FUN_141ccbc70(object->target, source->value);
}
}   // namespace f4m_142839640

// @f4 0x142839680
namespace f4m_142839680 {
// Does nothing (an empty override or callback).
void FUN_142839680()
{
}
}   // namespace f4m_142839680

// @f4 0x142839690
namespace f4m_142839690 {
void* FUN_142839690(void* self) {
    return self;
}
}   // namespace f4m_142839690

// @f4 0x1428396a0
namespace f4m_1428396a0 {
void* FUN_1428396a0(void* self) {
    return self;
}
}   // namespace f4m_1428396a0

// @f4 0x1428396b0
namespace f4m_1428396b0 {
void* FUN_1428396b0(void* self) {
    return self;
}
}   // namespace f4m_1428396b0

// @f4 0x1428396c0
namespace f4m_1428396c0 {
void* FUN_1428396c0(void* self) {
    return self;
}
}   // namespace f4m_1428396c0

// @f4 0x1428396d0
namespace f4m_1428396d0 {
void* FUN_1428396d0(void* self) {
    return self;
}
}   // namespace f4m_1428396d0

// @f4 0x1428396e0
namespace f4m_1428396e0 {
void* FUN_1428396e0(void* self) {
    return self;
}
}   // namespace f4m_1428396e0

// @f4 0x1428396f0
namespace f4m_1428396f0 {
void* FUN_1428396f0(void* self) {
    return self;
}
}   // namespace f4m_1428396f0

// @f4 0x142839700
namespace f4m_142839700 {
void* FUN_142839700(void* self) {
    return self;
}
}   // namespace f4m_142839700

// @f4 0x142839710
namespace f4m_142839710 {
void* FUN_142839710(void* self) {
    return self;
}
}   // namespace f4m_142839710

// @f4 0x142839720
namespace f4m_142839720 {
void* FUN_142839720(void* self) {
    return self;
}
}   // namespace f4m_142839720

// @f4 0x142839730
namespace f4m_142839730 {
void* FUN_142839730(void* self) {
    return self;
}
}   // namespace f4m_142839730

// @f4 0x142839740
namespace f4m_142839740 {
void* FUN_142839740(void* self) {
    return self;
}
}   // namespace f4m_142839740

// @f4 0x142839750
namespace f4m_142839750 {
void* FUN_142839750(void* self) {
    return self;
}
}   // namespace f4m_142839750

// @f4 0x142839760
namespace f4m_142839760 {
void* FUN_142839760(void* self) {
    return self;
}
}   // namespace f4m_142839760

// @f4 0x142839770
namespace f4m_142839770 {
void* FUN_142839770(void* self) {
    return self;
}
}   // namespace f4m_142839770

// @f4 0x142839780
namespace f4m_142839780 {
void* FUN_142839780(void* self) {
    return self;
}
}   // namespace f4m_142839780

// @f4 0x142839790
namespace f4m_142839790 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142839790(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142839790

// @f4 0x1428397a0
namespace f4m_1428397a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1428397a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397a0

// @f4 0x1428397b0
namespace f4m_1428397b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1428397b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397b0

// @f4 0x1428397c0
namespace f4m_1428397c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1428397c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397c0

// @f4 0x1428397d0
namespace f4m_1428397d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1428397d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397d0

// @f4 0x1428397e0
namespace f4m_1428397e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1428397e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397e0

// @f4 0x1428397f0
namespace f4m_1428397f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1428397f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397f0

// @f4 0x142839800
namespace f4m_142839800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142839800(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142839800

// @f4 0x142839810
namespace f4m_142839810 {
class NiPointer {
public:
    bool FUN_142839810();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_142839810()
{
    return pointer == this;
}
}   // namespace f4m_142839810

// @f4 0x142839820
namespace f4m_142839820 {
class NiPointer {
public:
    bool FUN_142839820();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_142839820()
{
    return pointer == this;
}
}   // namespace f4m_142839820

// @f4 0x142839830
namespace f4m_142839830 {
class NiPointer {
public:
    bool FUN_142839830();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_142839830()
{
    return pointer == this;
}
}   // namespace f4m_142839830

// @f4 0x142839840
namespace f4m_142839840 {
class NiPointer {
public:
    bool FUN_142839840();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_142839840()
{
    return pointer == this;
}
}   // namespace f4m_142839840

// @f4 0x142839850
namespace f4m_142839850 {
class NiPointer {
public:
    bool IsNull();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::IsNull()
{
    return pointer == this;
}
}   // namespace f4m_142839850

// @f4 0x142839860
namespace f4m_142839860 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_1430976c8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_142839860(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_1430976c8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_142839860

// @f4 0x1428398d0
namespace f4m_1428398d0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143097888;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1428398d0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1428398d0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143097888;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1428398d0

// @f4 0x142839950
namespace f4m_142839950 {
// FUN_142839950: virtual slot 1 of std::_Func_impl for the stateless lambda
// <lambda_2e9353996ef31dba39c8029ef29317a4>.  It produces a heap clone of the
// functor, or initialises a caller supplied block when one is given.
// src: RTTI (vtable and owner symbol of the function)
extern char DAT_1438cc980[];
extern int  DAT_1438cce00;
extern char DAT_143097808[];   // vtable of this _Func_impl

void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, uint32_t bytes, uint32_t count, uint32_t flags);

namespace std {
    __declspec(noreturn) void __declspec(dllimport) _Xbad_alloc();
}

struct FuncImplClone {
    void* vptr;
    void* callable;
};

FuncImplClone* FUN_142839950(FuncImplClone* self, FuncImplClone* block)
{
    if (!block) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        block = static_cast<FuncImplClone*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0));
        if (!block)
            std::_Xbad_alloc();
    }
    block->vptr = &DAT_143097808;
    block->callable = self->callable;
    return block;
}
}   // namespace f4m_142839950

// @f4 0x1428399c0
namespace f4m_1428399c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430977c8;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1428399c0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1428399c0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430977c8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1428399c0

// @f4 0x142839a40
namespace f4m_142839a40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143097748[];

Object* FUN_142839a40(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097748;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_142839a40

// @f4 0x142839ac0
namespace f4m_142839ac0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143097708;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_142839ac0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143097708;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_142839ac0

// @f4 0x142839b30
namespace f4m_142839b30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143097788[];

Object* FUN_142839b30(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097788;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_142839b30

// @f4 0x142839bb0
namespace f4m_142839bb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_143097848[];

Object* FUN_142839bb0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097848;
	return pObject;
}
}   // namespace f4m_142839bb0

// @f4 0x142839c60
namespace f4m_142839c60 {
// src: reasoned name

extern unsigned char DAT_1438c83d0[];

void* FUN_142839c60()
{
    return DAT_1438c83d0;
}
}   // namespace f4m_142839c60

// @f4 0x142839c70
namespace f4m_142839c70 {
// src: reasoned name

extern unsigned char DAT_1438c8590[];

void* FUN_142839c70()
{
    return DAT_1438c8590;
}
}   // namespace f4m_142839c70

// @f4 0x142839c80
namespace f4m_142839c80 {
// src: reasoned name

extern unsigned char DAT_1438c8510[];

void* FUN_142839c80()
{
    return DAT_1438c8510;
}
}   // namespace f4m_142839c80

// @f4 0x142839c90
namespace f4m_142839c90 {
// A global singleton instance.
extern char DAT_1438c84d0[];

// Returns the global instance at DAT_1438c84d0.
void* FUN_142839c90()
{
    return DAT_1438c84d0;
}
}   // namespace f4m_142839c90

// @f4 0x142839ca0
namespace f4m_142839ca0 {
// src: reasoned name

extern unsigned char DAT_1438c8450[];

void* FUN_142839ca0()
{
    return DAT_1438c8450;
}
}   // namespace f4m_142839ca0

// @f4 0x142839cb0
namespace f4m_142839cb0 {
// src: reasoned name

extern unsigned char DAT_1438c8410[];

void* FUN_142839cb0()
{
    return DAT_1438c8410;
}
}   // namespace f4m_142839cb0

// @f4 0x142839cc0
namespace f4m_142839cc0 {
// src: reasoned name

extern unsigned char DAT_1438c8490[];

void* FUN_142839cc0()
{
    return DAT_1438c8490;
}
}   // namespace f4m_142839cc0

// @f4 0x142839cd0
namespace f4m_142839cd0 {
// src: reasoned name

extern unsigned char DAT_1438c8550[];

void* FUN_142839cd0()
{
    return DAT_1438c8550;
}
}   // namespace f4m_142839cd0

// @f4 0x142839ce0
namespace f4m_142839ce0 {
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
void FUN_142839ce0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839ce0

// @f4 0x142839d10
namespace f4m_142839d10 {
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
void FUN_142839d10(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839d10

// @f4 0x142839d40
namespace f4m_142839d40 {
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
void FUN_142839d40(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839d40

// @f4 0x142839d70
namespace f4m_142839d70 {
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
void FUN_142839d70(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839d70

// @f4 0x142839da0
namespace f4m_142839da0 {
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
void FUN_142839da0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839da0

// @f4 0x142839dd0
namespace f4m_142839dd0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_142839dd0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_142839dd0

// @f4 0x142839e40
namespace f4m_142839e40 {
// FUN_142839e40: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142839e40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142839e40(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142839e40 {
    Item_142839e40* FUN_142839e40(size_t a_count);
};

Item_142839e40* Allocator_142839e40::FUN_142839e40(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142839e40) < a_count ||
               (block = HeapAllocate_142839e40(a_count * sizeof(Item_142839e40))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142839e40*>(block);
}
}   // namespace f4m_142839e40

// @f4 0x142839eb0
namespace f4m_142839eb0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_142839eb0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_142839eb0

// @f4 0x142839f20
namespace f4m_142839f20 {
// FUN_142839f20: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142839f20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142839f20(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142839f20 {
    Item_142839f20* FUN_142839f20(size_t a_count);
};

Item_142839f20* Allocator_142839f20::FUN_142839f20(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142839f20) < a_count ||
               (block = HeapAllocate_142839f20(a_count * sizeof(Item_142839f20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142839f20*>(block);
}
}   // namespace f4m_142839f20

// @f4 0x142839f90
namespace f4m_142839f90 {
// FUN_142839f90: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142839f90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142839f90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142839f90 {
    Item_142839f90* FUN_142839f90(size_t a_count);
};

Item_142839f90* Allocator_142839f90::FUN_142839f90(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142839f90) < a_count ||
               (block = HeapAllocate_142839f90(a_count * sizeof(Item_142839f90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142839f90*>(block);
}
}   // namespace f4m_142839f90
