// src/f4staging/f4blk_140b20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140b26070
namespace f4m_140b26070 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
namespace Workshop { unsigned int AdjustComponentCount(bool abFlag, unsigned int auiCount); }

class TESBoundObject;

struct ComponentEntry
{
    ComponentEntry(const ComponentEntry& arRhs) : pComponent(arRhs.pComponent), uiCount(arRhs.uiCount) {}
    TESBoundObject* pComponent;
    uint32_t uiCount;
};

class ScrapHeap;
struct ComponentArray
{
    ComponentEntry* begin() { return uiSize == 0 ? 0 : pData; }
    ComponentEntry* end() { return uiSize == 0 ? 0 : pData + uiSize; }
    ScrapHeap* pHeap;
    ComponentEntry* pData;      // +0x08
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;            // +0x18
};

struct InnerLambda
{
    TESBoundObject* const& rpObject;
    uint32_t& ruiRequired;
    uint32_t& ruiFound;
    void* const& rpOwner;
    BSContainer::ForEachResult FUN_140b26300(ComponentEntry aEntry) const;
};

struct OuterLambda
{
    const bool& rbFlag;
    ComponentArray& rArray;
    void* const& rpOwner;
    BSContainer::ForEachResult FUN_140b26070(TESBoundObject* apObject, uint32_t auiCount) const;
};

// Converts the requested count with the workshop rules, then lets the inner lambda consume components from the list
// until it reports that it is done.
// src: PC_PDB_2019 0x140b26070
BSContainer::ForEachResult OuterLambda::FUN_140b26070(TESBoundObject* apObject, uint32_t auiCount) const
{
    auiCount = Workshop::AdjustComponentCount(rbFlag, auiCount);
    uint32_t uiFound = 0;
    InnerLambda kInner = { apObject, auiCount, uiFound, rpOwner };
    for (ComponentEntry& rEntry : rArray)
        if (kInner.FUN_140b26300(rEntry) != BSContainer::kContinue)
            break;
    return BSContainer::kContinue;
}
}   // namespace f4m_140b26070

// @f4 0x140b26160
namespace f4m_140b26160 {
struct Obj_140b26160 { char pad[0x1a]; uint8_t type; char pad2[0x13d]; void* list; };
struct Item_140b26160 { void* key; uint32_t value; uint32_t pad; };
struct List_140b26160 {
    Item_140b26160* data; uint32_t cap; uint32_t pad; uint32_t size;
    Item_140b26160* begin() { return size == 0 ? 0 : data; }
    Item_140b26160* end() { return size == 0 ? 0 : data + size; }
};
struct Ctx_140b26160 { void* a; void* b; void** ref; };

int FUN_140b264c0(Ctx_140b26160* ctx, void* key, uint32_t value);

struct Owner_140b26160 {
    void* a; void* b;
    int FUN_140b26160(Obj_140b26160** ref);
};

int Owner_140b26160::FUN_140b26160(Obj_140b26160** ref)
{
    Obj_140b26160* obj = *ref;
    if (obj->type == 0x23) {
        List_140b26160* list = (List_140b26160*)obj->list;
        Ctx_140b26160 ctx;
        ctx.a = a;
        ctx.b = b;
        ctx.ref = (void**)ref;
        if (list) {
            Item_140b26160* it = list->begin();
            Item_140b26160* last = list->end();
            for (; it != last; ++it) {
                if (!FUN_140b264c0(&ctx, it->key, it->value))
                    break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b26160

// @f4 0x140b26220
namespace f4m_140b26220 {
struct Object_140b26220;
struct Object2_140b26220;
struct Object3_140b26220;

struct Object_140b26220
{
    Object2_140b26220* m0; // +0x0
    int m8; // +0x8
};

struct Object2_140b26220
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x7d];
    void* m98; // +0x98
};

struct Object3_140b26220
{
    void* m0; // +0x0
};

void FUN_1403fbb00(void*, void*, void*, int, __int64, __int64, __int64);

int FUN_140b26220(Object3_140b26220* apArg1, Object_140b26220* apArg2)
{
    void* tmp;
    void* value;
    if (apArg2->m0 != 0 && apArg2->m0->m1a == 8)
    {
        value = apArg2->m0->m98;
    }
    else
    {
        value = 0;
    }
    void* value4 = value;
    if (value == 0)
    {
        if (apArg2->m0 == 0)
        {
            return 1;
        }
        value4 = apArg2->m0;
    }
    void* value3 = apArg1->m0;
    tmp = 0;
    FUN_1403fbb00(value3, value4, &tmp, apArg2->m8, 0, 0, 0);
    return 1;
}
}   // namespace f4m_140b26220

// @f4 0x140b26300
namespace f4m_140b26300 {
template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;

  BSTTuple(const BSTTuple &other) : first(other.first), second(other.second) {}
  BSTTuple(const T1 &a, const T2 &b) : first(a), second(b) {}
};
namespace BGSTypedFormValuePair {
union SharedVal {
  unsigned int i;
  float f;
};
}
typedef BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> FormValueArray;
namespace BGSTypedFormValuePair {
unsigned int GetFormValue(FormValueArray *apPairs, const TESForm *apForm);
}

class TESObjectMISC : public TESForm {
public:
  unsigned char objectData[0x158 - sizeof(TESForm)];
  FormValueArray *pComponents;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

typedef BSTTuple<TESForm *, unsigned int> ComponentCount;
typedef BSTArray<ComponentCount, BSTArrayHeapAllocator> ComponentCounts;

static inline void PushComponentCount(ComponentCounts &counts, TESForm *key, unsigned int count) {
  BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&counts);
  const unsigned int index = counts.AddUninitialized(functor, counts.capacity, sizeof(ComponentCount));
  new (static_cast<ComponentCount *>(counts.data) + index) ComponentCount(key, count);
}

static __forceinline void AddComponentCount(ComponentCounts &counts, TESForm *const &key, unsigned int count) {
  const unsigned int notFound = static_cast<unsigned int>(-1);
  unsigned int index = notFound;
  for (unsigned int i = 0; i < counts.size && index == notFound; ++i) {
    const auto &entry = ComponentCount(static_cast<ComponentCount *>(counts.data)[i]);
    const size_t &pos = i;
    if (entry.first == key)
      index = static_cast<unsigned int>(pos);
  }
  if (index != notFound)
    static_cast<ComponentCount *>(counts.data)[index].second += count;
  else if (count)
    PushComponentCount(counts, key, count);
}

// The callback reads the component, limit, running count and excess array through four captures.
struct lambda_b1e4a6d1034bd4eb0ac0de06d3c5c3ac {
  TESForm *&component;
  const unsigned int &limit;
  unsigned int &used;
  ComponentCounts &excess;
  BSContainer::ForEachResult operator()(const BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> &Object) const;
};

// src: PC_PDB_2019 0x140b26300
BSContainer::ForEachResult lambda_b1e4a6d1034bd4eb0ac0de06d3c5c3ac::operator()(
    const BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> &Object) const {
  unsigned int extra = 0;
  TESForm *form = Object.first;
  if (form->cFormType == 0x23) {
    const unsigned int value = BGSTypedFormValuePair::GetFormValue(static_cast<TESObjectMISC *>(form)->pComponents, component);
    if (value) {
      const unsigned int need = Object.second.i * value;
      if (limit - used >= need) {
        used += need;
      } else {
        extra = used - limit + need;
        used = limit;
      }
    }
    AddComponentCount(excess, component, extra);
  } else if (form->cFormType == 8) {
    if (limit - used >= Object.second.i) {
      used += Object.second.i;
    } else {
      extra = used - limit + Object.second.i;
      used = limit;
    }
    AddComponentCount(excess, component, extra);
  }
  return BSContainer::kContinue;
}
}   // namespace f4m_140b26300

// @f4 0x140b264c0
namespace f4m_140b264c0 {
extern "C" const unsigned char DAT_142c4a948[];

struct TESForm;

struct ExaminePart {
    TESForm* pForm;
    uint32_t uiCount;
    uint32_t pad;
};

struct ExaminePartList {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct AllocatorFunctor {
    const void* vftable;
    void* pAllocator;
    AllocatorFunctor(void* pAlloc) : vftable(DAT_142c4a948), pAllocator(pAlloc) {}
};

struct ExaminePartContext {
    ExaminePartList** apCollected;
    ExaminePartList* pPartList;
    ExaminePart* pCurrentPart;

    int operator()(TESForm* apSourceComp, int aCount);
};

uint32_t FUN_141b10d80(BSTArrayBase* pArray, const AllocatorFunctor& functor, uint32_t count, uint32_t elemSize);

// src: PC_PDB_2019 0x140b264c0
int ExaminePartContext::operator()(TESForm* apSourceComp, int aCount)
{
    ExaminePartList* pCollected = *apCollected;
    if (pCollected != NULL) {
        uint32_t uiSize = pCollected->base.size;
        ExaminePart* pEnd = NULL;
        ExaminePart* pEntry = NULL;
        if (uiSize != 0) {
            pEntry = (ExaminePart*)pCollected->alloc.data;
            pEnd = pEntry + uiSize;
        }
        bool bSameForm = false;
        for (ExaminePart* pIter = pEntry; pIter != pEnd; ++pIter) {
            bSameForm = pIter->pForm == apSourceComp;
            if (bSameForm) {
                break;
            }
        }
        if (bSameForm) {
            return 1;
        }
    }

    int iCount = aCount * pCurrentPart->uiCount;
    ExaminePartList* pList = pPartList;
    uint32_t uiIndex = FUN_141b10d80(&pList->base, AllocatorFunctor(pList), pList->alloc.capacity, sizeof(ExaminePart));
    int iResult = 1;
    ExaminePart* pNewPart = (ExaminePart*)pList->alloc.data + uiIndex;
    if (pNewPart == NULL) {
        return iResult;
    }
    pNewPart->pForm = apSourceComp;
    pNewPart->uiCount = iCount;
    return iResult;
}
}   // namespace f4m_140b264c0

// @f4 0x140b26640
namespace f4m_140b26640 {
void FUN_140bec360(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b26640(char* p0, char* p1)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>((p1 + 0x8));
    char* v2 = *reinterpret_cast<char**>(p0);
    char* v3 = *reinterpret_cast<char**>(p1);
    FUN_140bec360(v2, v3, v1);
    return 1;
}
}   // namespace f4m_140b26640

// @f4 0x140b26680
namespace f4m_140b26680 {
struct Target;
void FUN_140beb060(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140b26680(Target** slot)
{
    FUN_140beb060(*slot);
    return 1;
}
}   // namespace f4m_140b26680

// @f4 0x140b26ba0
namespace f4m_140b26ba0 {
uint64_t FUN_140569070(uint32_t, uint32_t);

uint32_t FUN_140b26ba0(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2 + 0xc0);
    const uint64_t callResult1 = FUN_140569070(2, static_cast<uint32_t>(value1));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x460);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x440);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + ((static_cast<uint64_t>(value4) + static_cast<uint64_t>(value4)) * 8) + 0x8);
    if (!(callResult1 != value6)) {
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
        if (!((static_cast<uint8_t>((value7 >> 7)) & 1) != 0)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            *reinterpret_cast<uint64_t*>(value8) = arg2;
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140b26ba0

// @f4 0x140b26c30
namespace f4m_140b26c30 {
// src: PC_PDB_2019 0x140b26c30

extern int DAT_1438cce00;
extern char DAT_142c57b00;
extern char DAT_1438cc980[];

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* pointer, bool flag);
int FUN_1400431d0(void* buffer, uint64_t size, const char* format, ...);

struct Provider_140b26c30 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual const char* GetName(uint32_t flags) = 0;
    virtual void unk20() = 0;
    virtual float GetValue(uint32_t flags) = 0;
};

struct SelectionHolder_140b26c30 {
    void* selected;
};

struct Menu_140b26c30 {
    SelectionHolder_140b26c30* selectionHolder;
    Provider_140b26c30** providerHolder;
    void* propertyArray;
};

struct ComparedObject_140b26c30 {
    uint8_t unk00[0x10];
    uint32_t flags;
};

union PropertyValue_140b26c30 {
    uint32_t asUInt;
    int32_t asInt;
    float asFloat;
};

struct PropertyModInfo_140b26c30 {
    PropertyValue_140b26c30 value;
    uint32_t unk04;
    uint32_t flags;
};

struct BSStringT_140b26c30 {
    char* data;
    uint16_t length;
};

void FUN_140b2e990(void* tuple);
bool FUN_140044040(void* str, const void* text, uint64_t length);
const char* FUN_141b41fe0(const void* fixedString);
uint32_t FUN_140b304c0(void* array, const void* tuple);
void FUN_140b2f650(void* info);

struct LocalPropertyInfo_140b26c30 {
    uint8_t unk00[0x10];
    BSStringT_140b26c30 formatted;
    uint8_t unk20[0x4];
    float value;
};

struct Tuple_140b26c30 {
    BSStringT_140b26c30 name;
    LocalPropertyInfo_140b26c30 info;
};

struct FormatBuffer_140b26c30 {
    uint16_t prefix;
    char text[0x102];
};

int FUN_140b26c30(Menu_140b26c30* menu, ComparedObject_140b26c30* compared, PropertyModInfo_140b26c30* info)
{
    if (menu->selectionHolder->selected != 0 && compared != menu->selectionHolder->selected)
        return 1;
    if (compared == 0)
        return 1;
    uint8_t deletedFlag = compared->flags >> 7;
    if (deletedFlag & 1)
        return 1;
    if ((info->flags & 0xe000) == 0) {
        if (info->value.asUInt >= 0xffffffffu) {
            if (info->unk04 >= 0xffffffffu)
                return 1;
        }
    }

    Tuple_140b26c30 tuple;
    FUN_140b2e990(&tuple);

    const char* name = (*menu->providerHolder)->GetName(info->flags & 0x7ff);
    FUN_140044040(&tuple, name, 0);

    float base = (*menu->providerHolder)->GetValue(info->flags & 0x7ff);
    uint32_t type = (info->flags >> 13) & 7;
    if (type == 1) {
        tuple.info.value = base * info->value.asFloat;
    } else if (type == 0) {
        tuple.info.value = (float)info->value.asInt * base;
    } else if (type == 3) {
        FormatBuffer_140b26c30 buffer;
        buffer.prefix = 0;
        memset(buffer.text, 0, sizeof(buffer.text));
        const char* text = FUN_141b41fe0(info);
        FUN_1400431d0(&buffer, 0x104, &DAT_142c57b00, text);
        FUN_140044040(&tuple.info.formatted, &buffer, 0);
    } else {
        goto finish;
    }

    uint16_t nameLength = tuple.name.length;
    uint32_t length = (nameLength == 0xffff) ? (uint32_t)strlen(tuple.name.data) : (uint32_t)nameLength;
    if (length != 0)
        FUN_140b304c0(menu->propertyArray, &tuple);

finish:
    FUN_140b2f650(&tuple.info);

    char* allocated = tuple.name.data;
    if (allocated != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, allocated, false);
    }
    return 1;
}
}   // namespace f4m_140b26c30
