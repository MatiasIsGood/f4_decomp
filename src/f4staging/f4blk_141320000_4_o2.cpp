// src/f4staging/f4blk_141320000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141324010
namespace f4m_141324010 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted141324010 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer141324010 {
    RefCounted141324010* object;

    SmartPointer141324010* FUN_141324010(const SmartPointer141324010& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer141324010* SmartPointer141324010::FUN_141324010(const SmartPointer141324010& other)
{
    RefCounted141324010* newObject = other.object;
    RefCounted141324010* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_141324010

// @f4 0x141324050
namespace f4m_141324050 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_1412dcc10(NiObject* object1, NiObject* object2);

NiObject* FUN_141324050(NiObject* object1, NiObject* object2)
{
    FUN_1412dcc10(object1, object2);
    FUN_1412dcc10(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_141324050

// @f4 0x1413240a0
namespace f4m_1413240a0 {
// Smart-pointer assignment helpers. // src: PDB 1.10.155
extern "C" void FUN_1412d07d0(void* aDest, const void* aSrc);
extern "C" void FUN_1412dcc10(void* aDest, const void* aSrc);

// src: PDB 1.10.155 - BSScript::MergedBoundScript.
struct QueuedObjectBoundInfo
{
    void* pkChildScript;   // src: PDB 1.10.155
    void* pkParentScript;  // src: PDB 1.10.155

    QueuedObjectBoundInfo& operator=(const QueuedObjectBoundInfo& other)
    {
        FUN_1412dcc10(&pkChildScript, &other.pkChildScript);
        FUN_1412dcc10(&pkParentScript, &other.pkParentScript);
        return *this;
    }
};

// src: PDB 1.10.155 - GameScript::ObjectBindPolicy::QueuedObject.
struct QueuedObject
{
    void* kCreatedObject;                 // src: PDB 1.10.155
    QueuedObjectBoundInfo kBoundInfo;     // src: PDB 1.10.155
};

// GameScript::ObjectBindPolicy::QueuedObject::operator=  // src: PDB 1.10.155
QueuedObject& FUN_1413240a0(QueuedObject* self, const QueuedObject& other)
{
    FUN_1412d07d0(&self->kCreatedObject, &other.kCreatedObject);
    self->kBoundInfo = other.kBoundInfo;
    return *self;
}
}   // namespace f4m_1413240a0

// @f4 0x1413242a0
namespace f4m_1413242a0 {
void FUN_14131bee0(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413242a0(char* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* v2 = *reinterpret_cast<char**>(p1);
    char* v3 = *reinterpret_cast<char**>(v1);
    FUN_14131bee0(v3, v2);
    return 1;
}
}   // namespace f4m_1413242a0

// @f4 0x1413242c0
namespace f4m_1413242c0 {
void FUN_141323f50(void*, void*);

bool FUN_1413242c0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141323f50(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_1413242c0

// @f4 0x1413242e0
namespace f4m_1413242e0 {
void FUN_1426e39a0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413242e0(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value2 = *reinterpret_cast<char**>(value1);
        char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t, char*)>(value1))[7](value1, 0xA0, arg1);
        char* value4 = *reinterpret_cast<char**>(arg0);
        FUN_1426e39a0(value4, result3);
    }
    return 1;
}
}   // namespace f4m_1413242e0

// @f4 0x141324320
namespace f4m_141324320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_1426fd350(void*, int);

void* FUN_141324320(Object* apArg1, int apArg2)
{
    apArg1->m20 = 0;
    FUN_1426fd350(&apArg1->m8, apArg2);
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_141324320

// @f4 0x141324390
namespace f4m_141324390 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_1426f0960(void*, int);

void* FUN_141324390(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    FUN_1426f0960(&apArg1->m8, apArg2);
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_141324390

// @f4 0x141324400
namespace f4m_141324400 {
// src: PC_PDB_2019 0x141324400
// Game/Script/BGSGameScriptObjectBindPolicy.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace GameScript
{
namespace ObjectBindPolicy
{
struct QueuedObject
{
    ~QueuedObject();

    unsigned __int64 uiHandle;
    void* pObject;
    unsigned int uiFlags;
};
}
}

// A shared array that stores a single element in place.
template <class T>
struct BSTSmallSharedArray
{
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(&kData)->~T();
    }

    unsigned int uiSize;
    // One element is stored in place; more live in a shared heap block.
    union
    {
        T* pHeap;
        unsigned __int64 auiLocal[(sizeof(T) + 7) / 8];
    } kData;
};

template <class KEY, class VALUE, class STORAGE>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }

    KEY kKey;
    VALUE kValue;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage;

typedef BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
                             BSTScatterTableDefaultKVStorage> QueuedObjectEntry;

void* FUN_141324400(QueuedObjectEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~QueuedObjectEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace f4m_141324400

// @f4 0x141324470
namespace f4m_141324470 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_1426ff320(void*, int);

Object* FUN_141324470(Object* apArg1, int apArg2)
{
    void* value6 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            FUN_1426ff320(value, apArg2);
            FUN_141b41e60(&value->m8);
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
}   // namespace f4m_141324470

// @f4 0x141324520
namespace f4m_141324520 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141324520 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141324520* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141324520* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141324520* CachedErrorMessageImpl141324520::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141324520

// @f4 0x141324590
namespace f4m_141324590 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141324590 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141324590* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141324590* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141324590* CachedErrorMessageImpl141324590::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141324590

// @f4 0x141324600
namespace f4m_141324600 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141324600 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141324600* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141324600* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141324600* CachedErrorMessageImpl141324600::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141324600

// @f4 0x141324670
namespace f4m_141324670 {
struct MemoryManager;
struct ErrorDetails;

struct FixedString
{
    const void* entry;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorDetails* details;
    FixedString message;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(FixedString*);
void FUN_14270a140(CachedErrorMessage*);
void FUN_141b0f450(MemoryManager*, int32_t* state);
void FUN_141b0f2e0(MemoryManager*, void* allocation, bool aligned);

CachedErrorMessage* FUN_141324670(CachedErrorMessage* error, uint32_t deletionFlags)
{
    FUN_141b41e60(&error->message);
    FUN_14270a140(error);

    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, error, false);
    }
    return error;
}
}   // namespace f4m_141324670

// @f4 0x1413246e0
namespace f4m_1413246e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413246e0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413246e0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1413246e0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413246e0* CachedErrorMessageImpl1413246e0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413246e0

// @f4 0x141324750
namespace f4m_141324750 {
// The cached error message object of a script lambda: its base part, then a member at +0x10.
struct CachedErrorMessage
{
    void* vtable;
    void* unk08;
    void* message;
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b41e60(void** member);
void FUN_14270a140(CachedErrorMessage* object);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
CachedErrorMessage* FUN_141324750(CachedErrorMessage* object, unsigned int deleteFlags)
{
    FUN_141b41e60(&object->message);
    FUN_14270a140(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141324750

// @f4 0x1413247c0
namespace f4m_1413247c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1413247c0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1413247c0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1413247c0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1413247c0* CachedErrorMessageImpl1413247c0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413247c0

// @f4 0x141324830
namespace f4m_141324830 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl141324830 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl141324830* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl141324830* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl141324830* CachedErrorMessageImpl141324830::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_141324830

// @f4 0x1413248a0
namespace f4m_1413248a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141323e90(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1413248a0(void* apArg1, int apArg2)
{
    FUN_141323e90(apArg1, apArg2);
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
}   // namespace f4m_1413248a0

// @f4 0x141324900
namespace f4m_141324900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426fd350(void*, int);

void* FUN_141324900(void* apArg1, int apArg2)
{
    FUN_1426fd350(apArg1, apArg2);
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
}   // namespace f4m_141324900

// @f4 0x141324960
namespace f4m_141324960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14271b7e0(void*, int);

void* FUN_141324960(void* apArg1, int apArg2)
{
    FUN_14271b7e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_141324960

// @f4 0x1413249d0
namespace f4m_1413249d0 {
class BSScrapArrayAllocator {
public:
    void* vtable;
    void* data;
    uint32_t capacity;
};

struct RefObject {
    volatile long refCount;
};

struct Element {
    RefObject* first;
    RefObject* second;
};

struct ElementArray : BSScrapArrayAllocator, BSTArrayBase {
};

uint32_t FUN_1413249d0(ElementArray* array, Element* source)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(Element));
    Element* destination = (Element*)array->data + index;
    if (destination) {
        destination->first = source->first;
        if (source->first) {
            _InterlockedIncrement(&source->first->refCount);
        }
        destination->second = source->second;
        if (source->second) {
            _InterlockedIncrement(&source->second->refCount);
        }
    }
    return index;
}
}   // namespace f4m_1413249d0

// @f4 0x141324a50
namespace f4m_141324a50 {
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_141324a50(PointerArray* array, void** item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return index;
}
}   // namespace f4m_141324a50

// @f4 0x141324ab0
namespace f4m_141324ab0 {
struct BSScript_MergedBoundScript;  // BSScript::MergedBoundScript
class ScrapHeap;

// BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>
struct BSScript_MergedBoundScriptArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_MergedBoundScriptArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::MergedBoundScript) */);
}
}   // namespace f4m_141324ab0

// @f4 0x141324af0
namespace f4m_141324af0 {
struct UInt64;  // unsigned___int64

// BSTArray<unsigned___int64, BSTArrayHeapAllocator>
struct UInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(unsigned___int64) */);
}
}   // namespace f4m_141324af0

// @f4 0x141324b30
namespace f4m_141324b30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141324b30(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 48;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141324b30

// @f4 0x141324c20
namespace f4m_141324c20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b114b0(Object*);
void* FUN_141b41e60(void*);
void* FUN_1426ff320(void*);

void FUN_141324c20(Object* apArg1, unsigned char apArg2)
{
    Object2* value13 = (Object2*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value11 = (Object2*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m8;
            int value2 = apArg1->m18;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value10;
            do
            {
                value10 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        FUN_1426ff320(value5);
                        FUN_141b41e60(&value5->m8);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(DAT_1438cc980, value5, 0);
                    }
                    value10 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b114b0(apArg1);
        }
        apArg1->m18 = 0;
        value13 = value11;
    }
}
}   // namespace f4m_141324c20

// @f4 0x141324ce0
namespace f4m_141324ce0 {
void FUN_1426fd350(uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_141324ce0(int64_t argument1,char argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 8);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);

      do {

        FUN_1426fd350((uint64_t)(value1));

        value1 = value1 + 0x18;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      FUN_141b114b0((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 0x18) = 0;

  }

  return;

}
}   // namespace f4m_141324ce0

// @f4 0x141324d50
namespace f4m_141324d50 {
struct UInt64;  // unsigned___int64

// BSTArray<unsigned___int64, BSTArrayHeapAllocator>
struct UInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UInt64Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141324d50

// @f4 0x141324da0
namespace f4m_141324da0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct Payload_141324da0;

struct Entry_141324da0
{
    Payload_141324da0* payload;   // 0x00
    char sub[0x10];               // 0x08
};

void FUN_141323e90(void* single) throw();
void FUN_140cf8360(void* sub) throw();
int FUN_1426ed210(Payload_141324da0* p) throw();
void FUN_1426ebfa0(Payload_141324da0* p) throw();

inline void Free_141324da0(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

struct Container_141324da0
{
    uint32_t count;       // 0x00
    uint32_t pad04;
    union
    {
        char single[16];
        Entry_141324da0* entries;   // 0x08
    };

    void FUN_141324da0();
};

void Container_141324da0::FUN_141324da0()
{
    if (count == 1)
    {
        FUN_141323e90(single);
        count = 0;
        return;
    }
    if (count > 1)
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            Entry_141324da0* e = &entries[i];
            FUN_140cf8360(e->sub);
            Payload_141324da0* p = e->payload;
            if (p && !FUN_1426ed210(p))
            {
                FUN_1426ebfa0(p);
                Free_141324da0(p);
            }
        }
        Free_141324da0(entries);
        count = 0;
        return;
    }
    count = 0;
}
}   // namespace f4m_141324da0

// @f4 0x141324eb0
namespace f4m_141324eb0 {
// The extra-data list of an inventory stack.
class ExtraDataList {
public:
    void FUN_140097c20(uint16_t& uniqueID, uint32_t& baseID) const;
};

// One stack of an inventory item.
struct InventoryStack {
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    InventoryStack* nextStack;
    ExtraDataList* extra;      // +0x18
};

// Matches inventory stacks by their unique id.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* const* vtable;
    uint16_t uniqueID;         // +0x08

    bool FUN_141324eb0(const InventoryStack& stack) const;
};

// True when the stack's extra data carries this functor's unique id.
bool UniqueIDCompareFunctor::FUN_141324eb0(const InventoryStack& stack) const
{
    uint16_t stackID = 0;
    uint32_t baseID = 0;
    stack.extra->FUN_140097c20(stackID, baseID);
    return stackID == uniqueID;
}
}   // namespace f4m_141324eb0
