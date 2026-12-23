// src/f4staging/f4blk_140b70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x140b7a030
namespace f4m_140b7a030 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20d68;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b7a030(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20d68;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b7a030

// @f4 0x140b7a0a0
namespace f4m_140b7a0a0 {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct BNetUserContentArrayCallbackFuncImpl
{
    virtual BNetUserContentArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetUserContentArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* contents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetUserContentArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetUserContentArrayCallbackFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140b7a0a0

// @f4 0x140b7a100
namespace f4m_140b7a100 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_141b0f450(unsigned char* initState, unsigned* fence);
extern void FUN_141b0f2e0(unsigned char* buffer, void* object, bool deallocate);

struct FuncImpl {
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void destroy(int flag) = 0;

	void FUN_140b7a100(bool deallocate);
};

void FuncImpl::FUN_140b7a100(bool deallocate)
{
	destroy(0);
	if (deallocate)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(DAT_1438cc980, this, false);
	}
}
}   // namespace f4m_140b7a100

// @f4 0x140b7a160
namespace f4m_140b7a160 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void FUN_140b7a160(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b7a160

// @f4 0x140b7a180
namespace f4m_140b7a180 {
struct Thunk
{
	void* pA;
	void (*pFunc)(int, void*, void*);
};

void FUN_140b7a180(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}
}   // namespace f4m_140b7a180

// @f4 0x140b7a1a0
namespace f4m_140b7a1a0 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140b7a1a0;

UnkObject_140b7a1a0* FUN_140b7a1a0(UnkObject_140b7a1a0* self)
{
    return self;
}
}   // namespace f4m_140b7a1a0

// @f4 0x140b7a1b0
namespace f4m_140b7a1b0 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140b7a1a0;

UnkObject_140b7a1a0* FUN_140b7a1b0(UnkObject_140b7a1a0* self)
{
    return self;
}
}   // namespace f4m_140b7a1b0

// @f4 0x140b7a1c0
namespace f4m_140b7a1c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140b7a1c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b7a1c0

// @f4 0x140b7a1d0
namespace f4m_140b7a1d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140b7a1d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140b7a1d0

// @f4 0x140b7a1e0
namespace f4m_140b7a1e0 {
// std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64,
//     BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> const &>::_Local
// The stored callable pointer (_Impl, at offset 0x18) still points at the
// wrapper itself while the wrapper is empty.
struct FuncClassImpl { // src: PDB 1.10.155
    void* cqEmpty0;
    void* cqEmpty8;
    void* cqEmpty10;
    void* impl; // src: PDB 1.10.155
};

// src: PDB 1.10.155
bool FUN_140b7a1e0(const FuncClassImpl* wrapper)
{
    return wrapper->impl == wrapper;
}
}   // namespace f4m_140b7a1e0

// @f4 0x140b7a1f0
namespace f4m_140b7a1f0 {
class NiPointer {
public:
    bool FUN_140b7a1f0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_140b7a1f0()
{
    return pointer == this;
}
}   // namespace f4m_140b7a1f0

// @f4 0x140b7a200
namespace f4m_140b7a200 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20da8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b7a200(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20da8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b7a200

// @f4 0x140b7a270
namespace f4m_140b7a270 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142d20d68;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_140b7a270(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142d20d68;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_140b7a270

// @f4 0x140b7a300
namespace f4m_140b7a300 {
extern char DAT_14377ffb0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b7a300() const;
};

const void* BGSProcedureRangeExecState::FUN_140b7a300() const
{
    return &DAT_14377ffb0;
}
}   // namespace f4m_140b7a300

// @f4 0x140b7a310
namespace f4m_140b7a310 {
extern char DAT_14377ff60;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140b7a310() const;
};

const void* BGSProcedureRangeExecState::FUN_140b7a310() const
{
    return &DAT_14377ff60;
}
}   // namespace f4m_140b7a310

// @f4 0x140b7a320
namespace f4m_140b7a320 {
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
void FUN_140b7a320(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b7a320

// @f4 0x140b7a350
namespace f4m_140b7a350 {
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
void FUN_140b7a350(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b7a350

// @f4 0x140b7a380
namespace f4m_140b7a380 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b7a380(GameAllocator*, size_t count)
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
}   // namespace f4m_140b7a380

// @f4 0x140b7a3f0
namespace f4m_140b7a3f0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_140b7a3f0(GameAllocator*, size_t count)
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
}   // namespace f4m_140b7a3f0

// @f4 0x140b7a4a0
namespace f4m_140b7a4a0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a4a0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b7a4a0(Owner_140b7a4a0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a4a0

// @f4 0x140b7a4c0
namespace f4m_140b7a4c0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a4c0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b7a4c0(Owner_140b7a4c0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a4c0

// @f4 0x140b7a4e0
namespace f4m_140b7a4e0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a4e0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b7a4e0(Owner_140b7a4e0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a4e0

// @f4 0x140b7a500
namespace f4m_140b7a500 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a500 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b7a500(Owner_140b7a500* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a500

// @f4 0x140b7a520
namespace f4m_140b7a520 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a520 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b7a520(Owner_140b7a520* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a520

// @f4 0x140b7a540
namespace f4m_140b7a540 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a540 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b7a540(Owner_140b7a540* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a540

// @f4 0x140b7a560
namespace f4m_140b7a560 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7a560 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b7a560(Owner_140b7a560* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7a560

// @f4 0x140b7a580
namespace f4m_140b7a580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b7a580(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b7a580

// @f4 0x140b7a5c0
namespace f4m_140b7a5c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b7a5c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b7a5c0

// @f4 0x140b7a660
namespace f4m_140b7a660 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140b7a660(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_140b7a660

// @f4 0x140b7a680
namespace f4m_140b7a680 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* FUN_140b7a680(SourceContainer* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        *dest = 0;
        return dest;
    }

    uint64_t val = self->unk00 + (static_cast<uint64_t>(self->unk10) * 0x158);
    *dest = val;
    return dest;
}
}   // namespace f4m_140b7a680

// @f4 0x140b7a6b0
namespace f4m_140b7a6b0 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* FUN_140b7a6b0(SourceContainer* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        *dest = 0;
        return dest;
    }

    uint64_t val = self->unk00 + (static_cast<uint64_t>(self->unk10) * 0x158);
    *dest = val;
    return dest;
}
}   // namespace f4m_140b7a6b0

// @f4 0x140b7a6e0
namespace f4m_140b7a6e0 {
uint64_t FUN_140b7a6e0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) * 0x58) + value2);
    return arg2;
}
}   // namespace f4m_140b7a6e0

// @f4 0x140b7a700
namespace f4m_140b7a700 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* FUN_140b7a700(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {
        
        
        
        
        
        
        
        
        
        
        
        
        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];
        
        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace f4m_140b7a700

// @f4 0x140b7a730
namespace f4m_140b7a730 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* FUN_140b7a730(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {
        
        
        
        
        
        
        
        
        
        
        
        
        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];
        
        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace f4m_140b7a730

// @f4 0x140b7a760
namespace f4m_140b7a760 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* FUN_140b7a760(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {
        
        
        
        
        
        
        
        
        
        
        
        
        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];
        
        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace f4m_140b7a760

// @f4 0x140b7a790
namespace f4m_140b7a790 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140b7a790(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140b7a790

// @f4 0x140b7a7b0
namespace f4m_140b7a7b0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140b7a7b0(void **item);
};

bool HolderStub::FUN_140b7a7b0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140b7a7b0

// @f4 0x140b7a7f0
namespace f4m_140b7a7f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140b7a7f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140b7a7f0

// @f4 0x140b7a800
namespace f4m_140b7a800 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b7a800(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b7a800

// @f4 0x140b7a850
namespace f4m_140b7a850 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_140b7a850(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kindStep = 0x10000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (((kind - kindStep) & ~kindStep) == 0)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140b7a850

// @f4 0x140b7abf0
namespace f4m_140b7abf0 {
class BSFixedString;

// src: modding community (UI: the menu manager; FUN_142042160 is UI::GetMenuOpen)
class UI {
public:
    bool FUN_142042160(const BSFixedString& menu);
};

extern UI* DAT_1458d0898;  // the UI singleton (modding community: UI::GetSingleton)

// src: modding community (UIMessageQueue; FUN_14204cb90 is AddMessage)
class UIMessageQueue {
public:
    void FUN_14204cb90(const BSFixedString& menu, uint32_t type);
};

extern UIMessageQueue* DAT_1458d0ac8;  // the UI message queue (modding community: UIMessageQueue::GetSingleton)

// src: reasoned layout from this function: the menu event (the menu's name first)
struct MultiActivateMenuEvent {
    const void* menuName;   // 00 (a BSFixedString)
};

class MultiActivateManager;
const BSFixedString& FUN_14204baf0();                 // the multi-activate menu's name
bool FUN_140b7bc80();                                 // whether the menu stays up
void FUN_140b7b6e0(MultiActivateManager* manager);    // clears the manager's choices

// src: RTTI (slot 1 of MultiActivateManager's vtable, its event sink); the function's name is not known. For an
// event about another menu, unless the menu stays up, clears the choices and hides the open multi-activate menu
// (message 3). Continues the event chain (0).
uint32_t FUN_140b7abf0(MultiActivateManager* manager, const MultiActivateMenuEvent* event)
{
    if (event->menuName != *reinterpret_cast<const void* const*>(&FUN_14204baf0()) && !FUN_140b7bc80()) {
        FUN_140b7b6e0(manager);
        UI* ui = DAT_1458d0898;
        if (ui->FUN_142042160(FUN_14204baf0())) {
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->FUN_14204cb90(FUN_14204baf0(), 3);
        }
    }
    return 0;
}
}   // namespace f4m_140b7abf0
