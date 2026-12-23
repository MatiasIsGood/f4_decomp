// src/f4staging/f4blk_1410c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410cc070
namespace f4m_1410cc070 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410cc070(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410cc070

// @f4 0x1410cc100
namespace f4m_1410cc100 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410cc100(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410cc100

// @f4 0x1410cc120
namespace f4m_1410cc120 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410cc120(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410cc120

// @f4 0x1410cc170
namespace f4m_1410cc170 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410cc170 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410cc170 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410cc170* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1410cc170* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1410cc170(void* context, Entry1410cc170** item)
{
    EntryManager1410cc170* manager = DAT_1438ccfd0;
    Entry1410cc170* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410cc170

// @f4 0x1410cc1c0
namespace f4m_1410cc1c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410cc1c0(ManagedObject* const& object)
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
}   // namespace f4m_1410cc1c0

// @f4 0x1410cc2c0
namespace f4m_1410cc2c0 {
struct CombatBehaviorTreeNode;

typedef const CombatBehaviorTreeNode* NodePtr;

class CombatBehaviorStack {
public:
    void CheckBuffer(uint32_t size);
    void FUN_1410cc2c0(const NodePtr* data);

    void* m_buffer;
    uint32_t m_capacity;
    uint32_t m_size;
};

void CombatBehaviorStack::FUN_1410cc2c0(const NodePtr* data)
{
    uint32_t newSize = m_size + sizeof(NodePtr);
    CheckBuffer(newSize);
    uint32_t pos = m_size;
    m_size = newSize;
    NodePtr* __restrict dest = (NodePtr*)((char*)m_buffer + pos);
    *dest = *data;
}
}   // namespace f4m_1410cc2c0

// @f4 0x1410cc310
namespace f4m_1410cc310 {
extern "C" const void* const DAT_142d66718[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

struct DeletingMember_1410cc310
{
    virtual ~DeletingMember_1410cc310();
};

// src: RTTI
class BSFixedString
{
public:
    uint64_t unk00;                         
    ~BSFixedString();
};

struct Object_1410cc310
{
    const void* const* vtable;              
    BSFixedString name;                     
    uint64_t unk10;                         
    DeletingMember_1410cc310** children;    
    uint32_t childCount;                    
};
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(uint64_t* heap, Object_1410cc310* object, int mode);

Object_1410cc310* FUN_1410cc310(Object_1410cc310* object, uint32_t flags)
{
    object->vtable = DAT_142d66718;

    for (uint32_t index = 0; index < object->childCount; ++index)
    {
        DeletingMember_1410cc310* child = object->children[index];
        if (child)
            delete child;
    }

    object->name.~BSFixedString();

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((void*)reinterpret_cast<uint64_t*>(&DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<uint64_t*>(&DAT_1438cc980), object, 0);
    }
    return object;
}
}   // namespace f4m_1410cc310

// @f4 0x1410cc3b0
namespace f4m_1410cc3b0 {
extern int DAT_145ad8ae8;
extern unsigned char DAT_145ad8ae0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb770();

void* FUN_1410cc3b0()
{
    if ((DAT_145ad8ae8 & 1) == 0)
    {
        DAT_145ad8ae8 = DAT_145ad8ae8 | 1;
        FUN_141b41d40(DAT_145ad8ae0, "CombatBehaviorTreeLinkNode");
        FUN_142936bcc(FUN_142beb770);
    }
    return DAT_145ad8ae0;
}
}   // namespace f4m_1410cc3b0

// @f4 0x1410cc410
namespace f4m_1410cc410 {
extern int DAT_145ad8ad8;
extern unsigned char DAT_145ad8ad0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb780();

void* FUN_1410cc410()
{
    if ((DAT_145ad8ad8 & 1) == 0)
    {
        DAT_145ad8ad8 = DAT_145ad8ad8 | 1;
        FUN_141b41d40(DAT_145ad8ad0, "CombatBehaviorTreeRootNode");
        FUN_142936bcc(FUN_142beb780);
    }
    return DAT_145ad8ad0;
}
}   // namespace f4m_1410cc410

// @f4 0x1410cc4e0
namespace f4m_1410cc4e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410cc4e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410cc4e0

// @f4 0x1410cc530
namespace f4m_1410cc530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410cc530(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410cc530

// @f4 0x1410cc760
namespace f4m_1410cc760 {
void FUN_140009f10(void* stream, void* object);
void FUN_1402f7cf0(void* list, void* stream, const uint32_t& count);
void FUN_140d06e20(void* stream, void* data, uint32_t size, uint32_t elementSize);

// src: reasoned
struct Record_1410cc760
{
    void FUN_1410cc760(void* stream);

    int32_t  count;      // 0x00
    uint32_t unk04;
    uint8_t  list[0x10]; // 0x08
    float    value;      // 0x18
    float    point[3];   // 0x1C
    float    unk28;      // 0x28
};

// Writes the record to the stream.
void Record_1410cc760::FUN_1410cc760(void* stream)
{
    FUN_140009f10(stream, this);
    FUN_1402f7cf0(list, stream, count);
    FUN_140d06e20(stream, &value, 4, 4);
    FUN_140d06e20(stream, point, 12, 4);
    FUN_140d06e20(stream, &unk28, 4, 4);
}
}   // namespace f4m_1410cc760

// @f4 0x1410ccae0
namespace f4m_1410ccae0 {
extern "C" bool FUN_1410cd0b0(void* self, void* other);
extern "C" void FUN_1410d7f70(void* self);

extern "C" void FUN_1410ccae0(void* self)
{
    if (FUN_1410cd0b0(self, self)) {
        if (FUN_1410cd0b0(self, reinterpret_cast<uint8_t*>(self) + 0x30)) {
            return;
        }
    }
    FUN_1410d7f70(self);
}
}   // namespace f4m_1410ccae0

// @f4 0x1410ccff0
namespace f4m_1410ccff0 {
extern "C" void FUN_1410d9010(void* self);
extern "C" void FUN_1410cc620(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);

extern "C" void FUN_1410ccff0(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1410d9010(p);
    FUN_1410cc620(p, arg);
    FUN_1410cc620(p + 0x30, arg);
    void* v = *reinterpret_cast<void**>(p + 0x60);
    FUN_14108bbf0(arg, v);
}
}   // namespace f4m_1410ccff0
