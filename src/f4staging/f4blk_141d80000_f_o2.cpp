// src/f4staging/f4blk_141d80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <DirectXMath.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141d8f480
namespace f4m_141d8f480 {
// An empty tag passed by value.
struct Tag141d8f480 {
};
void FUN_141d910d0(Tag141d8f480 tag, void* first, void* second);

void FUN_141d8f480(void* first, void* second)
{
    FUN_141d910d0(Tag141d8f480(), first, second);
}
}   // namespace f4m_141d8f480

// @f4 0x141d8f4a0
namespace f4m_141d8f4a0 {
// An empty tag passed by value.
struct Tag141d8f4a0 {
};
void FUN_141d91060(Tag141d8f4a0 tag, void* first, void* second);

void FUN_141d8f4a0(void* first, void* second)
{
    FUN_141d91060(Tag141d8f4a0(), first, second);
}
}   // namespace f4m_141d8f4a0

// @f4 0x141d8f4c0
namespace f4m_141d8f4c0 {
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  virtual int getType() const;
  virtual void vf05();
  virtual void vf06();
  virtual void vf07();
  virtual void vf08();
  virtual void vf09();
  virtual void vf0a();
  virtual void vf0b();
  virtual unsigned vf0c() const;
};
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  bool isEmpty() const { return m_padding[4] != 0; }
};
class hknpCompositeShape : public hknpShape {
public:
  __declspec(align(16)) char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpMeshShape : public hknpCompositeShape {
public:
  char padMesh[0x38];
  unsigned m_numTriangles;
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  hkArray<hknpShapeInstance> m_instances;

  struct Iterator {
    const hkArray<hknpShapeInstance> &m_freeListArray;
    int m_index;
    __forceinline Iterator(const hkArray<hknpShapeInstance> &shapes)
        : m_freeListArray(shapes), m_index(-1) {
      next();
    }
    __forceinline hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>
    id() const {
      return hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>(
          m_index);
    }
    __forceinline const hknpShapeInstance &element() const {
      return m_freeListArray[id().value()];
    }
    __forceinline void next() {
      while (++m_index < m_freeListArray.getSize())
        if (!element().isEmpty())
          return;
      m_index = -1;
    }
    __forceinline bool valid() const { return m_index != -1; }
  };
};

class bhkUtilFunctions {
public:
  static unsigned GetTriangleCountOfShape(const hknpShape &arShape);
};

// src: PC_PDB_2019 0x141d8f4c0
unsigned bhkUtilFunctions::GetTriangleCountOfShape(const hknpShape &arShape) {
  unsigned count = 0;
  switch (arShape.getType()) {
  case 5:
    count = static_cast<const hknpMeshShape &>(arShape).m_numTriangles;
    break;
  case 0:
  case 1:
  case 11:
    count = arShape.vf0c();
    break;
  case 7:
  case 8: {
    const hknpCompoundShape &compound = static_cast<const hknpCompoundShape &>(arShape);
    for (hknpCompoundShape::Iterator it(compound.m_instances); it.valid(); it.next()) {
      const hknpShape *shape = it.element().m_shape;
      if (shape)
        count += GetTriangleCountOfShape(*shape);
    }
    break;
  }
  }
  return count;
}
}   // namespace f4m_141d8f4c0

// @f4 0x141d8f640
namespace f4m_141d8f640 {
extern void* DAT_146543db0;

void FUN_141d8f640(void* rcx)
{
    DAT_146543db0 = rcx;
}
}   // namespace f4m_141d8f640

// @f4 0x141d8f650
namespace f4m_141d8f650 {
extern "C" {
    extern void* DAT_146543db0;
}

extern "C" void FUN_141d8f650()
{
    void* func_ptr = DAT_146543db0;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}
}   // namespace f4m_141d8f650

// @f4 0x141d8f670
namespace f4m_141d8f670 {
class NiNode;

// A scene graph object.  src: PC_PDB_2019 NiAVObject
class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual NiNode* IsNode();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

// The children of a scene graph node.  src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject> >
struct Unknown141d8f670Children {
    const void* const* vtable;
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// A scene graph node.  src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject {
public:
    Unknown141d8f670Children m_children;
};

// The collision object of a scene graph object.  src: PC_PDB_2019 bhkNPCollisionObject, f4decomp_symbols.json
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
};

// An object waiting in the search queue and its depth.  src: PC_PDB_2019 AVLevel
struct Unknown141d8f670Level {
    NiAVObject* pObject;
    uint32_t uiLevel;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown141d8f670ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown141d8f670Functor {
    const void* const* vtable;
    Unknown141d8f670ScrapAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool FUN_141b10e10(BSTArrayBase* base, Unknown141d8f670Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// A BSScrapArray<AVLevel>, the search queue.
struct Unknown141d8f670Queue {
    Unknown141d8f670Level* Data() const { return static_cast<Unknown141d8f670Level*>(allocator.data); }

    void Insert(uint32_t index, const Unknown141d8f670Level& item)
    {
        Unknown141d8f670Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        bool inserted = FUN_141b10e10(&base, functor, allocator.data, allocator.capacity, index, sizeof(Unknown141d8f670Level));
        functor.vtable = DAT_142c496c8;
        if (inserted) {
            new (Data() + index) Unknown141d8f670Level(item);
        }
    }

    Unknown141d8f670ScrapAllocator allocator;
    BSTArrayBase base;
};

// Breadth-first search below apObject (at most auiMaxLevel deep) for the first object with a collision object:
// queues the children of each object at the front and continues with the object at the back.
// src: PC_PDB_2019 0x141d8f670
bhkNPCollisionObject* FUN_141d8f670(NiAVObject* apObject, Unknown141d8f670Queue& apQueue, uint32_t auiMaxLevel, uint32_t auiCurLevel)
{
    bhkNPCollisionObject* result = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
    if (!result) {
        if (apObject->IsNode() && auiCurLevel < auiMaxLevel) {
            NiNode* node = static_cast<NiNode*>(apObject);
            for (uint32_t i = 0; i < node->m_children.m_usSize; ++i) {
                NiAVObject* child = node->m_children.m_pBase[i];
                if (child) {
                    Unknown141d8f670Level avchild;
                    avchild.pObject = child;
                    avchild.uiLevel = auiCurLevel + 1;
                    apQueue.Insert(0, avchild);
                }
            }
        }
    }
    if (apQueue.base.size && !result) {
        uint32_t index = apQueue.base.size - 1;
        Unknown141d8f670Level next = apQueue.Data()[index];
        apQueue.base.size = index;
        result = FUN_141d8f670(next.pObject, apQueue, auiMaxLevel, next.uiLevel);
    }
    return result;
}
}   // namespace f4m_141d8f670

// @f4 0x141d8f7f0
namespace f4m_141d8f7f0 {
extern "C" void FUN_141d80640(void* self, uint32_t* out);

struct FUN_141d8f7f0_Struct {
    uint32_t unk00;
};

extern "C" int32_t FUN_141d8f7f0(FUN_141d8f7f0_Struct* self, void* obj)
{
    uint32_t value;
    FUN_141d80640(obj, &value);
    uint32_t mixed = (self->unk00 ^ value) & 0x7F;
    value ^= mixed;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*VFunc)(void*, uint32_t);
    VFunc func = reinterpret_cast<VFunc>(reinterpret_cast<uint8_t*>(vtable[0x180 / 8]));
    func(obj, value);
    return 0;
}
}   // namespace f4m_141d8f7f0

// @f4 0x141d8f860
namespace f4m_141d8f860 {
// Packed settings: a 7-bit layer, then 9 more bits, then a 16-bit group.
struct PackedFlags {
    uint32_t layer : 7;
    uint32_t unk07 : 9;
    uint32_t group : 16;
};

class FlagTarget {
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
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void SetFlags(PackedFlags flags);
};

void FUN_141d80640(FlagTarget* target, PackedFlags* flags);

// Overrides the target's layer and group with the non-zero values given.
struct FlagOverride {
    uint32_t layer;
    uint32_t group;
};

int32_t FUN_141d8f860(const FlagOverride* override, FlagTarget* target) {
    PackedFlags flags;
    FUN_141d80640(target, &flags);
    if (override->layer) {
        flags.layer = override->layer;
    }
    if (override->group) {
        flags.group = override->group;
    }
    target->SetFlags(flags);
    return 0;
}
}   // namespace f4m_141d8f860

// @f4 0x141d8f8f0
namespace f4m_141d8f8f0 {
extern "C" void FUN_141d80640(void* self, void* out);

struct Cls_141d8f8f0 {
    uint32_t unk00;
    uint8_t unk04;
};

struct Cls_141d8f8f0_b {
    uint8_t unk00[0x18];
    uint16_t flags;
};

extern "C" int FUN_141d8f8f0(Cls_141d8f8f0* self, Cls_141d8f8f0_b* other)
{
    if (self->unk00 != 0) {
        uint32_t out;
        FUN_141d80640(other, &out);
        uint32_t eax = self->unk00 ^ out;
        eax &= 0x7f;
        out ^= eax;
        void** vtbl = *reinterpret_cast<void***>(other);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x30])(other, out);
    }
    if (self->unk04 != 0) {
        other->flags |= 0x80;
    } else {
        other->flags &= 0xff7f;
    }
    return 0;
}
}   // namespace f4m_141d8f8f0

// @f4 0x141d8f980
namespace f4m_141d8f980 {

namespace BSVisit {
enum BSVisitControl {
    BSVisit_Continue = 0,
    BSVisit_Stop = 1,
};
}

class hknpBody;

struct hknpBodyId {
    uint32_t m_serialAndIndex;
    hknpBodyId() {}
};

struct hknpActivationBehavior {
    enum Enum {
        DO_NOT_ACTIVATE = 0,
        ACTIVATE = 1,
    };
};

class hknpBSWorld {
public:
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& transform, hknpActivationBehavior::Enum activation);
};

struct bhkWorld {
    uint8_t pad0[0x60];
    hknpBSWorld* m_pWorld;
};

struct NiAVObject {
    uint8_t pad0[0x70];
    DirectX::XMVECTOR m_worldRot0;
    DirectX::XMVECTOR m_worldRot1;
    DirectX::XMVECTOR m_worldRot2;
    DirectX::XMVECTOR m_worldTrans;
};

class bhkNPCollisionObject {
public:
    uint8_t pad0[0x10];
    NiAVObject* m_pkSceneObject;

    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
};

extern DirectX::XMVECTOR DAT_146543dd0;

struct SyncInstanceTo3dLambda {
    bhkWorld* pWorld;
};

// src: PC_PDB_2019 0x141d8f980
BSVisit::BSVisitControl FUN_141d8f980(const SyncInstanceTo3dLambda* self, bhkNPCollisionObject* apColObj) {
    if (apColObj->GetBody()) {
        NiAVObject* pSceneObj = apColObj->m_pkSceneObject;
        if (pSceneObj) {
            hkTransformf worldTransfHk;
            worldTransfHk.getRotation().getColumn<0>().m_quad = DirectX::XMVectorAndInt(pSceneObj->m_worldRot0, DirectX::g_XMMask3);
            worldTransfHk.getRotation().getColumn<1>().m_quad = DirectX::XMVectorAndInt(pSceneObj->m_worldRot1, DirectX::g_XMMask3);
            worldTransfHk.getRotation().getColumn<2>().m_quad = DirectX::XMVectorAndInt(pSceneObj->m_worldRot2, DirectX::g_XMMask3);
            worldTransfHk.getTranslation().m_quad = DirectX::XMVectorOrInt(
                DirectX::XMVectorMultiply(pSceneObj->m_worldTrans, DAT_146543dd0),
                DirectX::g_XMIdentityR3);
            hknpBSWorld* pWorld = self->pWorld->m_pWorld;
            pWorld->setBodyTransform(
                apColObj->GetBodyId(), worldTransfHk, hknpActivationBehavior::ACTIVATE);
        }
    }
    return BSVisit::BSVisit_Continue;
}
}   // namespace f4m_141d8f980

// @f4 0x141d8fa50
namespace f4m_141d8fa50 {
void* FUN_141d7f660(void* obj);
void** FUN_141d951f0(void* target);

struct Owner_141d8fa50
{
    void* target; // 0x00
    int FUN_141d8fa50(void* obj);
};

int Owner_141d8fa50::FUN_141d8fa50(void* obj)
{
    if (FUN_141d7f660(obj)) {
        void* value = FUN_141d7f660(obj);
        void** slot = FUN_141d951f0(target);
        if (slot)
            *slot = value;
    }
    return 0;
}
}   // namespace f4m_141d8fa50

// @f4 0x141d8fab0
namespace f4m_141d8fab0 {
void** FUN_140305650(void* table);

// Stores the value into a new slot of the table (FUN_140305650), when there is a value and a slot; returns 0.
int FUN_141d8fab0(void** table, void* value)
{
    if (value) {
        void** slot = FUN_140305650(*table);
        if (slot) {
            *slot = value;
        }
    }
    return 0;
}
}   // namespace f4m_141d8fab0

// @f4 0x141d8fb20
namespace f4m_141d8fb20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    void*    pScrapHeap;
    void*    pBuffer;
    uint32_t uiAllocSize;
};

// BSScrapArray<T>  // src: modding community
template <class T>
struct BSScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase          base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    ScrapAllocatorFunctor(BSScrapArrayAllocator* allocator)
        : __vftable(DAT_142c49db8), pAllocator(allocator) {}

    const void*            __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// src: modding community
struct SourceRecord
{
    char     pad[0x28];
    uint32_t value;
};

// BSTArrayBase::AddUninitialized  // src: modding community
uint32_t FUN_141b10d80(BSTArrayBase* base, const ScrapAllocatorFunctor& allocator,
                       uint32_t capacity, uint32_t itemSize);

uint32_t FUN_141d8fb20(BSScrapArray<uint32_t>* const* owner, const SourceRecord* record)
{
    uint32_t value = record->value;
    BSScrapArray<uint32_t>* array = *owner;

    uint32_t index = FUN_141b10d80(&array->base, ScrapAllocatorFunctor(&array->allocator),
                                   array->allocator.uiAllocSize, sizeof(uint32_t));

    uint32_t* slot = (uint32_t*)array->allocator.pBuffer + index;
    if (slot != nullptr)
        *slot = value;
    return 0;
}
}   // namespace f4m_141d8fb20

// @f4 0x141d8fba0
namespace f4m_141d8fba0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0;
    void* m8;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x100];
    Object5* m100;
};

struct Object5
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
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40(void*);
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" void* FUN_141b0efd0(void*, int, int, int);
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void* FUN_141d7eff0(void*, unsigned int, void*);

int FUN_141d8fba0(Object* apArg1, Object3* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* ptr = FUN_141b0efd0(DAT_1438cc980, 0 + 0x30, 0, 0);
    if (ptr != 0)
    {
        ptr = FUN_141d7eff0(ptr, (unsigned int)apArg1->m0->m0, apArg1->m8);
    }
    Object4* owner = apArg2->m10;
    if ((void*)owner->m100 != ptr)
    {
        Object5* old = owner->m100;
        if (ptr != 0)
        {
            _InterlockedIncrement((long*)&((Object5*)ptr)->m8);
        }
        owner->m100 = (Object5*)ptr;
        if (old != 0)
        {
            long count0 = _InterlockedDecrement((long*)&old->m8);
            if (count0 == 0)
            {
                old->vf1();
            }
        }
    }
    Object5* cur = owner->m100;
    if (cur != 0 && cur->m10 != owner)
    {
        cur->vf40(owner);
    }
    ++apArg1->m0->m0;
    return 0;
}
}   // namespace f4m_141d8fba0

// @f4 0x141d8fc80
namespace f4m_141d8fc80 {
struct IntArray_141d8fc80 {
    uint32_t* items;     
    int32_t size;        
    uint32_t sizeAndFlags;
};

struct Outer_141d8fc80 {
    void* unk00;         
    void* key;           
};

struct Source_141d8fc80 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* key;           
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(uint8_t* lock, IntArray_141d8fc80* array, int32_t itemSize);
int* FUN_141d7f7c0(Source_141d8fc80* source, void** out);

int FUN_141d8fc80(Outer_141d8fc80* outer, Source_141d8fc80* source)
{
    if (source->key != outer->key)
        return 0;

    void* local;
    int* value = FUN_141d7f7c0(source, &local);

    IntArray_141d8fc80* array = (IntArray_141d8fc80*)outer->unk00;
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    uint32_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;

    return 0;
}
}   // namespace f4m_141d8fc80

// @f4 0x141d8fd10
namespace f4m_141d8fd10 {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void** data;
    uint32_t capacity;
};

struct ItemArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct Holder {
    ItemArray* array;
};

struct Item {
    char field00[0x20];
    void* value;
};

int FUN_141d8fd10(Holder* holder, Item* item)
{
    ItemArray* array = holder->array;
    void* value = item->value;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < array->base.size && found == 0xffffffff; ++i) {
        if (array->allocator.data[i] == value)
            found = i;
    }
    if (found == 0xffffffff) {
        uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), array->allocator.capacity, 8);
        if (index != 0xffffffff) {
            void** slot = &array->allocator.data[index];
            if (slot)
                *slot = value;
        }
    }
    return 0;
}
}   // namespace f4m_141d8fd10

// @f4 0x141d8fde0
namespace f4m_141d8fde0 {
// src: PC_PDB_2019 0x141d8fde0

struct hknpBodyId
{
    unsigned int m_value;
    hknpBodyId();
};

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;

    char pad_00[0x20];
    void* m_collidable;     // 0x20
};

extern void FUN_1414d7200(void* allocator, void* array, int elementSize);
extern char DAT_14382a4d0;

struct hknpBodyIdArray
{
    hknpBodyId* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const hknpBodyId& id)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
            FUN_1414d7200(&DAT_14382a4d0, this, sizeof(hknpBodyId));
        hknpBodyId* slot = &m_data[m_size];
        if (slot)
            *slot = id;
        ++m_size;
    }
};

struct BodyIdCollector
{
    void* const* m_target;
    bhkNPCollisionObject** m_found;
    hknpBodyIdArray* m_ids;
};

int FUN_141d8fde0(const BodyIdCollector* self, bhkNPCollisionObject* apColObj)
{
    if (apColObj->m_collidable != *self->m_target)
        return 0;

    *self->m_found = apColObj;
    self->m_ids->pushBack(apColObj->GetBodyId());

    return 0;
}
}   // namespace f4m_141d8fde0

// @f4 0x141d8fe90
namespace f4m_141d8fe90 {
// Four floats handled as one SIMD value.
struct Vector4 {
    Vector4() {}
    Vector4(const Vector4& other) : quad(other.quad) {}

    __m128 quad;
};

// The id of a body in the physics world; 0x7FFFFFFF means none.
struct BodyId {
    uint32_t value;
};

// What is known about a body's motion; the flags at +0x40 are tested here.
struct MotionInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flags;
};

struct Body {
    BodyId FUN_141d7f7c0();
    MotionInfo* FUN_141d7f660();
    bool FUN_141d7f8a0(Vector4* velocity);
    void FUN_141d7f930(const Vector4* velocity);
};

// Gives every suitable body a velocity: the captured one, added to the body's own unless it is absolute.
struct SetVelocityFunctor {
    uint32_t FUN_141d8fe90(Body* body);

    const Vector4* velocity;
    const bool* absolute;
};

uint32_t SetVelocityFunctor::FUN_141d8fe90(Body* body)
{
    if (body->FUN_141d7f7c0().value != 0x7FFFFFFF) {
        if (!(body->FUN_141d7f660()->flags & 5)) {
            Vector4 result = *velocity;
            if (!*absolute) {
                Vector4 current;
                if (body->FUN_141d7f8a0(&current)) {
                    result.quad = _mm_add_ps(result.quad, current.quad);
                }
            }
            body->FUN_141d7f930(&result);
        }
    }
    return 0;
}
}   // namespace f4m_141d8fe90

// @f4 0x141d8ff40
namespace f4m_141d8ff40 {
// Four floats packed for scalar SSE math. // src: PDB 1.10.155, Havok 2013 headers
struct hkVector4f {
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

// Handle of a body in the physics world; 0x7FFFFFFF marks "no body". // src: PDB 1.10.155
struct hknpBodyId {
    int m_value;
};

// A rigid body of the physics system; only the flag word the visitor tests is named. // src: reasoned
struct hknpBody {
    unsigned char pad_00[0x40];
    unsigned short m_flags;
};

struct bhkNPCollisionObject; // src: CommonLibF4

// Captures of the visitor that drives the angular velocities of NPC collision
// objects. // src: PDB 1.10.155
struct SetNPCollisionAngularVelocityVisitor {
    const hkVector4f* velocity; // target angular velocity
    const bool* absolute;       // when false, the body's current angular velocity is added
};

hknpBodyId* FUN_141d7f7c0(bhkNPCollisionObject* object, hknpBodyId* bodyId); // bhkNPCollisionObject::GetBodyId // src: PDB 1.10.155
hknpBody* FUN_141d7f660(bhkNPCollisionObject* object);                       // bhkNPCollisionObject::GetBody // src: PDB 1.10.155
bool FUN_141d7f9c0(bhkNPCollisionObject* object, hkVector4f* angularVelocity); // bhkNPCollisionObject::GetAngularVelocity // src: PDB 1.10.155
void FUN_141d7fa50(bhkNPCollisionObject* object, const hkVector4f* angularVelocity); // bhkNPCollisionObject::SetAngularVelocity // src: PDB 1.10.155

// <lambda_e09934638fed2e0279aac207c119b0a0>::operator(): the visitor of a
// scenegraph traversal that sets the angular velocity of each NPC collision
// object it visits. // src: PDB 1.10.155
int FUN_141d8ff40(const SetNPCollisionAngularVelocityVisitor* visitor, bhkNPCollisionObject* object)
{
    hknpBodyId bodyId;
    if (FUN_141d7f7c0(object, &bodyId)->m_value != 0x7FFFFFFF
        && (FUN_141d7f660(object)->m_flags & 5) == 0) {
        hkVector4f velocity = *visitor->velocity;
        hkVector4f bodyAngVel;
        if (!*visitor->absolute && FUN_141d7f9c0(object, &bodyAngVel))
            velocity.m_quad = _mm_add_ps(velocity.m_quad, bodyAngVel.m_quad);
        FUN_141d7fa50(object, &velocity);
    }
    return 0;
}
}   // namespace f4m_141d8ff40

// @f4 0x141d8ffe0
namespace f4m_141d8ffe0 {
extern "C" void* FUN_141d7f7c0(void* self, void* out);
extern "C" void* FUN_141d7f660(void* self);

extern "C" bool FUN_141d8ffe0(void** out, void* self)
{
    void* local;
    void* p = FUN_141d7f7c0(self, &local);
    if (*static_cast<uint32_t*>(p) != 0x7FFFFFFF) {
        void* q = FUN_141d7f660(self);
        *static_cast<uint8_t*>(*out) = (static_cast<uint8_t*>(q)[0x40] & 5) == 0;
    }
    return *static_cast<uint8_t*>(*out) != 0;
}
}   // namespace f4m_141d8ffe0
