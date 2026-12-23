// src/f4staging/f4blk_1407e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x1407ec090
namespace f4m_1407ec090 {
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
struct Unknown1407ec090Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown1407ec090Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown1407ec090Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the served-time event.
extern Unknown1407ec090Array DAT_145a57dd0;

// Second strings of the members.
extern const char DAT_142d02fec[];
extern const char DAT_142d03114[];
extern const char DAT_142d02ff0[];
extern const char DAT_142d03008[];

// The event raised when the player serves jail time.  src: PC_PDB_2019 0x1407ec090
class BGSServedTime {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the location, the crime faction, the bounty and the days in jail.
// src: PC_PDB_2019 0x1407ec090
void BGSServedTime::CreateMembers()
{
    DAT_145a57dd0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", DAT_142d02fec);
    DAT_145a57dd0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(1), "pCrimeGroup", DAT_142d03114);
    DAT_145a57dd0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Crime Gold", DAT_142d02ff0);
    DAT_145a57dd0.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Days Jail", DAT_142d03008);
}
}   // namespace f4m_1407ec090

// @f4 0x1407ec560
namespace f4m_1407ec560 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// One value an event of a type carries.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSStoryEventMember {
public:
    // The value's type (0 and 3 are 4 bytes, the others 8).  src: reasoned
    uint32_t eType;
    char unk04[0x14];
};

// Makes its one instance on first use.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonImplicit {
public:
    // src: PC_PDB_2019 (bound name)
    static T& QInstance();
};
// The story manager's event types.  src: PC_PDB_2019 (class name)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    // src: PC_PDB_2019 (bound name)
    const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* GetEventMemberArray(unsigned int auiIndex) const;
};

// An event sent to the story manager, with the values it carries.  src: PC_PDB_2019 (class name, field names)
class BGSStoryEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryEvent(unsigned int auiIndex, const void* apEventData);
    uint32_t uiID;
    uint32_t uiIndex;
    uint64_t MemberArray[6];
};

BGSStoryEvent::BGSStoryEvent(unsigned int auiIndex, const void* apEventData) : uiID(0xffffffff), uiIndex(auiIndex)
{
    MemoryContextScope context(0x6c);
    memset(MemberArray, 0, sizeof(MemberArray));
    uint32_t uiEventIndex = uiIndex;
    if (uiEventIndex != 0xffffffff && apEventData) {
        const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* pMembers =
            BGSStoryEventManager::QInstance().GetEventMemberArray(uiEventIndex);
        if (pMembers) {
            const char* pCurrent = static_cast<const char*>(apEventData);
            for (uint32_t i = 0; i < pMembers->size; ++i) {
                uint32_t eType = (*pMembers)[i].eType;
                if (eType != 0 && eType != 3) {
                    MemberArray[i] = *reinterpret_cast<const uint64_t*>(pCurrent);
                    pCurrent += 8;
                } else {
                    MemberArray[i] = *reinterpret_cast<const uint32_t*>(pCurrent);
                    pCurrent += 4;
                    if (i + 1 < pMembers->size) {
                        uint32_t eNext = (*pMembers)[i + 1].eType;
                        if (eNext != 0 && eNext != 3 && (reinterpret_cast<uintptr_t>(pCurrent) & 7))
                            pCurrent += 4;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1407ec560
