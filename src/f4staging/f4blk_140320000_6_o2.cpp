// src/f4staging/f4blk_140320000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140326c70
namespace f4m_140326c70 {
extern char DAT_142c7a268;

struct VtableObject {
    void* vtable;
};

void FUN_140324310(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140326c70(VtableObject* object)
{
    FUN_140324310(object);
    object->vtable = &DAT_142c7a268;
    return object;
}
}   // namespace f4m_140326c70

// @f4 0x140326ca0
namespace f4m_140326ca0 {
struct Member30
{
	char data[0x20];
};

struct Member60
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	void** pVtable50;
	char pad58[0x8];
	Member60 k60;
};
extern void* DAT_142c79f28[];
void FUN_140055020(void* apThis);
extern void* DAT_142c4bf38[];
void FUN_140051060(void* apThis);
extern void* DAT_142c79bc8[];
void FUN_140152030(Object* apThis);

void FUN_140326ca0(Object* apThis)
{
	apThis->pVtable = DAT_142c79f28;
	FUN_140055020(&apThis->k60);
	apThis->pVtable50 = DAT_142c4bf38;
	FUN_140051060(&apThis->k30);
	apThis->pVtable = DAT_142c79bc8;
	FUN_140152030(apThis);
}
}   // namespace f4m_140326ca0

// @f4 0x140326cf0
namespace f4m_140326cf0 {
extern __declspec(thread) volatile int DAT_146a8c9c0;
bool TESBoundAnimObject_SyncThreadMemoryContext() { DAT_146a8c9c0 = DAT_146a8c9c0; return true; }
}   // namespace f4m_140326cf0

// @f4 0x140326d20
namespace f4m_140326d20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140326d20(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140326d20

// @f4 0x140326d30
namespace f4m_140326d30 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140326d30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140326d30

// @f4 0x140326d80
namespace f4m_140326d80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140326d80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140326d80

// @f4 0x140326e10
namespace f4m_140326e10 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140326e10(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140326e10

// @f4 0x140326e40
namespace f4m_140326e40 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140326e40(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140326e40

// @f4 0x140326e70
namespace f4m_140326e70 {
void FUN_1401b1290(void* apArg1);

int FUN_140326e70(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1401b1290(apArg1);
    return 1;
}
}   // namespace f4m_140326e70

// @f4 0x140326ea0
namespace f4m_140326ea0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140326ea0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140326ea0

// @f4 0x140326f20
namespace f4m_140326f20 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140326f20(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140326f20

// @f4 0x140326fb0
namespace f4m_140326fb0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140326fb0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140326fb0

// @f4 0x140326fd0
namespace f4m_140326fd0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140326fd0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140326fd0
