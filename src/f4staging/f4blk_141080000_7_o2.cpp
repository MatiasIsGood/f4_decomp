// src/f4staging/f4blk_141080000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410871c0
namespace f4m_1410871c0 {
struct Node_1410871c0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410871c0* a_node, Node_1410871c0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410871c0
{
    Node_1410871c0* node;
};

uint32_t FUN_1410871c0(NodeRef_1410871c0* a_this, Node_1410871c0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410871c0

// @f4 0x141087230
namespace f4m_141087230 {
struct ConditionOperand
{
    uint16_t identifier;
    uint8_t type;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*ConditionTest)(const ConditionOperand* condition, const ConditionOperand* operand);
extern const ConditionTest* const* DAT_145a5cf50;

int32_t FUN_141087230(const ConditionContext* context, const ConditionOperand* condition)
{
    if (!(condition->flags & 0x80))
    {
        const ConditionOperand* operand = context->operand;
        const bool result = DAT_145a5cf50[condition->type][operand->type](condition, operand);
        const bool expected = (condition->flags & 1) != 0;
        if (result == expected)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141087230

// @f4 0x1410872a0
namespace f4m_1410872a0 {
typedef bool (*FUN_1410872a0_Test)(unsigned char* item, unsigned char* other);

extern FUN_1410872a0_Test** DAT_145a5cf50;

int FUN_1410872a0(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = DAT_145a5cf50[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1410872a0

// @f4 0x141087310
namespace f4m_141087310 {
void FUN_140011500(void* target);

int32_t FUN_141087310(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_141087310

// @f4 0x141087340
namespace f4m_141087340 {
void FUN_1400115b0(void* target);

int32_t FUN_141087340(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_141087340

// @f4 0x1410873e0
namespace f4m_1410873e0 {
struct Local8;
struct Object;
struct Result0;

struct Local8
{
	char pad00[0x8];
};

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned int u0;
};

Result0* FUN_140d89690(unsigned __int64, void*);
void FUN_141087360();
void FUN_141b503d0(unsigned __int64, void*, unsigned int, unsigned int);

unsigned int FUN_1410873e0(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	Result0* r0 = FUN_140d89690(auiArg1, &kLocal8);
	FUN_141b503d0(apThis->u0, FUN_141087360, r0->u0, 0);
	return 1;
}
}   // namespace f4m_1410873e0

// @f4 0x141087420
namespace f4m_141087420 {
class CombatGroup {
};

struct MemberStrengthCapture {
    const bool& rbDetectedOnly;
    float& rfTotalMemberHealth;
    float& rfGroupCombatStrength;
    float& rfPlayerCombatStrength;

    MemberStrengthCapture(const bool& arbDetectedOnly,
                          float& arfTotalMemberHealth,
                          float& arfGroupCombatStrength,
                          float& arfPlayerCombatStrength)
        : rbDetectedOnly(arbDetectedOnly),
          rfTotalMemberHealth(arfTotalMemberHealth),
          rfGroupCombatStrength(arfGroupCombatStrength),
          rfPlayerCombatStrength(arfPlayerCombatStrength) {}
};

extern void FUN_141088010(CombatGroup* apCombatGroup,
                          const MemberStrengthCapture& arFunctor,
                          bool abFlag);

// src: PC_PDB_2019 0x141087420
void CalculatePlayerCombatStrength(CombatGroup* apCombatGroup,
                                   float& arfPlayerCombatStrength,
                                   float& arfGroupCombatStrength,
                                   bool abDetectedOnly) {
    float ftotalMemberHealth = 0.0f;
    FUN_141088010(apCombatGroup,
                  MemberStrengthCapture(abDetectedOnly,
                                        ftotalMemberHealth,
                                        arfGroupCombatStrength,
                                        arfPlayerCombatStrength),
                  false);
    arfPlayerCombatStrength =
        (ftotalMemberHealth > 0.0f) ? (arfPlayerCombatStrength / ftotalMemberHealth) : 0.0f;
}
}   // namespace f4m_141087420

// @f4 0x1410874c0
namespace f4m_1410874c0 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;
struct Type4_18;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
	Type4_18* p18;
};

struct Type1_0
{
	unsigned char u0;
};

struct Type2_8
{
	float f0;
};

struct Type3_10
{
	float f0;
};

struct Type4_18
{
	float f0;
};

extern unsigned __int64 DAT_145aa4388;
unsigned char FUN_140d97220(unsigned __int64);
unsigned int FUN_140daa580(unsigned __int64, unsigned __int64, unsigned int);
float FUN_14047e560(unsigned __int64);
float FUN_140dfea20(unsigned __int64, unsigned __int64);

unsigned int FUN_1410874c0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = FUN_140d97220(auiArg1);
	if ((unsigned char)r0)
	{
	return 1;
	}
	if (apThis->p0->u0)
	{
	unsigned int r1 = FUN_140daa580(DAT_145aa4388, auiArg1, 3);
	if ((int)((unsigned int)r1) <= 0)
	{
	return 1;
	}
	}
	float r2 = FUN_14047e560(auiArg1);
	Type3_10* v0 = (Type3_10*)apThis->p10;
	float v1 = r2 + apThis->p8->f0;
	apThis->p8->f0 = v1;
	float r3 = FUN_140dfea20(auiArg1, DAT_145aa4388);
	float v2 = r3 + v0->f0;
	v0->f0 = v2;
	Type4_18* v3 = (Type4_18*)apThis->p18;
	float r4 = FUN_140dfea20(DAT_145aa4388, auiArg1);
	float v4 = (r4 * r2) + v3->f0;
	v3->f0 = v4;
	return 1;
}
}   // namespace f4m_1410874c0

// @f4 0x141087580
namespace f4m_141087580 {
extern "C" int FUN_140daa580(void* manager, void* arg, uint32_t kind);
extern "C" uint8_t DAT_145aa4388[];

// src: reasoned name
int FUN_141087580(void* unused, void* arg)
{
    return FUN_140daa580(*(void**)DAT_145aa4388, arg, 3) <= 0;
}
}   // namespace f4m_141087580

// @f4 0x1410875b0
namespace f4m_1410875b0 {
// The engine's global player object.  src: reasoned name
extern "C" void* DAT_145aa4388;

// Queries the player for the argument.  src: reasoned name
extern "C" int FUN_140daa580(void* aPlayer, void* aArg, int aMode);

// Reports whether the query result is non-positive.
// src: reasoned name
int FUN_1410875b0(void* a1)
{
    int result = FUN_140daa580(DAT_145aa4388, a1, 3);
    return result <= 0;
}
}   // namespace f4m_1410875b0

// @f4 0x1410876b0
namespace f4m_1410876b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410876b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410876b0

// @f4 0x141087730
namespace f4m_141087730 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141087730(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141087730

// @f4 0x1410877c0
namespace f4m_1410877c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410877c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410877c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410877c0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1410877c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1410877c0(void* context, Entry1410877c0** item)
{
    EntryManager1410877c0* manager = DAT_1438ccfd0;
    Entry1410877c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410877c0

// @f4 0x141087810
namespace f4m_141087810 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141087810(ManagedObject* const& object)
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
}   // namespace f4m_141087810

// @f4 0x141087890
namespace f4m_141087890 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141087890(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141087890

// @f4 0x1410878b0
namespace f4m_1410878b0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1410878b0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1410878b0

// @f4 0x141087920
namespace f4m_141087920 {
// src: modding community (TESForm_141087920, formType at 0x1A)
struct TESForm_141087920
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_141087920* const& form);

struct FormTypeFilter_141087920
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_141087920(const FormTypeFilter_141087920* filter, TESForm_141087920* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141087920

// @f4 0x141087960
namespace f4m_141087960 {
void FUN_1400115b0(void* apArg1);

int FUN_141087960(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141087960

// @f4 0x1410879a0
namespace f4m_1410879a0 {
struct Form_1410879a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1410879a0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1410879a0** form);

struct Functor_1410879a0
{
    const uint8_t* formType;
    Collector_1410879a0** collector;

    uint32_t operator()(Form_1410879a0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1410879a0(Functor_1410879a0* self, Form_1410879a0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1410879a0

// @f4 0x141087b00
namespace f4m_141087b00 {
struct ScatterTableEntry141087b00
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141087b00* next;
};

struct ScatterTable141087b00
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141087b00* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_141087b00(ScatterTable141087b00* table, ScatterTableEntry141087b00* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141087b00* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141087b00* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141087b00* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141087b00

// @f4 0x141087c50
namespace f4m_141087c50 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found;
    __int64 copy;
};

extern void FUN_141087360(void*);
void FUN_140023740(__int64, __int64);
__int64 FUN_140d89690(__int64, __int64);
int FUN_141b503d0(__int64, void (*)(void*), int, int);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    FUN_140023740((__int64)&handle, (__int64)&holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

int FUN_141087c50(__int64 a0, __int64 a1)
{
    __int64 v1008;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    int v_lh0;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1042;
    __int64 v1051;
    unsigned int v1053;
    unsigned int v1054;
    __int64 v1068;
    unsigned int v1071;
    unsigned int v1086;
    unsigned int v1090;
    __int64 v_lh2;
    __int64 t4;
    __int64 t14;
    unsigned int t16;
    v1008 = (unsigned int)((unsigned int)0);
    v1011 = (unsigned int)((unsigned int)(v1008));
    if ((unsigned short)(v1008) < (unsigned short)*(unsigned short*)((char*)((__int64)(a0)) + 26)) {
        do {
            v1012 = (__int64)(*(__int64*)((char*)(a0) + 16));
            v1013 = (unsigned int)(v1011);
            v1014 = (__int64)(*(__int64*)((char*)(v1012) + (v1013)*8));
            if (v1014 != (__int64)0) {
                v1015 = (unsigned int)((unsigned int)(v1008));
                if ((unsigned int)*(int*)((char*)(v1014) + 48) > v1015) {
                    do {
                        v1016 = (unsigned int)(v1015);
                        t4 = (__int64)(v1016 << (int)1);
                        v1018 = (__int64)(v1016 + t4);
                        v1019 = (__int64)(*(__int64*)((char*)(v1014) + 32));
                        v1020 = (unsigned int)(*(int*)((char*)(v1019) + (v1018)*8));
                        v_lh0 = (int)(v1020);
                        v1035 = GetSmartPointer((uint32_t)v_lh0);
                        if (v1035 != (__int64)0) {
                            v1036 = (__int64)((__int64)&v_lh2);
                            v1037 = (__int64)(v1035);
                            v1042 = (__int64)FUN_140d89690((__int64)(v1037), (__int64)(v1036));
                            v1051 = (__int64)(*(__int64*)((char*)(a1)));
                            v1053 = (unsigned int)(*(int*)((char*)(v1042)));
                            v1054 = (unsigned int)((unsigned int)0);
                            FUN_141b503d0((__int64)(v1051), FUN_141087360, (int)((int)(v1053)), (int)((int)(v1054)));
                            v1068 = (__int64)(v1035 + (__int64)32);
                            t14 = (__int64)((__int64)&*(int*)((char*)(v1068) + 8));
                            v1071 = (int)_InterlockedDecrement((long*)(t14));
                            t16 = (unsigned int)(v1071 & (unsigned int)1023);
                            if (t16 == (unsigned int)0) {
                                (*(__int64*)((char*)(v1068)));
                                ((vc0*)(v1068))->s1();
                            }
                        }
                        v1015 = (unsigned int)(v1015 + (unsigned int)1);
                    } while (v1015 < (unsigned int)*(int*)((char*)(v1014) + 48));
                }
            }
            v1086 = (unsigned int)(*(unsigned short*)((char*)(a0) + 26));
            v1011 = (unsigned int)(v1011 + (unsigned int)1);
        } while (v1011 < v1086);
    }
    v1090 = (unsigned int)((int)1);
    return (int)((int)(v1090));
}
}   // namespace f4m_141087c50

// @f4 0x141087d60
namespace f4m_141087d60 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found; // +0x0
    __int64 copy; // +0x8
};

int FUN_140023740(__int64, __int64);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    FUN_140023740((__int64)&handle, (__int64)&holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

int FUN_141087d60(__int64 a0)
{
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    __int64 v1016;
    __int64 v1017;
    unsigned int v1018;
    int v_lh0;
    __int64 v1024;
    __int64 v1033;
    __int64 v1034;
    unsigned int v1035;
    unsigned int v1037;
    __int64 v1038;
    unsigned int v1052;
    unsigned int v1055;
    __int64 t4;
    __int64 t8;
    unsigned int t10;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)(a0));
    v1009 = (unsigned int)((unsigned int)(v1007));
    if ((unsigned short)(v1007) < (unsigned short)*(unsigned short*)((char*)((__int64)(a0)) + 26)) {
        do {
            v1010 = (__int64)(*(__int64*)((char*)(v1008) + 16));
            v1011 = (unsigned int)(v1009);
            v1012 = (__int64)(*(__int64*)((char*)(v1010) + (v1011)*8));
            if (v1012 != (__int64)0) {
                v1013 = (unsigned int)((unsigned int)(v1007));
                if ((unsigned int)*(int*)((char*)(v1012) + 48) > v1013) {
                    do {
                        v1014 = (unsigned int)(v1013);
                        t4 = (__int64)(v1014 << (int)1);
                        v1016 = (__int64)(v1014 + t4);
                        v1017 = (__int64)(*(__int64*)((char*)(v1012) + 32));
                        v1018 = (unsigned int)(*(int*)((char*)(v1017) + (v1016)*8));
                        v_lh0 = (int)(v1018);
                        v1024 = GetSmartPointer((uint32_t)v_lh0);
                        v1033 = v1024;
                        if (v1033 != (__int64)0) {
                            v1034 = (__int64)(v1033 + (__int64)32);
                            v1035 = (unsigned int)((int)(-1));
                            t8 = (__int64)((__int64)&*(int*)((char*)(v1034) + 8));
                            v1037 = (int)_InterlockedDecrement((long*)(t8));
                            t10 = (unsigned int)(v1037 & (unsigned int)1023);
                            if (t10 == (unsigned int)0) {
                                v1038 = (__int64)(*(__int64*)((char*)(v1034)));
                                ((vc0*)(v1034))->s1();
                            }
                        }
                        v1013 = (unsigned int)(v1013 + (unsigned int)1);
                    } while (v1013 < (unsigned int)*(int*)((char*)(v1012) + 48));
                }
            }
            v1052 = (unsigned int)(*(unsigned short*)((char*)(v1008) + 26));
            v1009 = (unsigned int)(v1009 + (unsigned int)1);
        } while (v1009 < v1052);
    }
    v1055 = (unsigned int)((int)1);
    return (int)((int)(v1055));
}
}   // namespace f4m_141087d60

// @f4 0x141087f40
namespace f4m_141087f40 {
// src: PC_PDB_2019 0x141087f40

class Actor;
enum DETECTION_PRIORITY { DETECTION_HIGH = 3 };
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
    int RequestDetectionLevel(Actor* aIgnore, DETECTION_PRIORITY ePriority);
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseActor(Actor* p) {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

struct BSPointerHandle { unsigned int m_bits; };
extern "C" {
    bool FUN_140023740(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    int FUN_140daa580(Actor* aThis, Actor* aIgnore, unsigned int ePriority);
}
struct CombatMember { BSPointerHandle m_handle; uint8_t pad[0x14]; };
struct MemberArray { CombatMember* m_pData; uint8_t pad[8]; uint32_t m_uiCount; };
struct CombatGroup { uint8_t pad0[0x20]; MemberArray m_Members; };

extern "C" { extern Actor* DAT_145aa4388; }

struct ActorRef { Actor* p; };
struct ResultRef { unsigned int v; };
struct IndexRef { unsigned int v; };
struct W2 { unsigned int a; unsigned int b; };

// src: PC_PDB_2019 0x141087f40
unsigned int FUN_141087f40(CombatGroup const* aGroup, void const* arFunctor, Actor* apIgnoreMember)
{
    W2 result = { 1, 0 };
    unsigned int i = 0;
    for (; i < aGroup->m_Members.m_uiCount; ++i)
    {
        if (result.a != 1) break;
        BSPointerHandle handle = aGroup->m_Members.m_pData[i].m_handle;
        {
            NiPointer<Actor> spmember;
            FUN_140023740(handle, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p != apIgnoreMember)
                {
                    int level = DAT_145aa4388->RequestDetectionLevel(ar.p, DETECTION_HIGH);
                    result.a = (level <= 0) ? 1 : 0;
                }
                releaseActor(ar.p);
            }
        }
    }
    return result.a;
}
}   // namespace f4m_141087f40
