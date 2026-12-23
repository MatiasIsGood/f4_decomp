// src/f4staging/f4blk_141470000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x141473010
namespace f4m_141473010 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f81463f1 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f81463f1* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_f81463f1* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f81463f1* CachedErrorMessageImpl_f81463f1::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141473010

// @f4 0x141473080
namespace f4m_141473080 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1426ebfa0(void*);
int FUN_1426ed210(void*, int);

Object* FUN_141473080(Object* apArg1, int apArg2)
{
    void* value6 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        int result = FUN_1426ed210(apArg1->m10, apArg2);
        if (result == 0)
        {
            FUN_1426ebfa0(value);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
        value6 = value;
    }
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
}   // namespace f4m_141473080

// @f4 0x141473130
namespace f4m_141473130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14146ca00(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141473130(void* apArg1, int apArg2)
{
    FUN_14146ca00(apArg1, apArg2);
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
}   // namespace f4m_141473130

// @f4 0x141473190
namespace f4m_141473190 {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager DAT_1438cc980;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* FUN_141473190(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace f4m_141473190

// @f4 0x141473210
namespace f4m_141473210 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	Type3_8* p8;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_141473210(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->p8 = apArg1->p8;
	Type3_8* v3 = (Type3_8*)apArg1->p8;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	}
	}
	return v1;
}
}   // namespace f4m_141473210

// @f4 0x141473290
namespace f4m_141473290 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class ScriptTimer : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> GameScript_Internal_ScriptTimerPtr;

// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct GameScript_Internal_ScriptTimerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Internal_ScriptTimerPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Internal_ScriptTimerPtrArray::Add(const GameScript_Internal_ScriptTimerPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Internal_ScriptTimerPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Internal_ScriptTimerPtr*>(data)[index]) GameScript_Internal_ScriptTimerPtr(item);
    }
    return index;
}
}   // namespace f4m_141473290

// @f4 0x141473300
namespace f4m_141473300 {
struct GameScript_TimerEventHandler_WaitingTimer;  // GameScript::TimerEventHandler::WaitingTimer

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>
struct GameScript_TimerEventHandler_WaitingTimerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_TimerEventHandler_WaitingTimerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::TimerEventHandler::WaitingTimer) */);
}
}   // namespace f4m_141473300

// @f4 0x141473340
namespace f4m_141473340 {
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141473340

// @f4 0x141473390
namespace f4m_141473390 {
struct Container
{
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

uint32_t FUN_1414740b0();
void FUN_141473e80(Container* container, uint32_t index);

bool FUN_141473390(Container* container, uint32_t index)
{
    if (index < container->unknown010)
    {
        if (FUN_1414740b0() == index)
            FUN_141473e80(container, index);
        return true;
    }
    return false;
}
}   // namespace f4m_141473390

// @f4 0x1414733e0
namespace f4m_1414733e0 {
struct List_1414733e0
{
    void** data;            // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10
};

uint32_t FUN_1414740b0(List_1414733e0* list, uint32_t index);
void FUN_141473e80(List_1414733e0* list, uint32_t index);

bool FUN_1414733e0(List_1414733e0* list, void** item)
{
    uint32_t index = (uint32_t)-1;
    uint32_t count = list->size;
    for (uint32_t i = 0; i < count && index == (uint32_t)-1; ++i)
    {
        if (list->data[i] == *item)
            index = i;
    }
    if (index < count)
    {
        if (FUN_1414740b0(list, index) == index)
            FUN_141473e80(list, index);
        return true;
    }
    return false;
}
}   // namespace f4m_1414733e0

// @f4 0x141473460
namespace f4m_141473460 {
struct ReferencedObject
{
    virtual ~ReferencedObject();
    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            delete this;
    }
};

struct ObjectEntry
{
    uint64_t key;
    ReferencedObject* object;
};

struct ObjectEntries
{
    ObjectEntry* entries;
    uint64_t allocationSize;
    uint32_t count;

    void FUN_141473460(bool releaseStorage);
};

void FUN_141b111f0(ObjectEntries* entries);

void ObjectEntries::FUN_141473460(bool releaseStorage)
{
    ObjectEntry* entry = entries;
    if (entry)
    {
        const uint32_t size = count;
        if (size)
        {
            size_t remaining = size;
            do
            {
                ReferencedObject* object = entry->object;
                if (object)
                    object->Release();
                ++entry;
            } while (--remaining);
        }

        if (releaseStorage)
            FUN_141b111f0(this);
        count = 0;
    }
}
}   // namespace f4m_141473460

// @f4 0x1414734e0
namespace f4m_1414734e0 {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape, like the bound Clear functions): releases every
// smart pointer in the array, optionally frees the block, and empties it.

struct SharedObject1414734e0;
void FUN_141473080(SharedObject1414734e0* object, unsigned int flags);   // scalar deleting destructor

struct SharedObject1414734e0
{
    long refCount;   // 00
};

struct SharedPtr1414734e0
{
    ~SharedPtr1414734e0()
    {
        SharedObject1414734e0* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            FUN_141473080(object, 1);
    }

    SharedObject1414734e0* ptr;
};

class SharedPtr1414734e0Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void SharedPtr1414734e0Array::Clear(bool freeMemory)
{
    SharedPtr1414734e0* items = (SharedPtr1414734e0*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~SharedPtr1414734e0();
            ++items;
        }
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1414734e0

// @f4 0x1414735a0
namespace f4m_1414735a0 {
// The reference counted base of a stored object.  src: reasoned name
struct RefCounted {
    virtual void Destroy(int aFlags);  // 0x00
    volatile long refCount;  // +0x08
};

// One stored slot: a value and the object it owns.  src: reasoned name
struct Slot {
    unsigned char unknown00[8];
    RefCounted* object;  // +0x08
};

// The array the slots live in.  src: reasoned name
struct SlotArray {
    Slot* items;  // +0x00
};

// Releases a range of stored objects.  src: reasoned name
void SlotArray_Release(SlotArray* self, uint32_t index, uint32_t count)
{
    Slot* slot = &self->items[index];
    for (uint32_t i = 0; i < count; ++i, ++slot)
    {
        RefCounted* object = slot->object;
        if (object)
        {
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->Destroy(1);
        }
    }
}
}   // namespace f4m_1414735a0

// @f4 0x1414735f0
namespace f4m_1414735f0 {
extern "C" long _InterlockedDecrement(long volatile* value);

namespace GameScript {
namespace Internal {
class ScriptTimer {
public:
    long refCount;
};
}
}

extern void FUN_141473080(GameScript::Internal::ScriptTimer* timer, unsigned int flags);

template <class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* ptr) {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            FUN_141473080(ptr, 1);
    }
};

template <class T, template <class> class RefCount> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        if (ptr)
            RefCount<T>::Release(ptr);
    }
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1414735f0
void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        item[i].~Item();
}
}   // namespace f4m_1414735f0

// @f4 0x141473660
namespace f4m_141473660 {
class ScriptErrorArguments;

class BSFixedString {
public:
    explicit BSFixedString(const char* value) throw();

    const char* data;
};

struct CachedScriptErrorMessage {
    const void* dispatch;
    ScriptErrorArguments* arguments;
    BSFixedString text;
};

extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void FUN_142b57d10();
int FUN_142936bcc(void (*callback)());
void FUN_141470210(ScriptErrorArguments* arguments, BSFixedString* text);
BSFixedString* FUN_141b41ed0(BSFixedString* destination, const BSFixedString* source);

// src: RTTI (the cached script error interface) and the lazy text initialization.
BSFixedString* ReadCachedScriptErrorMessage(CachedScriptErrorMessage* message, BSFixedString* output)
{
    const uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        ::new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }

    if (message->text.data == DAT_1458d4170.data) {
        FUN_141470210(message->arguments, &message->text);
    }
    return FUN_141b41ed0(output, &message->text);
}
}   // namespace f4m_141473660

// @f4 0x1414736e0
namespace f4m_1414736e0 {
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
void FUN_14146fcb0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1414736e0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14146fcb0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1414736e0

// @f4 0x141473760
namespace f4m_141473760 {
// FUN_141473760: CachedErrorMessageImpl<lambda>, virtual function slot 1. Builds the cached
// message on first use (while it still equals the shared empty string, which is created once)
// and copies it to a_out.

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;

BSFixedString* FUN_141b41d40(BSFixedString* a_string, const char* a_text);
void FUN_142b57d10();
int FUN_142936bcc(void (*a_function)());
void FUN_1414707f0(void* a_capture, BSFixedString* a_message);
void FUN_141b41ed0(BSFixedString* a_dst, const BSFixedString& a_src);

class CachedLambdaErrorMessage
{
public:
    virtual void Unk_00();

    void FUN_141473760(BSFixedString* a_out);

    void* capture;
    BSFixedString message;
};

void CachedLambdaErrorMessage::FUN_141473760(BSFixedString* a_out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message.pData == DAT_1458d4170.pData) {
        FUN_1414707f0(capture, &message);
    }
    FUN_141b41ed0(a_out, message);
}
}   // namespace f4m_141473760

// @f4 0x1414737e0
namespace f4m_1414737e0 {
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
void FUN_14146fbb0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1414737e0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14146fbb0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1414737e0

// @f4 0x141473860
namespace f4m_141473860 {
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
void FUN_141470180(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141473860(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141470180(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141473860

// @f4 0x1414738e0
namespace f4m_1414738e0 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_142db5900[];

void FUN_141b41d40(BSFixedString* message, const char* text);
void FUN_141b41e70(BSFixedString* message, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_142b57d10();
void* FUN_140550b00(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* FUN_141b41ed0(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* FUN_1414738e0(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        FUN_141b41d40(&DAT_1458d4170, text);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        FUN_140550b00(&buffer, DAT_142db5900, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        FUN_141b41e70(&self->name, text);
    }
    return FUN_141b41ed0(name, &self->name);
}
}   // namespace f4m_1414738e0

// @f4 0x1414739b0
namespace f4m_1414739b0 {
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
void FUN_1414702a0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1414739b0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1414702a0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1414739b0

// @f4 0x141473a30
namespace f4m_141473a30 {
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
void FUN_14146f910(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141473a30(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14146f910(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141473a30

// @f4 0x141473ab0
namespace f4m_141473ab0 {
// src: RTTI (BSFixedString constructor symbol in the executable)
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    bool operator==(const BSFixedString& other) const { return m_data == other.m_data; }
    void* m_data;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern void DAT_142b57d10();

void FUN_1414706e0(void* context, BSFixedString* message);
void FUN_141b41ed0(void* destination, BSFixedString* source);
void FUN_142936bcc(void* cleanup);

struct CachedErrorMessage {
    void* unk00;
    void* unk08;
    BSFixedString cachedMessage;
};

void FUN_141473ab0(CachedErrorMessage* self, BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1u)) {
        DAT_1458d4178 |= 1u;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        FUN_142936bcc((void*)&DAT_142b57d10);
    }
    if (self->cachedMessage == DAT_1458d4170) {
        FUN_1414706e0(self->unk08, &self->cachedMessage);
    }
    FUN_141b41ed0(out, &self->cachedMessage);
}
}   // namespace f4m_141473ab0

// @f4 0x141473b30
namespace f4m_141473b30 {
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
void FUN_141470360(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141473b30(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141470360(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141473b30

// @f4 0x141473bb0
namespace f4m_141473bb0 {
// src: PC_PDB_2019 0x141473bb0

struct BSFixedString_141473bb0 {
    const char* data;
    bool operator==(const BSFixedString_141473bb0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_141473bb0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142db56e0[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_141473bb0* FUN_141b41d40(BSFixedString_141473bb0* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_141473bb0* FUN_141b41e70(BSFixedString_141473bb0* self, const char* s);
    BSFixedString_141473bb0* FUN_141b41ed0(BSFixedString_141473bb0* self, const BSFixedString_141473bb0& rhs);
}

struct BSStringT_141473bb0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_141473bb0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_141473bb0 {
    void* vtbl;
    const char** pStr;
    BSFixedString_141473bb0 cachedMsg;
    void GetErrorMsg(BSFixedString_141473bb0* arMessage) const;
};

void CachedErrorMessageImpl_141473bb0::GetErrorMsg(BSFixedString_141473bb0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_141473bb0 b;
            FUN_140550b00(&b, DAT_142db56e0, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_141473bb0*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_141473bb0

// @f4 0x141473c80
namespace f4m_141473c80 {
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
void FUN_14146f9b0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141473c80(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14146f9b0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141473c80

// @f4 0x141473d00
namespace f4m_141473d00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141473d00(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141473d00(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_141473d00

// @f4 0x141473d40
namespace f4m_141473d40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141473d40(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141473d40(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_141473d40

// @f4 0x141473d80
namespace f4m_141473d80 {
extern "C" __declspec(dllimport) int memcpy_s(void*, size_t, const void*, size_t);

struct Element_141473d80
{
    uint32_t key;
    uint8_t unk04[12];
};

struct Heap_141473d80
{
    Element_141473d80* elements;
    uint64_t unk08;
    uint32_t count;
};

uint32_t FUN_141473d80(Heap_141473d80* heap, uint32_t index)
{
    uint32_t count = heap->count;
    if (index >= count / 2)
        return index;

    Element_141473d80 saved;
    memcpy_s(&saved, 0x10, &heap->elements[index], 0x10);

    count = heap->count;
    uint32_t original = index;
    if (index >= count / 2)
        return index;

    do
    {
        uint32_t child = index * 2 + 1;
        if (child < count - 1)
        {
            uint32_t right = child + 1;
            if (heap->elements[child].key > heap->elements[right].key)
                child = right;
        }

        if (heap->elements[child].key > saved.key)
            break;

        memcpy_s(&heap->elements[index], 0x10, &heap->elements[child], 0x10);
        index = child;
        count = heap->count;
    } while (index < count / 2);

    if (index != original)
        memcpy_s(&heap->elements[index], 0x10, &saved, 0x10);

    return index;
}
}   // namespace f4m_141473d80

// @f4 0x141473e80
namespace f4m_141473e80 {
// An intrusive reference count for BSTSmartPointer.  src: RTTI
class BSTSmartPointerIntrusiveRefCount
{
};

// A pending script timer; m_uiFireTime orders it inside the timer heap.  src: PDB 2019-10-20
namespace GameScript
{
    namespace Internal
    {
        class ScriptTimer
        {
        public:
            uint32_t m_uiUnused;   // 0x00
            uint32_t m_uiFireTime; // 0x04
        };
    }

    namespace TimerEventHandler
    {
        // Orders two timers by the time they are due.  src: PDB 2019-10-20
        struct ScriptTimerCompare
        {
            bool operator()(const Internal::ScriptTimer* apLeft, const Internal::ScriptTimer* apRight) const
            {
                return apLeft->m_uiFireTime > apRight->m_uiFireTime;
            }
        };
    }
}

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    uint32_t MoveDown(uint32_t aiIndex);

public:
    BSTArray<T, Allocator> HeapArray; // 0x00
};

// Moves the element at aiIndex down to where it belongs, copying the elements it passes on its way up.
// src: PC_PDB_2019 0x141473e80
uint32_t BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::MoveDown(uint32_t aiIndex)
{
    if (aiIndex >= (HeapArray.size >> 1))
        return aiIndex;

    BSTSmartPointer<GameScript::Internal::ScriptTimer> tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    uint32_t uiHeapSize = HeapArray.size;
    uint32_t uiFirstIndex = aiIndex;
    if (aiIndex < (uiHeapSize >> 1))
    {
        uint32_t uiChild;
        do
        {
            uiChild = 2 * aiIndex + 1;
            if (uiChild < uiHeapSize - 1)
            {
                BSTSmartPointer<GameScript::Internal::ScriptTimer>* const pRight = &HeapArray[uiChild + 1];
                GameScript::Internal::ScriptTimer* const pLeft = HeapArray[uiChild].m_pObject;
                if (pLeft == nullptr || pRight->m_pObject == nullptr || pLeft->m_uiFireTime > pRight->m_pObject->m_uiFireTime)
                    uiChild = uiChild + 1;
            }

            GameScript::Internal::ScriptTimer* const pChild = HeapArray[uiChild].m_pObject;
            if (pChild == nullptr)
                break;
            if (tempBuffer.m_pObject == nullptr)
                break;
            if (pChild->m_uiFireTime > tempBuffer.m_pObject->m_uiFireTime)
                break;

            memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &HeapArray[uiChild], sizeof(tempBuffer));
            uiHeapSize = HeapArray.size;
            aiIndex = uiChild;
        } while (uiChild < (uiHeapSize >> 1));

        if (aiIndex != uiFirstIndex)
            memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    }

    return aiIndex;
}
}   // namespace f4m_141473e80

// @f4 0x141473f90
namespace f4m_141473f90 {
struct GameScript_TimerEventHandler_WaitingTimer;  // GameScript::TimerEventHandler::WaitingTimer

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>
struct GameScript_TimerEventHandler_WaitingTimerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GameScript_TimerEventHandler_WaitingTimerArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(GameScript::TimerEventHandler::WaitingTimer) */);
}
}   // namespace f4m_141473f90

// @f4 0x141473fc0
namespace f4m_141473fc0 {
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141473fc0

// @f4 0x141473ff0
namespace f4m_141473ff0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

struct HeapEntry_141473ff0
{
    uint32_t key;
    uint32_t data[3];
};

struct Heap_141473ff0
{
    HeapEntry_141473ff0* entries;
};

uint32_t FUN_141473ff0(Heap_141473ff0* heap, uint32_t index)
{
    if (index == 0)
        return 0;

    HeapEntry_141473ff0 moving;
    memcpy_s(&moving, sizeof(moving), &heap->entries[index], sizeof(HeapEntry_141473ff0));
    uint32_t start = index;
    while (index > 0)
    {
        uint32_t parent = (index - 1) >> 1;
        if (!(heap->entries[parent].key > moving.key))
            break;
        memcpy_s(&heap->entries[index], sizeof(HeapEntry_141473ff0), &heap->entries[parent], sizeof(HeapEntry_141473ff0));
        index = parent;
    }
    if (index != start)
        memcpy_s(&heap->entries[index], sizeof(HeapEntry_141473ff0), &moving, sizeof(HeapEntry_141473ff0));
    return index;
}
}   // namespace f4m_141473ff0
