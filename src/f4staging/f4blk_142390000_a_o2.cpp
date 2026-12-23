// src/f4staging/f4blk_142390000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x14239a020
namespace f4m_14239a020 {
struct FUN_14239a020_Item
{
    uint8_t unk00[0x1c];
    bool    active; // 0x1c
    uint8_t unk1d[3];
    uint8_t flags;  // 0x20
};

// Reasoned: whether two items are the same and not an active flagged one.
struct FUN_14239a020_Object
{
    bool FUN_14239a020(const FUN_14239a020_Item* a, const FUN_14239a020_Item* b) const;
};

bool FUN_14239a020_Object::FUN_14239a020(const FUN_14239a020_Item* a, const FUN_14239a020_Item* b) const
{
    if (a != b)
        return false;
    if (!a)
        return true;
    return !((a->flags & 4) && a->active);
}
}   // namespace f4m_14239a020

// @f4 0x14239a050
namespace f4m_14239a050 {
class FUN_14239a050_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
};

// Reasoned: calls virtual 0x8 on the object, if any (the owner is not used).
struct FUN_14239a050_Owner
{
    void FUN_14239a050(FUN_14239a050_Object* object);
};

void FUN_14239a050_Owner::FUN_14239a050(FUN_14239a050_Object* object)
{
    if (object)
        object->Unk01();
}
}   // namespace f4m_14239a050

// @f4 0x14239a070
namespace f4m_14239a070 {
// Does nothing (an empty override or callback).
void FUN_14239a070()
{
}
}   // namespace f4m_14239a070

// @f4 0x14239a080
namespace f4m_14239a080 {
void FUN_14210ebf0(void*);

void FUN_14239a080(void*, void* object)
{
    if (object != 0) {
        FUN_14210ebf0(object);
    }
}
}   // namespace f4m_14239a080

// @f4 0x14239a260
namespace f4m_14239a260 {
struct StringData
{
    void* storage;
    uint32_t referenceCount;
};

struct StringHandle
{
    StringData* data;
};

struct Resource;

extern StringHandle DAT_143873020;
void FUN_14210ebf0(Resource* resource) throw();

struct StringReference
{
    StringHandle* handle;

    StringReference(const StringReference& source) throw() : handle(source.handle)
    {
        if (handle != &DAT_143873020)
            ++handle->data->referenceCount;
    }
};

struct ResourceReference
{
    Resource* resource;

    ResourceReference(const ResourceReference& source) throw()
    {
        if (source.resource)
            FUN_14210ebf0(source.resource);
        resource = source.resource;
    }
};

struct ResourceBinding
{
    StringReference name;
    ResourceReference resource;
};

void FUN_14239a260(ResourceBinding* destination, const ResourceBinding& source)
{
    new (destination) ResourceBinding(source);
}
}   // namespace f4m_14239a260

// @f4 0x14239a300
namespace f4m_14239a300 {
uint64_t FUN_14233f900(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

extern unsigned char DAT_143873020[];

uint64_t FUN_14239a300(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        if (value2 == reinterpret_cast<uintptr_t>(DAT_143873020)) {
            return reinterpret_cast<uintptr_t>(DAT_143873020);
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        return FUN_14233f900(value3);
    }
    FUN_14210ec90(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value3 == reinterpret_cast<uintptr_t>(DAT_143873020)) {
        return reinterpret_cast<uintptr_t>(DAT_143873020);
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
    return FUN_14233f900(value4);
}
}   // namespace f4m_14239a300

// @f4 0x14239a350
namespace f4m_14239a350 {
// An array of 16-byte entries destroyed from the last to the first: each entry releases its object at +8 (when
// set) and then its shared data block at +0 unless it is the global empty block.
struct SharedData_14239a350
{
	void* m_payload;
};

void FUN_14210ec90(void* a_object);
void FUN_14233f900(void* a_payload);

extern SharedData_14239a350 DAT_143873020;

struct Entry_14239a350
{
	SharedData_14239a350* m_data;
	void* m_object;

	~Entry_14239a350()
	{
		if (m_object)
			FUN_14210ec90(m_object);
		if (m_data != &DAT_143873020)
			FUN_14233f900(m_data->m_payload);
	}
};

void FUN_14239a350(Entry_14239a350* a_entries, unsigned long long a_count)
{
	a_entries += a_count - 1;
	for (unsigned long long i = 0; i < a_count; ++i, --a_entries)
		a_entries->~Entry_14239a350();
}
}   // namespace f4m_14239a350

// @f4 0x14239a3c0
namespace f4m_14239a3c0 {
struct Context_14239a3c0
{
    void* object;
    void* extra;
};

class Visitor_14239a3c0
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void Visit(Context_14239a3c0* context);     // slot 33 (+0x108)
};

struct Part_14239a3c0 { uint8_t bytes[0x10]; };

class Object_14239a3c0
{
public:
    void FUN_14239a3c0(Visitor_14239a3c0* visitor);

    uint8_t pad00[0x38];
    Part_14239a3c0 part38;          // 0x38
    Part_14239a3c0 part48;          // 0x48
};

void Object_14239a3c0::FUN_14239a3c0(Visitor_14239a3c0* visitor)
{
    Context_14239a3c0 context;
    Part_14239a3c0* p = &part38;
    if (p)
        p = &part48;
    context.object = p;
    context.extra = 0;
    visitor->Visit(&context);
}
}   // namespace f4m_14239a3c0

// @f4 0x14239a400
namespace f4m_14239a400 {
// Scaleform::Render::ComplexPrimitiveBundle::Draw - queues each visible instance
// with the render HAL, skipping consecutive entries that share a mesh.  // src: PDB 1.10.155

struct ScaleformMesh;

struct MeshPtr {
    ScaleformMesh* pObject;
};

struct InstanceEntry {
    void* reserved;
    MeshPtr mesh;
};

struct InstanceArray {
    InstanceEntry* data;
    uint64_t size;
};

struct QueueItem {
    void* interfacePtr;
    uint64_t index;
};

struct HALVTable {
    char reserved[0x108];
    void (*draw)(void* hal, const QueueItem* item);
};

struct HAL {
    HALVTable* vtbl;
};

struct ComplexPrimitiveBundle {
    char reserved[0x38];
    void* interfacePtr;
    InstanceArray instances;
};

void FUN_14239a400(ComplexPrimitiveBundle* bundle, HAL* hal)
{
    uint64_t size = bundle->instances.size;
    uint64_t index = 0;
    if (size != 0)
    {
        void* iface = &bundle->interfacePtr;

        do
        {
            QueueItem item;
            item.interfacePtr = iface;
            item.index = index;
            hal->vtbl->draw(hal, &item);

            ScaleformMesh* pObject = bundle->instances.data[index].mesh.pObject;
            uint64_t count = bundle->instances.size - 1;
            if (index < count)
            {
                MeshPtr* mesh = &bundle->instances.data[index + 1].mesh;
                do
                {
                    if (mesh->pObject != pObject)
                        break;
                    ++index;
                    mesh += 2;
                } while (index < count);
            }
            ++index;
        } while (index < size);
    }
}
}   // namespace f4m_14239a400

// @f4 0x14239a4b0
namespace f4m_14239a4b0 {
// The member's two bases; the second sits at 0x10.
struct BaseA_14239a4b0
{
    void* unk00;
    void* unk08;
};

struct BaseB_14239a4b0
{
    void* unk00;
};

struct Member_14239a4b0 : BaseA_14239a4b0, BaseB_14239a4b0
{
};

// What the visitor is handed: the second base and a null.
struct Arguments_14239a4b0
{
    Arguments_14239a4b0(BaseB_14239a4b0* b) : base(b), unk08(NULL) {}

    BaseB_14239a4b0* base;
    void*            unk08;
};

struct Visitor_14239a4b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void Visit(Arguments_14239a4b0* arguments); // slot 33
};

struct Object_14239a4b0
{
    void FUN_14239a4b0(Visitor_14239a4b0* visitor);

    uint8_t          unk00[0x38];
    Member_14239a4b0 member; // 0x38
};

void Object_14239a4b0::FUN_14239a4b0(Visitor_14239a4b0* visitor)
{
    Arguments_14239a4b0 arguments(&member);
    visitor->Visit(&arguments);
}
}   // namespace f4m_14239a4b0

// @f4 0x14239a4f0
namespace f4m_14239a4f0 {
// The member's two bases; the second sits at 0x10.
struct BaseA_14239a4f0
{
    void* unk00;
    void* unk08;
};

struct BaseB_14239a4f0
{
    void* unk00;
};

struct Member_14239a4f0 : BaseA_14239a4f0, BaseB_14239a4f0
{
};

// What the visitor is handed: the second base and a null.
struct Arguments_14239a4f0
{
    Arguments_14239a4f0(BaseB_14239a4f0* b) : base(b), unk08(NULL) {}

    BaseB_14239a4f0* base;
    void*            unk08;
};

struct Visitor_14239a4f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void Visit(Arguments_14239a4f0* arguments); // slot 33
};

struct Object_14239a4f0
{
    void FUN_14239a4f0(Visitor_14239a4f0* visitor);

    uint8_t          unk00[0x38];
    Member_14239a4f0 member; // 0x38
};

void Object_14239a4f0::FUN_14239a4f0(Visitor_14239a4f0* visitor)
{
    Arguments_14239a4f0 arguments(&member);
    visitor->Visit(&arguments);
}
}   // namespace f4m_14239a4f0

// @f4 0x14239a530
namespace f4m_14239a530 {
namespace Scaleform {
namespace Render {

struct RQCacheInterface {
    uint64_t cacheData;
};

struct PrimitiveBase {
    uint64_t vtableOrRef0;
    uint64_t ref1;
};

struct Primitive : public PrimitiveBase, public RQCacheInterface {
};

struct DrawableBundleArg {
    RQCacheInterface* item;
    uint64_t next;

    DrawableBundleArg(RQCacheInterface* pItem, void* pData = 0)
        : item(pItem)
        , next(reinterpret_cast<uint64_t>(pData))
    {
    }
};

struct HAL {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Draw(const DrawableBundleArg& arg);
    void Draw(RQCacheInterface* pItem)
    {
        DrawableBundleArg arg(pItem);
        Draw(arg);
    }
};

struct TreeCacheRoot {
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
    HAL* pHAL;
};

class DrawableBundle {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TreeCacheRoot* pRoot;
};

class PrimitiveBundle : public DrawableBundle {
public:
    Primitive Prim;

    void Draw();
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x14239a530
void Scaleform::Render::PrimitiveBundle::Draw()
{
    pRoot->pHAL->Draw(&Prim);
}
}   // namespace f4m_14239a530

// @f4 0x14239a570
namespace f4m_14239a570 {
struct Part_14239a570 {
    char data[0x10];
};

struct Pair_14239a570 {
    Pair_14239a570(Part_14239a570* p) : first(p), second(0) {}
    Part_14239a570* first;
    void* second;
};

struct Target_14239a570 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Visit(Pair_14239a570* pair);
};

struct Owner_14239a570 {
    char pad00[0x40];
    Part_14239a570 part40;      // 0x40
    Part_14239a570 part50;      // 0x50

    void FUN_14239a570(Target_14239a570* target);
};

void Owner_14239a570::FUN_14239a570(Target_14239a570* target)
{
    Part_14239a570* p = &part40;
    if (p)
        p = &part50;
    Pair_14239a570 pair(p);
    target->Visit(&pair);
}
}   // namespace f4m_14239a570

// @f4 0x14239a5b0
namespace f4m_14239a5b0 {
struct Part { char pad[16]; };
struct Pair { void* a; void* b; };
struct Target {     virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Visit(Pair* p); };
struct Owner { char pad[0x38]; Part part38; Part part48; };

void FUN_14239a5b0(Owner* self, Target* t)
{
    Part* p = &self->part38;
    if (p) p = &self->part48;
    Pair pr;
    pr.a = p;
    pr.b = 0;
    t->Visit(&pr);
}
}   // namespace f4m_14239a5b0

// @f4 0x14239a5f0
namespace f4m_14239a5f0 {
// The member's two bases; the second sits at 0x10.
struct BaseA_14239a5f0
{
    void* unk00;
    void* unk08;
};

struct BaseB_14239a5f0
{
    void* unk00;
};

struct Member_14239a5f0 : BaseA_14239a5f0, BaseB_14239a5f0
{
};

// What the visitor is handed: the second base and a null.
struct Arguments_14239a5f0
{
    Arguments_14239a5f0(BaseB_14239a5f0* b) : base(b), unk08(NULL) {}

    BaseB_14239a5f0* base;
    void*            unk08;
};

struct Visitor_14239a5f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void Visit(Arguments_14239a5f0* arguments); // slot 33
};

struct Object_14239a5f0
{
    void FUN_14239a5f0(Visitor_14239a5f0* visitor);

    uint8_t          unk00[0x40];
    Member_14239a5f0 member; // 0x40
};

void Object_14239a5f0::FUN_14239a5f0(Visitor_14239a5f0* visitor)
{
    Arguments_14239a5f0 arguments(&member);
    visitor->Visit(&arguments);
}
}   // namespace f4m_14239a5f0

// @f4 0x14239a630
namespace f4m_14239a630 {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void FUN_14239a630(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace f4m_14239a630

// @f4 0x14239a680
namespace f4m_14239a680 {
void FUN_14239a400(void* target, void* value);

struct FUN_14239a680_A
{
    uint8_t unk00[0x28];
    void*   target; // 0x28
};

struct FUN_14239a680_B
{
    uint8_t unk00[0x50];
    void*   value; // 0x50
};

// Reasoned: a callback: hands B's value to A's target when there is one (the first arguments are not used).
void FUN_14239a680(void*, void*, FUN_14239a680_A* a, FUN_14239a680_B* b)
{
    if (a->target)
        FUN_14239a400(a->target, b->value);
}
}   // namespace f4m_14239a680

// @f4 0x14239a6a0
namespace f4m_14239a6a0 {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void FUN_14239a6a0(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace f4m_14239a6a0

// @f4 0x14239a6f0
namespace f4m_14239a6f0 {
class DispatchInterface14239a6f0_21 {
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_1438a05f0[];

uint64_t FUN_14239a6f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg4 + 0x50);
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_1438a05f0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14239a6f0_21*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_14239a6f0

// @f4 0x14239a720
namespace f4m_14239a720 {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void FUN_14239a720(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace f4m_14239a720

// @f4 0x14239a770
namespace f4m_14239a770 {
namespace Scaleform {
namespace Render {

struct Bundle;
struct BundleEntry;
struct Renderer2DImpl;
struct DrawTarget;

struct PtrBundle {
    Bundle* p;
};

struct BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    unsigned int Reserved0;
    void* Key[2];
    PtrBundle pBundle;
};

struct Bundle {
    char Reserved0[0x40];
    void* RenderList;
    void* RenderData;
    void* Reserved50;
    void* ChainArg;
};

struct RenderList {
    char Reserved0[0x50];
    DrawTarget* Target;
};

struct RenderRequest {
    void* Source;
    void* Reserved;
};

struct DrawTarget {
    virtual void ReservedSlot00() = 0;
    virtual void ReservedSlot01() = 0;
    virtual void ReservedSlot02() = 0;
    virtual void ReservedSlot03() = 0;
    virtual void ReservedSlot04() = 0;
    virtual void ReservedSlot05() = 0;
    virtual void ReservedSlot06() = 0;
    virtual void ReservedSlot07() = 0;
    virtual void ReservedSlot08() = 0;
    virtual void ReservedSlot09() = 0;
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void Draw(RenderRequest* request, BundleEntry* p, Renderer2DImpl* renderer) = 0;
};

struct SKI_Primitive {
    virtual void DrawBundleEntry(void*, BundleEntry*, Renderer2DImpl*);
};

// src: PC_PDB_2019 0x14239a770
void SKI_Primitive::DrawBundleEntry(void*, BundleEntry* p, Renderer2DImpl* renderer)
{
    Bundle* bundle = p->pBundle.p;
    if (!bundle)
        return;
    void* source = (&bundle->RenderData) ? (void*)&bundle->ChainArg : 0;
    RenderList* renderList = (RenderList*)bundle->RenderList;
    RenderRequest request;
    request.Source = source;
    RenderRequest* pRequest = &request;
    DrawTarget* target = renderList->Target;
    request.Reserved = 0;
    target->Draw(pRequest, p, renderer);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14239a770

// @f4 0x14239a7c0
namespace f4m_14239a7c0 {
struct EntryHeader {
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryPayload {
    uint64_t unk00;
    uint64_t unk08;
};

struct ListenerEntry : EntryHeader, EntryPayload {
};

struct ListenerOwner {
    uint8_t unk00[0x40];
    ListenerEntry entry;
};

struct HandlerHolder {
    uint8_t unk00[0x28];
    ListenerOwner* owner;
};

struct HandlerMessage {
    EntryPayload* payload;
    uint64_t unk08;

    explicit HandlerMessage(EntryPayload* data) : payload(data), unk08(0) {}
};

class MessageSink {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Post(const HandlerMessage& message);
};

struct SinkHolder {
    uint8_t unk00[0x50];
    MessageSink* sink;
};

// Posts the owner's entry payload to the sink.
void FUN_14239a7c0(void* unused0, void* unused1, HandlerHolder* holder, SinkHolder* sinks) {
    ListenerOwner* owner = holder->owner;
    if (owner) {
        MessageSink* sink = sinks->sink;
        sink->Post(HandlerMessage(&owner->entry));
    }
}
}   // namespace f4m_14239a7c0

// @f4 0x14239a810
namespace f4m_14239a810 {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x38];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void FUN_14239a810(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace f4m_14239a810

// @f4 0x14239a860
namespace f4m_14239a860 {
// The first base of the member; 0x10 bytes.  src: reasoned name
struct MemberHead {
    char unknown000[0x10];
};

// The interface the receiver is handed.  src: reasoned name
struct MemberView {
    char unknown000[1];
};

// A member that is both a head and a view (the view at +0x10).  src: reasoned name
struct Member : MemberHead, MemberView {
};

// src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;
};

// src: reasoned name
struct OwnerHolder {
    char unknown000[0x28];
    Owner* owner;
};

// The argument block: the view and a null second word.  src: reasoned name
struct ViewArg {
    ViewArg(MemberView* view) : view(view), extra(0) {}
    MemberView* view;
    void* extra;
};

// Receives views through its vtable slot at +0x108.  src: reasoned name
class Receiver {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0a();
    virtual void Unknown0b();
    virtual void Unknown0c();
    virtual void Unknown0d();
    virtual void Unknown0e();
    virtual void Unknown0f();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1a();
    virtual void Unknown1b();
    virtual void Unknown1c();
    virtual void Unknown1d();
    virtual void Unknown1e();
    virtual void Unknown1f();
    virtual void Unknown20();
    virtual void Receive(const ViewArg& arg);  // vtable +0x108
};

// src: reasoned name
struct Context {
    char unknown000[0x50];
    Receiver* receiver;
};

// Hands the owner's member view to the context's receiver.
void FUN_14239a860(void* unused1, void* unused2, OwnerHolder* holder, Context* context)
{
    Owner* owner = holder->owner;
    if (owner) {
        Receiver* receiver = context->receiver;
        receiver->Receive(ViewArg(&owner->member));
    }
}
}   // namespace f4m_14239a860

// @f4 0x14239a8b0
namespace f4m_14239a8b0 {
// Does nothing (an empty override or callback).
void FUN_14239a8b0()
{
}
}   // namespace f4m_14239a8b0

// @f4 0x14239a8c0
namespace f4m_14239a8c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_PrimitiveBundle.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14239a8c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
    C*      pData;
    UPInt   Size;
    UPInt   StrideSize;
public:
    StrideArray(C* data, UPInt size, UPInt strideSize = sizeof(C))
        : pData(data), Size(size), StrideSize(strideSize)
    { }
};
}}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class HAL;
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    inline Color(UInt32 raw32)                                                ;
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
typedef Size<UInt32> ImageSize;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
enum CacheType
{
    Cache_Mesh  = 0,
    Cache_Glyph = 1,
    Cache_Count
};
class RQCacheInterface
{
private:
    CacheBase*  pCaches[Cache_Count];
    unsigned    LockFlags;
};
class RenderQueueProcessor;
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
    void*      GetData() const { return Data; }
protected:
    Interface* pImpl;
    void*      Data;
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
    friend class PrimitiveBatch;
};
class ComplexMesh : public MeshBase
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class MeshCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    enum QueueMode
    {
        QM_WaitForFences,
        QM_ExtendLocks
    };
};
}}
namespace Scaleform { namespace Render {
class RenderQueue
{
public:
    class Iterator
    {
        RenderQueue *pQueue;
        unsigned    QueuePos;
    };
};
struct RQPrepareBuffer
{
    enum { BufferSize = sizeof(void*) * 24 };
    bool   IsProcessing(void* p) const { return p == pItem; }
private:
    void* pItem;
};
class RenderQueueProcessor
{
public:
    enum QueueProcessFilter
    {
        QPF_All,
        QPF_CacheableOnly,
    };
    HAL*               GetHAL() const       { return pHAL; }
	QueueProcessFilter GetQueueEmitFilter() const					{ return QueueEmitFilter; }
    RQPrepareBuffer*   GetPrepareItemBuffer() { return &PrepareItemBuffer; }
private:
    HAL*                    pHAL;
    RQCacheInterface        Caches;
    RenderQueue&            Queue;
    MeshCache::QueueMode    QueueMode;
	QueueProcessFilter      QueuePrepareFilter;
	QueueProcessFilter      QueueEmitFilter;
    RenderQueue::Iterator   CurrentItem;
    union {
        RQPrepareBuffer PrepareItemBuffer;
        UByte           PrepareItemBufferBytes[RQPrepareBuffer::BufferSize];
    };
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
};
}}
namespace Scaleform { namespace Render {
class ComplexPrimitiveBundle : public Bundle, public RenderQueueItem::Interface
{
public:
    virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&);
private:
    struct InstanceEntry
    {
        HMatrix          M;
        Ptr<ComplexMesh> pMesh;
    };
    UPInt   countConsecutiveMeshesAtIndex(UPInt i) const
    {
        UPInt        j = i, count = Instances.GetSize();
        ComplexMesh* mesh = Instances[i].pMesh;
        while((j < (count-1)) && (Instances[j+1].pMesh == mesh))
            j++;
        return j-i+1;
    }
    ArrayLH<InstanceEntry> Instances;
};
}}
namespace Scaleform { namespace Render {
void ComplexPrimitiveBundle::EmitToHAL(RenderQueueItem& item, RenderQueueProcessor& qp)
{
    if ( qp.GetQueueEmitFilter() != RenderQueueProcessor::QPF_All )
        return;
    UPInt        index = (UPInt)item.GetData();
    ComplexMesh* mesh = Instances[index].pMesh;
    if (!qp.GetPrepareItemBuffer()->IsProcessing(&item) && mesh)
    {
        UPInt  instanceCount = countConsecutiveMeshesAtIndex(index);
        StrideArray<HMatrix> matrices(&Instances[index].M, instanceCount,
                                      sizeof(InstanceEntry));
        qp.GetHAL()->DrawProcessedComplexMeshes(mesh, matrices);
    }
}
}}
}   // namespace f4m_14239a8c0

// @f4 0x14239a970
namespace f4m_14239a970 {
class DispatchInterface14239a970_24 {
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14239a970_15 {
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_14239a970(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3 + 0x30);
    if (!(value1 != 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3);
        if (!(value2 != 1)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<DispatchInterface14239a970_15*>(value3)->Invoke();
            return;
        }
        if (!(value2 != 2)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<DispatchInterface14239a970_24*>(value3)->Invoke();
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_14239a970

// @f4 0x14239a9a0
namespace f4m_14239a9a0 {
extern unsigned char DAT_143873020[];

uint64_t FUN_14239a9a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    *reinterpret_cast<uint64_t*>(arg2) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(DAT_143873020)) {
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg2;
}
}   // namespace f4m_14239a9a0

// @f4 0x14239a9c0
namespace f4m_14239a9c0 {
extern unsigned char DAT_143873020[];

uint64_t FUN_14239a9c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa0);
    *reinterpret_cast<uint64_t*>(arg2) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(DAT_143873020)) {
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg2;
}
}   // namespace f4m_14239a9c0

// @f4 0x14239a9e0
namespace f4m_14239a9e0 {
struct Reference {
  void *object;
  uint32_t count;
};

extern void *DAT_143873020;

void **FUN_14239a9e0(void *object, void **output) {
  void *value = *reinterpret_cast<void **>(static_cast<char *>(object) + 0xe0);
  *output = value;
  if (value != &DAT_143873020) {
    Reference *reference = *static_cast<Reference **>(value);
    ++reference->count;
  }
  return output;
}
}   // namespace f4m_14239a9e0

// @f4 0x14239aa00
namespace f4m_14239aa00 {
// src: REASONED reads a 64-bit element at a signed index.
uint64_t ReadSignedIndexQword(const uint64_t* values, int32_t index) {
    return values[index];
}
}   // namespace f4m_14239aa00

// @f4 0x14239aa10
namespace f4m_14239aa10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_14239aa10(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14239aa10

// @f4 0x14239aa20
namespace f4m_14239aa20 {
struct Inner_14239aa20
{
    uint8_t unk00[0x50];
    void* value; // 0x50
};

struct Object_14239aa20
{
    void* FUN_14239aa20() const;

    uint8_t unk00[0x40];
    Inner_14239aa20* inner; // 0x40
};

// Returns the inner object's value.
void* Object_14239aa20::FUN_14239aa20() const
{
    return inner->value;
}
}   // namespace f4m_14239aa20

// @f4 0x14239aa30
namespace f4m_14239aa30 {
// A 16-byte item.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList {
    char unk00[1];
};

// FUN_14239aa30: returns the address of the item at an index in the list stored at offset 0x40.  src: reasoned name (placeholder kept)
Item* FUN_14239aa30(char* self, uint32_t index)
{
    Item* items = *(Item**)(self + 0x40);
    return &items[index];
}
}   // namespace f4m_14239aa30

// @f4 0x14239aa40
namespace f4m_14239aa40 {
extern uint8_t DAT_1436d4300[];

int64_t FUN_14239aa40(int64_t argument1)



{

  uint64_t value1;

  

  value1 = *(uint64_t *)(argument1 + 0x20);

  if (value1 == 0) {

    return reinterpret_cast<uintptr_t>(DAT_1436d4300);

  }

  return (*(uint64_t *)

           (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x28) + 0x28 +

           ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8) &

         0xfffffffffffffffe) + 0x10;

}
}   // namespace f4m_14239aa40

// @f4 0x14239aaa0
namespace f4m_14239aaa0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14239aaa0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14239aaa0

// @f4 0x14239aab0
namespace f4m_14239aab0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* FUN_14239aab0(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_14239aab0

// @f4 0x14239aac0
namespace f4m_14239aac0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14239aac0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14239aac0

// @f4 0x14239aad0
namespace f4m_14239aad0 {
struct Record_14239aad0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int FUN_14239aad0(const Record_14239aad0* record)
{
    return record->unk2c;
}
}   // namespace f4m_14239aad0

// @f4 0x14239aae0
namespace f4m_14239aae0 {
struct TypedEntry
{
    void* unk00;
    int kind;
};

int FUN_14239aae0(const TypedEntry* entry, void* context, TypedEntry* const* other)
{
    if ((*other)->kind == 7 && entry->kind == 6)
        return 2;
    return 0;
}
}   // namespace f4m_14239aae0

// @f4 0x14239ab00
namespace f4m_14239ab00 {
struct FUN_14239ab00_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 8 and the other is type 9, else 0.
struct FUN_14239ab00_Rule
{
    int32_t FUN_14239ab00(void* unused, FUN_14239ab00_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t FUN_14239ab00_Rule::FUN_14239ab00(void* unused, FUN_14239ab00_Typed* const* other) const
{
    if ((*other)->type == 9 && type == 8)
        return 2;
    return 0;
}
}   // namespace f4m_14239ab00

// @f4 0x14239ab20
namespace f4m_14239ab20 {
struct FUN_14239ab20_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when the other object is of type 5, else 0 (the rule and the second argument are not used).
struct FUN_14239ab20_Rule
{
    int32_t FUN_14239ab20(void* unused, FUN_14239ab20_Typed* const* other) const;
};

int32_t FUN_14239ab20_Rule::FUN_14239ab20(void* unused, FUN_14239ab20_Typed* const* other) const
{
    int32_t result = 0;
    if ((*other)->type == 5)
        result = 2;
    return result;
}
}   // namespace f4m_14239ab20

// @f4 0x14239ab40
namespace f4m_14239ab40 {
struct StateObject {
    uint64_t unk00;
    uint32_t state;
};

// FUN_14239ab40: 1 when the object behind the pointer is in state 5.  src: reasoned name (placeholder kept)
int FUN_14239ab40(void* first, void* second, StateObject** object)
{
    return (*object)->state == 5;
}
}   // namespace f4m_14239ab40

// @f4 0x14239ab50
namespace f4m_14239ab50 {
struct FUN_14239ab50_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 12 and the other is type 13, else 0.
struct FUN_14239ab50_Rule
{
    int32_t FUN_14239ab50(void* unused, FUN_14239ab50_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t FUN_14239ab50_Rule::FUN_14239ab50(void* unused, FUN_14239ab50_Typed* const* other) const
{
    if ((*other)->type == 13 && type == 12)
        return 2;
    return 0;
}
}   // namespace f4m_14239ab50

// @f4 0x14239ab70
namespace f4m_14239ab70 {
struct FUN_14239ab70_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 14 and the other is type 15, else 0.
struct FUN_14239ab70_Rule
{
    int32_t FUN_14239ab70(void* unused, FUN_14239ab70_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t FUN_14239ab70_Rule::FUN_14239ab70(void* unused, FUN_14239ab70_Typed* const* other) const
{
    if ((*other)->type == 15 && type == 14)
        return 2;
    return 0;
}
}   // namespace f4m_14239ab70

// @f4 0x14239ab90
namespace f4m_14239ab90 {
struct FUN_14239ab90_Typed
{
    uint64_t unk00;
    int32_t  type; // 0x08
};

// Reasoned: 2 when this is type 10 and the other is type 11, else 0.
struct FUN_14239ab90_Rule
{
    int32_t FUN_14239ab90(void* unused, FUN_14239ab90_Typed* const* other) const;

    uint64_t unk00;
    int32_t  type; // 0x08
};

int32_t FUN_14239ab90_Rule::FUN_14239ab90(void* unused, FUN_14239ab90_Typed* const* other) const
{
    if ((*other)->type == 11 && type == 10)
        return 2;
    return 0;
}
}   // namespace f4m_14239ab90

// @f4 0x14239abb0
namespace f4m_14239abb0 {
// Returns zero.
int FUN_14239abb0() { return 0; }
}   // namespace f4m_14239abb0

// @f4 0x14239abc0
namespace f4m_14239abc0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14239abc0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14239abc0

// @f4 0x14239abd0
namespace f4m_14239abd0 {
extern "C" void FUN_14239b380(void* self, void* a, uint64_t count);
extern "C" void FUN_142936d6e(void* dst, const void* src, uint64_t count);
extern "C" void FUN_14210ebf0(void* self);
extern "C" float DAT_143873020;

struct Cls_14239abd0 {
    void* data;
    uint64_t size;
};

struct Elem_14239abd0 {
    void* ptr;
    void* ref;
};

extern "C" void FUN_14239abd0(Cls_14239abd0* self, uint64_t index, Elem_14239abd0* src)
{
    uint64_t oldSize = self->size;
    uint64_t newSize = oldSize + 1;
    FUN_14239b380(self, self, newSize);

    if (newSize > oldSize) {
        Elem_14239abd0* p = reinterpret_cast<Elem_14239abd0*>(reinterpret_cast<uint8_t*>(self->data) + (oldSize << 4));
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    p->ptr = &DAT_143873020;
                    p->ref = nullptr;
                }
                ++p;
                --count;
            } while (count != 0);
        }
    }

    uint64_t size = self->size;
    if (index < size - 1) {
        uint64_t n = size - index - 1;
        void* dst = reinterpret_cast<uint8_t*>(self->data) + (index << 4) + 0x10;
        void* srcp = reinterpret_cast<uint8_t*>(self->data) + (index << 4);
        FUN_142936d6e(dst, srcp, n << 4);
    }

    Elem_14239abd0* slot = reinterpret_cast<Elem_14239abd0*>(reinterpret_cast<uint8_t*>(self->data) + (index << 4));
    if (slot != nullptr) {
        void* p = src->ptr;
        slot->ptr = p;
        if (p != &DAT_143873020) {
            void* v = *reinterpret_cast<void**>(p);
            ++*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(v) + 8);
        }
        void* r = src->ref;
        if (r != nullptr) {
            FUN_14210ebf0(r);
        }
        slot->ref = src->ref;
    }
}
}   // namespace f4m_14239abd0

// @f4 0x14239ad50
namespace f4m_14239ad50 {
struct RefBlock_14239ad50
{
    uint64_t unk00;                    
    uint32_t refCount;                 
};

struct Handle_14239ad50
{
    RefBlock_14239ad50* block;         
};

struct Worker_14239ad50
{
    virtual void unk00();              
    virtual void unk08();              
    virtual void unk10();              
    virtual void unk18();              
    virtual void unk20();              
    virtual void unk28();              
    virtual void unk30();              
    virtual void unk38();              
    virtual void unk40();              
    virtual void unk48();              
    virtual void unk50();              
    virtual void unk58();              
    virtual void unk60();              
    virtual void unk68();              
    virtual void* unk70();         
    uint8_t padding[0xa8];             
    Handle_14239ad50* handle;          
};

struct Context_14239ad50
{
    uint8_t unk00[0x38];               
    Worker_14239ad50* worker;          
};

struct Source_14239ad50
{
    uint8_t unk00[0x40];               
    uint64_t unk40;                    
};

struct Object_14239ad50
{
    Handle_14239ad50* handle;          
    void* result;                      
};

extern void* DAT_143873020;
void FUN_14239bdf0(void*, void*, void*);
void FUN_14210ebf0(void* result);
void FUN_14239abd0(uint64_t* target, void* arg, Object_14239ad50* pair);
void FUN_14210ec90(void* result);
void FUN_14233f900(void*);

void FUN_14239ad50(Source_14239ad50* source, void* arg, Context_14239ad50* context)
{
    FUN_14239bdf0(source, arg, context);

    Worker_14239ad50* worker = context->worker;
    void* result = worker->unk70();

    Object_14239ad50 pair;
    pair.handle = worker->handle;

    if (pair.handle != reinterpret_cast<Handle_14239ad50*>(&DAT_143873020))
        ++pair.handle->block->refCount;

    if (result)
        FUN_14210ebf0(result);

    pair.result = result;
    FUN_14239abd0(&source->unk40, arg, &pair);

    if (pair.result)
        FUN_14210ec90(pair.result);

    if (pair.handle != reinterpret_cast<Handle_14239ad50*>(&DAT_143873020))
        FUN_14233f900(pair.handle->block);
}
}   // namespace f4m_14239ad50

// @f4 0x14239aea0
namespace f4m_14239aea0 {
struct RefCounted_14239aea0 {
    virtual void unk00();
    virtual int unk08();
    RefCounted_14239aea0* next;
    uint8_t unk10[0xd0];
    void* unkE0;
};

struct Node_14239aea0 {
    uint8_t unk00[0x38];
    Node_14239aea0* unk38;
};

struct Wrapper_14239aea0 {
    void* ptr;
};

extern void* DAT_143873020;

void FUN_14239bdf0(void* a, void* b, void* c);
void FUN_14232d760(void* target, void* arg, Wrapper_14239aea0* wrapper);
void FUN_14233f900(void* ptr);

void FUN_14239aea0(void* self, void* arg, Node_14239aea0* node)
{
    FUN_14239bdf0(self, arg, node);

    Node_14239aea0* link = node->unk38;
    link = link->unk38;
    RefCounted_14239aea0* item = (RefCounted_14239aea0*)link;
    while (item != 0)
    {
        if (item->unk08() == 4)
            break;
        item = item->next;
    }

    Wrapper_14239aea0 wrapper;
    wrapper.ptr = item->unkE0;
    if (wrapper.ptr != &DAT_143873020)
        ++*(int*)(*(uint8_t**)wrapper.ptr + 8);

    FUN_14232d760((uint8_t*)self + 0x38, arg, &wrapper);

    void* p = wrapper.ptr;
    if (p != &DAT_143873020)
        FUN_14233f900(*(void**)p);
}
}   // namespace f4m_14239aea0

// @f4 0x14239af40
namespace f4m_14239af40 {
class Owner14239af40;

// The object whose state is recorded.
class Source14239af40 {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void* GetData();

    char unknown08[0xa8];
    char extraData[1];
};

struct Context14239af40 {
    char unknown00[0x38];
    Source14239af40* source;
};

void FUN_14239bdf0(Owner14239af40* owner, uint64_t id, Context14239af40* context);
void FUN_14232d770(void* table, uint32_t id, void* data, void* extra);

class Owner14239af40 {
public:
    void Record(uint64_t id, Context14239af40* context);

    char unknown00[0x48];
    char table[1];
};

// src: reasoned name (runs the base step, then records the source data and its extra data under the id)
void Owner14239af40::Record(uint64_t id, Context14239af40* context)
{
    FUN_14239bdf0(this, id, context);
    Source14239af40* source = context->source;
    FUN_14232d770(table, static_cast<uint32_t>(id), source->GetData(), source->extraData);
}
}   // namespace f4m_14239af40

// @f4 0x14239afb0
namespace f4m_14239afb0 {
uint64_t FUN_14243d9a0(uint64_t, uint64_t, uint32_t, uint64_t);

uint32_t FUN_14239afb0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg3 + 0x2c);
    if (value101 != 0) {
        return 0;
    } else {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value301 + ((value261 + value261) * 8) + 0x8);
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
        const uint64_t callResult501 = FUN_14243d9a0(value461, value411, static_cast<uint32_t>(static_cast<uint8_t>(arg4)), arg4);
        if ((static_cast<uint8_t>(callResult501) != 0) || (arg2 == (*reinterpret_cast<const uint64_t*>(arg3 + 0x48)))) {
            *reinterpret_cast<uint64_t*>(arg3 + 0x48) = 0;
            return 0;
        } else {
            *reinterpret_cast<uint64_t*>(arg3 + 0x48) = arg2;
            return 1;
        }
    }
}
}   // namespace f4m_14239afb0
