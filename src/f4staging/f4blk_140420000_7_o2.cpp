// src/f4staging/f4blk_140420000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x140427070
namespace f4m_140427070 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_140427070(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	FUN_141b10fc0(&pArray->kBase);
	FUN_141b11250(&pArray->kAlloc);
}
}   // namespace f4m_140427070

// @f4 0x1404270e0
namespace f4m_1404270e0 {
extern "C" {
    void FUN_1401c85b0(void* param);
}

struct RefCountedObject {
    void* vtable;
    uint32_t refCount;
};

struct TargetContainer {
    void* unk_field_0;
    RefCountedObject* obj;
};

void FUN_1404270e0(TargetContainer* self) {
    RefCountedObject* obj = self->obj;

    if (obj != nullptr) {
        if (_InterlockedDecrement((long*)&obj->refCount) == 0) {
            void** vtable_ptr = (void**)obj->vtable;
            typedef void (*DestructorFn)(void*);
            DestructorFn destructor = (DestructorFn)vtable_ptr[1];
            destructor(obj);
        }
    }

    FUN_1401c85b0(self);
}
}   // namespace f4m_1404270e0

// @f4 0x140427110
namespace f4m_140427110 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};
void FUN_140c7cf30(Object* apThis);

void FUN_140427110(Object* apThis)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	FUN_140c7cf30(apThis);
}
}   // namespace f4m_140427110

// @f4 0x140427150
namespace f4m_140427150 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_140427150(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	FUN_141b10fc0(&pArray->kBase);
	FUN_141b11250(&pArray->kAlloc);
}
}   // namespace f4m_140427150

// @f4 0x140427190
namespace f4m_140427190 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142c884e8[];
void FUN_140151c30(unsigned char);
void FUN_140151af0(Object*);

void FUN_140427190(Object* apThis)
{
	apThis->pVtable = DAT_142c884e8;
	FUN_140151c30(0x40);
	FUN_140151af0(apThis);
}
}   // namespace f4m_140427190

// @f4 0x1404271c0
namespace f4m_1404271c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;

class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008(uint32_t value);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    VirtualObject* unknown058;
};

void FUN_1404271c0()
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->unknown058->unknown008(0x20);
}
}   // namespace f4m_1404271c0

// @f4 0x1404271f0
namespace f4m_1404271f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1404271f0(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1404271f0

// @f4 0x140427240
namespace f4m_140427240 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_140427240(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_140427240

// @f4 0x140427280
namespace f4m_140427280 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140427280(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_140427280

// @f4 0x1404272c0
namespace f4m_1404272c0 {
// FUN_1404272c0: assigns one record to another, member by member: a 32-bit value, a counted pointer (the new block
// gains a reference first; a block that loses its last reference goes back to the heap) and a 64-bit value. The record,
// the pointer and the block are private stand-ins (the count at +0; fields that are only copied are named by offset);
// MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct CountedBlock
{
    long refCount;
};

class CountedPointer
{
public:
    CountedPointer& operator=(const CountedPointer& other)
    {
        CountedBlock* ptr = other._ptr;
        CountedBlock* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                GetMemoryManager().Deallocate(old, false);
        }
        return *this;
    }

    CountedBlock* _ptr;
};

struct SharedRecord
{
    SharedRecord& FUN_1404272c0(const SharedRecord& other);

    uint32_t unknown000;
    CountedPointer pointer;
    uint64_t unknown010;
};

SharedRecord& SharedRecord::FUN_1404272c0(const SharedRecord& other)
{
    unknown000 = other.unknown000;
    pointer = other.pointer;
    unknown010 = other.unknown010;
    return *this;
}
}   // namespace f4m_1404272c0

// @f4 0x140427350
namespace f4m_140427350 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(MemoryManager* manager, int* state);

Reference* FUN_140427350(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace f4m_140427350

// @f4 0x1404273c0
namespace f4m_1404273c0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1404273c0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1404273c0

// @f4 0x140427400
namespace f4m_140427400 {
struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_140011ed0(void *apBucket, Entry *apEntry);

extern "C" void *DAT_1458d0790;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[2];          // +0x0000
    unsigned int m_uiCount;             // +0x0030
};

struct EntryDBBase
{
    char             m_pad00[0x2700];
    EntryBucketQueue ReleaseQueue;      // +0x2700
};

struct Holder2
{
    Entry *m_pEntry;

    Holder2 &operator=(Holder2 &aOther);
};

// src: PC_PDB_2019 0x140427400 (distinct copy)
Holder2 &Holder2::operator=(Holder2 &aOther)
{
    Entry *entry = aOther.m_pEntry;
    Entry *old   = m_pEntry;

    if (entry != old)
    {
        aOther.m_pEntry = 0;
        m_pEntry = entry;

        if (old)
        {
            EntryDBBase *db = (EntryDBBase *)DAT_1458d0790;

            if (FUN_141b6e100(old))
            {
                EntryBucketQueue &queue = db->ReleaseQueue;

                unsigned int a[1];
                a[0] = queue.m_uiCount + 1;

                Bucket *bucket = &queue.m_Buckets[a[0] & 1];
                FUN_140011ed0(bucket, old);
            }
        }
    }

    return *this;
}
}   // namespace f4m_140427400

// @f4 0x140427950
namespace f4m_140427950 {
class PinnedArrayAllocator;
void FUN_1404186c0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140427950();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140427950()
{
    FUN_1404186c0(allocator);
}
}   // namespace f4m_140427950

// @f4 0x140427960
namespace f4m_140427960 {
uint64_t FUN_14041a090(uint64_t, uint64_t);

uint32_t FUN_140427960(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_14041a090(value2, value1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
    return 1;
}
}   // namespace f4m_140427960

// @f4 0x140427990
namespace f4m_140427990 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void FUN_1404298a0(Object*, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned int FUN_140427990(Object* apThis, Arg1* apArg1)
{
	FUN_1404298a0(apThis, apArg1->u8, apArg1->u0, apArg1->u10, apThis->u8, apThis->u10, 0);
	return 1;
}
}   // namespace f4m_140427990

// @f4 0x140427d40
namespace f4m_140427d40 {
class TESBoundObject : public TESForm {};
class TBO_InstanceData;

template <class T>
class BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
    TBO_InstanceData* GetInstanceData() const;
};

class TESWeightForm {
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };
};

class TESObjectREFR {
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    // Lets the reference adjust the weight of an item it carries (perks and the like).
    virtual float GetModifiedItemWeight(TESBoundObject* apObject, const BGSInventoryItem::Stack& arStack, float afWeight,
                                        bool* apModifyWholeStack);
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class BGSInventoryList {
public:
    class InventoryWeightFunctor {
    public:
        virtual ~InventoryWeightFunctor();

        uint64_t uiUnused08;
    };
};

class CalcContainerWeight : public BGSInventoryList::InventoryWeightFunctor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);

    TESObjectREFR& rRef;
    TESBoundObject* pCurrObj;
    float fItemWeight;
};

// Adds the weight of one stack to the running total; quest items weigh nothing.
// src: PC_PDB_2019 0x140427d40
BSContainer::ForEachResult CalcContainerWeight::operator()(const BGSInventoryItem::Stack& arStack) {
    float fWeight = 0.0f;
    if (!arStack.spExtra->HasQuestObjectAlias()) {
        float fBaseWeight = TESWeightForm::GetFormWeight(pCurrObj, arStack.spExtra->GetInstanceData());
        fBaseWeight = fBaseWeight >= 0.0f ? fBaseWeight : 0.0f;
        uint32_t uiModified = 0;
        float fModifiedWeight = 0.0f;
        if (pCurrObj && arStack.uiCount > 0) {
            bool bmodifyWholeStack = false;
            fModifiedWeight = rRef.GetModifiedItemWeight(pCurrObj, arStack, fBaseWeight, &bmodifyWholeStack);
            if (bmodifyWholeStack) {
                uiModified = arStack.uiCount;
            } else {
                uiModified = 1;
            }
        }
        fWeight = (arStack.uiCount - uiModified) * fBaseWeight + uiModified * fModifiedWeight;
    }
    fItemWeight += fWeight;
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140427d40

// @f4 0x140427e30
namespace f4m_140427e30 {
void FUN_1401ab250();

void FUN_140427e30(void)
{
    FUN_1401ab250();
    return;
}
}   // namespace f4m_140427e30

// @f4 0x140427e40
namespace f4m_140427e40 {
void FUN_14041fa30(void*, void*);

int FUN_140427e40(void* apArg1, void* apArg2)
{
    FUN_14041fa30(apArg2, apArg1);
    return 1;
}
}   // namespace f4m_140427e40

// @f4 0x140427e60
namespace f4m_140427e60 {
struct CollectUsedUniqueIDsVisitor;
struct Object2;

struct CollectUsedUniqueIDsVisitor
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
};

void FUN_140097c20(void*, void*, void*);
unsigned char FUN_140422a40(Object2*, void*, int, void*, void*, void*);
void FUN_14042db50(Object2*);
void FUN_141b107a0(void*, int, int);

int FUN_140427e60(CollectUsedUniqueIDsVisitor* apThis, void* arExtra)
{
    int tmp;
    unsigned short tmp2;
    int tmp3;
    unsigned char tmp4;
    char tmp5;
    tmp = 0;
    tmp2 = 0;
    FUN_140097c20(arExtra, &tmp2, &tmp);
    if (tmp2 != 0)
    {
        tmp4 = 1;
        Object2* sub = (Object2*)&apThis->m8;
        FUN_141b107a0(&tmp3, tmp2, 0);
        int value2 = tmp3;
        void* field = sub->m20;
        void* scratch = &tmp5;
        (&scratch)[0] = &tmp5;
        unsigned char result = FUN_140422a40(sub, field, tmp3, &tmp2, &tmp4, scratch);
        if (result == 0)
        {
            do
            {
                FUN_14042db50(sub);
                field = sub->m20;
                void* scratch2 = &tmp5;
                (&scratch2)[0] = &tmp5;
                result = FUN_140422a40(sub, field, value2, &tmp2, &tmp4, scratch2);
            } while (result == 0);
        }
    }
    return 1;
}
}   // namespace f4m_140427e60

// @f4 0x140427f40
namespace f4m_140427f40 {
extern "C" void FUN_1402f7b50(void* self, void* a, uint32_t b);

struct Cls_140427f40_Ref {
    void* vtable;
    volatile long refCount;
};

struct Cls_140427f40_Inner {
    uint8_t unk00[0x3b0];
    void* (__fastcall* fn3b0)(void* self, void* a, void* b);
};

struct Cls_140427f40_Outer {
    Cls_140427f40_Inner* inner;
};

extern "C" void FUN_140427f40(Cls_140427f40_Outer* self, void* a, void* b)
{
    uint8_t local[16];
    FUN_1402f7b50(local, a, 0);
    Cls_140427f40_Inner* inner = self->inner;
    void* vtable = *reinterpret_cast<void**>(inner);
    reinterpret_cast<void* (__fastcall*)(void*, void*, void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x3b0))(inner, local, b);
    Cls_140427f40_Ref* ref = *reinterpret_cast<Cls_140427f40_Ref**>(local + 8);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void (__fastcall*)(void*, int)>(vt[0])(ref, 1);
        }
    }
}
}   // namespace f4m_140427f40

// @f4 0x140427fa0
namespace f4m_140427fa0 {
extern "C" bool FUN_1401a6c20(void* self, uint32_t flags);
extern "C" void FUN_1401aba00(void* self, void* ptr);

struct Cls_140427fa0 {
    uint8_t unk00;
    uint8_t unk01[7];
    void* unk08;
};

extern "C" uint32_t FUN_140427fa0(Cls_140427fa0* self, void* ptr)
{
    if (self->unk00 == 0) {
        if (FUN_1401a6c20(ptr, 0)) {
            return 1;
        }
    }
    FUN_1401aba00(self->unk08, ptr);
    return 1;
}
}   // namespace f4m_140427fa0

// @f4 0x140427fe0
namespace f4m_140427fe0 {
extern "C" void FUN_140421870(void* self, void* out);

extern "C" int FUN_140427fe0(void* self, void* arg)
{
    void* node = *reinterpret_cast<void**>(arg);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(node) + 0x1A) != 0x38) {
        *reinterpret_cast<void**>(self) = node;
        FUN_140421870(arg, self);
        *reinterpret_cast<void**>(self) = nullptr;
    }
    return 1;
}
}   // namespace f4m_140427fe0
