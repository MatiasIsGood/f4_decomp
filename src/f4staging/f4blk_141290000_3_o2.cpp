// src/f4staging/f4blk_141290000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141293010
namespace f4m_141293010 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void FUN_141b41e40(uint8_t* destination, uint8_t* source);

Object* FUN_141293010(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    FUN_141b41e40(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_141293010

// @f4 0x141293060
namespace f4m_141293060 {
void FUN_141b41e40(void* apThis, void* apArg);

void** FUN_141293060(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	FUN_141b41e40(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_141293060

// @f4 0x1412930a0
namespace f4m_1412930a0 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void FUN_141b41e40(uint8_t* destination, uint8_t* source);

Object* FUN_1412930a0(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    FUN_141b41e40(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_1412930a0

// @f4 0x1412930f0
namespace f4m_1412930f0 {
void FUN_141b41e40(void* apThis, void* apArg);

void** FUN_1412930f0(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	FUN_141b41e40(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_1412930f0

// @f4 0x141293140
namespace f4m_141293140 {
extern "C" void FUN_141b10d00(BSTArrayBase* apBase);
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);

enum IO_TASK_PRIORITY {
    kPriority_3 = 3
};

class QueuedFile {
public:
    virtual void vfn0();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual void vfn0();
    };
};

template <class T>
class EntryDB {};
}

namespace BSMaterialDB {
struct DBTraits {};
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);

    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

struct SmallArrayStandin {
    uint32_t capacityAndFlags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSTArrayBase base;
    uint32_t unk24;

    SmallArrayStandin() : capacityAndFlags(0x80000000) {
        FUN_141b10d00(&base);
    }
};

struct HeapArrayStandin {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArrayStandin() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

template <class T, int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag)
        : BSQueuedResourceCollectionBase(aePriority, apParent, abFlag),
          unkb0(0xffffffff) {}

    SmallArrayStandin entries;
    uint32_t unkb0;
    uint32_t unkb4;
};

namespace nsInventory3DManager {
class NewInventoryMenuItemMaterialSwapTextureLoadTask : public QueuedFile {};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask
    : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1> {
public:
    NewInventoryMenuItemMaterialSwapMaterialLoadTask(NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent);

    HeapArrayStandin MaterialsToLoadA;
};

// src: PC_PDB_2019 0x141293140
NewInventoryMenuItemMaterialSwapMaterialLoadTask::NewInventoryMenuItemMaterialSwapMaterialLoadTask(
    NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent)
    : BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>(kPriority_3, apParent, true) {}
}
}   // namespace f4m_141293140

// @f4 0x1412932b0
namespace f4m_1412932b0 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void FUN_141294ab0(Member88* member, bool freeBlock) throw();
void FUN_141b10fc0(ArrayCount* count) throw();
void FUN_141b6d090(Member60* member) throw();
void FUN_141ca7c70(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { FUN_141b6d090(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { FUN_141b10fc0(this); }
};

// A block owner whose array count sits at +0x20.  src: reasoned name
struct Member88 {
    char unknown000[0x20];
    ArrayCount count;
    ~Member88() { FUN_141294ab0(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { FUN_141ca7c70(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner1412932b0 : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner1412932b0();
};

// The members and the base are torn down.
Owner1412932b0::~Owner1412932b0()
{
}
}   // namespace f4m_1412932b0

// @f4 0x141293300
namespace f4m_141293300 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void FUN_141294b80(Member88* member, bool freeBlock) throw();
void FUN_141b10fc0(ArrayCount* count) throw();
void FUN_141b6d090(Member60* member) throw();
void FUN_141ca7c70(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { FUN_141b6d090(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { FUN_141b10fc0(this); }
};

// A block owner whose array count sits at +0x20.  src: reasoned name
struct Member88 {
    char unknown000[0x20];
    ArrayCount count;
    ~Member88() { FUN_141294b80(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { FUN_141ca7c70(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner141293300 : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner141293300();
};

// The members and the base are torn down.
Owner141293300::~Owner141293300()
{
}
}   // namespace f4m_141293300

// @f4 0x141293350
namespace f4m_141293350 {
extern void FUN_141b41e60(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_141293350(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b41e60(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_141293350

// @f4 0x1412933c0
namespace f4m_1412933c0 {
void FUN_141294ab0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1412933c0(void* apArg1)
{
    FUN_141294ab0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace f4m_1412933c0

// @f4 0x1412933e0
namespace f4m_1412933e0 {
void FUN_141294b80(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1412933e0(void* apArg1)
{
    FUN_141294b80(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace f4m_1412933e0

// @f4 0x141293400
namespace f4m_141293400 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141294ee0(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_141293400(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		FUN_141294ee0(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	FUN_141b10fc0(&apThis->kBase);
	FUN_141b11250(&apThis->kAlloc);
}
}   // namespace f4m_141293400

// @f4 0x1412934d0
namespace f4m_1412934d0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_141295770(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_1412934d0(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_141295770(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1412934d0

// @f4 0x141293590
namespace f4m_141293590 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RefObj_141293590 {
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;
};

struct Entry_141293590 {
    RefObj_141293590* object;
    uint64_t key;
    Entry_141293590* next;
};

struct Table_141293590 {
    uint32_t pad0;
    uint32_t size;
    uint32_t pad8;
    uint32_t free;
    uint32_t pad10[2];
    void* allocator;
    Entry_141293590* entries;

    void FUN_141293590();
};

void FUN_141295780(Entry_141293590* e, void* key);
void FUN_141b14580(void* heap, void* block);

void Table_141293590::FUN_141293590()
{
    Entry_141293590* e = entries;
    if (e) {
        uint32_t n = size;
        while (n) {
            --n;
            if (e->next) {
                FUN_141295780(e, &e->key);
                RefObj_141293590* o = e->object;
                e->next = 0;
                if (o) {
                    if (AtomicDecrement(&o->refCount) == 0)
                        o->Destroy();
                }
            }
            ++e;
        }
        FUN_141b14580(allocator, entries);
        size = 0;
        pad8 = 0;
        entries = 0;
        free = 0;
    } else {
        size = 0;
        pad8 = 0;
        free = 0;
    }
}
}   // namespace f4m_141293590

// @f4 0x141293720
namespace f4m_141293720 {
void FUN_141294ab0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141293720(void* apArg1)
{
    FUN_141294ab0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace f4m_141293720

// @f4 0x141293740
namespace f4m_141293740 {
void FUN_141294b80(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141293740(void* apArg1)
{
    FUN_141294b80(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace f4m_141293740

// @f4 0x141293850
namespace f4m_141293850 {
// Fixed string element stored in the array.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Heap array of fixed strings.  src: reasoned name
struct FixedStringArray {
    BSTArrayHeapAllocator allocator;   // +0
    uint32_t size;                     // +0x10
    uint32_t pad014;
};

// Resets the string array's size field.  src: reasoned name
void FUN_141b10fc0(uint32_t* size);

// Destroys the array allocator.  src: reasoned name
void FUN_141b11250(void* array);

// Destroys the object at +0x88.  src: reasoned name
void FUN_141294ab0(void* object, uint8_t mode);

// Destroys the object at +0x60.  src: reasoned name
void FUN_141b6d090(void* object);

// Base destructor.  src: reasoned name
void FUN_141ca7c70(void* self);

// Object teardown.  src: reasoned name
struct TeardownOwner {
    char pad000[0x60];
    char member060[0x28];   // +0x60
    char member088[0x20];   // +0x88
    char member0a8[0x10];   // +0xa8
    FixedStringArray strings;   // +0xb8
};

// Destroys the object and its string array.  src: reasoned name
void FUN_141293850(TeardownOwner* self)
{
    FixedStringArray* strings = &self->strings;
    if (strings->allocator.data) {
        uint32_t count = strings->size;
        if (count) {
            BSFixedString* element = (BSFixedString*)strings->allocator.data;
            for (uint32_t i = 0; i < count; ++i)
                element[i].~BSFixedString();
        }
        strings->allocator.Deallocate();
        strings->size = 0;
    }

    FUN_141b10fc0(&strings->size);
    FUN_141b11250(strings);
    FUN_141294ab0(self->member088, 1);
    FUN_141b10fc0((uint32_t*)self->member0a8);
    FUN_141b6d090(self->member060);
    FUN_141ca7c70(self);
}
}   // namespace f4m_141293850

// @f4 0x1412938f0
namespace f4m_1412938f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x27];
    unsigned char m88; // +0x88
    uint8_t pad89[0x1f];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0xf];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x17];
    Object2* md0; // +0xd0
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};


void FUN_141294b80(void*, unsigned char);
void FUN_141b10fc0(void*);
void FUN_141b111f0(Object3*);
void FUN_141b11250(Object3*);
void FUN_141b41e60(void*);
void FUN_141b6d090(void*);
void FUN_141ca7c70(void*);

void FUN_1412938f0(Object* apArg1)
{
    if (apArg1->md0 != 0)
    {
        Object2* value = apArg1->md0;
        long count0 = _InterlockedDecrement((long*)&apArg1->md0->m30);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    Object3* sub = (Object3*)&apArg1->mb8;
    void* value8 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            void* value3 = sub->m0;
            int value4 = sub->m10;
            void* cur = value3;
            unsigned __int64 cur2 = (unsigned int)value4;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x10;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value8 = value7;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_141294b80(&apArg1->m88, 1);
    FUN_141b10fc0(&apArg1->ma8);
    FUN_141b6d090(&apArg1->m60);
    FUN_141ca7c70(apArg1);
}
}   // namespace f4m_1412938f0

// @f4 0x1412939b0
namespace f4m_1412939b0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_1412939b0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1412939b0

// @f4 0x1412939f0
namespace f4m_1412939f0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_1412939f0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1412939f0

// @f4 0x141293c70
namespace f4m_141293c70 {
extern "C" void* FUN_140ae5ca0(void* self);
extern "C" uint8_t DAT_145adbdb0;

struct Cls_141293c70 {
    uint8_t unk00[0xc0];
    uint8_t unkC0[0x3c];
    uint32_t f0fc;
    uint32_t f100;
};

extern "C" int FUN_141293c70(void* self, void** arg)
{
    Cls_141293c70* obj = static_cast<Cls_141293c70*>(*arg);
    uint8_t* result = static_cast<uint8_t*>(FUN_140ae5ca0(&obj->unkC0));
    if (result != nullptr) {
        uint8_t cl;
        if (DAT_145adbdb0 != 0 || obj->f0fc - obj->f100 != 0) {
            cl = 0;
        } else {
            cl = 1;
        }
        result[0x4d] = cl;
    }
    return 1;
}
}   // namespace f4m_141293c70

// @f4 0x141293d90
namespace f4m_141293d90 {
float FUN_142936c80(float);

float FUN_141293d90(uint8_t *self,float a1)
{
    float v1;
    float v2;

    v1 = FUN_142936c80(a1 * 3.1415927f + 1.5707964f);
    v1 = (1.0f - v1) * 0.5f;
    if (v1 > 1.0f) {
        return 1.0f;
    }
    v2 = 0.0f;
    if (v1 >= 0.0f) {
        v2 = v1;
    }
    return v2;
}
}   // namespace f4m_141293d90

// @f4 0x141293e60
namespace f4m_141293e60 {
// src: PC_PDB_2019 0x141293e60
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,1>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_141294ab0(void* state, bool flag) throw();
void FUN_141b10fc0(void* array) throw();
void FUN_141b6d090(void* subObject) throw();
void FUN_141ca7c70(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { FUN_141ca7c70(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { FUN_141b6d090(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        FUN_141294ab0(this, true);
        FUN_141b10fc0(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141293e60
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* FUN_141293e60(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_141293e60

// @f4 0x141293ef0
namespace f4m_141293ef0 {
// src: PC_PDB_2019 0x141293ef0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_141294b80(void* state, bool flag) throw();
void FUN_141b10fc0(void* array) throw();
void FUN_141b6d090(void* subObject) throw();
void FUN_141ca7c70(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { FUN_141ca7c70(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { FUN_141b6d090(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        FUN_141294b80(this, true);
        FUN_141b10fc0(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141293ef0
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* FUN_141293ef0(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_141293ef0

// @f4 0x141293f80
namespace f4m_141293f80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141293f80(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141293f80

// @f4 0x141293fd0
namespace f4m_141293fd0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};


Object* FUN_141293fd0(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141293fd0
