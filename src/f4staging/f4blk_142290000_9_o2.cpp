// src/f4staging/f4blk_142290000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142299130
namespace f4m_142299130 {
struct Object;

struct Object
{
    uint8_t pad0[0xfc];
    unsigned long Flags;
};

void* FUN_1421e6400(Object*);
void FUN_1421e9d40(Object*, double);
void FUN_1423f2a90(void*);

void FUN_142299130(Object* apArg1, double apArg2)
{
    apArg1->Flags |= 0x2000;
    void* temp1 = FUN_1421e6400(apArg1);
    FUN_1423f2a90(temp1);
    FUN_1421e9d40(apArg1, apArg2);
}
}   // namespace f4m_142299130

// @f4 0x142299180
namespace f4m_142299180 {
namespace Scaleform {
class RefCountVImpl;
namespace GFx {
class TextField;
}
}
namespace Scaleform {
namespace GFx {
class TextField {
public:
    void SetSelectable(bool v);
};
}
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};
}

uint8_t * FUN_1422927a0(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x142299180
void Scaleform::GFx::TextField::SetSelectable(bool v)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    struct { int64_t v; } w_v2;
    int64_t home_8;

    w_v2.v = *(int64_t *)(*(int64_t *)(self + 0xe0) + 0xd8);
    if (w_v2.v != 0) {
        ((Scaleform::RefCountVImpl *)(w_v2.v))->AddRef();
    }
    if (v) {
        v1 = FUN_1422927a0(self,(uint8_t *)&home_8);
        if (*(int64_t *)v1 != 0) {
            ((Scaleform::RefCountVImpl *)(*(int64_t *)v1))->AddRef();
        }
        if (w_v2.v != 0) {
            ((Scaleform::RefCountVImpl *)(w_v2.v))->Release();
        }
        w_v2.v = *(int64_t *)v1;
        if (home_8 != 0) {
            ((Scaleform::RefCountVImpl *)(home_8))->Release();
        }
        *(uint16_t *)(w_v2.v + 0xa0) = *(uint16_t *)(w_v2.v + 0xa0) | 2;
    }
    else {
        if (w_v2.v == 0) {
            return;
        }
        *(uint16_t *)(w_v2.v + 0xa0) = *(uint16_t *)(w_v2.v + 0xa0) & 0xfffd;
    }
    ((Scaleform::RefCountVImpl *)(w_v2.v))->Release();
    return;
}
}   // namespace f4m_142299180

// @f4 0x142299230
namespace f4m_142299230 {
struct EditorKitPtr {
    void* ptr;
    ~EditorKitPtr() throw() {
        if (ptr) {
            void FUN_14210ec90(void*);
            FUN_14210ec90(ptr);
        }
    }
};

struct TextDocView {
    uint8_t pad0[0x10];
    void* text;
    uint8_t pad18[0xc0];
    void* editorKit;
};

struct TextField {
    uint8_t pad0[0xe0];
    TextDocView* docView;

    EditorKitPtr FUN_1422927a0();
    void FUN_142299230(int64_t beginIndex, int64_t endIndex);
};

void FUN_14210ec90(void*);
void* FUN_1421e6400(TextField*);
uint64_t FUN_14227c8d0(void*);
void FUN_1423f13c0(void*, uint64_t, uint64_t);
void FUN_1423f2a90(void*);

void TextField::FUN_142299230(int64_t beginIndex, int64_t endIndex)
{
    if (!docView->editorKit) {
        FUN_1422927a0();
    }
    if (docView->editorKit) {
        if (beginIndex < 0) {
            beginIndex = 0;
        }
        if (endIndex < 0) {
            endIndex = 0;
        }
        int64_t len = (int64_t)FUN_14227c8d0(docView->text);
        FUN_1423f13c0(
            docView->editorKit,
            (uint64_t)(len < beginIndex ? len : beginIndex),
            (uint64_t)(len < endIndex ? len : endIndex));
        FUN_1423f2a90(FUN_1421e6400(this));
    }
}
}   // namespace f4m_142299230

// @f4 0x142299310
namespace f4m_142299310 {
extern uint64_t FUN_1421e6400(uint64_t);
extern void FUN_1423f2a90(uint64_t);

void FUN_142299310(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;
  uint32_t value2;

  *(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x118) =
       (((uint32_t)*(uint8_t *)(*(int64_t *)(argument1 + 0xe0) + 300)) << 0x18) | argument2 & 0xffffff;
  if (*(uint8_t **)(argument1 + 0x118) != (uint8_t *)0x0) {
    value2 = *(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x118) & 0xffffff;
    **(uint8_t **)(argument1 + 0x118) = (char)value2;
    *(char *)(*(int64_t *)(argument1 + 0x118) + 1) = (char)(value2 >> 8);
    *(char *)(*(int64_t *)(argument1 + 0x118) + 2) = (char)(value2 >> 0x10);
  }
  value1 = FUN_1421e6400((uint64_t)(argument1));
  FUN_1423f2a90((uint64_t)(value1));
  return;
}
}   // namespace f4m_142299310

// @f4 0x1422997a0
namespace f4m_1422997a0 {
namespace Scaleform { namespace GFx {

class InteractiveObject
{
public:
    virtual void v0();
    bool IsInPlayList() const;
    void AddToOptimizedPlayList();
    void FUN_1422040a0();       // add to play list

    char pad08[0xb8 - 0x08];
    uint32_t Flags;             // 0xb8

    bool IsAdvanceDisabled() const { return (Flags >> 21) & 1; }
    bool IsUnloaded() const { return (Flags >> 22) & 1; }
};

class TextField : public InteractiveObject
{
public:
    virtual void SetStateChangeFlags(unsigned char flags);
    virtual int CheckAdvanceStatus(bool playingNow);

    char padbc[0xfc - 0xbc - 4];
    uint32_t TextFlags;         // 0xfc
};

// src: PC_PDB_2019 0x1422997a0
void TextField::SetStateChangeFlags(unsigned char flags)
{
    Flags &= 0xfff0ffff;
    TextFlags |= 0x4000;
    Flags |= ((flags & 0xf) | 0x10) << 16;
    if (!IsInPlayList())
        FUN_1422040a0();
    int status = TextField::CheckAdvanceStatus(IsAdvanceDisabled() && !IsUnloaded() ? true : false);
    switch (status)
    {
    case -1:
        Flags |= 0x400000;
        break;
    case 1:
        AddToOptimizedPlayList();
        break;
    }
}

} }
}   // namespace f4m_1422997a0

// @f4 0x142299a10
namespace f4m_142299a10 {
struct Outer_142297c60;

struct Object_142299a10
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
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    void* unkE0;
};

bool FUN_1422982d0(void* arg);
void* FUN_1421e6400(Outer_142297c60*);
void* FUN_1423f2a90(void*);

void FUN_142299a10(Object_142299a10* object)
{
    void* child = object->unkE0;
    if (child != 0 && FUN_1422982d0(child))
        FUN_1423f2a90(FUN_1421e6400((Outer_142297c60*)object));
}
}   // namespace f4m_142299a10
