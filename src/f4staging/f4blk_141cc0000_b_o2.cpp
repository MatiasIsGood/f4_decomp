// src/f4staging/f4blk_141cc0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141ccb000
namespace f4m_141ccb000 {
struct NiRTTI;
extern const NiRTTI DAT_146098db0;

class BSOcclusionPlane {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSOcclusionPlane::GetRTTI() const
{
    return &DAT_146098db0;
}
}   // namespace f4m_141ccb000

// @f4 0x141ccb010
namespace f4m_141ccb010 {
struct NiPoint4
{
    struct
    {
        float x, y, z, w;
    } v;
};

struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

// NiMatrix3::GetRow  // src: PDB 1.10.155
void FUN_141ccb010(NiMatrix3* pThis, unsigned int uiRow, float* pRow)
{
    *pRow = *(&pThis->m_pEntry[0].v.x + uiRow);
    pRow[1] = *(&pThis->m_pEntry[1].v.x + uiRow);
    pRow[2] = *(&pThis->m_pEntry[2].v.x + uiRow);
}
}   // namespace f4m_141ccb010

// @f4 0x141ccb030
namespace f4m_141ccb030 {
// lea rax, [rcx + 0x60]. // src: reasoned name

void* FUN_141ccb030(void* self)
{
    return (char*)self + 0x60;
}
}   // namespace f4m_141ccb030

// @f4 0x141ccb040
namespace f4m_141ccb040 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }
};

class NiCloningProcess;
class BSPortal;
class BSLight;

class NiNode : public NiObject
{
public:
    __declspec(nothrow) NiNode(unsigned int uiFlags);

protected:
    char nodeState[0xf8];
    uint64_t m_uiFlags;
    char nodeState2[0x30];
};

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* base);

struct LightArray
{
    LightArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPortalSharedNode : public NiNode
{
public:
    __declspec(nothrow) BSPortalSharedNode(BSPortal* portal, NiCloningProcess& cloning) : NiNode(0)
    {
        m_uiFlags |= 0x2800;
        pPortal = portal;
    }

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

private:
    LightArray kLights;
    BSPortal* pPortal;
};

// src: PC_PDB_2019 0x141ccb040
NiObject* BSPortalSharedNode::CreateClone(NiCloningProcess& arCloneData)
{
    return new BSPortalSharedNode(pPortal, arCloneData);
}
}   // namespace f4m_141ccb040

// @f4 0x141ccb180
namespace f4m_141ccb180 {
struct HeapArray_141ccb180
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object_141ccb180
{
    void* vtable;                        
    uint8_t unk08[0x138];                
    HeapArray_141ccb180 array;           
    uint64_t unk158;                     
};

extern void* DAT_142e30d48;

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b989c0(Object_141ccb180* node);

void FUN_141ccb180(Object_141ccb180* node)
{
    node->vtable = &DAT_142e30d48;
    HeapArray_141ccb180* array = &node->array;

    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    node->unk158 = 0;
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
    FUN_141b989c0(node);
}
}   // namespace f4m_141ccb180

// @f4 0x141ccb200
namespace f4m_141ccb200 {
class NiCullingProcess;
class NiAVObject {
public:
    void Cull(NiCullingProcess& kCuller);
};
class BSCompoundFrustum {
public:
    void PrethreadOpList();
};
class BSPortalGraphEntry {
protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apKey) const;
    friend class BSPortalSharedNode;
};
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    BSPortalGraphEntry* pPortalGraphEntry;    // 150
    uint32_t eCullMode;                       // 158
    uint32_t unk15c;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    BSCompoundFrustum* pCompoundFrustum;      // 188
};
template <class T>
class NiTArray {
public:
    virtual ~NiTArray();
    uint16_t GetSize() const { return m_usSize; }
    uint16_t GetEffectiveSize() const { return m_usESize; }
    T GetAt(uint32_t i) const { return m_pBase[i]; }
    T* m_pBase;          // 08
    uint16_t m_usMaxSize;
    uint16_t m_usSize;   // 12
    uint16_t m_usESize;  // 14
    uint16_t m_usGrowBy;
};
class NiNode {
public:
    virtual ~NiNode();
    uint16_t GetArrayCount() const { return m_kChildren.GetSize(); }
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiTArray<NiAVObject*> m_kChildren;   // 120
};
class BSPortalSharedNode : public NiNode {
public:
    virtual void OnVisible(NiCullingProcess& kCuller);
};

// src: PC_PDB_2019 0x141ccb200
void BSPortalSharedNode::OnVisible(NiCullingProcess& kCuller) {
    if (m_kChildren.GetEffectiveSize() > 0) {
        BSCompoundFrustum* pOldFrustum = kCuller.pCompoundFrustum;
        BSPortalGraphEntry* pEntry = kCuller.pPortalGraphEntry;
        BSCompoundFrustum* pFrustum = pEntry ? pEntry->GetVisibilityFromMap(this) : 0;
        if (pFrustum || kCuller.eCullMode == 1 || kCuller.eCullMode == 3) {
            kCuller.pCompoundFrustum = pFrustum;
            if (pFrustum)
                pFrustum->PrethreadOpList();
            const uint32_t uiCount = m_kChildren.GetSize();
            for (uint32_t i = 0; i < uiCount; ++i) {
                NiAVObject* pChild = m_kChildren.GetAt(i);
                if (pChild)
                    pChild->Cull(kCuller);
            }
            kCuller.pCompoundFrustum = pOldFrustum;
        }
    }
}
}   // namespace f4m_141ccb200

// @f4 0x141ccb2e0
namespace f4m_141ccb2e0 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
inline void* allocate(size_t size, unsigned alignment = 0)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, alignment, alignment != 0);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T> struct NiPointer
{
    T* object;
    NiPointer() throw() : object(0) {}
    void reset() throw()
    {
        T* old = object;
        if (old)
        {
            object = 0;
            if (!AtomicDecrement(&old->refCount))
                old->DeleteThis();
        }
    }
};

class Base_FUN_141cc9af0 : public NiRefObject
{
public:
    Base_FUN_141cc9af0() throw();
    char pad10[0x130 - 0x10];
};

// src: RTTI
class BSPortal : public Base_FUN_141cc9af0
{
public:
    BSPortal() throw() { shared.object = 0; second = 0; first = 0; shared.reset(); }
    virtual void v1() {}
    virtual void v2() {}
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
    virtual BSPortal* Clone();

    void* first;
    void* second;
    NiPointer<NiRefObject> shared;
};

BSPortal* BSPortal::Clone()
{
    BSPortal* copy = new (allocate(0x150, 16)) BSPortal();
    copy->first = first;
    copy->second = second;
    return copy;
}
}   // namespace f4m_141ccb2e0

// @f4 0x141ccb450
namespace f4m_141ccb450 {
struct PortalDispatch;
struct RoomNode
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct OcclusionPlane
{
    const PortalDispatch* dispatch;
    uint32_t references;
    uint32_t objectFlags;
    float origin[3];
    float planeEquations[3][4];
    uint32_t planeFlags;
    uint32_t vertexCount;
    uint32_t triangleCount;
    uint32_t visibilityMask;
    float halfExtents[2];
    float edgePlanes[6][4];
    uint32_t frontMask;
    uint32_t backMask;
    float worldBounds[15];
    bool active;
    void* geometry;
    void* parent;
    void* visibleCells;
    void* linkedPlane;
};

struct RoomReference
{
    RoomNode* node;

    RoomReference() : node(0) {}

    void Reset()
    {
        RoomNode* previous = node;
        if (previous)
        {
            node = 0;
            if (!_InterlockedDecrement(&previous->references))
            {
                previous->DeleteThis();
            }
        }
    }
};

struct Portal : OcclusionPlane
{
    void* connectedCell;
    void* portalGraph;
    RoomReference connectedRoom;

    Portal* FUN_141ccb450();
};

extern const PortalDispatch DAT_142c5d568;
void FUN_141cc9af0(OcclusionPlane* plane);

Portal* Portal::FUN_141ccb450()
{
    FUN_141cc9af0(this);
    dispatch = &DAT_142c5d568;
    connectedRoom.RoomReference::RoomReference();
    portalGraph = 0;
    connectedCell = 0;
    connectedRoom.Reset();
    return this;
}
}   // namespace f4m_141ccb450

// @f4 0x141ccb4b0
namespace f4m_141ccb4b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141ccb180(void*, int);

void* FUN_141ccb4b0(void* apArg1, int apArg2)
{
    FUN_141ccb180(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141ccb4b0

// @f4 0x141ccb510
namespace f4m_141ccb510 {
struct NiRTTI;
extern const NiRTTI DAT_146098dd0;

class BSPortalSharedNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPortalSharedNode::GetRTTI() const
{
    return &DAT_146098dd0;
}
}   // namespace f4m_141ccb510

// @f4 0x141ccb520
namespace f4m_141ccb520 {
struct Obj {
    char m_pad_0x0[0x18];
    char* m_value;
};

int FUN_141ccb520(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x10) : 0; }
}   // namespace f4m_141ccb520

// @f4 0x141ccb530
namespace f4m_141ccb530 {
struct InnerData
{
    uint8_t unk00[0x10];
    int32_t value;
};

struct MiddleData
{
    uint8_t unk00[0x18];
    InnerData* inner;
};

struct TargetStruct
{
    uint8_t unk00[0x140];
    MiddleData* middle;
};

extern "C" int32_t FUN_141ccb530(TargetStruct* self)
{
    if (self->middle != nullptr)
    {
        if (self->middle->inner != nullptr)
        {
            return self->middle->inner->value;
        }
    }

    return 0;
}
}   // namespace f4m_141ccb530

// @f4 0x141ccb550
namespace f4m_141ccb550 {
class BSBehaviorGraphExtraData;

BSBehaviorGraphExtraData* FUN_141ccb550(BSBehaviorGraphExtraData* self)
{
    return self;
}
}   // namespace f4m_141ccb550

// @f4 0x141ccb560
namespace f4m_141ccb560 {
// Does nothing (an empty override or callback).
void FUN_141ccb560()
{
}
}   // namespace f4m_141ccb560

// @f4 0x141ccb570
namespace f4m_141ccb570 {
extern "C" void FUN_141b96400(void* self);
extern "C" void FUN_141bb9a50(void* self, void* out);

struct Cls_141ccb570 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint64_t unk20;
};

struct Cls_141ccb570_arg {
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void FUN_141ccb570(Cls_141ccb570* self, Cls_141ccb570_arg* arg)
{
    FUN_141b96400(self);
    FUN_141bb9a50(arg, &self->unk18);
    void* p = arg->unk398;
    void** vtbl = *reinterpret_cast<void***>(p);
    uint64_t r = reinterpret_cast<uint64_t(__fastcall*)(void*, void*, uint32_t)>(vtbl[5])(p, &self->unk20, 1);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(p) + 8) += r;
}
}   // namespace f4m_141ccb570

// @f4 0x141ccb5c0
namespace f4m_141ccb5c0 {
void FUN_141b96440();

void FUN_141ccb5c0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141ccb5c0

// @f4 0x141ccb5d0
namespace f4m_141ccb5d0 {
// The engine's object stream; only the slot used here is named.
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool RegisterFixedString(const void* str);
};

bool FUN_141b96450(void* object, NiStream* stream);   // the base class's RegisterStreamables

// RegisterStreamables of an object that keeps a second fixed string at +0x18: registers the base class's
// streamables, then the string.
bool FUN_141ccb5d0(void** object, NiStream* stream)
{
    bool registered = FUN_141b96450(object, stream);
    if (registered) {
        stream->RegisterFixedString(object + 3);
    }
    return registered;
}
}   // namespace f4m_141ccb5d0

// @f4 0x141ccb620
namespace f4m_141ccb620 {
// src: modding community (NiBinaryStream: Write in slot 6, absolute position at 0x08)
class NiBinaryStream
{
public:
    virtual void     Unk00();
    virtual void     Unk01();
    virtual void     Unk02();
    virtual void     Unk03();
    virtual void     Unk04();
    virtual void     Unk05();
    virtual uint64_t Write(const void* buffer, uint32_t bytes); // slot 6

    uint64_t absolutePosition; // 0x08
};

// Writes one value and advances the stream's position.
template <class T>
inline void SaveBinary(NiBinaryStream* stream, const T& value)
{
    stream->absolutePosition += stream->Write(&value, sizeof(T));
}

// src: modding community (NiStream: the output stream at 0x3A0)
struct NiStream
{
    uint8_t         unk000[0x3A0];
    NiBinaryStream* output; // 0x3A0
};

// src: RTTI
class BSBehaviorGraphExtraData
{
public:
    void SaveBinary_141ccb620(NiStream* stream);

    uint8_t unk00[0x18];
    uint8_t behaviorGraphFile[8]; // 0x18
    bool    controlsBaseSkeleton; // 0x20
};

void FUN_141b964a0(BSBehaviorGraphExtraData* data, NiStream* stream); // NiExtraData::SaveBinary
void FUN_141bb9af0(NiStream* stream, void* str);                     // saves a fixed string

// Virtual slot 30 (SaveBinary): the base part, the graph file name and the skeleton flag.
void BSBehaviorGraphExtraData::SaveBinary_141ccb620(NiStream* stream)
{
    FUN_141b964a0(this, stream);
    FUN_141bb9af0(stream, behaviorGraphFile);
    SaveBinary(stream->output, controlsBaseSkeleton);
}
}   // namespace f4m_141ccb620

// @f4 0x141ccb670
namespace f4m_141ccb670 {
// src: PC_PDB_2019 0x141ccb670
class NiObject;

class NiExtraData
{
public:
    virtual bool IsEqual(NiObject* apObject);
};

class BSBehaviorGraphExtraData : public NiExtraData
{
public:
    virtual bool IsEqual(NiObject* apObject) override;
};

// src: PC_PDB_2019 0x141ccb670
bool BSBehaviorGraphExtraData::IsEqual(NiObject* apObject)
{
    return NiExtraData::IsEqual(apObject);
}
}   // namespace f4m_141ccb670

// @f4 0x141ccb680
namespace f4m_141ccb680 {
struct MemoryManager;
struct BehaviorGraph;
struct FixedString
{
    const char* entry;
};

struct BehaviorGraphExtraData
{
    const void* dispatch;
    uint32_t references;
    FixedString name;
    FixedString graphName;
    BehaviorGraph* graph;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142e30f98[];
extern uint32_t DAT_1458d4178;
extern FixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

void DAT_142b57d10();
int FUN_142936bcc(void (*cleanup)());
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
void FUN_141b965e0(BehaviorGraphExtraData* data);
void FUN_141b966c0(BehaviorGraphExtraData* data, const FixedString& name);
void FUN_141b41ca0(FixedString* name);
void FUN_141b41d40(FixedString* name, const char* text);

inline BehaviorGraphExtraData* InitializeGraphData(BehaviorGraphExtraData* data)
{
    FUN_141b965e0(data);
    data->dispatch = DAT_142e30f98;
    FUN_141b41ca0(&data->graphName);
    return data;
}

BehaviorGraphExtraData* FUN_141ccb680()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    BehaviorGraphExtraData* memory = static_cast<BehaviorGraphExtraData*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(BehaviorGraphExtraData), 0, false));
    BehaviorGraphExtraData* data = memory ? InitializeGraphData(memory) : 0;

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    FUN_141b966c0(data, DAT_1458d4170);
    return data;
}
}   // namespace f4m_141ccb680

// @f4 0x141ccb730
namespace f4m_141ccb730 {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// Stand-in for BSExtraData; its destructor is FUN_141b96670.
class ExtraDataBase_FUN_141b96670
{
public:
    virtual ~ExtraDataBase_FUN_141b96670() throw();

    char pad08[0x18 - 8];
};

// src: RTTI (class name)
class BSBehaviorGraphExtraData : public ExtraDataBase_FUN_141b96670
{
public:
    virtual ~BSBehaviorGraphExtraData() throw();

    BSFixedString behaviorGraphName;    // 0x18
};

BSBehaviorGraphExtraData::~BSBehaviorGraphExtraData() throw()
{
}
}   // namespace f4m_141ccb730

// @f4 0x141ccb780
namespace f4m_141ccb780 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141ccb680();

void FUN_141ccb780(void)
{
    FUN_141ccb680();
    return;
}
}   // namespace f4m_141ccb780

// @f4 0x141ccb790
namespace f4m_141ccb790 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void FUN_141b965e0(Object* apThis);
extern void* DAT_142e30f98[];
void FUN_141b41ca0(void* apThis);

Object* FUN_141ccb790(Object* apThis)
{
	FUN_141b965e0(apThis);
	apThis->pVtable = DAT_142e30f98;
	FUN_141b41ca0(&apThis->k18);
	return apThis;
}
}   // namespace f4m_141ccb790

// @f4 0x141ccb7c0
namespace f4m_141ccb7c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e30f98[];
void FUN_141b41e60(void* ptr);
void FUN_141b96670(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141ccb7c0(void** self, uint32_t flags) {
    self[0] = DAT_142e30f98;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 24);
    FUN_141b96670(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ccb7c0

// @f4 0x141ccb830
namespace f4m_141ccb830 {
struct NiRTTI;
extern const NiRTTI DAT_146098de0;

class BSBehaviorGraphExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBehaviorGraphExtraData::GetRTTI() const
{
    return &DAT_146098de0;
}
}   // namespace f4m_141ccb830

// @f4 0x141ccb840
namespace f4m_141ccb840 {
class BSBehaviorGraphExtraData;

bool FUN_141ccb840(const BSBehaviorGraphExtraData*)
{
    return true;
}
}   // namespace f4m_141ccb840

// @f4 0x141ccb850
namespace f4m_141ccb850 {
extern uint8_t DAT_14384e778;

uint32_t FUN_141ccb850()
{
    return DAT_14384e778;
}
}   // namespace f4m_141ccb850

// @f4 0x141ccb860
namespace f4m_141ccb860 {
struct Manager_141ccb860 { char pad[0x40]; char sub[8]; };

extern Manager_141ccb860* DAT_146098e30;

void FUN_141b50520(void* sub);

void FUN_141ccb860()
{
    FUN_141b50520(DAT_146098e30->sub);
}
}   // namespace f4m_141ccb860

// @f4 0x141ccb880
namespace f4m_141ccb880 {
extern void* DAT_146098e30;
void FUN_141cd1d80(void*);

void FUN_141ccb880()
{
    FUN_141cd1d80(DAT_146098e30);
}
}   // namespace f4m_141ccb880

// @f4 0x141ccb8a0
namespace f4m_141ccb8a0 {
extern void* DAT_146098e30;
void FUN_141cd3300(void*);

void FUN_141ccb8a0()
{
    FUN_141cd3300(DAT_146098e30);
}
}   // namespace f4m_141ccb8a0

// @f4 0x141ccb8c0
namespace f4m_141ccb8c0 {
extern "C" void* DAT_146098e30;
extern "C" void FUN_141cd0880(void* self, void* a2, uint8_t a3, uint8_t a4, void* a5, void* a6, void* a7);

extern "C" void FUN_141ccb8c0(void* a1, uint8_t a2, uint8_t a3, void* a4, void* a5, void* a6)
{
    FUN_141cd0880(DAT_146098e30, a1, a2, a3, a4, a5, a6);
}
}   // namespace f4m_141ccb8c0

// @f4 0x141ccb900
namespace f4m_141ccb900 {
// Does nothing (an empty override or callback).
void FUN_141ccb900()
{
}
}   // namespace f4m_141ccb900

// @f4 0x141ccb910
namespace f4m_141ccb910 {
// FUN_141ccb910 copies a fixed 96-byte block as six 16-byte chunks.
// Source may be unaligned; the destination is 16-byte aligned.
void FUN_141ccb910(__m128* dst, const __m128* src) {
    // Byte distance from the advancing source pointer to the destination block.
    ptrdiff_t dstOffset = (char*)dst - (const char*)src;
    size_t remaining = 6;

    while (remaining--) {
        __m128 chunk = _mm_loadu_ps((const float*)src);
        ++src;
        *(__m128*)((char*)src + dstOffset - 16) = chunk;
    }
}
}   // namespace f4m_141ccb910

// @f4 0x141ccb940
namespace f4m_141ccb940 {
struct NiBound {
  float x, y, z, radius;
};
struct BSGeometry;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const void *IsNode() const;
  virtual void *IsNode();
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  virtual void *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
  bool flagged() const { return ((flags >> 11) & 1) != 0; }
};
struct BSGeometry : NiAVObject {
  unsigned char geometryData[0x158 - 0x110];
  unsigned char type;
};
struct BoundInstance {
  unsigned char transforms[0xc0];
  NiBound bound;
  unsigned char instanceState[0x20];
};
struct InstancedGeometry : BSGeometry {
  unsigned char instanceState[0x1c0 - 0x160];
  BoundInstance *instances;
  unsigned char storage[8];
  unsigned instanceCount;
};
struct CullFlags {
  unsigned char result, flagged, first, second, third;
};
struct CullingWork {
  unsigned char state[0x60];
  float bounds[2048];
  NiAVObject *objects[512];
  CullFlags entries[512];
  unsigned char batchState[8];
  unsigned count;
  unsigned char first, second, third;
  bool skipOverride;
  void putBound(const NiBound &bound) {
    unsigned group = count / 4;
    unsigned lane = count - group * 4;
    float *row = bounds + static_cast<size_t>(group * 4) * 4 + lane;
    row[0] = bound.x;
    row[4] = bound.y;
    row[8] = bound.z;
    row[12] = bound.radius;
  }
  void finish(unsigned flagged) {
    entries[count].flagged = static_cast<unsigned char>(flagged);
    entries[count].first = first;
    entries[count].second = second;
    entries[count].third = third;
    ++count;
    first = 0;
    second = 0;
    third = 0;
  }
};
bool FUN_142809e30();
int FUN_141ccb940(CullingWork *work, NiAVObject *object, const NiBound &bound,
                  int start) {
  int next = -1;
  bool skip = FUN_142809e30() && !work->skipOverride;
  if (start < 0) {
    work->objects[work->count] = object;
    work->putBound(bound);
    work->finish(object->flagged() || skip);
  }
  if (!skip && object->IsGeometry() && object->IsGeometry()->type == 15) {
    InstancedGeometry *geometry = static_cast<InstancedGeometry *>(object);
    unsigned i = start > 0 ? start : 0;
    for (; i < geometry->instanceCount; ++i) {
      if (work->count >= 512)
        break;
      const NiBound &instance = geometry->instances[i].bound;
      work->objects[work->count] = 0;
      work->putBound(instance);
      work->finish(object->flagged());
    }
    if (i < geometry->instanceCount)
      next = i;
  }
  return next;
}
}   // namespace f4m_141ccb940

// @f4 0x141ccbbf0
namespace f4m_141ccbbf0 {
struct Object;
struct Type1_3a60;

struct Object
{
	char pad00[0x3a60];
	Type1_3a60* p3a60;
	unsigned int u3a68;
	char pad3a6c[0x3];
	unsigned char u3a6f;
};

struct Type1_3a60
{
	char pad00[0xc4];
	unsigned int uc4;
};

unsigned char FUN_142809e30();
void FUN_141ccc190(Object*, unsigned int);
void FUN_141ccbdd0(Object*, unsigned int);

void FUN_141ccbbf0(Object* apThis, unsigned char auiArg1)
{
	if (apThis->u3a68 > 0)
	{
	unsigned char r0 = FUN_142809e30();
	if (!(unsigned char)r0 || apThis->u3a6f)
	{
	Type1_3a60* v0 = apThis->p3a60;
	if (v0)
	{
	if (v0->uc4)
	{
	FUN_141ccc190(apThis, (unsigned char)((unsigned char)auiArg1));
	return;
	}
	}
	FUN_141ccbdd0(apThis, (unsigned char)((unsigned char)auiArg1));
	}
	}
}
}   // namespace f4m_141ccbbf0

// @f4 0x141ccbc70
namespace f4m_141ccbc70 {
// src: PC_PDB_2019 0x141ccbc70
// BSCuller::TestSingle (BSMain/BSCullingProcess.cpp): tests one object's world bound against the culler's six frustum
// planes, then against the compound frustum when one is set.

// src: PC_PDB_2019 (NiBound: center and radius)
class NiBound
{
public:
    NiPoint3 m_kCenter;   // 00
    float m_fRadius;      // 0c
};

// src: PC_PDB_2019 (DirectX::XMFLOAT4A)
namespace DirectX
{
struct __declspec(align(16)) XMFLOAT4A
{
    float x;
    float y;
    float z;
    float w;
};
}

// src: PC_PDB_2019 (NiAVObject, the world bound only)
class NiAVObject
{
public:
    char objectBase[0xb0];    // 00 NiObjectNET, parent, local and world transforms
    NiBound m_kWorldBound;    // b0
};

// src: PC_PDB_2019 (BSCompoundFrustum, the fields this function reads; reasoned field names)
class BSCompoundFrustum
{
public:
    bool Process(NiAVObject* apObject);

    char frustumData[0xc4];   // 00
    unsigned int uiNumOps;    // c4
    char pad[0xcc - 0xc8];    // c8
    bool bSkipViewFrustum;    // cc
};

// src: PC_PDB_2019 (BSCuller, the fields this function uses)
class BSCuller
{
public:
    bool TestSingle(NiAVObject& aObject);

    bool TestSphere(const DirectX::XMFLOAT4A& arSphere) const
    {
        bool bInside = true;
        for (unsigned int i = 0; i < 6 && bInside; ++i)
        {
            const DirectX::XMFLOAT4A& kPlane = kPlanes[i];
            bInside = kPlane.x * arSphere.x + kPlane.y * arSphere.y + kPlane.z * arSphere.z - kPlane.w + arSphere.w > 0.0f;
        }
        return bInside;
    }

    DirectX::XMFLOAT4A kPlanes[6];          // 0000
    char cullData[0x3a60 - 0x60];           // 0060 sphere bounds, objects, flags
    BSCompoundFrustum* pCompoundFrustum;    // 3a60
};

// src: PC_PDB_2019 0x141ccbc70
bool BSCuller::TestSingle(NiAVObject& aObject)
{
    DirectX::XMFLOAT4A kBound = reinterpret_cast<const DirectX::XMFLOAT4A&>(aObject.m_kWorldBound);
    if (pCompoundFrustum && pCompoundFrustum->uiNumOps)
    {
        if ((pCompoundFrustum->bSkipViewFrustum || TestSphere(kBound)) && pCompoundFrustum->Process(&aObject))
            return true;
        return false;
    }
    return TestSphere(kBound);
}
}   // namespace f4m_141ccbc70
