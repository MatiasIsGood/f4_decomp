// src/f4staging/f4blk_142310000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142319250
namespace f4m_142319250 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	void** pVtable10;
	volatile unsigned char u18;
};
extern void* DAT_142d274a0[];
extern void* DAT_142eba650[];
extern void* DAT_142eea9c4[];

Object* FUN_142319250(Object* apThis)
{
	apThis->u18 = 0;
	apThis->pVtable = DAT_142d274a0;
	apThis->u8 = 1;
	apThis->pVtable = DAT_142eba650;
	apThis->pVtable10 = DAT_142eea9c4;
	return apThis;
}
}   // namespace f4m_142319250

// @f4 0x142319280
namespace f4m_142319280 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};



Object* FUN_142319280(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_142319280

// @f4 0x1423192b0
namespace f4m_1423192b0 {
void* FUN_1423192b0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1423192b0

// @f4 0x1423192c0
namespace f4m_1423192c0 {
extern "C" char DAT_142eafc20[];
extern "C" char DAT_142eea5f0[];

namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef();
};

template <class T>
class AtomicValueBase {
public:
    volatile T Value;
    AtomicValueBase() {}
};

template <class T>
class AtomicInt : public AtomicValueBase<T> {
public:
    AtomicInt() {}
};

namespace Render {
class ShapeDataInterface : public RefCountVImpl {
public:
    uint64_t unk00;
    uint64_t unk08;
};

class MeshProvider_RCImpl {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void Release();
};

class ShapeMeshProvider {
public:
    uint64_t unk00;
    uint64_t unk08;
    MeshProvider_RCImpl rc;
};
}

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void vfn60();
    virtual void vfn68();
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const uint32_t* pinfo);
};

extern "C" MemoryHeap* DAT_146577eb0;
extern "C" Render::ShapeMeshProvider* FUN_1421d5420(void* mem, Render::ShapeDataInterface* pshape, Render::ShapeDataInterface* pother);

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
};

namespace GFx {
class ShapeDataBase : public Render::ShapeDataInterface {
public:
    const unsigned char* Paths;
    unsigned char Flags;
};

class ResourceId {
public:
    uint32_t Id;
    ResourceId() : Id(0x40000) {}
};

class ResourceBase {
public:
    void* vtable;
    ResourceBase() : vtable(DAT_142eafc20) {}
};

class Resource : public ResourceBase {
public:
    AtomicInt<int> RefCount;
    void* pLib;

    Resource() {
        RefCount.Value = 1;
        pLib = 0;
    }
};

class CharacterDef : public Resource {
public:
    ResourceId Id;
    uint32_t unk1c;
    CharacterDef() {}
};

class ShapeBaseCharacterDef : public CharacterDef {
public:
    Ptr<Render::ShapeMeshProvider> pShapeMeshProvider;
    ShapeBaseCharacterDef() {}
};

class SwfShapeCharacterDefBase : public ShapeBaseCharacterDef {
public:
    SwfShapeCharacterDefBase() {
        vtable = DAT_142eea5f0;
    }
};

class SwfShapeCharacterDef : public SwfShapeCharacterDefBase {
public:
    Ptr<ShapeDataBase> pShape;
    SwfShapeCharacterDef(ShapeDataBase* shp);
};

// src: PC_PDB_2019 0x1423192c0
SwfShapeCharacterDef::SwfShapeCharacterDef(ShapeDataBase* shp)
    : pShape(shp) {
    uint32_t allocStat = 2;
    void* mem = DAT_146577eb0->AllocAutoHeap(this, 0x90, &allocStat);
    Render::ShapeMeshProvider* mesh = mem ? FUN_1421d5420(mem, pShape.pObject, 0) : 0;
    if (pShapeMeshProvider.pObject) {
        pShapeMeshProvider.pObject->rc.Release();
    }
    pShapeMeshProvider.pObject = mesh;
}
}
}
}   // namespace f4m_1423192c0

// @f4 0x142319380
namespace f4m_142319380 {
// src: PDB 1.10.155 (function name)
// src: PDB 1.10.155 (parameter names, layouts, member names, the stream reader's names)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        struct ShapePosInfo
        {
            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, constructor and its parameters, ReadUInt4): a bit reader over SWF data, most
        // significant bit first. ReadUInt4 is forced inline because the library itself declares it so.
        struct StreamContext
        {
            // reads from the start of the data, with no size limit unless one is given
            StreamContext(const unsigned char* pdata, unsigned __int64 sz = static_cast<unsigned __int64>(-1))
                : pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0)
            {
            }

            // a four-bit field starting at the current bit, which may run into the next byte
            __forceinline unsigned int ReadUInt4()
            {
                unsigned int value;
                switch (CurBitIndex)
                {
                case 0:
                    value = pData[CurByteIndex] >> 4;
                    CurBitIndex += 4;
                    break;
                case 1:
                    value = (pData[CurByteIndex] >> 3) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 2:
                    value = (pData[CurByteIndex] >> 2) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 3:
                    value = (pData[CurByteIndex] >> 1) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 4:
                    value = pData[CurByteIndex] & 0x0F;
                    CurBitIndex = 0;
                    ++CurByteIndex;
                    break;
                case 5:
                    value = ((pData[CurByteIndex] & 0x07) << 1) | (pData[CurByteIndex + 1] >> 7);
                    CurBitIndex = 1;
                    ++CurByteIndex;
                    break;
                case 6:
                    value = ((pData[CurByteIndex] & 0x03) << 2) | (pData[CurByteIndex + 1] >> 6);
                    CurBitIndex = 2;
                    ++CurByteIndex;
                    break;
                case 7:
                    value = ((pData[CurByteIndex] & 0x01) << 3) | (pData[CurByteIndex + 1] >> 5);
                    CurBitIndex = 3;
                    ++CurByteIndex;
                    break;
                default:
                    value = 0;
                    break;
                }
                return value;
            }

            const unsigned char* pData;
            unsigned __int64 DataSize;
            unsigned __int64 CurByteIndex;
            unsigned int CurBitIndex;
        };

        // src: PDB 1.10.155 (members)
        class SwfShapeDecoder
        {
        public:
            SwfShapeDecoder(Render::ShapePosInfo* pos, const unsigned char* shapeData, float sfactor);

            StreamContext Stream;
            Render::ShapePosInfo* Pos;
        };

        // Starts decoding shapeData at the position pos holds. The first time, the shape's header is read: the bit
        // widths of the fill and stroke style indices, taken from the data, or from the packed position when decoding
        // resumes inside the data; the pen and the styles are reset. Later, the reader just moves to the position.
        SwfShapeDecoder::SwfShapeDecoder(Render::ShapePosInfo* pos, const unsigned char* shapeData, float sfactor)
            : Stream(shapeData), Pos(pos)
        {
            if (!Pos->Initialized)
            {
                Pos->Sfactor = sfactor;
                Pos->FillBase = Pos->StrokeBase = 0;
                if (pos->Pos == 0)
                {
                    Pos->NumFillBits = Stream.ReadUInt4();
                    Pos->NumStrokeBits = Stream.ReadUInt4();
                }
                else
                {
                    // the packed position: byte index above bit 11, the two widths, the bit index in the low bits
                    Pos->NumFillBits = (pos->Pos >> 7) & 0xF;
                    Pos->NumStrokeBits = (pos->Pos >> 3) & 0xF;
                    Stream.CurByteIndex = pos->Pos >> 11;
                    Stream.CurBitIndex = pos->Pos & 7;
                }
                Pos->LastX = Pos->LastY = 0;
                Pos->Fill0 = Pos->Fill1 = Pos->Stroke = 0;
                Pos->Initialized = true;
            }
            else
            {
                Stream.CurByteIndex = pos->Pos >> 11;
                Stream.CurBitIndex = pos->Pos & 7;
            }
        }
    }
}
}   // namespace f4m_142319380

// @f4 0x142319740
namespace f4m_142319740 {
namespace Scaleform
{
    struct ArrayDefaultPolicy;
    template <class T, int SID> struct AllocatorGH;
    template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
        ~ArrayDataBase();
    };
    namespace Render
    {
        struct FillStyleType;
    }
}

typedef Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType,
    Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>,
    Scaleform::ArrayDefaultPolicy> FUN_142319740_FillStyleArrayData;

// Destroys the fill-style array data (a destructor thunk that only forwards). Name unknown.
void FUN_142319740(FUN_142319740_FillStyleArrayData* apData)
{
    apData->~FUN_142319740_FillStyleArrayData();
}
}   // namespace f4m_142319740

// @f4 0x142319750
namespace f4m_142319750 {
void FUN_142319820();

void FUN_142319750(void)
{
    FUN_142319820();
    return;
}
}   // namespace f4m_142319750

// @f4 0x142319760
namespace f4m_142319760 {
void FUN_1423197a0();

void FUN_142319760(void)
{
    FUN_1423197a0();
    return;
}
}   // namespace f4m_142319760

// @f4 0x142319770
namespace f4m_142319770 {
void FUN_142319820();

void FUN_142319770(void)
{
    FUN_142319820();
    return;
}
}   // namespace f4m_142319770

// @f4 0x142319780
namespace f4m_142319780 {
void FUN_1423197a0();

void FUN_142319780(void)
{
    FUN_1423197a0();
    return;
}
}   // namespace f4m_142319780

// @f4 0x142319790
namespace f4m_142319790 {
void FUN_142319820();

void FUN_142319790(void)
{
    FUN_142319820();
    return;
}
}   // namespace f4m_142319790

// @f4 0x1423197a0
namespace f4m_1423197a0 {
struct SharedObject;

// Heap interface; only Free (slot 12) is used here.
class MemoryHeap
{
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
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

void FUN_14210ec90(SharedObject* object);

// Key paired with a reference to a shared object.
struct KeyedReference
{
    uint64_t key;
    SharedObject* object;  // 0x08
};

// Plain array of keyed references on the global heap.
struct KeyedReferenceArray
{
    KeyedReference* data;  // 0x00
    uint64_t size;         // 0x08

    void FUN_1423197a0();
};

// Drops the references, last first, then frees the storage.
void KeyedReferenceArray::FUN_1423197a0()
{
    KeyedReference* entry = data + size - 1;
    for (uint64_t count = size; count; --count)
    {
        if (entry->object)
            FUN_14210ec90(entry->object);
        --entry;
    }
    if (data)
        DAT_146577eb0->Free(data);
}
}   // namespace f4m_1423197a0

// @f4 0x142319820
namespace f4m_142319820 {
struct Allocator_14231e5d0;

struct Object_142319820
{
    uint8_t unk00[0x18];     
    void* unk18;             
    void* unk20;             
};

struct Owner_142319820
{
    Object_142319820* data;   
    uint64_t count;          
};

void FUN_14210ec90(void* ptr);

struct Manager_142319820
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
    virtual void unk60(void* data); 
};

extern Allocator_14231e5d0* DAT_146577eb0;

void FUN_142319820(Owner_142319820* owner)
{
    uint64_t count = owner->count;
    Object_142319820* entry = owner->data + count - 1;
    while (count != 0)
    {
        if (entry->unk20)
            FUN_14210ec90(entry->unk20);
        if (entry->unk18)
            FUN_14210ec90(entry->unk18);
        --entry;
        --count;
    }
    if (owner->data)
        (*reinterpret_cast<Manager_142319820**>(&DAT_146577eb0))->unk60(owner->data);
}
}   // namespace f4m_142319820

// @f4 0x1423198b0
namespace f4m_1423198b0 {
extern char DAT_142eba6e0;
extern void* DAT_146577eb0;

void FUN_14210ec90(void* obj);
void FUN_14210ead0(void* self);

// Slot 12 of the global heap allocator's vtable releases a block.
struct AllocVTable {
    void* reserved[12];
    void (*release)(void* allocator, void* block);
};

struct Allocator {
    AllocVTable* vtable;
};

struct Target {
    void* vptr;
    char reserved08[0x18];
    char* data;
    uint32_t firstCount;
    uint32_t secondCount;
};

// FUN_1423198b0: releases the two pointer tables held by the target.
void FUN_1423198b0(Target* self)
{
    char* p = self->data;
    uint32_t j = 0;
    uint32_t i = 0;

    self->vptr = &DAT_142eba6e0;

    if (self->firstCount > j) {
        do {
            void* q = *(void**)(p + 8);
            if (q != NULL) FUN_14210ec90(q);
            ++i;
            p += 0x10;
        } while (i < self->firstCount);
    }

    if (self->secondCount > j) {
        p += 0x18;
        do {
            void* second = *(void**)(p + 8);
            if (second != NULL) FUN_14210ec90(second);
            void* first = *(void**)(p);
            if (first != NULL) FUN_14210ec90(first);
            ++j;
            p += 0x28;
        } while (j < self->secondCount);
    }

    Allocator* allocator = (Allocator*)DAT_146577eb0;
    allocator->vtable->release(allocator, self->data);
    FUN_14210ead0(self);
}
}   // namespace f4m_1423198b0

// @f4 0x142319960
namespace f4m_142319960 {
struct Vtable_142319960 {
    void* unk00;                          
    void* unk08;                          
    void* unk10;                          
};

struct Inner_142319960 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Target_142319960 {
    uint64_t unk00;                       
    uint64_t unk08;                       
    Inner_142319960 inner;                
};

struct Object_142319960 {
    const Vtable_142319960* vtable;       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    Target_142319960* unk20;              
    void* unk28;                          
};

extern const char DAT_142eea570;
extern void* DAT_142eafc20;

void FUN_14210ec90(void* obj);

void FUN_142319960(Object_142319960* self)
{
    void* field = self->unk28;
    if (field)
        FUN_14210ec90(field);

    (&self->vtable)[0] = (const Vtable_142319960*)&DAT_142eea570;

    Target_142319960* target = self->unk20;
    if (target)
        target->inner.unk10();

    self->vtable = (const Vtable_142319960*)&DAT_142eafc20;
}
}   // namespace f4m_142319960

// @f4 0x1423199b0
namespace f4m_1423199b0 {
typedef uint64_t (*MemberCallback1423199b0_24)(uint64_t);

extern unsigned char DAT_142eea570[];
extern unsigned char DAT_142eafc20[];

uint64_t FUN_1423199b0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eea570);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value191 == 0)) {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value191 + 0x10);
        (*reinterpret_cast<const MemberCallback1423199b0_24*>(value281 + 0x10))((value191 + 16));
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
    return reinterpret_cast<uintptr_t>(DAT_142eafc20);
}
}   // namespace f4m_1423199b0

// @f4 0x1423199f0
namespace f4m_1423199f0 {
struct Object;

struct Member10_Object
{
	char data[0x18];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member28_Object k28;
};

void FUN_142319820(void*);
void FUN_1423197a0(void*);

void FUN_1423199f0(Object* apThis)
{
	FUN_142319820(&apThis->k28);
	FUN_1423197a0(&apThis->k10);
}
}   // namespace f4m_1423199f0

// @f4 0x142319a90
namespace f4m_142319a90 {
struct HandleOwner_142319a90;

struct HandleInner_142319a90 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg);
};

struct HandleTarget_142319a90 {
    uint64_t unk00;
    uint64_t unk08;
    HandleInner_142319a90 inner;
};

struct HandleHolder_142319a90 {
    HandleTarget_142319a90* target;
};

HandleHolder_142319a90* FUN_142319a90(HandleHolder_142319a90* holder, void* value)
{
    HandleTarget_142319a90* current = holder->target;
    if (current) {
        current->inner.unk10(value);
    }
    holder->target = (HandleTarget_142319a90*)value;
    return holder;
}
}   // namespace f4m_142319a90

// @f4 0x142319b00
namespace f4m_142319b00 {
struct BSTArrayBase_142319b00 {
    void* data;
};

void* FUN_142319b00(const BSTArrayBase_142319b00* array, uint64_t index)
{
    return (char*)array->data + index * 5 * 8;
}
}   // namespace f4m_142319b00

// @f4 0x142319b10
namespace f4m_142319b10 {
struct BSTArrayBase_142319b10 {
    void* data;
};

void* FUN_142319b10(const BSTArrayBase_142319b10* array, uint64_t index)
{
    return (char*)array->data + index * 5 * 8;
}
}   // namespace f4m_142319b10

// @f4 0x142319b20
namespace f4m_142319b20 {
__int64 FUN_142319b20(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142319b20

// @f4 0x142319b30
namespace f4m_142319b30 {
__int64 FUN_142319b30(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142319b30

// @f4 0x142319b40
namespace f4m_142319b40 {
__int64 FUN_142319b40(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142319b40

// @f4 0x142319b50
namespace f4m_142319b50 {
// Shared header externs (declared by the unit too; redeclaration is fine):
extern const unsigned char DAT_142eafc20[];
extern const unsigned char DAT_142eea570[];
extern unsigned __int64 DAT_146577eb0;

// Pack-declared callee:
void FUN_14210ec90(void* pObject);

// Forward declarations for pointer types used in Object_142319b50
struct ShapeMeshProvider;
struct ShapeDataInterface;

// Fields below 0x20 are unknown members; name them by offset rather than pad arrays.
struct Object_142319b50 {
    void* volatile            vftable;            // 0x00
    uint64_t                  unk08;              // 0x08
    uint64_t                  unk10;              // 0x10
    uint64_t                  unk18;              // 0x18
    ShapeMeshProvider* volatile pShapeMeshProvider; // 0x20
    ShapeDataInterface*       pShape;             // 0x28
};

struct MeshProviderSubobject {
    virtual void Unk00() {}
    virtual void Unk01() {}
    virtual void Release() {}          // slot 2
};

struct ShapeMeshProvider {
    uint64_t                unk00;          // 0x00
    uint64_t                unk08;          // 0x08
    MeshProviderSubobject   provider;       // 0x10
};

struct ShapeDataInterface {
    virtual void Unk00() {}
    virtual void Unk01() {}
    virtual void Release() {}
};

struct Heap_142319b50 {
    virtual void Unk00() {}
    virtual void Unk01() {}
    virtual void Unk02() {}
    virtual void Unk03() {}
    virtual void Unk04() {}
    virtual void Unk05() {}
    virtual void Unk06() {}
    virtual void Unk07() {}
    virtual void Unk08() {}
    virtual void Unk09() {}
    virtual void Unk10() {}
    virtual void Unk11() {}
    virtual void Free(void* block) {}  // slot 12 -> [vtable + 0x60]
};

void FUN_14210ec90(void* pObject);

void* FUN_142319b50(void* thisptr, int flags) {
    Object_142319b50* obj = (Object_142319b50*)thisptr;

    // this->pShape  (release first refcounted object)
    ShapeDataInterface* pShape = obj->pShape;
    if (pShape != nullptr)
        FUN_14210ec90(pShape);

    obj->vftable = (void*)DAT_142eea570;      // ShapeBaseCharacterDef vtable

    // this->pShapeMeshProvider -> subobject->Release()
    ShapeMeshProvider* provider = obj->pShapeMeshProvider;
    if (provider != nullptr)
        provider->provider.Release();

    obj->vftable = (void*)DAT_142eafc20;      // Resource vtable

    if ((flags & 1) != 0)
        ((Heap_142319b50*)DAT_146577eb0)->Free(thisptr);

    return thisptr;
}
}   // namespace f4m_142319b50

// @f4 0x142319bc0
namespace f4m_142319bc0 {
// src: PC_PDB_2019 0x142319bc0
// Scaleform::GFx::ShapeBaseCharacterDef::`scalar deleting destructor'

extern void* DAT_142eea570; // ShapeBaseCharacterDef vftable
extern void* DAT_142eafc20; // base vftable

struct ShapeInterface {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
};

struct ShapeTarget {
    char pad00[0x10];
    ShapeInterface iface; // +0x10
};

struct ShapeBaseCharacterDef {
    void* vtable;        // +0x00
    char unk08[0x18];    // +0x08
    ShapeTarget* target; // +0x20
};

struct MemoryHeap {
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
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* memory); // +0x60
};

extern MemoryHeap* DAT_146577eb0;

void* FUN_142319bc0(ShapeBaseCharacterDef* self, unsigned int flags)
{
    self->vtable = &DAT_142eea570;
    if (self->target)
        self->target->iface.Unk10();
    self->vtable = &DAT_142eafc20;
    if (flags & 1)
        DAT_146577eb0->Free(self);
    return self;
}
}   // namespace f4m_142319bc0

// @f4 0x142319cb0
namespace f4m_142319cb0 {
class DispatchInterface142319cb0_1b {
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
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_142319cb0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint64_t value1 = DAT_146577eb0;
    outputValue1 = 0x103;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142319cb0_1b*>(value1)->Invoke(arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg4);
    return callResult1;
}
}   // namespace f4m_142319cb0

// @f4 0x142319f80
namespace f4m_142319f80 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
};

struct Holder
{
    uint8_t unknown000[0x10];
    VirtualObject unknown010;
};

struct Object
{
    uint8_t unknown000[0x20];
    Holder* unknown020;
};

Holder** FUN_142319f80(Object* object, Holder** destination)
{
    Holder* holder = object->unknown020;
    if (holder != NULL)
        holder->unknown010.unknown008();
    *destination = object->unknown020;
    return destination;
}
}   // namespace f4m_142319f80

// @f4 0x142319fc0
namespace f4m_142319fc0 {
namespace Scaleform {
class RefCountVImpl;
}
uint8_t * FUN_142319fc0(uint8_t *self,uint8_t *a1, uint8_t *a2);
namespace Scaleform {
class RefCountVImpl {
public:
    void Release();
};
}

extern int64_t * DAT_146577eb0;

uint64_t FUN_1421d5420(uint8_t *, uint8_t *, uint8_t *);

uint8_t * FUN_142319fc0(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    struct { uint8_t *v; } w_v1;
    uint8_t *this_00;
    uint64_t v2;
    uint32_t home_8;

    w_v1.v = (uint8_t *)(*(uint64_t (**)(int64_t *))(**(int64_t **)(self + 0x28) + 0x80))(*(int64_t **)(self + 0x28));
    (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)w_v1.v + 0x88))(w_v1.v,a2);
    home_8 = 2;
    this_00 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint8_t *, uint64_t, uint32_t *))(*DAT_146577eb0 + 0x70))(DAT_146577eb0,self,0x90,&home_8);
    v2 = 0;
    *(uint64_t *)a1 = (this_00 != (uint8_t *)0x0 ? FUN_1421d5420(this_00,w_v1.v,(uint8_t *)0x0) : v2);
    ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    return a1;
}
}   // namespace f4m_142319fc0
