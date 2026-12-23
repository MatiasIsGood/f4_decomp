// src/f4staging/f4blk_1401e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1401ea020
namespace f4m_1401ea020 {
struct Info
{
    uint8_t unknown000[0x2c];
    uint32_t unknown02c;
    uint8_t unknown030[0xd];
    uint8_t unknown03d;
};

class Source
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual Info* unknown1d8();
};

struct Object
{
    uint32_t* unknown000;
};

int FUN_1401ea020(Object* object, Source* source)
{
    if (source)
    {
        Info* info = source->unknown1d8();
        if (info)
        {
            uint32_t value = 1;
            if (info->unknown03d == 0)
                value = info->unknown02c;
            uint32_t* current = object->unknown000;
            if (*current > value)
                value = *current;
            *current = value;
        }
    }
    return 0;
}
}   // namespace f4m_1401ea020

// @f4 0x1401ea070
namespace f4m_1401ea070 {
struct ResultHolder_1401ea070
{
    uint32_t value;
};

class Object_1401ebbe0;
int FUN_1401ebbe0(Object_1401ebbe0* object, void* visitor);

uint32_t FUN_1401ea070(void* owner, uint32_t arg)
{
    struct Request_1401ea070
    {
        void* unk00;
        uint32_t* unk08;
    };

    uint32_t result = 0;
    if (owner)
    {
        Request_1401ea070 request;
        request.unk00 = &arg;
        request.unk08 = &result;
        FUN_1401ebbe0((Object_1401ebbe0*)owner, &request);
        return result;
    }
    return 0;
}
}   // namespace f4m_1401ea070

// @f4 0x1401ea0e0
namespace f4m_1401ea0e0 {
struct ShapeKeyTable
{
    void* vtable;
    void* shape;
    const void* keyRemap;
    const void* entries;
    const void* materialData;
    uint32_t materialCount;
    uint32_t keyCount;
    uint32_t entryCapacity;
    uint32_t keyMask;
    uint32_t defaultKey;
    uint8_t bitsPerKey;
    bool singleKey;
};

struct Shape;
struct ShapeVtable
{
    void (*baseMethods[59])();
    const ShapeKeyTable* (*getShapeKeyTable)(const Shape* shape);
};

struct Shape
{
    const ShapeVtable* vtable;
};

struct ShapeKeyVisitor
{
    const uint32_t* keyIndex;
    uint32_t* largestEntry;
};

uint32_t FUN_141b9d810(const ShapeKeyTable* table, uint32_t index);

uint32_t FUN_1401ea0e0(const ShapeKeyVisitor* visitor, const Shape* shape)
{
    if (shape)
    {
        const ShapeKeyTable* table = shape->vtable->getShapeKeyTable(shape);
        if (table)
        {
            const uint32_t keyCount = table->singleKey ? 1 : table->keyCount;
            const uint32_t index = *visitor->keyIndex;
            if (index < keyCount)
            {
                const uint32_t entry = FUN_141b9d810(table, index);
                uint32_t* largest = visitor->largestEntry;
                *largest = *largest > entry ? *largest : entry;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401ea0e0

// @f4 0x1401ea140
namespace f4m_1401ea140 {
struct ItemCollection_1401ea140
{
    void* unk00;                      
    uint32_t flags;                   
    uint32_t unk0c;                   
    void* items;                      
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint32_t count;                   
    uint32_t unk34;                   
};

void FUN_1401eb990(void* element, uint32_t** valueSlot);

uint32_t FUN_1401ea140(ItemCollection_1401ea140* collection)
{
    uint32_t maximum = 0;
    uint32_t index = 0;

    if (collection->count > maximum)
    {
        do
        {
            void** array = (collection->flags & 0x80000000u)
                ? &collection->items
                : static_cast<void**>(collection->items);
            void* element = array[index];

            uint32_t value = 0;
            if (element != 0)
            {
                uint32_t* valueSlot = &value;
                FUN_1401eb990(element, &valueSlot);
            }

            uint32_t candidate = value;
            if (maximum > candidate)
                candidate = maximum;
            ++index;
            maximum = candidate;
        } while (index < collection->count);
    }

    return maximum;
}
}   // namespace f4m_1401ea140

// @f4 0x1401ea1d0
namespace f4m_1401ea1d0 {
class BSGeometrySegmentData {
public:
    uint8_t unk000[0x2c];
    uint32_t uiSegmentCount;
    uint8_t unk030[0x3d - 0x30];
    bool bHasSharedSegments;
    uint32_t GetSubSegmentCount(uint32_t auiSegment) const;
};

class BSGeometry;
class NiNode;

class NiAVObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual NiNode* AsNode();
    virtual void SlotB0();
    virtual void SlotB1();
    virtual void SlotB2();
    virtual BSGeometry* AsGeometry();
    virtual ~NiAVObject();
};

class BSGeometry : public NiAVObject {
public:
    virtual void GeomSlot0();
    virtual void GeomSlot1();
    virtual void GeomSlot2();
    virtual void GeomSlot3();
    virtual void GeomSlot4();
    virtual void GeomSlot5();
    virtual void GeomSlot6();
    virtual void GeomSlot7();
    virtual void GeomSlot8();
    virtual void GeomSlot9();
    virtual void GeomSlot10();
    virtual void GeomSlot11();
    virtual void GeomSlot12();
    virtual void GeomSlot13();
    virtual void GeomSlot14();
    virtual void GeomSlot15();
    virtual void GeomSlot16();
    virtual void GeomSlot17();
    virtual void GeomSlot18();
    virtual void GeomSlot19();
    virtual void GeomSlot20();
    virtual void GeomSlot21();
    virtual void GeomSlot22();
    virtual void GeomSlot23();
    virtual void GeomSlot24();
    virtual void GeomSlot25();
    virtual void GeomSlot26();
    virtual void GeomSlot27();
    virtual void GeomSlot28();
    virtual void GeomSlot29();
    virtual void GeomSlot30();
    virtual void GeomSlot31();
    virtual void GeomSlot32();
    virtual void GeomSlot33();
    virtual void GeomSlot34();
    virtual void GeomSlot35();
    virtual void GeomSlot36();
    virtual void GeomSlot37();
    virtual void GeomSlot38();
    virtual void GeomSlot39();
    virtual void GeomSlot40();
    virtual void GeomSlot41();
    virtual void GeomSlot42();
    virtual void GeomSlot43();
    virtual void GeomSlot44();
    virtual void GeomSlot45();
    virtual void GeomSlot46();
    virtual void GeomSlot47();
    virtual void GeomSlot48();
    virtual BSGeometrySegmentData* GetSegmentData();
};

class NiNode : public NiAVObject {
public:
    uint8_t unk008[0x128 - 0x8];
    NiAVObject** ppChildren;
    uint8_t unk130[2];
    uint16_t usChildCount;
    NiAVObject* GetAt(unsigned int auiIndex) const { return ppChildren[auiIndex]; }
};

struct VatsEffectTarget {
    uint8_t unk000[8];
    uint32_t uiObjectCapacity;
    uint32_t pad;
    union { NiAVObject** ppHeap; NiAVObject* local[4]; } Objects;
    uint32_t uiObjectCount;
};

enum VisitControl { kContinue = 0, kStop = 1 };

struct SubSegmentCounter {
    const uint32_t* pSegment;
    uint32_t* pMax;
    VisitControl operator()(BSGeometry* apGeometry) const
    {
        BSGeometrySegmentData* pData = apGeometry->GetSegmentData();
        if (pData) {
            unsigned int uiCount = 1;
            if (!pData->bHasSharedSegments)
                uiCount = pData->uiSegmentCount;
            if (*pSegment < uiCount) {
                unsigned int uiSub = pData->GetSubSegmentCount(*pSegment);
                *pMax = (*pMax > uiSub) ? *pMax : uiSub;
            }
        }
        return kContinue;
    }
};
VisitControl FUN_1401ebbe0(NiAVObject* apObject, SubSegmentCounter& arFunc);

namespace {

// src: PC_PDB_2019 0x1401ea1d0
unsigned int GetMaxSubSegmentCount(VatsEffectTarget& arTarget, unsigned int auiSegmentIndex)
{
    unsigned int uiMax = 0;
    for (unsigned int i = 0; i < arTarget.uiObjectCount; ++i) {
        NiAVObject** ppObjects = reinterpret_cast<NiAVObject**>(&arTarget.Objects);
        if (!(arTarget.uiObjectCapacity & 0x80000000u))
            ppObjects = arTarget.Objects.ppHeap;
        NiAVObject* pObject = ppObjects[i];
        unsigned int uiSegment = auiSegmentIndex;
        unsigned int uiLocalMax = 0;
        if (pObject) {
            SubSegmentCounter counter = { &uiSegment, &uiLocalMax };
            VisitControl bDone = kContinue;
            if (BSGeometry* pGeometry = pObject->AsGeometry()) {
                bDone = counter(pGeometry);
            } else if (NiNode* pNode = pObject->AsNode()) {
                const unsigned int uiChildren = pNode->usChildCount;
                for (unsigned int j = 0; j < uiChildren && bDone != kStop; ++j)
                    bDone = FUN_1401ebbe0(pNode->GetAt(j), counter);
            }
        }
        uiMax = (uiMax > uiLocalMax) ? uiMax : uiLocalMax;
    }
    return uiMax;
}

}
}   // namespace f4m_1401ea1d0

// @f4 0x1401ea360
namespace f4m_1401ea360 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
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
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual unsigned __int64 V59();
};

struct Object
{
	unsigned __int64 u0;
};

void FUN_1401eaf00(unsigned __int64, unsigned __int64);

unsigned int FUN_1401ea360(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V59();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_1401eaf00(apThis->u0, v0);
	}
	}
	return 0;
}
}   // namespace f4m_1401ea360

// @f4 0x1401ea630
namespace f4m_1401ea630 {
extern void FUN_141b9a900(uint64_t, uint64_t);

uint64_t FUN_1401ea630(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;
  int value2;

  if (*(char *)(*argument1 + 0xa0) != '\0') {
    FUN_141b9a900((uint64_t)(argument2 + 1), (uint64_t)(*argument2));
  }
  value1 = *argument2;
  if ((*(char *)(value1 + 0x3d) != '\0') && (*(uint32_t *)(value1 + 0x34) > 0)) {
    value2 = 1;
  }
  else {
    value2 = *(int *)(value1 + 0x28);
  }
  *(int *)argument1[1] = *(int *)argument1[1] + value2;
  return 1;
}
}   // namespace f4m_1401ea630

// @f4 0x1401ea6a0
namespace f4m_1401ea6a0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401ea6a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The segments of a geometry.  src: f4decomp_symbols.json (BSGeometrySegmentData)
class BSGeometrySegmentData {
public:
    uint32_t GetNumPrimitives(uint32_t auiSegment, uint32_t auiSubSegment) const;
};

uint32_t FUN_140043820(BSGeometrySegmentData* segmentData);

class BSGeometry;

// A scene graph object.  src: RTTI (NiAVObject), vtable slots
class Unknown1401ea6a0Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual BSGeometry* Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void Unka0();
    virtual void Unka8();
    virtual void Unkb0();
    virtual void Unkb8();
    virtual void Unkc0();
    virtual void Unkc8();
    virtual void Unkd0();
    virtual void Unkd8();
    virtual void Unke0();
    virtual void Unke8();
    virtual void Unkf0();
    virtual void Unkf8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual BSGeometrySegmentData* GetSegmentData();
};

// A geometry.  src: RTTI (BSGeometry); GetSegmentData  src: PC_PDB_2019 0x141bb1910
class BSGeometry : public Unknown1401ea6a0Object {
};

// A BSTArray of segment indices on the heap allocator.
class Unknown1401ea6a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const uint32_t& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<uint32_t*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const uint32_t& item)
    {
        Unknown1401ea6a0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(data) + index) uint32_t(item);
        }
    }
};

// A visitor that collects the segments of the geometries it visits (a lambda in the game's code).
class Unknown1401ea6a0 {
public:
    int FUN_1401ea6a0(Unknown1401ea6a0Object* apGeom) const;

    Unknown1401ea6a0Array* segments;
};

// Adds every segment of the geometry that has primitives and is not in the array yet; always continues.
int Unknown1401ea6a0::FUN_1401ea6a0(Unknown1401ea6a0Object* apGeom) const
{
    BSGeometry* geometry = apGeom->Unk50();
    if (geometry) {
        BSGeometrySegmentData* segmentData = geometry->GetSegmentData();
        if (segmentData) {
            for (uint32_t i = 0; i < FUN_140043820(segmentData); ++i) {
                if (segmentData->GetNumPrimitives(i, 0xff) && segments->GetItemIndex(i) == (uint32_t)-1) {
                    segments->Add(i);
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401ea6a0

// @f4 0x1401eaa70
namespace f4m_1401eaa70 {
struct ResourceHandleManager;
struct Resource;

struct ResourcePair
{
    Resource** Resources()
    {
        return reinterpret_cast<Resource**>(reinterpret_cast<uint8_t*>(this) + 0x88);
    }

    uint32_t* Handles()
    {
        return reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x98);
    }
};

extern ResourceHandleManager DAT_1461e0900;

uint32_t FUN_141d11cd0(ResourceHandleManager* manager, Resource* resource,
    bool retain, bool deferred);
void FUN_141d11c50(ResourceHandleManager* manager, Resource* resource);

uint32_t FUN_1401eaa70(void*, ResourcePair* const* pair)
{
    Resource** resource = (*pair)->Resources();
    uint32_t* handle = (*pair)->Handles();

    for (size_t remaining = 2; remaining != 0; ++handle, ++resource, --remaining)
    {
        if (*resource)
            *handle = FUN_141d11cd0(&DAT_1461e0900, *resource, false, false);

        if (*handle < UINT32_MAX)
        {
            FUN_141d11c50(&DAT_1461e0900, *resource);
            *resource = 0;
        }
    }
    return 1;
}
}   // namespace f4m_1401eaa70

// @f4 0x1401eabb0
namespace f4m_1401eabb0 {
extern unsigned char DAT_14384fd30[];
extern uint8_t DAT_1458df4c4;
extern unsigned char DAT_1461e0900[];

void FUN_141d0b760(void*);
void FUN_141d0b8b0(void*);
void FUN_141d318b0(void*, int, uint32_t, int);

void FUN_1401eabb0()
{
    FUN_141d318b0(DAT_14384fd30, 0, 15, 0);
    FUN_141d0b8b0(DAT_1461e0900);
    FUN_141d0b760(DAT_1461e0900);
    DAT_1458df4c4 = 0;
}
}   // namespace f4m_1401eabb0

// @f4 0x1401eac20
namespace f4m_1401eac20 {
class BSGeometry {
public:
    uint32_t UpdateShaderProperty();
};

void FUN_1427bc790(BSGeometry* geometry, uint32_t property, void* a, void* b, uint32_t flags);

struct GeometryList {
    __forceinline BSGeometry** GetData() {
        return (capacityAndFlags & 0x80000000) ? reinterpret_cast<BSGeometry**>(&storage) : static_cast<BSGeometry**>(storage);
    }

    uint64_t unk00;
    uint32_t capacityAndFlags;
    uint32_t unk0c;
    void* storage;
    uint8_t unk18[0x18];
    uint32_t count;
};

struct Scene;
void FUN_1401e9c00(GeometryList* list);
void FUN_1401e9df0(Scene* scene, BSGeometry* geometry, void* context);

struct GeometryUpdater {
    uint32_t FUN_1401eac20(GeometryList** lists);

    Scene** scene;
    void* context;
};

// Refreshes every geometry's shader flags, then re-registers them.
uint32_t GeometryUpdater::FUN_1401eac20(GeometryList** lists) {
    GeometryList* list = *lists;
    for (uint32_t i = 0; i < list->count; ++i) {
        BSGeometry*& geometry = list->GetData()[i];
        if (geometry) {
            FUN_1427bc790(geometry, 0x34, 0, 0, 0x40);
            FUN_1427bc790(geometry, 0x3b, 0, 0, 0x40);
            geometry->UpdateShaderProperty();
            FUN_1401e9c00(list);
        }
    }
    for (uint32_t i = 0; i < (*lists)->count; ++i) {
        FUN_1401e9df0(*scene, (*lists)->GetData()[i], context);
    }
    return 1;
}
}   // namespace f4m_1401eac20

// @f4 0x1401ead40
namespace f4m_1401ead40 {
// The geometry object whose shader properties are updated.
struct Geometry
{
    void* vtable;             // 0x00
};

// The container of geometry pointers.
struct Container
{
    unsigned char pad08[8];
    uint32_t flags;           // 0x08
    unsigned char pad0c[4];
    void** data;              // 0x10
    unsigned char pad18[0x18];
    uint32_t count;           // 0x30
    unsigned char pad34[0x6c];
    uint8_t fieldA0;          // 0xa0
};

// The first argument holds two pointers.
struct Args
{
    void** first;             // 0x00
    void* second;             // 0x08
};

extern "C" void FUN_1427bc790(void* geometry, uint32_t id, bool first,
                              bool second, uint32_t value);
extern "C" uint32_t FUN_1428201d0(void* geometry);
extern "C" void FUN_1401e9a50(Container* container, void* geometry);
extern "C" void FUN_1401e9ed0(void* first, void* second, void* third);

// Updates the shader properties of every geometry in the container.
extern "C" int32_t FUN_1401ead40(Args* args, Container** containerPointer)
{
    Container* container = *containerPointer;
    for (uint32_t i = 0; i < container->count; ++i)
    {
        void** data = (container->flags & 0x80000000u)
            ? (void**)((char*)container + 0x10)
            : container->data;
        Geometry*& geometry = *(Geometry**)&data[i];
        if (geometry != 0)
        {
            FUN_1427bc790(geometry, 0x34, true, false, 0x40);
            FUN_1427bc790(geometry, 0x3b, container->fieldA0 == 0, false, 0x40);
            FUN_1428201d0(geometry);
            FUN_1401e9a50(container, geometry);
        }
    }

    FUN_1401e9ed0(*args->first, *containerPointer, args->second);
    return 1;
}
}   // namespace f4m_1401ead40

// @f4 0x1401eae20
namespace f4m_1401eae20 {
struct SceneObject;

struct SceneObjectArray
{
    void* allocator;
    uint32_t capacityFlags;
    union
    {
        SceneObject** heapEntries;
        SceneObject* inlineEntries[4];
    };
    uint32_t count;

    SceneObject*& At(uint32_t index)
    {
        SceneObject** entries = inlineEntries;
        if (!(capacityFlags & 0x80000000u))
        {
            entries = heapEntries;
        }
        return entries[index];
    }
};

void FUN_1427bc790(SceneObject* object, uint32_t feature, bool enabled,
                   bool recursive, uint32_t scope);
void FUN_1428201d0(SceneObject* object);
void FUN_1401e9c00(SceneObjectArray* objects);

uint32_t FUN_1401eae20(void* visitor, SceneObjectArray* const& source)
{
    SceneObjectArray* objects = source;
    for (uint32_t index = 0; index < objects->count; ++index)
    {
        SceneObject*& object = objects->At(index);
        if (object)
        {
            FUN_1427bc790(object, 0x34, false, false, 0x40);
            FUN_1427bc790(object, 0x3b, false, false, 0x40);
            FUN_1428201d0(object);
            FUN_1401e9c00(objects);
        }
    }
    return 1;
}
}   // namespace f4m_1401eae20

// @f4 0x1401eaf00
namespace f4m_1401eaf00 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_1401eaf00(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_1401eaf00

// @f4 0x1401eaf70
namespace f4m_1401eaf70 {
extern uint8_t DAT_142c62ea8[];
int FUN_141b10d80(void*, void*, int, int);

struct NiAVObject {
    uint32_t flags;
    uint8_t pad4[0x4];
    void* data;
    uint8_t pad10[0x18];
    uint8_t base;
};

struct Functor {
    void* vt;
    void* alloc;
};

struct Ref {
    void* obj;
    long refCount;
};

unsigned int FUN_1401eaf70(NiAVObject* self, Ref* item)
{
    Functor functor;
    functor.vt = &DAT_142c62ea8;
    functor.alloc = self;
    uint32_t index = FUN_141b10d80((uint8_t*)self + 0x28, &functor, self->flags & 0x7fffffff, 8);
    if (index != 0xffffffff)
    {
        Ref** slots;
        if ((self->flags & 0x80000000) != 0)
            slots = (Ref**)((uint8_t*)self + 8);
        else
            slots = (Ref**)self->data;
        Ref** slot = slots + index;
        if (slot != nullptr)
        {
            *slot = item;
            if (item != nullptr)
                _InterlockedIncrement(&item->refCount);
        }
    }
    return index;
}
}   // namespace f4m_1401eaf70
