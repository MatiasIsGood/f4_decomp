// src/f4staging/f4blk_1412a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <functional>
#include <memory>
#include <stdint.h>
#include <xutility>
#include <vector>
#include "BSTArray.h"

// @f4 0x1412a7050
namespace f4m_1412a7050 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6d435926...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda6d435926FuncImpl
{
    virtual Lambda6d435926FuncImpl* _Copy(void* where) = 0;
    virtual Lambda6d435926FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6d435926FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda6d435926FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a7050

// @f4 0x1412a70b0
namespace f4m_1412a70b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a83b60c3...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdaa83b60c3FuncImpl
{
    virtual Lambdaa83b60c3FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa83b60c3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa83b60c3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa83b60c3FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a70b0

// @f4 0x1412a7110
namespace f4m_1412a7110 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c4414c9f...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdac4414c9fFuncImpl
{
    virtual Lambdac4414c9fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac4414c9fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac4414c9fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac4414c9fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a7110

// @f4 0x1412a7170
namespace f4m_1412a7170 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c917cf2a...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdac917cf2aFuncImpl
{
    virtual Lambdac917cf2aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac917cf2aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac917cf2aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac917cf2aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412a7170

// @f4 0x1412a71d0
namespace f4m_1412a71d0 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void FUN_1412a71d0(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_1412a71d0

// @f4 0x1412a71f0
namespace f4m_1412a71f0 {
void FUN_1412a4a10(void* self, int value, void* ptr);

void FUN_1412a71f0(void* self, int* arg1, void** arg2)
{
    FUN_1412a4a10((char*)self + 8, *arg1, *arg2);
}
}   // namespace f4m_1412a71f0

// @f4 0x1412a7200
namespace f4m_1412a7200 {
void FUN_1412a47a0(void* self, int value, void* ptr);

void FUN_1412a7200(void* self, int* arg1, void** arg2)
{
    FUN_1412a47a0((char*)self + 8, *arg1, *arg2);
}
}   // namespace f4m_1412a7200

// @f4 0x1412a7210
namespace f4m_1412a7210 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1412a4e10(void*);

void FUN_1412a7210(Object* apArg1)
{
    FUN_1412a4e10(&apArg1->m8);
}
}   // namespace f4m_1412a7210

// @f4 0x1412a7220
namespace f4m_1412a7220 {
float FUN_140b58330(char*, char*);
float FUN_1412a3700(float);
extern char DAT_145adc148[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_1412a7220(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    float result2 = FUN_140b58330(arg3, DAT_145adc148);
    if (value1 == 0) {
        return FUN_1412a3700(result2);
    }
    return result2;
}
}   // namespace f4m_1412a7220

// @f4 0x1412a72e0
namespace f4m_1412a72e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412a72e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a72e0

// @f4 0x1412a72f0
namespace f4m_1412a72f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412a72f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a72f0

// @f4 0x1412a7300
namespace f4m_1412a7300 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412a7300(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a7300

// @f4 0x1412a7310
namespace f4m_1412a7310 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412a7310(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a7310

// @f4 0x1412a7320
namespace f4m_1412a7320 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412a7320(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412a7320

// @f4 0x1412a7330
namespace f4m_1412a7330 {
struct ObjectWithPointer18 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *pointer18;
};

bool FUN_1412a7330(ObjectWithPointer18 *object) {
  return object->pointer18 == static_cast<void *>(object);
}
}   // namespace f4m_1412a7330

// @f4 0x1412a7340
namespace f4m_1412a7340 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d8b658;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1412a7340(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d8b658;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1412a7340

// @f4 0x1412a73b0
namespace f4m_1412a73b0 {
// The lambda wrapper's vtable.  src: RTTI (??_7?$_Func_impl@U?$_Callable_obj@V<lambda_...)
extern "C" unsigned char DAT_142d8b718[];

// Memory-manager state and the "manager ready" notifier.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// Takes a second reference to a captured handle.  src: reasoned name
extern "C" void FUN_1420b9c30(void* src, void** dst, void* type);

// The capture's flag word; bit 6 marks a reference the copy has to own.
// src: reasoned name
typedef union
{
    uint32_t raw;
    struct
    {
        uint32_t low : 6;
        uint32_t owned : 1;
        uint32_t high : 25;
    } f;
} CaptureFlags;

// The two-pointer tail of the capture.  src: reasoned name
typedef struct
{
    void* value;   // 0x00
    void* extra;   // 0x08
} CaptureTail;

// The captured state of the lambda: a handle, its flags and the tail.
// src: reasoned name
struct Capture
{
    void* handle;        // 0x00
    CaptureFlags flags;  // 0x08
    CaptureTail tail;    // 0x10

    Capture() : handle(0), flags(), tail() {}

    // Copies the capture; an owned handle is re-referenced through the helper.
    // src: reasoned name
    __forceinline Capture(const Capture& other)
        : handle(0), flags(other.flags), tail(other.tail)
    {
        bool owned = other.flags.f.owned != 0;
        if (owned)
            FUN_1420b9c30(handle = other.handle, &handle, tail.value);
    }
};

// The callable the table stores: a vtable and the captured state.
// src: reasoned name
struct FuncImpl
{
    void* vtbl;      // 0x00
    Capture cap;     // 0x08

    __forceinline FuncImpl(const FuncImpl& other) : vtbl(DAT_142d8b718), cap(other.cap) {}
};

// Allocates (if needed) and copy-constructs one callable wrapper.
// src: reasoned name
FuncImpl* CopyFunc(FuncImpl* src, FuncImpl* where)
{
    if (!where)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        where = (FuncImpl*)((MemoryManager*)DAT_1438cc980)->Allocate(0x30, 0, false);
        if (!where)
            std::_Xbad_alloc();
    }
    ::new ((void*)where) FuncImpl(*src);
    return where;
}
}   // namespace f4m_1412a73b0

// @f4 0x1412a7460
namespace f4m_1412a7460 {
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
	unsigned int u8;
	char pad0c[0x4];
};
extern void* DAT_142d8b6d8[];

Object* FUN_1412a7460(Object* apThis, void* apWhere)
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
	pObject->pVtable = DAT_142d8b6d8;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace f4m_1412a7460

// @f4 0x1412a74d0
namespace f4m_1412a74d0 {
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
extern void* DAT_142d8b758[];

Object* FUN_1412a74d0(Object* apThis, void* apWhere)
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
	pObject->pVtable = DAT_142d8b758;
	return pObject;
}
}   // namespace f4m_1412a74d0

// @f4 0x1412a7530
namespace f4m_1412a7530 {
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
extern void* DAT_142d8b698[];

Object* FUN_1412a7530(Object* apThis, void* apWhere)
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
	pObject->pVtable = DAT_142d8b698;
	return pObject;
}
}   // namespace f4m_1412a7530

// @f4 0x1412a7590
namespace f4m_1412a7590 {
// An object whose first virtual entry produces the replacement value.  src: reasoned name
class Object {
public:
    virtual void* Clone(void* owner);
};

// A holder of an object pointer through which a value is acquired.  src: reasoned name
class Holder {
public:
    void* pad000[3];
    Object* object;  // 0x18
};

// Acquires the replacement of the holder's object, passing the requesting holder when the
// object refers back to it.  src: reasoned name
void FUN_1412a7590(Holder* self, Holder* source)
{
    Object* object = source->object;
    if (object == NULL) {
        self->object = object;
        return;
    }
    if ((void*)object == (void*)source) {
        self->object = (Object*)object->Clone(self);
        return;
    }
    self->object = (Object*)object->Clone(NULL);
}
}   // namespace f4m_1412a7590

// @f4 0x1412a75f0
namespace f4m_1412a75f0 {
extern char DAT_143808b50;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1412a75f0() const;
};

const void* BGSProcedureRangeExecState::FUN_1412a75f0() const
{
    return &DAT_143808b50;
}
}   // namespace f4m_1412a75f0

// @f4 0x1412a7600
namespace f4m_1412a7600 {
// src: reasoned name

extern unsigned char DAT_143808c30[];

void* FUN_1412a7600()
{
    return DAT_143808c30;
}
}   // namespace f4m_1412a7600

// @f4 0x1412a7610
namespace f4m_1412a7610 {
// src: reasoned name

extern unsigned char DAT_143808bf0[];

void* FUN_1412a7610()
{
    return DAT_143808bf0;
}
}   // namespace f4m_1412a7610

// @f4 0x1412a7620
namespace f4m_1412a7620 {
// src: reasoned name

extern unsigned char DAT_143808c70[];

void* FUN_1412a7620()
{
    return DAT_143808c70;
}
}   // namespace f4m_1412a7620

// @f4 0x1412a7630
namespace f4m_1412a7630 {
// src: reasoned name

extern unsigned char DAT_143808bb0[];

void* FUN_1412a7630()
{
    return DAT_143808bb0;
}
}   // namespace f4m_1412a7630

// @f4 0x1412a7640
namespace f4m_1412a7640 {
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
void FUN_1412a7640(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1412a7640

// @f4 0x1412a7670
namespace f4m_1412a7670 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1412a7670(GameAllocator*, size_t count)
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
}   // namespace f4m_1412a7670

// @f4 0x1412a76e0
namespace f4m_1412a76e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(char* allocator, int* initFlag);
void* FUN_141b0efd0(char* allocator, size_t bytes, int reserved0, int reserved1);

void* FUN_1412a76e0(void* self, size_t count)
{
    void* result = nullptr;
    if (count != 0) {
        if (count <= 0x555555555555555ULL) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            result = FUN_141b0efd0(&DAT_1438cc980, count * 48, 0, 0);
        }
        if (result == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace f4m_1412a76e0

// @f4 0x1412a7750
namespace f4m_1412a7750 {
// Allocator for a standard container of 16-byte elements on the game heap: allocates room for a count of elements,
// reporting bad_alloc on overflow or failure (zero elements give null).

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void* FUN_141b0efd0(uint64_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

static inline void* HeapAllocate(size_t a_size)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980.FUN_141b0efd0(a_size, 0, false);
}

struct Element16
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct HeapAllocator
{
	Element16* FUN_1412a7750(size_t a_count);
};

Element16* HeapAllocator::FUN_1412a7750(size_t a_count)
{
	void* memory = 0;
	if (a_count == 0)
		;
	else if ((size_t)(-1) / sizeof(Element16) < a_count ||
	         (memory = HeapAllocate(a_count * sizeof(Element16))) == 0)
		std::_Xbad_alloc();
	return static_cast<Element16*>(memory);
}
}   // namespace f4m_1412a7750

// @f4 0x1412a77c0
namespace f4m_1412a77c0 {
// FUN_1412a77c0: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a77c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a77c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1412a77c0 {
    Item_1412a77c0* FUN_1412a77c0(size_t a_count);
};

Item_1412a77c0* Allocator_1412a77c0::FUN_1412a77c0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a77c0) < a_count ||
               (block = HeapAllocate_1412a77c0(a_count * sizeof(Item_1412a77c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a77c0*>(block);
}
}   // namespace f4m_1412a77c0

// @f4 0x1412a7830
namespace f4m_1412a7830 {
// FUN_1412a7830: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1412a7830 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1412a7830(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1412a7830 {
    Item_1412a7830* FUN_1412a7830(size_t a_count);
};

Item_1412a7830* Allocator_1412a7830::FUN_1412a7830(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1412a7830) < a_count ||
               (block = HeapAllocate_1412a7830(a_count * sizeof(Item_1412a7830))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1412a7830*>(block);
}
}   // namespace f4m_1412a7830

// @f4 0x1412a78a0
namespace f4m_1412a78a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412a78a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a78a0

// @f4 0x1412a78e0
namespace f4m_1412a78e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412a78e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a78e0

// @f4 0x1412a7920
namespace f4m_1412a7920 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412a7920(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a7920

// @f4 0x1412a7960
namespace f4m_1412a7960 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412a7960(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a7960

// @f4 0x1412a79a0
namespace f4m_1412a79a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412a79a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412a79a0

// @f4 0x1412a7a50
namespace f4m_1412a7a50 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412a7a50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a7a50

// @f4 0x1412a7aa0
namespace f4m_1412a7aa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412a7aa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412a7aa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412a7aa0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1412a7aa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412a7aa0(void* context, Entry1412a7aa0** item)
{
    EntryManager1412a7aa0* manager = DAT_1458cd0a0;
    Entry1412a7aa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412a7aa0

// @f4 0x1412a7af0
namespace f4m_1412a7af0 {
extern const void* const DAT_142d1d1d8;

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* arrayBase);

class MenuControls;
extern MenuControls* DAT_1458d0ad8;

class BSInputEventUser;

struct HandlerArray
{
    HandlerArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSInputEventReceiver
{
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(-1) {}
    virtual ~BSInputEventReceiver();

    int32_t uiCurrInputTimeCount;
};

class BSTSingletonMenuControls
{
public:
    BSTSingletonMenuControls();
    uint64_t singletonStorage;
};

class MenuControls : public BSInputEventReceiver, public BSTSingletonMenuControls
{
public:
    MenuControls() throw();
    virtual ~MenuControls();
    void RegisterHandlers();

    HandlerArray HandlersA;
    void* pConvertHandler;
    void* pDisconnectHandler;
    void* pClickHandler;
    void* pQuickSaveLoadHandler;
    void* pMenuOpenHandler;
    void* pScreenshotHandler;
    void* pCameraZoomHandler;
    void* pPipboyHandler;
};

inline BSTSingletonMenuControls::BSTSingletonMenuControls()
{
    DAT_1458d0ad8 = static_cast<MenuControls*>(this);
}

// src: PC_PDB_2019 0x1412a7af0
MenuControls::MenuControls() throw()
{
    pConvertHandler = nullptr;
    pDisconnectHandler = nullptr;
    pClickHandler = nullptr;
    pQuickSaveLoadHandler = nullptr;
    pMenuOpenHandler = nullptr;
    pScreenshotHandler = nullptr;
    pCameraZoomHandler = nullptr;
    pPipboyHandler = nullptr;
    RegisterHandlers();
}
}   // namespace f4m_1412a7af0

// @f4 0x1412a7bf0
namespace f4m_1412a7bf0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_1412a7bf0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x58));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x10));
        if (value2 != 0) {
            *reinterpret_cast<uint8_t*>((value1 + 0x10)) = 0;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_1412a7bf0

// @f4 0x1412a7c10
namespace f4m_1412a7c10 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_1412a7c10(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x58));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x11));
        if (value2 != 0) {
            *reinterpret_cast<uint8_t*>((value1 + 0x11)) = 0;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_1412a7c10

// @f4 0x1412a7c30
namespace f4m_1412a7c30 {
// The object reached through the +0x58 member carries a one-byte state flag at +0x10.
struct FlagHolder {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    uint8_t flag; // +0x10
};

// The receiver holds the FlagHolder pointer at offset 0x58.
struct FlagOwner {
    char unk00[0x58];
    FlagHolder* holder; // +0x58
};

// Atomically-style one-shot flag test and set: returns true only when it changes the flag.
bool FUN_1412a7c30(FlagOwner* self)
{
    FlagHolder* holder = self->holder;
    if (holder != nullptr && holder->flag == 0)
    {
        holder->flag = 1;
        return true;
    }
    return false;
}
}   // namespace f4m_1412a7c30

// @f4 0x1412a7c50
namespace f4m_1412a7c50 {
struct IntField { int value; };

struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8(__int64);
};

extern "C" int atexit(void(*)());
extern unsigned char DAT_142b57d10[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142d1e218[];
extern unsigned char DAT_142d1e238[];
extern unsigned char DAT_1458cec18[];
extern unsigned char DAT_1458d0898[];
extern unsigned char DAT_1458d0ac8[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_1458d4178[];
extern unsigned char DAT_145aa4288[];
extern unsigned char DAT_145adc2e0[];
extern unsigned char DAT_145adc2f0[];
void FUN_140b7f980();
__int64 FUN_1412a9780(__int64, __int64);
__int64 FUN_1412aba50(__int64, __int64);
__int64 FUN_1412ac430();
void FUN_141b2d050(void*, int, int, int, float, float);
struct AppPausedEvent { unsigned char flag; };
void FUN_141b41d40(__int64, __int64);
void FUN_141b41d70(__int64, __int64);
void FUN_141b41e60(__int64);
void FUN_141b41ed0(__int64, __int64);
unsigned char FUN_142042160(__int64, __int64);
__int64 FUN_14204b1f0();
__int64 FUN_14204bc10();
void FUN_14204cb90(__int64, __int64, int);

__int64 FUN_1412a7c50(__int64 a0)
{
    struct { __int64 q[8]; } lframe;
    __int64 v1003;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    unsigned char v1025;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1036;
    unsigned int v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1067;
    __int64 v1068;
    unsigned int v1082;
    __int64 v1083;
    float v1084;
    __int64 v1085;
    unsigned int v1086;
    unsigned int v1087;
    __int64 v1105;
    __int64 v1114;
    __int64 v1115;
    __int64 v1129;
    __int64 v1130;
    __int64 v1131;
    __int64 v1145;
    __int64 v1163;
    __int64 v1172;
    __int64 v1173;
    unsigned char v1178;
    __int64 v1187;
    __int64 v1192;
    unsigned int v1201;
    __int64 v1202;
    __int64 v1203;
    __int64 v1230;
    AppPausedEvent appPausedEvent;
    __int64 v1232;
    __int64 v1233;
    __int64 v1234;
    __int64 v1247;
    __int64 v1248;
    unsigned char t8;
    v1003 = (__int64)((__int64)(*(__int64*)DAT_145aa4288));
    if (v1003 != (__int64)0) {
        if ((unsigned char)*(unsigned char*)((char*)(v1003) + 197) != (unsigned char)0) goto L1412a7e29;
        if ((unsigned char)*(unsigned char*)((char*)(v1003) + 198) != (unsigned char)0) goto L1412a7e29;
    }
    v1005 = (__int64)((__int64)(*(__int64*)DAT_1458d0898));
    if ((unsigned int)*(int*)((char*)(v1005) + 480) <= (unsigned int)0) {
        v1010 = (__int64)FUN_14204b1f0();
        v1019 = (__int64)(v1005);
        v1020 = (__int64)(v1010);
        v1025 = (unsigned char)FUN_142042160((__int64)(v1019), (__int64)(v1020));
        if (v1025 == (unsigned char)0) {
            v1034 = (unsigned int)((unsigned int)0);
            v1035 = (__int64)((__int64)DAT_142d1e218);
            *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)(-1));
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1035);
            v1036 = (unsigned int)((int)(*(int*)DAT_1458d4178));
            *(int*)((char*)((__int64)&lframe) + 16) = (int)((int)7);
            *(int*)((char*)((__int64)&lframe) + 12) = (int)((unsigned int)(v1034));
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1034);
            *(int*)((char*)((__int64)&lframe) + 32) = (int)((int)(-1));
            *(int*)((char*)((__int64)&lframe) + 36) = (int)((unsigned int)(v1034));
            t8 = (unsigned char)((unsigned char)(v1036) & (unsigned char)1);
            if (t8 == (unsigned char)0) {
                v1037 = (unsigned int)(v1036 | (unsigned int)1);
                v1038 = (__int64)((__int64)DAT_142c4bb83);
                v1039 = (__int64)((__int64)DAT_1458d4170);
                *(int*)DAT_1458d4178 = (int)(v1037);
                FUN_141b41d40((__int64)(v1039), (__int64)(v1038));
                atexit((void(*)())(void*)DAT_142b57d10);
            }
            v1067 = (__int64)((__int64)DAT_1458d4170);
            v1068 = (__int64)((__int64)&lframe + (__int64)40);
            FUN_141b41d70((__int64)(v1068), (__int64)(v1067));
            v1082 = (unsigned int)((unsigned int)0);
            v1083 = (__int64)((__int64)DAT_142d1e238);
            v1084 = (float)((float)0);
            v1085 = (__int64)((__int64)&lframe);
            v1086 = (unsigned int)(v1082 + (unsigned int)2);
            v1087 = (unsigned int)((unsigned int)0);
            (&((IntField*)((char*)&lframe + 48))->value)[0] = -1;
            *(unsigned char*)((char*)((__int64)&lframe) + 52) = (unsigned char)((unsigned char)(v1034));
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1083);
            *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1034);
            *(int*)((char*)((__int64)&lframe) + 16) = (int)((unsigned int)(v1034));
            FUN_141b2d050((void*)&lframe, (int)((int)(v1086)), (int)((int)(v1087)), (int)((int)(v1082)), (float)(v1084), (float)(v1084));
            v1105 = (__int64)FUN_1412ac430();
            v1114 = (__int64)((__int64)&lframe + (__int64)40);
            v1115 = (__int64)(v1105);
            FUN_141b41ed0((__int64)(v1114), (__int64)(v1115));
            v1129 = (__int64)(*(__int64*)((char*)(a0) + 80));
            v1130 = (__int64)((__int64)&lframe);
            v1131 = (__int64)(*(__int64*)((char*)(v1129)));
            ((vc0*)(v1129))->s8((__int64)(v1130));
            v1145 = (__int64)((__int64)&lframe + (__int64)40);
            FUN_141b41e60((__int64)(v1145));
            goto L1412a7dde;
        }
        v1005 = (__int64)((__int64)(*(__int64*)DAT_1458d0898));
    }
    v1163 = (__int64)FUN_14204bc10();
    v1172 = (__int64)(v1005);
    v1173 = (__int64)(v1163);
    v1178 = (unsigned char)FUN_142042160((__int64)(v1172), (__int64)(v1173));
    if (v1178 != (unsigned char)0) {
        v1187 = (__int64)((__int64)(*(__int64*)DAT_1458d0ac8));
        if (v1187 == (__int64)0) goto L1412a7dde;
        v1192 = (__int64)FUN_14204bc10();
        v1201 = (unsigned int)((int)1);
        v1202 = (__int64)(v1187);
        v1203 = (__int64)(v1192);
        FUN_14204cb90((__int64)(v1202), (__int64)(v1203), (int)((int)(v1201)));
        goto L1412a7dde;
    }
    FUN_140b7f980();
    L1412a7dde:;
    v1230 = (__int64)((__int64)(*(__int64*)DAT_145adc2e0));
    (&appPausedEvent.flag)[0] = 1;
    if (v1230 == (__int64)0) {
        v1232 = (__int64)((__int64)(*(__int64*)DAT_1458cec18));
        v1233 = (__int64)((__int64)DAT_145adc2f0);
        v1234 = (__int64)(v1232 + (__int64)16);
        v1230 = (__int64)FUN_1412a9780((__int64)(v1233), (__int64)(v1234));
        *(__int64*)DAT_145adc2e0 = (__int64)(v1230);
    }
    v1247 = (__int64)(v1230 + (__int64)16);
    v1248 = (__int64)((__int64)&appPausedEvent);
    v1003 = (__int64)FUN_1412aba50((__int64)(v1247), (__int64)(v1248));
    L1412a7e29:;
    return (__int64)(v1003);
}
}   // namespace f4m_1412a7c50

// @f4 0x1412a7fa0
namespace f4m_1412a7fa0 {
extern void* DAT_142c4a948;
uint32_t FUN_141b10d80(void* pBase, void* pFunctor, uint32_t uiCount, uint32_t uiElemSize);

struct Functor_1412a7fa0
{
	void* m_o0;
	void* m_o8;
};

struct Elem_1412a7fa0
{
	uint8_t m_o0[8];
	uint8_t m_o8;
};

struct Array_1412a7fa0
{
	Elem_1412a7fa0** m_o0;
	uint32_t m_o8;
	uint32_t m_oc;
	uint8_t m_o10[1];
};

struct Outer_1412a7fa0
{
	uint8_t m_o0[0x18];
	Array_1412a7fa0 m_o18;
};

void FUN_1412a7fa0(Outer_1412a7fa0* pThis, Elem_1412a7fa0* pElem)
{
	if (!pElem)
	{
		return;
	}

	pElem->m_o8 = 1;
	Array_1412a7fa0* pArr = &pThis->m_o18;
	Functor_1412a7fa0 functor;
	functor.m_o0 = &DAT_142c4a948;
	functor.m_o8 = pArr;

	uint32_t idx = FUN_141b10d80(pArr->m_o10, &functor, pArr->m_o8, 8);
	if (idx != (uint32_t)-1)
	{
		Elem_1412a7fa0** pSlot = &pArr->m_o0[idx];
		if (pSlot)
		{
			*pSlot = pElem;
		}
	}
}
}   // namespace f4m_1412a7fa0
