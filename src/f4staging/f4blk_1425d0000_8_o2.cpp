// src/f4staging/f4blk_1425d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xutility>
#include "MemoryManager.h"
#include <xmemory>
#include <memory>
#include <stdint.h>
#include <vector>

// @f4 0x1425d8000
namespace f4m_1425d8000 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d8000(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8000

// @f4 0x1425d8010
namespace f4m_1425d8010 {
// std::_Func_impl holding a BSPlatform::BNetResult(uint64_t) completion lambda.
class BNetResultCallbackImpl_95f5adb3 {
public:
    const void* _Get() const;

    const void* const* vtable; // 00
    void* callable;            // 08 (the stored lambda)
};

// src: RTTI std::_Func_impl<...BNetResult...>::_Get (virtual slot 6): address of the stored callable
const void* BNetResultCallbackImpl_95f5adb3::_Get() const
{
    return &callable;
}
}   // namespace f4m_1425d8010

// @f4 0x1425d8020
namespace f4m_1425d8020 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d8020(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8020

// @f4 0x1425d8030
namespace f4m_1425d8030 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d8030(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8030

// @f4 0x1425d8040
namespace f4m_1425d8040 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d8040(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8040

// @f4 0x1425d8050
namespace f4m_1425d8050 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d8050(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8050

// @f4 0x1425d8060
namespace f4m_1425d8060 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d8060(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8060

// @f4 0x1425d8070
namespace f4m_1425d8070 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d8070(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8070

// @f4 0x1425d8080
namespace f4m_1425d8080 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d8080(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8080

// @f4 0x1425d8090
namespace f4m_1425d8090 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425d8090(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425d8090

// @f4 0x1425d80a0
namespace f4m_1425d80a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048938;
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

	FuncImpl* FUN_1425d80a0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d80a0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048938;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d80a0

// @f4 0x1425d8120
namespace f4m_1425d8120 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048af8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d8120(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048af8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8120

// @f4 0x1425d8190
namespace f4m_1425d8190 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_1430489f8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d8190(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_1430489f8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8190

// @f4 0x1425d8200
namespace f4m_1425d8200 {
// src: PC_PDB_2019 0x1425d8200

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);   // 0x141b0efd0
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return (MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);                 // 0x141b0f450
};

namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

// std::function storage as VC2012 lays it out: the local space, then the pointer to the implementation.
struct FuncBase_1425d8200 {
    virtual FuncBase_1425d8200* Copy(void* where) = 0;
    virtual void Delete(bool deallocate) = 0;
};

struct FunctionBase_1425d8200 {
    FunctionBase_1425d8200() {}
    ~FunctionBase_1425d8200()
    {
        if (impl != 0) {
            impl->Delete(!Local());
            impl = 0;
        }
    }

    void Set(FuncBase_1425d8200* value)
    {
        impl = value;
    }
    bool Local() const
    {
        return (void*)impl == (void*)&space;
    }
    void Reset(const FunctionBase_1425d8200& right)
    {
        if (right.impl == 0)
            Set(0);
        else if (right.Local())
            Set(right.impl->Copy((void*)&space));
        else
            Set(right.impl->Copy(0));
    }

    void* space[3];
    FuncBase_1425d8200* impl;
};

struct Function_1425d8200 : FunctionBase_1425d8200 {
    Function_1425d8200(const Function_1425d8200& right)
    {
        Reset(right);
    }
};

struct Lambda_1425d8200 {
    Function_1425d8200 next;
    unsigned __int64 value;
};


struct Callable_1425d8200 {
    Lambda_1425d8200 callee;
};

struct Allocator_1425d8200 {
    void* allocate(unsigned __int64 count)
    {
        void* ptr = MemoryManager::GetInstance()->Allocate(count * 0x38, 0, false);
        if (ptr == 0)
            std::_Xbad_alloc();
        return ptr;
    }
};

struct ImplBase_1425d8200 {
    ImplBase_1425d8200() {}
    virtual ~ImplBase_1425d8200();
};

struct FuncImpl_1425d8200 : ImplBase_1425d8200 {
    FuncImpl_1425d8200(Callable_1425d8200&& value, const Allocator_1425d8200& al = Allocator_1425d8200()) : callee(static_cast<Callable_1425d8200&&>(value)), alloc(al) {}

    virtual ~FuncImpl_1425d8200();

    Callable_1425d8200 callee;
    Allocator_1425d8200 alloc;
};

void* FUN_1425d8200(FuncImpl_1425d8200* self, void* where)
{
    if (where == 0)
        where = self->alloc.allocate(1);
    ::new (where) FuncImpl_1425d8200(static_cast<Callable_1425d8200&&>(self->callee));
    return where;
}
}   // namespace f4m_1425d8200

// @f4 0x1425d82c0
namespace f4m_1425d82c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048bb8;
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

	FuncImpl* FUN_1425d82c0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d82c0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048bb8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d82c0

// @f4 0x1425d8340
namespace f4m_1425d8340 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048c38;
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

	FuncImpl* FUN_1425d8340(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d8340(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048c38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8340

// @f4 0x1425d83c0
namespace f4m_1425d83c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048b78;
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

	FuncImpl* FUN_1425d83c0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d83c0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048b78;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d83c0

// @f4 0x1425d8440
namespace f4m_1425d8440 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048d38;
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

	FuncImpl* FUN_1425d8440(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d8440(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048d38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8440

// @f4 0x1425d84c0
namespace f4m_1425d84c0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048a38;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d84c0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048a38;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d84c0

// @f4 0x1425d8530
namespace f4m_1425d8530 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048b38;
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

	FuncImpl* FUN_1425d8530(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d8530(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048b38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8530

// @f4 0x1425d85b0
namespace f4m_1425d85b0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048ab8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d85b0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048ab8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d85b0

// @f4 0x1425d8620
namespace f4m_1425d8620 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048a78;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d8620(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048a78;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8620

// @f4 0x1425d8690
namespace f4m_1425d8690 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048978;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d8690(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048978;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8690

// @f4 0x1425d8700
namespace f4m_1425d8700 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048d78;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d8700(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048d78;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d8700

// @f4 0x1425d8770
namespace f4m_1425d8770 {
struct MemoryManager;
struct RequestContext;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_143048db8[];

void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);

struct CompletionCallable {
    const void* dispatch;
    RequestContext* context;
    size_t allocatorState;

    explicit CompletionCallable(const CompletionCallable& source)
        : dispatch(DAT_143048db8), context(source.context)
    {
    }
};

CompletionCallable* FUN_1425d8770(const CompletionCallable* source, void* storage)
{
    if (!storage) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(CompletionCallable), 0, false);
        if (!storage)
            std::_Xbad_alloc();
    }
    return new (storage) CompletionCallable(*source);
}
}   // namespace f4m_1425d8770

// @f4 0x1425d87e0
namespace f4m_1425d87e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048bf8;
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

	FuncImpl* FUN_1425d87e0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d87e0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048bf8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d87e0

// @f4 0x1425d8860
namespace f4m_1425d8860 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048df8;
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

	FuncImpl* FUN_1425d8860(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d8860(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048df8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8860

// @f4 0x1425d88e0
namespace f4m_1425d88e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430489b8;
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

	FuncImpl* FUN_1425d88e0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d88e0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430489b8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d88e0

// @f4 0x1425d8a30
namespace f4m_1425d8a30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048c78;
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

	FuncImpl* FUN_1425d8a30(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d8a30(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048c78;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d8a30

// @f4 0x1425d8ab0
namespace f4m_1425d8ab0 {
class Impl_1425d8ab0
{
public:
    virtual void Unknown00();
    virtual Impl_1425d8ab0* Copy(void* buffer);                 // slot 1 (0x08)
    virtual Impl_1425d8ab0* CopyHeap();
    virtual void Move(void* buffer);
    virtual void Destroy(bool freeMemory);                      // slot 4 (0x20)
};

struct Function_1425d8ab0
{
    char buffer[0x18];
    Impl_1425d8ab0* impl;       // 0x18

    void FUN_1425d8ab0(Function_1425d8ab0* other);
};

void Function_1425d8ab0::FUN_1425d8ab0(Function_1425d8ab0* other)
{
    if (!other->impl)
    {
        impl = 0;
    }
    else if (other->impl == (Impl_1425d8ab0*)other)
    {
        impl = other->impl->Copy(this);
        if (other->impl)
        {
            other->impl->Destroy(other->impl != (Impl_1425d8ab0*)other);
            other->impl = 0;
        }
    }
    else
    {
        impl = other->impl;
        other->impl = 0;
    }
}
}   // namespace f4m_1425d8ab0

// @f4 0x1425d8b30
namespace f4m_1425d8b30 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void FUN_1425d8b30(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_1425d8b30

// @f4 0x1425d8bb0
namespace f4m_1425d8bb0 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void FUN_1425d8bb0(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_1425d8bb0

// @f4 0x1425d8c30
namespace f4m_1425d8c30 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void FUN_1425d8c30(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_1425d8c30

// @f4 0x1425d8cb0
namespace f4m_1425d8cb0 {
// src: reasoned name

extern unsigned char DAT_1438b2b40[];

void* FUN_1425d8cb0()
{
    return DAT_1438b2b40;
}
}   // namespace f4m_1425d8cb0

// @f4 0x1425d8cc0
namespace f4m_1425d8cc0 {
// src: reasoned name

extern unsigned char DAT_1438b2d00[];

void* FUN_1425d8cc0()
{
    return DAT_1438b2d00;
}
}   // namespace f4m_1425d8cc0

// @f4 0x1425d8cd0
namespace f4m_1425d8cd0 {
// src: reasoned name

extern unsigned char DAT_1438b2c00[];

void* FUN_1425d8cd0()
{
    return DAT_1438b2c00;
}
}   // namespace f4m_1425d8cd0

// @f4 0x1425d8ce0
namespace f4m_1425d8ce0 {
// src: reasoned name

extern unsigned char DAT_1438b2f00[];

void* FUN_1425d8ce0()
{
    return DAT_1438b2f00;
}
}   // namespace f4m_1425d8ce0

// @f4 0x1425d8cf0
namespace f4m_1425d8cf0 {
// src: reasoned name

extern unsigned char DAT_1438b2dc0[];

void* FUN_1425d8cf0()
{
    return DAT_1438b2dc0;
}
}   // namespace f4m_1425d8cf0

// @f4 0x1425d8d00
namespace f4m_1425d8d00 {
// src: reasoned name

extern unsigned char DAT_1438b2e40[];

void* FUN_1425d8d00()
{
    return DAT_1438b2e40;
}
}   // namespace f4m_1425d8d00

// @f4 0x1425d8d10
namespace f4m_1425d8d10 {
// src: reasoned name

extern unsigned char DAT_1438b2d80[];

void* FUN_1425d8d10()
{
    return DAT_1438b2d80;
}
}   // namespace f4m_1425d8d10

// @f4 0x1425d8d20
namespace f4m_1425d8d20 {
// src: reasoned name

extern unsigned char DAT_1438b2f40[];

void* FUN_1425d8d20()
{
    return DAT_1438b2f40;
}
}   // namespace f4m_1425d8d20

// @f4 0x1425d8d30
namespace f4m_1425d8d30 {
// src: reasoned name

extern unsigned char DAT_1438b2c40[];

void* FUN_1425d8d30()
{
    return DAT_1438b2c40;
}
}   // namespace f4m_1425d8d30

// @f4 0x1425d8d40
namespace f4m_1425d8d40 {
// src: RTTI â€” type descriptor ??_R0?AV<lambda_72b2a86752ade662ef1830fca3318a49>@@@8
// std::_Func_impl::_Target_type(): hands back the stored callable's type descriptor.
extern "C" const char DAT_1438b2d40;

const char* FUN_1425d8d40()
{
    return &DAT_1438b2d40;
}
}   // namespace f4m_1425d8d40

// @f4 0x1425d8d50
namespace f4m_1425d8d50 {
// src: reasoned name

extern unsigned char DAT_1438b2cc0[];

void* FUN_1425d8d50()
{
    return DAT_1438b2cc0;
}
}   // namespace f4m_1425d8d50

// @f4 0x1425d8d60
namespace f4m_1425d8d60 {
// src: reasoned name

extern unsigned char DAT_1438b2c80[];

void* FUN_1425d8d60()
{
    return DAT_1438b2c80;
}
}   // namespace f4m_1425d8d60

// @f4 0x1425d8d70
namespace f4m_1425d8d70 {
// src: reasoned name

extern unsigned char DAT_1438b2b80[];

void* FUN_1425d8d70()
{
    return DAT_1438b2b80;
}
}   // namespace f4m_1425d8d70

// @f4 0x1425d8d80
namespace f4m_1425d8d80 {
// src: reasoned name

extern unsigned char DAT_1438b2f80[];

void* FUN_1425d8d80()
{
    return DAT_1438b2f80;
}
}   // namespace f4m_1425d8d80

// @f4 0x1425d8d90
namespace f4m_1425d8d90 {
// src: reasoned name

extern unsigned char DAT_1438b2fc0[];

void* FUN_1425d8d90()
{
    return DAT_1438b2fc0;
}
}   // namespace f4m_1425d8d90

// @f4 0x1425d8da0
namespace f4m_1425d8da0 {
// src: reasoned name

extern unsigned char DAT_1438b2e00[];

void* FUN_1425d8da0()
{
    return DAT_1438b2e00;
}
}   // namespace f4m_1425d8da0

// @f4 0x1425d8db0
namespace f4m_1425d8db0 {
// src: reasoned name

extern unsigned char DAT_1438b3000[];

void* FUN_1425d8db0()
{
    return DAT_1438b3000;
}
}   // namespace f4m_1425d8db0

// @f4 0x1425d8dc0
namespace f4m_1425d8dc0 {
// src: reasoned name

extern unsigned char DAT_1438b2bc0[];

void* FUN_1425d8dc0()
{
    return DAT_1438b2bc0;
}
}   // namespace f4m_1425d8dc0

// @f4 0x1425d8dd0
namespace f4m_1425d8dd0 {
// src: reasoned name

extern unsigned char DAT_1438b2ec0[];

void* FUN_1425d8dd0()
{
    return DAT_1438b2ec0;
}
}   // namespace f4m_1425d8dd0

// @f4 0x1425d8de0
namespace f4m_1425d8de0 {
// src: reasoned name

extern unsigned char DAT_1438b2e80[];

void* FUN_1425d8de0()
{
    return DAT_1438b2e80;
}
}   // namespace f4m_1425d8de0

// @f4 0x1425d8df0
namespace f4m_1425d8df0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425d8df0(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d8df0

// @f4 0x1425d8e60
namespace f4m_1425d8e60 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d8e60(GameAllocator*, size_t count)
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
}   // namespace f4m_1425d8e60

// @f4 0x1425d8ed0
namespace f4m_1425d8ed0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_1425d8ed0(GameAllocator*, size_t count)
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
}   // namespace f4m_1425d8ed0

// @f4 0x1425d8f40
namespace f4m_1425d8f40 {
// FUN_1425d8f40: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425d8f40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425d8f40(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425d8f40 {
    Item_1425d8f40* FUN_1425d8f40(size_t a_count);
};

Item_1425d8f40* Allocator_1425d8f40::FUN_1425d8f40(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425d8f40) < a_count ||
               (block = HeapAllocate_1425d8f40(a_count * sizeof(Item_1425d8f40))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425d8f40*>(block);
}
}   // namespace f4m_1425d8f40

// @f4 0x1425d8fb0
namespace f4m_1425d8fb0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425d8fb0(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425d8fb0
