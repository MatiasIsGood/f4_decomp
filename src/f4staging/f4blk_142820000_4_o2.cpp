// src/f4staging/f4blk_142820000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>

// @f4 0x142824090
namespace f4m_142824090 {
struct BSGraphics_TriShape;  // BSGraphics::TriShape
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSGraphics::TriShape*, BSScrapArrayAllocator>
struct BSGraphics_TriShapePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_142824090();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSGraphics_TriShapePtrArrayScrap::FUN_142824090()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_142824090

// @f4 0x1428240c0
namespace f4m_1428240c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1428240c0(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1428240c0

// @f4 0x142824120
namespace f4m_142824120 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_142824120(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_142824120

// @f4 0x142824150
namespace f4m_142824150 {
// One 0x1008-byte queue element.
struct QueueItem {
    uint8_t data[0x1008];
};

// A block of 32 elements; the link to the next block is stored right after the last element.
struct QueueBlock {
    QueueItem items[32];

    QueueItem* End() { return items + 32; }
    QueueBlock*& Next() { return *(QueueBlock**)End(); }
};

// A FIFO queue stored in a chain of blocks, with a list of spare blocks.
struct BlockQueue {
    void* unk00;
    QueueBlock* first;
    QueueBlock** tail;
    QueueBlock* last;
    QueueBlock* spare;
    QueueItem* back;
    QueueItem* front;
    uint32_t count;

    // Unlinks and frees the first block; the next block's start becomes the front.
    void PopBlock()
    {
        QueueBlock* next = first->Next();
        if (first == last) {
            back = 0;
            front = 0;
            tail = &first;
            last = 0;
        } else {
            front = next->items;
        }
        FUN_141b138c0(first);
        first = next;
    }

    void FUN_141b138c0(QueueBlock* block);
    void FUN_141b13890();
    void FUN_142824150();
};

// Empties the queue: drops every element, frees the used blocks and the spare ones, then finishes with FUN_141b13890.
void BlockQueue::FUN_142824150()
{
    while (count != 0) {
        QueueBlock* block = first;
        ++front;
        QueueItem* end = block->End();
        if (front >= end) {
            QueueBlock* next = *(QueueBlock**)end;
            if (block == last) {
                back = 0;
                front = 0;
                tail = &first;
                last = 0;
            } else {
                front = next->items;
            }
            FUN_141b138c0(block);
            first = next;
        }
        --count;
    }
    while (first)
        PopBlock();
    last = 0;
    back = 0;
    front = 0;
    tail = &first;
    while (spare) {
        QueueBlock* next = spare->Next();
        FUN_141b138c0(spare);
        spare = next;
    }
    FUN_141b13890();
}
}   // namespace f4m_142824150

// @f4 0x142824260
namespace f4m_142824260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142824260(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_142824260

// @f4 0x1428242c0
namespace f4m_1428242c0 {
struct TextureArrayDescription {
    void* data;
    unsigned char reserved[32];
};

struct TextureArrayInfo {
    TextureArrayDescription Descs[5];
};

extern "C" void FUN_141b0f2e0(void* manager, void* block, bool discard);
extern "C" void FUN_141b0f450(char* manager, unsigned int* fence);

extern unsigned char DAT_1438cc980[1];
extern unsigned int DAT_1438cce00;

void FUN_1428242c0(TextureArrayInfo* info)
{
    TextureArrayDescription* desc = info->Descs + 5;
    for (int i = 4; i >= 0; --i) {
        --desc;
        void* block = desc->data;
        if (block) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(reinterpret_cast<char*>(DAT_1438cc980), &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, block, false);
            desc->data = 0;
        }
    }
}
}   // namespace f4m_1428242c0

// @f4 0x142824390
namespace f4m_142824390 {
// src: PC_PDB_2019 0x142824390
// BSVisit::BSVisitControl DoEnableWeaponBlood::operator()(NiAVObject* apAVObject)

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

class NiRTTI;
class BSGeometry;

class NiAVObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual BSGeometry* IsGeometry();
};

class BSShaderProperty
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const NiRTTI* GetRTTI() const;

    void SetFlag(unsigned int auiFlag, bool abValue);
    bool GetFlag(unsigned int auiFlag) const { return (ulFlags & (1ull << auiFlag)) > 0; }

    char pad08[0x2c - 8];
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
};

struct BSGeometryRendererData
{
    char pad00[0x28];
    unsigned short usFlags;
};

class BSGeometry
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void SetSkinnedDecalsEnabled(bool abEnabled);

    char pad08[0x130 - 8];
    BSGeometryRendererData* pRendererData;
    BSShaderProperty* pShaderProperty;
};

extern NiRTTI DAT_146721908;

struct DoEnableWeaponBlood
{
    unsigned int uiFlag;
    bool bEnabled;

    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);
};

BSVisit::BSVisitControl DoEnableWeaponBlood::operator()(NiAVObject* apAVObject)
{
    BSGeometry* pGeometry = apAVObject->IsGeometry();
    if (pGeometry)
    {
        BSShaderProperty* pProperty = pGeometry->pShaderProperty;
        if (pProperty && pProperty->GetFlag(uiFlag) && !pProperty->GetFlag(35))
        {
            pGeometry->SetSkinnedDecalsEnabled(!bEnabled);
            pProperty->SetFlag(0x31, true);
            BSGeometryRendererData* pRendererData = pGeometry->pRendererData;
            if (pRendererData && pProperty->GetRTTI() == &DAT_146721908)
                pRendererData->usFlags &= 0xfe01;
            pGeometry->pShaderProperty->iLastRenderPassState = 0x7fffffff;
        }
    }
    return BSVisit::BSVISIT_CONTINUE;
}
}   // namespace f4m_142824390

// @f4 0x142824490
namespace f4m_142824490 {
namespace BSVisit {
enum BSVisitControl {
    BSVisitControl_Continue = 0
};
}

struct NiAVObject;

struct NiAVObjectVtbl {
    uint8_t pad00[0x40];
    NiAVObject* (*GetParent)(NiAVObject* object);
};

struct NiAVObject {
    NiAVObjectVtbl* vtable;
    uint8_t pad08[0x128];
    NiAVObject* geometryData;
};

class DoSetAlphaTestRef {
public:
    bool (*fpGeometryTest)(NiAVObject* object);
    uint8_t uiRef;
    uint8_t pad09[3];
    bool BlendedGeomOnly;

    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);
};

// src: PC_PDB_2019 0x142824490
BSVisit::BSVisitControl DoSetAlphaTestRef::operator()(NiAVObject* apAVObject)
{
    NiAVObject* parent = apAVObject->vtable->GetParent(apAVObject);
    if (parent) {
        NiAVObject* geometry = *(NiAVObject**)((uint8_t*)parent + 0x130);
        if (geometry && fpGeometryTest(parent) && (!BlendedGeomOnly || (*(uint16_t*)((uint8_t*)geometry + 0x28) & 1))) {
            *(uint16_t*)((uint8_t*)geometry + 0x28) |= 0x200;
            *(uint8_t*)((uint8_t*)geometry + 0x2a) = uiRef;
        }
    }
    return BSVisit::BSVisitControl_Continue;
}
}   // namespace f4m_142824490

// @f4 0x1428244f0
namespace f4m_1428244f0 {
class DispatchInterface1428244f0_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1428244f0_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_146721908[];
extern unsigned char DAT_146722d90[];

uint32_t FUN_1428244f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1428244f0_1f*>(value1)->Invoke();
    if (callResult1 == reinterpret_cast<uintptr_t>(DAT_146721908)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
        *reinterpret_cast<uint32_t*>(value1 + 0x80) = value5;
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value4 + 0x4);
        *reinterpret_cast<uint32_t*>(value1 + 0x84) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(value4 + 0x8);
        *reinterpret_cast<uint32_t*>(value1 + 0x88) = value9;
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(value4 + 0xc);
        *reinterpret_cast<uint32_t*>(value1 + 0x8c) = value11;
        return 0;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1428244f0_34*>(value1)->Invoke();
    if (callResult2 != reinterpret_cast<uintptr_t>(DAT_146722d90)) {
        return 0;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6);
    *reinterpret_cast<uint32_t*>(value1 + 0x80) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(value6 + 0x4);
    *reinterpret_cast<uint32_t*>(value1 + 0x84) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(value6 + 0x8);
    *reinterpret_cast<uint32_t*>(value1 + 0x88) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(value6 + 0xc);
    *reinterpret_cast<uint32_t*>(value1 + 0x8c) = value13;
    return 0;
}
}   // namespace f4m_1428244f0

// @f4 0x142824570
namespace f4m_142824570 {
extern unsigned char DAT_146721908[];  // BSLightingShaderProperty::ms_RTTI  // src: PDB 1.10.155
extern unsigned char DAT_146722d90[];  // BSGrassShaderProperty::ms_RTTI  // src: PDB 1.10.155

void FUN_1427bc3e0(void* apProperty, int aFlag, bool aEnable);  // BSShaderProperty::SetFlag  // src: PDB 1.10.155

struct NiColorA
{
    float r;  // 0
    float g;  // 4
    float b;  // 8
    float a;  // c
};

struct BSShaderPropertyLike
{
    virtual void v0() {}
    virtual void v1() {}
    virtual const unsigned char* GetRTTI() const { return nullptr; }  // vtable slot 2, +0x10
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void Update(void* apAVObject) {}  // vtable slot 42, +0x150

    char pad[0x68];
    float projectedUVParams[4];  // 0x70
    float projectedUVColor[4];   // 0x80
};

struct NiUpdateDataLike
{
    char pad[0x138];
    BSShaderPropertyLike* shaderProperty;  // 0x138
};

struct DoSetProjectedUVData
{
    const NiColorA* rParams;  // 0  // src: PDB 1.10.155
    const NiColorA* rColor;   // 8  // src: PDB 1.10.155
};

int FUN_142824570(DoSetProjectedUVData* apThis, NiUpdateDataLike* apAVObject)  // DoSetProjectedUVData::operator()  // src: PDB 1.10.155
{
    BSShaderPropertyLike* property = apAVObject->shaderProperty;
    if (property != nullptr && (property->GetRTTI() == DAT_146721908 || property->GetRTTI() == DAT_146722d90))
    {
        FUN_1427bc3e0(property, 23, true);
        const NiColorA* params = apThis->rParams;
        property->projectedUVParams[0] = params->r;
        property->projectedUVParams[1] = params->g;
        property->projectedUVParams[2] = params->b;
        property->projectedUVParams[3] = params->a;
        const NiColorA* color = apThis->rColor;
        property->projectedUVColor[0] = color->r;
        property->projectedUVColor[1] = color->g;
        property->projectedUVColor[2] = color->b;
        property->projectedUVColor[3] = color->a;
        property->Update(apAVObject);
    }
    return 0;
}
}   // namespace f4m_142824570

// @f4 0x142824640
namespace f4m_142824640 {
// src: modding community (NiColorA)
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// src: modding community (NiRTTI)
struct NiRTTI
{
    const char*   name;
    const NiRTTI* parent;
};

extern const NiRTTI DAT_146721908; // the RTTI of the first matching property class
extern const NiRTTI DAT_146722d90; // the RTTI of the second matching property class

// src: reasoned (a shader property; GetRTTI is slot 2)
class Property_14282464
{
public:
    virtual void          Unk00();
    virtual void          Unk01();
    virtual const NiRTTI* GetRTTI() const; // slot 2

    uint8_t  unk08[0x68];
    NiColorA color; // 0x70
};

// src: reasoned
struct Geometry_142824640
{
    uint8_t            unk000[0x138];
    Property_14282464* property; // 0x138
};

// src: reasoned
struct ColorVisitor_142824640
{
    int32_t FUN_142824640(Geometry_142824640* geometry);

    const NiColorA* color; // 0x00
};

// Sets the colour on the geometry's property when it is one of the two matching classes. Always continues.
int32_t ColorVisitor_142824640::FUN_142824640(Geometry_142824640* geometry)
{
    Property_14282464* property = geometry->property;
    if (property && (property->GetRTTI() == &DAT_146721908 || property->GetRTTI() == &DAT_146722d90))
    {
        property->color = *color;
    }
    return 0;
}
}   // namespace f4m_142824640

// @f4 0x1428246b0
namespace f4m_1428246b0 {
class DispatchInterface1428246b0_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

bool FUN_1428246b0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult221 = reinterpret_cast<DispatchInterface1428246b0_16*>(arg2)->Invoke();
    if (!(callResult221 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(callResult221 + 0x138);
        if (!(value301 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value301 + 0x30);
            if ((value421 & 0x4000000) > 0) {
                *reinterpret_cast<uint64_t*>(arg1) = arg2;
            } else {
                if (!((0x2000000000000ULL & value421) <= 0)) {
                    *reinterpret_cast<uint64_t*>(arg1) = arg2;
                }
            }
        }
    }
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1);
    return value751 != static_cast<uint64_t>(0);
}
}   // namespace f4m_1428246b0

// @f4 0x142824750
namespace f4m_142824750 {
// The event sink's virtual table.
extern const void* const DAT_142d3ec88[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_142824750(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d3ec88;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142824750

// @f4 0x1428247a0
namespace f4m_1428247a0 {
struct Block_1428247a0 {
    char data[0x1000];
    void* next;  // 1000
};
Block_1428247a0* FUN_142824e00();

// Clears the block's data and link.
inline Block_1428247a0* InitBlock_1428247a0(Block_1428247a0* block)
{
    block->next = 0;
    memset(block->data, 0, sizeof(block->data));
    return block;
}

// A new cleared 4 KB block from FUN_142824e00.
Block_1428247a0* FUN_1428247a0()
{
    Block_1428247a0* block = FUN_142824e00();
    return block ? InitBlock_1428247a0(block) : 0;
}
}   // namespace f4m_1428247a0

// @f4 0x1428247e0
namespace f4m_1428247e0 {
// src: reasoned name. A block of a chunked queue: 0x20100 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x20100];    // 000
    QueueBlock200* next;  // 20100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x20100-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_140806280 : public ChunkedQueue200 {
public:
    QueuePosition FUN_1428247e0();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueue200Reader_140806280::FUN_1428247e0()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1428247e0

// @f4 0x142824850
namespace f4m_142824850 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142824850(bool enable);
};

void NiCamera::FUN_142824850(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142824850

// @f4 0x142824880
namespace f4m_142824880 {
extern "C" void FUN_141b138c0(void* alloc, void* page);

struct Item_142824880 {
    uint32_t data[1026];
};

struct Page_142824880 {
    Item_142824880 items[32];
    Page_142824880* next;
};

struct ChunkQueue_142824880 {
    void* alloc;
    Page_142824880* head;
    Page_142824880** tailNext;
    Page_142824880* tail;
    Page_142824880* freeList;
    Item_142824880* headPtr;
    Item_142824880* curItem;
    uint32_t count;

    void PopFrontPage(Page_142824880* cur, Page_142824880* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears all active arena entries and either returns pages to free list or frees them.
// src: PC_PDB_2019 0x142824880
void ChunkQueue_142824880::Clear(bool freePages) {
    while (count != 0) {
        Page_142824880* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_142824880* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_142824880

// @f4 0x1428249d0
namespace f4m_1428249d0 {
// src: PC_PDB_2019 0x1428249d0 (declaration types; members are read and written at byte offsets)

void FUN_141b138c0(uint8_t*, uint8_t*);

void FUN_1428249d0(uint8_t* self, bool a1)
{
    uint64_t t0;
    uint64_t t1;
    *(uint64_t*)(self + 0x30) = (*(uint64_t*)(self + 0x30) + (uint64_t)0x1008);
    t0 = *(uint64_t*)((self + 0x8));
    if ((*(uint64_t*)(self + 0x30) >= (t0 + (uint64_t)0x20100))) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x20100));
        if ((t0 == *(uint64_t*)(self + 0x18))) {
            *(uint64_t*)(self + 0x10) = (uint64_t)(self + 0x8);
            *(uint64_t*)(self + 0x28) = (uint64_t)0;
            *(uint64_t*)(self + 0x30) = (uint64_t)0;
            *(uint64_t*)(self + 0x18) = (uint64_t)0;
        } else {
            *(uint64_t*)(self + 0x30) = t1;
        }
        if (((uint8_t)(uint8_t)a1 != (uint8_t)0x0)) {
            FUN_141b138c0(self, (uint8_t*)t0);
        } else {
            *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x20100)) = *(uint64_t*)(self + 0x20);
            *(uint64_t*)(self + 0x20) = *(uint64_t*)((self + 0x8));
        }
        *(uint64_t*)((self + 0x8)) = t1;
    }
    *(uint32_t*)(self + 0x38) = (*(uint32_t*)(self + 0x38) - 1);
}
}   // namespace f4m_1428249d0

// @f4 0x142824a70
namespace f4m_142824a70 {
namespace BSGraphics {

enum class DepthStencilExtraMode : uint32_t;

class Renderer {
public:
    // src: shared symbol map (PC_PDB_2019)
    void DepthStencilStateSetExMode(DepthStencilExtraMode mode);
};

struct DepthStencilExtraState {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xb0 - 0x04];  // +0x04
    uint32_t extraMode;   // +0xb0
};

// The depth-stencil state block sits 0x1b70 bytes past the current-state
// base: a per-thread base when present, otherwise the module-wide base.
extern "C" __declspec(thread) char* DAT_146a8cb20;
extern "C" char* DAT_1461ddc68;

void Renderer::DepthStencilStateSetExMode(DepthStencilExtraMode mode)
{
    DepthStencilExtraState* state;
    if (DAT_146a8cb20)
        state = reinterpret_cast<DepthStencilExtraState*>(DAT_146a8cb20 + 0x1b70);
    else
        state = reinterpret_cast<DepthStencilExtraState*>(DAT_1461ddc68 + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(mode);
    if (state->extraMode != value) {
        state->flags |= 4u;
        state->extraMode = value;
    }
}

} // namespace BSGraphics
}   // namespace f4m_142824a70

// @f4 0x142824ac0
namespace f4m_142824ac0 {
// Does nothing (an empty override or callback).
void FUN_142824ac0()
{
}
}   // namespace f4m_142824ac0

// @f4 0x142824ad0
namespace f4m_142824ad0 {
struct ResultPair_142824ad0
{
    uint64_t value;   
    uint64_t unk08;   
};

struct SourceObject_142824ad0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

ResultPair_142824ad0* FUN_142824ad0(SourceObject_142824ad0* source, ResultPair_142824ad0* result)
{
    uint64_t base = source->unk18;
    uint64_t value = source->unk28;

    if (base != 0)
    {
        uint64_t candidate = base + 0x20100;
        if (value >= candidate)
        {
            uint64_t deref = *(uint64_t*)candidate;
            if (deref != 0)
                value = deref;
        }
    }

    result->value = value;
    result->unk08 = 0;
    return result;
}
}   // namespace f4m_142824ad0

// @f4 0x142824b10
namespace f4m_142824b10 {
extern unsigned int DAT_146721c1c;
unsigned int FUN_142824b10()
{
    return DAT_146721c1c;
}
}   // namespace f4m_142824b10

// @f4 0x142824b20
namespace f4m_142824b20 {
struct Vec3_142824b20
{
    float x, y, z;
};

struct Object_142824b20
{
    char pad00[0xb8];
    Vec3_142824b20* direction;      // 0xb8
    char padc0[8];
    float scale;                    // 0xc8

    Vec3_142824b20* FUN_142824b20(Vec3_142824b20* out);
};

// Writes the scaled direction vector.
Vec3_142824b20* Object_142824b20::FUN_142824b20(Vec3_142824b20* out)
{
    float s = scale;
    *out = *direction;
    out->x *= s;
    out->y *= s;
    out->z *= s;
    return out;
}
}   // namespace f4m_142824b20

// @f4 0x142824b70
namespace f4m_142824b70 {
// Stand-in for the object this getter reads; only the flag word at 0x28 is known.
struct Unk142824B70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
};

static_assert(offsetof(Unk142824B70, unk28) == 0x28, "flag word offset");

// Returns bit 15 of the flag word.
unsigned int FUN_142824b70(const Unk142824B70* obj) {
    return obj->unk28 >> 15;
}
}   // namespace f4m_142824b70

// @f4 0x142824b80
namespace f4m_142824b80 {
struct Entry_142824b80 {
    char pad00[0x1c];
    uint32_t value;  // 1C
};
struct Object_142824b80 {
    char pad00[0x358];
    Entry_142824b80* entries[1];  // 358
};

// The value at +0x1c of entry index of the pointer array at +0x358.
uint32_t FUN_142824b80(Object_142824b80* object, int32_t index)
{
    return object->entries[index]->value;
}
}   // namespace f4m_142824b80

// @f4 0x142824b90
namespace f4m_142824b90 {
struct Object_142824b90 {
    char pad00[0x198];
    void* entries[1];  // 198
};

// Returns entry index of the pointer array at +0x198.
void* FUN_142824b90(Object_142824b90* object, uint32_t index)
{
    return object->entries[index];
}
}   // namespace f4m_142824b90

// @f4 0x142824ba0
namespace f4m_142824ba0 {
struct Obj {
    char m_pad_0x0[0x560];
    int m_value;
};

int FUN_142824ba0(Obj* self) { return self->m_value; }
}   // namespace f4m_142824ba0

// @f4 0x142824bb0
namespace f4m_142824bb0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray142824bb0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_142824bb0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray142824bb0::FUN_142824bb0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_142824bb0

// @f4 0x142824bf0
namespace f4m_142824bf0 {
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

void FUN_142824bf0(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10d50(arg1 + 0x18, reinterpret_cast<uintptr_t>(&localState1), (arg2 > arg3) ? arg2 : arg3, 8);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(arg3 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x18) = arg3;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_142824bf0

// @f4 0x142824cc0
namespace f4m_142824cc0 {
struct Obj { char m_pad[1]; };
Obj* FUN_142824cc0(Obj* self) { return (Obj*)((char*)self + 0xac); }
}   // namespace f4m_142824cc0

// @f4 0x142824cd0
namespace f4m_142824cd0 {
class NiAVObject {
public:
    bool IsHidden();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::IsHidden()
{
    return flags == 0;
}
}   // namespace f4m_142824cd0

// @f4 0x142824ce0
namespace f4m_142824ce0 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* FUN_142824ce0(Obj* self) { return self->m_value; }
}   // namespace f4m_142824ce0

// @f4 0x142824cf0
namespace f4m_142824cf0 {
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void* FUN_142824cf0(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_142824cf0

// @f4 0x142824d00
namespace f4m_142824d00 {
// FUN_142824d00: returns the byte at +0x158.
// src: reasoned (name unknown)
struct Object_142824d00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint8_t  value;  // 158

    uint8_t FUN_142824d00();
};

uint8_t Object_142824d00::FUN_142824d00()
{
    return value;
}
}   // namespace f4m_142824d00

// @f4 0x142824d10
namespace f4m_142824d10 {
extern unsigned int DAT_1438caf9c;
unsigned int FUN_142824d10()
{
    return DAT_1438caf9c;
}
}   // namespace f4m_142824d10

// @f4 0x142824d20
namespace f4m_142824d20 {
// FUN_142824d20: returns the byte at +0x198.
// src: reasoned (name unknown)
struct Object_142824d20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint8_t  value;  // 198

    uint8_t FUN_142824d20();
};

uint8_t Object_142824d20::FUN_142824d20()
{
    return value;
}
}   // namespace f4m_142824d20

// @f4 0x142824d30
namespace f4m_142824d30 {
struct UnkObject {
    void* unk00;
};

void* FUN_142824d30(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142824d30

// @f4 0x142824d40
namespace f4m_142824d40 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* FUN_142824d40(Obj* self) { return self->m_value; }
}   // namespace f4m_142824d40

// @f4 0x142824d50
namespace f4m_142824d50 {
// One element stored in the indexed table; the field read by this accessor sits at 0x50.
struct Record {
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 unk30;
    __int64 unk38;
    __int64 unk40;
    __int64 unk48;
    int value;  // 0x50
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    int unkB8;
    int unkBC;
    int unkC0;
    int unkC4;
    int unkC8;
    int unkCC;
    int unkD0;
    int unkD4;
    int unkD8;
    int unkDC;
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
};

// The owner object; the pointer to the table of Records lives at 0x198.
struct Owner {
    __int64 unk000;
    __int64 unk008;
    __int64 unk010;
    __int64 unk018;
    __int64 unk020;
    __int64 unk028;
    __int64 unk030;
    __int64 unk038;
    __int64 unk040;
    __int64 unk048;
    __int64 unk050;
    __int64 unk058;
    __int64 unk060;
    __int64 unk068;
    __int64 unk070;
    __int64 unk078;
    __int64 unk080;
    __int64 unk088;
    __int64 unk090;
    __int64 unk098;
    __int64 unk0A0;
    __int64 unk0A8;
    __int64 unk0B0;
    __int64 unk0B8;
    __int64 unk0C0;
    __int64 unk0C8;
    __int64 unk0D0;
    __int64 unk0D8;
    __int64 unk0E0;
    __int64 unk0E8;
    __int64 unk0F0;
    __int64 unk0F8;
    __int64 unk100;
    __int64 unk108;
    __int64 unk110;
    __int64 unk118;
    __int64 unk120;
    __int64 unk128;
    __int64 unk130;
    __int64 unk138;
    __int64 unk140;
    __int64 unk148;
    __int64 unk150;
    __int64 unk158;
    __int64 unk160;
    __int64 unk168;
    __int64 unk170;
    __int64 unk178;
    __int64 unk180;
    __int64 unk188;
    __int64 unk190;
    Record* records;  // 0x198
};

// Returns the value field of the indexed record.  src: indexed table, stride 0xf0.
int FUN_142824d50(Owner* self, uint32_t index) {
    return self->records[index].value;
}
}   // namespace f4m_142824d50

// @f4 0x142824d70
namespace f4m_142824d70 {
struct Obj {
    char m_pad_0x0[0x128];
    void* m_value;
};

void* FUN_142824d70(Obj* self) { return self->m_value; }
}   // namespace f4m_142824d70

// @f4 0x142824d80
namespace f4m_142824d80 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_142824d80 {
    uint8_t items[0x20100];
    Page_142824d80* next;
};

struct ChunkQueue_142824d80 {
    uint64_t unk00;
    Page_142824d80* head;
    Page_142824d80** tailNext;
    Page_142824d80* tail;
    Page_142824d80* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_142824d80(ChunkQueue_142824d80* queue, bool freePages) {
    Page_142824d80* cur = queue->head;
    Page_142824d80* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_142824d80

// @f4 0x142824e00
namespace f4m_142824e00 {
struct Pool_142824e00;

extern "C" void* FUN_141b138a0(Pool_142824e00* pool, unsigned int size);

struct Block_142824e00
{
    unsigned char data[0x20100];
    Block_142824e00* next;
};

struct Pool_142824e00
{
    unsigned char pad_0[0x10];
    Block_142824e00** tail;
    Block_142824e00* current;
    Block_142824e00* recycled;
    unsigned char* cursor;
    Block_142824e00* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142824e00(Pool_142824e00* pool)
{
    Block_142824e00* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x20100)
    {
        Block_142824e00* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142824e00*)FUN_141b138a0(pool, 0x20108);
        }
        if (fresh != 0)
        {
            Block_142824e00** link = &fresh->next;
            *link = 0;
            Block_142824e00** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x1008;
    return result;
}
}   // namespace f4m_142824e00
