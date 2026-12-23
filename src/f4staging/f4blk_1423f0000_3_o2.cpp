// src/f4staging/f4blk_1423f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423f3000
namespace f4m_1423f3000 {
extern void FUN_1423f3010(void* context, unsigned int value);
void FUN_1423f3000(void* context, const unsigned int* value)
{
    FUN_1423f3010(context, *value);
}
}   // namespace f4m_1423f3000

// @f4 0x1423f3010
namespace f4m_1423f3010 {
extern void FUN_142141140(uint64_t);
extern uint64_t FUN_142141880(uint64_t, uint64_t);

void FUN_1423f3010(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x138) = argument2;
  }
  value1 = FUN_142141880((uint64_t)(argument1), (uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    FUN_142141140((uint64_t)(argument1));
    return;
  }
  return;
}
}   // namespace f4m_1423f3010

// @f4 0x1423f30a0
namespace f4m_1423f30a0 {
extern "C" void FUN_14228dd60(void* self, void* a, uint32_t b);
extern "C" void* FUN_142141880(void* self, uint32_t flags);
extern "C" void FUN_142141140(void* self);

struct Cls_1423f30a0 {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" void FUN_1423f30a0(Cls_1423f30a0* self, void* a)
{
    uint64_t r9 = reinterpret_cast<uint64_t>(self) & 0xfffffffffffff000ULL;
    uint64_t r8 = reinterpret_cast<uint64_t>(self) - r9 - 0x38;
    int64_t idx = static_cast<int64_t>(r8) / 0x38;
    uint32_t ecx = static_cast<uint32_t>(idx);
    uint8_t* table = *reinterpret_cast<uint8_t**>(r9 + 0x20);
    void* entry = *reinterpret_cast<void**>(table + static_cast<uint64_t>(ecx) * 8 + 0x28);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x90);
    if (target != nullptr) {
        FUN_14228dd60(target, a, 1);
    }
    uint8_t* obj = static_cast<uint8_t*>(FUN_142141880(self, 0x400));
    obj[0xa0] |= 1;
    if (self->unk28 == nullptr) {
        FUN_142141140(self);
    }
}
}   // namespace f4m_1423f30a0

// @f4 0x1423f3ba0
namespace f4m_1423f3ba0 {
struct Target_1423f3ba0
{
    char pad00[0xa0];
    uint8_t flags;                      // 0xa0
};

struct Slot_1423f3ba0
{
    char pad00[0x90];
    void* handler;                      // 0x90
};

struct Owner_1423f3ba0
{
    char pad00[0x28];
    Slot_1423f3ba0* slots[1];           // 0x28
};

struct PageHeader_1423f3ba0
{
    char pad00[0x20];
    Owner_1423f3ba0* owner;             // 0x20
};

struct Text_1423f3ba0
{
    uint64_t bits;                      // 0x00, low 2 bits are flags
};

class Object_1423f3ba0
{
public:
    void FUN_1423f3ba0(Text_1423f3ba0* text, void* arg);

    char pad00[0x28];
    void* field28;                      // 0x28
    char pad30[8];
};

void* FUN_142124f30(Text_1423f3ba0* text);
void FUN_14228c8c0(void* handler, void* text, void* a, void* b, void* c, void* d, void* e, void* f);
Target_1423f3ba0* FUN_142141880(Object_1423f3ba0* self, uint32_t value);
void FUN_142141140(Object_1423f3ba0* self);

void Object_1423f3ba0::FUN_1423f3ba0(Text_1423f3ba0* text, void* arg)
{
    PageHeader_1423f3ba0* page = (PageHeader_1423f3ba0*)((uintptr_t)this & ~(uintptr_t)0xfff);
    int64_t offset = (char*)this - (char*)page - 0x38;
    uint32_t index = (uint32_t)(offset / 0x38);
    void* handler = page->owner->slots[index]->handler;
    if (handler)
    {
        char* data = (char*)(text->bits & ~(uint64_t)3);
        FUN_14228c8c0(handler, data + 0xc, FUN_142124f30(text), 0, arg, 0, 0, 0);
    }
    FUN_142141880(this, 0x400)->flags |= 1;
    if (!field28)
        FUN_142141140(this);
}
}   // namespace f4m_1423f3ba0

// @f4 0x1423f3c80
namespace f4m_1423f3c80 {
void FUN_14228c8c0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142141880(uint64_t, uint64_t);
void FUN_142141140(uint64_t);

void FUN_1423f3c80(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)

{
  int64_t value1;
  
  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    FUN_14228c8c0((uint64_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(0),(uint64_t)(argument4),(uint64_t)(0),(uint64_t)(0),(uint64_t)(0));
  }
  value1 = FUN_142141880((uint64_t)(argument1),(uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    FUN_142141140((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_1423f3c80

// @f4 0x1423f3d30
namespace f4m_1423f3d30 {
void FUN_14228c980(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142141880(uint64_t, uint64_t);
void FUN_142141140(uint64_t);

void FUN_1423f3d30(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)

{
  int64_t value1;
  
  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    FUN_14228c980((uint64_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(0),(uint64_t)(argument4),(uint64_t)(0),(uint64_t)(0),(uint64_t)(0));
  }
  value1 = FUN_142141880((uint64_t)(argument1),(uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    FUN_142141140((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_1423f3d30

// @f4 0x1423f3de0
namespace f4m_1423f3de0 {
struct Local8;
class Type_146577eb0;
struct Result0;
struct Object;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(Object*, unsigned int, void*);
};

struct Result0
{
	char pad00[0x98];
	unsigned __int64 u98;
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};

extern Type_146577eb0* DAT_146577eb0;
Result0* FUN_142141880(Object*, unsigned int);
unsigned __int64 FUN_1423e5e10(unsigned __int64, unsigned __int64);
void FUN_14210ec90(unsigned __int64);
void FUN_142141140(Object*);

void FUN_1423f3de0(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	Result0* r0 = FUN_142141880(apThis, 0x400);
	Type_146577eb0* v0 = DAT_146577eb0;
	kLocal8.u0 = 0x4a;
	unsigned __int64 r1 = v0->V14(apThis, 0xc0, &kLocal8);
	unsigned __int64 v1;
	if (r1)
	{
	unsigned __int64 r2 = FUN_1423e5e10(r1, auiArg1);
	v1 = r2;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 v2 = r0->u98;
	if (v2)
	{
	FUN_14210ec90(v2);
	}
	r0->u98 = v1;
	if (!apThis->u28)
	{
	FUN_142141140(apThis);
	}
}
}   // namespace f4m_1423f3de0

// @f4 0x1423f3e80
namespace f4m_1423f3e80 {
// Scaleform render tree, text setters. The tree keeps its entries in 4 KB pages and the
// snapshot of a page maps an entry slot to the data of the node that owns the entry.

namespace Scaleform
{
class MemoryHeap;

struct MemoryHeapVtbl
{
    unsigned char reserved00[0x78];                                          // destructor, arena, heap and allocation slots
    MemoryHeap* (*pGetAllocHeap)(MemoryHeap* pthis, const void* pallocated);  // 0x78
};

class MemoryHeap
{
public:
    MemoryHeapVtbl* pVtbl;               // 0x00
};

// src: reasoned
extern MemoryHeap* DAT_146577eb0;        // pGlobalHeap

namespace Render
{
namespace Text
{
class StyledText;
class TextAllocator;
class TextFormat;

class TextFormatPtr
{
public:
    TextFormat* operator->() const
    {
        return pObject;
    }

    TextFormat* pObject;
};

class TextFormat
{
public:
    TextFormat Merge(const TextFormat& other) const;

    enum
    {
        Present_LetterSpacing = 0x2,
    };

    void* pAllocator;                    // 0x00
    unsigned int RefCount;               // 0x08
    unsigned int reserved0C;             // 0x0C
    unsigned char TextSources[0x34];     // 0x10 font list, url, image tag, font handle, color
    __int16 LetterSpacing;               // 0x44
    unsigned __int16 FontSize;           // 0x46
    unsigned __int8 FormatFlags;         // 0x48
    unsigned __int8 reserved49;          // 0x49
    unsigned __int16 PresentMask;        // 0x4A
};

class DocView
{
public:
    void SetTextFormat(const TextFormat& fmt, unsigned __int64 startPos, unsigned __int64 endPos);

    unsigned char reserved00[0x10];      // reference counted base
    StyledText* pText;                   // 0x10
};

// Text::Allocator: the format store a styled text borrows
class TextAllocator
{
public:
    unsigned char reserved00[0x30];      // format stores and counters
    MemoryHeap* pHeap;                   // 0x30
};

class StyledText
{
public:
    void SetDefaultTextFormat(const TextFormat& fmt);

    MemoryHeap* GetHeap() const
    {
        if (!pTextAllocator)
            return DAT_146577eb0->pVtbl->pGetAllocHeap(DAT_146577eb0, this);
        return pTextAllocator->pHeap;
    }

    unsigned char reserved00[0x10];      // reference counted base
    TextAllocator* pTextAllocator;       // 0x10
    unsigned char reserved18[0x20];      // paragraph array and the default paragraph format
    TextFormatPtr pDefaultTextFormat;    // 0x38
};
}

namespace ContextImpl
{
class EntryData;
struct SnapshotPage;

struct PropagateNode
{
    PropagateNode* pPrev;                // 0x00
    PropagateNode* pNext;                // 0x08
};

class Entry
{
public:
    Entry* pPrev;                        // 0x00
    Entry* pNext;                        // 0x08
    EntryData* pNative;                  // 0x10
    void* pRenderer;                     // 0x18
    Entry* pParent;                      // 0x20
    PropagateNode PNode;                 // 0x28

protected:
    EntryData* getWritableData(unsigned int flags);
    void addToPropagateImpl();
};

struct EntryPageBase
{
    EntryPageBase* pPrev;                // 0x00
    EntryPageBase* pNext;                // 0x08
    unsigned int UseCount;               // 0x10
    unsigned int reserved14;             // 0x14
    void* pSnapshot;                     // 0x18
    SnapshotPage* pSnapshotPage;         // 0x20
    void* pDisplaySnapshotPage;          // 0x28
    void* pTempPage;                     // 0x30
};

struct SnapshotPage
{
    SnapshotPage* pPrev;                 // 0x00
    SnapshotPage* pNext;                 // 0x08
    void* pEntryPage;                    // 0x10
    SnapshotPage* pOlderSnapshotPage;    // 0x18
    SnapshotPage* pNewerSnapshotPage;    // 0x20
    EntryData* pData[72];                // 0x28
};

struct EntryPage : EntryPageBase
{
    Entry Entries[72];                   // 0x38
};
}

class TreeNode : public ContextImpl::Entry
{
};

class TreeText : public TreeNode
{
public:
    class NodeData
    {
    public:
        enum
        {
            TextFlags_RebuildLayout = 0x1,
        };

        unsigned char reserved00[0x90];  // transform, state bag, cxform and bounds of the node data
        Text::DocView* pDocView;         // 0x90
        void* pLayout;                   // 0x98
        unsigned __int8 TextFlags;       // 0xA0
    };

    void SetLetterSpacing(float letterSpacing, unsigned __int64 startPos, unsigned __int64 endPos);
};
}
}

extern "C" void FUN_14226e920(Scaleform::Render::Text::TextFormat* fmt, Scaleform::MemoryHeap* pheap);  // TextFormat::TextFormat
extern "C" void FUN_14226ea00(Scaleform::Render::Text::TextFormat* fmt);                                 // TextFormat::~TextFormat
// TextFormat::Merge, returning the merged format it wrote
extern "C" Scaleform::Render::Text::TextFormat* FUN_142270d30(Scaleform::Render::Text::TextFormat* pthis,
                                                             Scaleform::Render::Text::TextFormat* pmerged,
                                                             const Scaleform::Render::Text::TextFormat* pother);

// src: PC_PDB_2019 0x1423f3e80
void Scaleform::Render::TreeText::SetLetterSpacing(float letterSpacing, unsigned __int64 startPos, unsigned __int64 endPos)
{
    ContextImpl::EntryPage* ppage = (ContextImpl::EntryPage*)((uintptr_t)this & ~(uintptr_t)0xFFF);
    unsigned int index = (unsigned int)((ContextImpl::Entry*)this - ppage->Entries);
    NodeData* pnode = (NodeData*)ppage->pSnapshotPage->pData[index];

    if (pnode->pDocView)
    {
        Text::TextFormat fmt;
        FUN_14226e920(&fmt, pnode->pDocView->pText->GetHeap());

        fmt.PresentMask |= Text::TextFormat::Present_LetterSpacing;
        fmt.LetterSpacing = (__int16)(letterSpacing * 20.0f);
        pnode->pDocView->SetTextFormat(fmt, startPos, endPos);
        Text::DocView* pdocView = pnode->pDocView;
        Text::TextFormat result;
        pdocView->pText->SetDefaultTextFormat(
            *FUN_142270d30(pdocView->pText->pDefaultTextFormat.operator->(), &result, &fmt));

        FUN_14226ea00(&result);
        FUN_14226ea00(&fmt);
    }

    NodeData* pdata = (NodeData*)getWritableData(0x400);
    pdata->TextFlags |= NodeData::TextFlags_RebuildLayout;
    if (!PNode.pPrev)
        addToPropagateImpl();
}
}   // namespace f4m_1423f3e80

// @f4 0x1423f3fd0
namespace f4m_1423f3fd0 {
// src: RTTI / symbols in the executable
extern "C" void* FUN_142141880(void* self, uint32_t flags);
extern "C" void FUN_142141140(void* self);

void FUN_1423f3fd0(void* self, bool multiline)
{
    char* page = (char*)((uintptr_t)self & ~(uintptr_t)0xfff);
    int64_t off = (char*)self - page - 0x38;
    uint32_t idx = (uint32_t)(off / 56);
    void** table = *(void***)(page + 0x20);
    void* entry = *((void**)((char*)table + (uint64_t)idx * 8 + 0x28));
    void* data = *(void**)((char*)entry + 0x90);
    if (data) {
        if (multiline)
            *(uint8_t*)((char*)data + 0x148) |= 4;
        else
            *(uint8_t*)((char*)data + 0x148) &= ~4;
    }
    void* writable = FUN_142141880(self, 0x400);
    *(uint8_t*)((char*)writable + 0xa0) |= 1;
    if (*(void**)((char*)self + 0x28) == 0)
        FUN_142141140(self);
}
}   // namespace f4m_1423f3fd0
