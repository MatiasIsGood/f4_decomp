// src/f4staging/f4blk_141440000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1414455a0
namespace f4m_1414455a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142db0ea8[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0e470(void*);
void* FUN_141b13f70(void*, int, int);
void FUN_141b41d70(void*, void*, void*);

static inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

static inline void* AllocateCopy()
{
    void* heap = FUN_141b0e470(GetMemoryManager());
    return FUN_141b13f70(heap, 0x20, 8);
}

struct Scratch
{
    volatile int value;
};

struct FixedString
{
    void* entry;

    FixedString(const FixedString& src)
    {
        typedef void (*CopyString)(void*, void*);
        reinterpret_cast<CopyString>(&FUN_141b41d70)(
            this, const_cast<FixedString*>(&src));
    }
};

struct Callable
{
    FixedString name;
    void* capture;
};

struct ObjectHeader
{
    void* vftable;

    ObjectHeader()
    {
        ((void**)this)[0] = (void*)&DAT_142db0ea8;
    }
};

struct Object
{
    ObjectHeader header;
    Callable callable;

    Object(const Object& src) : header(), callable(src.callable)
    {
    }

    Object* FUN_1414455a0(void* _Ptr) const;
};

Object* Object::FUN_1414455a0(void* _Ptr) const
{
    Scratch scratch;
    scratch.value = 0;

    if (_Ptr != nullptr || (_Ptr = AllocateCopy()) != nullptr)
        ::new (_Ptr) Object(*this);

    return static_cast<Object*>(_Ptr);
}
}   // namespace f4m_1414455a0

// @f4 0x141445fd0
namespace f4m_141445fd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142db0ea8[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0e470(void*);
void* FUN_141b13f70(void*, int, int);
void FUN_141b41d70(void*, void*, void*);

static inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

static inline void* AllocateCopy()
{
    void* heap = FUN_141b0e470(GetMemoryManager());
    return FUN_141b13f70(heap, 0x20, 8);
}

struct Scratch
{
    volatile int value;
};

struct FixedString
{
    void* entry;

    FixedString(const FixedString& src)
    {
        typedef void (*CopyString)(void*, void*);
        reinterpret_cast<CopyString>(&FUN_141b41d70)(
            this, const_cast<FixedString*>(&src));
    }
};

struct Callable
{
    FixedString name;
    void* capture;
};

struct ObjectHeader
{
    void* vftable;

    ObjectHeader()
    {
        ((void**)this)[0] = (void*)&DAT_142db0ea8;
    }
};

struct Object
{
    ObjectHeader header;
    Callable callable;

    Object(const Object& src) : header(), callable(src.callable)
    {
    }

    Object* FUN_141445fd0(void* _Ptr) const;
};

Object* Object::FUN_141445fd0(void* _Ptr) const
{
    Scratch scratch;
    scratch.value = 0;

    if (_Ptr != nullptr || (_Ptr = AllocateCopy()) != nullptr)
        ::new (_Ptr) Object(*this);

    return static_cast<Object*>(_Ptr);
}
}   // namespace f4m_141445fd0
