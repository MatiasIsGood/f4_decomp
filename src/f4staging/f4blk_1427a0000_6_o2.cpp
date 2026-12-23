// src/f4staging/f4blk_1427a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <functional>

// @f4 0x1427a61d0
namespace f4m_1427a61d0 {
extern unsigned char DAT_1438be1a4[];
extern unsigned char DAT_1438be1a8[];
extern unsigned char DAT_1438be1ac[];
extern unsigned char DAT_1438be1b0[];
extern unsigned char DAT_1438be1b4[];
extern unsigned char DAT_1438be1b8[];
extern unsigned char DAT_1438c31a8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
extern unsigned char DAT_1458d4170[];
extern int DAT_1458d4178;
extern const char DAT_142c4bb83[];
void DAT_142b57d10(void);

void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b10d00(void*);
void FUN_141b41ca0(void*);
void FUN_141b41d40(void*, const char*);
void FUN_141b41d70(void*, void*);

static inline void* GetScrapHeap()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0e470(DAT_1438cc980);
}

struct ScrapArray
{
    uint64_t m0;
    uint64_t m8;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;

    void Init()
    {
        m0 = 0;
        m8 = 0;
        m10 = 0;
        FUN_141b10d00(&m18);
    }
};

struct DebugInfo
{
    uint64_t m0;
    ScrapArray a1;
    ScrapArray a2;
    ScrapArray a3;

    void Init()
    {
        m0 = 0;
        a1.Init();
        a2.Init();
        a3.Init();
    }
};

struct ScrapHashMap
{
    uint32_t m0;
    uint32_t m4;
    uint32_t m8;
    uint32_t mc;
    uint32_t m10;
    uint32_t m14;
    void* m18;
    void* volatile m20;
    void* volatile m28;

    void Init(void* sentinel)
    {
        mc = 0;
        m10 = 0;
        m14 = 0;
        m18 = sentinel;
        m20 = GetScrapHeap();
        m28 = 0;
    }
};

struct Object
{
    void* sSourceFilename;
    uint64_t CompilationTime;
    void* sUsername;
    void* sComputerName;
    uint8_t bHasDebugInfo;
    uint8_t pad21[7];
    DebugInfo ObjDebugInfo;
    ScrapHashMap UserFlagInfo;
    void* sName;
    void* sParentClass;
    void* sDocString;
    uint8_t bConst;
    uint8_t pad_d9[3];
    uint32_t uiUserFlags;
    ScrapHashMap Variables;
    ScrapHashMap Properties;
    ScrapHashMap StaticFunctions;
    ScrapHashMap ChildStructs;
    ScrapHashMap EmptyState;
    ScrapHashMap States;
    uint32_t uiTotalStateFunctions;
    uint32_t pad204;
    ScrapHashMap InitialValues;
    void* sAutoState;
};

Object* FUN_1427a61d0(Object* apArg1)
{
    FUN_141b41ca0(&apArg1->sSourceFilename);
    apArg1->CompilationTime = 0;
    FUN_141b41ca0(&apArg1->sUsername);
    FUN_141b41ca0(&apArg1->sComputerName);
    apArg1->bHasDebugInfo = 0;
    apArg1->ObjDebugInfo.Init();
    apArg1->UserFlagInfo.Init(DAT_1438c31a8);
    FUN_141b41ca0(&apArg1->sName);
    FUN_141b41ca0(&apArg1->sParentClass);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }
    FUN_141b41d70(&apArg1->sDocString, DAT_1458d4170);
    apArg1->bConst = 0;
    apArg1->uiUserFlags = 0;
    apArg1->Variables.Init(DAT_1438be1a4);
    apArg1->Properties.Init(DAT_1438be1ac);
    apArg1->StaticFunctions.Init(DAT_1438be1b0);
    apArg1->ChildStructs.Init(DAT_1438be1b4);
    apArg1->EmptyState.Init(DAT_1438be1b0);
    apArg1->States.Init(DAT_1438be1b8);
    apArg1->uiTotalStateFunctions = 0;
    apArg1->InitialValues.Init(DAT_1438be1a8);
    FUN_141b41ca0(&apArg1->sAutoState);
    return apArg1;
}
}   // namespace f4m_1427a61d0

// @f4 0x1427a6560
namespace f4m_1427a6560 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer<T, RefPolicy>& operator=(const BSTSmartPointer<T, RefPolicy>& rhs) {
        T* oldPtr = pPtr;
        T* newPtr = rhs.pPtr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
            }
            pPtr = newPtr;
            if (oldPtr && _InterlockedDecrement(reinterpret_cast<long*>(&oldPtr->refCount)) == 0) {
                delete oldPtr;
            }
        }
        return *this;
    }
};

namespace BSScript {

class IFunction {
public:
    virtual ~IFunction();
    uint32_t refCount;
};

class TypeInfo {
public:
    uint64_t uData;

    TypeInfo(const TypeInfo& other) : uData(other.uData) {}
};

class PropertyTypeInfo {
public:
    enum Permissions {
        kNone = 0,
        kReadOnly = 1,
        kWriteOnly = 2,
        kReadWrite = 3
    };

    BSFixedString sParentObjName;
    BSFixedString sPropertyName;
    TypeInfo kType;
    Permissions ePermissions;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
    uint32_t uiAutoVarIndex;
    uint32_t uiUserFlags;
    BSFixedString sDocString;

    PropertyTypeInfo(
        const BSFixedString& asParentObjName,
        const BSFixedString& asPropertyName,
        TypeInfo akType,
        Permissions aePermissions,
        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& akGetFunc,
        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& akSetFunc,
        unsigned int auiAutoVarIndex,
        unsigned int auiUserFlags,
        const BSFixedString& asDocString);
};

// src: PC_PDB_2019 0x1427a6560
PropertyTypeInfo::PropertyTypeInfo(
    const BSFixedString& asParentObjName,
    const BSFixedString& asPropertyName,
    TypeInfo akType,
    Permissions aePermissions,
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& akGetFunc,
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& akSetFunc,
    unsigned int auiAutoVarIndex,
    unsigned int auiUserFlags,
    const BSFixedString& asDocString)
    : sParentObjName(asParentObjName)
    , sPropertyName(asPropertyName)
    , kType(akType)
    , ePermissions(aePermissions)
    , kGetFunction()
    , kSetFunction()
    , uiAutoVarIndex(auiAutoVarIndex)
    , uiUserFlags(auiUserFlags)
    , sDocString(asDocString)
{
    if ((ePermissions == kReadOnly || ePermissions == kReadWrite) && uiAutoVarIndex == 0xFFFFFFFFu) {
        kGetFunction = akGetFunc;
    }
    if ((ePermissions == kWriteOnly || ePermissions == kReadWrite) && uiAutoVarIndex == 0xFFFFFFFFu) {
        kSetFunction = akSetFunc;
    }
}

} // namespace BSScript
}   // namespace f4m_1427a6560

// @f4 0x1427a6660
namespace f4m_1427a6660 {
extern "C" const unsigned char DAT_14307bf38[];
extern "C" unsigned char DAT_1438469f4[];

void FUN_141b41d70(void* self, const void* arSource);
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);

// Object type information the smart pointer may refer to; only the
// intrusive reference count is touched here.  src: PDB 1.10.155
struct BSScriptObjectTypeInfo
{
    const void* __vftable;  // 0x00
    long uiRefCount;        // 0x08
};

// Intrusive smart pointer: one raw pointer.  src: PDB 1.10.155
struct BSTSmartPointerObjectTypeInfo
{
    BSScriptObjectTypeInfo* pPtr;
};

// The element buffer of a struct's variable array.  src: PDB 1.10.155
struct BSScriptStructVarArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Variable-name to index scatter table.  src: PDB 1.10.155
struct BSTVarNameIndexMap
{
    unsigned char pad00[8];   // 0x00
    int32_t pad08;            // 0x08
    uint32_t uiSize;          // 0x0c
    uint32_t uiFree;          // 0x10
    uint32_t uiLastFree;      // 0x14
    const void* pTerminator;  // 0x18
    unsigned char pad20[8];   // 0x20
    void* pTable;             // 0x28
};

// Type information of a script struct.  src: PDB 1.10.155
struct BSScriptStructTypeInfo
{
    const void* __vftable;                        // 0x00
    long uiRefCount;                              // 0x08
    BSFixedString sName;                          // 0x10
    BSTSmartPointerObjectTypeInfo pContainingObjTypeInfo;  // 0x18
    BSScriptStructVarArray VariablesA;            // 0x20
    BSTVarNameIndexMap VarNameIndexMap;           // 0x38
    int32_t eLinkedValid;                         // 0x68
};

// BSScript::StructTypeInfo::StructTypeInfo  src: PDB 1.10.155
BSScriptStructTypeInfo* FUN_1427a6660(BSScriptStructTypeInfo* self, const BSFixedString* asName, const BSTSmartPointerObjectTypeInfo* apContainingObjType)
{
    long* pRefCount = &self->uiRefCount;
    const void** ppVtbl = &self->__vftable;
    *pRefCount = 0;
    *ppVtbl = DAT_14307bf38;
    FUN_141b41d70(&self->sName, asName);
    self->pContainingObjTypeInfo.pPtr = apContainingObjType->pPtr;
    if (apContainingObjType->pPtr != nullptr)
        _InterlockedIncrement(&apContainingObjType->pPtr->uiRefCount);
    FUN_141b10fd0(&self->VariablesA.allocator);
    FUN_141b10d00(&self->VariablesA.base);
    self->VarNameIndexMap.pTerminator = DAT_1438469f4;
    self->VarNameIndexMap.uiSize = 0;
    self->VarNameIndexMap.uiFree = 0;
    self->VarNameIndexMap.uiLastFree = 0;
    self->VarNameIndexMap.pTable = nullptr;
    self->eLinkedValid = 0;
    return self;
}
}   // namespace f4m_1427a6660

// @f4 0x1427a66e0
namespace f4m_1427a66e0 {
void FUN_1427a85a0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1427a66e0(void* apArg1)
{
    FUN_1427a85a0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_1427a66e0

// @f4 0x1427a6700
namespace f4m_1427a6700 {
struct ArrayCount
{
    uint32_t size;
};

struct ResourceArray
{
    void* dispatch;
    void* entries;
    uint64_t allocationState;
    ArrayCount count;

    void FUN_1427a6700();
};

void FUN_1427a85a0(ResourceArray* array, bool releaseStorage);
void FUN_141b10fc0(ArrayCount* count);

void ResourceArray::FUN_1427a6700()
{
    FUN_1427a85a0(this, true);
    return FUN_141b10fc0(&count);
}
}   // namespace f4m_1427a6700

// @f4 0x1427a67b0
namespace f4m_1427a67b0 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_1427aa650(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_1427a67b0(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_1427aa650(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_1427a67b0

// @f4 0x1427a6850
namespace f4m_1427a6850 {
// A shared object released by reference count.  src: reasoned name
struct SharedObject_1427a6850
{
    virtual ~SharedObject_1427a6850();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_1427a6850
{
    uint64_t unk00;                  // 0x00
    SharedObject_1427a6850* value;   // 0x08
    MapEntry_1427a6850* next;        // 0x10
};

// src: reasoned name
struct HashMap_1427a6850
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry_1427a6850* buckets;     // 0x20
};

void FUN_141b14580(void* allocator, void* memory);
void FUN_141b41e60(MapEntry_1427a6850* entry);
void FUN_1427aa660(MapEntry_1427a6850* entry, SharedObject_1427a6850** value);

void FUN_1427a6850(HashMap_1427a6850* map)
{
    MapEntry_1427a6850* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1427aa660(entry, &entry->value);
                    SharedObject_1427a6850* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1427a6850

// @f4 0x1427a6920
namespace f4m_1427a6920 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_1427aa680(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_1427a6920(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_1427aa680(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_1427a6920

// @f4 0x1427a69d0
namespace f4m_1427a69d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void FUN_1427a69d0();
};

void FUN_141b41e60(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_1427a69d0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_141b41e60(this);
}
}   // namespace f4m_1427a69d0

// @f4 0x1427a6aa0
namespace f4m_1427a6aa0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void FUN_1427a6aa0(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_1427a6aa0

// @f4 0x1427a6bd0
namespace f4m_1427a6bd0 {
void FUN_1427a6bd0(std::function<void()>* callback)
{
    callback->~function();
}
}   // namespace f4m_1427a6bd0

// @f4 0x1427a6c50
namespace f4m_1427a6c50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6c50();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6c50()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6c50

// @f4 0x1427a6c70
namespace f4m_1427a6c70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6c70();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6c70()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6c70

// @f4 0x1427a6c90
namespace f4m_1427a6c90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6c90();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6c90()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6c90

// @f4 0x1427a6cb0
namespace f4m_1427a6cb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6cb0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6cb0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6cb0

// @f4 0x1427a6cd0
namespace f4m_1427a6cd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6cd0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6cd0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6cd0

// @f4 0x1427a6cf0
namespace f4m_1427a6cf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6cf0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6cf0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6cf0

// @f4 0x1427a6d10
namespace f4m_1427a6d10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6d10();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6d10()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6d10

// @f4 0x1427a6d30
namespace f4m_1427a6d30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6d30();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6d30()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6d30

// @f4 0x1427a6d50
namespace f4m_1427a6d50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6d50();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6d50()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6d50

// @f4 0x1427a6d70
namespace f4m_1427a6d70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6d70();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6d70()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6d70

// @f4 0x1427a6d90
namespace f4m_1427a6d90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6d90();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6d90()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6d90

// @f4 0x1427a6db0
namespace f4m_1427a6db0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6db0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6db0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6db0

// @f4 0x1427a6dd0
namespace f4m_1427a6dd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6dd0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6dd0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6dd0

// @f4 0x1427a6df0
namespace f4m_1427a6df0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6df0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6df0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6df0

// @f4 0x1427a6e10
namespace f4m_1427a6e10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6e10();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6e10()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6e10

// @f4 0x1427a6e30
namespace f4m_1427a6e30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6e30();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6e30()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6e30

// @f4 0x1427a6e50
namespace f4m_1427a6e50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6e50();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6e50()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6e50

// @f4 0x1427a6e70
namespace f4m_1427a6e70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6e70();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6e70()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6e70

// @f4 0x1427a6e90
namespace f4m_1427a6e90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6e90();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6e90()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6e90

// @f4 0x1427a6eb0
namespace f4m_1427a6eb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6eb0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6eb0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6eb0

// @f4 0x1427a6ed0
namespace f4m_1427a6ed0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6ed0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6ed0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6ed0

// @f4 0x1427a6ef0
namespace f4m_1427a6ef0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6ef0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6ef0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6ef0

// @f4 0x1427a6f10
namespace f4m_1427a6f10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6f10();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6f10()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6f10

// @f4 0x1427a6f30
namespace f4m_1427a6f30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6f30();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6f30()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6f30

// @f4 0x1427a6f50
namespace f4m_1427a6f50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6f50();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6f50()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6f50

// @f4 0x1427a6f70
namespace f4m_1427a6f70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6f70();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6f70()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6f70

// @f4 0x1427a6f90
namespace f4m_1427a6f90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1427a6f90();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1427a6f90()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1427a6f90

// @f4 0x1427a6fc0
namespace f4m_1427a6fc0 {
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
void FUN_1427a6fc0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427a6fc0
