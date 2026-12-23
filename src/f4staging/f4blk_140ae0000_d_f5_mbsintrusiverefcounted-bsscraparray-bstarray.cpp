// src/f4staging/f4blk_140ae0000_d_f5_mbsintrusiverefcounted-bsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x140aed830
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140aed830 {
// Q14: opts in to the shared header's inline DecRef (kit 2026-12-15.2), which gives the lock dec forms of the listing
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS


namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef();
};
template<class T> class Ptr {
public:
    explicit Ptr(T* object) { if (object) object->AddRef(); value = object; }
    ~Ptr() { if (value) value->Release(); }
    T* operator->() const { return value; }
    T* value;
};

namespace GFx {
class Value;
class Movie : public RefCountVImpl {
public:
    void CreateArray(Value* value);
    void Release();
};
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* result, bool displayObject) const;
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool HasMember(void* object, const char* name, bool displayObject) const;
        bool RemoveElements(void* object, unsigned index, int count);
        void ObjectAddRef(Value* value, void* object);
        void ObjectRelease(Value* value, void* object);

        void* vtable;
        Movie* movie;
    };
    ObjectInterface* objectInterface;
    enum Kind { Undefined, Boolean = 2, Int = 3, String = 6, UInt = 4, Number = 5, Display = 10, Managed = 0x40, Mask = 0x8f } type;
    union { void* object; bool boolean; const char* text; double number; uint32_t integer; } data;
    uint64_t auxiliary;
    Value() : objectInterface(0), type(Undefined) {}
    explicit Value(double number) : objectInterface(0), type(Number) { data.number = number; }
    explicit Value(uint32_t number) : objectInterface(0), type(UInt) { data.integer = number; }
    explicit Value(bool value) : objectInterface(0), type(Boolean) { data.boolean = value; }
    explicit Value(int value) : objectInterface(0), type(Int) { data.integer = value; }
    explicit Value(const char* value) : objectInterface(0), type(String) { data.text = value; }
    Value(const Value& other)
        : objectInterface(0), type(other.type), data(other.data), auxiliary(other.auxiliary) {
        if (IsManaged()) {
            objectInterface = other.objectInterface;
            objectInterface->ObjectAddRef(this, data.object);
        }
    }
    ~Value() { Release(); }
    bool IsManaged() const { return (type & Managed) != 0; }
    bool IsDisplay() const { return (type & Mask) == Display; }
    void Release();
    void Set(const char* text, const Value& input);
    bool Read(const char* name, Value& output);
    void ClearElements();
};
} }

typedef BSFixedString FixedString;
typedef Scaleform::GFx::Value MovieValue;
using Scaleform::GFx::Movie;

static_assert(sizeof(MovieValue) == 32, "GFx value layout");
extern const char DAT_142d1a420[]; // ItemCardInfoList
extern const char DAT_142d1a438[]; // showAsDescription
extern const char DAT_142d1a44c[]; // %u/%u
extern const char DAT_142d1a458[]; // components
extern const char DAT_142d1a468[]; // precision
extern const char DAT_142c6d088[]; // -
extern const char DAT_142c4bde0[]; // %u
extern const char DAT_142c4bb83[]; // empty string

inline void Scaleform::GFx::Value::Release() {
    if (IsManaged()) {
        objectInterface->ObjectRelease(this, data.object);
        objectInterface = 0;
    }
    type = Undefined;
}
inline void Scaleform::GFx::Value::Set(const char* text, const MovieValue& input) {
    objectInterface->SetMember(data.object, text, input, IsDisplay());
}
inline bool Scaleform::GFx::Value::Read(const char* name, MovieValue& output) {
    return objectInterface->GetMember(data.object, name, &output, IsDisplay());
}
inline void Scaleform::GFx::Value::ClearElements() { objectInterface->RemoveElements(data.object, 0, -1); }

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// Q14: offset access for fields the shared headers do not declare yet (keyword lists, effect lists, weapon flags); to be replaced by header fields
template<class T, class O>
inline T& Field(O* object, size_t offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(object)+offset);
}


class TESEnchantableForm { public: virtual ~TESEnchantableForm(); void* enchantment; };
// Q14: stand-in instance data; slots +0x08..+0x30 are placeholders up to the enchantment list getter at +0x38
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void* GetEnchantmentsStandIn();   // +0x38
};
typedef TBO_InstanceData InstanceData;

struct Instance {
    TESForm* form;
    InstanceData* data;
};
inline void Drop(Instance& instance) {
    TBO_InstanceData* data = instance.data;
    if (data && data->DecRef() == 0)
        delete data;
}

class BGSObjectInstance : public Instance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data);
    ~BGSObjectInstance() { Drop(*this); }
};

class BGSInventoryItem {
public:
    TESForm* form;
    class Stack {
    public:
        void* vtable;
        uint64_t state;
        Stack* next;
        void* extra;
    };
    Stack* stack;

    TBO_InstanceData* GetInstanceData(unsigned stackID) const;
    const Stack* GetStackAt(unsigned stackID) const;
    int GetInventoryValue(unsigned stackID, bool inspectOwnership) const;
};
typedef BGSInventoryItem::Stack Stack;
static_assert(sizeof(BGSInventoryItem) == 16, "Inventory item layout");

template<class T, class U>
struct BSTTuple {
    T item;
    U index;
};

typedef BSTTuple<const BGSInventoryItem*, unsigned> ComparedItem;
typedef BSTTuple<unsigned, float> Stat;
struct Component { TESForm* form; unsigned count; };
struct Effect { float magnitude; uint32_t area,duration; void* setting; };
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    // Q14: reverse bounds of the stand-in array (last element, one before the first)
    T* rbegin() const { return !this->size ? 0 : static_cast<T*>(this->data) + (this->size - 1); }
    T* rend() const { return !this->size ? 0 : static_cast<T*>(this->data) - 1; }
    // Q14: stand-in iterator (a plain aggregate around the element pointer) for range-for loops
    struct iterator {
        iterator(T* p) : ptr(p) {}
        T* ptr;
        bool operator==(const iterator& rhs) const { return ptr == rhs.ptr; }
        bool operator!=(const iterator& rhs) const { return !(*this == rhs); }
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
    };
    iterator begin() const { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }
    iterator end() const { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }
    T* QBegin() const { return !this->size ? 0 : static_cast<T*>(this->data); } // Q14: element pointer for the in-place walks
    T* QEnd() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class DynamicMemoryManagementPol;
// src: PC_PDB_2019 (BSStringT layout: pString, sLen, sMaxLen)
template<class Char, int Length, class Policy> class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() {
        Char* text = pString; // Q14: buffer read once for its release
        if (text)
            MemoryManager::Instance().Deallocate(text, false);
    }
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template<> BSTArray<BSString, BSScrapArrayAllocator>::~BSTArray();

static_assert(sizeof(BSScrapArray<ComparedItem>) == 32, "Comparison array layout");
static_assert(sizeof(Stat) == 8, "Damage and resistance entry layout");

// Q14: stand-in for the player actor; slots after TESForm's are placeholders up to the weight adjustment at +0x3c8
struct Actor : public TESForm {
    virtual void vfunc_250();
    virtual void vfunc_258();
    virtual void vfunc_260();
    virtual void vfunc_268();
    virtual void vfunc_270();
    virtual void vfunc_278();
    virtual void vfunc_280();
    virtual void vfunc_288();
    virtual void vfunc_290();
    virtual void vfunc_298();
    virtual void vfunc_2a0();
    virtual void vfunc_2a8();
    virtual void vfunc_2b0();
    virtual void vfunc_2b8();
    virtual void vfunc_2c0();
    virtual void vfunc_2c8();
    virtual void vfunc_2d0();
    virtual void vfunc_2d8();
    virtual void vfunc_2e0();
    virtual void vfunc_2e8();
    virtual void vfunc_2f0();
    virtual void vfunc_2f8();
    virtual void vfunc_300();
    virtual void vfunc_308();
    virtual void vfunc_310();
    virtual void vfunc_318();
    virtual void vfunc_320();
    virtual void vfunc_328();
    virtual void vfunc_330();
    virtual void vfunc_338();
    virtual void vfunc_340();
    virtual void vfunc_348();
    virtual void vfunc_350();
    virtual void vfunc_358();
    virtual void vfunc_360();
    virtual void vfunc_368();
    virtual void vfunc_370();
    virtual void vfunc_378();
    virtual void vfunc_380();
    virtual void vfunc_388();
    virtual void vfunc_390();
    virtual void vfunc_398();
    virtual void vfunc_3a0();
    virtual void vfunc_3a8();
    virtual void vfunc_3b0();
    virtual void vfunc_3b8();
    virtual void vfunc_3c0();
    virtual float AdjustItemWeight(TESForm* apObject, const Stack* apStack, float afWeight, void* apUnused);   // +0x3c8
};
// Q14: stand-in for the bound object's own virtual slots after TESForm's (+0x258 magic item, +0x2b8 default instance data)
class TESBoundObject : public TESForm {
public:
    virtual void vfunc_250();
    virtual void* GetMagicItemStandIn();   // +0x258
    virtual void vfunc_260();
    virtual void vfunc_268();
    virtual void vfunc_270();
    virtual void vfunc_278();
    virtual void vfunc_280();
    virtual void vfunc_288();
    virtual void vfunc_290();
    virtual void vfunc_298();
    virtual void vfunc_2a0();
    virtual void vfunc_2a8();
    virtual void vfunc_2b0();
    virtual TBO_InstanceData* GetDefaultInstanceDataStandIn();   // +0x2b8
};
struct CompareLambda { const BGSInventoryItem*& target; unsigned& index; CompareLambda(const BGSInventoryItem*& t, unsigned& i) : target(t), index(i) {} };
struct CachedInstance { Instance value; bool ready; CompareLambda func; CachedInstance(const CompareLambda& f) : ready(false), func(f) {} };
struct EffectContext { bool* skill; Movie** movie; MovieValue* row; TESForm** source; MovieValue* array; };
struct ComponentContext { Movie** movie; MovieValue* array; };
struct RowContext { MovieValue* value; MovieValue* array; MovieValue* row; };

float FUN_14016a290(TESForm*,InstanceData*);
void FUN_140af17c0(MovieValue*,MovieValue*,FixedString*,MovieValue*,float,float,float);
int FUN_140af2430(EffectContext*,Effect*);
int FUN_140af2240(ComponentContext*,TESForm*,unsigned);
int FUN_140af2080(RowContext*,TESForm*,unsigned);
int FUN_140af2a80(RowContext*,Effect*);
void FUN_140af5880(void*,RowContext*);
const char* FUN_14069f7f0(void*);
float FUN_14006d1d0(Effect*);
const char* FUN_141b41fe0(FixedString*);
FixedString* FUN_141b42740(FixedString*, const char*);
void FUN_141b427e0(FixedString*);
TESForm* FUN_1401e29b0();
TESForm* FUN_1401e2a10();
FixedString* FUN_1400b3a20();
float FUN_14008b320(void*);
int FormatTextBuffer(char*,size_t,const char*,...);
extern float DAT_14372a848;
extern unsigned DAT_143784558;
extern Actor* DAT_145aa4388;
extern TESForm* DAT_1458e3300;
extern FixedString DAT_145a693c0,DAT_145a693e0,DAT_145a693e8,DAT_145a693f0,DAT_145a693f8,DAT_145a69400,DAT_145a69408,DAT_145a69410,DAT_145a69420,DAT_145a69430,DAT_145a69438;
extern void* DAT_1458d0898;
void* FUN_140089f10(void*);
void FUN_14014faf0(void*,BSString*,unsigned);
void* FUN_14008a430(void*);
void* FUN_140098fd0(void*);
float FUN_14008b2b0(void*,TESForm*);
unsigned FUN_14015acb0(TESForm*,void*);
bool FUN_1409cc980(Actor*);
void* FUN_14204beb0();
bool FUN_142042160(void*,void*);
inline bool IsPowerArmorModMenuOpen() { void* ui = DAT_1458d0898; return FUN_142042160(ui, FUN_14204beb0()); }
void FUN_140c0b0d0(const BGSInventoryItem*, const Stack*, BSScrapArray<Stat>*, float);
extern const float DAT_142c48d60; // 1.0
extern const float DAT_142c48d68; // maximum finite float
extern const float DAT_142c4b1a0; // 0.5
void FUN_140c0ac70(const BGSInventoryItem*, const Stack*, BSScrapArray<Stat>*);
bool FUN_140c0aae0(TESForm*,TESForm*);
bool FUN_14030d220(void*);
unsigned FUN_1403fb480(Actor*,void*);
Instance* FUN_140af78f0(CachedInstance*);
int FUN_14034d280(TESForm*);
const char* FUN_14034d470(int);
float FUN_140661e80(TESForm*,InstanceData*);
float FUN_140661dd0(Instance*);
float FUN_140661eb0(Instance*,unsigned);
namespace detail {template<class C, bool CaseSensitive> class BSFixedString { public: const char* text; };}
const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char,true>&);

struct KeywordList {
    virtual ~KeywordList();
    virtual bool Has(TESForm*,void*);
};
inline InstanceData* DefaultData(TESForm* form) {
    return static_cast<TESBoundObject*>(form)->GetDefaultInstanceDataStandIn();
}
inline void Number(MovieValue& value,double number) {
    value.Release(); value.type=MovieValue::Number; value.data.number=number;
}
inline void Text(MovieValue& value,const char* text) {
    value.Release(); value.type=MovieValue::String; value.data.text=text;
}
// Q14: type-erased iterator holder used by the engine's C++03 FOREACH loops
struct auto_any_base { operator bool() const { return false; } };
template <typename T> struct auto_any : auto_any_base {
    auto_any(const T& t) : item(t) {}
    mutable T item;
};
template <typename T> inline auto_any<T> contain(const T& t) { return t; }
template <typename T> inline T& auto_any_cast(const auto_any_base& a) {
    return static_cast<const auto_any<T>&>(a).item;
}

namespace InventoryUserUIUtils {
// src: PC_PDB_2019 0x140aed830
void PopulateItemCardInfo_Helper(Scaleform::GFx::Value& arMenuObj, const BGSInventoryItem& arItem,
                                 unsigned aItemStackID, BSScrapArray<ComparedItem>& aComparisonItems,
                                 bool aForceArmorCompare) {
    Scaleform::Ptr<Movie> movie(arMenuObj.objectInterface->movie);
    MovieValue array(arMenuObj);
    bool hasComparison=aComparisonItems.size!=0;
    TESForm* form=arItem.form;
    MovieValue row;
    MovieValue value;
    BGSObjectInstance instance(form, arItem.GetInstanceData(aItemStackID));
    if ((array.type & MovieValue::Mask)!=9) arMenuObj.Read(DAT_142d1a420,array);
    if ((array.type & MovieValue::Mask)==9) array.ClearElements();
    else movie->CreateArray(&array);
    if (form) {
        const float notCompared = DAT_142c48d68;
        const float unitScale = DAT_142c48d60;
        switch (form->cFormType) {
        case 0x1d: {
            BSScrapArray<Stat> armor;
            const Stack* stack=arItem.GetStackAt(aItemStackID);
            FUN_140c0b0d0(&arItem, stack, &armor, unitScale);
            bool powered=Field<KeywordList>(form,0x210).Has(FUN_1401e2a10(),0);
            bool wearing=FUN_1409cc980(DAT_145aa4388) || IsPowerArmorModMenuOpen();
            bool ignoreComparison=powered!=wearing;
            BSScrapArray<Stat> previous;
            if (const auto_any_base& cur = contain(aComparisonItems.begin())) {} else
            if (const auto_any_base& end = contain(aComparisonItems.end())) {} else
            for (; auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur) != auto_any_cast<BSScrapArray<ComparedItem>::iterator>(end); ++auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur))
                if (bool once = false) {} else
                for (const ComparedItem& selection = *auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur); !once; once = true) {
                const BGSInventoryItem* current=selection.item;
                unsigned selected=selection.index;
                if (FUN_140c0aae0(form,current->form))
                    FUN_140c0b0d0(current, current->GetStackAt(selected), &previous, unitScale);
            }
            if (const auto_any_base& cur = contain(armor.begin())) {} else
            if (const auto_any_base& end = contain(armor.end())) {} else
            for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                if (bool once = false) {} else
                for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) {
                float delta=entry.index;
                unsigned kind=entry.item;
                if (const auto_any_base& cur = contain(previous.begin())) {} else
                if (const auto_any_base& end = contain(previous.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& old = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true)
                    if (old.item==kind) delta-=old.index;
                if (ignoreComparison) delta=0;
                Number(value,entry.index);
                FUN_140af17c0(&array,&row,&DAT_145a69430,&value,delta,notCompared,notCompared);
                row.Set(FUN_141b41fe0(&DAT_145a693c0), MovieValue(kind));
            }
            const Stack* selected=arItem.GetStackAt(aItemStackID);
            if (Field<KeywordList>(form,0x210).Has(FUN_1401e2a10(),0) && selected) {
                float health=FUN_14008b2b0(selected->extra,form);
                if (health>=0) {
                    unsigned maximum=FUN_14015acb0(form,FUN_14008a430(selected->extra));
                    char text[260]="\0";
                    FormatTextBuffer(text,sizeof(text),DAT_142d1a44c,static_cast<unsigned>(health),maximum);
                    Text(value,text);
                    FUN_140af17c0(&array,&row,&DAT_145a69420,&value,0,notCompared,notCompared);
                }
            }
            void* data=selected ? FUN_14008a430(selected->extra) : 0;
            if (!data) data=DefaultData(form);
            if (data) {
                RowContext visit={&value,&array,&row};
                BSTArray<Component>* modifiers=Field<BSTArray<Component>*>(data,0x38);
                if (modifiers)
                    for (auto it=modifiers->QBegin(),end=modifiers->QEnd();it!=end;it++)
                        if (!FUN_140af2080(&visit,it->form,it->count)) break;
            }
            void* extra=selected ? selected->extra : 0;
            RowContext enchantVisit={&value,&array,&row};
            void* current=instance.data; // Q14: read before the cast
            TESEnchantableForm* ench=dynamic_cast<TESEnchantableForm*>(instance.form);
            if (ench) {
                if (!current && extra) current=FUN_14008a430(extra);
                if (current) {
                    void* set=static_cast<TBO_InstanceData*>(current)->GetEnchantmentsStandIn();
                    if (set) FUN_140af5880(set,&enchantVisit);
                }
                void* enchantment=ench->enchantment;
                if (!enchantment && extra) enchantment=FUN_140098fd0(extra);
                if (enchantment) {
                    RowContext visit={&value,&array,&row};
                    BSTArray<Effect*>& effects=Field<BSTArray<Effect*> >(enchantment,0x98);
                    for (auto it=effects.QBegin(),end=effects.QEnd();it!=end;it++)
                        if (FUN_140af2a80(&visit,*it)!=1) break;
                }
            }
            {
                void* source=FUN_140089f10(stack->extra);
                if (source) {
                    BSString legendaryDesc;
                    FUN_14014faf0(&Field<char>(source,0x30),&legendaryDesc,0);
                    FixedString label;
                    FUN_140af17c0(&array,&row,FUN_141b42740(&label,legendaryDesc.pString ? legendaryDesc.pString : DAT_142c4bb83),&value,0,notCompared,notCompared);
                    FUN_141b427e0(&label);
                    row.Set(DAT_142d1a438, MovieValue(true));
                }
            }
            break;
        }
        case 0x23: {
            MovieValue components;
            if (arMenuObj.Read(DAT_142d1a458,components)) components.ClearElements();
            else movie->CreateArray(&components);
            BSTArray<Component>* list=Field<BSTArray<Component>*>(form,0x158);
            ComponentContext visit={&movie.value,&components};
            if (list)
                for (auto it=list->QBegin(),end=list->QEnd();it!=end;it++)
                    if (!FUN_140af2240(&visit,it->form,it->count)) break;
            if (arMenuObj.objectInterface->HasMember(arMenuObj.data.object,DAT_142d1a458,arMenuObj.IsDisplay()))
                arMenuObj.Set(DAT_142d1a458,components);
            else {
                FUN_140af17c0(&array,&row,FUN_1400b3a20(),&value,0,notCompared,notCompared);
                row.Set(DAT_142d1a458,components);
            }
            break;
        }
        case 0x2b: {
            BGSObjectInstance weapon(instance.form, instance.data);
            InstanceData* weaponData=weapon.data ? weapon.data : (weapon.form ? DefaultData(weapon.form) : 0);
            void* ammo=weaponData ? Field<void*>(weaponData,0x68) : Field<void*>(form,0x200);
            const BGSInventoryItem* other=0;
            unsigned otherIndex=0;
            bool thrown=static_cast<uint8_t>(Field<uint8_t>(form,0x2cf)-10)<=1;
            if (const auto_any_base& cur = contain(aComparisonItems.begin())) {} else
            if (const auto_any_base& end = contain(aComparisonItems.end())) {} else
            for (; auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur) != auto_any_cast<BSScrapArray<ComparedItem>::iterator>(end); ++auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur))
                if (bool once = false) {} else
                for (const ComparedItem& selection = *auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur); !once; once = true) {
                TESForm* candidate=selection.item->form;
                if (candidate) {
                    if ((thrown && static_cast<uint8_t>(Field<uint8_t>(candidate,0x2cf)-10)<=1) ||
                        (!thrown && !(static_cast<uint8_t>(Field<uint8_t>(candidate,0x2cf)-10)<=1))) {
                    other=selection.item;
                    otherIndex=selection.index;
                    }
                }
            }
            TESForm* otherForm=other ? other->form : 0;
            CachedInstance comparison(CompareLambda(other, otherIndex));
            InstanceData* oldData;
            if (other) {
                Instance* old=FUN_140af78f0(&comparison);
                oldData=old->data ? old->data : (old->form ? DefaultData(old->form) : 0);
            } else {
                oldData=0;
            }
            if (ammo) {
                char text[260]="\0";
                if (FUN_14030d220(ammo) && Field<void*>(DAT_145aa4388,0xd80)) {
                    FormatTextBuffer(text,sizeof(text),DAT_142c6d088);
                } else {
                    FormatTextBuffer(text,sizeof(text),DAT_142c4bde0,FUN_1403fb480(DAT_145aa4388,ammo));
                }
                Text(value,text);
                FixedString name;
                const char* ammoName=GetTextAfterLocalizationId_1401b2e10(Field<detail::BSFixedString<char,true> >(ammo,0x178));
                FUN_140af17c0(&array,&row,FUN_141b42740(&name,ammoName),&value,0,notCompared,notCompared);
                FUN_141b427e0(&name);
                row.Set(FUN_141b41fe0(&DAT_145a693c0), MovieValue(10u));
            }
            if (static_cast<unsigned>(Field<int8_t>(form,0x2cf)+1)<=7) {
                int speed=FUN_14034d280(form);
                float delta=otherForm ? static_cast<float>(speed-FUN_14034d280(otherForm)) : 0;
                Text(value,FUN_14034d470(speed));
                FUN_140af17c0(&array,&row,&DAT_145a69400,&value,delta,notCompared,notCompared);
            } else {
                float rate=FUN_140661e80(form,weaponData);
                float delta=otherForm && oldData ? rate-FUN_140661e80(otherForm,oldData) : 0;
                Number(value,rate);
                FUN_140af17c0(&array,&row,&DAT_145a69408,&value,delta,notCompared,notCompared);
                float range=FUN_140661dd0(&weapon);
                delta=otherForm ? range-FUN_140661dd0(FUN_140af78f0(&comparison)) : 0;
                Number(value,range);
                FUN_140af17c0(&array,&row,&DAT_145a693f8,&value,delta,notCompared,notCompared);
                float accuracy=FUN_140661eb0(&weapon,0);
                delta=otherForm ? accuracy-FUN_140661eb0(FUN_140af78f0(&comparison),0) : 0;
                Number(value,accuracy);
                FUN_140af17c0(&array,&row,&DAT_145a693f0,&value,delta,notCompared,notCompared);
            }
            {
                BSScrapArray<Stat> damage;
                const Stack* stack=arItem.GetStackAt(aItemStackID);
                FUN_140c0ac70(&arItem,stack,&damage);
                BSScrapArray<Stat> previous;
                if (other) FUN_140c0ac70(other,other->GetStackAt(otherIndex),&previous);
                float total=0,oldTotal=0;
                if (const auto_any_base& cur = contain(damage.begin())) {} else
                if (const auto_any_base& end = contain(damage.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) total+=entry.index;
                if (const auto_any_base& cur = contain(previous.begin())) {} else
                if (const auto_any_base& end = contain(previous.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) oldTotal+=entry.index;
                if (const auto_any_base& cur = contain(damage.begin())) {} else
                if (const auto_any_base& end = contain(damage.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) {
                    unsigned kind=entry.item;
                    Number(value,entry.index);
                    FUN_140af17c0(&array,&row,&DAT_145a69410,&value,total-oldTotal,total,oldTotal);
                    row.Set(FUN_141b41fe0(&DAT_145a693c0), MovieValue(kind));
                }
                {
                    void* source=FUN_140089f10(stack->extra);
                    if (source) {
                        BSString legendaryDesc;
                        FUN_14014faf0(&Field<char>(source,0x30),&legendaryDesc,0);
                        FixedString label;
                        FUN_140af17c0(&array,&row,FUN_141b42740(&label,legendaryDesc.pString ? legendaryDesc.pString : DAT_142c4bb83),&value,0,notCompared,notCompared);
                        FUN_141b427e0(&label);
                        row.Set(DAT_142d1a438, MovieValue(true));
                    }
                }
            }
            if (comparison.ready) {Drop(comparison.value);comparison.ready=false;}
            break;
        }
        case 0x2c:
            if (Field<KeywordList>(form,0x138).Has(FUN_1401e29b0(),0)) {
                char text[260]="\0";
                const Stack* stack=arItem.GetStackAt(aItemStackID);
                float charge;
                if (stack) {
                    charge=FUN_14008b320(stack->extra);
                    if (!(charge>=0)) charge=unitScale;
                } else {
                    charge=0;
                }
                FormatTextBuffer(text,sizeof(text),DAT_142d1a44c,static_cast<unsigned>(charge*DAT_14372a848),static_cast<unsigned>(DAT_14372a848));
                Text(value,text);
                FUN_140af17c0(&array,&row,&DAT_145a69438,&value,0,notCompared,notCompared);
                row.Set(FUN_141b41fe0(&DAT_145a693c0), MovieValue(10u));
            }
            break;
        case 0x30: {
            BSScrapArray<BSString> keywordElementsA;
            TESForm* source=form;
            bool skill=Field<KeywordList>(source,0x80).Has(DAT_1458e3300,0);
            EffectContext visit={&skill,&movie.value,&row,&source,&array};
            BSTArray<Effect*>& list=Field<BSTArray<Effect*> >(source,0x98);
            for (auto it=list.QBegin(),end=list.QEnd();it!=end;it++)
                if (FUN_140af2430(&visit,*it)!=1) break;
            break;
        }
        }
        if (form->IsWater()) { // Q14: the listing calls slot +0x188 here (the magic-item test); the shared header names that slot IsWater
            void* magic=static_cast<TESBoundObject*>(form)->GetMagicItemStandIn();
            TESForm* effects=Field<TESForm*>(magic,0x1c0);
            BSTArray<Effect*> copy;
            BSTArray<Effect*>& list=Field<BSTArray<Effect*> >(effects,0x98);
            for (auto it=list.QBegin(),end=list.QEnd();it!=end;it++) {
                Effect* entry=*it;
                unsigned pos=copy.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&copy),copy.capacity,sizeof(entry));
                if (pos!=~0u) new(static_cast<Effect**>(copy.data)+pos) Effect*(entry);
            }
            if (const auto_any_base& rcur = contain(copy.rbegin())) {} else
            for (Effect**& iter = auto_any_cast<Effect**>(rcur); iter!=copy.rend(); --iter) {
                float power=FUN_14006d1d0(*iter);
                if (power<unitScale) {
                    power=unitScale;
                } else {
                    int base=static_cast<int>(power);
                    power=static_cast<float>(base+(power-static_cast<float>(base)>=0.5f));
                }
                Number(value,power);
                char label[260]="\0";
                void* actorValue=Field<void*>((*iter)->setting,0xd8);
                if (actorValue) {
                    const char* name=FUN_14069f7f0(actorValue);
                    if (name && *name) strcpy_s(label,sizeof(label),FUN_14069f7f0(actorValue));
                }
                FixedString name;
                FUN_140af17c0(&array,&row,FUN_141b42740(&name,label),&value,0,notCompared,notCompared);
                FUN_141b427e0(&name);
            }
        } else {
            const BGSInventoryItem* pcompareItem=0;
            unsigned compareStackID=0;
            if (hasComparison && (form->cFormType!=0x1d || aForceArmorCompare)) {
                pcompareItem=static_cast<ComparedItem*>(aComparisonItems.data)[0].item;
                compareStackID=static_cast<ComparedItem*>(aComparisonItems.data)[0].index;
            }
            const Stack* stack=arItem.GetStackAt(aItemStackID);
            float weight=FUN_14016a290(form,instance.data);
            if (!(weight>0)) weight=0;
            if (stack)
                weight=DAT_145aa4388->AdjustItemWeight(form,stack,weight,0);
            float old=weight;
            if (pcompareItem && pcompareItem->form) {
                const Stack* comparisonStack=pcompareItem->GetStackAt(compareStackID);
                TESForm* compareForm=pcompareItem->form; // Q14: read between the two calls
                old=FUN_14016a290(compareForm,pcompareItem->GetInstanceData(compareStackID));
                if (!(old>0)) old=0;
                if (comparisonStack)
                    old=DAT_145aa4388->AdjustItemWeight(pcompareItem->form,comparisonStack,old,0);
            }
            float weightDiff=old-weight; // Q14: difference computed before the value is set
            Number(value,weight);
            FUN_140af17c0(&array,&row,&DAT_145a693e0,&value,weightDiff,old,weight);
            row.Set(DAT_142d1a468, MovieValue(form->cFormType == 0x2c ? DAT_143784558 : 1u));
            int price=arItem.GetInventoryValue(aItemStackID, false);
            float difference=pcompareItem ? static_cast<float>(price-pcompareItem->GetInventoryValue(compareStackID, false)) : 0;
            value.Release(); value.type=MovieValue::Int; value.data.integer=price;
            FUN_140af17c0(&array,&row,&DAT_145a693e8,&value,difference,notCompared,notCompared);
        }
    }
    if ((arMenuObj.type & MovieValue::Mask)!=9) arMenuObj.Set(DAT_142d1a420,array);
}
}
}   // namespace f4m_140aed830
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
