// src/f4staging/f4blk_140b90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b91e50
namespace f4m_140b91e50 {
struct Target;
void FUN_14023e610(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140b91e50(Target** slot)
{
    FUN_14023e610(*slot);
    return 1;
}
}   // namespace f4m_140b91e50

// @f4 0x140b91e80
namespace f4m_140b91e80 {
struct ResourceEntry;

struct ResourceQueue
{
    void FUN_140006a20(ResourceEntry* entry, uint32_t priority);
};

struct ResourceManager
{
    ResourceQueue* PriorityQueue()
    {
        const size_t queueOffset = 0x200;
        return reinterpret_cast<ResourceQueue*>(reinterpret_cast<char*>(this) + queueOffset);
    }
};

extern ResourceManager* DAT_1438ccfd0;

struct PriorityVisitor
{
    uint32_t priority;

    bool FUN_140b91e80(ResourceEntry* const& reference);
};

bool PriorityVisitor::FUN_140b91e80(ResourceEntry* const& reference)
{
    ResourceEntry* entry = reference;
    if (entry)
        DAT_1438ccfd0->PriorityQueue()->FUN_140006a20(entry, priority);
    return false;
}
}   // namespace f4m_140b91e80

// @f4 0x140b91f00
namespace f4m_140b91f00 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140b91f00(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140b91f00

// @f4 0x140b91f80
namespace f4m_140b91f80 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b91f80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b91f80
