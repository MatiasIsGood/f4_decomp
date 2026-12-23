// src/f4staging/f4blk_141330000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141335050
namespace f4m_141335050 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141335050 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141335050* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141335050* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141335050* CachedErrorMessageImpl141335050::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141335050

// @f4 0x1413350c0
namespace f4m_1413350c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413350c0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413350c0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1413350c0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413350c0* CachedErrorMessageImpl1413350c0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413350c0

// @f4 0x141335130
namespace f4m_141335130 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct FixedString { const char* text; };
struct NamedValue
{
    const void* operations;
    void* value;
    FixedString name;
};

void FUN_141b41e60(FixedString* name);
void FUN_14270a140(NamedValue* object);

NamedValue* FUN_141335130(NamedValue* object, uint32_t deleteFlags)
{
    FUN_141b41e60(&object->name);
    FUN_14270a140(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141335130

// @f4 0x1413351a0
namespace f4m_1413351a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413351a0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413351a0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1413351a0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413351a0* CachedErrorMessageImpl1413351a0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413351a0

// @f4 0x141335210
namespace f4m_141335210 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141335210 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141335210* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141335210* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141335210* CachedErrorMessageImpl141335210::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141335210

// @f4 0x141335280
namespace f4m_141335280 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d90738[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink141335280 {
    const void* const* vftable;

    EventSink141335280* FUN_141335280(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink141335280* EventSink141335280::FUN_141335280(uint32_t flags)
{
    vftable = DAT_142d90738;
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
}   // namespace f4m_141335280

// @f4 0x1413352d0
namespace f4m_1413352d0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1413352d0 {
    const void* const* vftable;

    EventSink1413352d0* FUN_1413352d0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1413352d0* EventSink1413352d0::FUN_1413352d0(uint32_t flags)
{
    vftable = DAT_142ca2068;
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
}   // namespace f4m_1413352d0

// @f4 0x141335320
namespace f4m_141335320 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d90738[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink141335320 {
    const void* const* vftable;

    EventSink141335320* FUN_141335320(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink141335320* EventSink141335320::FUN_141335320(uint32_t flags)
{
    vftable = DAT_142d90738;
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
}   // namespace f4m_141335320

// @f4 0x141335370
namespace f4m_141335370 {
extern int DAT_1438cce00;      // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141334d50(void* object);
void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

// Scalar deleting destructor: destroys the object and frees it through the game heap when asked.
void* FUN_141335370(void* object, uint32_t flags)
{
    FUN_141334d50(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141335370

// @f4 0x1413353d0
namespace f4m_1413353d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141334d50(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_1413353d0(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m38);
    FUN_141b41e60(&apArg1->m30);
    FUN_141334d50(apArg1);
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
}   // namespace f4m_1413353d0

// @f4 0x141335440
namespace f4m_141335440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141334d50(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141335440(void* apArg1, int apArg2)
{
    FUN_141334d50(apArg1, apArg2);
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
}   // namespace f4m_141335440

// @f4 0x1413354a0
namespace f4m_1413354a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d90448[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459da228;
void* FUN_141334a40(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1413354a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d90448;
    FUN_141334a40(&apArg1->m20, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    DAT_1459da228 = 0;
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
}   // namespace f4m_1413354a0

// @f4 0x141335560
namespace f4m_141335560 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_141335560(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_141335560

// @f4 0x1413355d0
namespace f4m_1413355d0 {
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1413355d0

// @f4 0x141335620
namespace f4m_141335620 {
// Assigns one fixed string to another.  src: traced callee
extern "C" void FUN_141b41ed0(void* pDestination, void* pSource);

// The object holding the two fixed strings.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x30];
    uint8_t m_kField30[8];   // +0x30
    uint8_t m_kField38[8];   // +0x38
};

// Copies the two fixed strings into the object.  src: reasoned name
//
// The second source is saved in rdi across the first assignment, and the
// second assignment becomes the tail `lea rcx,[rbx+0x38]; mov rdx,rdi; jmp`.
void FUN_141335620(Self* self, void* pFirst, void* pSecond)
{
    FUN_141b41ed0(&self->m_kField30, pFirst);
    FUN_141b41ed0(&self->m_kField38, pSecond);
}
}   // namespace f4m_141335620

// @f4 0x141335650
namespace f4m_141335650 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141335650(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141335650

// @f4 0x1413356d0
namespace f4m_1413356d0 {
void FUN_141332d00(void* apThis);

void* FUN_1413356d0(void* apThis)
{
	FUN_141332d00(apThis);
	return apThis;
}
}   // namespace f4m_1413356d0

// @f4 0x1413356f0
namespace f4m_1413356f0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_1413356f0
{
    NiRefObject** data;  // 00
};

void FUN_1413356f0(RefObjectPtrArray_1413356f0* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_1413356f0

// @f4 0x141335740
namespace f4m_141335740 {
// src: PC_PDB_2019 0x141335740
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, for the line-of-sight events message

void FUN_141b41e60(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { FUN_141b41e60(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

class FixedLengthMemoryManagementPol
{
};

template <class T, unsigned int SIZE, class POLICY>
class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];        // 000
    char* pString;             // 400
    unsigned int uiLength;     // 408
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct LineOfSightEventsMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sLOS Events:", apPrefix);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppPrefix); }

    const char* const* ppPrefix;    // reference capture
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedLineOfSightEventsMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    LineOfSightEventsMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t DAT_1458d4178;          // guard of the shared empty string
extern BSFixedString DAT_1458d4170;     // empty BSFixedString
void FUN_142b57d10();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedLineOfSightEventsMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    if (sCachedMessage == DAT_1458d4170) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace f4m_141335740

// @f4 0x141335810
namespace f4m_141335810 {
// FUN_141335810: CachedErrorMessageImpl<lambda>, virtual function slot 1. Builds the cached
// message on first use (while it still equals the shared empty string, which is created once)
// and copies it to a_out.

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;

BSFixedString* FUN_141b41d40(BSFixedString* a_string, const char* a_text);
void FUN_142b57d10();
int FUN_142936bcc(void (*a_function)());
void FUN_141332450(void* a_capture, BSFixedString* a_message);
void FUN_141b41ed0(BSFixedString* a_dst, const BSFixedString& a_src);

class CachedLambdaErrorMessage
{
public:
    virtual void Unk_00();

    void FUN_141335810(BSFixedString* a_out);

    void* capture;
    BSFixedString message;
};

void CachedLambdaErrorMessage::FUN_141335810(BSFixedString* a_out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message.pData == DAT_1458d4170.pData) {
        FUN_141332450(capture, &message);
    }
    FUN_141b41ed0(a_out, message);
}
}   // namespace f4m_141335810

// @f4 0x141335890
namespace f4m_141335890 {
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
void FUN_1413322d0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141335890(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1413322d0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141335890

// @f4 0x141335910
namespace f4m_141335910 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_141335910(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            FUN_1400431d0(tmp, 0x400, "Unknown LOS event type %u", apArg1->m8->m0->m0);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_141335910

// @f4 0x1413359c0
namespace f4m_1413359c0 {
// src: PC_PDB_2019 0x1413359c0

extern "C" int atexit(void (*)());
extern "C" char DAT_142c4bb83[];
extern "C" void DAT_142b57d10();
extern "C" unsigned int DAT_1458d4178;

class BSFixedString {
public:
    void* m_data;
    BSFixedString();
    BSFixedString(char const*);
    BSFixedString& operator=(BSFixedString const&);
};
extern "C" BSFixedString DAT_1458d4170;

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

struct ObjB { void** vtable; };
struct ObjD { void** vtable; };
struct A { char pad[0x10]; ObjB* p10; };
struct C { ObjD* p0; };
struct LambdaCtx { C* p0; A* p8; };
struct Result { void* value; };

struct Impl {
    void** vtable;
    LambdaCtx* m_functor;
    BSFixedString m_msg;
};

void FUN_1413359c0(Impl* self, BSFixedString& arMessage) throw()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(&DAT_142b57d10);
    }
    if (self->m_msg.m_data == DAT_1458d4170.m_data)
    {
        LambdaCtx* ctx = self->m_functor;
        ObjB* b = ctx->p8->p10;
        ObjD* d = ctx->p0->p0;
        void** vD = *(void***)d;
        void** vB = *(void***)b;
        Result r = ((Result (*)(ObjB*))vB[0x198 / 8])(b);
        ((void (*)(ObjD*, BSFixedString&, Result))vD[0x28 / 8])(d, self->m_msg, r);
    }
    arMessage = self->m_msg;
}
}   // namespace f4m_1413359c0

// @f4 0x141335a70
namespace f4m_141335a70 {
// Stand-in for the engine's interned string.  The members below are the ctor, the
// C-string assignment and the copy assignment (src: symbol map / RTTI).
struct BSFixedString {
    void FUN_141b41d40(const char* text);
    void FUN_141b41e70(const char* text);
    BSFixedString& FUN_141b41ed0(const BSFixedString& other);
    const char* data;
};

extern "C" {
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern char DAT_142b57d10;
extern const char DAT_142d90580[];
bool FUN_142936bcc(const void* callback);
}

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

struct CachedErrorMessageImpl {
    void* vtable;
    uint64_t** saveIdPtr;
    BSFixedString message;
};

// Builds the cached "missing object" message on first use and copies it to the caller.
BSFixedString& FUN_141335a70(CachedErrorMessageImpl* self, BSFixedString& out)
{
    uint32_t flags = DAT_1458d4178;
    if (!(flags & 1)) {
        DAT_1458d4178 = flags | 1;
        DAT_1458d4170.FUN_141b41d40(DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    if (self->message.data == DAT_1458d4170.data) {
        char text[0x400];
        uint64_t saveId = **self->saveIdPtr;
        FormatTextBuffer(text, sizeof(text), DAT_142d90580, saveId);
        self->message.FUN_141b41e70(text);
    }
    return out.FUN_141b41ed0(self->message);
}
}   // namespace f4m_141335a70

// @f4 0x141335b80
namespace f4m_141335b80 {
// src: RTTI (GameScript::Internal::LOSDetectionEventData)
namespace GameScript {
namespace Internal {

class LOSDetectionEventData {
public:
    virtual int FUN_141335b80();
};

}
}

// Virtual slot 2 of the event data vtable; always reports zero.
int GameScript::Internal::LOSDetectionEventData::FUN_141335b80()
{
    return 0;
}
}   // namespace f4m_141335b80

// @f4 0x141335b90
namespace f4m_141335b90 {
// src: reasoned - constant getter
int FUN_141335b90()
{
    return 1;
}
}   // namespace f4m_141335b90

// @f4 0x141335ba0
namespace f4m_141335ba0 {
// A value holder: the pointer at 0x10.  src: reasoned name
struct Holder {
    uint8_t pad000[0x10];
    void* value;  // 0x10
};

// The compared value record: its pointer first.  src: reasoned name
struct ValueRecord {
    void* value;  // 0x00
};

// Tells whether the holder holds the same pointer as the record.  src: reasoned name
bool FUN_141335ba0(Holder* self, ValueRecord* other)
{
    return self->value == other->value;
}
}   // namespace f4m_141335ba0

// @f4 0x141335bb0
namespace f4m_141335bb0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};



unsigned char FUN_141335bb0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	unsigned __int64 v0 = apArg1->u0;
	if (apThis->u10 == v0)
	{
	if (apThis->u18 == auiArg2)
	{
	if (apThis->u20 == auiArg3)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141335bb0

// @f4 0x141335bd0
namespace f4m_141335bd0 {
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_LOSEventDataBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141335bd0

// @f4 0x141335c80
namespace f4m_141335c80 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void FUN_141335c80(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_141335c80

// @f4 0x141335d70
namespace f4m_141335d70 {
namespace GameScript {
namespace Internal {
class LOSEventData;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141335d70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_141335d70

// @f4 0x141335de0
namespace f4m_141335de0 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_141335e50(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_141335de0(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_141335de0(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_141335e50(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_141335de0

// @f4 0x141335e50
namespace f4m_141335e50 {
struct _141335e50_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _141335e50_Ptr {
    _141335e50_Ref* p;
    ~_141335e50_Ptr() {
        _141335e50_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _141335e50_Arr {
    _141335e50_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _141335e50_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _141335e50_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_141335e50_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_141335e50

// @f4 0x141335f30
namespace f4m_141335f30 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90848;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_5016f41b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90848;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_141335f30

// @f4 0x141335fc0
namespace f4m_141335fc0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90808;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ec6ecb629c93fc27821aca8c19ff1dfa>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ec6ecb62_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d90808;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141335fc0
