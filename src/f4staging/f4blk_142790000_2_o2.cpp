// src/f4staging/f4blk_142790000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x142792140
namespace f4m_142792140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14272ada0(void*, void*);

int FUN_142792140(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14272ada0(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_142792140

// @f4 0x142792190
namespace f4m_142792190 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14272ae30(void*, void*);

int FUN_142792190(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14272ae30(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_142792190

// @f4 0x1427921e0
namespace f4m_1427921e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1427921e0 {
    char pad00[8];
    char a[0x30];  // 08
    char b[0x30];  // 38
    char c[8];     // 68
};
void FUN_14170c100(void* member);
void FUN_14272a660(void* member);
void FUN_14272a5a0(void* member);

// Deletes the object (members at +0x68, +0x38, +8, then the block on the engine heap); always 1.
uint32_t FUN_1427921e0(void* a, void* b, Object_1427921e0* object)
{
    if (object) {
        FUN_14170c100(object->c);
        FUN_14272a660(object->b);
        FUN_14272a5a0(object->a);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return 1;
}
}   // namespace f4m_1427921e0

// @f4 0x142792250
namespace f4m_142792250 {
// A fixed string member: one pointer, eight bytes.  src: symbol (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
    void* m_pData;
public:
    ~BSFixedString();
};

// The block header in front of the subobject.  src: reasoned name
class BlockHeader;

// The object being torn down; it starts eight bytes into its block.
// src: reasoned name
class ScriptObject
{
public:
    char pad0[8];           // +0x08
    BSFixedString m_s08;    // +0x08
    char pad10[0x10];       // +0x10
    BSFixedString m_s20;    // +0x20
    BSFixedString m_s28;    // +0x28
};

void FUN_14278eb00(ScriptObject* aObject);
void FUN_141b14580(void* aBlock, BlockHeader* aHeader);

// Destroys the script object and returns the block to its pool.
// src: reasoned name
int FUN_142792250(void* aUnused1, void* aUnused2, ScriptObject* aObject)
{
    if (aObject)
    {
        FUN_14278eb00(aObject);
        aObject->m_s28.~BSFixedString();
        aObject->m_s20.~BSFixedString();
        aObject->m_s08.~BSFixedString();
        FUN_141b14580(*(void**)((char*)aObject - 8), (BlockHeader*)((char*)aObject - 8));
    }
    return 1;
}
}   // namespace f4m_142792250

// @f4 0x1427922a0
namespace f4m_1427922a0 {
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

void FUN_1427922a0(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1427922a0

// @f4 0x1427922c0
namespace f4m_1427922c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct HandleState
{
    void* handle;
    uint64_t attributes;
};

struct HandleOwner : HandleState
{
    void* owner;

    HandleOwner* FUN_1427922c0(uint32_t deleteFlags);
};

void FUN_141b41e60(HandleState* state);

HandleOwner* HandleOwner::FUN_1427922c0(uint32_t deleteFlags)
{
    owner = 0;
    FUN_141b41e60(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427922c0

// @f4 0x142792320
namespace f4m_142792320 {
void FUN_14272a500(void* apArg1, int apArg2);
void FUN_141b14580(void*, void*);

void* FUN_142792320(void* apArg1, int apArg2)
{
    FUN_14272a500((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        FUN_141b14580(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace f4m_142792320

// @f4 0x142792360
namespace f4m_142792360 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_101df2fa8f221612756e26cbcc27a354>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_101df2fa : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_101df2fa* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_101df2fa...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_101df2fa* CachedErrorMessageImpl_101df2fa::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_101df2fa::~CachedErrorMessageImpl_101df2fa();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792360

// @f4 0x1427923d0
namespace f4m_1427923d0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_2941130b797500212f7c3f53a9c0c1a2>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_2941130b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_2941130b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_2941130b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_2941130b* CachedErrorMessageImpl_2941130b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_2941130b::~CachedErrorMessageImpl_2941130b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427923d0

// @f4 0x142792440
namespace f4m_142792440 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3215cdc43d63422065bc965ccdcf40a9>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3215cdc4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3215cdc4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3215cdc4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3215cdc4* CachedErrorMessageImpl_3215cdc4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3215cdc4::~CachedErrorMessageImpl_3215cdc4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792440

// @f4 0x1427924b0
namespace f4m_1427924b0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3e02586ccc052d8695ffe8150ef6ce94>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3e02586c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3e02586c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3e02586c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3e02586c* CachedErrorMessageImpl_3e02586c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3e02586c::~CachedErrorMessageImpl_3e02586c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427924b0

// @f4 0x142792520
namespace f4m_142792520 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3f09d96fbe7085a8947d5854f0bcc050>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3f09d96f : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3f09d96f* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3f09d96f...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3f09d96f* CachedErrorMessageImpl_3f09d96f::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3f09d96f::~CachedErrorMessageImpl_3f09d96f();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792520

// @f4 0x142792590
namespace f4m_142792590 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_642ffadad618b8545202d33d495fd0b1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_642ffada : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_642ffada* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_642ffada...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_642ffada* CachedErrorMessageImpl_642ffada::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_642ffada::~CachedErrorMessageImpl_642ffada();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792590

// @f4 0x142792600
namespace f4m_142792600 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_9fbbb53dc6d5854a1653d642e704e0b8>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_9fbbb53d : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_9fbbb53d* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_9fbbb53d...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_9fbbb53d* CachedErrorMessageImpl_9fbbb53d::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_9fbbb53d::~CachedErrorMessageImpl_9fbbb53d();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792600

// @f4 0x142792670
namespace f4m_142792670 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a2cee0234ecbf2d8c13b486af0d9b806>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a2cee023 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a2cee023* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a2cee023...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a2cee023* CachedErrorMessageImpl_a2cee023::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a2cee023::~CachedErrorMessageImpl_a2cee023();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792670

// @f4 0x1427926e0
namespace f4m_1427926e0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f2b91fcc51bda1a5cc954202e5edc4a8>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f2b91fcc : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f2b91fcc* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f2b91fcc...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f2b91fcc* CachedErrorMessageImpl_f2b91fcc::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f2b91fcc::~CachedErrorMessageImpl_f2b91fcc();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427926e0

// @f4 0x142792750
namespace f4m_142792750 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct PackedString {
    uint32_t pointerLow;
    uint32_t pointerHigh;
};

struct TaggedValue {
    enum Kind {
        String = 1,
        LocalizedString = 2,
        InternedString = 8
    };

    Kind kind;
    PackedString text;
};

void FUN_141b41e60(PackedString* text);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

TaggedValue* FUN_142792750(TaggedValue* value, uint32_t deleteFlags)
{
    const TaggedValue::Kind kind = value->kind;
    if (kind == TaggedValue::String || kind == TaggedValue::LocalizedString ||
        kind == TaggedValue::InternedString)
        FUN_141b41e60(&value->text);

    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, value, false);
    }
    return value;
}
}   // namespace f4m_142792750

// @f4 0x1427927c0
namespace f4m_1427927c0 {
struct MemoryManager;
struct ScriptScratchHeap;
struct InstructionEntry;

struct InstructionFunctor
{
    const void* vtable;
};

struct InstructionTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    InstructionEntry* chainEnd;
    ScriptScratchHeap* heap;
    InstructionEntry* entries;
};

struct TrackingInstructionFunctor
{
    InstructionFunctor base;
    void* output;
    void* context;
    InstructionTable instructions;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_142791aa0(InstructionTable* instructions);
void FUN_14278a250(InstructionFunctor* functor);

TrackingInstructionFunctor* FUN_1427927c0(TrackingInstructionFunctor* functor, uint32_t flags)
{
    FUN_142791aa0(&functor->instructions);
    FUN_14278a250(&functor->base);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, functor, false);
    }
    return functor;
}
}   // namespace f4m_1427927c0

// @f4 0x142792830
namespace f4m_142792830 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430820e8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142792830(void** self, uint32_t flags) {
    *self = DAT_1430820e8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142792830

// @f4 0x142792880
namespace f4m_142792880 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_1430820e8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink142792880 {
    const void* const* vftable;

    EventSink142792880* FUN_142792880(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink142792880* EventSink142792880::FUN_142792880(uint32_t flags)
{
    vftable = DAT_1430820e8;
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
}   // namespace f4m_142792880

// @f4 0x1427928d0
namespace f4m_1427928d0 {
struct MemoryManager;
struct FixedString;
struct BufferStorage;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b114b0(BufferStorage* storage) throw();
void FUN_141b10fc0(uint32_t* count) throw();
void FUN_141b41e60(FixedString* string) throw();
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const char* text;

    __forceinline ~FixedString() throw()
    {
        FUN_141b41e60(this);
    }
};

struct BufferStorage
{
    void* allocator;
    void* buffer;
    uint32_t capacity;
};

struct BufferArray
{
    BufferStorage storage;
    uint32_t count;

    __forceinline ~BufferArray() throw()
    {
        if (storage.buffer)
        {
            FUN_141b114b0(&storage);
            count = 0;
        }
        FUN_141b10fc0(&count);
    }
};

struct StringBufferRecord
{
    void* dispatchTable;
    FixedString name;
    FixedString type;
    FixedString path;
    BufferArray buffers;

    __forceinline ~StringBufferRecord() throw() {}
    StringBufferRecord* FUN_1427928d0(uint32_t flags);
};

StringBufferRecord* StringBufferRecord::FUN_1427928d0(uint32_t flags)
{
    this->StringBufferRecord::~StringBufferRecord();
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
}   // namespace f4m_1427928d0

// @f4 0x142792970
namespace f4m_142792970 {
struct OwnedObject;

class MemoryManager;

struct Storage_142792970 {
    uint32_t value;    
    uint16_t size;     
    uint16_t unk06;    
};

struct Target_142792970 {
    uint64_t unk00;    
};

struct Object_142792970 {
    uint64_t unk00;                 
    uint32_t value;                 
    uint16_t size;                  
    uint16_t unk0e;                 
    Storage_142792970* storage;     
    uint8_t initialized;            
    uint8_t unk19[7];               
    Target_142792970 target;        
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(void*,OwnedObject*,int);
void FUN_14278c9c0(Object_142792970* object);
void FUN_142791980(Target_142792970* target, Storage_142792970* storage);

Object_142792970* FUN_142792970(Object_142792970* object, uint32_t flags)
{
    if (!object->initialized) {
        object->value = 0;
        FUN_14278c9c0(object);
    }

    object->storage->value = object->value;
    Storage_142792970* storage = object->storage;
    storage->size = object->size;
    FUN_142791980(&object->target, storage);

    if (flags & 1) {
        if ((*reinterpret_cast<int32_t*>(&DAT_1438cce00)) != 2)
            FUN_141b0f450((void*)(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)), (int*)(reinterpret_cast<int32_t*>(&DAT_1438cce00)));
        FUN_141b0f2e0((void*)(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)), (OwnedObject*)object, false);
    }

    return object;
}
}   // namespace f4m_142792970

// @f4 0x142792a00
namespace f4m_142792a00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430820e8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142792a00(void** self, uint32_t flags) {
    *self = DAT_1430820e8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142792a00

// @f4 0x142792a50
namespace f4m_142792a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_14307b7c8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_1427940a0(void*);

void* FUN_142792a50(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m48);
    FUN_1427940a0(&apArg1->m30);
    FUN_141b41e60(&apArg1->m20);
    FUN_141b41e60(&apArg1->m18);
    FUN_141b41e60(&apArg1->m10);
    apArg1->m0 = DAT_14307b7c8;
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
}   // namespace f4m_142792a50

// @f4 0x142792ae0
namespace f4m_142792ae0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct TableAllocator;
struct TableEntry;

struct StateTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextSlot;
    const TableEntry* sentinel;
    TableAllocator* allocator;
    TableEntry* entries;
    uint64_t tableState;
};

void FUN_14170c100(StateTable* table);
void FUN_14272a5a0(StateTable* table);
void FUN_14272a660(StateTable* table);

struct RenderState
{
    const void* vtable;
    StateTable primary;
    StateTable secondary;
    StateTable auxiliary;

    RenderState* FUN_142792ae0(uint32_t flags);
};

RenderState* RenderState::FUN_142792ae0(uint32_t flags)
{
    FUN_14170c100(&auxiliary);
    FUN_14272a660(&secondary);
    FUN_14272a5a0(&primary);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142792ae0

// @f4 0x142792b50
namespace f4m_142792b50 {
struct Object_142792b50 {
    char pad00[8];
    char a[0x18];  // 08
    char b[8];     // 20
    char c[8];     // 28
};
void FUN_14278eb00(Object_142792b50* object);
void FUN_141b41e60(void* member);
void FUN_141b14580(void* heap, void* block);

// Tears the object down, freeing its block (header 8 bytes before it) when flags bit 0 is set.
Object_142792b50* FUN_142792b50(Object_142792b50* object, uint32_t flags)
{
    FUN_14278eb00(object);
    FUN_141b41e60(object->c);
    FUN_141b41e60(object->b);
    FUN_141b41e60(object->a);
    if ((flags & 1) && object) {
        char* block = reinterpret_cast<char*>(object) - 8;
        FUN_141b14580(*reinterpret_cast<void**>(block), block);
    }
    return object;
}
}   // namespace f4m_142792b50

// @f4 0x142792bb0
namespace f4m_142792bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14272ada0(void*, int);

void* FUN_142792bb0(void* apArg1, int apArg2)
{
    FUN_14272ada0(apArg1, apArg2);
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
}   // namespace f4m_142792bb0

// @f4 0x142792c10
namespace f4m_142792c10 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class StringTableRecord
{
public:
    StringTableRecord* FUN_142792c10(uint32_t deleteFlags);
};

void FUN_14272ae30(StringTableRecord* record);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

StringTableRecord* StringTableRecord::FUN_142792c10(uint32_t deleteFlags)
{
    FUN_14272ae30(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_142792c10

// @f4 0x142792c70
namespace f4m_142792c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14278f5f0(void*, int);

void* FUN_142792c70(void* apArg1, int apArg2)
{
    FUN_14278f5f0(apArg1, apArg2);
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
}   // namespace f4m_142792c70

// @f4 0x142792cd0
namespace f4m_142792cd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430820e8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142792cd0(void** self, uint32_t flags) {
    *self = DAT_1430820e8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142792cd0

// @f4 0x142792d40
namespace f4m_142792d40 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142792d40(bool enable);
};

void NiCamera::FUN_142792d40(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142792d40

// @f4 0x142792d70
namespace f4m_142792d70 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142792d70(bool enable);
};

void NiCamera::FUN_142792d70(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142792d70

// @f4 0x142792da0
namespace f4m_142792da0 {
// src: RTTI (mangled name ??1BSFixedString@@QEAA@XZ in the target's call)
struct BSFixedString {
    ~BSFixedString();
    uint32_t hash;
    uint32_t index;
};

namespace BSScript {
namespace ByteCode {
struct Argument {
    uint32_t type;
    BSFixedString text;
};
}  // namespace ByteCode
}  // namespace BSScript

// The game's array layout: heap-block header at 0, element count at 0x10.
struct ArgumentArray : BSTArrayHeapAllocator, BSTArrayBase {};

void FUN_142792da0(ArgumentArray* array, bool deallocate)
{
    BSScript::ByteCode::Argument* element =
        (BSScript::ByteCode::Argument*)array->data;
    if (element) {
        uint32_t size = array->size;
        if (size) {
            uint64_t remaining = size;
            do {
                uint32_t type = element->type;
                if (type == 1 || type == 2 || type == 8) {
                    element->text.~BSFixedString();
                }
                ++element;
                --remaining;
            } while (remaining);
        }
        if (deallocate) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_142792da0

// @f4 0x142792ef0
namespace f4m_142792ef0 {
// An entry in the dispatch table: a kind tag followed by the two words of the
// object it describes.
struct TaggedEntry {
    uint32_t kind;
    uint32_t value0;
    uint32_t value1;
};

// A dynamic array whose first member is its element storage.
struct TaggedEntryArray {
    TaggedEntry* entries;
};

extern "C" void FUN_141b41e60(uint32_t* value);

// Walks the range [first, first + count) of the table and releases the object
// attached to every entry of a kind that owns one.
void FUN_142792ef0(TaggedEntryArray* table, uint32_t first, uint32_t count)
{
    TaggedEntry* entry = table->entries + first;
    for (uint32_t i = 0; i < count; ++i, ++entry)
    {
        if (entry->kind == 1 || entry->kind == 2 || entry->kind == 8)
            FUN_141b41e60(&entry->value0);
    }
}
}   // namespace f4m_142792ef0

// @f4 0x142792fa0
namespace f4m_142792fa0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_142792fa0(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_142792fa0
