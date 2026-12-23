// src/f4staging/f4blk_140f70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x140f710c0
namespace f4m_140f710c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f710c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f710c0

// @f4 0x140f710e0
namespace f4m_140f710e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f710e0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f710e0

// @f4 0x140f71110
namespace f4m_140f71110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f71110(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f71110

// @f4 0x140f71160
namespace f4m_140f71160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f71160(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f71160

// @f4 0x140f71200
namespace f4m_140f71200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f71200(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f71200

// @f4 0x140f71250
namespace f4m_140f71250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f71250(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f71250

// @f4 0x140f712b0
namespace f4m_140f712b0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140f712b0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140f712b0

// @f4 0x140f712d0
namespace f4m_140f712d0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* owner, void* entry);

bool FUN_140f712d0(void* entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_140f712d0

// @f4 0x140f71300
namespace f4m_140f71300 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140f71300(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140f71300

// @f4 0x140f71320
namespace f4m_140f71320 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* owner, void* entry);

bool FUN_140f71320(void* entry)
{
    FUN_140109b50(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_140f71320

// @f4 0x140f713c0
namespace f4m_140f713c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140f713c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f713c0

// @f4 0x140f71400
namespace f4m_140f71400 {
void FUN_1400115b0(void* apArg1);

int FUN_140f71400(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f71400

// @f4 0x140f71530
namespace f4m_140f71530 {
struct Form_140f71530
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f71530
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f71530** form);

struct Functor_140f71530
{
    const uint8_t* formType;
    Collector_140f71530** collector;

    uint32_t operator()(Form_140f71530** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f71530(Functor_140f71530* self, Form_140f71530** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f71530

// @f4 0x140f71790
namespace f4m_140f71790 {
struct Key_140f71790
{
    uint8_t code;
};

struct Resource_140f71790;

struct VTable_140f71790
{
    int8_t unk00[0x460];
    void* (*unk460)(void* self);
};

struct Worker2_140f71790
{
    VTable_140f71790* vtable;
    uint8_t unk08[0xc8];
    uint64_t unkD0;
};

struct Holder_140f71790
{
    Worker2_140f71790* worker;
};

struct Context_140f71790
{
    Key_140f71790* key;
    Holder_140f71790** holder;
};

struct Primary_140f71790
{
    uint8_t unk00[0x1a];
    uint8_t code;
    uint8_t unk1b[0x1bd];
    Resource_140f71790* fallback;
};

struct Secondary_140f71790
{
    uint8_t unk00[0x40];
    Resource_140f71790* target;
};

struct Entry_140f71790
{
    Primary_140f71790* primary;
    Secondary_140f71790* secondary;
    uint8_t unk10[0x18];
};

struct EntryArray_140f71790
{
    Entry_140f71790* data;
    uint8_t unk08[8];
    uint32_t count;

    Entry_140f71790* begin() const
    {
        return !count ? 0 : data;
    }

    Entry_140f71790* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }
    int FUN_140f71790(const Context_140f71790& context) const;
};

void FUN_14082f530(Resource_140f71790* resource, uint32_t flags, uint64_t* state, void* result);

int EntryArray_140f71790::FUN_140f71790(const Context_140f71790& context) const
{
    Entry_140f71790* it = this->begin();
    Entry_140f71790* end = this->end();
    for (; it != end; ++it)
    {
        if (it->primary->code != context.key->code)
            continue;

        Holder_140f71790* holder = *context.holder;
        if (!it->primary)
            continue;

        Secondary_140f71790* secondary = it->secondary;
        if (!(secondary ? secondary->target : it->primary->fallback))
            continue;

        Worker2_140f71790* worker = holder->worker;
        uint64_t* state = &worker->unkD0;
        Resource_140f71790* target = secondary ? secondary->target : it->primary->fallback;
        void* res = worker->vtable->unk460(worker);
        FUN_14082f530(target, 0, state, res);
    }
    return 1;
}
}   // namespace f4m_140f71790

// @f4 0x140f71870
namespace f4m_140f71870 {
// Each element is tested against two values carried by the caller's context.
int FUN_140f71cd0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140f71870(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140f71cd0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140f71870

// @f4 0x140f718f0
namespace f4m_140f718f0 {
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_fd55d80e656b8db94faebb6d2f1042ea> >
// src: PC_PDB_2019 0x140f718f0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSSoundDescriptorForm;
class NiPoint3;
class NiAVObject;
namespace BGSAudio
{
    void PlayOneShot(const BGSSoundDescriptorForm* apSound, unsigned int auiFlags, const NiPoint3* apPosition, NiAVObject* apNode);
}

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char cFormType;                 // +0x1a
    char pad1b[0x1d0 - 0x1b];
    BGSSoundDescriptorForm* pPickupSound;    // +0x1d0
};

struct EquippedItemData
{
    char pad00[0x38];
    BGSSoundDescriptorForm* pPickupSound;    // +0x38
};

struct EquippedItem
{
    TESForm* pObject;            // +0x00
    EquippedItemData* pData;     // +0x08
    char pad10[0x18];
    BGSSoundDescriptorForm* GetSound() const { return pData ? pData->pPickupSound : pObject->pPickupSound; }
};

class TESObjectREFR
{
public:
    virtual void vf00();
    NiAVObject* Get3D() const { return (*(NiAVObject* (**)(const TESObjectREFR*))((*(char**)this) + 0x460))(this); }
    char pad08[0xd0 - 0x8];
    char kPosition[0xc];         // +0xd0
};

template <class T, class A> class Array_140f718f0 : public A
{
public:
    unsigned int uiSize; // +0x10
    const T* begin() const { return uiSize == 0 ? NULL : (const T*)A::data; }
    const T* end() const { return uiSize == 0 ? NULL : (const T*)A::data + uiSize; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Outer_140f718f0
{
    TESObjectREFR* pRef;
};

struct Lambda_140f718f0
{
    const unsigned char* pcFormType;
    Outer_140f718f0** ppOuter;
    __forceinline BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == *pcFormType)
        {
            Outer_140f718f0* pOuter = *ppOuter;
            if (arItem.pObject && arItem.GetSound())
            {
                TESObjectREFR* pRef = pOuter->pRef;
                const NiPoint3* pPos = (const NiPoint3*)pRef->kPosition;
                BGSSoundDescriptorForm* pSound = arItem.GetSound();
                NiAVObject* p3D = pRef->Get3D();
                BGSAudio::PlayOneShot(pSound, 0, pPos, p3D);
            }
        }
        return BSContainer::kContinue;
    }
};

template BSContainer::ForEachResult Array_140f718f0<EquippedItem, BSTArrayHeapAllocator>::ForEach<Lambda_140f718f0>(const Lambda_140f718f0&) const;
}   // namespace f4m_140f718f0

// @f4 0x140f719d0
namespace f4m_140f719d0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct VisitLock
{
    volatile long owner;
    volatile long depth;
};

void FUN_1400244d0(VisitLock* lock, uint32_t spinCount);

struct VisitLockScope
{
    VisitLock* lock;

    void Enter(VisitLock* target)
    {
        lock = target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct Entry;
struct EntryArray
{
    uint32_t capacityAndFlags;
    union
    {
        Entry* inlineEntry;
        Entry** allocation;
    };
    uint32_t count;

    Entry** Data()
    {
        return capacityAndFlags & 0x80000000u ? &inlineEntry : allocation;
    }
};

struct EntryCollection
{
    EntryArray& Entries()
    {
        return *reinterpret_cast<EntryArray*>(reinterpret_cast<char*>(this) + 0x40);
    }
    VisitLock* Lock()
    {
        return reinterpret_cast<VisitLock*>(reinterpret_cast<char*>(this) + 0xc8);
    }
};

struct Visitor;
uint32_t FUN_1408212e0(Visitor* visitor, Entry* const& entry);

void FUN_140f719d0(EntryCollection* collection, Visitor* visitor)
{
    AllocationContextScope context;
    context.Enter(0x73);
    VisitLockScope hold;
    hold.Enter(collection->Lock());

    uint32_t result = 1;
    for (uint32_t index = 0; index < collection->Entries().count; ++index)
    {
        if (result != 1)
            break;
        result = FUN_1408212e0(visitor, collection->Entries().Data()[index]);
    }

    hold.Leave();
    context.Leave();
}
}   // namespace f4m_140f719d0

// @f4 0x140f71ab0
namespace f4m_140f71ab0 {
// FUN_140f71ab0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140f719d0, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140f71ab0 {
public:
    virtual ~Result_140f71ab0();

    volatile long refCount;  // 08
};

void FUN_140f719d0(Result_140f71ab0* a_result, void* a_arg);

class Object_140f71ab0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140f71ab0** a_result);  // 20

    void FUN_140f71ab0(void* a_arg);
};

void Object_140f71ab0::FUN_140f71ab0(void* a_arg)
{
    Result_140f71ab0* result = 0;
    if (Unk04(&result)) {
        FUN_140f719d0(result, a_arg);
    }
    Result_140f71ab0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140f71ab0

// @f4 0x140f71be0
namespace f4m_140f71be0 {
// FUN_140f71be0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140f71b00, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140f71be0 {
public:
    virtual ~Result_140f71be0();

    volatile long refCount;  // 08
};

void FUN_140f71b00(Result_140f71be0* a_result, void* a_arg);

class Object_140f71be0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140f71be0** a_result);  // 20

    void FUN_140f71be0(void* a_arg);
};

void Object_140f71be0::FUN_140f71be0(void* a_arg)
{
    Result_140f71be0* result = 0;
    if (Unk04(&result)) {
        FUN_140f71b00(result, a_arg);
    }
    Result_140f71be0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140f71be0

// @f4 0x140f71c30
namespace f4m_140f71c30 {
struct RefHandle_140f71c30
{
    virtual void unk00(int flags) = 0;
    long refCount;              
};

struct ParseResult_140f71c30
{
    bool* flag;                 
    void* value;                
    uint64_t unk10;             
    RefHandle_140f71c30* handle; 
};

struct ParseContext_140f71c30
{
    ParseResult_140f71c30* result; 
};

struct GameObject_140f71c30
{
    uint64_t unk000;  
    uint64_t unk008;  
    uint64_t unk010;  
    uint64_t unk018;  
    uint64_t unk020;  
    uint64_t unk028;  
    uint64_t unk030;  
    uint64_t unk038;  
    uint64_t unk040;  
    uint64_t unk048;  
    uint64_t unk050;  
    uint64_t unk058;  
    uint64_t unk060;  
    uint64_t unk068;  
    uint64_t unk070;  
    uint64_t unk078;  
    uint64_t unk080;  
    uint64_t unk088;  
    uint64_t unk090;  
    uint64_t unk098;  
    uint64_t unk0a0;  
    uint64_t unk0a8;  
    uint64_t unk0b0;  
    uint64_t unk0b8;  
    uint64_t unk0c0;  
    uint64_t unk0c8;  
    uint64_t unk0d0;  
    uint64_t unk0d8;  
    uint64_t unk0e0;  
    uint64_t unk0e8;  
    uint64_t unk0f0;  
    uint64_t unk0f8;  
    uint64_t unk100;  
    uint64_t unk108;  
    uint64_t unk110;  
    uint64_t unk118;  
    uint64_t unk120;  
    uint64_t unk128;  
    uint32_t flags;   
    uint32_t unk134;  
    uint64_t unk138;  
    uint64_t unk140;  
    uint64_t unk148;  
    uint64_t unk150;  
    uint64_t unk158;  
    uint64_t unk160;  
    uint64_t unk168;  
    uint64_t unk170;  
    uint64_t unk178;  
    uint64_t unk180;  
    uint64_t unk188;  
    uint64_t unk190;  
    uint64_t unk198;  
    uint64_t unk1a0;  
    uint64_t unk1a8;  
    uint64_t unk1b0;  
    uint64_t unk1b8;  
    uint64_t unk1c0;  
    uint64_t unk1c8;  
    uint64_t unk1d0;  
    uint64_t unk1d8;  
    uint64_t unk1e0;  
    uint64_t unk1e8;  
    uint64_t unk1f0;  
    uint64_t unk1f8;  
    uint64_t unk200;  
    uint64_t unk208;  
    uint64_t unk210;  
    uint64_t unk218;  
    uint64_t unk220;  
    uint64_t unk228;  
    uint64_t unk230;  
    uint64_t unk238;  
    uint64_t unk240;  
    uint64_t unk248;  
    uint64_t unk250;  
    uint64_t unk258;  
    uint64_t unk260;  
    uint64_t unk268;  
    uint64_t unk270;  
    uint64_t unk278;  
    uint64_t unk280;  
    uint64_t unk288;  
    uint64_t unk290;  
    uint64_t unk298;  
    uint64_t unk2a0;  
    uint64_t unk2a8;  
    uint64_t unk2b0;  
    uint64_t unk2b8;  
    uint64_t unk2c0;  
    uint64_t unk2c8;  
    uint64_t unk2d0;  
    uint64_t unk2d8;  
    uint64_t unk2e0;  
    uint64_t unk2e8;  
    uint64_t unk2f0;  
    uint64_t unk2f8;  
    void* parser;     
};

int FUN_140f71da0(void* parser, uint8_t op, ParseContext_140f71c30* context);
void FUN_1402f7b50(uint64_t* subobject, int first, int second);

inline int NotRange_140f71c30(uint32_t k) { switch (k) { case 15: case 16: case 17: return 0; } return 1; }
int FUN_140f71c30(GameObject_140f71c30* object, void* value)
{
    bool flag = false;
    ParseResult_140f71c30 result;
    result.flag = &flag;
    result.value = value;
    ParseContext_140f71c30 context;
    context.result = &result;

    int status = FUN_140f71da0(object->parser, 0x2b, &context);
    if (status != 1 || flag || (object->flags & 0xe000000) == 0)
        return status;

    FUN_1402f7b50(&result.unk10, 0, 0);

    uint32_t kind = (object->flags >> 25) & 7;
    int special = NotRange_140f71c30(kind);

    RefHandle_140f71c30* handle = result.handle;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);

    return special;
}
}   // namespace f4m_140f71c30

// @f4 0x140f71cd0
namespace f4m_140f71cd0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140f71cd0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140f71cd0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140f71cd0

// @f4 0x140f71e90
namespace f4m_140f71e90 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140f718f0(void* object, PointerPair* pair);

uint32_t FUN_140f71e90(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140f718f0(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f71e90

// @f4 0x140f71f40
namespace f4m_140f71f40 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140f71790(void* object, PointerPair* pair);

uint32_t FUN_140f71f40(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140f71790(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f71f40

// @f4 0x140f71ff0
namespace f4m_140f71ff0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140f71da0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140f71ff0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140f71da0(process, 0x2b, &slot);
}
}   // namespace f4m_140f71ff0
