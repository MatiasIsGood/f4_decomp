// src/f4staging/f4blk_1427a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1427a7020
namespace f4m_1427a7020 {
typedef std::function<void()> Callback;

void FUN_1427a7020(Callback* callback)
{
    callback->~Callback();
}
}   // namespace f4m_1427a7020

// @f4 0x1427a70a0
namespace f4m_1427a70a0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_1427a70a0(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_1427a70a0

// @f4 0x1427a7180
namespace f4m_1427a7180 {
void FUN_141b41ed0(void*, void*);

void* FUN_1427a7180(void* apArg1, void* apArg2)
{
    FUN_141b41ed0(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace f4m_1427a7180

// @f4 0x1427a7300
namespace f4m_1427a7300 {
void FUN_14272f780(void*);

int FUN_1427a7300(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_14272f780(v1);
    return 1;
}
}   // namespace f4m_1427a7300

// @f4 0x1427a7320
namespace f4m_1427a7320 {
void FUN_1427a6850(void* member);
void FUN_141b14580(void* heap, void* block);

// Destroys the object (its member at +8) and frees its block (heap pointer 8 bytes before it); answers 1.
uint32_t FUN_1427a7320(void* a, void* b, char* object)
{
    if (object) {
        FUN_1427a6850(object + 8);
        void** block = reinterpret_cast<void**>(object - 8);
        FUN_141b14580(*block, block);
    }
    return 1;
}
}   // namespace f4m_1427a7320

// @f4 0x1427a7360
namespace f4m_1427a7360 {
struct CallResult {
    uint64_t first;
    uint64_t second;
};

// The callable stored by a std::function-style wrapper.
class CallableImpl {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual CallResult DoCall();
};

// A std::function<CallResult()> layout stand-in: small-buffer space, then the callable.
class StoredFunction {
public:
    CallResult FUN_1427a7360() const;

    uint64_t space00;
    uint64_t space08;
    uint64_t space10;
    CallableImpl* impl;
};

// Calls the stored callable; throws bad_function_call when empty.
CallResult StoredFunction::FUN_1427a7360() const {
    if (!impl) {
        std::_Xbad_function_call();
    }
    return impl->DoCall();
}
}   // namespace f4m_1427a7360

// @f4 0x1427a7390
namespace f4m_1427a7390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1427a7390(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1427a7390

// @f4 0x1427a73f0
namespace f4m_1427a73f0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_142715e40_RefCounted {
    void** vtable;
    volatile long refCount;
};

struct FUN_142715e40_Struct {
    void* unk00;
    FUN_142715e40_RefCounted* refCounted;
    uint64_t unk10;
};

extern "C" FUN_142715e40_Struct* FUN_1427a73f0(FUN_142715e40_Struct* self, int flags)
{
    self->unk10 = 0;
    FUN_142715e40_RefCounted* ref = self->refCounted;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(__fastcall*)(void*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    FUN_141b41e60(self);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1427a73f0

// @f4 0x1427a7470
namespace f4m_1427a7470 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
};
void FUN_1427a6a00(Object* apThis);

Object* FUN_1427a7470(Object* apThis, unsigned int auiFlags)
{
	apThis->u48 = 0;
	FUN_1427a6a00(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1427a7470

// @f4 0x1427a74d0
namespace f4m_1427a74d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1427a74d0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1427a74d0

// @f4 0x1427a7530
namespace f4m_1427a7530 {
void FUN_1427a6850(void* apArg1, int apArg2);
void FUN_141b14580(void*, void*);

void* FUN_1427a7530(void* apArg1, int apArg2)
{
    FUN_1427a6850((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        FUN_141b14580(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace f4m_1427a7530

// @f4 0x1427a7570
namespace f4m_1427a7570 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_1ab215191a5b2d792f6892cc57f2e7a6>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_1ab21519 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_1ab21519* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_1ab21519...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_1ab21519* CachedErrorMessageImpl_1ab21519::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_1ab21519::~CachedErrorMessageImpl_1ab21519();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7570

// @f4 0x1427a75e0
namespace f4m_1427a75e0 {
void FUN_141b41e60(void* messageData);
void FUN_14270a140(void* message);
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* memory, bool aligned);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;

// src: RTTI CachedErrorMessageImpl; REASONED deleting-destructor behavior.
void* DeleteCachedErrorMessage(void* message, unsigned int flags) {
    FUN_141b41e60(static_cast<unsigned char*>(message) + 0x10);
    FUN_14270a140(message);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, message, false);
    }
    return message;
}
}   // namespace f4m_1427a75e0

// @f4 0x1427a7650
namespace f4m_1427a7650 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_216c63ee : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_216c63ee* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_216c63ee...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_216c63ee* CachedErrorMessageImpl_216c63ee::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_216c63ee::~CachedErrorMessageImpl_216c63ee();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7650

// @f4 0x1427a76c0
namespace f4m_1427a76c0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_2282147843dd6ff975050bb419e25637>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_22821478 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_22821478* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_22821478...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_22821478* CachedErrorMessageImpl_22821478::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_22821478::~CachedErrorMessageImpl_22821478();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a76c0

// @f4 0x1427a7730
namespace f4m_1427a7730 {
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* vtable;
    void* messageContext;
    FixedString message;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(FixedString* text);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

CachedErrorMessage* FUN_1427a7730(CachedErrorMessage* message, uint32_t deleteFlags)
{
    FUN_141b41e60(&message->message);
    FUN_14270a140(message);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, message, false);
    }
    return message;
}
}   // namespace f4m_1427a7730

// @f4 0x1427a77a0
namespace f4m_1427a77a0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_45e5f2e4702e33dfe0df9c61190b85ba>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_45e5f2e4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_45e5f2e4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_45e5f2e4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_45e5f2e4* CachedErrorMessageImpl_45e5f2e4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_45e5f2e4::~CachedErrorMessageImpl_45e5f2e4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a77a0

// @f4 0x1427a7810
namespace f4m_1427a7810 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_4c8747d988f348c15af1c28c3695be48>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_4c8747d9 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_4c8747d9* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_4c8747d9...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_4c8747d9* CachedErrorMessageImpl_4c8747d9::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_4c8747d9::~CachedErrorMessageImpl_4c8747d9();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7810

// @f4 0x1427a7880
namespace f4m_1427a7880 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_4d412be8a66137c852932ad039c81099>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_4d412be8 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_4d412be8* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_4d412be8...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_4d412be8* CachedErrorMessageImpl_4d412be8::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_4d412be8::~CachedErrorMessageImpl_4d412be8();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7880

// @f4 0x1427a78f0
namespace f4m_1427a78f0 {
// Vector deleting destructor for CachedErrorMessageImpl<lambda>. // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSFixedString
{
    const char* data;
    unsigned int refCount;
    unsigned int pad;
};

// src: PDB 1.10.155
struct CachedErrorMessageImpl
{
    void* vtable;
    __int64 baseReserved;
    BSFixedString sCachedValue;
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_141b41e60(BSFixedString* p);                    // BSFixedString::~BSFixedString
extern void FUN_14270a140(CachedErrorMessageImpl* p);           // ICachedErrorMessage::~ICachedErrorMessage
extern void FUN_141b0f450(unsigned char* cbuffer, unsigned* fence); // MemoryManager::UpdateInitState
extern void FUN_141b0f2e0(unsigned char* cbuffer, void* p, bool freeMem); // MemoryManager::Deallocate

CachedErrorMessageImpl* FUN_1427a78f0(CachedErrorMessageImpl* self, int flags)
{
    FUN_141b41e60(&self->sCachedValue);
    FUN_14270a140(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1427a78f0

// @f4 0x1427a7960
namespace f4m_1427a7960 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct FixedString1427a7960 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b41e60(FixedString1427a7960* string);

// Stand-in for BSScript::Internal::CachedErrorMessageImpl<lambda>.
struct CachedErrorMessage1427a7960 {
    void* vftable;                 // 00
    char pad08[8];
    FixedString1427a7960 message;  // 10

    CachedErrorMessage1427a7960* FUN_1427a7960(uint32_t flags);
};
// ICachedErrorMessage destructor.
void FUN_14270a140(CachedErrorMessage1427a7960* message);

// src: RTTI - BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual function slot 0: scalar deleting destructor.
CachedErrorMessage1427a7960* CachedErrorMessage1427a7960::FUN_1427a7960(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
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
}   // namespace f4m_1427a7960

// @f4 0x1427a79d0
namespace f4m_1427a79d0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_71dece7077f4cb78d95bfd5d70b34a6d>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_71dece70 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_71dece70* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_71dece70...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_71dece70* CachedErrorMessageImpl_71dece70::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_71dece70::~CachedErrorMessageImpl_71dece70();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a79d0

// @f4 0x1427a7a40
namespace f4m_1427a7a40 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_75b591447b162a3fe7151ea50e1b3f23>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_75b59144 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_75b59144* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_75b59144...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_75b59144* CachedErrorMessageImpl_75b59144::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_75b59144::~CachedErrorMessageImpl_75b59144();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7a40

// @f4 0x1427a7ab0
namespace f4m_1427a7ab0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_86f5c463 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_86f5c463* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_86f5c463...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_86f5c463* CachedErrorMessageImpl_86f5c463::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_86f5c463::~CachedErrorMessageImpl_86f5c463();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7ab0

// @f4 0x1427a7b20
namespace f4m_1427a7b20 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a2400baec1235fdf245727167c1e5776>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a2400bae : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a2400bae* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a2400bae...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a2400bae* CachedErrorMessageImpl_a2400bae::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a2400bae::~CachedErrorMessageImpl_a2400bae();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7b20

// @f4 0x1427a7b90
namespace f4m_1427a7b90 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a7eab2658a19a22342af0331061b8163>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a7eab265 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a7eab265* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a7eab265...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a7eab265* CachedErrorMessageImpl_a7eab265::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a7eab265::~CachedErrorMessageImpl_a7eab265();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7b90

// @f4 0x1427a7c00
namespace f4m_1427a7c00 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_af63e1f76755fad3d19db80fe8ff61a5>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_af63e1f7 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_af63e1f7* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_af63e1f7...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_af63e1f7* CachedErrorMessageImpl_af63e1f7::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_af63e1f7::~CachedErrorMessageImpl_af63e1f7();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7c00

// @f4 0x1427a7c70
namespace f4m_1427a7c70 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_aff48f6caec89405f450186898b26347>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_aff48f6c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_aff48f6c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_aff48f6c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_aff48f6c* CachedErrorMessageImpl_aff48f6c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_aff48f6c::~CachedErrorMessageImpl_aff48f6c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7c70

// @f4 0x1427a7ce0
namespace f4m_1427a7ce0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_ca150dd403904a82a6dbf37155ce2367>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_ca150dd4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_ca150dd4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_ca150dd4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_ca150dd4* CachedErrorMessageImpl_ca150dd4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_ca150dd4::~CachedErrorMessageImpl_ca150dd4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7ce0

// @f4 0x1427a7d50
namespace f4m_1427a7d50 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_ca49331d2cc52b9f965b03489a2f0e95>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_ca49331d : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_ca49331d* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_ca49331d...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_ca49331d* CachedErrorMessageImpl_ca49331d::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_ca49331d::~CachedErrorMessageImpl_ca49331d();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7d50

// @f4 0x1427a7dc0
namespace f4m_1427a7dc0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_cd1bdde020ea07c36fdc2ff171544eb5>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_cd1bdde0 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_cd1bdde0* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_cd1bdde0...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_cd1bdde0* CachedErrorMessageImpl_cd1bdde0::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_cd1bdde0::~CachedErrorMessageImpl_cd1bdde0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7dc0

// @f4 0x1427a7e30
namespace f4m_1427a7e30 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_d33580e7b03fb1257999455455c3c503>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_d33580e7 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_d33580e7* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_d33580e7...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_d33580e7* CachedErrorMessageImpl_d33580e7::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_d33580e7::~CachedErrorMessageImpl_d33580e7();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7e30

// @f4 0x1427a7ea0
namespace f4m_1427a7ea0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_d95749bda0293c08d3cc0b7b0e246d73>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_d95749bd : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_d95749bd* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_d95749bd...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_d95749bd* CachedErrorMessageImpl_d95749bd::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_d95749bd::~CachedErrorMessageImpl_d95749bd();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7ea0

// @f4 0x1427a7f10
namespace f4m_1427a7f10 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_dbe18e55a6256ed6c7cd3a93774ec955>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_dbe18e55 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_dbe18e55* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_dbe18e55...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_dbe18e55* CachedErrorMessageImpl_dbe18e55::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_dbe18e55::~CachedErrorMessageImpl_dbe18e55();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7f10

// @f4 0x1427a7f80
namespace f4m_1427a7f80 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e0106635372c160d3c8ac07fe697b203>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e0106635 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e0106635* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e0106635...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e0106635* CachedErrorMessageImpl_e0106635::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e0106635::~CachedErrorMessageImpl_e0106635();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7f80

// @f4 0x1427a7ff0
namespace f4m_1427a7ff0 {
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

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e8d4e30e0e52d536051cc32bac3eeaca>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e8d4e30e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e8d4e30e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e8d4e30e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e8d4e30e* CachedErrorMessageImpl_e8d4e30e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e8d4e30e::~CachedErrorMessageImpl_e8d4e30e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7ff0
