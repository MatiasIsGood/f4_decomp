// src/f4staging/f4blk_140c70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <utility>

// @f4 0x140c74070
namespace f4m_140c74070 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c74070(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c74070

// @f4 0x140c740f0
namespace f4m_140c740f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c740f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c740f0

// @f4 0x140c74180
namespace f4m_140c74180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c74180(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c74180

// @f4 0x140c741d0
namespace f4m_140c741d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c741d0(ManagedObject* const& object)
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
}   // namespace f4m_140c741d0

// @f4 0x140c74250
namespace f4m_140c74250 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c74250(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c74250

// @f4 0x140c74270
namespace f4m_140c74270 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c74270(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c74270

// @f4 0x140c742a0
namespace f4m_140c742a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c742a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c742a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c742a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c742a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c742a0(void* context, Entry140c742a0** item)
{
    EntryManager140c742a0* manager = DAT_1458cd0a0;
    Entry140c742a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c742a0

// @f4 0x140c742f0
namespace f4m_140c742f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c742f0(ManagedObject* const& object)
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
}   // namespace f4m_140c742f0

// @f4 0x140c743b0
namespace f4m_140c743b0 {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

class ActorValueInfo;

class EffectSetting
{
public:
    enum EffectFlag
    {
        kRecover = 1 << 1  // guess: name from the Skyrim flag at this bit
    };

    struct EffectSettingData
    {
        unsigned int uiFlags;  // EffectFlag bits
        unsigned int uiUnknown04;  // meaning unknown
        unsigned long long uiUnknown08;  // meaning unknown
        unsigned long long uiUnknown10;  // meaning unknown
        unsigned long long uiUnknown18;  // meaning unknown
        unsigned long long uiUnknown20;  // meaning unknown
        unsigned long long uiUnknown28;  // meaning unknown
        unsigned long long uiUnknown30;  // meaning unknown
        unsigned long long uiUnknown38;  // meaning unknown
        unsigned long long uiUnknown40;  // meaning unknown
        unsigned long long uiUnknown48;  // meaning unknown
        unsigned long long uiUnknown50;  // meaning unknown
        unsigned long long uiUnknown58;  // meaning unknown
        unsigned long long uiUnknown60;  // meaning unknown
        ActorValueInfo* pPrimaryActorValue;  // guess: name from use
        unsigned long long uiUnknown70;  // meaning unknown
        unsigned long long uiUnknown78;  // meaning unknown
        unsigned long long uiUnknown80;  // meaning unknown
        ActorValueInfo* pSecondaryActorValue;  // guess: name from use
    };

    unsigned long long uiUnknown00;  // meaning unknown
    unsigned long long uiUnknown08;  // meaning unknown
    unsigned long long uiUnknown10;  // meaning unknown
    unsigned long long uiUnknown18;  // meaning unknown
    unsigned long long uiUnknown20;  // meaning unknown
    unsigned long long uiUnknown28;  // meaning unknown
    unsigned long long uiUnknown30;  // meaning unknown
    unsigned long long uiUnknown38;  // meaning unknown
    unsigned long long uiUnknown40;  // meaning unknown
    unsigned long long uiUnknown48;  // meaning unknown
    unsigned long long uiUnknown50;  // meaning unknown
    unsigned long long uiUnknown58;  // meaning unknown
    unsigned long long uiUnknown60;  // meaning unknown
    unsigned long long uiUnknown68;  // meaning unknown
    EffectSettingData data;

    // guess: accessor name; the flag test is inlined at each use
    bool GetFlag(EffectFlag aeFlag) const { return (data.uiFlags & aeFlag) != 0; }
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit);
};

namespace {
struct CountActorValueEffects {
    ActorValueInfo* pActorValue;
    bool bFound;

    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& aspEffect)
    {
        if (aspEffect && aspEffect->QEffectSetting()
            && aspEffect->QEffectSetting()->GetFlag(EffectSetting::kRecover)
            && (aspEffect->QEffectSetting()->data.pPrimaryActorValue == pActorValue
                || aspEffect->QEffectSetting()->data.pSecondaryActorValue == pActorValue))
            bFound = true;
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x140c743b0
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<CountActorValueEffects>(CountActorValueEffects& functor)
{
    iterator current = begin();
    iterator last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::kContinue)
            break;
        ++current;
    }
    return result;
}
}   // namespace f4m_140c743b0

// @f4 0x140c74480
namespace f4m_140c74480 {
struct Entry;
struct EntrySearch {
    const void* target;
    bool found;
};

struct EntryList {
    Entry** entries;
    uint64_t allocation;
    uint32_t count;
    uint32_t pendingChanges;
    uint8_t traversalDepth;

    int FUN_140c743b0(EntrySearch& search);
    int FUN_140c74480(EntrySearch& search);
};

int EntryList::FUN_140c74480(EntrySearch& search)
{
    ++traversalDepth;
    int result = FUN_140c743b0(search);
    --traversalDepth;
    return result;
}
}   // namespace f4m_140c74480

// @f4 0x140c744a0
namespace f4m_140c744a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c743b0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c744a0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c743b0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c744a0

// @f4 0x140c744e0
namespace f4m_140c744e0 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& FUN_14006b1f0();
// lambda operator()
int FUN_140c73f10(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void FUN_140c744e0(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = FUN_14006b1f0().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!FUN_140c73f10(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!FUN_140c73f10(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140c744e0

// @f4 0x140c745c0
namespace f4m_140c745c0 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int FUN_140c73f10(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_140c745c0(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_140c73f10(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140c745c0

// @f4 0x140c74660
namespace f4m_140c74660 {
uint64_t FUN_140c4eb80(uint64_t);

bool FUN_140c74660(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value131 == 0)) {
        const uint64_t callResult241 = FUN_140c4eb80(value131);
        if (!(callResult241 == 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t callResult371 = FUN_140c4eb80(value341);
            const uint32_t value421 = *reinterpret_cast<const uint32_t*>(callResult371 + 0x70);
            if (!((static_cast<uint8_t>((value421 >> 1)) & 1) == 0)) {
                const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg2);
                const uint64_t callResult551 = FUN_140c4eb80(value521);
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(callResult551 + 0xd8);
                if (value631 == value601) {
                    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
                } else {
                    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t callResult751 = FUN_140c4eb80(value721);
                    const uint64_t value801 = *reinterpret_cast<const uint64_t*>(arg1);
                    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(callResult751 + 0xf8);
                    if (!(value831 != value801)) {
                        *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
                    }
                }
            }
        }
    }
    const uint8_t value981 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    return value981 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140c74660

// @f4 0x140c746f0
namespace f4m_140c746f0 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot120() {
    return FUN_14006b1f0()[36];
}
}   // namespace f4m_140c746f0

// @f4 0x140c74710
namespace f4m_140c74710 {
struct SettingKey;

struct SettingCatalog
{
    SettingKey* entries[0x84];
};

SettingCatalog* FUN_14006b1f0();

SettingKey* FUN_140c74710()
{
    return FUN_14006b1f0()->entries[64];
}
}   // namespace f4m_140c74710

// @f4 0x140c747f0
namespace f4m_140c747f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c747f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c747f0

// @f4 0x140c74840
namespace f4m_140c74840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c74840(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c74840

// @f4 0x140c74890
namespace f4m_140c74890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    uint8_t pad50[0x10];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    int ma0; // +0xa0
    uint8_t pada4[0x4];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    int md0; // +0xd0
};

extern unsigned char DAT_142d2d638[];
extern unsigned char DAT_142d306f8[];
extern unsigned char DAT_142d30928[];
extern unsigned char DAT_142d30a08[];
void FUN_1408216e0(void*);
void FUN_140c7ba00(void*);
void FUN_141b41ca0(void*);

void* FUN_140c74890(Object* apArg1)
{
    FUN_140c7ba00(apArg1);
    FUN_1408216e0(&apArg1->m48);
    apArg1->m0 = DAT_142d306f8;
    apArg1->m48 = DAT_142d30928;
    apArg1->m60 = DAT_142d30a08;
    (&apArg1->m70)[0] = 0;
    (&apArg1->m78)[0] = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->m68 = DAT_142d2d638;
    FUN_141b41ca0(&apArg1->ma8);
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    return apArg1;
}
}   // namespace f4m_140c74890

// @f4 0x140c74950
namespace f4m_140c74950 {
// addr: 0x140c74950
// src: PC_PDB_2019 0x140c74950
// src: public symbol ModelReferenceEffect::ModelReferenceEffect(arController)

class BGSArtObject_140c74950;

void FUN_140c7ba50(void* self, void* arController);   // ReferenceEffect::ReferenceEffect
void FUN_1408216e0(void* self);                       // SimpleAnimationGraphManagerHolder::SimpleAnimationGraphManagerHolder
void FUN_141b41ca0(void* self);                       // BSFixedString::BSFixedString
extern void* DAT_142d306f8[];   // ModelReferenceEffect vftable (ReferenceEffect)
extern void* DAT_142d30928[];   // ModelReferenceEffect vftable (SimpleAnimationGraphManagerHolder)
extern void* DAT_142d30a08[];   // ModelReferenceEffect vftable (BSTEventSink<BSAnimationGraphEvent>)
extern void* DAT_142d2d638[];   // RefAttachTechniqueInput vftable

class ReferenceEffectController_140c74950
{
public:
    virtual ~ReferenceEffectController_140c74950();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual BGSArtObject_140c74950* GetArtObject();
};

struct BSFixedString_140c74950
{
    BSFixedString_140c74950() { FUN_141b41ca0(this); }

    const char* data;
};

template <class T>
struct NiPointer_140c74950
{
    NiPointer_140c74950() : object(0) {}

    T* object;
};

struct AttachTechniqueInput_140c74950
{
    AttachTechniqueInput_140c74950() : techniqueFlags(0) {}

    void** vftable;
    NiPointer_140c74950<void> spAttachRoot;    // 08
    NiPointer_140c74950<void> spLightTarget;   // 10
    uint32_t techniqueFlags;                   // 18
};

struct RefAttachTechniqueData_140c74950 : AttachTechniqueInput_140c74950
{
    RefAttachTechniqueData_140c74950() : pActor(0), pTarget(0), pAttachFX(0), attachFlags(0)
    {
        vftable = DAT_142d2d638;
    }

    void* pActor;            // 20
    void* pTarget;           // 28
    void* pAttachFX;         // 30
    uint32_t attachFlags;    // 38
};

struct RefAttachTechniqueInput_140c74950 : RefAttachTechniqueData_140c74950
{
    BSFixedString_140c74950 attachName;    // 40
};

struct BGSLoadGameSubBuffer_140c74950
{
    BGSLoadGameSubBuffer_140c74950() : buffer(0) {}

    char* buffer;
};

struct ReferenceEffect_140c74950
{
    ReferenceEffect_140c74950(ReferenceEffectController_140c74950& arController) { FUN_140c7ba50(this, &arController); }

    void** vftable;                       // 00
    uint8_t referenceEffectData[0x40];    // 08
};

struct SimpleAnimationGraphManagerHolder_140c74950
{
    SimpleAnimationGraphManagerHolder_140c74950() { FUN_1408216e0(this); }

    void** vftable;          // 00
    void* graphManager;      // 08
    void* loadingGraph;      // 10
};

struct BSTEventSink_140c74950
{
    void** vftable;
};

struct ModelReferenceEffectBases_140c74950 : ReferenceEffect_140c74950, SimpleAnimationGraphManagerHolder_140c74950, BSTEventSink_140c74950
{
    ModelReferenceEffectBases_140c74950(ReferenceEffectController_140c74950& arController) : ReferenceEffect_140c74950(arController)
    {
        ReferenceEffect_140c74950::vftable = DAT_142d306f8;
        SimpleAnimationGraphManagerHolder_140c74950::vftable = DAT_142d30928;
        BSTEventSink_140c74950::vftable = DAT_142d30a08;
    }
};

struct ModelReferenceEffect_140c74950 : ModelReferenceEffectBases_140c74950
{
    ModelReferenceEffect_140c74950(ReferenceEffectController_140c74950& arController);

    RefAttachTechniqueInput_140c74950 HitEffectArtData; // 68
    BGSLoadGameSubBuffer_140c74950 LoadedDataSubBuffer; // B0
    BGSArtObject_140c74950* pArtObject;                 // B8
    NiPointer_140c74950<void> spCloneTask;              // C0
    NiPointer_140c74950<void> spArtObject3D;            // C8
    unsigned int uiFlags;                               // D0
};

ModelReferenceEffect_140c74950::ModelReferenceEffect_140c74950(ReferenceEffectController_140c74950& arController) : ModelReferenceEffectBases_140c74950(arController), uiFlags(0)
{
    pArtObject = arController.GetArtObject();
}
}   // namespace f4m_140c74950

// @f4 0x140c74ae0
namespace f4m_140c74ae0 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* FUN_140c74ae0(Obj* self) { return self->m_value; }
}   // namespace f4m_140c74ae0

// @f4 0x140c74c00
#pragma push_macro("RESERVED_VIRTUAL")
namespace f4m_140c74c00 {
// src: PC_PDB_2019 for symbol names, with reasoned names for the partial layouts.
class BSFixedString {
public:
    explicit BSFixedString(const char* text) throw();
    ~BSFixedString() throw();

private:
    const char* text;
};

class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class TESFile;
class TESObjectCELL;
class BSAnimationGraphManager;
struct BSAnimationGraphEvent;
class BGSArtObject;
class BGSArtObjectCloneTask;

// src: RTTI class names. Unused virtual slots are reserved in these partial declarations.
#define RESERVED_VIRTUAL(slot) virtual void ReservedVirtual##slot();

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class TESForm {
    RESERVED_VIRTUAL(000) RESERVED_VIRTUAL(001) RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)
    RESERVED_VIRTUAL(015) RESERVED_VIRTUAL(016) RESERVED_VIRTUAL(017) RESERVED_VIRTUAL(018) RESERVED_VIRTUAL(019)
    RESERVED_VIRTUAL(020) RESERVED_VIRTUAL(021) RESERVED_VIRTUAL(022) RESERVED_VIRTUAL(023) RESERVED_VIRTUAL(024)
    RESERVED_VIRTUAL(025) RESERVED_VIRTUAL(026) RESERVED_VIRTUAL(027) RESERVED_VIRTUAL(028) RESERVED_VIRTUAL(029)
    RESERVED_VIRTUAL(030) RESERVED_VIRTUAL(031) RESERVED_VIRTUAL(032) RESERVED_VIRTUAL(033) RESERVED_VIRTUAL(034)
    RESERVED_VIRTUAL(035) RESERVED_VIRTUAL(036) RESERVED_VIRTUAL(037) RESERVED_VIRTUAL(038) RESERVED_VIRTUAL(039)
    RESERVED_VIRTUAL(040) RESERVED_VIRTUAL(041) RESERVED_VIRTUAL(042) RESERVED_VIRTUAL(043) RESERVED_VIRTUAL(044)
    RESERVED_VIRTUAL(045) RESERVED_VIRTUAL(046) RESERVED_VIRTUAL(047) RESERVED_VIRTUAL(048) RESERVED_VIRTUAL(049)
    RESERVED_VIRTUAL(050) RESERVED_VIRTUAL(051) RESERVED_VIRTUAL(052) RESERVED_VIRTUAL(053) RESERVED_VIRTUAL(054)
    RESERVED_VIRTUAL(055) RESERVED_VIRTUAL(056) RESERVED_VIRTUAL(057) RESERVED_VIRTUAL(058) RESERVED_VIRTUAL(059)
    RESERVED_VIRTUAL(060) RESERVED_VIRTUAL(061) RESERVED_VIRTUAL(062) RESERVED_VIRTUAL(063) RESERVED_VIRTUAL(064)
    RESERVED_VIRTUAL(065) RESERVED_VIRTUAL(066) RESERVED_VIRTUAL(067) RESERVED_VIRTUAL(068) RESERVED_VIRTUAL(069)
    RESERVED_VIRTUAL(070) RESERVED_VIRTUAL(071) RESERVED_VIRTUAL(072) RESERVED_VIRTUAL(073) RESERVED_VIRTUAL(074)
    RESERVED_VIRTUAL(075) RESERVED_VIRTUAL(076) RESERVED_VIRTUAL(077) RESERVED_VIRTUAL(078) RESERVED_VIRTUAL(079)
    RESERVED_VIRTUAL(080) RESERVED_VIRTUAL(081) RESERVED_VIRTUAL(082) RESERVED_VIRTUAL(083)

private:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
    RESERVED_VIRTUAL(084) RESERVED_VIRTUAL(085) RESERVED_VIRTUAL(086) RESERVED_VIRTUAL(087) RESERVED_VIRTUAL(088)
    RESERVED_VIRTUAL(089) RESERVED_VIRTUAL(090) RESERVED_VIRTUAL(091) RESERVED_VIRTUAL(092) RESERVED_VIRTUAL(093)
    RESERVED_VIRTUAL(094) RESERVED_VIRTUAL(095) RESERVED_VIRTUAL(096) RESERVED_VIRTUAL(097) RESERVED_VIRTUAL(098)
    RESERVED_VIRTUAL(099) RESERVED_VIRTUAL(100) RESERVED_VIRTUAL(101) RESERVED_VIRTUAL(102) RESERVED_VIRTUAL(103)
    RESERVED_VIRTUAL(104) RESERVED_VIRTUAL(105) RESERVED_VIRTUAL(106) RESERVED_VIRTUAL(107) RESERVED_VIRTUAL(108)
    RESERVED_VIRTUAL(109) RESERVED_VIRTUAL(110) RESERVED_VIRTUAL(111) RESERVED_VIRTUAL(112) RESERVED_VIRTUAL(113)
    RESERVED_VIRTUAL(114) RESERVED_VIRTUAL(115) RESERVED_VIRTUAL(116) RESERVED_VIRTUAL(117) RESERVED_VIRTUAL(118)
    RESERVED_VIRTUAL(119) RESERVED_VIRTUAL(120) RESERVED_VIRTUAL(121) RESERVED_VIRTUAL(122) RESERVED_VIRTUAL(123)
    RESERVED_VIRTUAL(124) RESERVED_VIRTUAL(125) RESERVED_VIRTUAL(126) RESERVED_VIRTUAL(127) RESERVED_VIRTUAL(128)
    RESERVED_VIRTUAL(129) RESERVED_VIRTUAL(130) RESERVED_VIRTUAL(131) RESERVED_VIRTUAL(132) RESERVED_VIRTUAL(133)
    RESERVED_VIRTUAL(134) RESERVED_VIRTUAL(135) RESERVED_VIRTUAL(136) RESERVED_VIRTUAL(137) RESERVED_VIRTUAL(138)
    RESERVED_VIRTUAL(139)

public:
    virtual NiAVObject* Get3D() const throw();
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    NiPointer& operator=(NiPointer&& source)
    {
        std::swap(object, source.object);
        return *this;
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;
    static bool GetSmartPointer(Handle& handle, NiPointer<T>& pointer) throw();
};

class ReferenceEffectController {
    RESERVED_VIRTUAL(000) RESERVED_VIRTUAL(001) RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)

public:
    virtual NiAVObject* GetAttachRoot() const throw();
};

struct BSAnimationUpdateData {
    float timeDelta;
    void* updateContext;
    void* eventContext;
    unsigned char updateMode;
    bool forceUpdate;
    bool pauseAnimation;
    bool updateGraph;
    bool updateNodes;
    bool dispatchEvents;

    explicit BSAnimationUpdateData(float delta)
        : timeDelta(delta), updateContext(nullptr), eventContext(nullptr), updateMode(0),
          forceUpdate(false), pauseAnimation(false), updateGraph(true),
          updateNodes(true), dispatchEvents(true)
    {}
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName) throw();
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& data) throw();
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    BSAnimationGraphManager* animationGraphManager;
    BSSpinLock animationGraphManagerLock;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class NiControllerSequence {
    RESERVED_VIRTUAL(000) RESERVED_VIRTUAL(001) RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)
    RESERVED_VIRTUAL(015) RESERVED_VIRTUAL(016) RESERVED_VIRTUAL(017) RESERVED_VIRTUAL(018) RESERVED_VIRTUAL(019)
    RESERVED_VIRTUAL(020) RESERVED_VIRTUAL(021) RESERVED_VIRTUAL(022) RESERVED_VIRTUAL(023) RESERVED_VIRTUAL(024)
    RESERVED_VIRTUAL(025) RESERVED_VIRTUAL(026) RESERVED_VIRTUAL(027) RESERVED_VIRTUAL(028) RESERVED_VIRTUAL(029)
    RESERVED_VIRTUAL(030) RESERVED_VIRTUAL(031) RESERVED_VIRTUAL(032) RESERVED_VIRTUAL(033) RESERVED_VIRTUAL(034)
    RESERVED_VIRTUAL(035) RESERVED_VIRTUAL(036) RESERVED_VIRTUAL(037) RESERVED_VIRTUAL(038) RESERVED_VIRTUAL(039)

public:
    enum CycleType {
        kLoop,
        kReverse,
        kClamp
    };

    enum AnimState {
        kInactive
    };

    virtual bool Deactivate(float easeOutTime, bool transition) throw();

    unsigned int refCount;
    BSFixedString name;
    unsigned int arraySize;
    unsigned int arrayGrowBy;
    void* interpolators;
    void* interpolatorIDs;
    float weight;
    void* textKeys;
    CycleType cycleType;
    float frequency;
    float lastTime;
    float startTime;
    float stopTime;
    float lastWeightedTime;
    float lastScaledTime;
    void* owner;
    AnimState state;
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object) throw();
    NiControllerSequence* GetSequenceByName(const BSFixedString& name) throw();
};

class BSTempEffect : public NiRefObject {
    RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)
    RESERVED_VIRTUAL(015) RESERVED_VIRTUAL(016) RESERVED_VIRTUAL(017) RESERVED_VIRTUAL(018) RESERVED_VIRTUAL(019)
    RESERVED_VIRTUAL(020) RESERVED_VIRTUAL(021) RESERVED_VIRTUAL(022) RESERVED_VIRTUAL(023) RESERVED_VIRTUAL(024)
    RESERVED_VIRTUAL(025) RESERVED_VIRTUAL(026) RESERVED_VIRTUAL(027) RESERVED_VIRTUAL(028) RESERVED_VIRTUAL(029)
    RESERVED_VIRTUAL(030) RESERVED_VIRTUAL(031) RESERVED_VIRTUAL(032) RESERVED_VIRTUAL(033) RESERVED_VIRTUAL(034)
    RESERVED_VIRTUAL(035) RESERVED_VIRTUAL(036) RESERVED_VIRTUAL(037) RESERVED_VIRTUAL(038) RESERVED_VIRTUAL(039)
    RESERVED_VIRTUAL(040) RESERVED_VIRTUAL(041) RESERVED_VIRTUAL(042)

public:
    virtual bool Update(float timeDelta) throw();

private:
    RESERVED_VIRTUAL(044) RESERVED_VIRTUAL(045) RESERVED_VIRTUAL(046) RESERVED_VIRTUAL(047) RESERVED_VIRTUAL(048)
    RESERVED_VIRTUAL(049) RESERVED_VIRTUAL(050) RESERVED_VIRTUAL(051)

protected:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned int effectID;
};

class ReferenceEffect : public BSTempEffect {
    RESERVED_VIRTUAL(052) RESERVED_VIRTUAL(053) RESERVED_VIRTUAL(054) RESERVED_VIRTUAL(055) RESERVED_VIRTUAL(056)
    RESERVED_VIRTUAL(057) RESERVED_VIRTUAL(058) RESERVED_VIRTUAL(059) RESERVED_VIRTUAL(060) RESERVED_VIRTUAL(061)
    RESERVED_VIRTUAL(062) RESERVED_VIRTUAL(063)

public:
    bool Update(float timeDelta) throw() override;
    bool CheckAge() const throw();
    virtual void UpdatePosition() throw();

protected:
    ReferenceEffectController* controller;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Handle target;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Handle aimAtTarget;
    bool finished;
};

struct NiMatrix3 {
    NiPoint3 xAxis;
    NiPoint3 yAxis;
    NiPoint3 zAxis;
};

struct RefAttachTechniqueInput {
    virtual ~RefAttachTechniqueInput();

    NiMatrix3 rotation;
    NiPoint3 translation;
    NiAVObject* attachRoot;
    NiAVObject* attachObject;
};

class BGSSaveFormBuffer;

class BGSLoadGameSubBuffer {
    BGSSaveFormBuffer* buffer;
};

// src: PC_PDB_2019 0x140c74c00
class ModelReferenceEffect : public ReferenceEffect,
                             public SimpleAnimationGraphManagerHolder,
                             public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual ~ModelReferenceEffect();
    bool Update(float afTimeDelta) throw() override;

protected:
    bool CheckArtReady() throw();

private:
    RefAttachTechniqueInput HitEffectArtData;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    BGSArtObject* pArtObject;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    NiPointer<NiAVObject> spArtObject3D;
    enum FlagBit {
        kSentStopEvent = 2,
        kArtFinished
    };

    bool IsFlagSet(FlagBit bit) const { return (uiFlags >> bit) & 1u; }
    void SetFlag(FlagBit bit) { uiFlags |= 1u << bit; }

    unsigned int uiFlags;
};

#undef RESERVED_VIRTUAL

extern SettingT<GameSettingCollection> fModelReferenceEffectMaxWaitTime;
extern const BSFixedString DAT_1458d5158;

// The hit-effect sequence name is initialized on its first use.
extern BSFixedString DAT_145a6aaf0;
extern unsigned int DAT_145a6aaf8;
void FUN_142bd5880();

// src: PC_PDB_2019 0x140c74c00
bool ModelReferenceEffect::Update(float afTimeDelta) throw()
{
    NiPointer<TESObjectREFR> sptarget;
    {
        NiPointer<TESObjectREFR> resolvedTarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(target, resolvedTarget);
        sptarget = std::move(resolvedTarget);
    }
    const bool hasAttachRoot = (sptarget.get() && sptarget->Get3D()) ||
                               (controller && controller->GetAttachRoot());

    if (uiFlags &&
        (!sptarget.get() || !hasAttachRoot))
        return false;

    if (!CheckArtReady())
        return true;

    if (!ReferenceEffect::Update(afTimeDelta))
        return false;

    finished = CheckAge() || !controller;
    bool keepUpdating = true;

    if (spArtObject3D.get()) {
        UpdatePosition();
        BSAnimationUpdateData updateData(afTimeDelta);
        if (!UpdateAnimationGraphManager(updateData)) {
            NiControllerManager* manager =
                NiControllerManager::GetNiControllerManager(spArtObject3D.get());
            if (manager) {
                const unsigned int nameInitialized = 1;
                if (!(DAT_145a6aaf8 & nameInitialized)) {
                    const char* sequenceName = "SpecialIdle_HitEffect";
                    DAT_145a6aaf8 |= nameInitialized;
                    new (&DAT_145a6aaf0) BSFixedString(sequenceName);
                    atexit(FUN_142bd5880);
                }

                NiControllerSequence* sequence = manager->GetSequenceByName(DAT_145a6aaf0);
                if (sequence && !(sequence->startTime >= sequence->stopTime) &&
                    sequence->state != NiControllerSequence::kInactive &&
                    (sequence->cycleType == NiControllerSequence::kClamp || finished)) {
                    finished = true;
                    sequence->Deactivate(0.0f, false);
                    lifetime = age;
                }
            }
        }
    }

    if (finished && (CheckAge() || !controller)) {
        if (!IsFlagSet(kSentStopEvent)) {
            if (NotifyAnimationGraphImpl(DAT_1458d5158)) {
                const float stopTime = age;
                SetFlag(kSentStopEvent);
                lifetime = stopTime;
            } else {
                SetFlag(kArtFinished);
            }
        } else if (!(fModelReferenceEffectMaxWaitTime.uValue.f + lifetime >= age)) {
            SetFlag(kArtFinished);
        }

        if (IsFlagSet(kArtFinished))
            keepUpdating = false;
    }
    return keepUpdating;
}
}   // namespace f4m_140c74c00
#pragma pop_macro("RESERVED_VIRTUAL")
