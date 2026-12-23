// src/f4staging/f4blk_140410000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <intrin.h>

// @f4 0x140416000
namespace f4m_140416000 {
struct Filter_140416000 {
    virtual void v0();
    virtual bool Accepts(void* form, void* extra);
};

struct Context_140416000 {
    char pad[0x50];
    Filter_140416000 filter;
};

struct Source_140416000 {
    char pad[0x100];
    void* data;
};

struct Form_140416000 {
    char pad[0x18];
    uint16_t low : 5;
    uint16_t flaggedBit : 1;
};

bool FUN_14009b560(void* data);

struct Lambda_140416000 {
    Source_140416000& source;
    Context_140416000& context;
    Form_140416000*& out;
    int FUN_140416000(Form_140416000* form);
};

int Lambda_140416000::FUN_140416000(Form_140416000* form)
{
    int result = 1;
    if (form) {
        bool flagged = form->flaggedBit;
        if (flagged) {
            void* data = source.data;
            if (!FUN_14009b560(data) && context.filter.Accepts(form, 0)) {
                result = 0;
                out = form;
            }
        }
    }
    return result;
}
}   // namespace f4m_140416000

// @f4 0x140416140
namespace f4m_140416140 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
extern uint8_t DAT_145fff100[];
extern uint64_t DAT_146721b70;
void FUN_14280fd90(uint64_t, uint64_t);

uint64_t FUN_140416140(uint64_t argument1,int64_t *argument2)



{

  int64_t value1;

  

  if (argument2 != (int64_t *)0x0) {

    for (value1 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2)); value1 != 0;

        value1 = *(int64_t *)(value1 + 8)) {

      if (value1 == reinterpret_cast<uintptr_t>(DAT_145fff100)) {

        return 2;

      }

    }

    value1 = (*reinterpret_cast<const StoredCallback2*>((*argument2 + 0xa0)))((uint64_t)(argument2));

    if (value1 != 0) {

      FUN_14280fd90((uint64_t)(DAT_146721b70),(uint64_t)(value1));

    }

  }

  return 0;

}
}   // namespace f4m_140416140

// @f4 0x1404161b0
namespace f4m_1404161b0 {
extern char DAT_145fff100;
extern void* DAT_146721b70;

void FUN_14280fd90(void* owner, void* value);

// A node in the list returned by IThing::getFirstNode().
struct ListNode {
    void* unk00;
    ListNode* next;   // +0x08
};

// Interface whose third virtual slot yields the list head and whose twenty-first
// virtual slot yields the value handed to the notification routine.
struct IThing {
    virtual void slot00() = 0;
    virtual void slot08() = 0;
    virtual ListNode* getFirstNode() = 0;   // vtable +0x10
    virtual void slot18() = 0;
    virtual void slot20() = 0;
    virtual void slot28() = 0;
    virtual void slot30() = 0;
    virtual void slot38() = 0;
    virtual void slot40() = 0;
    virtual void slot48() = 0;
    virtual void slot50() = 0;
    virtual void slot58() = 0;
    virtual void slot60() = 0;
    virtual void slot68() = 0;
    virtual void slot70() = 0;
    virtual void slot78() = 0;
    virtual void slot80() = 0;
    virtual void slot88() = 0;
    virtual void slot90() = 0;
    virtual void slot98() = 0;
    virtual void* getValue() = 0;           // vtable +0xa0
};

extern "C" int FUN_1404161b0(IThing* thing)
{
    if (!thing)
        return 0;

    ListNode* node = thing->getFirstNode();
    while (node) {
        if (node == (ListNode*)&DAT_145fff100)
            return 2;
        node = node->next;
    }

    void* value = thing->getValue();
    if (value)
        FUN_14280fd90(DAT_146721b70, value);
    return 0;
}
}   // namespace f4m_1404161b0

// @f4 0x140416260
namespace f4m_140416260 {
class DispatchInterface140416260_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140d58ae0(uint64_t, uint64_t);
uint64_t FUN_140d6fdc0(uint64_t);
uint64_t FUN_140e783c0(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d5010;
extern uint64_t DAT_145ac64f0;

uint32_t FUN_140416260(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140416260_16*>(arg2)->Invoke();
    if (!(callResult1 == 0)) {
        const uint64_t value3 = DAT_1458d5010;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        if (!(value4 != value3)) {
            const uint64_t value5 = DAT_145ac64f0;
            FUN_140d58ae0(value5, arg2);
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7);
            if (!(value8 == 0)) {
                const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + 0x300);
                if (!(value9 == 0)) {
                    const uint64_t callResult3 = FUN_140d6fdc0(value8);
                    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value11);
                    FUN_140e783c0(value9, value12, callResult3);
                    return 0;
                }
                return 0;
            }
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140416260

// @f4 0x1404162f0
namespace f4m_1404162f0 {
struct NiAVObject;
struct BSClothExtraData;

// bhkNPCollisionObject; flag word at +0x18  // src: PDB 1.10.155
struct bhkNPCollisionObject
{
    char Reserved[0x18];
    unsigned short m_uFlags_Flags;
};

extern unsigned char DAT_146544208[];

// bhkNPCollisionObject::GetbhkNPCollisionObject  // src: PDB 1.10.155
bhkNPCollisionObject* FUN_141d7f370(NiAVObject* apObj);

// bhkNPCollisionObject::ReleaseSystemInstance  // src: PDB 1.10.155
void FUN_141d81840(bhkNPCollisionObject* apObj);

// NiObjectNET::GetExtraData  // src: PDB 1.10.155
BSClothExtraData* FUN_141b97a10(NiAVObject* apObj, const unsigned char* arType);

// BSClothExtraData::SetWorld  // src: PDB 1.10.155
void FUN_141da6c30(BSClothExtraData* apExtraData, void* apWorld);

__int64 FUN_1404162f0(void* aThis, NiAVObject* apObj)
{
    bhkNPCollisionObject* collision = FUN_141d7f370(apObj);
    if (collision != nullptr)
    {
        FUN_141d81840(collision);
        collision->m_uFlags_Flags |= 0x80;
    }
    BSClothExtraData* extraData = FUN_141b97a10(apObj, DAT_146544208);
    if (extraData != nullptr)
        FUN_141da6c30(extraData, nullptr);
    return 0;
}
}   // namespace f4m_1404162f0

// @f4 0x140416350
namespace f4m_140416350 {
extern "C" void* FUN_141d7f370(void* self);
extern "C" void FUN_141d81840(void* self);
extern "C" void* FUN_141b97a10(void* self, void* name);
extern "C" void FUN_141da6c30(void* self, uint32_t flags);
extern "C" void* DAT_146544208;

struct Cls_140416350 {
    uint8_t unk00[0x18];
    uint16_t flags18;
};

extern "C" uint32_t FUN_140416350(void* self)
{
    void* obj = FUN_141d7f370(self);
    if (obj != nullptr) {
        FUN_141d81840(obj);
        reinterpret_cast<Cls_140416350*>(obj)->flags18 |= 0x80;
    }
    void* found = FUN_141b97a10(self, &DAT_146544208);
    if (found != nullptr) {
        FUN_141da6c30(found, 0);
    }
    return 0;
}
}   // namespace f4m_140416350

// @f4 0x1404163c0
namespace f4m_1404163c0 {
struct SceneObject;
struct SceneNode;
struct Geometry;

struct SceneObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    virtual void GetType();
    virtual void AsObject();
    virtual SceneNode* AsNode();
};

struct SceneNode
{
    unsigned char sceneState[0x128];
    SceneObject** children;
    uint16_t capacity;
    uint16_t childLimit;
};

extern char DAT_146542ba8;
void* FUN_141b97a10(SceneObject* object, const void* type);
Geometry* FUN_141d7f370(SceneObject* object);
bool FUN_141d80ae0(Geometry* geometry);

bool FUN_1404163c0(SceneObject* object, bool allowGeometry)
{
    const bool includeGeometry = allowGeometry || (object && FUN_141b97a10(object, &DAT_146542ba8));
    Geometry* geometry = FUN_141d7f370(object);
    if (includeGeometry && geometry && !FUN_141d80ae0(geometry))
        return true;

    bool found = false;
    SceneNode* node = object->AsNode();
    if (node)
    {
        unsigned visitResult = 1;
        uint32_t index = 0;
        do
        {
            if (index >= node->childLimit)
                break;
            SceneObject* child = node->children[index];
            if (child)
            {
                found = FUN_1404163c0(child, includeGeometry);
                visitResult = found ? 0 : 1;
            }
            ++index;
        }
        while (visitResult == 1);
    }
    return found;
}
}   // namespace f4m_1404163c0

// @f4 0x1404164c0
namespace f4m_1404164c0 {
extern "C" uint8_t FUN_1404163c0(void* self, uint8_t value);

struct FUN_1404164c0_Struct {
    uint8_t* unk00;
    uint8_t* unk08;
};

extern "C" bool FUN_1404164c0(FUN_1404164c0_Struct* self, void* param)
{
    if (param != nullptr) {
        uint8_t* p = self->unk08;
        uint8_t result = FUN_1404163c0(param, *p);
        *self->unk00 = result;
    }
    return *self->unk00 == 0;
}
}   // namespace f4m_1404164c0

// @f4 0x140416530
namespace f4m_140416530 {
extern "C" uint32_t FUN_140416530(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** slot = *reinterpret_cast<void***>(p);
    if (*slot == nullptr) {
        *slot = arg;
    }
    uint32_t* counter = *reinterpret_cast<uint32_t**>(p + 8);
    ++(*counter);
    void** vtable = *reinterpret_cast<void***>(arg);
    void* ctx = **reinterpret_cast<void***>(p + 0x10);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0x168 / 8]);
    fn(arg, ctx);
    return 0;
}
}   // namespace f4m_140416530

// @f4 0x140416590
namespace f4m_140416590 {
// src: PC_PDB_2019 0x140416590

class bhkWorld;
class NiAVObject {
public:
    char pad00[0x28];
    NiAVObject* m_next;
    char pad30[0xd0];
    void* m_body;
};

struct EntryHolder {
    char pad00[0x10];
    NiAVObject* m_instance;
};

class bhkNPCollisionObject : public EntryHolder {
public:
    bool IsCompoundBody() const;
};

namespace bhkUtilFunctions {
    void SyncInstanceTo3d(NiAVObject&, bhkWorld*);
}

bool HasWantedEntry(EntryHolder*);

typedef struct : BSScrapArrayAllocator, BSTArrayBase {
} ScrapArray;

typedef struct {
    bhkWorld* world;
} WorldHolder;

typedef struct {
    WorldHolder* worldHolder;
    BSSimpleList<bhkNPCollisionObject*>* first;
    BSSimpleList<NiAVObject*>* stop;
    ScrapArray* array;
} Callback;

typedef struct {
    void* result;
    bhkNPCollisionObject* object;
} ArrayEntry;

extern "C" int FUN_140416590(Callback* self, bhkNPCollisionObject* apColObj)
{
    bhkWorld* world = self->worldHolder->world;
    bhkUtilFunctions::SyncInstanceTo3d(*apColObj->m_instance, world);

    if (apColObj == self->first->m_item)
        goto out;
    if (HasWantedEntry(apColObj))
        goto out;
    if (apColObj->IsCompoundBody())
        goto out;

    void* result = 0;
    NiAVObject* current = apColObj->m_instance->m_next;
    while (current) {
        if (current == self->stop->m_item->m_next)
            break;
        if (result)
            break;
        void* body = current->m_body;
        if (body) {
            void** vtable = *(void***)body;
            result = ((void* (*)(void*))vtable[25])(body);
        }
        current = current->m_next;
    }
    if (!result)
        result = self->first->m_item;

    {
        ScrapArray* array = self->array;
        uint32_t index = ((BSTArrayBase*)((char*)array + 0x18))->AddUninitialized(
            (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(
                static_cast<BSScrapArrayAllocator*>(array))), array->capacity, 0x10);
        ArrayEntry* item = (ArrayEntry*)array->data + index;
        if (item) {
            item->result = result;
            item->object = apColObj;
        }
    }
out:
    return false;
}
}   // namespace f4m_140416590

// @f4 0x140416710
namespace f4m_140416710 {
// src: PC_PDB_2019 0x140416710 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146721b70;
bool FUN_140408660(uint8_t*);
uint8_t* FUN_14280f280(uint8_t*, uint8_t*, bool);

uint32_t FUN_140416710(uint64_t a0, uint8_t* a1)
{
    uint8_t* v0;
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    bool r3;
    uint64_t t4;
    uint8_t* r5;
    if (((uint64_t)a1 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0xa0))(a1);
        t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0xa0);
        if ((r1 != (uint64_t)0)) {
            if (((uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0)) + 0xc2) & (uint8_t)0x1) != (uint8_t)0x0)) {
                ((uint64_t (*)(uint64_t, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r1) + 0x168))(r1, (uint8_t)0x1);
                return 0;
            } else {
                r3 = FUN_140408660(a1);
                if (((uint8_t)r3 != (uint8_t)0x0)) {
                    t4 = DAT_146721b70;
                    r5 = FUN_14280f280((uint8_t*)t4, (uint8_t*)r1, true);
                    v0 = r5;
                } else {
                    v0 = 0;
                }
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_140416710

// @f4 0x1404167b0
namespace f4m_1404167b0 {
class Inner_1404167b0 {
public:
    virtual void B0();
    virtual void B1();
    virtual void B2();
    virtual void B3();
    virtual void B4();
    virtual void B5();
    virtual void B6();
    virtual void B7();
    virtual void B8();
    virtual void B9();
    virtual void B10();
    virtual void B11();
    virtual void B12();
    virtual void B13();
    virtual void B14();
    virtual void B15();
    virtual void B16();
    virtual void B17();
    virtual void B18();
    virtual void B19();
    virtual void B20();
    virtual void B21();
    virtual void B22();
    virtual void B23();
    virtual void B24();
    virtual void B25();
    virtual void B26();
    virtual void B27();
    virtual void B28();
    virtual void B29();
    virtual void B30();
    virtual void B31();
    virtual void B32();
    virtual void B33();
    virtual void B34();
    virtual void B35();
    virtual void B36();
    virtual void B37();
    virtual void B38();
    virtual void B39();
    virtual void B40();
    virtual void B41();
    virtual void B42();
    virtual void B43();
    virtual void B44();
    virtual void Apply(int value);          // 0x168
};

class Outer_1404167b0 {
public:
    virtual void A0();
    virtual void A1();
    virtual void A2();
    virtual void A3();
    virtual void A4();
    virtual void A5();
    virtual void A6();
    virtual void A7();
    virtual void A8();
    virtual void A9();
    virtual void A10();
    virtual void A11();
    virtual void A12();
    virtual void A13();
    virtual void A14();
    virtual void A15();
    virtual void A16();
    virtual void A17();
    virtual void A18();
    virtual void A19();
    virtual Inner_1404167b0* GetInner();    // 0xa0
};

struct Manager_1404167b0;
extern Manager_1404167b0* DAT_146721b70;

void FUN_14280f280(Manager_1404167b0* manager, Inner_1404167b0* inner, bool flag);

struct Handler_1404167b0 {
    int FUN_1404167b0(Outer_1404167b0* outer);
};

int Handler_1404167b0::FUN_1404167b0(Outer_1404167b0* outer)
{
    if (outer) {
        Inner_1404167b0* inner = outer->GetInner();
        if (inner) {
            inner->Apply(0);
            FUN_14280f280(DAT_146721b70, inner, true);
        }
    }
    return 0;
}
}   // namespace f4m_1404167b0

// @f4 0x140416810
namespace f4m_140416810 {
struct Part;

// The owning object's virtual interface: slot 0x14 returns its part.  src: reasoned name
struct OwnerVtable {
    void* unused00[0x14];
    Part* (*getPart)(void* self);  // +0xa0
};

// An object that hands out its part.  src: reasoned name
struct Owner {
    OwnerVtable* vtable;  // +0x00
};

// The part's virtual interface: slot 0x2d configures it.  src: reasoned name
struct PartVtable {
    void* unused00[0x2d];
    void (*configure)(Part* self, uint32_t value);  // +0x168
};

// A part owned by another object.  src: reasoned name
struct Part {
    PartVtable* vtable;  // +0x00
};

extern "C" void* DAT_146721b70;
extern "C" void FUN_14280f280(void* manager, Part* part, bool flag);

// Resets the owner's part and reports it to the manager.  src: reasoned name
int ResetPart(Owner* owner)
{
    if (owner == NULL)
        goto done;

    {
        Part* part = owner->vtable->getPart(owner);
        if (part != NULL) {
            part->vtable->configure(part, 0);
            FUN_14280f280(DAT_146721b70, part, true);
        }
    }

done:
    return 0;
}
}   // namespace f4m_140416810

// @f4 0x140416880
namespace f4m_140416880 {
extern void *DAT_146721b70;
extern void FUN_14280fd90(void *manager, void *resource);
// src: reasoned — processes an optional object's virtual resource and returns
// zero.
uint32_t ProcessOptionalVirtualResource(void *context, void *object) {
  (void)context;
  if (object) {
    typedef void *(*GetResource)(void *);
    GetResource *methods = *static_cast<GetResource **>(object);
    void *resource = methods[20](object);
    if (resource)
      FUN_14280fd90(DAT_146721b70, resource);
  }
  return 0;
}
}   // namespace f4m_140416880

// @f4 0x1404168c0
namespace f4m_1404168c0 {
class DispatchInterface1404168c0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14280fd90(uint64_t, uint64_t);

extern uint64_t DAT_146721b70;

uint32_t FUN_1404168c0(uint64_t arg1)
{
    if (arg1 == 0) {
        return 0;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1404168c0_c*>(arg1)->Invoke();
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value3 = DAT_146721b70;
    FUN_14280fd90(value3, callResult1);
    return 0;
}
}   // namespace f4m_1404168c0

// @f4 0x140416920
namespace f4m_140416920 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void* vf20(Object*);
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};


unsigned int FUN_140416920(Object2* apArg1, Object* apArg2)
{
    void* value2;
    if (apArg2 != 0)
    {
        void* result = apArg2->vf20(apArg2);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    apArg1->m0->m0 = value2;
    return (apArg1->m0->m0 != 0);
}
}   // namespace f4m_140416920

// @f4 0x140416970
namespace f4m_140416970 {
class FUN_140416970_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168
};

// Reasoned: clears the object's state (virtual 0x168, false); returns 0 (the owner is not used).
struct FUN_140416970_Owner
{
    uint32_t FUN_140416970(FUN_140416970_Object* object);
};

uint32_t FUN_140416970_Owner::FUN_140416970(FUN_140416970_Object* object)
{
    object->SetState(false);
    return 0;
}
}   // namespace f4m_140416970

// @f4 0x140416990
namespace f4m_140416990 {
// Reasoned: calls virtual 0x168 with false; returns 0.
class FUN_140416990_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168

    uint32_t FUN_140416990();
};

uint32_t FUN_140416990_Object::FUN_140416990()
{
    SetState(false);
    return 0;
}
}   // namespace f4m_140416990

// @f4 0x1404169d0
namespace f4m_1404169d0 {
extern "C" uint32_t FUN_1404169d0(void** self, void* obj)
{
    void* result;
    if (obj != nullptr) {
        void** vtable = *static_cast<void***>(obj);
        typedef void* (__fastcall *Fn)(void*);
        result = reinterpret_cast<Fn>(vtable[0x14])(obj);
    } else {
        result = nullptr;
    }
    void** slot = static_cast<void**>(*self);
    *slot = result;
    void** slot2 = static_cast<void**>(*self);
    return (*slot2 != nullptr) ? 1U : 0U;
}
}   // namespace f4m_1404169d0

// @f4 0x140416a20
namespace f4m_140416a20 {
class FUN_140416a20_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168
};

// Reasoned: sets the object's state (virtual 0x168, true); returns 0 (the owner is not used).
struct FUN_140416a20_Owner
{
    uint32_t FUN_140416a20(FUN_140416a20_Object* object);
};

uint32_t FUN_140416a20_Owner::FUN_140416a20(FUN_140416a20_Object* object)
{
    object->SetState(true);
    return 0;
}
}   // namespace f4m_140416a20

// @f4 0x140416a40
namespace f4m_140416a40 {
// Reasoned: calls virtual 0x168 with true; returns 0.
class FUN_140416a40_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168

    uint32_t FUN_140416a40();
};

uint32_t FUN_140416a40_Object::FUN_140416a40()
{
    SetState(true);
    return 0;
}
}   // namespace f4m_140416a40

// @f4 0x140416b50
namespace f4m_140416b50 {
class ActorValueInfo;
class NiAVObject;
class TESObjectCELL;
class BGSInventoryList;

// Only the TESForm base is used here.
class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
};
struct LOADED_REF_DATA;


// src: PC_PDB_2019 (NiPoint3A: a 16-byte aligned NiPoint3)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float w;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;                     // 0x00
    NiPoint3A Location;                  // 0x10
    TESBoundObject* pObjectReference;    // 0x20
};

class BSSoundHandle
{
public:
    BSSoundHandle() : uiID((unsigned int)-1), bAssumeSuccess(false), eState(0) {}

    bool FUN_141ac81f0() const;   // BSSoundHandle::GetSoundType (no map name)
    bool IsPlaying() const;
    bool IsPaused() const;
    bool Release(bool abWaitForStop);
    bool SetPosition(const NiPoint3& arPos);
    bool SetBeamEnd(const NiPoint3& arPos);
    void SetObjectToFollow(NiAVObject* apObject);
    bool FadeInPlay(unsigned short ausFadeMS);

    unsigned int uiID;      // 0x0
    bool bAssumeSuccess;    // 0x4
    char eState;            // 0x5
};

class ExtraDataList
{
public:
    bool GetSound(BSSoundHandle& arHandle) const;
    void SetSound(const BSSoundHandle& arHandle);
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// Only the sound descriptor base at +0x20 is modelled.
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

class BSAudioManager
{
public:
    static BSAudioManager& FUN_141ac9a70();   // BSAudioManager::QPlatformInstance (no map name)
    float GetListenerDistance(const NiPoint3& arPos) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

// src: PC_PDB_2019 vtable bases of TESObjectREFR
class BSHandleRefObject : public NiRefObject {};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// src: PC_PDB_2019 inheritance and vtable size, with unresolved slots retained
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual bool IsDismembermentExempt() const; // src: reasoned from the dismemberment exclusion
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), reasoned name
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual void UnresolvedSlot161();
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual bool IsDead(bool countEssentialDown) const; // src: PC_PDB_2019 0x14040f520
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();

public:
    TESObjectCELL* pParentCell;                   // 0xb8
    OBJ_REFR data;                                // 0xc0
    LOADED_REF_DATA* pLoadedData;                 // 0xf0
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;   // 0x100
    unsigned short usRefScale;                    // 0x108
    unsigned char eModelState;                    // 0x10a
    bool bPredestroyed;                           // 0x10b
};

class TESSound
{
public:
    static bool CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arStart, NiPoint3A& arEnd);
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO (no map name)

const BGSSoundDescriptorForm* FUN_140416a70(const TESObjectREFR& arRef);   // `anonymous namespace'::GetSoundForBaseObj

namespace
{
// src: PC_PDB_2019 0x140416b50
void StartLoopingSoundOnRefr(TESObjectREFR& arRef, unsigned short aFadeMS)
{
    BSSoundHandle hcurrSound;
    if (arRef.spExtraList->GetSound(hcurrSound) && hcurrSound.FUN_141ac81f0() && (hcurrSound.IsPlaying() || hcurrSound.IsPaused()))
        return;

    const BGSSoundDescriptorForm* pSound = FUN_140416a70(arRef);
    if (pSound)
    {
        hcurrSound.Release(true);
        float offset = BSAudioManager::FUN_141ac9a70().GetListenerDistance(arRef.data.Location);
        const ENUM_FORM_ID eBaseType = (ENUM_FORM_ID)arRef.data.pObjectReference->cFormType;
        BSAudioManager::FUN_141ac9a70().GetSoundHandle(hcurrSound, *pSound, offset, 0, 0);

        NiPoint3A beamPos[2];
        beamPos[0] = DAT_145c08da0;
        beamPos[1] = DAT_145c08da0;
        hcurrSound.bAssumeSuccess = true;
        if (TESSound::CalcBeamData(arRef, beamPos[0], beamPos[1]))
        {
            hcurrSound.SetPosition(beamPos[0]);
            hcurrSound.SetBeamEnd(beamPos[1]);
        }
        else
        {
            hcurrSound.SetPosition(arRef.data.Location);
        }
        if (eBaseType == 0x22)   // a light (LIGH) follows its reference's 3D
            hcurrSound.SetObjectToFollow(arRef.Get3D());
        hcurrSound.FadeInPlay(aFadeMS);
        arRef.spExtraList->SetSound(hcurrSound);
    }
}
}
}   // namespace f4m_140416b50

// @f4 0x140416d10
namespace f4m_140416d10 {
struct BSReadWriteLock
{
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140416d10
{
    explicit BSAutoWriteLock_140416d10(BSReadWriteLock* l) throw() : lock(l) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_140416d10() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Handle_140416d10
{
    uint32_t id;
    uint8_t flags0;
    uint8_t flags1;
};

struct Set_140416d10
{
    bool FUN_1400804c0(uint8_t id) throw();
};

struct ExtraDataList_140416d10
{
    uint8_t pad00[8];
    Set_140416d10 set;          // 0x08
    uint8_t pad[0x20 - 0x09];
    BSReadWriteLock lock;       // 0x20
};

bool FUN_14008b4a0(ExtraDataList_140416d10* list, Handle_140416d10* out) throw();
bool FUN_141ac81f0(Handle_140416d10* h) throw();
bool FUN_141ac82c0(Handle_140416d10* h) throw();
void FUN_141ac88c0(Handle_140416d10* h, int v) throw();
void FUN_141ac8a60(Handle_140416d10* h, uint16_t v) throw();

struct Owner_140416d10
{
    uint8_t pad[0x100];
    ExtraDataList_140416d10* list;

    void FUN_140416d10(uint16_t value);
};

void Owner_140416d10::FUN_140416d10(uint16_t value)
{
    Handle_140416d10 h;
    h.id = 0xffffffff;
    h.flags0 = 0;
    h.flags1 = 0;
    if (FUN_14008b4a0(list, &h))
    {
        if (FUN_141ac81f0(&h))
        {
            if (FUN_141ac82c0(&h))
                FUN_141ac88c0(&h, 0);
            else
                FUN_141ac8a60(&h, value);
        }
        ExtraDataList_140416d10* l = list;
        BSAutoWriteLock_140416d10 guard(&l->lock);
        l->set.FUN_1400804c0(0x4e);
    }
}
}   // namespace f4m_140416d10

// @f4 0x140416e90
namespace f4m_140416e90 {
extern "C" void FUN_140416dc0(uint32_t param_rcx, uint32_t* param_rdx, void* param_r8, void* param_r9);

void FUN_140416e90(void* param_rcx, void* param_rdx, void* param_r8)
{
    uint32_t param_rcx_val = *(uint32_t*)param_rcx;
    void* param_r9_val = param_r8;
    uint32_t out_val = param_rcx_val;

    FUN_140416dc0(0, &out_val, param_rdx, param_r9_val);
}
}   // namespace f4m_140416e90

// @f4 0x140416ed0
namespace f4m_140416ed0 {
class TESObjectREFR;

// The handle-refcount base's virtual table; slot 1 releases it.
// src: reasoned name
struct BaseVTable {
    void* m_pad000;
    void (*m_pMethod1)(void* self);   // +0x08
};

// src: reasoned name
struct Base {
    BaseVTable* m_pVTable;      // +0x00
    volatile long m_refCount;   // +0x08
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR {
public:
    uint8_t m_pad000[0x20];
    Base m_handleRef;           // +0x20
};

// src: reasoned name
class Handle {
public:
    uint32_t m_uValue;          // +0x00
};

// src: shared NiPointer
template <class T>
class NiPointer {
public:
    T* m_pObject;               // +0x00
    NiPointer() : m_pObject(0) {}
};

// bool GetSmartPointer(handle, NiPointer&).  src: traced callee 0x14000ab60
extern "C" bool FUN_14000ab60(Handle& aHandle, NiPointer<TESObjectREFR>& apResult);

// The object's per-frame update with a 16-bit flag.  src: traced callee 0x140416d10
extern "C" void FUN_140416d10(TESObjectREFR* apObject, unsigned short auiFlags);

// src: PC_PDB_2019 0x140416ed0 (<lambda_d477fbaf...>::operator())
struct Lambda {
    int operator()(Handle& aRefHndl, unsigned int auiExtra) const;
};

// Resolves the reference, runs its update and releases the handle reference.
//
// The second parameter is unused in the body, but it is load-bearing: a lambda
// operator() with two declared parameters makes cl reserve the incoming r8
// home slot, which is what moves the `spref` local from rsp+0x40 to the game's
// rsp+0x48.  With one declared parameter the whole body is identical except
// that the local sits one slot lower.
int Lambda::operator()(Handle& aRefHndl, unsigned int auiExtra) const
{
    NiPointer<TESObjectREFR> spref;
    FUN_14000ab60(aRefHndl, spref);

    TESObjectREFR* p = spref.m_pObject;
    if (p)
    {
        FUN_140416d10(p, 0);

        Base* b = &p->m_handleRef;
        if ((_InterlockedDecrement(&b->m_refCount) & 0x3ff) == 0)
            b->m_pVTable->m_pMethod1(b);
    }

    return 1;
}
}   // namespace f4m_140416ed0
