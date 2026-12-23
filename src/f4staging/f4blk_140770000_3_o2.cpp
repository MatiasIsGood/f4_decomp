// src/f4staging/f4blk_140770000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140773090
namespace f4m_140773090 {
extern "C" void FUN_1424891c0(void* self);
extern "C" void FUN_14077b5a0(void* self);

struct RefCounted_140773090 {
    const void* vtable;
    volatile long refCount;
};

extern "C" void FUN_140773090(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1424891c0(p + 0x148);
    RefCounted_140773090* obj = *reinterpret_cast<RefCounted_140773090**>(p + 0x140);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*ReleaseFunc)(RefCounted_140773090*, int);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(const_cast<void*>(obj->vtable));
            func(obj, 1);
        }
    }
    FUN_14077b5a0(self);
}
}   // namespace f4m_140773090

// @f4 0x1407730e0
namespace f4m_1407730e0 {
extern "C" void FUN_1424891c0(void* self);
extern "C" void FUN_14077b5a0(void* self);

struct RefCounted_140773090 {
    const void* vtable;
    volatile long refCount;
};

extern "C" void FUN_1407730e0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1424891c0(p + 0x148);
    RefCounted_140773090* obj = *reinterpret_cast<RefCounted_140773090**>(p + 0x140);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*ReleaseFunc)(RefCounted_140773090*, int);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(const_cast<void*>(obj->vtable));
            func(obj, 1);
        }
    }
    FUN_14077b5a0(self);
}
}   // namespace f4m_1407730e0

// @f4 0x140773120
namespace f4m_140773120 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140773120 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140773120 {
    RefCounted140773120* object;

    SmartPointer140773120* FUN_140773120(const SmartPointer140773120& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140773120* SmartPointer140773120::FUN_140773120(const SmartPointer140773120& other)
{
    RefCounted140773120* newObject = other.object;
    RefCounted140773120* oldObject = object;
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
}   // namespace f4m_140773120

// @f4 0x140773160
namespace f4m_140773160 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140773160(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140773160(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140773160

// @f4 0x1407731a0
namespace f4m_1407731a0 {
struct RefCounted_1407731a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(int mode);

    uint32_t field08;
};

struct RefSlot_1407731a0
{
    RefCounted_1407731a0* object;
};

RefSlot_1407731a0* FUN_1407731a0(RefSlot_1407731a0* slot, RefCounted_1407731a0* incoming)
{
    RefCounted_1407731a0* previous = slot->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement((long*)&incoming->field08);

        slot->object = incoming;

        if (previous != 0 && _InterlockedDecrement((long*)&previous->field08) == 0)
            previous->unk18(1);
    }

    return slot;
}
}   // namespace f4m_1407731a0

// @f4 0x140773690
namespace f4m_140773690 {
// addr: 0x140773690
// src: Fallout 4 PC_PDB_2019 0x140773690

class BSScrapArrayAllocator;
class BSNavmeshInfo;

struct NavmeshInfoArray_140773690 {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t pad14;
    BSTArrayBase base;

    const BSNavmeshInfo** GetData() const { return static_cast<const BSNavmeshInfo**>(pBuffer); }

    uint32_t Find(const BSNavmeshInfo* apItem) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == apItem)
                index = i;
        }
        return index;
    }

    uint32_t Add(const BSNavmeshInfo* apItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(this));
        uint32_t index = base.AddUninitialized(functor, uiBufferSize, sizeof(const BSNavmeshInfo*));
        ::new (&GetData()[index]) const BSNavmeshInfo*(apItem);
        return index;
    }
};

struct FetchConnectedNavmeshinfoFunctor_140773690 {
    NavmeshInfoArray_140773690* pArray;

    uint32_t FUN_140773690(const BSNavmeshInfo& arInfo);
};

uint32_t FetchConnectedNavmeshinfoFunctor_140773690::FUN_140773690(const BSNavmeshInfo& arInfo)
{
    uint32_t result = 0;
    if (pArray->Find(&arInfo) == 0xFFFFFFFF) {
        pArray->Add(&arInfo);
        result = 1;
    }
    return result;
}
}   // namespace f4m_140773690

// @f4 0x140773730
namespace f4m_140773730 {
class BSNavmeshInfo;

struct NavmeshInfoArray {
    void* data;
    uint32_t capacity;
    uint32_t pad_c;
    uint32_t size;

    const BSNavmeshInfo** GetData() const { return static_cast<const BSNavmeshInfo**>(data); }

    uint32_t Find(const BSNavmeshInfo* apItem) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == apItem)
                index = i;
        }
        return index;
    }

    uint32_t Add(const BSNavmeshInfo* apItem)
    {
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>((uint8_t*)this + 0x10);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(this));
        uint32_t index = base->AddUninitialized(functor, capacity, sizeof(const BSNavmeshInfo*));
        ::new (&GetData()[index]) const BSNavmeshInfo*(apItem);
        return index;
    }
};

struct FetchConnectedNavmeshinfoFunctor {
    NavmeshInfoArray* pArray;

    uint32_t FUN_140773730(const BSNavmeshInfo& arInfo);
};

uint32_t FetchConnectedNavmeshinfoFunctor::FUN_140773730(const BSNavmeshInfo& arInfo)
{
    uint32_t result = 0;
    if (pArray->Find(&arInfo) == 0xFFFFFFFF) {
        pArray->Add(&arInfo);
        result = 1;
    }
    return result;
}
}   // namespace f4m_140773730

// @f4 0x1407737d0
namespace f4m_1407737d0 {
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapPtrArray_1407737d0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

void* FUN_1424acdf0(void* value);

int FUN_1407737d0(ScrapPtrArray_1407737d0** self, void** source)
{
    void* value = FUN_1424acdf0(*source);
    ScrapPtrArray_1407737d0* array = *self;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        void** item = array->data + index;
        if (item)
            *item = value;
    }
    return 1;
}
}   // namespace f4m_1407737d0

// @f4 0x140773850
namespace f4m_140773850 {
struct Resolved;
struct SourceItem {
    void* source;
};
Resolved* FUN_1424acdf0(void* source);

struct ResolvedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ResolveCollector {
    uint32_t FUN_140773850(SourceItem* item);

    ResolvedArray* results;
};

// Resolves the item and appends it; always continues.
uint32_t ResolveCollector::FUN_140773850(SourceItem* item) {
    Resolved* resolved = FUN_1424acdf0(item->source);
    ResolvedArray* array = results;
    uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), array->allocator.capacity, sizeof(Resolved*));
    if (index != 0xffffffff) {
        Resolved** slot = static_cast<Resolved**>(array->allocator.data) + index;
        if (slot) {
            *slot = resolved;
        }
    }
    return 1;
}
}   // namespace f4m_140773850

// @f4 0x1407738d0
namespace f4m_1407738d0 {
struct FUN_1407738d0_Element {
    uint8_t base[8];
    volatile long refCount;
};

struct FUN_1407738d0_Pointer {
    FUN_1407738d0_Element* object;
};

struct FUN_1407738d0_Array {
    FUN_1407738d0_Pointer* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

// Appends a smart pointer to the heap-allocated array, taking a reference on its object; always reports success.
uint32_t FUN_1407738d0(FUN_1407738d0_Array** arrayPointer, const FUN_1407738d0_Pointer* value)
{
    FUN_1407738d0_Array* array = *arrayPointer;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff) {
        FUN_1407738d0_Pointer* slot = &array->data[index];
        if (slot) {
            slot->object = value->object;
            if (value->object) {
                _InterlockedIncrement(&value->object->refCount);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1407738d0

// @f4 0x140773940
namespace f4m_140773940 {
extern "C" void* FUN_140775990(void* self);

struct RefCounted_140773940 {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

extern "C" int32_t FUN_140773940(void** self, RefCounted_140773940** out)
{
    void* result = FUN_140775990(*self);
    if (result != nullptr) {
        RefCounted_140773940* value = *out;
        *reinterpret_cast<RefCounted_140773940**>(result) = value;
        RefCounted_140773940* reloaded = *out;
        if (reloaded != nullptr) {
            _InterlockedIncrement(&reloaded->refCount);
        }
    }
    return 1;
}
}   // namespace f4m_140773940

// @f4 0x140773980
namespace f4m_140773980 {
// addr: 0x140773980
// src: Fallout 4 PC_PDB_2019 0x140773980

class BSScrapArrayAllocator;

struct NiRefObject_140773980 {
    virtual void DeleteThis(int aiFlags);
    long m_uiRefCount;

    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis(1);
    }
};

struct BSNavmesh_140773980 : NiRefObject_140773980 {
};

struct TESForm_140773980 {
    virtual void V00();
    char pad08[0x08];
    uint32_t iFormFlags;
    char pad14[0x28 - 0x14];

    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

struct NavMesh_140773980 : TESForm_140773980, BSNavmesh_140773980 {
};

template <class T>
struct NiPointer_140773980 {
    T* m_pObject;

    NiPointer_140773980(T* apObject) : m_pObject(apObject) {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    NiPointer_140773980(const NiPointer_140773980<U>& aspObject) : m_pObject(aspObject.m_pObject) {
        if (aspObject.m_pObject)
            _InterlockedIncrement(&aspObject.m_pObject->m_uiRefCount);
    }
    ~NiPointer_140773980() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

struct NavmeshInfo_140773980;

// NavMeshInfoMap lookup
NavmeshInfo_140773980* FUN_1424acdf0(BSNavmesh_140773980* apNavmesh) throw();

struct InfoArray_140773980 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;

    void Add(NavmeshInfo_140773980* item) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(this));
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
        if (index != 0xFFFFFFFF)
            ::new (&static_cast<NavmeshInfo_140773980**>(data)[index]) NavmeshInfo_140773980*(item);
    }
};

struct FetchNavmeshInfo_140773980 {
    InfoArray_140773980* pArray;
};

struct NonDeletedWrapper_140773980 {
    FetchNavmeshInfo_140773980* pFunctor;

    uint32_t FUN_140773980(const NiPointer_140773980<NavMesh_140773980>& aspNavmesh) throw();
};

uint32_t NonDeletedWrapper_140773980::FUN_140773980(const NiPointer_140773980<NavMesh_140773980>& aspNavmesh) throw()
{
    if (!aspNavmesh.m_pObject->IsDeleted()) {
        NiPointer_140773980<BSNavmesh_140773980> spNavmesh(aspNavmesh);
        FetchNavmeshInfo_140773980* pFetch = pFunctor;
        NavmeshInfo_140773980* pInfo = FUN_1424acdf0(spNavmesh.m_pObject);
        pFetch->pArray->Add(pInfo);
    }
    return 1;
}
}   // namespace f4m_140773980

// @f4 0x140773d90
namespace f4m_140773d90 {
class Key_140773d90 {
public:
    virtual void Dummy0();
    virtual uint32_t GetHash();
};

struct ScatterTable_1407755b0 {
    char pad00[0x20];
    void* entries;                  // 0x20

    void Rehash();
};

struct Inner_140773d90 {
    char pad00[8];
    ScatterTable_1407755b0 table;   // 0x08
};

struct Owner_140773d90 {
    Inner_140773d90* inner;         // 0x00

    uint32_t FUN_140773d90(Key_140773d90** key);
};

void FUN_141b107a0(uint32_t* result, uint32_t hash, uint32_t seed) throw();
bool FUN_140771a60(ScatterTable_1407755b0* table, void* entries, uint32_t index, uint32_t* hash, Key_140773d90** key, void* out) throw();

uint32_t Owner_140773d90::FUN_140773d90(Key_140773d90** key)
{
    bool slot;
    uint32_t hash = (*key)->GetHash();
    ScatterTable_1407755b0* t = &inner->table;
    uint32_t result;
    FUN_141b107a0(&result, hash, 0);
    uint32_t index = result;
    while (!FUN_140771a60(t, t->entries, index, &hash, key, &slot))
        t->Rehash();
    return 1;
}
}   // namespace f4m_140773d90

// @f4 0x140773e70
namespace f4m_140773e70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_142cff770[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_14249c4f0(Object2*, int);

void* FUN_140773e70(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cff770;
    Object2* sub = (Object2*)&apArg1->m8;
    _InterlockedDecrement((long*)&sub->m0);
    FUN_14249c4f0(sub, apArg2);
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
}   // namespace f4m_140773e70

// @f4 0x140773ee0
namespace f4m_140773ee0 {
extern "C" void FUN_14077b5a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142cff728;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct BSPathfindingTemporary_PathingRequest {
    void* vtable;
    volatile long refCount;
    uint32_t unk0c;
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

extern "C" BSPathfindingTemporary_PathingRequest* FUN_140773ee0(BSPathfindingTemporary_PathingRequest* self, uint32_t flags)
{
    self->vtable = &DAT_142cff728;
    _InterlockedDecrement(&self->refCount);
    FUN_14077b5a0(self);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140773ee0

// @f4 0x140773f50
namespace f4m_140773f50 {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained child/base/free lifecycle; target includes self-count decrement and embedded cleanup.
struct Child {virtual ~Child();long count;};inline void Release(Child* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct Member {void* field0;void FUN_1424891c0();};struct MemoryManager {void FUN_141b0f450(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern const unsigned char DAT_142cff788[];
class PathingRequestClosePoint;
// src: original RTTI BSPathfindingTemporary<PathingRequestClosePoint>. Explicit ABI prefix; member148 extent not asserted.
template<class Request>struct BSPathfindingTemporary {const void* vtable;long references;unsigned fieldc;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
Child* child;Member member;void FUN_14077b5a0();BSPathfindingTemporary* FUN_140773f50(unsigned);};
template<> BSPathfindingTemporary<PathingRequestClosePoint>* BSPathfindingTemporary<PathingRequestClosePoint>::FUN_140773f50(unsigned flags){vtable=DAT_142cff788;_InterlockedDecrement(&references);member.FUN_1424891c0();Release(child);FUN_14077b5a0();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_140773f50

// @f4 0x140773ff0
namespace f4m_140773ff0 {
// Sibling family: own task1022; independently checked target instructions, request type and vtable binding.
// Reference: saved FNV nimaterialcolorcontroller.cpp retained child/base/free lifecycle; target includes self-count decrement and embedded cleanup.
struct Child {virtual ~Child();long count;};inline void Release(Child* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct Member {void* field0;void FUN_1424891c0();};struct MemoryManager {void FUN_141b0f450(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern const unsigned char DAT_142cff6d8[];
class PathingRequestSafeStraightLine;
// src: original RTTI BSPathfindingTemporary<PathingRequestSafeStraightLine>. Explicit ABI prefix; member148 extent not asserted.
template<class Request>struct BSPathfindingTemporary {const void* vtable;long references;unsigned fieldc;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
Child* child;Member member;void FUN_14077b5a0();BSPathfindingTemporary* FUN_140773ff0(unsigned);};
template<> BSPathfindingTemporary<PathingRequestSafeStraightLine>* BSPathfindingTemporary<PathingRequestSafeStraightLine>::FUN_140773ff0(unsigned flags){vtable=DAT_142cff6d8;_InterlockedDecrement(&references);member.FUN_1424891c0();Release(child);FUN_14077b5a0();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_140773ff0
