// src/f4staging/f4blk_1409e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <intrin.h>

// @f4 0x1409eb0d0
namespace f4m_1409eb0d0 {
struct Node_1409eb0d0
{
    char pad00[0x14];
    uint32_t value;
    char pad18[2];
    uint8_t type;
};

struct Holder_1409eb0d0
{
    Node_1409eb0d0** node;
};

struct Pair_1409eb0d0
{
    uint32_t first;
    uint32_t second;
};

struct Slot_1409eb0d0
{
    Node_1409eb0d0** target;
};

extern BSTArrayHeapAllocator DAT_145a5f940;
extern BSTArrayBase DAT_145a5f950;

void FUN_1409f0380(Node_1409eb0d0* node, Slot_1409eb0d0* slot);

int FUN_1409eb0d0(Holder_1409eb0d0* self, Node_1409eb0d0* other)
{
    if (other && other->type == 0x90)
    {
        Node_1409eb0d0* node = *self->node;
        if (node->type == 0x90)
        {
            uint32_t otherValue = other->value;
            uint32_t nodeValue = node->value;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145a5f940);
            uint32_t capacity = DAT_145a5f940.capacity;
            uint32_t index = DAT_145a5f950.AddUninitialized(functor, capacity, sizeof(Pair_1409eb0d0));
            Pair_1409eb0d0* element = &((Pair_1409eb0d0*)DAT_145a5f940.data)[index];
            if (element)
            {
                element->first = otherValue;
                element->second = nodeValue;
            }
        }
        else
        {
            Slot_1409eb0d0 slot = { &other };
            FUN_1409f0380(node, &slot);
        }
    }
    return 1;
}
}   // namespace f4m_1409eb0d0

// @f4 0x1409eb1a0
namespace f4m_1409eb1a0 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

struct ModEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t cFormType;
};

struct FormPair {
    uint32_t uiFirst;
    uint32_t uiSecond;

    FormPair(uint32_t a, uint32_t b) : uiFirst(a), uiSecond(b) {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <typename T1, typename T2>
    void Add(T1 aFirst, T2 aSecond) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + idx) T(aFirst, aSecond);
    }
};

extern BSTArray<FormPair> DAT_145a5f940;

struct BuildABotVisitor {
    ModEntry** ppOwnerMod;

    BSContainer::ForEachResult FUN_1409eb1a0(ModEntry* apRemovalMod) const;
};

// src: PC_PDB_2019 0x1409eb5e0
BSContainer::ForEachResult BuildABotVisitor::FUN_1409eb1a0(ModEntry* apRemovalMod) const {
    if (apRemovalMod && apRemovalMod->cFormType == 0x90) {
        uint32_t ownerID = (*ppOwnerMod)->uiFormID;
        uint32_t removalID = apRemovalMod->uiFormID;
        DAT_145a5f940.Add(ownerID, removalID);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409eb1a0

// @f4 0x1409eb240
namespace f4m_1409eb240 {
// src: reasoned name. A pair of 32-bit ids.
struct IdPair {
    IdPair(const IdPair& other) : first(other.first), second(other.second) {}

    uint32_t first;   // 00
    uint32_t second;  // 04
};

// A BSTArray of id pairs on the engine heap.
struct IdPairArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern IdPairArray DAT_145a5f940;  // the pairs already known (stored mirrored)
extern IdPairArray DAT_145a5f958;  // the pairs queued for adding

// src: reasoned name (a visitor callback). Queues the pair unless its mirror is already known; always asks
// for the next item.
uint32_t FUN_1409eb240(void* visitor, const IdPair* pair)
{
    uint32_t count = DAT_145a5f940.size;
    uint32_t second = pair->second;
    uint32_t first = pair->first;
    uint32_t index = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        const IdPair& known = static_cast<IdPair*>(DAT_145a5f940.data)[i];
        if (known.first == second && known.second == first) {
            index = i;
        }
    }
    if (index == static_cast<uint32_t>(-1)) {
        uint32_t capacity = DAT_145a5f958.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&DAT_145a5f958);
        uint32_t slot = DAT_145a5f958.AddUninitialized(allocator, capacity, sizeof(IdPair));
        if (slot != static_cast<uint32_t>(-1)) {
            new (&static_cast<IdPair*>(DAT_145a5f958.data)[slot]) IdPair(*pair);
        }
    }
    return 1;
}
}   // namespace f4m_1409eb240

// @f4 0x1409eb300
namespace f4m_1409eb300 {
// src: reasoned name. A pair of 32-bit values.
struct ValuePair300 {
    uint32_t first;
    uint32_t second;
};

void FUN_1409eb240(void* owner, ValuePair300* pair);  // the call

// src: reasoned name. Passes a copy of the pair to 0x1409eb240 with no owner.
void FUN_1409eb300(const ValuePair300* pair)
{
    ValuePair300 copy;
    copy.first = pair->first;
    copy.second = pair->second;
    FUN_1409eb240(0, &copy);
}
}   // namespace f4m_1409eb300

// @f4 0x1409eb350
namespace f4m_1409eb350 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0x2];
    unsigned char m1a; // +0x1a
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_143759a68[];
extern void* DAT_143759a88;
unsigned char FUN_1409f11f0(void*, void*, int, void*, void*, void*);
void FUN_1409f6000(void*);
void FUN_141b107a0(void*, int, int);

int FUN_1409eb350(Object2* apArg1, Object* apArg2)
{
    int tmp;
    unsigned char tmp2;
    int tmp3;
    char tmp4;
    if (apArg2 != 0 && apArg2->m1a == 0x90)
    {
        int value2 = apArg1->m0->m0;
        tmp = apArg2->m14;
        int value3 = apArg2->m14;
        tmp2 = value2;
        FUN_141b107a0(&tmp3, value3, 0);
        int value4 = tmp3;
        if ((FUN_1409f11f0(DAT_143759a68, DAT_143759a88, tmp3, &tmp, &tmp2, &tmp4)) == 0)
        {
            do
            {
                FUN_1409f6000(DAT_143759a68);
            } while ((FUN_1409f11f0(DAT_143759a68, DAT_143759a88, value4, &tmp, &tmp2, &tmp4)) == 0);
        }
    }
    return 1;
}
}   // namespace f4m_1409eb350

// @f4 0x1409eb420
namespace f4m_1409eb420 {
struct Entry_1409eb420
{
    void* key;                       
    Entry_1409eb420* next;           
};

struct Object_1409eb420
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint8_t unk18;                   
    uint8_t unk19;                   
    uint8_t type;                    
};

extern uint32_t DAT_143759afc;
extern uint32_t DAT_143759b00;
extern uint32_t DAT_143759b04;
extern uint8_t DAT_143759af8;
extern Entry_1409eb420* DAT_143759b08;
extern Entry_1409eb420* DAT_143759b18;

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1409f6110(uint8_t* table);

int FUN_1409eb420(void* context, Object_1409eb420* object)
{
    if (object == 0 || object->type != 4)
        return true;

    uint32_t hash;
    FUN_141b10830(&hash, object, 0);
    uint32_t h = hash;

    Entry_1409eb420* freeSlot = 0;
    for (;;)
    {
        Entry_1409eb420* table = DAT_143759b18;
        if (table == 0)
            goto grow;

        uint32_t mask = DAT_143759afc - 1;
        uint32_t index = h & mask;
        Entry_1409eb420* head = &table[index];

        if (head->next == 0)
        {
            Entry_1409eb420* sentinel = DAT_143759b08;
            head->key = object;
            head->next = sentinel;
            --DAT_143759b00;
            return true;
        }

        Entry_1409eb420* current = head;
        do
        {
            if (current->key == object)
                return true;
            current = current->next;
        } while (current != DAT_143759b08);

        if (DAT_143759b00 != 0)
            goto insert;

    grow:
        FUN_1409f6110(&DAT_143759af8);
        continue;

    insert:
        uint32_t hint = DAT_143759b04;
        do
        {
            hint = (hint - 1) & mask;
            DAT_143759b04 = hint;
            Entry_1409eb420* slot = &table[hint];
            if (slot->next == 0)
                freeSlot = slot;
        } while (freeSlot == 0);

        --DAT_143759b00;

        uint32_t rehash;
        FUN_141b10830(&rehash, head->key, 0);
        uint32_t newIndex = rehash & (DAT_143759afc - 1);
        Entry_1409eb420* target = &table[newIndex];

        if (head == target)
        {
            Entry_1409eb420* next = head->next;
            freeSlot->key = object;
            freeSlot->next = next;
            head->next = freeSlot;
        }
        else
        {
            Entry_1409eb420* previous = target;
            while (previous->next != head)
            {
                Entry_1409eb420** field = &previous->next;
                previous = *field;
            }
            memcpy_s(freeSlot, sizeof(Entry_1409eb420), head, sizeof(Entry_1409eb420));
            previous->next = freeSlot;
            head->next = DAT_143759b08;
            head->key = object;
        }
        return true;
    }
}
}   // namespace f4m_1409eb420

// @f4 0x1409eb5e0
namespace f4m_1409eb5e0 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

struct ModEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t cFormType;
};

struct FormPair {
    uint32_t uiFirst;
    uint32_t uiSecond;

    FormPair(uint32_t a, uint32_t b) : uiFirst(a), uiSecond(b) {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <typename T1, typename T2>
    void Add(T1 aFirst, T2 aSecond) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + idx) T(aFirst, aSecond);
    }
};

extern BSTArray<FormPair> DAT_145a5f940;

struct BuildABotVisitor {
    ModEntry** ppOwnerMod;

    BSContainer::ForEachResult FUN_1409eb5e0(ModEntry* apRemovalMod) const;
};

// src: PC_PDB_2019 0x1409eb5e0
BSContainer::ForEachResult BuildABotVisitor::FUN_1409eb5e0(ModEntry* apRemovalMod) const {
    if (apRemovalMod && apRemovalMod->cFormType == 0x90) {
        uint32_t ownerID = (*ppOwnerMod)->uiFormID;
        uint32_t removalID = apRemovalMod->uiFormID;
        DAT_145a5f940.Add(ownerID, removalID);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409eb5e0

// @f4 0x1409eb780
namespace f4m_1409eb780 {
struct SelectableEntry_1409e8490;

struct Form_1409eb780 {
    uint8_t unk00[0xc0];
    uint16_t unkC0;                 
};

struct List_1409eb780 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    void** items;                   
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;                 
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t index;                 
};

struct Context_1409eb780 {
    void** unk00;
    void** unk08;
    uint8_t* flag;                  
};

extern void* DAT_145a5f8a8;
extern void* DAT_145a5f8b0;

void* FUN_140569070(int type, uint16_t formId);
void* FUN_1409e9410(void* manager, void* form, uint8_t flag);
void FUN_1409e8490(SelectableEntry_1409e8490*, void*);
void FUN_14003bf70(void* target, Form_1409eb780* form, uint8_t flag, bool a, bool b);

int FUN_1409eb780(Context_1409eb780* context, Form_1409eb780* form, uint8_t flag)
{
    if (!FUN_140569070(2, form->unkC0))
        return 1;

    void* resolved = FUN_140569070(2, form->unkC0);
    void* list = FUN_1409e9410(DAT_145a5f8a8, resolved, flag);
    if (DAT_145a5f8b0 == list || list == 0)
        return 1;

    List_1409eb780* typedList = (List_1409eb780*)list;
    void* entry;
    if (typedList->index < typedList->count)
        entry = typedList->items[typedList->index];
    else
        entry = 0;

    if (entry == form)
        return 1;

    FUN_1409e8490(reinterpret_cast<SelectableEntry_1409e8490*>(list), form);

    void* current = *context->unk00;
    if (current != *context->unk08 && current != 0)
        FUN_14003bf70(current, form, flag, true, true);

    *context->flag = 1;
    return 1;
}
}   // namespace f4m_1409eb780

// @f4 0x1409eb870
namespace f4m_1409eb870 {
extern "C" {
    void FUN_1409e8db0(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t FUN_1409eb870(TargetObject* self, void* value) {
    if (value != nullptr) {
        FUN_1409e8db0(value, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_1409eb870

// @f4 0x1409ebaf0
namespace f4m_1409ebaf0 {
// src: PC_PDB_2019 0x1409ebaf0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_146542bd8[];
uint64_t FUN_1409ee610(uint64_t, uint64_t);
uint8_t* FUN_14003ca20(uint32_t);
uint8_t* FUN_1409f6830(uint8_t*);
uint8_t* FUN_141b97a10(uint8_t*, uint8_t*);

uint32_t FUN_1409ebaf0(uint64_t a0, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    uint8_t* r3;
    uint32_t t4;
    uint8_t* r5;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    uint8_t* r9;
    t0 = *(uint64_t*)(a1);
    r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40))(a1);
    t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40);
    if ((r1 != (uint64_t)0)) {
        r3 = FUN_141b97a10((uint8_t*)r1, DAT_146542bd8);
        if (((uint64_t)r3 != (uint64_t)0)) {
            t4 = *(uint32_t*)(r3 + 0x28);
            r5 = FUN_14003ca20(t4);
            if (((uint64_t)r5 == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8)))) {
                if ((*(uint8_t*)(r3 + 0x2c) == (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8) + 0x8))) {
                    FUN_1409ee610(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x10), r1);
                    return 0;
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        t6 = *(uint64_t*)(a1);
        r7 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x30))(a1);
        if ((r7 != (uint64_t)0)) {
            t8 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18);
            r9 = FUN_1409f6830((uint8_t*)t8);
            if (((uint64_t)r9 != (uint64_t)0)) {
                *(uint64_t*)(r9) = (uint64_t)a1;
                _InterlockedIncrement((long*)(a1 + 0x8));
                v0 = r9;
            } else {
                v0 = 0;
            }
            v1 = v0;
        } else {
            v1 = 0;
        }
        return 0;
    }
}
}   // namespace f4m_1409ebaf0

// @f4 0x1409ebfc0
namespace f4m_1409ebfc0 {
struct Context_1409ebfc0 {
    uint8_t unk00[0x1a];       
    uint8_t kind;              
};

struct Container_1409ebfc0 {
    void* unk00;               
    void** items;              
    void* unk10;               
    uint32_t count;            
    uint8_t unk1c[0x24];       
    void* selected;            
};

extern void* DAT_1459de238;
extern void* DAT_145a5f8a8;
extern void* DAT_145a5f8b0;

void* FUN_1409e9410(void* item, void* needle, uint8_t flags);
void FUN_1409ea470(Context_1409ebfc0* context);

void FUN_1409ebfc0(Context_1409ebfc0* context)
{
    void* needle = DAT_1459de238;
    if (needle == 0)
        return;

    Container_1409ebfc0* container = (*reinterpret_cast<Container_1409ebfc0**>(&DAT_145a5f8a8));
    if (container == 0)
        return;

    void* found = 0;
    void* saved = DAT_145a5f8b0;

    if (container->selected == needle) {
        found = container;
    } else {
        uint32_t count = container->count;
        uint32_t index = 0;
        if (count != 0) {
            do {
                if (found)
                    break;
                void* item = ((void**)container->items)[index];
                if (item)
                    found = FUN_1409e9410(item, needle, 0xff);
                ++index;
            } while (index < count);
        }
    }

    if (found == 0)
        return;

    DAT_145a5f8b0 = found;
    FUN_1409ea470(context->kind == 0x41 ? context : 0);
    DAT_145a5f8b0 = saved;
}
}   // namespace f4m_1409ebfc0
