// src/f4staging/f4blk_140bf0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x140bfa030
namespace f4m_140bfa030 {
struct Inner_140bfa030 {
    uint64_t unk0[5];
    uint64_t f28;
};

struct Self_140bfa030 {
    Inner_140bfa030** f00;
    char** f08;
    void* f10;
    void* f18;
    uint64_t f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
};

void FUN_140bfce20(void* obj, void** args);

uint32_t FUN_140bfa030(Self_140bfa030* self, void* arg2) {
    uint32_t res = 1;
    void* tmp = arg2;
    if ((*self->f00)->f28 != 0) {
        void* args[11];
        args[0] = &tmp;
        args[1] = self->f10;
        args[2] = self->f18;
        args[3] = &arg2;
        args[4] = &self->f20;
        args[5] = self->f28;
        args[6] = self->f30;
        args[7] = self->f38;
        args[8] = self->f40;
        args[9] = self->f48;
        args[10] = &res;
        FUN_140bfce20(*self->f08 + 0x158, args);
    }
    return res;
}
}   // namespace f4m_140bfa030

// @f4 0x140bfa110
namespace f4m_140bfa110 {
class TESForm;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct WorkshopRecipeEntry
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    uint64_t uiField20;
    uint64_t uiField28;
    uint64_t uiField30;
    uint64_t uiField38;
    uint32_t uiField40;
    uint16_t usField44;
    uint16_t usField46;
};

struct WorkshopAddFormLambda
{
    BSContainer::ForEachResult FUN_140bf9380(TESForm* apForm, uint16_t ausField44, uint32_t auiField46, uint32_t auiField40, bool abFlag) const;
};

bool FUN_1401f6540(TESForm* apForm);

struct WorkshopWireArtVisitor
{
    const WorkshopAddFormLambda& rAddLambda;
    WorkshopRecipeEntry*& rpEntry;
    bool& rbFlag;
    uint16_t& rusCount;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140bfa110
BSContainer::ForEachResult WorkshopWireArtVisitor::operator()(TESForm* apForm) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (FUN_1401f6540(apForm))
    {
        eResult = BSContainer::kStop;
        rAddLambda.FUN_140bf9380(
            apForm,
            rpEntry->usField44,
            rpEntry->usField46,
            rpEntry->uiField40,
            rbFlag);
        ++rusCount;
    }
    return eResult;
}
}   // namespace f4m_140bfa110

// @f4 0x140bfa1d0
namespace f4m_140bfa1d0 {
typedef uint64_t code_t(...);


extern "C" void FUN_140bf9380(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

uint64_t FUN_140bfa1d0(uint64_t *a1,void *a2)
{
  uint16_t u1;
  {
  int64_t l2;
  char c3;
  
  c3 = (char)((**(code_t **)(*(int64_t *)((int64_t)a2 + 0x70) + 8)) ((int64_t)a2 + 0x70,**(uint64_t **)*a1,0));
  if ((c3 & c3) != '\0') {
    u1 = *(uint16_t *)a1[4];
    *(uint16_t *)a1[4] = u1 + 1;
    l2 = *(int64_t *)(*(int64_t *)(a1[2] + 0x10) + (uint64_t)*(uint32_t *)a1[3] * 8);
    FUN_140bf9380((void *)a1[1],a2,*(uint16_t *)(l2 + 0x44),u1,*(uint32_t *)(l2 + 0x40) ,*(uint8_t *)a1[5]);
    *(uint8_t *)a1[6] = 1;
    return 0;
  }
  }
  return 1;
}
}   // namespace f4m_140bfa1d0

// @f4 0x140bfa500
namespace f4m_140bfa500 {
struct Inner_140bfa030 {
    uint64_t unk0[5];
    uint64_t f28;
};

struct Self_140bfa030 {
    Inner_140bfa030** f00;
    char** f08;
    void* f10;
    void* f18;
    uint64_t f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
};

void FUN_140bfcb40(void* obj, void** args);

uint32_t FUN_140bfa500(Self_140bfa030* self, void* arg2) {
    uint32_t res = 1;
    void* tmp = arg2;
    if ((*self->f00)->f28 != 0) {
        void* args[11];
        args[0] = &tmp;
        args[1] = self->f10;
        args[2] = self->f18;
        args[3] = &arg2;
        args[4] = &self->f20;
        args[5] = self->f28;
        args[6] = self->f30;
        args[7] = self->f38;
        args[8] = self->f40;
        args[9] = self->f48;
        args[10] = &res;
        FUN_140bfcb40(*self->f08 + 0x158, args);
    }
    return res;
}
}   // namespace f4m_140bfa500

// @f4 0x140bfa5e0
namespace f4m_140bfa5e0 {
// src: PC_PDB_2019 (class name)
class BGSArtObject : public TESForm
{
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct WorkshopRecipeEntry
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    uint64_t uiField20;
    uint64_t uiField28;
    uint64_t uiField30;
    uint64_t uiField38;
    uint32_t uiField40;
    uint16_t usField44;
    uint16_t usField46;
};

struct WorkshopAddFormLambda
{
    BSContainer::ForEachResult FUN_140bf9460(TESForm* apForm, uint16_t ausField44, uint16_t ausField46, uint32_t auiField40, bool abFlag) const;
};

namespace Workshop
{
    bool GetIsWireArt(BGSArtObject* apArt);
}

struct WorkshopWireArtVisitor_140bfa5e0
{
    const WorkshopAddFormLambda& rAddLambda;
    WorkshopRecipeEntry*& rpEntry;
    bool& rbFlag;
    uint16_t& rusCount;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140bfa5e0
BSContainer::ForEachResult WorkshopWireArtVisitor_140bfa5e0::operator()(TESForm* apForm) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (Workshop::GetIsWireArt(static_cast<BGSArtObject*>(apForm)))
    {
        eResult = BSContainer::kStop;
        rAddLambda.FUN_140bf9460(
            apForm,
            rpEntry->usField44,
            rpEntry->usField46,
            rpEntry->uiField40,
            rbFlag);
        ++rusCount;
    }
    return eResult;
}
}   // namespace f4m_140bfa5e0

// @f4 0x140bfa6a0
namespace f4m_140bfa6a0 {
typedef uint64_t code_t(...);


extern "C" void FUN_140bf9460(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

uint64_t FUN_140bfa6a0(uint64_t *a1,void *a2)
{
  uint16_t u1;
  {
  int64_t l2;
  char c3;
  
  c3 = (char)((**(code_t **)(*(int64_t *)((int64_t)a2 + 0x70) + 8)) ((int64_t)a2 + 0x70,**(uint64_t **)*a1,0));
  if ((c3 & c3) != '\0') {
    u1 = *(uint16_t *)a1[4];
    *(uint16_t *)a1[4] = u1 + 1;
    l2 = *(int64_t *)(*(int64_t *)(a1[2] + 0x10) + (uint64_t)*(uint32_t *)a1[3] * 8);
    FUN_140bf9460((void *)a1[1],a2,*(uint16_t *)(l2 + 0x44),u1,*(uint32_t *)(l2 + 0x40) ,*(uint8_t *)a1[5]);
    *(uint8_t *)a1[6] = 1;
    return 0;
  }
  }
  return 1;
}
}   // namespace f4m_140bfa6a0

// @f4 0x140bfa9d0
namespace f4m_140bfa9d0 {
// src: reasoned name unknown; kept as the placeholder.

// The filter the visitor asks first.
class Filter140bfa9d0 {
public:
    virtual void V00();
    virtual bool Accept(void* apItem, int aiMode);
};

struct Owner140bfa9d0 {
    uint8_t unk00[0x70];
    Filter140bfa9d0 Filter;
};

// One node: its id and two indices.
struct Node140bfa9d0 {
    uint8_t unk00[0x40];
    uint32_t uiID;
    uint16_t usFirst;
    uint16_t usSecond;
};

struct Graph140bfa9d0 {
    uint8_t unk00[0x10];
    Node140bfa9d0** ppNodes;
    uint8_t unk18[0x40 - 0x18];
    uint32_t uiID;
};

struct Builder140bfa9d0;

void FUN_140bf9380(Builder140bfa9d0* apBuilder, void* apTarget, uint16_t ausFirst, uint16_t ausSecond, uint32_t auiID,
                   uint8_t aucKind);

// The captured state of the visitor (all by reference).
struct Visitor140bfa9d0 {
    Owner140bfa9d0** ppOwner;
    const bool* pbUseNode;
    Builder140bfa9d0* pBuilder;
    void** ppTarget;
    Graph140bfa9d0** ppGraph;
    const uint32_t* puiNode;
    const uint8_t* pucKind;
    uint16_t* pusCounter;
    const uint16_t* pusFirst;
    bool* pbAdded;
    uint32_t* puiResult;

    uint32_t FUN_140bfa9d0(void* apItem) const;
};

// Adds an accepted item, either from the current node or as the next numbered entry.
uint32_t Visitor140bfa9d0::FUN_140bfa9d0(void* apItem) const
{
    if ((*ppOwner)->Filter.Accept(apItem, 0)) {
        if (*pbUseNode) {
            Node140bfa9d0* pNode = (*ppGraph)->ppNodes[*puiNode];
            FUN_140bf9380(pBuilder, *ppTarget, pNode->usFirst, pNode->usSecond, pNode->uiID, *pucKind);
            ++*pusCounter;
        } else {
            FUN_140bf9380(pBuilder, *ppTarget, *pusFirst, (*pusCounter)++, (*ppGraph)->uiID, *pucKind);
        }
        *pbAdded = true;
        *puiResult = 0;
    }
    return *puiResult;
}
}   // namespace f4m_140bfa9d0

// @f4 0x140bfaaf0
namespace f4m_140bfaaf0 {
// addr: 0x140bfaaf0
// src: public PC_PDB_2019 0x140bfaaf0

struct PartVisitor_140bfaaf0
{
    void **partObj;
    void *a;
    int *eresult;
    void *b;
    void **apForm;
    void *c;
    void *d;
    void *e;
    void *f;
};

struct FormVisitor_140bfaaf0
{
    char **owner;
    void *a;
    void *b;
    void *c;
    void *d;
    void *e;
    void *f;
};

void FUN_140bfcc80(char *list, PartVisitor_140bfaaf0 *visitor);

int FUN_140bfaaf0(FormVisitor_140bfaaf0 *self, void *apForm)
{
    void *partObj = apForm;
    int eresult = 1;
    PartVisitor_140bfaaf0 visitor;
    visitor.partObj = &partObj;
    visitor.a = self->a;
    visitor.eresult = &eresult;
    visitor.b = self->b;
    visitor.apForm = &apForm;
    visitor.c = self->c;
    visitor.d = self->d;
    visitor.e = self->e;
    visitor.f = self->f;
    FUN_140bfcc80(*self->owner + 0x78, &visitor);
    return eresult;
}
}   // namespace f4m_140bfaaf0

// @f4 0x140bfabe0
namespace f4m_140bfabe0 {
extern void FUN_140bf9460(
    void* functor,
    void* target,
    uint16_t categoryIndex,
    uint16_t itemIndex,
    uint32_t formId,
    bool flag);

struct KeywordForm {
    virtual void Unused0();
    virtual bool HasKeyword(void* keyword, void* extra) const;
};

struct WorkshopObject {
    uint8_t pad0[0x70];
    KeywordForm keywordForm;
};

struct WorkshopNode {
    uint8_t pad0[0x10];
    WorkshopNode** children;
    uint8_t pad18[0x28];
    uint32_t formId;
    uint16_t categoryIndex;
    uint16_t itemIndex;
};

struct WorkshopKeywordVisitor {
    WorkshopObject** objectPtr;
    bool* useChildNode;
    void* addItemFunctor;
    void** targetPtr;
    WorkshopNode** nodePtr;
    uint32_t* childIndex;
    bool* extraFlag;
    uint16_t* itemCounter;
    uint16_t* fallbackCategory;
    bool* matched;
    uint32_t* result;

    // src: PC_PDB_2019 0x140bfabe0
    uint32_t FUN_140bfabe0(void* pkeyword) const;
};

uint32_t WorkshopKeywordVisitor::FUN_140bfabe0(void* pkeyword) const {
    if ((*objectPtr)->keywordForm.HasKeyword(pkeyword, nullptr)) {
        if (*useChildNode) {
            WorkshopNode* child = (*nodePtr)->children[*childIndex];
            FUN_140bf9460(
                addItemFunctor,
                *targetPtr,
                child->categoryIndex,
                child->itemIndex,
                child->formId,
                *extraFlag);
            ++(*itemCounter);
        } else {
            uint16_t index = (*itemCounter)++;
            FUN_140bf9460(
                addItemFunctor,
                *targetPtr,
                *fallbackCategory,
                index,
                (*nodePtr)->formId,
                *extraFlag);
        }
        *matched = true;
        *result = 0;
    }
    return *result;
}
}   // namespace f4m_140bfabe0

// @f4 0x140bfad00
namespace f4m_140bfad00 {
struct Target_FUN_140bfad00 {
    void* field00;
};

struct Holder_FUN_140bfad00 {
    Target_FUN_140bfad00** owner;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

struct Args_FUN_140bfad00 {
    void* slot0;
    void* field08;
    void* slot2;
    void* field10;
    void* slot4;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

void FUN_140bfcd50(void* target, Args_FUN_140bfad00* args) throw();

uint32_t FUN_140bfad00(Holder_FUN_140bfad00* self, void* arg)
{
    uint32_t result = 1;
    void* copy = arg;
    Args_FUN_140bfad00 args;
    args.slot0 = &copy;
    args.field08 = self->field08;
    args.slot2 = &result;
    args.field10 = self->field10;
    args.slot4 = &arg;
    args.field18 = self->field18;
    args.field20 = self->field20;
    args.field28 = self->field28;
    args.field30 = self->field30;
    FUN_140bfcd50((char*)*self->owner + 0x78, &args);
    return result;
}
}   // namespace f4m_140bfad00

// @f4 0x140bfade0
namespace f4m_140bfade0 {
struct Sub {
    virtual void f0();
    virtual bool f1(void* a, int b);
};

struct Holder {
    uint8_t pad[0x70];
    Sub sub;
};

struct Item {
    uint8_t pad0[0x40];
    uint32_t value;
    uint16_t id;
};

struct ItemList {
    uint8_t pad0[0x10];
    Item** items;
};

struct Closure {
    Holder** holder;
    uint8_t* flag;
    uint32_t* outValue;
    void* target;
    void** argPtr;
    ItemList** list;
    uint32_t* index;
    uint16_t* counter;
    uint8_t* extra;
};

extern "C" void FUN_140bf9380(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

int FUN_140bfade0(Closure* self, void* a)
{
    Holder* h = *self->holder;
    if (h->sub.f1(a, 0))
    {
        *self->flag = 1;
        *self->outValue = 0;
        uint16_t old = *self->counter;
        *self->counter = (uint16_t)(old + 1);
        Item* item = (*self->list)->items[*self->index];
        FUN_140bf9380(self->target, *self->argPtr, item->id, old, item->value, *self->extra);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140bfade0

// @f4 0x140bfaed0
namespace f4m_140bfaed0 {
typedef uint8_t (*VirtFn)(void*, void*, int);

struct VTable {
    void* slot0;
    VirtFn slot1;
};

struct Sub {
    VTable* vt;
};

struct Obj {
    uint8_t pad0[0x70];
    Sub sub;
};

struct Elem {
    uint8_t pad0[0x40];
    uint32_t value;
    uint16_t small;
};

struct ElemList {
    uint8_t pad0[0x10];
    Elem** items;
};

struct Context {
    Obj** obj;
    uint8_t* flag;
    uint32_t* index0;
    void* arg18;
    void** arg20;
    ElemList** lists;
    uint32_t* index;
    uint16_t* counter;
    uint8_t* extra;
};

void FUN_140bf9460(void*, void*, uint16_t, uint16_t, uint32_t, uint8_t);

int FUN_140bfaed0(Context* ctx, void* unused)
{
    Sub* sub = &(*ctx->obj)->sub;
    if (sub->vt->slot1(sub, unused, 0))
    {
        *ctx->flag = 1;
        *ctx->index0 = 0;
        uint16_t old = *ctx->counter;
        *ctx->counter = (uint16_t)(old + 1);
        Elem* elem = (*ctx->lists)->items[*ctx->index];
        FUN_140bf9460(ctx->arg18, *ctx->arg20, elem->small, old, elem->value, *ctx->extra);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140bfaed0

// @f4 0x140bfaf80
namespace f4m_140bfaf80 {
struct Object;

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Allocates and constructs an object, stores it through the output pointer (null on failure) and returns the pointer.
Object** FUN_140bfaf80(void* first, Object** result, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* object = 0;
    if (memory)
        object = FUN_1420f1890(memory, first, second);
    *result = object;
    return result;
}
}   // namespace f4m_140bfaf80
