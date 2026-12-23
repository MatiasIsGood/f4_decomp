// src/f4staging/f4blk_1409d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x1409d1130
namespace f4m_1409d1130 {
typedef unsigned char (*Callback)(__int64, __int64, int);
__int64 FUN_1401e2a10(__int64, __int64, int);
void FUN_1409d73a0(__int64, __int64, int);

int FUN_1409d1130(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    unsigned int value;
    __int64 ptr2;
    unsigned int index;
    unsigned char flag;
    ptr = *(__int64*)obj2;
    if (*(unsigned char*)((char*)ptr + 0x1a) == 29) {
        value = *(int*)((char*)*(__int64*)obj + 0x14);
        if (*(int*)((char*)ptr + 0x14) != (int)value) {
            if (((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr + 0x210) + 8))(ptr + 528, FUN_1401e2a10(obj, obj2, value), 0) != 0) {
                ptr2 = *(__int64*)((char*)obj2 + 8);
                index = 0;
                again:
                if (ptr2 != 0) {
                    flag = (*(unsigned char*)((char*)ptr2 + 0x24) & 7) != 0;
                    if (flag == 0) {
                        ++index;
                    }
                    ptr2 = *(__int64*)((char*)ptr2 + 0x10);
                    if (flag == 0) goto again;
                }
                FUN_1409d73a0(*(__int64*)((char*)obj + 8), *(__int64*)obj2, index);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409d1130

// @f4 0x1409d13d0
namespace f4m_1409d13d0 {
class LinkedObject;
class ComputedValue;

ComputedValue* FUN_1401e2c10(void* object);                       // computes a value for the object
void* FUN_140099c30(LinkedObject* linked, ComputedValue* value);  // applies it to the linked object

// src: reasoned name. An object with a linked object at +0x100.
struct LinkOwner {
    char unk000[0x100];
    LinkedObject* linked;  // 100
};

// src: reasoned name. Computes the owner's value and applies it to its linked object.
void* FUN_1409d13d0(LinkOwner* owner)
{
    ComputedValue* value = FUN_1401e2c10(owner);
    return FUN_140099c30(owner->linked, value);
}
}   // namespace f4m_1409d13d0

// @f4 0x1409d1400
namespace f4m_1409d1400 {
// src: PC_PDB_2019 0x1409d1400

class TESForm
{
public:
    void* vtable;
    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad1B;
    uint32_t pad1C;
};

class BGSPickupPutdownSounds
{
public:
    void* vtable;
    void* pickupSound;
    void* putdownSound;
};

class TESDescription
{
public:
    void* vtable;
    uint32_t fileOffset;
    uint32_t pad0C;
    void* descriptionText;
};

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return size == 0 ? 0 : static_cast<T*>(this->data);
    }

    T* end()
    {
        return size == 0 ? 0 : static_cast<T*>(this->data) + size;
    }
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItemA;
};

namespace PowerArmor
{
    TESForm* GetFirstRequiredItem(BGSConstructibleObject& arConstructObject);
}

TESForm* PowerArmor::GetFirstRequiredItem(BGSConstructibleObject& arConstructObject)
{
    TESForm* result = 0;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* requiredItems =
        arConstructObject.pRequiredItemA;
    if (requiredItems)
    {
        BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* it = requiredItems->begin();
        if (it != requiredItems->end())
        {
            result = it->first;
        }
    }
    return result;
}
}   // namespace f4m_1409d1400

// @f4 0x1409d1440
namespace f4m_1409d1440 {
void* FUN_1409d1440(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1409d1440

// @f4 0x1409d1450
namespace f4m_1409d1450 {
// src: reasoned name. Stores the value through the held pointer and returns 0.
uint32_t FUN_1409d1450(void*** holder, void* value)
{
    **holder = value;
    return 0;
}
}   // namespace f4m_1409d1450

// @f4 0x1409d1460
namespace f4m_1409d1460 {
class TESForm {
public: unsigned char base[0x10];unsigned int flags,formID;unsigned short unknown;unsigned char formType;unsigned char reserved[5];
 inline bool IsDeleted() const {return (flags>>5)&1;}
};
class TESBoundObject:public TESForm {};
class BGSConstructibleObject:public TESForm {public:unsigned char components[0x60-sizeof(TESForm)];TESForm* created;};
namespace BGSMod {namespace Attachment {class Mod:public TESForm {};}}
template<class T,class A> class BSTArray:public A,public BSTArrayBase {
public:inline T* begin(){if(size==0) return 0;return static_cast<T*>(data);}
 inline T* end(){if(size==0) return 0;return static_cast<T*>(data)+size;}
};
class TESDataHandler {public:unsigned char forms[0xdd0];BSTArray<BGSConstructibleObject*,BSTArrayHeapAllocator> recipes;};
extern TESDataHandler* DAT_1458cf080;
namespace PowerArmor {
TESForm* GetFirstRequiredItem(BGSConstructibleObject&);
struct RequiredItemFinder {
 const BGSMod::Attachment::Mod& mod;
 TESBoundObject* result;
 inline int operator()(BGSConstructibleObject* recipe) {
  if(!recipe) return 1;
  if(recipe->formType==0x8f && !recipe->IsDeleted() && recipe->created && recipe->created->formID==mod.formID) {
   TESForm* item=GetFirstRequiredItem(*recipe);
   if(item) result=static_cast<TESBoundObject*>(item);
  }
  return result==0;
 }
};
// src: PC_PDB_2019 0x1409d1460
TESBoundObject* GetItemRequiredToConstructMod(const BGSMod::Attachment::Mod& mod)
{
 RequiredItemFinder find={mod,0};
 for(BGSConstructibleObject* recipe:DAT_1458cf080->recipes) {
  if(!find(recipe)) break;
 }
 return find.result;
}
}
}   // namespace f4m_1409d1460

// @f4 0x1409d1540
namespace f4m_1409d1540 {
uint64_t FUN_1409d1400(uint64_t, uint64_t, uint64_t);

struct ObservedLayout2 {
    uint8_t unknown0[16];
    uint32_t field10;
    uint8_t unknown14[6];
    uint8_t field1a;
    uint8_t unknown1b[69];
    uint64_t field60;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
};

uint64_t FUN_1409d1540(const ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    if (!(reinterpret_cast<uintptr_t>(typed2) == 0)) {
        const uint8_t value141 = typed2->field1a;
        if (!(value141 != 0x8f)) {
            const uint32_t value201 = typed2->field10;
            if (!((static_cast<uint8_t>((value201 >> 5)) & 1) != 0)) {
                const uint64_t value301 = typed2->field60;
                if (!(value301 == 0)) {
                    const uint64_t value391 = typed1->field0;
                    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(value391 + 0x14);
                    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(value301 + 0x14);
                    if (!(value451 != value421)) {
                        const uint64_t callResult541 = FUN_1409d1400(reinterpret_cast<uintptr_t>(typed2), reinterpret_cast<uintptr_t>(typed2), value301);
                        if (!(callResult541 == 0)) {
                            const uint64_t value641 = typed1->field8;
                            *reinterpret_cast<uint64_t*>(value641) = callResult541;
                        }
                    }
                }
            }
        }
    }
    const uint64_t value711 = typed1->field8;
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(value711);
    return static_cast<uint8_t>(value771 == static_cast<uint64_t>(0));
}
}   // namespace f4m_1409d1540

// @f4 0x1409d15b0
namespace f4m_1409d15b0 {
class Checker_1409d15b0
{
public:
    virtual void v0();
    virtual bool Check(void* arg, int flag);
};

struct Object_1409d15b0
{
    char pad00[0x210];
    Checker_1409d15b0 checker;  // 0x210
};

struct ObjectArray_1409d15b0 : public BSScrapArrayAllocator
{
    BSTArrayBase base;          // 0x18
};

struct Collector_1409d15b0
{
    ObjectArray_1409d15b0* array;

    int FUN_1409d15b0(Object_1409d15b0* object);
};

void* FUN_1401e2a30() throw();

int Collector_1409d15b0::FUN_1409d15b0(Object_1409d15b0* object)
{
    if (object->checker.Check(FUN_1401e2a30(), 0))
    {
        ObjectArray_1409d15b0* a = array;
        uint32_t capacity = a->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(a);
        uint32_t index = a->base.AddUninitialized(functor, capacity, sizeof(Object_1409d15b0*));
        if (index != 0xffffffff)
        {
            Object_1409d15b0** slot = (Object_1409d15b0**)a->data + index;
            if (slot)
                *slot = object;
        }
    }
    return 1;
}
}   // namespace f4m_1409d15b0

// @f4 0x1409d1680
namespace f4m_1409d1680 {
extern "C" void FUN_1409dae60(void* self, void* args);

struct Cls_1409d1680 {
    void* unk00;
    void* unk08;
    char* unk10;
};

extern "C" bool FUN_1409d1680(Cls_1409d1680* self, uint8_t* arg)
{
    struct {
        void* a;
        void* b;
        uint8_t** c;
        void* d;
    } args;
    args.a = self->unk00;
    args.b = self->unk08;
    args.c = &arg;
    args.d = self->unk10;
    FUN_1409dae60(arg + 0x208, &args);
    return *self->unk10 == 0;
}
}   // namespace f4m_1409d1680

// @f4 0x1409d1700
namespace f4m_1409d1700 {
struct Form;
struct SceneObject;
struct FormList;
struct SceneChildren;

struct SceneLookup
{
    FormList* const* allowedForms;
    bool* found;
    SceneObject** matchedObject;
};

struct SceneVisitor : SceneLookup
{
    SceneObject* const* candidate;

    SceneVisitor(const SceneLookup& lookup, SceneObject* const& object)
        : SceneLookup(lookup), candidate(&object)
    {
    }
};

void FUN_1409dacf0(SceneChildren* children, const SceneVisitor& visitor);

struct SceneObject
{
    SceneChildren& Children()
    {
        return *reinterpret_cast<SceneChildren*>(reinterpret_cast<char*>(this) + 0x208);
    }
};

bool FUN_1409d1700(const SceneLookup& lookup, SceneObject* object)
{
    SceneVisitor visitor(lookup, object);
    FUN_1409dacf0(&object->Children(), visitor);
    return !*lookup.found;
}
}   // namespace f4m_1409d1700

// @f4 0x1409d1780
namespace f4m_1409d1780 {
class TESForm;
class BGSKeyword;

BGSKeyword* FUN_1401e2a30();                                 // returns the global keyword form if it is set
bool FUN_140400050(TESForm* a_form, BGSKeyword* a_keyword);  // keyword test on a form

// src: reasoned name; per-keyword visitor that takes the first keyword (other than the global one)
// the form has, writes the paired value out and stops the walk
struct FindFirstMatchingKeywordFunctor
{
    TESForm* form;       // 00
    void** result;       // 08
    void** value;        // 10
    bool* found;         // 18

    bool operator()(BGSKeyword* a_keyword);
};

bool FindFirstMatchingKeywordFunctor::operator()(BGSKeyword* a_keyword)
{
    if (a_keyword != FUN_1401e2a30() && FUN_140400050(form, a_keyword)) {
        *result = *value;
        *found = true;
    }
    return !*found;
}
}   // namespace f4m_1409d1780

// @f4 0x1409d1800
namespace f4m_1409d1800 {
// addr: 0x1409d1800
// src: public symbol PC_PDB_2019 0x1409d1800
// lambda operator()(apKeyword)

class KeywordList_1409d1800 {
public:
    virtual void vf0();
    virtual bool Matches(void* apKeyword, int a2);
};

struct Entry_1409d1800 {
    char pad[0x1a];
    uint8_t type;
    char pad2[0x210 - 0x1b];
    KeywordList_1409d1800 list;
};

struct Holder_1409d1800 {
    char pad[0x20];
    Entry_1409d1800** data;
    char pad2[8];
    uint32_t size;
    bool empty() /* size test */ { return size == 0; }
    Entry_1409d1800** begin() /* first slot */ { if (empty()) return 0; return data; }
    Entry_1409d1800** end() /* past last slot */ { if (empty()) return 0; return data + size; }
};

struct Lambda_1409d1800 {
    Holder_1409d1800** holder;
    bool* found;
    void** out;
    void** src;

};

uint32_t FUN_1409d1800(Lambda_1409d1800* self, void* apKeyword) {
    Holder_1409d1800& h = **self->holder;
    bool r = false;
    Entry_1409d1800** it = h.begin();
    Entry_1409d1800** end = h.end();
    for (; it != end; ++it) {
        Entry_1409d1800* e = *it;
        if (e->type == 0x1d && e->list.Matches(apKeyword, 0)) {
            r = true;
            break;
        }
    }
    *self->found = r;
    if (*self->found) {
        *self->out = *self->src;
    }
    return !*self->found;
}
}   // namespace f4m_1409d1800

// @f4 0x1409d18c0
namespace f4m_1409d18c0 {
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPtrArray_1409d18c0 : BSScrapArrayAllocator {
    BSTArrayBase entries;
};

struct Inner_1409d18c0 {
    char pad00[0x68];
    uint32_t count;             // 0x68
};

struct Owner_1409d18c0 {
    char pad00[0xf8];
    Inner_1409d18c0* inner;     // 0xf8

    void* FUN_1409d18c0();
};

void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();
void* FUN_1401e29b0() throw();
int FUN_1403ffea0(Owner_1409d18c0* target, void* context, uint32_t a, uint32_t b, ScrapPtrArray_1409d18c0* out) throw();

void* Owner_1409d18c0::FUN_1409d18c0()
{
    void* result = 0;
    Owner_1409d18c0* target = 0;
    if (inner && inner->count != 0)
        target = this;

    ScrapPtrArray_1409d18c0 found;
    found.heap = 0;
    found.data = 0;
    found.capacity = 0;
    FUN_141b10d00(&found.entries);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&found);
        FUN_141b10d50(&found.entries, allocate, 1, sizeof(void*));
    }

    if (target)
    {
        if (FUN_1403ffea0(target, FUN_1401e29b0(), 0, 0, &found))
            result = *found.data;
    }
    if (found.data)
    {
        found.Deallocate();
        found.entries.size = 0;
    }
    FUN_141b10fc0(&found.entries);
    return result;
}
}   // namespace f4m_1409d18c0

// @f4 0x1409d19a0
namespace f4m_1409d19a0 {
struct Actor;
struct ActorValueInfo;

// Field names and order from the game's type information. // src: PDB 1.10.155
struct ActorValue
{
	ActorValueInfo* pABSORB_CHANCE;
	ActorValueInfo* pACTION_POINTS;
	ActorValueInfo* pAGGRESSION;
	ActorValueInfo* pAGILITY;
	ActorValueInfo* pAIM_STABILITY;
	ActorValueInfo* pALCHEMY;
	ActorValueInfo* pANIMATION_MULT;
	ActorValueInfo* pARMOR_PERKS;
	ActorValueInfo* pASSISTANCE;
	ActorValueInfo* pATTACK_DAMAGE_MULT;
	ActorValueInfo* pBLINDNESS;
	ActorValueInfo* pBLOCK;
	ActorValueInfo* pBLOODY_MESS;
	ActorValueInfo* pBOW_SPEED_BONUS;
	ActorValueInfo* pBOW_STAGGER_BONUS;
	ActorValueInfo* pBRAIN_CONDITION;
	ActorValueInfo* pCARRY_WEIGHT;
	ActorValueInfo* pCHARISMA;
	ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
	ActorValueInfo* pCONFIDENCE;
	ActorValueInfo* pCRITICAL_CHANCE;
	ActorValueInfo* pDAMAGE_RESISTANCE;
	ActorValueInfo* pDEAFNESS;
	ActorValueInfo* pENCHANTING;
	ActorValueInfo* pENDURANCE;
	ActorValueInfo* pENDURANCE_CONDITION;
	ActorValueInfo* pEXPERIENCE;
	ActorValueInfo* pHEALTH;
	ActorValueInfo* pHEAL_RATE_MULT;
	ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
	ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
	ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
	ActorValueInfo* pINTELLIGENCE;
	ActorValueInfo* pINVISIBILITY;
	ActorValueInfo* pKARMA;
	ActorValueInfo* pLEFT_ATTACK_CONDITION;
	ActorValueInfo* pLEFT_ITEM_CHARGE;
	ActorValueInfo* pLEFT_MOBILITY_CONDITION;
	ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
	ActorValueInfo* pLOCKPICKING;
	ActorValueInfo* pLUCK;
	ActorValueInfo* pMASS;
	ActorValueInfo* pMELEE_DAMAGE;
	ActorValueInfo* pMORALITY;
	ActorValueInfo* pMOVEMENT_NOISE_MULT;
	ActorValueInfo* pNIGHT_EYE_BONUS;
	ActorValueInfo* pPERCEPTION;
	ActorValueInfo* pPERCEPTION_CONDITION;
	ActorValueInfo* pPICKPOCKET;
	ActorValueInfo* pPOISON_RESISTANCE;
	ActorValueInfo* pPOWER_ARMOR_BATTERY;
};

ActorValue* FUN_14006b1f0();
bool FUN_140df6140(Actor* arWearer, const ActorValueInfo* arInfo);
void FUN_140df6670(Actor* arWearer, const ActorValueInfo* arInfo, float afSecondsElapsed);
bool FUN_140df6b20(Actor* arWearer, const ActorValueInfo* arInfo, float afSecondsElapsed);

// PowerArmor::RestoreBattery  // src: PDB 1.10.155
void FUN_1409d19a0(Actor* arWearer, float afDelta)
{
	ActorValue* values = FUN_14006b1f0();
	bool updated = FUN_140df6b20(arWearer, values->pPOWER_ARMOR_BATTERY, afDelta);
	values = FUN_14006b1f0();
	if (FUN_140df6140(arWearer, values->pPOWER_ARMOR_BATTERY) && !updated)
	{
		values = FUN_14006b1f0();
		FUN_140df6670(arWearer, values->pPOWER_ARMOR_BATTERY, afDelta);
	}
}
}   // namespace f4m_1409d19a0

// @f4 0x1409d1a20
namespace f4m_1409d1a20 {
struct Object;
struct Entry;

struct Object
{
    uint8_t unknown000[0x8];
    Entry* unknown008;
};

struct Entry
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

extern uint64_t DAT_1458d4980;
void FUN_1401a33e0(uint8_t*, uint64_t, void*);
void FUN_1401a3530(uint8_t*);  // TableId_Lookup (src: f4decomp symbol map)
Object* FUN_1401a3650(uint64_t, uint8_t*);  // BGSInventoryInterface::RequestInventoryItem (src: PDB 1.10.155)
bool FUN_1403fc990(void*);  // TESObjectREFR::MakeInventoryChanges (src: PDB 1.10.155)
uint64_t FUN_140411410(void*, uint8_t*);

namespace PowerArmor {
    void* GetInventoryObjectFirstStackExtra(void*, void*);
}

// src: PDB 1.10.155 (function name, parameter names)
void* PowerArmor::GetInventoryObjectFirstStackExtra(void* ref, void* object)
{
    bool flag;
    uint64_t value;
    Object* object2;
    void* entry;
    uint8_t count[8];
    uint8_t index[8];

    entry = NULL;
    flag = FUN_1403fc990(ref);
    if (flag)
    {
        value = FUN_140411410(ref, index);
        FUN_1401a33e0(count, value, object);
        object2 = FUN_1401a3650(DAT_1458d4980, count);
        if (object2 != NULL)
        {
            entry = object2->unknown008->unknown018;
        }
        FUN_1401a3530(count);
    }
    return entry;
}
}   // namespace f4m_1409d1a20

// @f4 0x1409d1aa0
namespace f4m_1409d1aa0 {
// src: PC_PDB_2019 0x1409d1aa0

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
};

class TESWorldSpace;
class TESObjectCELL;

class NiAVObject {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual NiAVObject* vfn06(); // +0x30

    uint8_t unk08[0x108 - 0x08];
    union {
        uint64_t uiFlags;
        struct {
            uint64_t unk0_13 : 14;
            uint64_t bBit14 : 1;
        };
    }; // +0x108
    uint8_t unk110[0x1A0 - 0x110];
    float f1A0; // +0x1A0
    float f1A4; // +0x1A4
    uint8_t unk1A8[0x1B4 - 0x1A8];
    float f1B4; // +0x1B4
};

class TESObjectREFR {
public:
    void SetLocationOnReference(const NiPoint3& arPos);
    void SetAngleOnReferenceZ(float afAngle);
    TESWorldSpace* GetWorldspace();
    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apCell, TESWorldSpace* apWorld);

    virtual void vfn00(); virtual void vfn01(); virtual void vfn02(); virtual void vfn03();
    virtual void vfn04(); virtual void vfn05(); virtual void vfn06(); virtual void vfn07();
    virtual void vfn08(); virtual void vfn09(); virtual void vfn10(); virtual void vfn11();
    virtual void vfn12(); virtual void vfn13(); virtual void vfn14(); virtual void vfn15();
    virtual void vfn16(); virtual void vfn17(); virtual void vfn18(); virtual void vfn19();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual void vfn28(); virtual void vfn29(); virtual void vfn30(); virtual void vfn31();
    virtual void vfn32(); virtual void vfn33(); virtual void vfn34(); virtual void vfn35();
    virtual void vfn36(); virtual void vfn37(); virtual void vfn38(); virtual void vfn39();
    virtual void vfn40(); virtual void vfn41(); virtual void vfn42(); virtual void vfn43();
    virtual void vfn44(); virtual void vfn45(); virtual void vfn46(); virtual void vfn47();
    virtual void vfn48(); virtual void vfn49(); virtual void vfn50(); virtual void vfn51();
    virtual void vfn52(); virtual void vfn53(); virtual void vfn54(); virtual void vfn55();
    virtual void vfn56(); virtual void vfn57(); virtual void vfn58(); virtual void vfn59();
    virtual void vfn60(); virtual void vfn61(); virtual void vfn62(); virtual void vfn63();
    virtual void vfn64(); virtual void vfn65(); virtual void vfn66(); virtual void vfn67();
    virtual void vfn68(); virtual void vfn69(); virtual void vfn70(); virtual void vfn71();
    virtual void vfn72(); virtual void vfn73(); virtual void vfn74(); virtual void vfn75();
    virtual void vfn76(); virtual void vfn77(); virtual void vfn78(); virtual void vfn79();
    virtual void Update3DPosition(bool abWarp); // +0x280 (80)
    virtual void vfn81(); virtual void vfn82(); virtual void vfn83(); virtual void vfn84();
    virtual void vfn85(); virtual void vfn86(); virtual void vfn87(); virtual void vfn88();
    virtual void vfn89(); virtual void vfn90(); virtual void vfn91(); virtual void vfn92();
    virtual void vfn93(); virtual void vfn94(); virtual void vfn95(); virtual void vfn96();
    virtual void vfn97(); virtual void vfn98(); virtual void vfn99(); virtual void vfn100();
    virtual void vfn101(); virtual void vfn102(); virtual void vfn103(); virtual void vfn104();
    virtual void vfn105(); virtual void vfn106(); virtual void vfn107(); virtual void vfn108();
    virtual void vfn109(); virtual void vfn110(); virtual void vfn111(); virtual void vfn112();
    virtual void vfn113(); virtual void vfn114(); virtual void vfn115(); virtual void vfn116();
    virtual void vfn117(); virtual void vfn118(); virtual void vfn119(); virtual void vfn120();
    virtual void vfn121(); virtual void vfn122(); virtual void vfn123(); virtual void vfn124();
    virtual void vfn125(); virtual void vfn126(); virtual void vfn127(); virtual void vfn128();
    virtual void vfn129(); virtual void vfn130(); virtual void vfn131(); virtual void vfn132();
    virtual void vfn133(); virtual void vfn134(); virtual void vfn135(); virtual void vfn136();
    virtual void vfn137(); virtual void vfn138(); virtual void vfn139();
    virtual NiAVObject* Get3D(); // +0x460 (140)
    virtual void vfn141(); virtual void vfn142(); virtual void vfn143(); virtual void vfn144();
    virtual void vfn145(); virtual void vfn146(); virtual void vfn147(); virtual void vfn148();
    virtual void vfn149(); virtual void vfn150(); virtual void vfn151(); virtual void vfn152();
    virtual void vfn153(); virtual void vfn154(); virtual void vfn155(); virtual void vfn156();
    virtual void vfn157(); virtual void vfn158(); virtual void vfn159(); virtual void vfn160();
    virtual void vfn161(); virtual void vfn162(); virtual void vfn163(); virtual void vfn164();
    virtual void vfn165(); virtual void vfn166(); virtual void vfn167(); virtual void vfn168();
    virtual void vfn169(); virtual void vfn170(); virtual void vfn171(); virtual void vfn172();
    virtual void vfn173(); virtual void vfn174(); virtual void vfn175(); virtual void vfn176();
    virtual void vfn177(); virtual void vfn178(); virtual void vfn179(); virtual void vfn180();
    virtual void vfn181(); virtual void vfn182(); virtual void vfn183(); virtual void vfn184();
    virtual void vfn185(); virtual void vfn186(); virtual void vfn187(); virtual void vfn188();
    virtual void vfn189(); virtual void vfn190(); virtual void vfn191(); virtual void vfn192();
    virtual void vfn193(); virtual void vfn194(); virtual void vfn195(); virtual void vfn196();
    virtual void vfn197(); virtual void vfn198();
    virtual float vfn199(); // +0x638 (199)

    uint8_t unk08[0xB8 - 0x08];
    TESObjectCELL* pParentCell; // +0xB8
    uint8_t unkC0[0xD0 - 0xC0];
    NiPoint3 Location; // +0xD0
};

class Actor : public TESObjectREFR {
public:
    void DisableCollision() const;
};

namespace PowerArmor {

// src: PC_PDB_2019 0x1409d1aa0
void RepositionFurnitureOnExit(Actor& arWearer, TESObjectREFR& arFurniture)
{
    NiPoint3 pos = arWearer.Location;
    arWearer.DisableCollision();
    arFurniture.SetLocationOnReference(pos);
    arFurniture.SetAngleOnReferenceZ(arWearer.vfn199());
    NiAVObject* p3D = arFurniture.Get3D();
    if (p3D) {
        arFurniture.Update3DPosition(true);
        if (static_cast<uint8_t>(p3D->uiFlags >> 14) & 1) {
            NiAVObject* pParent = p3D->vfn06();
            if (pParent) {
                pParent->f1B4 = 1.0f;
                pParent->f1A4 = 1.0f;
                (&pParent->f1A0)[0] = 1.0f;
                pParent->uiFlags |= 0x2000000000ULL;
            }
        }
    }
    TESObjectCELL* pCell = arWearer.pParentCell;
    if (arFurniture.pParentCell != pCell) {
        TESObjectREFR::MoveRefToNewSpace(&arFurniture, pCell, arWearer.GetWorldspace());
    }
}

} // namespace PowerArmor
}   // namespace f4m_1409d1aa0

// @f4 0x1409d1fb0
namespace f4m_1409d1fb0 {
class KindVisitContext;

// src: reasoned name. A form as seen here: its type byte at +0x1a.
struct TypedForm {
    char unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned name. A visitor holding its context.
struct FormTypeVisitor {
    KindVisitContext* context;  // 00
};

void FUN_1409dcab0(KindVisitContext* context, TypedForm** form);  // handles a form of the type

// src: reasoned name (one instance of a visitor template). Hands forms of type 0x1d to the context; always asks for
// the next one.
uint32_t FUN_1409d1fb0(FormTypeVisitor* visitor, TypedForm** form)
{
    if ((*form)->formType == 0x1d) {
        FUN_1409dcab0(visitor->context, form);
    }
    return 1;
}
}   // namespace f4m_1409d1fb0

// @f4 0x1409d1ff0
namespace f4m_1409d1ff0 {
// The inline-buffer array's constructors and teardown.  src: traced callees
extern "C" void FUN_141b10d00(void* arrayBase);
extern "C" void FUN_141b10fc0(void* arrayBase);
extern "C" void FUN_141b11be0(void* allocator);

// The allocator flags of a small array.  src: RTTI (class key)
struct BSTSmallArrayFlags {
    enum { kInlineBuffer = 0x80000000u };
};

// The inline-buffer allocator of a small array.  src: RTTI
template <class T, uint32_t N>
struct BSTSmallArrayHeapAllocator {
    uint32_t capacityAndFlags;  // 0x00
    uint32_t unknown004;        // 0x04
    union {
        T inlineBuffer[N];  // 0x08
        void* heapBlock;    // 0x08
    };
};

// An array whose first elements live inside the object.  src: reasoned name
template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<T, N> allocator;  // 0x00
    BSTArrayBase base;                           // 0x18

    T* data()
    {
        return (allocator.capacityAndFlags & BSTSmallArrayFlags::kInlineBuffer) != 0
                   ? allocator.inlineBuffer
                   : static_cast<T*>(allocator.heapBlock);
    }
    T& operator[](uint32_t index) { return data()[index]; }
    uint32_t size() const { return base.size; }
};

// Starts an inline-buffer array: mark the buffer live and reset the count.
template <class T, uint32_t N>
inline void StartSmallArray(BSTSmallArray<T, N>* array)
{
    uint32_t& flags = array->allocator.capacityAndFlags;
    flags &= BSTSmallArrayFlags::kInlineBuffer;
    flags |= BSTSmallArrayFlags::kInlineBuffer;
    FUN_141b10d00(&array->base);
}

// Tears an inline-buffer array down, releasing a heap block when there is one.
template <class T, uint32_t N>
inline void FinishSmallArray(BSTSmallArray<T, N>* array)
{
    if ((array->allocator.capacityAndFlags & BSTSmallArrayFlags::kInlineBuffer) != 0 ||
        array->allocator.heapBlock != 0) {
        FUN_141b11be0(&array->allocator);
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
}

// The reference the transfer applies to.  src: reasoned name
struct TESObjectREFR {
    void** vtable;  // 0x000
};

// The object that owns the reference.  src: reasoned name
struct QuickContainerOwner {
    void* reference;  // +0x000
};

// The source the transfer copies from.  src: reasoned name
struct TransferSource {
    void* entry;  // +0x00
};

// The parameters of one transfer.  src: reasoned name (same shape as the
// sibling HUDQuickContainer transfer)
struct ItemListArgs {
    BSTSmallArray<uint32_t, 4> items;  // 0x00
    void* entry;                       // 0x20
    int32_t value;                     // 0x28
    int32_t mode;                      // 0x2C
    void* unknown030;                  // 0x30
    void* unknown038;                  // 0x38
    void* unknown040;                  // 0x40
};

// Moves one quick-container entry onto the owner's reference.
// src: reasoned name
int FUN_1409d1ff0(QuickContainerOwner* self, TransferSource* source)
{
    ItemListArgs args;
    void* entry = source->entry;
    StartSmallArray(&args.items);
    args.entry = entry;

    args.value = 1;
    args.mode = 0;
    args.unknown030 = NULL;
    args.unknown038 = NULL;
    args.unknown040 = NULL;

    TESObjectREFR* ref = static_cast<TESObjectREFR*>(self->reference);
    int32_t ignored;
    reinterpret_cast<void(__fastcall*)(TESObjectREFR*, int32_t*, ItemListArgs*)>(
        ref->vtable[0x368 / sizeof(void*)])(ref, &ignored, &args);

    FinishSmallArray(&args.items);

    return 1;
}
}   // namespace f4m_1409d1ff0
