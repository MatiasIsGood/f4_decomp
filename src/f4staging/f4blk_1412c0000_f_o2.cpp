// src/f4staging/f4blk_1412c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1412cf070
namespace f4m_1412cf070 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer_1412cf070
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint64_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer_1412cf070* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

// src: PC_PDB_2019 0x1412cf070
template <>
BSStorageDefs::ErrorCode BSStorage::Write<uint64_t>(uint64_t akValue)
{
    if (UseStreamBuffer && upStreamBuffer)
    {
        BSStorageDefs::ErrorCode error = PrepareStreamBuffer(8);
        if (error == BSStorageDefs::kNone)
        {
            StreamBuffer_1412cf070* b = upStreamBuffer;
            *b->cursor = akValue;
            b->cursor += 1;
        }
        return error;
    }
    return Write(8, &akValue);
}
}   // namespace f4m_1412cf070

// @f4 0x1412cf210
namespace f4m_1412cf210 {
void FUN_141b10d00(void* apThis);

void** FUN_1412cf210(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1412cf210

// @f4 0x1412cf240
namespace f4m_1412cf240 {
void FUN_141b10d00(void* apThis);

void** FUN_1412cf240(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1412cf240

// @f4 0x1412cf270
namespace f4m_1412cf270 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412cf270: construct the array allocator and base, then return it.
void* FUN_1412cf270(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412cf270

// @f4 0x1412cf290
namespace f4m_1412cf290 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412cf290: construct the array allocator and base, then return it.
void* FUN_1412cf290(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412cf290

// @f4 0x1412cf380
namespace f4m_1412cf380 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1412cf380(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1412cf380

// @f4 0x1412cf490
namespace f4m_1412cf490 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_1412cf490(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_1412cf490

// @f4 0x1412cf510
namespace f4m_1412cf510 {
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412cf510(char* arg0, char* arg1, char* arg2, char* arg3)
{
    FUN_141b41d70(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg3);
    if (value3 != 0) {
        long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_1412cf510

// @f4 0x1412cf6e0
namespace f4m_1412cf6e0 {
void FUN_1426ed160(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* FUN_1412cf6e0(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        FUN_1426ed160(rhs->pointee);
    return self;
}
}   // namespace f4m_1412cf6e0

// @f4 0x1412cf730
namespace f4m_1412cf730 {
extern char DAT_142d8dfc8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412cf730(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8dfc8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412cf730

// @f4 0x1412cf770
namespace f4m_1412cf770 {
extern char DAT_142d8e108;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412cf770(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8e108;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412cf770

// @f4 0x1412cf7b0
namespace f4m_1412cf7b0 {
extern char DAT_142d8e120;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412cf7b0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8e120;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412cf7b0

// @f4 0x1412cf830
namespace f4m_1412cf830 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_1412cf830
{
	void* pA;
	BSFixedString kName;
	void* pC;
	FUN_1412cf830(const FUN_1412cf830& aOther);
};

FUN_1412cf830::FUN_1412cf830(const FUN_1412cf830& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace f4m_1412cf830

// @f4 0x1412cf870
namespace f4m_1412cf870 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_1412cf870
{
	void* pA;
	BSFixedString kName;
	void* pC;
	FUN_1412cf870(const FUN_1412cf870& aOther);
};

FUN_1412cf870::FUN_1412cf870(const FUN_1412cf870& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace f4m_1412cf870

// @f4 0x1412cf8b0
namespace f4m_1412cf8b0 {
void FUN_1412d4400(void* apThis);

void* FUN_1412cf8b0(void* apThis)
{
	FUN_1412d4400(apThis);
	return apThis;
}
}   // namespace f4m_1412cf8b0

// @f4 0x1412cf8d0
namespace f4m_1412cf8d0 {
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412cf8d0(char* p0, char* p1)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    *reinterpret_cast<uint32_t*>(p0) = v1;
    FUN_141b41d70((p0 + 0x8), (p1 + 0x8));
    return p0;
}
}   // namespace f4m_1412cf8d0

// @f4 0x1412cf930
namespace f4m_1412cf930 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_1412cf930
{
	void* pA;
	BSFixedString kName;
	void* pC;
	FUN_1412cf930(const FUN_1412cf930& aOther);
};

FUN_1412cf930::FUN_1412cf930(const FUN_1412cf930& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace f4m_1412cf930

// @f4 0x1412cf970
namespace f4m_1412cf970 {
// Adds a reference to the object held by the source slot and stores it in the destination slot.
void FUN_141b41d70(void** destination, void** source);

struct FnStruct {
    void* field0;
    void* field8;
    void* field10;
};

FnStruct* FUN_1412cf970(FnStruct* self, void* value, void** source, void* owner) {
    self->field0 = value;
    FUN_141b41d70(&self->field8, source);
    self->field10 = owner;
    return self;
}
}   // namespace f4m_1412cf970

// @f4 0x1412cf9b0
namespace f4m_1412cf9b0 {
void FUN_1426ed160(char*);
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412cf9b0(char* arg0, char* arg1, uint32_t arg2, char* arg3)
{
    *reinterpret_cast<uint32_t*>(arg0) = 0;
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        FUN_1426ed160(value2);
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = arg2;
    FUN_141b41d70((arg0 + 0x18), arg3);
    return arg0;
}
}   // namespace f4m_1412cf9b0

// @f4 0x1412cfa10
namespace f4m_1412cfa10 {
// The fixed-string copy constructor.  src: RTTI (BSFixedString)
extern "C" void FUN_141b41d70(void* pDest, const void* pSource);

// The record built by the constructor.  src: reasoned name
struct Record {
    uint32_t m_uField00;     // +0x00
    uint32_t m_pad04;
    void* m_pField08;        // +0x08
    uint32_t m_uField10;     // +0x10
    uint32_t m_pad14;
    uint8_t m_kName18[8];    // +0x18
};

// Constructs a record from an id and a name.  src: reasoned name
Record* FUN_1412cfa10(Record* self, uint32_t uId, const void* pName)
{
    char* pDest = (char*)self + 0x18;
    uint32_t* pId = (uint32_t*)(pDest - 8);

    *(uint32_t*)(pDest - 0x18) = 0;
    *(void**)(pDest - 0x10) = NULL;
    *pId = uId;

    FUN_141b41d70(pDest, pName);

    return self;
}
}   // namespace f4m_1412cfa10

// @f4 0x1412cfa40
namespace f4m_1412cfa40 {
// src: PC_PDB_2019 0x1412cfa40
// GameScript::Internal::CallbackList::CallbackList: an empty callback list for the sender form.

class BSFixedString
{
public:
    BSFixedString();

    const char* pData;
};

// The constructors of the array bases are not declared in BSTArray.h yet; they are called by placeholder.
struct BSTArrayHeapAllocatorInit : BSTArrayHeapAllocator
{
    void FUN_141b10fd0();  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
};

struct BSTArrayBaseInit : BSTArrayBase
{
    void FUN_141b10d00();  // BSTArrayBase::BSTArrayBase
};

template <class T>
class BSTArray : public BSTArrayHeapAllocatorInit, public BSTArrayBaseInit
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocatorInit::FUN_141b10fd0();
        BSTArrayBaseInit::FUN_141b10d00();
    }
};

extern const uint32_t DAT_14380af40;  // deadbeef sentinel

template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380af40), pEntries(0) {}

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t pad20;
    void* pEntries;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

namespace GameScript
{
namespace Internal
{
class CallbackList : public BSIntrusiveRefCounted
{
public:
    CallbackList(unsigned int auiSenderFormID);

    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<void*> kLatentCallbacks;
    BSTHashMap<void*, void*> kEventCallbacks;
};

CallbackList::CallbackList(unsigned int auiSenderFormID) : uiSenderFormID(auiSenderFormID)
{
}
}
}
}   // namespace f4m_1412cfa40

// @f4 0x1412cfaa0
namespace f4m_1412cfaa0 {
extern unsigned char DAT_14380af40[];

void FUN_141b41d70(void* dest, const void* src);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BSFixedString;  // src: PDB 1.10.155

struct LatentCallbacks {  // src: PDB 1.10.155
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    LatentCallbacks() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~LatentCallbacks();
};

#pragma pack(push, 4)
struct CallbackList {  // src: PDB 1.10.155
    uint32_t uiRefCount;
    uint32_t uiSenderFormID;
    BSFixedString* sEventName;
    LatentCallbacks callbacks;
    uint8_t pad24[0x0c];
    uint64_t uiLastFree;
    uint32_t uiFree;
    void* pTerminator;
    uint8_t pad48[8];
    void* pTable;
};
#pragma pack(pop)

// GameScript::Internal::CallbackList::CallbackList  // src: PDB 1.10.155
CallbackList* FUN_1412cfaa0(CallbackList* self, uint32_t senderFormID, const BSFixedString* eventName) {
    self->uiSenderFormID = senderFormID;
    self->uiRefCount = 0;
    FUN_141b41d70(&self->sEventName, eventName);
    self->callbacks.LatentCallbacks::LatentCallbacks();
    self->uiLastFree = 0;
    self->uiFree = 0;
    self->pTerminator = &DAT_14380af40[0];
    self->pTable = nullptr;
    return self;
}
}   // namespace f4m_1412cfaa0

// @f4 0x1412cfb00
namespace f4m_1412cfb00 {
void FUN_141b13830();
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412cfb00(char* arg0, char* arg1)
{
    FUN_141b13830();
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x10)) = (arg0 + 0x8);
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0;
    char* value2 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>((arg0 + 0x40)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg1);
    if (value3 != 0) {
        FUN_1426ed160(value3);
    }
    return arg0;
}
}   // namespace f4m_1412cfb00

// @f4 0x1412cfb60
namespace f4m_1412cfb60 {
void FUN_1426ed160(void* ptr);

struct RefPtr_1412cfb60 {
    void* pointee;
};

RefPtr_1412cfb60* FUN_1412cfb60(RefPtr_1412cfb60* self, const RefPtr_1412cfb60* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        FUN_1426ed160(rhs->pointee);
    return self;
}
}   // namespace f4m_1412cfb60

// @f4 0x1412cfc70
namespace f4m_1412cfc70 {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class GameScript
{
public:
    class AnimCallbackMgr
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct AnimEvent
        {
            uint64_t unk00;
            BSFixedString unk08;
        };
    };
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1412cfc70
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_1412cfc70

// @f4 0x1412cfce0
namespace f4m_1412cfce0 {
void FUN_1412d1d50(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_1412cfce0(void* apArg1)
{
    FUN_1412d1d50(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1412cfce0

// @f4 0x1412cfdc0
namespace f4m_1412cfdc0 {
class RefCountedItem_1412cfdc0
{
public:
    virtual void Destroy(uint32_t flags);

    long refCount;  // 08

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }
};

class ItemQueue_1412cfdc0;

// A block holds 32 item slots followed by the link to the next block.
void FUN_141b138c0(ItemQueue_1412cfdc0* queue, void** block);
void FUN_141b13890(ItemQueue_1412cfdc0* queue);

class ItemQueue_1412cfdc0
{
public:
    enum { kBlockItems = 32 };

    uint64_t unk00;     // 00
    void** head;        // 08
    void*** tailLink;   // 10
    void** tail;        // 18
    void** freeBlocks;  // 20
    uint64_t unk28;     // 28
    void** front;       // 30
    uint32_t count;     // 38

    void PopBlock()
    {
        void** next = static_cast<void**>(head[kBlockItems]);
        if (head == tail) {
            unk28 = 0;
            front = 0;
            tailLink = &head;
            tail = 0;
        } else {
            front = next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void FUN_1412cfdc0();
};

void ItemQueue_1412cfdc0::FUN_1412cfdc0()
{
    while (count != 0) {
        RefCountedItem_1412cfdc0* item = static_cast<RefCountedItem_1412cfdc0*>(*front);
        if (item) {
            item->DecRef();
        }
        ++front;
        if (front >= head + kBlockItems) {
            PopBlock();
        }
        --count;
    }
    while (head) {
        PopBlock();
    }
    tail = 0;
    unk28 = 0;
    front = 0;
    tailLink = &head;
    while (freeBlocks) {
        void** next = static_cast<void**>(freeBlocks[kBlockItems]);
        FUN_141b138c0(this, freeBlocks);
        freeBlocks = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1412cfdc0

// @f4 0x1412cff60
namespace f4m_1412cff60 {
// Holds an object shared between owners: the count at +0 is the reference count.  src: reasoned name
struct SharedObjectHolder {
    volatile long refCount;  // 0x00
};

// Drops the last reference to the holder's shared object.  src: reasoned name
extern "C" void FUN_1412d02f0(SharedObjectHolder* holder);

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void FUN_141b0f450(void* manager, int* state);

// An owner whose shared object lives at +0x08.  src: reasoned name
struct SharedObjectOwner {
    uint8_t pad000[0x08];
    SharedObjectHolder* holder;  // 0x08
};

// Releases the owner's reference and frees the holder when it was the last one.  src: reasoned name
void FUN_1412cff60(SharedObjectOwner* self)
{
    SharedObjectHolder* holder = self->holder;
    if (holder != NULL && _InterlockedDecrement(&holder->refCount) == 0) {
        FUN_1412d02f0(holder);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(holder, false);
    }
}
}   // namespace f4m_1412cff60

// @f4 0x1412cffc0
namespace f4m_1412cffc0 {
void FUN_1412d1420(char*, uint32_t);
void FUN_141b41e60(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412cffc0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1412d1420(value1, 1);
        }
    }
    FUN_141b41e60(arg0);
}
}   // namespace f4m_1412cffc0
