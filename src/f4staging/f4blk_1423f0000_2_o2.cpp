// src/f4staging/f4blk_1423f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x1423f2030
namespace f4m_1423f2030 {
uint32_t * FUN_1423f2030(uint64_t argument1,uint32_t *argument2)



{

  int64_t value1;

  

  value1 = *(int64_t *)

           (*(int64_t *)

             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +

             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *

             8) + 0x90);

  if (value1 != 0) {

    *argument2 = *(uint32_t *)(value1 + 0x13c);

    return argument2;

  }

  *argument2 = 0;

  return argument2;

}
}   // namespace f4m_1423f2030

// @f4 0x1423f2090
namespace f4m_1423f2090 {
struct HeapPageLookup_1423f2090;

struct HeapRegion_1423f2090 {
    uint8_t unk00[0x20];
    HeapPageLookup_1423f2090* lookup;  
};

struct HeapPageLookup_1423f2090 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1423f2090 {
    uint8_t unk00[0x90];
    struct HeapSlotInfo_1423f2090* info; 
};

struct HeapSlotInfo_1423f2090 {
    uint8_t unk00[0x138];
    uint32_t value;                    
};

uint32_t* FUN_1423f2090(void* block, uint32_t* result)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1423f2090* region = (HeapRegion_1423f2090*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1423f2090* owner = (HeapSlotOwner_1423f2090*)region->lookup->slots[(uint32_t)(index)];
    if (owner->info != 0)
        *result = owner->info->value;
    else
        *result = 0;
    return result;
}
}   // namespace f4m_1423f2090

// @f4 0x1423f20f0
namespace f4m_1423f20f0 {
struct UnkObject {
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
    uint8_t unk50;
};

void* FUN_1423f20f0(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_1423f20f0

// @f4 0x1423f2100
namespace f4m_1423f2100 {
// A record slot inside a page-backed table; the object it describes hangs off 0x90.
struct Slot {
    char pad0[0x90];
    void* object;   // 0x90
};

// Per-page bookkeeping: the page's table of record slots.
struct PageInfo {
    char pad0[0x28];
    Slot* records[1];   // 0x28
};

// A page of memory; the page header points at the page's record table.
struct Page {
    char pad0[0x20];
    PageInfo* info;   // 0x20
};

// A four-component value copied out by the getter.
struct Quad {
    int x;   // 0x00
    int y;   // 0x04
    int z;   // 0x08
    int w;   // 0x0c
};

void* FUN_14228a840(void* object);

// Finds the record slot that holds the given page-relative address and copies the record's value out.
// src: reasoned name
Quad* Page_GetValue(void* field, Quad* out)
{
    Page* page = (Page*)((uintptr_t)field & ~(uintptr_t)0xfff);
    unsigned int index = (unsigned int)(((char*)field - (char*)page - 0x38) / 56);
    void* object = page->info->records[index]->object;
    if (object != 0) {
        Quad* value = (Quad*)FUN_14228a840(object);
        out->x = value->x;
        out->y = value->y;
        int z = value->z;
        out->w = value->w;
        out->z = z;
        return out;
    }
    out->x = 0;
    out->y = 0;
    out->z = 0;
    out->w = 0;
    return out;
}
}   // namespace f4m_1423f2100

// @f4 0x1423f2190
namespace f4m_1423f2190 {
struct PageTable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* entries[1];   // +0x28
};

struct Page {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PageTable* table;   // +0x20
};

struct Entry {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88;
    void* value;        // +0x90
};

// src: reasoned name - finds the page-table entry for an address
void* FUN_1423f2190(uintptr_t address) {
    Page* page = (Page*)(address & ~(uintptr_t)0xfff);
    int64_t offset = (int64_t)(address - (uintptr_t)page - 0x38);
    uint32_t index = (uint32_t)(offset / 0x38);
    PageTable* table = page->table;
    Entry* entry = (Entry*)table->entries[index];
    return entry->value;
}
}   // namespace f4m_1423f2190

// @f4 0x1423f21d0
namespace f4m_1423f21d0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1423f21d0(Obj* self) { return (Obj*)((char*)self + 0xe0); }
}   // namespace f4m_1423f21d0

// @f4 0x1423f21e0
namespace f4m_1423f21e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeText.cpp, TreeText::GetFilters
// src: PC_PDB_2019 0x1423f21e0




namespace Scaleform {
namespace Render {

namespace Text {

struct TextFilter
{
    float BlurX;
    float BlurY;
    float BlurStrength;
    unsigned char pad0[0x104 - 0xfc];
    float ShadowBlurX;
    float ShadowBlurY;
    unsigned char pad1[0x114 - 0x10c];
    float ShadowStrength;
    uint32_t ShadowColor;
    unsigned char pad2[0x120 - 0x11c];
    unsigned char ShadowFlags;
    unsigned char pad3[3];
    float ShadowAngle;
    float ShadowDistance;
    unsigned char ShadowAlpha;
};

struct DocView
{
    unsigned char reserved[0xf0];
    TextFilter filters;
};

} // namespace Text

struct NodeRecord
{
    unsigned char reserved[0x90];
    Text::DocView* docView;
};

struct NodeTable
{
    unsigned char reserved[0x28];
    NodeRecord* records[1];
};

struct NodePage
{
    unsigned char reserved[0x20];
    NodeTable* table;
};

struct TreeText
{
    unsigned char reserved[0x38];

    enum FilterType { Filter_Blur = 1 };

    struct Filter
    {
        int Type;
        float BlurX;
        float BlurY;
        float Strength;
        uint32_t Color;
        unsigned char Flags;
        unsigned char pad[3];
        float Angle;
        float Distance;
    };

    unsigned __int64 GetFilters(Filter* filtersBuf, unsigned __int64 filtersCntInBuf);
};

unsigned __int64 TreeText::GetFilters(Filter* filtersBuf, unsigned __int64 filtersCntInBuf)
{
    NodePage* page = reinterpret_cast<NodePage*>(
        reinterpret_cast<uintptr_t>(this) & static_cast<uintptr_t>(0xfffffffffffff000ULL));
    intptr_t offset = reinterpret_cast<char*>(this) - reinterpret_cast<char*>(page) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    Text::DocView* docView = page->table->records[index]->docView;
    if (docView)
    {
        const Text::TextFilter& tf = docView->filters;
        unsigned __int64 i = 0;
        if ((tf.BlurX != 0 || tf.BlurY != 0) && i < filtersCntInBuf)
        {
            filtersBuf[i].Type = 2;
            filtersBuf[i].BlurX = tf.BlurX * 0.05f;
            filtersBuf[i].BlurY = tf.BlurY * 0.05f;
            filtersBuf[i].Strength = tf.BlurStrength * 100.f;
            ++i;
        }
        if ((tf.ShadowBlurX != 0 || tf.ShadowBlurY != 0) && i < filtersCntInBuf)
        {
            if (tf.ShadowAngle != 0 || tf.ShadowDistance != 0)
            {
                filtersBuf[i].Type = 1;
                filtersBuf[i].Flags = tf.ShadowFlags;
                filtersBuf[i].BlurX = tf.ShadowBlurX * 0.05f;
                filtersBuf[i].BlurY = tf.ShadowBlurY * 0.05f;
                filtersBuf[i].Strength = tf.ShadowStrength * 100.f;
                filtersBuf[i].Color = (tf.ShadowColor & 0xFFFFFF) | (((uint32_t)tf.ShadowAlpha) << 24);
                filtersBuf[i].Angle = float(tf.ShadowAngle * 180.0 / 3.14159265358979323846);
                filtersBuf[i].Distance = tf.ShadowDistance * 0.05f;
                ++i;
            }
            else
            {
                filtersBuf[i].Type = 3;
                filtersBuf[i].Flags = tf.ShadowFlags;
                filtersBuf[i].BlurX = tf.ShadowBlurX * 0.05f;
                filtersBuf[i].BlurY = tf.ShadowBlurY * 0.05f;
                filtersBuf[i].Strength = tf.ShadowStrength * 100.f;
                filtersBuf[i].Color = (tf.ShadowColor & 0xFFFFFF) | (((uint32_t)tf.ShadowAlpha) << 24);
                ++i;
            }
        }
        return i;
    }
    return 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f21e0

// @f4 0x1423f2440
namespace f4m_1423f2440 {
extern unsigned char DAT_142c4bb83[];

struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[0x28];
    Entry* entries[1];
};

struct Page
{
    uint8_t unknown000[0x20];
    Table* table;
};

void FUN_142289940(void* value, void* entry);
void FUN_142122cc0(void* entry, unsigned char* name);

void* FUN_1423f2440(void* object, void* entry)
{
    uint64_t base = (uint64_t)object & 0xfffffffffffff000ull;
    int64_t offset = (int64_t)((uint64_t)object - base - 0x38);
    uint32_t index = (uint32_t)(offset / 0x38);
    Page* page = (Page*)base;
    Table* table = page->table;
    Entry* found = table->entries[index];
    void* value = found->unknown090;
    if (value != NULL)
    {
        FUN_142289940(value, entry);
        return entry;
    }
    FUN_142122cc0(entry, DAT_142c4bb83);
    return entry;
}
}   // namespace f4m_1423f2440

// @f4 0x1423f2500
namespace f4m_1423f2500 {
extern unsigned char DAT_142c4bb83[];

struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[0x28];
    Entry* entries[1];
};

struct Page
{
    uint8_t unknown000[0x20];
    Table* table;
};

void FUN_14228a650(void* value, void* entry);
void FUN_142122cc0(void* entry, unsigned char* name);

void* FUN_1423f2500(void* object, void* entry)
{
    uint64_t base = (uint64_t)object & 0xfffffffffffff000ull;
    int64_t offset = (int64_t)((uint64_t)object - base - 0x38);
    uint32_t index = (uint32_t)(offset / 0x38);
    Page* page = (Page*)base;
    Table* table = page->table;
    Entry* found = table->entries[index];
    void* value = found->unknown090;
    if (value != NULL)
    {
        FUN_14228a650(value, entry);
        return entry;
    }
    FUN_142122cc0(entry, DAT_142c4bb83);
    return entry;
}
}   // namespace f4m_1423f2500

// @f4 0x1423f2580
namespace f4m_1423f2580 {
struct HeapPageLookup_1423f2580;

struct HeapRegion_1423f2580 {
    uint8_t unk00[0x20];
    HeapPageLookup_1423f2580* lookup;  
};

struct HeapPageLookup_1423f2580 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotInfo_1423f2580 {
    uint8_t unk00[0x138];
    uint32_t value;                    
};

struct HeapSlotOwner_1423f2580 {
    uint8_t unk00[0x90];
    HeapSlotInfo_1423f2580* info; 
};

struct Result_1423f2580 {
    float unk00;
    float unk04;
};

float FUN_14228a6d0(HeapSlotInfo_1423f2580* info);
float FUN_14228a7b0(HeapSlotInfo_1423f2580* info);

Result_1423f2580* FUN_1423f2580(void* block, Result_1423f2580* result)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1423f2580* region = (HeapRegion_1423f2580*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1423f2580* owner = (HeapSlotOwner_1423f2580*)region->lookup->slots[(uint32_t)index];
    HeapSlotInfo_1423f2580* info = owner->info;
    if (info != 0) {
        float first = FUN_14228a6d0(info);
        float second = FUN_14228a7b0(info);
        result->unk04 = first + 80.0f;
        result->unk00 = second + 80.0f;
    } else {
        result->unk00 = 0.0f;
        result->unk04 = 0.0f;
    }
    return result;
}
}   // namespace f4m_1423f2580

// @f4 0x1423f2630
namespace f4m_1423f2630 {
struct Sub90 {
    uint8_t unk00[0x149];
    uint8_t flags;
};

struct Elem {
    uint8_t unk00[0x90];
    Sub90* sub;
};

struct PageHeader {
    uint8_t unk00[0x20];
    struct {
        uint8_t unk00[0x28];
        Elem* arr[1];
    } *table;
    uint8_t unk28[0x10];
};

struct Slot38 {
    uint8_t unk00[0x38];
};

// src: reasoned from disassembly
uint32_t FUN_1423f2630(Slot38* slot) {
    PageHeader* hdr = (PageHeader*)((uintptr_t)slot & ~0xFFFULL);
    ptrdiff_t idx = slot - (Slot38*)((uint8_t*)hdr + sizeof(PageHeader));
    Elem* e = hdr->table->arr[(uint32_t)idx];
    Sub90* s = e->sub;
    if (s) {
        switch ((s->flags >> 2) & 3) {
        case 2:
            return 2;
        case 3:
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1423f2630

// @f4 0x1423f26a0
namespace f4m_1423f26a0 {
void FUN_142141880();

void FUN_1423f26a0(void)
{
    FUN_142141880();
    return;
}
}   // namespace f4m_1423f26a0

// @f4 0x1423f26b0
namespace f4m_1423f26b0 {
struct Allocator_1423f26b0;
struct FontManager_1423f26b0;
struct Log_1423f26b0;
struct TextFormat_1423f26b0;
struct ParagraphFormat_1423f26b0;

struct StyledText_1423f26b0
{
    void FUN_142280090(const TextFormat_1423f26b0* format);
    void FUN_14227ffa0(const ParagraphFormat_1423f26b0* format);
};

struct DocView_1423f26b0
{
    uint8_t unk00[0x10];              
    StyledText_1423f26b0* styledText; 
    uint8_t unk18[0x130];             
    uint8_t flag148;                  

    void FUN_14210ec90();
};

struct EntryData_1423f26b0
{
    uint8_t unk00[0x90];              
    DocView_1423f26b0* docView;       
    uint8_t unk98[0x08];              
    uint8_t flagA0;                   
};

struct Entry_1423f26b0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   

    EntryData_1423f26b0* FUN_142141880(uint32_t selector);
    void FUN_142141140();
};

struct EntryTable_1423f26b0;

struct PageHeader_1423f26b0
{
    uint8_t unk00[0x20];              
    EntryTable_1423f26b0* table;      
};

struct EntryTable_1423f26b0
{
    uint8_t unk00[0x28];              
    EntryData_1423f26b0* entries[1];  
};

struct GlobalAllocator_1423f26b0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void* unk70(void* context, uint32_t size, uint32_t* info) = 0;
    virtual void* unk78(void* context) = 0;
};

struct TextFormat_1423f26b0
{
    uint8_t unk00[0x50];              

    void FUN_14226e920(void* heap);
    void FUN_14226fcd0();
    void FUN_14226ea00();
};

struct ParagraphFormat_1423f26b0
{
    uint64_t unk00;                   
    uint32_t value08;                 
    uint32_t unk0c;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint32_t unk20;                   

    void FUN_14226fc70();
    void FUN_14226e9b0();
};

extern GlobalAllocator_1423f26b0* DAT_146577eb0;

DocView_1423f26b0* FUN_142281f10(void* memory, Allocator_1423f26b0* allocator,
                                 FontManager_1423f26b0* fontManager, Log_1423f26b0* log);

void FUN_1423f26b0(Entry_1423f26b0* entry, Allocator_1423f26b0* allocator,
                   FontManager_1423f26b0* fontManager, Log_1423f26b0* log)
{
    EntryData_1423f26b0* data = entry->FUN_142141880(0x400);
    if (data->docView != 0)
        return;

    uint32_t allocationInfo = 0x4a;
    ParagraphFormat_1423f26b0 paragraph;
    TextFormat_1423f26b0 textFormat;

    void* memory = DAT_146577eb0->unk70(entry, 0x150, &allocationInfo);
    DocView_1423f26b0* newView = memory != 0 ? FUN_142281f10(memory, allocator, fontManager, log) : 0;

    DocView_1423f26b0* previousView = data->docView;
    if (previousView != 0)
        previousView->FUN_14210ec90();
    data->docView = newView;

    textFormat.FUN_14226e920(DAT_146577eb0->unk78(entry));
    textFormat.FUN_14226fcd0();
    data->docView->styledText->FUN_142280090(&textFormat);

    paragraph.unk00 = 0;
    paragraph.value08 = 1;
    paragraph.unk10 = 0;
    paragraph.unk18 = 0;
    paragraph.unk20 = 0;
    paragraph.FUN_14226fc70();
    data->docView->styledText->FUN_14227ffa0(&paragraph);

    uintptr_t entryAddress = reinterpret_cast<uintptr_t>(entry);
    uintptr_t pageAddress = entryAddress & 0xfffffffffffff000ULL;
    int64_t slotOffset = static_cast<int64_t>(entryAddress - pageAddress) - 0x38;
    int64_t quotient = slotOffset / 56;
    EntryTable_1423f26b0* table = reinterpret_cast<PageHeader_1423f26b0*>(pageAddress)->table;
    uint32_t index = static_cast<uint32_t>(quotient);
    EntryData_1423f26b0* otherData = table->entries[index];
    DocView_1423f26b0* otherView = otherData->docView;
    if (otherView != 0)
        otherView->flag148 &= 0xbf;

    entry->FUN_142141880(0x400)->flagA0 |= 1;
    if (entry->unk28 == 0)
        entry->FUN_142141140();

    paragraph.FUN_14226e9b0();
    textFormat.FUN_14226ea00();
}
}   // namespace f4m_1423f26b0

// @f4 0x1423f2870
namespace f4m_1423f2870 {
extern "C" void* FUN_142141880(void* self, uint32_t size);
extern "C" void FUN_14210ebf0(void* ptr);
extern "C" void FUN_14210ec90(void* ptr);

struct Cls_1423f2870 {
    uint8_t unk00[0x90];
    void* ptr90;
};

extern "C" void FUN_1423f2870(Cls_1423f2870* self, void* arg)
{
    void* obj = FUN_142141880(self, 0x400);
    Cls_1423f2870* p = static_cast<Cls_1423f2870*>(obj);
    if (arg != nullptr) {
        FUN_14210ebf0(arg);
    }
    void* old = p->ptr90;
    if (old != nullptr) {
        FUN_14210ec90(old);
    }
    p->ptr90 = arg;
}
}   // namespace f4m_1423f2870

// @f4 0x1423f29d0
namespace f4m_1423f29d0 {
uint8_t FUN_1423f29d0(uint64_t argument1)



{

  int64_t value1;

  

  value1 = *(int64_t *)

           (*(int64_t *)

             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +

             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *

             8) + 0x90);

  if (value1 != 0) {

    return *(uint8_t *)(value1 + 0x148) >> 2 & 1;

  }

  return 0;

}
}   // namespace f4m_1423f29d0

// @f4 0x1423f2a30
namespace f4m_1423f2a30 {
uint8_t FUN_1423f2a30(uint64_t argument1)



{

  int64_t value1;

  

  value1 = *(int64_t *)

           (*(int64_t *)

             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +

             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *

             8) + 0x90);

  if (value1 != 0) {

    return *(uint8_t *)(value1 + 0x148) >> 3 & 1;

  }

  return 0;

}
}   // namespace f4m_1423f2a30

// @f4 0x1423f2a90
namespace f4m_1423f2a90 {
extern "C" void* FUN_142141880(void* self, uint32_t flags);
extern "C" void FUN_142141140(void* self);

extern "C" void FUN_1423f2a90(void* self)
{
    uint8_t* obj = static_cast<uint8_t*>(FUN_142141880(self, 0x400));
    obj[0xA0] |= 1;
    if (*reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0x28) == nullptr) {
        FUN_142141140(self);
    }
}
}   // namespace f4m_1423f2a90

// @f4 0x1423f2d90
namespace f4m_1423f2d90 {
extern void FUN_142141140(uint64_t);
extern uint64_t FUN_142141880(uint64_t, uint64_t);

void FUN_1423f2d90(uint64_t argument1,int argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    if (argument2 == 1) {
      *(uint8_t *)(value1 + 0x148) = *(uint8_t *)(value1 + 0x148) | 0x40;
    }
    else {
      *(uint8_t *)(value1 + 0x148) = *(uint8_t *)(value1 + 0x148) & 0xbf;
    }
  }
  value1 = FUN_142141880((uint64_t)(argument1), (uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    FUN_142141140((uint64_t)(argument1));
    return;
  }
  return;
}
}   // namespace f4m_1423f2d90

// @f4 0x1423f2f60
namespace f4m_1423f2f60 {
void FUN_1423f2f70(void* block, uint32_t value);

// Forwards the value pointed to by the second argument to the block handler.
void FUN_1423f2f60(void* block, uint32_t* value)
{
    FUN_1423f2f70(block, *value);
}
}   // namespace f4m_1423f2f60

// @f4 0x1423f2f70
namespace f4m_1423f2f70 {
struct ChunkHeader_1423f2f70;

struct PageHeader_1423f2f70 {
    uint8_t unk00[0x20];
    struct ChunkTable_1423f2f70* table;
};

struct ChunkTable_1423f2f70 {
    uint8_t unk00[0x28];
    struct PoolSlot_1423f2f70* slots[1];
};

struct PoolSlot_1423f2f70 {
    uint8_t unk00[0x90];
    uint32_t* counter;
};

struct Node_1423f2f70 {
    uint8_t unk00[0x28];
    void* payload;
};

extern "C" {
    void* FUN_142141880(void* object, uint32_t size);
    void FUN_142141140(void* object);
}

void FUN_1423f2f70(Node_1423f2f70* node, uint32_t index)
{
    int64_t address = (int64_t)node;
    PageHeader_1423f2f70* page = (PageHeader_1423f2f70*)(address & 0xFFFFFFFFFFFFF000LL);
    int64_t offset = address - (int64_t)page - 0x38;
    int64_t slotIndex = offset / 0x38;
    PoolSlot_1423f2f70* slot = page->table->slots[(uint32_t)slotIndex];

    if (slot->counter != 0)
        *(uint32_t*)((uint8_t*)slot->counter + 0x13C) = index;

    uint8_t* block = (uint8_t*)FUN_142141880(node, 0x400);
    block[0xA0] |= 1;

    if (node->payload == 0)
        FUN_142141140(node);
}
}   // namespace f4m_1423f2f70
