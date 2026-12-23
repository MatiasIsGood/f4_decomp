// src/f4staging/f4blk_140140000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140149410
#pragma push_macro("DAT_1458d35f8")
#pragma push_macro("DAT_1458d3600")
#pragma push_macro("DAT_1458d3608")
#pragma push_macro("DAT_1458d3610")
#pragma push_macro("DAT_1458d3618")
#pragma push_macro("DAT_1458d361c")
namespace f4m_140149410 {
extern "C" uint64_t DAT_142c58b08;
extern "C" uint64_t DAT_142c58b48;
extern "C" char DAT_142b57780[];
extern "C" uint8_t DAT_1458d35f0[];
#define DAT_1458d35f8 (*(uint64_t*)(DAT_1458d35f0 + 0x8))
#define DAT_1458d3600 (*(uint32_t*)(DAT_1458d35f0 + 0x10))
#define DAT_1458d3608 (*(uint64_t*)(DAT_1458d35f0 + 0x18))
#define DAT_1458d3610 (*(uint32_t*)(DAT_1458d35f0 + 0x20))
#define DAT_1458d3618 (*(uint32_t*)(DAT_1458d35f0 + 0x28))
#define DAT_1458d361c (*(uint32_t*)(DAT_1458d35f0 + 0x2c))

void* FUN_141b3d6c0(uint64_t size);
void FUN_142936bcc(void* cleanup);
void FUN_14014c640(void* map, void* key, bool value);
void FUN_14014a320(bool** result, void* form);
void FUN_14014c350(void* map);

struct Actor_140149410
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint64_t unk40;      
    uint64_t unk48;      
    uint64_t unk50;      
    uint64_t unk58;      
    uint64_t unk60;      
    uint64_t unk68;      
    uint64_t unk70;      
    uint64_t unk78;      
    uint64_t unk80;      
    uint64_t unk88;      
    uint64_t unk90;      
    void* templateForm;  
    void** templates;    
};

struct MapItem_140149410
{
    MapItem_140149410* next; 
    void* key;               
    uint8_t value;           
};

struct MapVTable_140149410
{
    void* unk00;                                        
    uint32_t (*getIndex)(void* map, void* key);         
    bool (*compare)(void* map, void* key1, void* key2); 
};

struct MapObject_140149410
{
    MapVTable_140149410* vtable; 
};

bool FUN_140149410(Actor_140149410* actor)
{
    uint64_t slot = 0;
    uint32_t flags = DAT_1458d3618;

    if ((flags & 1) == 0)
    {
        DAT_1458d3600 = 0x25;
        DAT_1458d3618 = flags | 1;
        DAT_1458d35f8 = reinterpret_cast<uint64_t>(&DAT_142c58b08);
        DAT_1458d3610 = static_cast<uint32_t>(slot);
        void* buckets = FUN_141b3d6c0(0x128);
        DAT_1458d3608 = reinterpret_cast<uint64_t>(buckets);
        memset(buckets, 0, static_cast<size_t>(DAT_1458d3600) * 8);
        DAT_1458d35f8 = reinterpret_cast<uint64_t>(&DAT_142c58b48);
        FUN_142936bcc(reinterpret_cast<void*>(&DAT_142b57780));
    }

    bool found = false;

    if (actor->templateForm == 0 && actor->templates == 0)
        return false;

    ++DAT_1458d361c;
    FUN_14014c640(reinterpret_cast<void*>(&DAT_1458d35f8), actor, true);

    bool* resultSlot = &found;
    if (actor->templateForm != 0)
        FUN_14014a320(&resultSlot, actor->templateForm);

    if (actor->templates != 0)
    {
        MapObject_140149410* map = reinterpret_cast<MapObject_140149410*>(&DAT_1458d35f8);
        uint64_t remaining = 13;

        while (remaining != 0)
        {
            void* templ = actor->templates[slot];
            if (templ != 0)
            {
                uint32_t itemIndex = map->vtable->getIndex(map, templ);
                MapItem_140149410* item = reinterpret_cast<MapItem_140149410**>(DAT_1458d3608)[itemIndex];

                while (item != 0)
                {
                    if (map->vtable->compare(map, templ, item->key))
                    {
                        if (item->value != 0)
                            found = true;
                        else
                            found = FUN_140149410(reinterpret_cast<Actor_140149410*>(templ));
                        break;
                    }
                    item = item->next;
                }

                if (item == 0)
                    found = FUN_140149410(reinterpret_cast<Actor_140149410*>(templ));
            }

            ++slot;
            --remaining;
        }
    }

    --DAT_1458d361c;
    if (DAT_1458d361c == 0)
        FUN_14014c350(reinterpret_cast<void*>(&DAT_1458d35f8));

    return found;
}
}   // namespace f4m_140149410
#pragma pop_macro("DAT_1458d35f8")
#pragma pop_macro("DAT_1458d3600")
#pragma pop_macro("DAT_1458d3608")
#pragma pop_macro("DAT_1458d3610")
#pragma pop_macro("DAT_1458d3618")
#pragma pop_macro("DAT_1458d361c")

// @f4 0x1401495d0
namespace f4m_1401495d0 {
struct Node_1401495d0 {
    uint8_t unk00[0x1a];
    uint8_t type;              
};

struct Container_1401495d0 {
    uint8_t unk00[0x98];
    Node_1401495d0* child;     
    Node_1401495d0** slots;    
};

bool FUN_1401495d0(Node_1401495d0* self, Container_1401495d0* container);

bool FUN_1401495d0(Node_1401495d0* self, Container_1401495d0* container)
{
    bool found = false;
    Node_1401495d0* child = container->child;
    if (child != 0) {
        if (child == self) {
            found = true;
        } else if (child->type == 0x2d) {
            found = FUN_1401495d0(self, (Container_1401495d0*)child);
        }
    }
    if (container->slots != 0) {
        for (uint32_t i = 0; i < 0xd; ++i) {
            if (found)
                break;
            Node_1401495d0* slot = container->slots[i];
            if (slot != 0) {
                if (slot == self) {
                    found = true;
                } else if (slot->type == 0x2d) {
                    found = FUN_1401495d0(self, (Container_1401495d0*)slot);
                }
            }
        }
    }
    return found;
}
}   // namespace f4m_1401495d0

// @f4 0x140149690
namespace f4m_140149690 {
struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
};

struct TemplatedForm : Form
{
    uint8_t templateState[0x7e - sizeof(Form)];
    uint16_t templateFlags;
    uint64_t templateMetadata[3];
    Form* defaultTemplate;
    Form** templates;

    Form* FUN_140149690(int32_t slot) const;

    Form* GetTemplate(int32_t slot) const
    {
        Form* source = 0;
        bool useTemplate = true;
        if (slot >= 0)
        {
            useTemplate = UsesTemplate(slot);
        }
        if (useTemplate)
        {
            if (templates)
            {
                source = templates[slot];
            }
            if (!source)
            {
                source = defaultTemplate;
            }
        }
        return source;
    }

    bool UsesTemplate(int32_t slot) const
    {
        const uint16_t mask = static_cast<uint16_t>(1u << slot);
        return (templateFlags & mask) ? true : false;
    }
};

Form* FUN_140149690(const TemplatedForm* form, int32_t slot);

Form* TemplatedForm::FUN_140149690(int32_t slot) const
{
    Form* source = GetTemplate(slot);
    if (source)
    {
        const uint8_t templatedFormType = 0x2d;
        const uint8_t terminalFormType = 0x2e;
        const uint8_t formType = source->formType;
        if (formType == templatedFormType)
        {
            return f4m_140149690::FUN_140149690(static_cast<const TemplatedForm*>(source), slot);
        }
        if (formType != terminalFormType)
        {
            source = 0;
        }
    }
    return source;
}
}   // namespace f4m_140149690

// @f4 0x140149700
namespace f4m_140149700 {
// The record that holds the part at 0x68 (virtual 0x68).
class FUN_140149700_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Notify(int32_t kind);
};

// Reasoned: a part that stores a value and tells its record (kind 2).
struct FUN_140149700_Part
{
    uint64_t unk00;
    uint32_t value; // 0x08
};

void FUN_140149700(FUN_140149700_Part* part, uint32_t value)
{
    part->value = value;
    FUN_140149700_Outer* outer = reinterpret_cast<FUN_140149700_Outer*>(reinterpret_cast<char*>(part) - 0x68);
    if (outer)
        outer->Notify(2);
}
}   // namespace f4m_140149700

// @f4 0x140149720
namespace f4m_140149720 {
// Sets or clears one flag bit of the actor base data. For the first flag, and when a record is
// set, it also tells the owning form that it changed (marking the save game change when one exists).

struct BGSChangeFlags {
    uint32_t flags;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void MarkChanged(uint32_t flags);       // +0x68
    virtual void MarkChangedForSave(uint32_t flags);  // +0x70
    uint8_t unk08[0x60];
};

class TESActorBaseData {
public:
    virtual ~TESActorBaseData();
    void SetFlag(uint32_t mask, bool value, bool notify);
    uint32_t flags;  // +0x08
};

class TESNPC : public TESForm, public TESActorBaseData {
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* form, BGSChangeFlags flags);
};

extern BGSSaveLoadGame* DAT_145a73360;

// src: RTTI (class names); reasoned name for the member
void TESActorBaseData::SetFlag(uint32_t mask, bool value, bool notify)
{
    bool current = (flags & mask) != 0;
    if (current != value) {
        if (mask == 1) {
            TESForm* form = dynamic_cast<TESForm*>(this);
            if (form) {
                BGSChangeFlags change = { 0x1000000 };
                bool changed = DAT_145a73360->GetChange(form, change);
                TESNPC* npc = static_cast<TESNPC*>(this);
                if (!changed) {
                    if (npc)
                        npc->MarkChanged(0x1000000);
                } else {
                    if (npc)
                        npc->MarkChangedForSave(0x1000000);
                }
            }
        } else if (notify) {
            TESNPC* npc = static_cast<TESNPC*>(this);
            if (npc)
                npc->MarkChanged(2);
        }
    }
    if (value)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140149720

// @f4 0x1401497f0
namespace f4m_1401497f0 {
// src: PC_PDB_2019 0x1401497f0

extern float DAT_142c4b194;                   // level multiplier
extern struct PlayerCharacter* DAT_145aa4388; // player singleton

struct TESNPC;

struct PlayerCharacter
{
    uint8_t pad00[0xe0];
    TESNPC* actorBase;                        // 0xe0
};

struct TESActorBaseData
{
    void* vtable;                             // 0x00
    uint32_t flags;                           // 0x08
    uint16_t unk0C;                           // 0x0c
    uint16_t level;                           // 0x0e
    uint16_t calcMinLevel;                    // 0x10
    uint16_t calcMaxLevel;                    // 0x12

    unsigned short GetLevel() const;
};

struct TESNpcHead
{
    void* vtable;                             // 0x00
    uint8_t pad[0x60];                        // 0x08
};

struct TESNPC : TESNpcHead, TESActorBaseData
{
};

unsigned short TESActorBaseData::GetLevel() const
{
    const bool pcLevelMult = ((this->flags >> 7) & 1) != 0;
    unsigned short level = this->level;

    if (pcLevelMult) {
        float mult = (float)level * DAT_142c4b194;

        TESNPC* npc = DAT_145aa4388->actorBase;
        TESActorBaseData* base = npc;
        if (base != 0) {
            level = (unsigned short)((float)base->level * mult);
        }

        if (this->calcMinLevel != 0 && level < this->calcMinLevel) {
            return this->calcMinLevel;
        }

        if (this->calcMaxLevel != 0 && level > this->calcMaxLevel) {
            level = this->calcMaxLevel;
        }
    }

    return level;
}
}   // namespace f4m_1401497f0

// @f4 0x140149870
namespace f4m_140149870 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord7(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0xE) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_140149870

// @f4 0x140149890
namespace f4m_140149890 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord8(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0x10) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_140149890

// @f4 0x1401498b0
namespace f4m_1401498b0 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord9(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0x12) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_1401498b0

// @f4 0x1401498d0
namespace f4m_1401498d0 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord10(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0x14) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_1401498d0

// @f4 0x1401498f0
namespace f4m_1401498f0 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord6(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0xC) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_1401498f0

// @f4 0x140149910
namespace f4m_140149910 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apEntry) throw() : pEntry(apEntry) {}

    T& operator*() const throw() { return *pEntry; }
    BSTArrayIterator& operator++() throw() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& arRhs) const throw() { return pEntry != arRhs.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    __forceinline iterator begin() throw()
    {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return iterator(first);
    }

    __forceinline iterator end() throw()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return iterator(last);
    }
};

class TESFullName : public BaseFormComponent {
public:
    void* sFullName;
};

class TESReactionForm : public BaseFormComponent {
public:
    int GetReaction(TESForm* apForm) throw();

    char reactionData[0x20];
};

struct FACTION_DATA {
    unsigned int iFlags;
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    FACTION_DATA data;
};

struct FACTION_RANK {
    TESFaction* pFaction;
    signed char cRank;
};

struct ACTOR_BASE_DATA {
    char data[20];
};

class TESActorBase;

class TESActorBaseData : public BaseFormComponent {
public:
    int GetFactionReaction(TESActorBase* apActorBase, int& airank) throw();

    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESForm* pDeathItem;
    TESForm* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESForm* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK> FactionsA;
};

class TESBoundAnimObject : public TESForm {
public:
    char boundObjectData[0x48];
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {
};

class PlayerCharacter;
TESActorBase* FUN_140d702a0(PlayerCharacter* apActor) throw();
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140149910
int TESActorBaseData::GetFactionReaction(TESActorBase* apActorBase, int& airank) throw()
{
    int iBestReaction = 0;
    int iBestRank = 0;
    int iWorstRank = 0;
    int iWorstReaction = 10000;

    for (FACTION_RANK& mine : FactionsA) {
        for (FACTION_RANK& theirs : apActorBase->FactionsA) {
            if (theirs.cRank > -1) {
                if ((unsigned char)(theirs.pFaction->data.iFlags >> 2) & 1) {
                    if (apActorBase == FUN_140d702a0(DAT_145aa4388))
                        continue;
                }
                int iReaction = mine.pFaction->GetReaction(theirs.pFaction);
                if (theirs.pFaction == mine.pFaction && iBestReaction < iReaction) {
                    iBestRank = theirs.cRank;
                    iBestReaction = iReaction;
                } else if (iReaction != 0 && iWorstReaction > iReaction) {
                    iWorstRank = theirs.cRank;
                    iWorstReaction = iReaction;
                }
            }
        }
    }

    if (iBestReaction != 0) {
        airank = iBestRank;
        return iBestReaction;
    }
    if (iWorstReaction != 10000) {
        airank = iWorstRank;
        return iWorstReaction;
    }
    return 0;
}
}   // namespace f4m_140149910

// @f4 0x140149a80
namespace f4m_140149a80 {
struct TargetObject // src: reasoned
{
    uint64_t unk00[11];
    uint32_t flags;

    bool HasFlag2() const
    {
        return ( ( flags >> 2 ) & 1 ) != 0;
    }
};

struct ObjectByteEntry // src: reasoned
{
    TargetObject* object;
    uint8_t value;
};

struct ObjectByteTable // src: reasoned
{
    uint64_t unk00[10];
    ObjectByteEntry* data;
    uint32_t capacity;
    uint32_t unk5C;
    uint32_t size;

    bool empty() const
    {
        return size == 0;
    }

    ObjectByteEntry* begin() const
    {
        return empty() ? nullptr : data;
    }

    ObjectByteEntry* end() const
    {
        return empty() ? nullptr : ( data + size );
    }

    uint8_t FUN_140149a80( TargetObject* target, bool filterFlag ) const;
};

uint8_t ObjectByteTable::FUN_140149a80( TargetObject* target, bool filterFlag ) const
{
    ObjectByteEntry* it = begin();
    ObjectByteEntry* last = end();
    while ( it != last )
    {
        TargetObject* obj = it->object;
        if ( target == obj && ( !filterFlag || !obj->HasFlag2() ) )
        {
            return it->value;
        }
        ++it;
    }
    return 0xfe;
}
}   // namespace f4m_140149a80

// @f4 0x140149c80
namespace f4m_140149c80 {
void FUN_140149c80(unsigned char* object, uint64_t value)
{
    *reinterpret_cast<uint64_t*>(object + 0x28) = value;
}
}   // namespace f4m_140149c80

// @f4 0x140149c90
namespace f4m_140149c90 {
// The record that holds the part at 0x68 (virtual 0x68).
class FUN_140149c90_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Run();
};

struct FUN_140149c90_Inner;

// Reasoned: runs the record a part belongs to (both may be NULL).
void FUN_140149c90(FUN_140149c90_Inner* part)
{
    if (part)
    {
        FUN_140149c90_Outer* outer = reinterpret_cast<FUN_140149c90_Outer*>(reinterpret_cast<char*>(part) - 0x68);
        if (outer)
            outer->Run();
    }
}
}   // namespace f4m_140149c90

// @f4 0x140149cb0
namespace f4m_140149cb0 {
// The record that holds the part at 0x68 (virtual 0x70).
class FUN_140149cb0_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();    virtual void Run();
};

struct FUN_140149cb0_Inner;

// Reasoned: runs the record a part belongs to (both may be NULL).
void FUN_140149cb0(FUN_140149cb0_Inner* part)
{
    if (part)
    {
        FUN_140149cb0_Outer* outer = reinterpret_cast<FUN_140149cb0_Outer*>(reinterpret_cast<char*>(part) - 0x68);
        if (outer)
            outer->Run();
    }
}
}   // namespace f4m_140149cb0

// @f4 0x140149cd0
namespace f4m_140149cd0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140149cd0 {
    uint8_t unknown0[0x1c];
    int value;
};

// Merges the incoming flags into the object's field.
void FUN_140149cd0(Owner_140149cd0* p, int value)
{
    p->value |= value;
}
}   // namespace f4m_140149cd0

// @f4 0x140149ce0
namespace f4m_140149ce0 {
// The object this accessor works on; the flags it clears live in the 32-bit word at 0x1c.
struct Rec140149ce0 {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint32_t unk18;   // 0x18
    uint32_t unk1C;   // 0x1c
};

// Clears the given flag bits.
void FUN_140149ce0(Rec140149ce0* self, uint32_t mask)
{
    self->unk1C &= ~mask;
}
}   // namespace f4m_140149ce0

// @f4 0x140149cf0
namespace f4m_140149cf0 {
class TESForm;
class TESFaction;

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* data, unsigned int size, unsigned int elementSize, unsigned int flags);
    void SaveVariableSizedValue(unsigned int value);
    void SaveFormID(const TESForm* form, unsigned int flags);

    void SaveByte(unsigned char value)
    {
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

protected:
    void ExpandBuffer(unsigned int capacity);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

#pragma pack(push, 1)
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
    unsigned char header[3];
    unsigned int changeFlags;

public:
    enum ChangeFlag { kActorBaseData = 1, kFactions = 6 };
    bool HasChange(ChangeFlag change) const { return (changeFlags >> change & 1) != 0; }
};
#pragma pack(pop)

struct ACTOR_BASE_DATA {
    unsigned int flags;
    unsigned short experienceOffset;
    unsigned short level;
    unsigned short calcMinLevel;
    unsigned short calcMaxLevel;
    unsigned short baseDisposition;
    unsigned short templateUseFlags;
    unsigned char padding[4];
};

struct FACTION_RANK {
    TESForm* faction;
    signed char rank;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

class TESActorBaseData {
public:
    virtual ~TESActorBaseData();
    void SaveGame(BGSSaveFormBuffer* saveBuffer);

private:
    ACTOR_BASE_DATA actorData;
    unsigned char beforeFactions[0x50 - 8 - sizeof(ACTOR_BASE_DATA)];
    BSTArray<FACTION_RANK> factions;
};

// src: PC_PDB_2019 0x140149cf0
void TESActorBaseData::SaveGame(BGSSaveFormBuffer* saveBuffer)
{
    if (saveBuffer->HasChange(BGSSaveFormBuffer::kActorBaseData))
        saveBuffer->SaveDataEndian(&actorData, sizeof(actorData), 1, 0);

    if (saveBuffer->HasChange(BGSSaveFormBuffer::kFactions)) {
        const unsigned int count = &factions ? factions.size : 0;
        saveBuffer->SaveVariableSizedValue(count);
        for (unsigned int index = 0; index < count; ++index) {
            const FACTION_RANK& rank = factions[index];
            saveBuffer->SaveFormID(rank.faction, 0);
            saveBuffer->SaveByte(static_cast<unsigned char>(rank.rank));
        }
    }
}
}   // namespace f4m_140149cf0
