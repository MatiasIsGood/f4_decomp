// src/f4staging/f4blk_1412c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x1412c2120
namespace f4m_1412c2120 {
uint8_t FUN_1412c1ce0(char*, char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412c2120(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value3 = *reinterpret_cast<char**>((value2 + 0x8));
    uint8_t result4 = FUN_1412c1ce0(arg1, value2, value3, value1);
    char* value5 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint8_t*>(value5) = result4;
    char* value6 = *reinterpret_cast<char**>(arg0);
    uint8_t value7 = *reinterpret_cast<uint8_t*>(value6);
    bool value8 = value7 == 0;
    return value8;
}
}   // namespace f4m_1412c2120

// @f4 0x1412c2160
namespace f4m_1412c2160 {
struct Query_1412c2160 {
    bool* found;             
    void** value;            
};

struct Task_1412c2160 {
    void* object;            
    Query_1412c2160* query;  
};

struct Context_1412c2160 {
    uint8_t unk00[0x58];     
    void* unk58;             
    uint8_t unk60[0x18];     
    void* unk78;             
};

struct Manager_1412c2160 {
    uint8_t unk00[0xf8];       
    Context_1412c2160* context; 
};

extern Manager_1412c2160* DAT_145aa4388;

void FUN_141b10930(void* listener);
void FUN_1412c32b0(void* notifier, Query_1412c2160* query);
void FUN_141b10bf0(void* listener);
void* FUN_1404011f0(Manager_1412c2160* manager);
void* FUN_1401a5f80();
void FUN_1412c3730(void* object, Task_1412c2160* task);

bool FUN_1412c2160(void* param)
{
    bool found = false;
    Query_1412c2160 query = { &found, &param };

    Manager_1412c2160* manager = DAT_145aa4388;
    Context_1412c2160* context = manager->context;
    if (context)
    {
        void* listener = &context->unk78;
        FUN_141b10930(listener);
        FUN_1412c32b0(&context->unk58, &query);
        if (listener)
            FUN_141b10bf0(listener);
    }
    else
    {
        void* object = FUN_1404011f0(manager);
        if (object)
        {
            Task_1412c2160 task;
            task.object = FUN_1401a5f80();
            task.query = &query;
            FUN_1412c3730(object, &task);
        }
    }
    return found;
}
}   // namespace f4m_1412c2160

// @f4 0x1412c2240
namespace f4m_1412c2240 {
uint64_t FUN_140154b60(uint64_t, uint32_t, bool);
uint64_t FUN_1412c1e00(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_145aa4388;

bool FUN_1412c2240(uint64_t arg1, uint64_t arg2)
{
    bool result;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value191 = *reinterpret_cast<const uint8_t*>(value101 + 0x1a);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value231) = static_cast<uint8_t>(value191 == 0x2b);
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value331);
    if (!(value361 == 0)) {
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult491 = FUN_140154b60(value411, 0x41505041, value191 == 0x2b);
        if (!(callResult491 == 0)) {
            const uint32_t value591 = *reinterpret_cast<const uint32_t*>(callResult491 + 0x10);
            if (!(value591 == 0)) {
                const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value691 = DAT_145aa4388;
                const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value651);
                const uint64_t callResult851 = FUN_1412c1e00(value791, value691, arg2, callResult491);
                const uint64_t value901 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value901) = static_cast<uint8_t>(callResult851);
            } else {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value971) = 0;
            }
        } else {
            const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value971) = 0;
        }
    }
    const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value1131 = *reinterpret_cast<const uint8_t*>(value1031);
    result = value1131 == static_cast<uint8_t>(0);
    return result;
}
}   // namespace f4m_1412c2240

// @f4 0x1412c22d0
namespace f4m_1412c22d0 {
// src: reasoned names from the inventory entry layout and armor form type.
struct ArmorQuery;
struct FormProperty;
struct InventorySource;
struct ArmorComponent {
    virtual void Unresolved();
    virtual bool Matches(ArmorQuery* query, bool useDefault);
};

struct InventoryObject {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint16_t unknown18;
    uint8_t formType;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;

    ArmorComponent armorComponent;
};

struct InventoryEntry {
    InventoryObject* object;
    void* stacks;
};

// src: reasoned name for the inventory entry iterator.
struct InventoryIterator {
    InventoryEntry* entry;

    bool operator!=(const InventoryIterator& other) const { return entry != other.entry; }
    InventoryEntry& operator*() const { return *entry; }
    InventoryIterator& operator++()
    {
        ++entry;
        return *this;
    }
};

// src: reasoned name for the inventory entry range.
struct InventoryRange {
    InventoryIterator first;
    InventoryIterator last;

    InventoryIterator begin() const { return first; }
    InventoryIterator end() const { return last; }
};

struct AttachParentData {
    uint64_t unknown00;
    uint64_t unknown08;
    uint32_t count;
};

struct InventoryList {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    uint32_t unknown6C;
    uint64_t unknown70;
    BSSpinLock lock;
};

struct InventoryOwner {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    uint64_t unknownC0;
    uint64_t unknownC8;
    uint64_t unknownD0;
    uint64_t unknownD8;
    uint64_t unknownE0;
    uint64_t unknownE8;
    uint64_t unknownF0;

    InventoryList* inventory;
};

AttachParentData* FUN_140154b60(InventoryObject* object, uint32_t tag);
FormProperty* FUN_1401a5f80();
ArmorQuery* FUN_1401e2a10();
InventorySource* FUN_1404011f0(InventoryOwner* owner);
bool FUN_1412c1e00(FormProperty* property, InventoryOwner* owner, InventoryEntry* entry,
                  AttachParentData* parents);
void FUN_1412c3840(InventorySource* source, const void* visitor);
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);

// src: modding community for the form type and record tag.
static const uint8_t armorFormType = 0x1D;
static const uint32_t attachParentArrayTag = 0x41505041;

// src: reasoned name for a search through armor entries.
bool FUN_1412c22d0(InventoryOwner* owner, bool expected, FormProperty* property)
{
    bool found = false;
    auto visit = [&found, &property, &owner, &expected](InventoryEntry& entry) {
        found = entry.object->formType == armorFormType;
        if (found) {
            AttachParentData* parents = FUN_140154b60(entry.object, attachParentArrayTag);
            if (parents && parents->count)
                found = FUN_1412c1e00(property, owner, &entry, parents);
            else
                found = false;
        } else {
            found = false;
        }

        if (found) {
            InventoryObject* object = entry.object;
            const bool actual = object->armorComponent.Matches(FUN_1401e2a10(), false);
            const bool matches = expected == actual;
            found = matches;
            if (matches)
                return true;
        }
        return false;
    };

    InventoryList* inventory = owner->inventory;
    if (inventory) {
        struct LockState {
            BSSpinLock* lock;
        };
        LockState guard = {&inventory->lock};
        FUN_141b10930(guard.lock);
        InventoryRange range;
        uint32_t count = inventory->entries.size;
        range.last.entry = nullptr;
        range.first = range.last;
        if (count) {
            range.first.entry = static_cast<InventoryEntry*>(inventory->allocator.data);
            range.last.entry = range.first.entry + count;
        }
        for (InventoryEntry& entry : range) {
            if (visit(entry))
                break;
        }
        if (guard.lock)
            FUN_141b10bf0(guard.lock);
    } else {
        InventorySource* source = FUN_1404011f0(owner);
        if (source) {
            struct FallbackVisitor {
                FormProperty* property;
                decltype(visit)* visitEntry;
            };
            FallbackVisitor fallback = {FUN_1401a5f80(), &visit};
            FUN_1412c3840(source, &fallback);
        }
    }
    return found;
}
}   // namespace f4m_1412c22d0

// @f4 0x1412c2490
namespace f4m_1412c2490 {
struct VObj { void* vt; };
struct Form { char pad[0x1a]; unsigned char formType; char pad2[0x210 - 0x1b]; VObj* comp; };
struct Comp { void* vt; };
struct CompVT { void* v0; char (*Get)(Form**, void*, int); };
struct Data { char pad[0x10]; int count; };
Data* FUN_140154b60(Form*, unsigned int);
void* FUN_1401e2a10();
bool FUN_1412c1e00(void*, void*, Form**, Data*);
struct Caps {
    bool* result; void** a; void** b; char* want;
    bool FUN_1412c2490(Form** form);
};
bool Caps::FUN_1412c2490(Form** form) {
    *result = (*form)->formType == 0x1d;
    Data* d;
    if (*result && (d = FUN_140154b60(*form, 0x41505041)) != 0 && d->count) {
        *result = FUN_1412c1e00(*a, *b, form, d);
    } else {
        *result = false;
    }
    if (*result) {
        Form* f = *form;
        void** vt = (void**)f->comp;
        char v = ((char (*)(void*, void*, int))vt[1])(&f->comp, FUN_1401e2a10(), 0);
        *result = *want == v;
    }
    return !*result;
}
}   // namespace f4m_1412c2490

// @f4 0x1412c26b0
namespace f4m_1412c26b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;

struct Object
{
    uint8_t pad0[0x10];
    unsigned int m10;
    uint8_t pad14[0x6];
    unsigned char m1a;
    uint8_t pad1b[0x3d];
    unsigned char m58;
    uint8_t pad59[0x7];
    Object2* m60;
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0x95];
    unsigned char mb0;
    uint8_t padb1[0xf];
    unsigned short mc0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
    Object7* m10;
    Object11* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    void* m0;
    Object9* m8;
};

struct Object9
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object10
{
    uint8_t pad0[0xb18];
    void* mb18;
};

struct Object11
{
    unsigned char m0;
};

extern void* DAT_145aa4388;
extern void* DAT_145adc630;
extern void* DAT_145adc638;
Object10* FUN_14006b2a0();
void* FUN_1401a61f0(void*, int);
unsigned char FUN_1402f1b70(void*, void*, void*);
unsigned char FUN_1402f6810(void*, void*);
void* FUN_140569070(int, int);
void* FUN_14072a770(void*, void*, void*, int);
unsigned char FUN_14072aff0(Object6*, void*, int);

unsigned int FUN_1412c26b0(Object3* apArg1, Object* apArg2)
{
    unsigned char tmp[112];
    if (apArg2 != 0 && apArg2->m1a == 0x8f)
    {
        if ((((uint8_t)(apArg2->m10 >> 5) & 1)) == 0)
        {
            void* value15 = apArg2->m60;
            if ((value15 != 0 && apArg2->m60->m1a == 0x90) && apArg1->m0->m0 != 0)
            {
                Object2* value = apArg2->m60;
                void* result = FUN_140569070(0 + 2, apArg2->m60->mc0);
                if ((void*)result == (void*)apArg1->m8->m0)
                {
                    Object6* sub = (Object6*)&apArg2->m58;
                    unsigned char value8 = 1;
                    if (sub->m0 != 0)
                    {
                        DAT_145adc630 = apArg1->m10->m0->m0;
                        void* result2 = FUN_1401a61f0(apArg1->m10->m0, 0);
                        DAT_145adc638 = result2;
                        FUN_14072a770(tmp, DAT_145aa4388, DAT_145aa4388, 0);
                        value8 = FUN_14072aff0(sub, tmp, 0x11c0);
                        DAT_145adc630 = 0;
                        DAT_145adc638 = 0;
                    }
                    void* hoist0 = apArg1->m10->m0->m8->m18;
                    unsigned char result5 = FUN_1402f1b70(value, apArg1->m10->m0->m0, hoist0);
                    Object10* result6 = (Object10*)FUN_14006b2a0();
                    unsigned char result7 = FUN_1402f6810(&value->mb0, result6->mb18);
                    if ((value8 != 0 && result5 != 0) && result7 == 0)
                    {
                        apArg1->m18->m0 = 1;
                    }
                }
            }
        }
    }
    return (apArg1->m18->m0 == 0);
}
}   // namespace f4m_1412c26b0

// @f4 0x1412c2850
namespace f4m_1412c2850 {
inline bool QFormFlag7(const TESForm* apForm) { return ((apForm->iFormFlags >> 7) & 1) != 0; }

class ExtraDataList;
class TESObjectMISC;

class BGSKeyword
{
public:
    enum KeywordType { kAttachPoint = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

namespace BGSMod {
namespace Attachment {
class Mod
{
public:
    bool CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtraData) const;
    TESObjectMISC* GetLooseMod() const;

    char pad000[0xc0];
    unsigned short attachPointIndex;
};
}
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class TESDataHandler
{
public:
    template <class Visitor>
    __forceinline void ForEachMod(const Visitor& arVisitor)
    {
        objectMods.ForEach(arVisitor);
    }

    char pad000[0xde8];
    BSTArray<BGSMod::Attachment::Mod*> objectMods;
};

extern "C" TESDataHandler* DAT_1458cf080;

template <class T>
class BSTSmartPointer
{
public:
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    T* pObject;
};

struct InventoryStack
{
    char pad000[0x18];
    BSTSmartPointer<ExtraDataList> extraData;
};

struct InventoryItem
{
    TESForm* form;
    InventoryStack* stack;
};

struct LooseModVisitor
{
    InventoryItem*& item;
    bool& found;
    BGSKeyword*& point;
    TESForm* looseMod;

    __forceinline bool operator()(BGSMod::Attachment::Mod* apMod) const
    {
        const bool canUse = apMod->CanBeUsedOnForm(item->form, *item->stack->extraData);
        found = apMod->GetLooseMod() == reinterpret_cast<TESObjectMISC*>(looseMod) &&
            BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, apMod->attachPointIndex) == point;
        return !(canUse && found);
    }
};

class lambda_e897b7032234fdf5e4fb1febde4e09fb
{
public:
    int operator()(const InventoryItem& arItem) const;

    InventoryItem** targetItem;
    bool* foundLooseMod;
    BGSKeyword** attachPoint;
};

// src: PC_PDB_2019 0x1412c2850
int lambda_e897b7032234fdf5e4fb1febde4e09fb::operator()(const InventoryItem& arItem) const
{
    const unsigned char kMiscForm = 0x23;
    const unsigned int kLooseModFlag = 1u << 7;
    TESForm* looseMod = arItem.form;
    if (!looseMod || looseMod->cFormType != kMiscForm || !QFormFlag7(looseMod))
        return 0;

    const LooseModVisitor visitor = { *targetItem, *foundLooseMod, *attachPoint, looseMod };
    DAT_1458cf080->ForEachMod(visitor);
    return !*foundLooseMod;
}
}   // namespace f4m_1412c2850

// @f4 0x1412c29d0
namespace f4m_1412c29d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0; // +0x0
    Object8* m8; // +0x8
    Object5* m10; // +0x10
    Object7* m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0xc0];
    unsigned short mc0; // +0xc0
};

struct Object7
{
    void* m0; // +0x0
};

struct Object8
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1402f1b70(void*, void*, void*);
void* FUN_1402f1dd0(void*);
void* FUN_140569070(int, int);

int FUN_1412c29d0(Object* apArg1, Object6* apArg2)
{
    int ret_p2;
    void* value5;
    unsigned char result;
    void* result2;
    void* result3;
    void* value8;
    void* hoist0 = apArg1->m0->m0->m8->m18;
    void* hoist1 = apArg1->m0->m0->m0;
    result = FUN_1402f1b70(apArg2, hoist1, hoist0);
    result2 = FUN_1402f1dd0(apArg2);
    int value6;
    if ((void*)result2 == (void*)apArg1->m10->m0)
    {
        result3 = FUN_140569070(2, apArg2->mc0);
        if ((void*)result3 != (void*)apArg1->m18->m0)
        {
            value5 = apArg1->m18;
            goto L_63;
        }
        value6 = 1;
    }
    else
    {
        value5 = apArg1->m10;
        L_63: ;
        value6 = 0;
    }
    value8 = apArg1->m8;
    apArg1->m8->m0 = value6;
    if (result != 0 && apArg1->m8->m0 != 0)
    {
        { ret_p2 = 0; goto exit_p2; }
    }
    ret_p2 = 1;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1412c29d0

// @f4 0x1412c2a80
namespace f4m_1412c2a80 {
extern void* DAT_145adc6d0;
extern void* DAT_145adc6d8;
extern void* DAT_145adc6e0;
extern void* DAT_145adc6e8;
extern void* DAT_145adc6f0;
extern void* DAT_145adc6f8;
extern void* DAT_145adc700;
void* FUN_14006b1f0();

void FUN_1412c2a80()
{
    void* ptr1 = FUN_14006b1f0();
    DAT_145adc6d0 = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = FUN_14006b1f0();
    DAT_145adc6d8 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = FUN_14006b1f0();
    DAT_145adc6e0 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = FUN_14006b1f0();
    DAT_145adc6e8 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = FUN_14006b1f0();
    DAT_145adc6f0 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = FUN_14006b1f0();
    DAT_145adc6f8 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = FUN_14006b1f0();
    DAT_145adc700 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace f4m_1412c2a80

// @f4 0x1412c2b30
namespace f4m_1412c2b30 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1412c2b30(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412c2b30

// @f4 0x1412c2bb0
namespace f4m_1412c2bb0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412c2bb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c2bb0

// @f4 0x1412c2c30
namespace f4m_1412c2c30 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412c2c30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c2c30

// @f4 0x1412c2cb0
namespace f4m_1412c2cb0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412c2cb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c2cb0

// @f4 0x1412c2d30
namespace f4m_1412c2d30 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412c2d30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c2d30

// @f4 0x1412c2dc0
namespace f4m_1412c2dc0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1412c2dc0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412c2dc0

// @f4 0x1412c2de0
namespace f4m_1412c2de0 {
struct FUN_1412c2de0_Target;
struct FUN_1412c2de0_Manager;

void FUN_140004050(FUN_1412c2de0_Manager* manager, FUN_1412c2de0_Target* target);

extern FUN_1412c2de0_Manager* DAT_1438ccfd8;

// Forwards the target to the global manager and reports success.
bool FUN_1412c2de0(FUN_1412c2de0_Target* target)
{
    FUN_140004050(DAT_1438ccfd8, target);
    return true;
}
}   // namespace f4m_1412c2de0

// @f4 0x1412c2e30
namespace f4m_1412c2e30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412c2e30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412c2e30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412c2e30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1412c2e30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412c2e30(void* context, Entry1412c2e30** item)
{
    EntryManager1412c2e30* manager = DAT_1438ccfd0;
    Entry1412c2e30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412c2e30

// @f4 0x1412c2e80
namespace f4m_1412c2e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412c2e80(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412c2e80

// @f4 0x1412c2ee0
namespace f4m_1412c2ee0 {
struct Object
{
    const void* dispatch;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ObjectRegistry
{
    uint8_t storage;
};

struct RegistryOwner
{
    uint8_t ownerState[0x100];
    ObjectRegistry registry;
};

extern RegistryOwner* DAT_1458cd0a0;
void FUN_14000e040(ObjectRegistry* registry, Object* object);

bool FUN_1412c2ee0(void*, Object* const& entry)
{
    Object* object = entry;
    RegistryOwner* owner = DAT_1458cd0a0;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1412c2ee0

// @f4 0x1412c2f30
namespace f4m_1412c2f30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412c2f30(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412c2f30

// @f4 0x1412c2f90
namespace f4m_1412c2f90 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1412c2f90(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412c2f90

// @f4 0x1412c2fb0
namespace f4m_1412c2fb0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1412c2fb0(void* item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_1412c2fb0

// @f4 0x1412c2fe0
namespace f4m_1412c2fe0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1412c2fe0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412c2fe0
