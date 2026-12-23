// src/f4staging/f4blk_142780000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142783020
namespace f4m_142783020 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_6cc2429acefb064b213f994ad5fddc0f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_6cc2429a : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_6cc2429a* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_6cc2429a...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_6cc2429a* CachedErrorMessageImpl_6cc2429a::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_6cc2429a::~CachedErrorMessageImpl_6cc2429a();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783020

// @f4 0x142783090
namespace f4m_142783090 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_713d9943db73cdb801da7341722ad9a2>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_713d9943 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_713d9943* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_713d9943...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_713d9943* CachedErrorMessageImpl_713d9943::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_713d9943::~CachedErrorMessageImpl_713d9943();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783090

// @f4 0x142783100
namespace f4m_142783100 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_71627b815f4f38b6c6be3e97252d45c2>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_71627b81 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_71627b81* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_71627b81...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_71627b81* CachedErrorMessageImpl_71627b81::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_71627b81::~CachedErrorMessageImpl_71627b81();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783100

// @f4 0x142783170
namespace f4m_142783170 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_732bf4c600b98afda8ae4eec4b5d487b>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_732bf4c6 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_732bf4c6* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_732bf4c6...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_732bf4c6* CachedErrorMessageImpl_732bf4c6::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_732bf4c6::~CachedErrorMessageImpl_732bf4c6();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783170

// @f4 0x1427831e0
namespace f4m_1427831e0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_7aeb830e2d5a2876b47cd3b64d2d2a89>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_7aeb830e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_7aeb830e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_7aeb830e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_7aeb830e* CachedErrorMessageImpl_7aeb830e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_7aeb830e::~CachedErrorMessageImpl_7aeb830e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427831e0

// @f4 0x142783250
namespace f4m_142783250 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_7b19da4d437f57776c7d00a2899d07d0>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_7b19da4d : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_7b19da4d* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_7b19da4d...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_7b19da4d* CachedErrorMessageImpl_7b19da4d::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_7b19da4d::~CachedErrorMessageImpl_7b19da4d();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783250

// @f4 0x1427832c0
namespace f4m_1427832c0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_7ee7fcb491e4741902b16b8f32a92ecc>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_7ee7fcb4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_7ee7fcb4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_7ee7fcb4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_7ee7fcb4* CachedErrorMessageImpl_7ee7fcb4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_7ee7fcb4::~CachedErrorMessageImpl_7ee7fcb4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427832c0

// @f4 0x142783330
namespace f4m_142783330 {
// Deleting destructor of a cached script error message: releases the owned
// message storage, restores the base interface vtable and frees the block when
// the caller asks for deletion.

void FUN_141b41e60(void* storage);
void FUN_14270a140(void* object);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;

void* FUN_142783330(void* object, unsigned int flags)
{
    FUN_141b41e60((char*)object + 0x10);
    FUN_14270a140(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142783330

// @f4 0x1427833a0
namespace f4m_1427833a0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_87f131a239ae71be3ebd263eba470384>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_87f131a2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_87f131a2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_87f131a2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_87f131a2* CachedErrorMessageImpl_87f131a2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_87f131a2::~CachedErrorMessageImpl_87f131a2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427833a0

// @f4 0x142783410
namespace f4m_142783410 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_8862c08c46909a23cce8d7a33c40ca38>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_8862c08c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_8862c08c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_8862c08c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_8862c08c* CachedErrorMessageImpl_8862c08c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_8862c08c::~CachedErrorMessageImpl_8862c08c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783410

// @f4 0x142783480
namespace f4m_142783480 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_8f75d0740b5c1921ac319b8ae7fec9d8>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_8f75d074 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_8f75d074* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_8f75d074...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_8f75d074* CachedErrorMessageImpl_8f75d074::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_8f75d074::~CachedErrorMessageImpl_8f75d074();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783480

// @f4 0x1427834f0
namespace f4m_1427834f0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_8faa52d4c5f0e81430a0b2e043af530b>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_8faa52d4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_8faa52d4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_8faa52d4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_8faa52d4* CachedErrorMessageImpl_8faa52d4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_8faa52d4::~CachedErrorMessageImpl_8faa52d4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427834f0

// @f4 0x142783560
namespace f4m_142783560 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_9685fa74d0b4cd35e0a012cb13d9f54f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_9685fa74 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_9685fa74* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_9685fa74...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_9685fa74* CachedErrorMessageImpl_9685fa74::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_9685fa74::~CachedErrorMessageImpl_9685fa74();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783560

// @f4 0x1427835d0
namespace f4m_1427835d0 {
struct MemoryManager;
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

struct CachedErrorMessage
{
    void* vtable;
    uint32_t referenceCount;
    FixedString message;

    CachedErrorMessage* FUN_1427835d0(uint32_t deletionFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(FixedString* string);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

CachedErrorMessage* CachedErrorMessage::FUN_1427835d0(uint32_t deletionFlags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427835d0

// @f4 0x142783640
namespace f4m_142783640 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a13136b083e1b826292356e960a4a3b3>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a13136b0 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a13136b0* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a13136b0...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a13136b0* CachedErrorMessageImpl_a13136b0::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a13136b0::~CachedErrorMessageImpl_a13136b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783640

// @f4 0x1427836b0
namespace f4m_1427836b0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_aa90b4a2ed4bb178d0cb7ef422babf77>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_aa90b4a2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_aa90b4a2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_aa90b4a2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_aa90b4a2* CachedErrorMessageImpl_aa90b4a2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_aa90b4a2::~CachedErrorMessageImpl_aa90b4a2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427836b0

// @f4 0x142783720
namespace f4m_142783720 {
struct MemoryManager;
struct ManagedObject;
struct FixedString
{
    const char* text;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b41e60(FixedString* name);
void FUN_14270a140(ManagedObject* object);

struct ManagedObject
{
    void* dispatch;
    uint64_t state;
    FixedString name;

    ManagedObject* FUN_142783720(uint32_t flags);
};

ManagedObject* ManagedObject::FUN_142783720(uint32_t flags)
{
    FUN_141b41e60(&name);
    FUN_14270a140(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142783720

// @f4 0x142783790
namespace f4m_142783790 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_b223b0b06990ca72d0f0d072b1d5d19a>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_b223b0b0 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_b223b0b0* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_b223b0b0...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_b223b0b0* CachedErrorMessageImpl_b223b0b0::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_b223b0b0::~CachedErrorMessageImpl_b223b0b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783790

// @f4 0x142783800
namespace f4m_142783800 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_b27aa35e62aed7fdf548ae3121233188>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_b27aa35e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_b27aa35e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_b27aa35e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_b27aa35e* CachedErrorMessageImpl_b27aa35e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_b27aa35e::~CachedErrorMessageImpl_b27aa35e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783800

// @f4 0x142783870
namespace f4m_142783870 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_b32fc1eceb5384f98388d8230715e120>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_b32fc1ec : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_b32fc1ec* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_b32fc1ec...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_b32fc1ec* CachedErrorMessageImpl_b32fc1ec::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_b32fc1ec::~CachedErrorMessageImpl_b32fc1ec();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783870

// @f4 0x1427838e0
namespace f4m_1427838e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1427838e0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1427838e0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1427838e0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1427838e0* CachedErrorMessageImpl1427838e0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427838e0

// @f4 0x142783950
namespace f4m_142783950 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_bd382ebe2d29447078b65b1df3fa26c1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_bd382ebe : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_bd382ebe* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_bd382ebe...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_bd382ebe* CachedErrorMessageImpl_bd382ebe::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_bd382ebe::~CachedErrorMessageImpl_bd382ebe();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783950

// @f4 0x1427839c0
namespace f4m_1427839c0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_be5583c8170254d249223e895b42877f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_be5583c8 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_be5583c8* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_be5583c8...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_be5583c8* CachedErrorMessageImpl_be5583c8::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_be5583c8::~CachedErrorMessageImpl_be5583c8();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427839c0

// @f4 0x142783a30
namespace f4m_142783a30 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_c27e0645b30443d4ea5952b73f0bf516>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_c27e0645 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_c27e0645* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_c27e0645...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_c27e0645* CachedErrorMessageImpl_c27e0645::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_c27e0645::~CachedErrorMessageImpl_c27e0645();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783a30

// @f4 0x142783aa0
namespace f4m_142783aa0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_c78f3e46052c1effbaed723d3a0a4245>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_c78f3e46 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_c78f3e46* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_c78f3e46...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_c78f3e46* CachedErrorMessageImpl_c78f3e46::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_c78f3e46::~CachedErrorMessageImpl_c78f3e46();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783aa0

// @f4 0x142783b10
namespace f4m_142783b10 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_c940b58bab0630feeb6feb9d3751fdff>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_c940b58b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_c940b58b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_c940b58b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_c940b58b* CachedErrorMessageImpl_c940b58b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_c940b58b::~CachedErrorMessageImpl_c940b58b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783b10

// @f4 0x142783b80
namespace f4m_142783b80 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_cb6ba69900f6b169d1ff78cedb6e3c0b>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_cb6ba699 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_cb6ba699* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_cb6ba699...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_cb6ba699* CachedErrorMessageImpl_cb6ba699::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_cb6ba699::~CachedErrorMessageImpl_cb6ba699();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783b80

// @f4 0x142783bf0
namespace f4m_142783bf0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_d81cd7ed5ded28e18c4da6f6974c8c46>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_d81cd7ed : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_d81cd7ed* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_d81cd7ed...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_d81cd7ed* CachedErrorMessageImpl_d81cd7ed::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_d81cd7ed::~CachedErrorMessageImpl_d81cd7ed();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783bf0

// @f4 0x142783c60
namespace f4m_142783c60 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_db105bbcf6b344a998e2a712c4aaf918>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_db105bbc : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_db105bbc* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_db105bbc...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_db105bbc* CachedErrorMessageImpl_db105bbc::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_db105bbc::~CachedErrorMessageImpl_db105bbc();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783c60

// @f4 0x142783cd0
namespace f4m_142783cd0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_dc3cd416a2837e453f35a6b8fbc48ea4>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_dc3cd416 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_dc3cd416* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_dc3cd416...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_dc3cd416* CachedErrorMessageImpl_dc3cd416::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_dc3cd416::~CachedErrorMessageImpl_dc3cd416();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783cd0

// @f4 0x142783d40
namespace f4m_142783d40 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_de09c78a4229023cf45e56cac56fa01c>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_de09c78a : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_de09c78a* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_de09c78a...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_de09c78a* CachedErrorMessageImpl_de09c78a::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_de09c78a::~CachedErrorMessageImpl_de09c78a();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783d40

// @f4 0x142783db0
namespace f4m_142783db0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_df72233bb555817fc5d61a5aef375967>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_df72233b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_df72233b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_df72233b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_df72233b* CachedErrorMessageImpl_df72233b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_df72233b::~CachedErrorMessageImpl_df72233b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783db0

// @f4 0x142783e20
namespace f4m_142783e20 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e13128af6f1cec873d5fc795c32ab6f7>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e13128af : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e13128af* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e13128af...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e13128af* CachedErrorMessageImpl_e13128af::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e13128af::~CachedErrorMessageImpl_e13128af();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783e20

// @f4 0x142783e90
namespace f4m_142783e90 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e24d17b2ce5946d6143a7c8179e534a9>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e24d17b2 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e24d17b2* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e24d17b2...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e24d17b2* CachedErrorMessageImpl_e24d17b2::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e24d17b2::~CachedErrorMessageImpl_e24d17b2();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783e90

// @f4 0x142783f00
namespace f4m_142783f00 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e6f311dd80387ab27f02d6370d74f0fe>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e6f311dd : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e6f311dd* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e6f311dd...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e6f311dd* CachedErrorMessageImpl_e6f311dd::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e6f311dd::~CachedErrorMessageImpl_e6f311dd();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783f00

// @f4 0x142783f70
namespace f4m_142783f70 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e70861b18baf45189c3e68218d25319f>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e70861b1 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e70861b1* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e70861b1...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e70861b1* CachedErrorMessageImpl_e70861b1::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e70861b1::~CachedErrorMessageImpl_e70861b1();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783f70

// @f4 0x142783fe0
namespace f4m_142783fe0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_ea75c84e5d2afaa7a431055deccf81d1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_ea75c84e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_ea75c84e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_ea75c84e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_ea75c84e* CachedErrorMessageImpl_ea75c84e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_ea75c84e::~CachedErrorMessageImpl_ea75c84e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142783fe0
