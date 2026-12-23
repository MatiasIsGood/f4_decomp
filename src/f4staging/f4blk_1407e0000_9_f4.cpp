// src/f4staging/f4blk_1407e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1407e9880
namespace f4m_1407e9880 {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* unk08;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e9880Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407e9880Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407e9880Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the event.
extern Unknown1407e9880Array DAT_145a57c40;

// Second strings of the members.
extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];
extern const char DAT_142d03114[];

// The story manager event raised by the player adding an item to the inventory.  src: PC_PDB_2019 0x1407e9880
class BGSAddToPlayerInventoryEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event.
// src: PC_PDB_2019 0x1407e9880
void BGSAddToPlayerInventoryEvent::CreateMembers()
{
    DAT_145a57c40.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "OwnerRef", DAT_142d02fdc);
    DAT_145a57c40.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "OriginalContainer", DAT_142d02fe0);
    DAT_145a57c40.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    DAT_145a57c40.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "ObjectForm", DAT_142d03114);
    DAT_145a57c40.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "AquireType", DAT_142d02ff0);
    DAT_145a57c40.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "ItemValue", DAT_142d03008);
}
}   // namespace f4m_1407e9880
