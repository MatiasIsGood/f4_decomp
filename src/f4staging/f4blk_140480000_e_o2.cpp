// src/f4staging/f4blk_140480000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>

// @f4 0x14048e020
namespace f4m_14048e020 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14048e020(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14048e020

// @f4 0x14048e070
namespace f4m_14048e070 {
struct Record
{
    void* vtable;
    uint32_t references;
    volatile uint32_t state;
};

struct RecordQueue;

struct RecordManager
{
    RecordQueue& DeferredQueue()
    {
        return *reinterpret_cast<RecordQueue*>(reinterpret_cast<char*>(this) + 0x100);
    }
};

extern RecordManager* DAT_1458cd0a0;
void FUN_14000e040(RecordQueue* queue, Record* record);

bool FUN_14048e070(Record* const& item)
{
    RecordManager* manager = DAT_1458cd0a0;
    Record* record = item;
    const uint32_t state = record->state & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(&manager->DeferredQueue(), record);
        (void)record->state;
    }
    return true;
}
}   // namespace f4m_14048e070

// @f4 0x14048e170
namespace f4m_14048e170 {
// src: the weather loader fills intermediate time-of-day slots in cloud alpha rows.
void BlendWeatherAlphaRows(float* row, uint32_t rows, uint32_t stride,
                           uint32_t destination, uint32_t first, uint32_t second) {
    for (uint32_t i = 0; i < rows; ++i, row += stride)
        row[destination] = (row[first] + row[second]) * 0.5f;
}
}   // namespace f4m_14048e170

// @f4 0x14048e270
#pragma push_macro("TESForm_14048e270")
#pragma push_macro("TESObjectSTAT_14048e270")
namespace f4m_14048e270 {
// addr: 0x14048e270
// src: public symbol name, PC_PDB_2019 0x14048e270
// BSTArray<TESObjectSTAT*,BSTArrayHeapAllocator>::ForEach<SkyStaticFunctors::InitSkyStaticFunctor>:
// resolves each stored form id to its static and flags it as a sky object.

#define TESForm_14048e270 TESForm
#define TESObjectSTAT_14048e270 TESObjectSTAT

class TESFile;

namespace BSContainer {
enum ForEachResult_14048e270 {
    Stop = 0,
    Continue = 1,
};
}

class TESForm_14048e270
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void SetAltered();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& arFormID, TESFile* apFile);
    static TESForm_14048e270* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectSTAT_14048e270 : public TESForm_14048e270
{
public:
    void SetIsSkyObject(bool abSky);
};

namespace SkyStaticFunctors {
struct InitSkyStaticFunctor_14048e270
{
    TESForm_14048e270* pOwner;

    __forceinline BSContainer::ForEachResult_14048e270 operator()(TESObjectSTAT_14048e270*& arpStatic) const
    {
        TESForm_14048e270* pForm = pOwner;
        unsigned int uiFormID = (unsigned int)(unsigned __int64)arpStatic;
        if (uiFormID && pForm)
        {
            TESForm_14048e270::AddCompileIndex(uiFormID, pForm->GetFile(-1));
            arpStatic = dynamic_cast<TESObjectSTAT_14048e270*>(TESForm_14048e270::GetFormByNumericID(uiFormID));
            if (!arpStatic)
            {
                pOwner->SetAltered();
                return BSContainer::Continue;
            }
        }
        arpStatic->SetIsSkyObject(true);
        return BSContainer::Continue;
    }
};
}

struct StaticArray_14048e270
{
    TESObjectSTAT_14048e270** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;

    class iterator_14048e270
    {
    public:
        explicit iterator_14048e270(TESObjectSTAT_14048e270** apCurrent = 0) : pCurrent(apCurrent) {}
        TESObjectSTAT_14048e270*& operator*() const { return *pCurrent; }
        iterator_14048e270& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator_14048e270& arOther) const { return pCurrent != arOther.pCurrent; }

    private:
        TESObjectSTAT_14048e270** pCurrent;
    };

    iterator_14048e270 begin()
    {
        if (!uiSize)
            return iterator_14048e270();
        return iterator_14048e270(pData);
    }

    iterator_14048e270 end()
    {
        return iterator_14048e270(!uiSize ? 0 : pData + uiSize);
    }

    BSContainer::ForEachResult_14048e270 FUN_14048e270(SkyStaticFunctors::InitSkyStaticFunctor_14048e270& arFunctor);
};

BSContainer::ForEachResult_14048e270 StaticArray_14048e270::FUN_14048e270(
    SkyStaticFunctors::InitSkyStaticFunctor_14048e270& arFunctor)
{
    for (iterator_14048e270 iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        if (arFunctor(*iter) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_14048e270
#pragma pop_macro("TESForm_14048e270")
#pragma pop_macro("TESObjectSTAT_14048e270")

// @f4 0x14048e350
namespace f4m_14048e350 {
struct Object;

struct Object
{
    uint8_t pad0[0x2b0];
    unsigned short m2b0; // +0x2b0
    uint8_t pad2b2[0x6];
    int m2b8; // +0x2b8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned short m18; // +0x18
};

unsigned char FUN_1401317f0(Object*, void*, int);
void* FUN_14048bf70(void*, void*);
void* FUN_141b47f50(void*, void*, int);
void* FUN_141b47fb0(void*);

int FUN_14048e350(Object* apArg1, void* apArg2, int apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg1->m2b8;
    FUN_141b47f50(&tmp, apArg2, apArg3);
    int value2 = apArg1->m2b0;
    int value3 = apArg1->m2b8;
    tmp.m10 = tmp.m0;
    tmp.m18 = value2;
    unsigned char result2 = FUN_1401317f0(apArg1, tmp.m0, value3);
    void* value8 = apArg2;
    if (result2 != 0 && apArg3 != 0)
    {
        void* cur = apArg2;
        unsigned __int64 cur2 = (unsigned int)apArg3;
        do
        {
            FUN_14048bf70(cur, &tmp);
            cur = (uint8_t*)cur + 0x10;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value8 = cur;
    }
    FUN_141b47fb0(&tmp);
    return result2;
}
}   // namespace f4m_14048e350

// @f4 0x14048e5b0
namespace f4m_14048e5b0 {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870

class BGSMaterialSwap;

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray_1402d7870 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator_1402d7870
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor_1402d7870
{
    uint8_t unk00;
};

uint32_t FUN_14048e5b0(MaterialSwapArray_1402d7870& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor_1402d7870& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator_1402d7870 it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace f4m_14048e5b0

// @f4 0x14048e690
namespace f4m_14048e690 {
// Copies count packed 32-bit values into rows of width values, stepping stride values between row starts.
void FUN_14048e690(const uint32_t* source, uint32_t count, uint32_t* destination, uint32_t width, uint32_t stride)
{
    const uint32_t* end = source + count;
    while (source != end)
    {
        uint32_t* row = destination;
        for (uint32_t x = 0; x < width; ++x)
            row[x] = *source++;
        destination += stride;
    }
}
}   // namespace f4m_14048e690

// @f4 0x14048e6e0
namespace f4m_14048e6e0 {
// src: the weather loader expands compact cloud alpha rows to their in-memory stride.
void ExpandWeatherAlphaRows(const float* source, uint32_t count, float* row,
                            uint32_t width, uint32_t stride) {
    const float* end = source + count;
    while (source != end) {
        for (uint32_t i = 0; i < width; ++i)
            row[i] = *source++;
        row += stride;
    }
}
}   // namespace f4m_14048e6e0

// @f4 0x14048e7e0
namespace f4m_14048e7e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14048e7e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14048e7e0

// @f4 0x14048e840
namespace f4m_14048e840 {
class TESForm;
class TESWeather;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWeather, 57>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(57, this);
}
}   // namespace f4m_14048e840

// @f4 0x14048e8b0
namespace f4m_14048e8b0 {
struct Str_14048e8b0
{
    void* p;
    Str_14048e8b0() throw();
};

struct Obj_14048e8b0
{
    Str_14048e8b0 names[4];
    uint32_t ints[4];
    void* a[4];
    void* b[4];

    Obj_14048e8b0() throw();
};

Str_14048e8b0* FUN_141b41ca0(Str_14048e8b0* s) throw();

Str_14048e8b0::Str_14048e8b0() throw() { FUN_141b41ca0(this); }

Obj_14048e8b0* FUN_14048e8b0(Obj_14048e8b0* self)
{
    Str_14048e8b0* n = self->names;
    int i = 3;
    do { FUN_141b41ca0(n); ++n; } while (--i >= 0);
    self->a[0] = 0;
    self->a[1] = 0;
    self->a[2] = 0;
    self->a[3] = 0;
    for (int i = 0; i < 4; ++i)
    {
        self->ints[i] = 0;
        self->b[i] = 0;
    }
    return self;
}
}   // namespace f4m_14048e8b0

// @f4 0x14048e950
namespace f4m_14048e950 {
extern char DAT_142c8a3c8;

struct VtableObject {
    void* vtable;
};

void FUN_140169080(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14048e950(VtableObject* object)
{
    FUN_140169080(object);
    object->vtable = &DAT_142c8a3c8;
    return object;
}
}   // namespace f4m_14048e950

// @f4 0x14048e9a0
namespace f4m_14048e9a0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_14048e9a0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_14048e9a0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14048e9a0

// @f4 0x14048ea40
namespace f4m_14048ea40 {
struct TESObjectSTAT;  // TESObjectSTAT
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator>
struct TESObjectSTATPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14048ea40();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectSTATPtrArray::FUN_14048ea40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14048ea40

// @f4 0x14048eaa0
namespace f4m_14048eaa0 {
class TESForm;
class TESWeather;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory()
{
    FUN_140151c30(57);
    FUN_140151af0(this);
}
}   // namespace f4m_14048eaa0

// @f4 0x14048ebe0
namespace f4m_14048ebe0 {
// addr: 0x14048ebe0
// src: RTTI

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d5468[];

struct FormVtbl_14048ebe0 {
    uint8_t unk00[0x1c8];
    void (*slot1c8)(void* self);
};

struct FormObj_14048ebe0 {
    FormVtbl_14048ebe0* vtbl;
};

struct FormHolder_14048ebe0 {
    FormObj_14048ebe0* form;
};

union FormSlot_14048ebe0 {
    uint32_t formId;
    void* object;
};

void* FUN_140153690(void* form, int index);
void FUN_1401549f0(uint32_t* formId, void* file);
void* FUN_140152c90(uint32_t formId);
void FUN_1403468d0(void* object, uint8_t flag);

int FUN_14048ebe0(FormHolder_14048ebe0* holder, FormSlot_14048ebe0* slot)
{
    uint32_t formId = slot->formId;
    FormObj_14048ebe0* form = holder->form;
    if (formId != 0 && form != 0) {
        void* file = FUN_140153690(form, -1);
        FUN_1401549f0(&formId, file);
        void* rec = FUN_140152c90(formId);
        slot->object = __RTDynamicCast(rec, 0, DAT_1436cb140, DAT_1436d5468, 0);
        if (slot->object == 0) {
            holder->form->vtbl->slot1c8(holder->form);
            return 1;
        }
    }
    FUN_1403468d0(slot->object, 1);
    return 1;
}
}   // namespace f4m_14048ebe0

// @f4 0x14048ec80
namespace f4m_14048ec80 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_14048f1b0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14048ec80 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls14048ec80* FUN_14048ec80(int flags);
};

Cls14048ec80* Cls14048ec80::FUN_14048ec80(int flags)
{
    FUN_14048f1b0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14048ec80

// @f4 0x14048ece0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14048ece0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESWeather;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESWeather, 57>* FUN_14048ece0(ConcreteFormFactory<TESWeather, 57>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14048ece0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048ed50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14048ed50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESWeather;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESWeather, 57>* FUN_14048ed50(ConcreteFormFactory<TESWeather, 57>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWeather, 57>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14048ed50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048edc0
namespace f4m_14048edc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401690c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14048edc0(void* object, uint32_t flags)
{
    FUN_1401690c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14048edc0

// @f4 0x14048ee20
namespace f4m_14048ee20 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14048c170(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14048ee20(void* object, uint32_t flags)
{
    FUN_14048c170(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14048ee20

// @f4 0x14048ee80
namespace f4m_14048ee80 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_14048ee80(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14048ee80

// @f4 0x14048eee0
namespace f4m_14048eee0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode14048eee0 {
    explicit ListNode14048eee0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode14048eee0* next;  // 08

    void FUN_14048eee0(void* const& value, ListNode14048eee0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode14048eee0::FUN_14048eee0(void* const& value, ListNode14048eee0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode14048eee0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode14048eee0), 0, false);
        node->next = memory ? new (memory) ListNode14048eee0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_14048eee0

// @f4 0x14048efb0
namespace f4m_14048efb0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_14048efb0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_14048efb0

// @f4 0x14048eff0
namespace f4m_14048eff0 {
struct TESObjectSTAT;  // TESObjectSTAT

// BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator>
struct TESObjectSTATPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectSTATPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14048eff0
