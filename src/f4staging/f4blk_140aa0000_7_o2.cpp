// src/f4staging/f4blk_140aa0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140aa7590
namespace f4m_140aa7590 {
// src: reasoned name. An object shut down in two steps.
class TwoStepObject {
public:
    void FUN_140aa75c0();  // first step
    void FUN_140a22b10();  // second step
    void FUN_140aa7590();
};

// Runs both shutdown steps.
void TwoStepObject::FUN_140aa7590()
{
    FUN_140aa75c0();
    FUN_140a22b10();
}
}   // namespace f4m_140aa7590

// @f4 0x140aa7830
namespace f4m_140aa7830 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
extern unsigned char DAT_142c4bb83[];

extern "C" bool FUN_140aa98d0(void*, const char*, unsigned long long);
extern "C" bool FUN_14210d680(void*, void*);

struct StaticString16
{
    uint8_t pad0[0x10];
    const char* m_data;
    const char* c_str() const { return m_data ? m_data : ""; }
    bool empty() const { return m_data == 0; }
};

struct HUDRadiationMeter
{
    uint8_t pad0[0x308];
    StaticString16 CurrentRadsText;

    void SetRadsNumber(StaticString16 const& nextRadsText);
};

void HUDRadiationMeter::SetRadsNumber(StaticString16 const& nextRadsText)
{
    StaticString16& curText = CurrentRadsText;
    const char* next = nextRadsText.c_str();
    const char* cur = curText.c_str();
    if (next)
    {
        if (_stricmp(cur, next) == 0)
            return;
    }
    else if (curText.empty())
        return;
    FUN_140aa98d0(&curText, nextRadsText.c_str(), 0);
    FUN_14210d680((uint8_t*)this + 0xf8, (void*)curText.c_str());
}
}   // namespace f4m_140aa7830

// @f4 0x140aa7950
namespace f4m_140aa7950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140aa7950(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aa7950

// @f4 0x140aa79d0
namespace f4m_140aa79d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140aa79d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aa79d0

// @f4 0x140aa7a60
namespace f4m_140aa7a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140aa7a60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140aa7a60

// @f4 0x140aa7ab0
namespace f4m_140aa7ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140aa7ab0(ManagedObject* const& object)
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
}   // namespace f4m_140aa7ab0

// @f4 0x140aa7b30
namespace f4m_140aa7b30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140aa7b30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140aa7b30

// @f4 0x140aa7b50
namespace f4m_140aa7b50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140aa7b50(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140aa7b50

// @f4 0x140aa7c00
namespace f4m_140aa7c00 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140aa7c00(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aa7c00

// @f4 0x140aa7c50
namespace f4m_140aa7c50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140aa7c50(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aa7c50

// @f4 0x140aa7ca0
namespace f4m_140aa7ca0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140aa7ca0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aa7ca0

// @f4 0x140aa7cf0
namespace f4m_140aa7cf0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140aa7cf0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aa7cf0

// @f4 0x140aa7d40
namespace f4m_140aa7d40 {
extern unsigned char DAT_145a65f50[];
extern void* DAT_145a65ed8;
void* FUN_140aa8350(void*, void*);

void FUN_140aa7d40(void* apArg1)
{
    if (DAT_145a65ed8 == 0)
    {
        DAT_145a65ed8 = FUN_140aa8350(DAT_145a65f50, apArg1);
    }
}
}   // namespace f4m_140aa7d40

// @f4 0x140aa7d70
namespace f4m_140aa7d70 {
extern unsigned char DAT_145a65ee0[];
extern void* DAT_145a65ed0;
void* FUN_140aa8400(void*, void*);

void FUN_140aa7d70(void* apArg1)
{
    if (DAT_145a65ed0 == 0)
    {
        DAT_145a65ed0 = FUN_140aa8400(DAT_145a65ee0, apArg1);
    }
}
}   // namespace f4m_140aa7d70

// @f4 0x140aa7da0
namespace f4m_140aa7da0 {
extern unsigned char DAT_145a65f50[];
extern void* DAT_145a65ed8;
void* FUN_140aa8350(void*, void*);

void FUN_140aa7da0(void* apArg1)
{
    if (DAT_145a65ed8 == 0)
    {
        DAT_145a65ed8 = FUN_140aa8350(DAT_145a65f50, apArg1);
    }
}
}   // namespace f4m_140aa7da0

// @f4 0x140aa7dd0
namespace f4m_140aa7dd0 {
extern void* DAT_145a65ed0;
extern uint8_t DAT_145a65ee0[];

void* FUN_140aa8400(void* storage, void* arg);

void FUN_140aa7dd0(void* arg)
{
    if (DAT_145a65ed0 == nullptr) {
        DAT_145a65ed0 = FUN_140aa8400(DAT_145a65ee0, arg);
    }
}
}   // namespace f4m_140aa7dd0

// @f4 0x140aa7e00
namespace f4m_140aa7e00 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTEventSink<CurrentRadsDisplayMagnitude>*>: tells whether two items are the same.
struct BSTEventSinkCurrentRadsDisplayMagnitudeEqualFunctor {
    bool operator()(const BSTEventSinkCurrentRadsDisplayMagnitude* a, const BSTEventSinkCurrentRadsDisplayMagnitude* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCurrentRadsDisplayMagnitudePtrArray& array, BSTEventSinkCurrentRadsDisplayMagnitude*& key, BSTEventSinkCurrentRadsDisplayMagnitudeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCurrentRadsDisplayMagnitude**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aa7e00

// @f4 0x140aa7e60
namespace f4m_140aa7e60 {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCurrentRadsDisplayMagnitudePtrArray& array, BSTEventSinkCurrentRadsDisplayMagnitude*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCurrentRadsDisplayMagnitude**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aa7e60

// @f4 0x140aa7ec0
namespace f4m_140aa7ec0 {
// Private type for FUN_140aa7ec0 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140aa7ec0(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140aa7ec0

// @f4 0x140aa7f20
namespace f4m_140aa7f20 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aa7f20

// @f4 0x140aa7f80
namespace f4m_140aa7f80 {
struct Manager140aa7f80 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140aa7f80 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140aa7f80* DAT_145a65ed0;
extern Source140aa7f80* DAT_1458cec18;
extern char DAT_145a65ee0[];
Manager140aa7f80* FUN_140aa8400(void* storage, void* source);
void FUN_140aa90e0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140aa7f80(void* item)
{
    Manager140aa7f80* manager = DAT_145a65ed0;
    if (manager == NULL)
    {
        manager = FUN_140aa8400(DAT_145a65ee0, DAT_1458cec18->data);
        DAT_145a65ed0 = manager;
    }
    FUN_140aa90e0(manager->items, item);
}
}   // namespace f4m_140aa7f80

// @f4 0x140aa7fd0
namespace f4m_140aa7fd0 {
struct Manager140aa7fd0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140aa7fd0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140aa7fd0* DAT_145a65ed8;
extern Source140aa7fd0* DAT_1458cec18;
extern char DAT_145a65f50[];
Manager140aa7fd0* FUN_140aa8350(void* storage, void* source);
void FUN_140aa9610(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140aa7fd0(void* item)
{
    Manager140aa7fd0* manager = DAT_145a65ed8;
    if (manager == NULL)
    {
        manager = FUN_140aa8350(DAT_145a65f50, DAT_1458cec18->data);
        DAT_145a65ed8 = manager;
    }
    FUN_140aa9610(manager->items, item);
}
}   // namespace f4m_140aa7fd0
