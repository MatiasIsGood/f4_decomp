// src/f4staging/f4blk_140a70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a7b230
namespace f4m_140a7b230 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Item_140a7b230 {
    void* str;
    void* ptr8;
    uint8_t b10;
    uint8_t b11;
    uint8_t b12;
};

struct Obj_140a7b230 {
    uint8_t unk00[8];
    uint8_t sub8[0xc8];
    BSSpinLock lock;
};

extern "C" {
Item_140a7b230* FUN_140a80bc0(void* sub8);
void FUN_141b41d70(void* dst, const void* src);
}

void* FUN_140a7b230(Obj_140a7b230* self, const Item_140a7b230* src) {
    LockGuard guard(&self->lock);
    Item_140a7b230* dst = FUN_140a80bc0(self->sub8);
    if (dst) {
        FUN_141b41d70(&dst->str, &src->str);
        dst->ptr8 = src->ptr8;
        dst->b10 = src->b10;
        dst->b11 = src->b11;
        dst->b12 = src->b12;
    }
    return 0;
}
}   // namespace f4m_140a7b230

// @f4 0x140a7b2f0
namespace f4m_140a7b2f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a7b2f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a7b2f0

// @f4 0x140a7b370
namespace f4m_140a7b370 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a7b370(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a7b370

// @f4 0x140a7b400
namespace f4m_140a7b400 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a7b400 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a7b400 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a7b400* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a7b400* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a7b400(void* context, Entry140a7b400** item)
{
    EntryManager140a7b400* manager = DAT_1438ccfd0;
    Entry140a7b400* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a7b400

// @f4 0x140a7b450
namespace f4m_140a7b450 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a7b450(ManagedObject* const& object)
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
}   // namespace f4m_140a7b450

// @f4 0x140a7b4d0
namespace f4m_140a7b4d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a7b4d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a7b4d0

// @f4 0x140a7b4f0
namespace f4m_140a7b4f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a7b4f0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a7b4f0

// @f4 0x140a7b660
namespace f4m_140a7b660 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a7b660(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b660

// @f4 0x140a7b6b0
namespace f4m_140a7b6b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a7b6b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b6b0

// @f4 0x140a7b700
namespace f4m_140a7b700 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a7b700(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b700

// @f4 0x140a7b750
namespace f4m_140a7b750 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a7b750(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b750

// @f4 0x140a7b7a0
namespace f4m_140a7b7a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a7b7a0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b7a0

// @f4 0x140a7b7f0
namespace f4m_140a7b7f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a7b7f0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b7f0

// @f4 0x140a7b840
namespace f4m_140a7b840 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a7b840(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b840

// @f4 0x140a7b890
namespace f4m_140a7b890 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a7b890(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b890

// @f4 0x140a7b8e0
namespace f4m_140a7b8e0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a7b8e0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b8e0

// @f4 0x140a7b930
namespace f4m_140a7b930 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a7b930(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b930

// @f4 0x140a7b980
namespace f4m_140a7b980 {
extern unsigned char DAT_145a653a0[];
extern void* DAT_145a65370;
void* FUN_140a7cbe0(void*, void*);

void FUN_140a7b980(void* apArg1)
{
    if (DAT_145a65370 == 0)
    {
        DAT_145a65370 = FUN_140a7cbe0(DAT_145a653a0, apArg1);
    }
}
}   // namespace f4m_140a7b980

// @f4 0x140a7b9b0
namespace f4m_140a7b9b0 {
extern unsigned char DAT_145a65560[];
extern void* DAT_145a65390;
void* FUN_140a7cc90(void*, void*);

void FUN_140a7b9b0(void* apArg1)
{
    if (DAT_145a65390 == 0)
    {
        DAT_145a65390 = FUN_140a7cc90(DAT_145a65560, apArg1);
    }
}
}   // namespace f4m_140a7b9b0

// @f4 0x140a7b9e0
namespace f4m_140a7b9e0 {
extern unsigned char DAT_145a65480[];
extern void* DAT_145a65380;
void* FUN_140a7cd40(void*, void*);

void FUN_140a7b9e0(void* apArg1)
{
    if (DAT_145a65380 == 0)
    {
        DAT_145a65380 = FUN_140a7cd40(DAT_145a65480, apArg1);
    }
}
}   // namespace f4m_140a7b9e0

// @f4 0x140a7ba10
namespace f4m_140a7ba10 {
extern unsigned char DAT_145a654f0[];
extern void* DAT_145a65388;
void* FUN_140a7cdf0(void*, void*);

void FUN_140a7ba10(void* apArg1)
{
    if (DAT_145a65388 == 0)
    {
        DAT_145a65388 = FUN_140a7cdf0(DAT_145a654f0, apArg1);
    }
}
}   // namespace f4m_140a7ba10

// @f4 0x140a7ba40
namespace f4m_140a7ba40 {
extern unsigned char DAT_145a65410[];
extern void* DAT_145a65378;
void* FUN_140a7cea0(void*, void*);

void FUN_140a7ba40(void* apArg1)
{
    if (DAT_145a65378 == 0)
    {
        DAT_145a65378 = FUN_140a7cea0(DAT_145a65410, apArg1);
    }
}
}   // namespace f4m_140a7ba40

// @f4 0x140a7ba70
namespace f4m_140a7ba70 {
extern unsigned char DAT_145a653a0[];
extern void* DAT_145a65370;
void* FUN_140a7cbe0(void*, void*);

void FUN_140a7ba70(void* apArg1)
{
    if (DAT_145a65370 == 0)
    {
        DAT_145a65370 = FUN_140a7cbe0(DAT_145a653a0, apArg1);
    }
}
}   // namespace f4m_140a7ba70

// @f4 0x140a7baa0
namespace f4m_140a7baa0 {
extern unsigned char DAT_145a65560[];
extern void* DAT_145a65390;
void* FUN_140a7cc90(void*, void*);

void FUN_140a7baa0(void* apArg1)
{
    if (DAT_145a65390 == 0)
    {
        DAT_145a65390 = FUN_140a7cc90(DAT_145a65560, apArg1);
    }
}
}   // namespace f4m_140a7baa0

// @f4 0x140a7bad0
namespace f4m_140a7bad0 {
extern unsigned char DAT_145a65480[];
extern void* DAT_145a65380;
void* FUN_140a7cd40(void*, void*);

void FUN_140a7bad0(void* apArg1)
{
    if (DAT_145a65380 == 0)
    {
        DAT_145a65380 = FUN_140a7cd40(DAT_145a65480, apArg1);
    }
}
}   // namespace f4m_140a7bad0

// @f4 0x140a7bb00
namespace f4m_140a7bb00 {
extern unsigned char DAT_145a654f0[];
extern void* DAT_145a65388;
void* FUN_140a7cdf0(void*, void*);

void FUN_140a7bb00(void* apArg1)
{
    if (DAT_145a65388 == 0)
    {
        DAT_145a65388 = FUN_140a7cdf0(DAT_145a654f0, apArg1);
    }
}
}   // namespace f4m_140a7bb00

// @f4 0x140a7bb30
namespace f4m_140a7bb30 {
extern unsigned char DAT_145a65410[];
extern void* DAT_145a65378;
void* FUN_140a7cea0(void*, void*);

void FUN_140a7bb30(void* apArg1)
{
    if (DAT_145a65378 == 0)
    {
        DAT_145a65378 = FUN_140a7cea0(DAT_145a65410, apArg1);
    }
}
}   // namespace f4m_140a7bb30

// @f4 0x140a7bb60
namespace f4m_140a7bb60 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoyData>*, BSTEventSink<HUDPerkVaultBoyData>*>: tells whether two items are the same.
struct BSTEventSinkHUDPerkVaultBoyDataEqualFunctor {
    bool operator()(const BSTEventSinkHUDPerkVaultBoyData* a, const BSTEventSinkHUDPerkVaultBoyData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoyDataPtrArray& array, BSTEventSinkHUDPerkVaultBoyData*& key, BSTEventSinkHUDPerkVaultBoyDataEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDPerkVaultBoyData**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bb60

// @f4 0x140a7bbc0
namespace f4m_140a7bbc0 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoyDataPtrArray& array, BSTEventSinkHUDPerkVaultBoyData*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDPerkVaultBoyData**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bbc0

// @f4 0x140a7bc20
namespace f4m_140a7bc20 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim* a, const BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray& array, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*& key, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bc20

// @f4 0x140a7bc80
namespace f4m_140a7bc80 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray& array, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bc80

// @f4 0x140a7bce0
namespace f4m_140a7bce0 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingVATSCritAnim* a, const BSTEventSinkBSTValueRequestEventShowingVATSCritAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray& array, BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*& key, BSTEventSinkBSTValueRequestEventShowingVATSCritAnimEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventShowingVATSCritAnim**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bce0

// @f4 0x140a7bd40
namespace f4m_140a7bd40 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray& array, BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingVATSCritAnim**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bd40

// @f4 0x140a7bda0
namespace f4m_140a7bda0 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTEventSink<ShowingDialogueSpeechChallengeAnim>*>: tells whether two items are the same.
struct BSTEventSinkShowingDialogueSpeechChallengeAnimEqualFunctor {
    bool operator()(const BSTEventSinkShowingDialogueSpeechChallengeAnim* a, const BSTEventSinkShowingDialogueSpeechChallengeAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray& array, BSTEventSinkShowingDialogueSpeechChallengeAnim*& key, BSTEventSinkShowingDialogueSpeechChallengeAnimEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkShowingDialogueSpeechChallengeAnim**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bda0

// @f4 0x140a7be00
namespace f4m_140a7be00 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray& array, BSTEventSinkShowingDialogueSpeechChallengeAnim*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingDialogueSpeechChallengeAnim**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7be00

// @f4 0x140a7be60
namespace f4m_140a7be60 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingVATSCritAnim>*, BSTEventSink<ShowingVATSCritAnim>*>: tells whether two items are the same.
struct BSTEventSinkShowingVATSCritAnimEqualFunctor {
    bool operator()(const BSTEventSinkShowingVATSCritAnim* a, const BSTEventSinkShowingVATSCritAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingVATSCritAnimPtrArray& array, BSTEventSinkShowingVATSCritAnim*& key, BSTEventSinkShowingVATSCritAnimEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkShowingVATSCritAnim**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7be60

// @f4 0x140a7bec0
namespace f4m_140a7bec0 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingVATSCritAnimPtrArray& array, BSTEventSinkShowingVATSCritAnim*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingVATSCritAnim**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bec0

// @f4 0x140a7bf20
namespace f4m_140a7bf20 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65390;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65560;
Owner* FUN_140a7cc90(Pool* pool, Part* part);
void FUN_140a7ee60(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a7bf20(Item* item)
{
    if (!DAT_145a65390)
        DAT_145a65390 = FUN_140a7cc90(&DAT_145a65560, &DAT_1458cec18->part);
    FUN_140a7ee60(&DAT_145a65390->part, item);
}
}   // namespace f4m_140a7bf20

// @f4 0x140a7bf70
namespace f4m_140a7bf70 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65190;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a651b0;
Owner* FUN_140a77ee0(Pool* pool, Part* part);
void FUN_140a7f160(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a7bf70(Item* item)
{
    if (!DAT_145a65190)
        DAT_145a65190 = FUN_140a77ee0(&DAT_145a651b0, &DAT_1458cec18->part);
    FUN_140a7f160(&DAT_145a65190->part, item);
}
}   // namespace f4m_140a7bf70

// @f4 0x140a7bfc0
namespace f4m_140a7bfc0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65380;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65480;
Owner* FUN_140a7cd40(Pool* pool, Part* part);
void FUN_140a7f460(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a7bfc0(Item* item)
{
    if (!DAT_145a65380)
        DAT_145a65380 = FUN_140a7cd40(&DAT_145a65480, &DAT_1458cec18->part);
    FUN_140a7f460(&DAT_145a65380->part, item);
}
}   // namespace f4m_140a7bfc0
