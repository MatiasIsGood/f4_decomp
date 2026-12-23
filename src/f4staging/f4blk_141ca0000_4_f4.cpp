// src/f4staging/f4blk_141ca0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x141ca4550
namespace f4m_141ca4550 {
struct Owner_141ca4550
{
    char unk00[0x1398];          
    CRITICAL_SECTION section;    
    char unk13c0[0x20];          
    void* unk13e0;               
};

struct RefObject_141ca4550
{
    virtual void unk00(int flags) = 0;   
    long refCount;               
    char unk0c[4];               
    uint64_t unk10;              
    uint64_t unk18;              
};

struct SectionGuard_141ca4550
{
    CRITICAL_SECTION* section;   
    SectionGuard_141ca4550(CRITICAL_SECTION* s) : section(s) { EnterCriticalSection(section); }
    ~SectionGuard_141ca4550() { if (section) LeaveCriticalSection(section); }
};

void FUN_141ca4550(Owner_141ca4550* self, RefObject_141ca4550* object)
{
    SectionGuard_141ca4550 guard(&self->section);
    self->unk13e0 = 0;
    object->unk18 = 0;
    object->unk10 = 0;
    if (_InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}
}   // namespace f4m_141ca4550

// @f4 0x141ca4a40
namespace f4m_141ca4a40 {
struct ListNode_141ca4a40
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08() = 0;
    long refCount;                            
    uint32_t unk0c;                           
    ListNode_141ca4a40* prev;                 
    ListNode_141ca4a40* next;                 
};

struct Owner_141ca4a40
{
    uint8_t unk00[0x1398];                    
    CRITICAL_SECTION criticalSection;         
    uint8_t unk13c0[0x20];                    
    ListNode_141ca4a40* head;                 
};

struct CriticalSectionGuard_141ca4a40
{
    explicit CriticalSectionGuard_141ca4a40(CRITICAL_SECTION* section) : section(section) { EnterCriticalSection(section); }
    ~CriticalSectionGuard_141ca4a40() { if (section) LeaveCriticalSection(section); }
    CRITICAL_SECTION* section;                
};

void FUN_141ca4a40(Owner_141ca4a40* owner)
{
    CriticalSectionGuard_141ca4a40 guard(&owner->criticalSection);

    ListNode_141ca4a40* current = owner->head;
    ListNode_141ca4a40* sentinel = current;

    while (current != 0)
    {
        ListNode_141ca4a40* next = current->next;
        if (current->unk08())
        {
            ListNode_141ca4a40* removed = current;
            if (next == current)
            {
                current = 0;
                owner->head = 0;
            }
            else
            {
                next->prev = current->prev;
                if (current == sentinel)
                    sentinel = next;
                current->prev->next = next;
                current = next;
            }
            removed->next = 0;
            removed->prev = 0;
            if (_InterlockedDecrement(&removed->refCount) == 0)
                removed->unk00(1);
        }
        else
        {
            if (next == sentinel)
            {
                owner->head = sentinel;
                break;
            }
            current = next;
        }
    }
}
}   // namespace f4m_141ca4a40
