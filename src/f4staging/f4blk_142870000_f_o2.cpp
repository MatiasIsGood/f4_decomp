// src/f4staging/f4blk_142870000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <stdint.h>

// @f4 0x14287f380
namespace f4m_14287f380 {
class BSRenderPass;

extern unsigned int DAT_146541f88;

class BSBatchRenderer
{
public:
    class PassGroup
    {
    public:
        BSRenderPass* pPassHead;
        unsigned int uiPassEnum;
        unsigned short usNextPassGroup;
        unsigned short usCommandBufferPasses;
    };

    struct CommandBufferPassesData
    {
        char* pBuffer[8192];
        char** pCurrentBuffer;
        CommandBufferPassesData* pNext;
        unsigned int uiFrame;
        unsigned int OwnerIndex;
    };

    virtual ~BSBatchRenderer();

    void RenderBatches(int aiShader, bool abAlphaPass, unsigned int auiGroup);
    void RenderPassImpl(BSRenderPass* apPass, unsigned int auiPass, bool abAlphaPass);
    void RenderCommandBufferPassesImpl(int aiShader, CommandBufferPassesData* apCommandBufferPassesData,
                                       unsigned int auiGroupIndex, bool abAlphaPass);

private:
    CommandBufferPassesData* GetCommandBufferPasses(unsigned int auiGroup, unsigned int auiPassEnum,
                                                    PassGroup* apPassGroup);

public:
    BSTArray<PassGroup, BSTArrayHeapAllocator> RenderPassA[13];
    uint64_t RenderPassMap[52];
    unsigned int kActivePassIndexListA[13][2];
    unsigned int uiCurrentFirstPass;
    unsigned int uiCurrentLastPass;
    bool bAutoClearPasses;
};

// src: PC_PDB_2019 0x14287f380
void BSBatchRenderer::RenderBatches(int aiShader, bool abAlphaPass, unsigned int auiGroup)
{
    BSTArray<PassGroup, BSTArrayHeapAllocator>& kPasses = RenderPassA[aiShader];
    bool bAutoClear = bAutoClearPasses;

    for (unsigned int uiPass = kActivePassIndexListA[aiShader][0]; uiPass != 0xffff;
         uiPass = static_cast<PassGroup*>(kPasses.data)[uiPass].usNextPassGroup)
    {
        PassGroup& kGroup = static_cast<PassGroup*>(kPasses.data)[uiPass];
        unsigned int uiTechnique = kGroup.uiPassEnum;
        CommandBufferPassesData* pData = GetCommandBufferPasses(auiGroup, uiTechnique, &kGroup);
        if (pData && pData->uiFrame == DAT_146541f88)
        {
            RenderCommandBufferPassesImpl(aiShader, pData, uiPass, abAlphaPass);
            // Q14: per-branch auto-clear is tail-merged while preserving the prologue lea/add and register order.
            if (bAutoClear)
                static_cast<PassGroup*>(kPasses.data)[uiPass].pPassHead = 0;
        }
        else
        {
            if (kGroup.pPassHead)
                RenderPassImpl(kGroup.pPassHead, uiTechnique, abAlphaPass);
            if (bAutoClear)
                static_cast<PassGroup*>(kPasses.data)[uiPass].pPassHead = 0;
        }
    }

    if (bAutoClear)
    {
        // Q14: unsigned shader index matches the zero-extended epilogue store.
        kActivePassIndexListA[static_cast<unsigned int>(aiShader)][1] = 0xffff;
        kActivePassIndexListA[static_cast<unsigned int>(aiShader)][0] = 0xffff;
    }
}
}   // namespace f4m_14287f380

// @f4 0x14287f770
namespace f4m_14287f770 {
class BSReadWriteLock
{
public:
    unsigned char pad00[0x08];
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock
{
public:
    BSReadWriteLock* pLock;

    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        pLock->LockForRead();
    }

    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

class NiExtraData
{
public:
    unsigned char pad00[0x18];
    void* pData;
};

struct ExtraDataArray
{
    unsigned char pad00[0x10];
    unsigned int uiSize;
    unsigned int pad14;
    BSReadWriteLock kLock;

    unsigned int QSize()
    {
        BSAutoReadLock lock(kLock);
        return uiSize;
    }
};

class NiObjectNET
{
public:
    unsigned char pad00[0x20];
    ExtraDataArray* pExtraData;

    unsigned short GetExtraDataSize() const
    {
        return pExtraData ? static_cast<unsigned short>(pExtraData->QSize()) : 0;
    }

    NiExtraData* GetExtraDataAt(unsigned short ausIndex) const;
};

class BSShaderMaterial;

class BSShaderProperty : public NiObjectNET
{
public:
    unsigned char pad28[0x30];
    BSShaderMaterial* pMaterial;
};

class BSGeometry
{
public:
    unsigned char pad00[0x108];
    unsigned __int64 uiVertexDesc;
    unsigned char pad110[0x30];
    void* pSkinInstance;
};

class BSShader
{
public:
    virtual ~BSShader();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void SetupMaterial(const BSShaderMaterial* apMaterial);
    virtual void Unknown05();
    virtual void SetupExtraData(const void* apData);
};

class BSRenderPass
{
public:
    unsigned char pad00[0x08];
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
};

extern "C" BSShader* DAT_146732c10;
extern "C" unsigned int DAT_146732c18;
extern "C" BSShaderMaterial* DAT_146732c20;

class BSBatchRenderer
{
public:
    static bool BeginPass(unsigned int auiTechnique, BSShader* apShader);
    static bool RenderPassImmediately(BSRenderPass* apPass, unsigned int auiTechnique, bool abAlphaTest);

protected:
    static void RenderPassImmediately_Skinned(BSRenderPass* apPass, bool abAlphaTest);
    static void RenderPassImmediately_Custom(BSRenderPass* apPass);
    static void RenderPassImmediately_Standard(BSRenderPass* apPass, bool abAlphaTest);
};

// src: PC_PDB_2019 0x14287f770
bool BSBatchRenderer::RenderPassImmediately(BSRenderPass* apPass, unsigned int auiTechnique, bool abAlphaTest)
{
    BSShader* pShader = apPass->pShader;
    BSGeometry* pGeometry = apPass->pGeometry;
    bool bStarted = true;

    if (DAT_146732c18 != auiTechnique || pShader != DAT_146732c10) {
        bStarted = BeginPass(auiTechnique, pShader);
    }

    if (bStarted) {
        BSShaderProperty* pProp = apPass->pShaderProperty;
        BSShaderMaterial* pMat = pProp ? pProp->pMaterial : 0;
        if (pMat != DAT_146732c20) {
            if (pMat) {
                pShader->SetupMaterial(pMat);
            }
            DAT_146732c20 = pMat;
        }

        if (pProp) {
            if (pProp->GetExtraDataSize()) {
                NiExtraData* pData = pProp->GetExtraDataAt(0);
                if (pData && pData->pData) {
                    pShader->SetupExtraData(pData->pData);
                }
            }
        }

        if (pGeometry) {
            if (pGeometry->pSkinInstance) {
                RenderPassImmediately_Skinned(apPass, abAlphaTest);
            } else if ((static_cast<unsigned char>(pGeometry->uiVertexDesc >> 34) & 1) != 0) {
                RenderPassImmediately_Custom(apPass);
            } else {
                RenderPassImmediately_Standard(apPass, abAlphaTest);
            }
        }
    }

    return bStarted;
}
}   // namespace f4m_14287f770

// @f4 0x14287f8d0
namespace f4m_14287f8d0 {
class NiExtraData;

// Views of engine types. Types whose spelling appears in a mangled symbol keep
// their real class/struct form; the rest are anonymous typedef structs.

typedef struct {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void SetTechnique(void*);
    virtual void Method5();
    virtual void SetExtra(void*);
} BSShader;

typedef struct {
    NiExtraData* GetExtraDataAt(unsigned short) const;
    char m_pad[8];
} NiObjectNET;

typedef struct {
    void LockForRead();
    void UnlockRead();
} BSReadWriteLock;

typedef struct {
    char m_pad[0x18];
    void* m_pValue;
} ExtraData;

typedef struct {
    char m_pad0[0x10];
    unsigned int m_count;
    char m_pad1[4];
    BSReadWriteLock m_lock;
} LockHolder;

typedef struct { LockHolder* p; } HolderRef;

typedef struct {
    char m_pad0[0x20];
    LockHolder* m_pHolder;
    char m_pad1[0x30];
    void* m_pTechnique;
} ShaderProperty;

typedef struct {
    char m_pad0[0x108];
    unsigned long long m_flags;
    char m_pad1[0x30];
    void* m_pSkinned;
} Geometry;

// pShaderProperty is a BSShaderProperty*, which the target's own symbol spells
// as a class, so this keeps the class form.
class BSRenderPass {
public:
    char* m_pCommandBuffer;
    BSShader* m_pShader;
    ShaderProperty* m_pProperty;
    Geometry* m_pGeometry;
    char m_pad[0x40];
};

// The three dispatch helpers are protected statics (the KA in their symbols)
// and the entry point is a public static (SA), so this keeps both the class
// form and its access specifiers.
class BSBatchRenderer {
public:
    static void RenderPassImmediatelySameTechnique(BSRenderPass* apRenderpass, bool abAlphaPass);
protected:
    static void RenderPassImmediately_Skinned(BSRenderPass*, bool);
    static void RenderPassImmediately_Custom(BSRenderPass*);
    static void RenderPassImmediately_Standard(BSRenderPass*, bool);
};

extern "C" void* DAT_146732c20;

// Read scope: takes the read lock on construction and releases it on exit.
class ReadGuard {
public:
    BSReadWriteLock* p;
    ReadGuard(BSReadWriteLock* q) : p(q) { p->LockForRead(); }
    ~ReadGuard() { if (p) p->UnlockRead(); }
};

typedef struct { void* p; } TechRef;

// src: PC_PDB_2019 0x14287f8d0
void BSBatchRenderer::RenderPassImmediatelySameTechnique(BSRenderPass* apRenderpass, bool abAlphaPass)
{
    Geometry* geometry = apRenderpass->m_pGeometry;
    ShaderProperty* property = apRenderpass->m_pProperty;
    BSShader* shader = apRenderpass->m_pShader;
    bool alphaPass = abAlphaPass;

    TechRef technique = { property ? property->m_pTechnique : 0 };
    if (technique.p != DAT_146732c20) {
        if (technique.p) shader->SetTechnique(technique.p);
        DAT_146732c20 = technique.p;
    }

    if (property) {
        LockHolder* holder = property->m_pHolder;
        if (holder) {
            unsigned int count;
            {
                ReadGuard guard(&holder->m_lock);
                count = holder->m_count;
            }
            if ((unsigned short)count) {
                NiExtraData* extra = ((NiObjectNET*)property)->GetExtraDataAt(0);
                if (extra) {
                    void* value = ((ExtraData*)extra)->m_pValue;
                    if (value) shader->SetExtra(value);
                }
            }
        }
    }

    if (geometry->m_pSkinned) {
        RenderPassImmediately_Skinned(apRenderpass, alphaPass);
        return;
    }
    unsigned int bit = (unsigned int)(geometry->m_flags >> 34);
    if ((bit & 1) != 0) {
        RenderPassImmediately_Custom(apRenderpass);
        return;
    }
    RenderPassImmediately_Standard(apRenderpass, alphaPass);
}
}   // namespace f4m_14287f8d0

// @f4 0x14287f9f0
namespace f4m_14287f9f0 {
struct Object;

// The interface held by the object at +0x08.  src: reasoned name
struct Impl
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20(void* value);   // +0x20
    virtual void slot28();
    virtual void slot30();
    virtual void slot38(Object* object);   // +0x38
    virtual void slot40(Object* object);   // +0x40
};

// One linked node reached through +0x10.  src: reasoned name
struct Node
{
    uint8_t pad000[0x58];
    Node*   next;   // +0x58
};

// The state reached through +0x18.  src: reasoned name
struct Context
{
    uint8_t pad000[0x148];
    void*   field148;   // +0x148
    void*   field150;   // +0x150
    uint8_t pad158[8];
    uint32_t field160;  // +0x160
};

// The object reset here.  src: reasoned name
struct Object
{
    uint8_t  pad000[8];
    Impl*    impl;      // +0x08
    Node*    node;      // +0x10
    Context* context;   // +0x18
    uint8_t  pad020[0x28];
    uint32_t field48;   // +0x48
};

// The identity globals this reset validates against.  src: reasoned name
extern "C" uint32_t DAT_146732c18;
extern "C" Impl*    DAT_146732c10;
extern "C" Node*    DAT_146732c20;

// The log/format sink and its tag.  src: reasoned name
extern "C" char DAT_1461e0900[];

extern "C" bool FUN_14287fb00(uint32_t id, void* object);
extern "C" void* FUN_141bb1620(Context* context);
extern "C" void FUN_141d0c3d0(void* sink, void* data, uint32_t a3, uint32_t a4,
                              uint32_t a5, void* a6, uint64_t a7);

// Rebinds the object to the current identity and reinitialises it.
// src: reasoned name
void FUN_14287f9f0(Object* self, uint32_t arg2)
{
    Impl* impl = self->impl;

    if (DAT_146732c18 != self->field48 || impl != DAT_146732c10)
    {
        if (!FUN_14287fb00(self->field48, impl))
            return;
    }

    Node* node = self->node;
    if (node != NULL)
        node = node->next;

    if (node != DAT_146732c20)
    {
        if (node != NULL)
            impl->slot20(node);
        DAT_146732c20 = node;
    }

    impl->slot38(self);

    Context* context = self->context;
    uint32_t count = context->field160;
    void* data = context->field148;
    void* extra = FUN_141bb1620(context);
    FUN_141d0c3d0(DAT_1461e0900, data, 0, count, arg2, extra, 0);

    impl->slot40(self);
}
}   // namespace f4m_14287f9f0

// @f4 0x14287fae0
namespace f4m_14287fae0 {
extern int DAT_146732c18;
extern void* DAT_146732c10;
extern void* DAT_146732c20;

int FUN_14287fae0()
{
    DAT_146732c10 = 0;
    DAT_146732c18 = 0;
    DAT_146732c20 = 0;
    return 0;
}
}   // namespace f4m_14287fae0

// @f4 0x14287fb00
namespace f4m_14287fb00 {
struct Target_14287fb00 {
    virtual void v0();
    virtual void v1();
    virtual bool Accept(uint32_t id);
    virtual void Release(uint32_t id);
};

extern Target_14287fb00* DAT_146732c10;
extern uint32_t DAT_146732c18;
extern char DAT_146732c1c;
extern void* DAT_146732c20;
extern char DAT_1461e0900[];
void FUN_141d0a880(void* p) throw();

void FUN_14287fb00(uint32_t id, Target_14287fb00* target) {
    if (DAT_146732c10)
        DAT_146732c10->Release(DAT_146732c18);
    if (DAT_146732c1c)
        FUN_141d0a880(DAT_1461e0900);
    DAT_146732c10 = 0;
    DAT_146732c18 = 0;
    DAT_146732c20 = 0;
    if (target->Accept(id)) {
        DAT_146732c10 = target;
        DAT_146732c18 = id;
    } else {
        DAT_146732c10 = 0;
        DAT_146732c18 = 0;
    }
}
}   // namespace f4m_14287fb00

// @f4 0x14287fbb0
namespace f4m_14287fbb0 {
uint64_t FUN_141d0a880(uint64_t);
class DispatchInterface14287fbb0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_146732c10;
extern uint8_t DAT_146732c1c;
extern uint32_t DAT_146732c18;
extern uint64_t DAT_146732c20;
extern unsigned char DAT_1461e0900[];

uint32_t FUN_14287fbb0()
{
    const uint64_t value41 = DAT_146732c10;
    if (!(value41 == 0)) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value41);
        const uint32_t value191 = DAT_146732c18;
        reinterpret_cast<DispatchInterface14287fbb0_19*>(value41)->Invoke(value191);
    }
    const uint8_t value281 = DAT_146732c1c;
    if (!(value281 == 0)) {
        FUN_141d0a880(reinterpret_cast<uintptr_t>(DAT_1461e0900));
    }
    DAT_146732c10 = static_cast<uint64_t>(0);
    DAT_146732c18 = 0;
    DAT_146732c20 = static_cast<uint64_t>(0);
    return 0;
}
}   // namespace f4m_14287fbb0

// @f4 0x14287fc10
namespace f4m_14287fc10 {
struct Entry_14287fc10
{
    uint64_t pad;
    uint32_t key;               // 0x08
    uint16_t next;              // 0x0c
    uint16_t pad2;
};

struct Bucket_14287fc10
{
    uint64_t pad;
    Entry_14287fc10* entries;   // 0x08
    bool InRange(uint32_t i, uint32_t lo, uint32_t hi) const { const Entry_14287fc10& e = entries[i]; return e.key >= lo && e.key <= hi; }
    uint64_t pad2;
};

struct Head_14287fc10
{
    uint32_t first;
    uint32_t pad;
};

struct Table_14287fc10
{
    Bucket_14287fc10 buckets[30];       // 0x000
    char pad2d0[0x10];
    Head_14287fc10 heads[30];           // 0x2e0

    bool FUN_14287fc10(int index, uint32_t lo, uint32_t hi);
};

bool Table_14287fc10::FUN_14287fc10(int index, uint32_t lo, uint32_t hi)
{
    Bucket_14287fc10* b = &buckets[index];
    uint32_t i = heads[index].first;
    bool found = false;
    while (i != 0xffff && !found)
    {
        found = b->InRange(i, lo, hi);
        i = b->entries[i].next;
    }
    return found;
}
}   // namespace f4m_14287fc10

// @f4 0x14287fd20
namespace f4m_14287fd20 {
// Stand-in for the engine object the class forwards its work to.
class SceneObject {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38(void* owner);
    virtual void Unk40(void* owner);
};

// The object that owns the scene object and the two context pointers.
class SceneObjectOwner {
public:
    void FUN_14287fd20(bool flag);

    void* unk00;           // 0x00
    SceneObject* object;   // 0x08
    void* context;         // 0x10
    void* state;           // 0x18
};

extern SceneObject* DAT_1467329c0;

void FUN_1428911d0();
void* FUN_14287d570(void* owner);
void FUN_142890eb0(void* object, void* key, void* value);
void FUN_142890fe0(void* object, void* state);
void FUN_14287ede0(void* owner);

void SceneObjectOwner::FUN_14287fd20(bool flag)
{
    void* state = this->state;
    SceneObject* object = this->object;

    FUN_1428911d0();
    if (object != DAT_1467329c0 && flag) {
        FUN_142890eb0(object, FUN_14287d570(this), this->context);
    }
    object->Unk38(this);
    FUN_142890fe0(object, state);
    FUN_14287ede0(this);
    object->Unk40(this);
}
}   // namespace f4m_14287fd20

// @f4 0x14287fdc0
namespace f4m_14287fdc0 {
class DispatchInterface14287fdc0_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_14287d570(uint64_t);
uint64_t FUN_142890eb0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_14287ede0(uint64_t);
class DispatchInterface14287fdc0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_14287fdc0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface14287fdc0_1a*>(value1)->Invoke(arg1);
    const uint64_t callResult2 = FUN_14287d570(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_142890eb0(value1, callResult2, value5);
    FUN_14287ede0(arg1);
    return reinterpret_cast<DispatchInterface14287fdc0_4f*>(value1)->Invoke(arg1);
}
}   // namespace f4m_14287fdc0

// @f4 0x14287fe20
namespace f4m_14287fe20 {
// src: PC_PDB_2019 0x14287fe20

class BSBatchRenderer;

// One pass of one shader: the command buffer the pass fills in when it runs,
// the pass key the map searches for, and the link to the next pass of the group.
struct PassGroup {
    void* pCommandBuffer;
    unsigned int uiPass;
    unsigned short uiNext;
    unsigned short uiUnused;
};

// The engine's dynamic array: the heap allocator's block first, then the count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::data); }

    // Grows the block by one element and returns its index, or -1 if the allocator refused.
    unsigned int Add() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, Allocator::capacity, sizeof(T));
    }

    T& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }
};

// One shader's hash table over its pass groups: each slot holds the group index
// in its high half and the next slot of the chain in its low half.
struct PassMapEntry {
    unsigned int uiUnknown0;
    unsigned int uiUnknown4;
    unsigned int* puiTable;
    unsigned int uiSize;
    unsigned int uiMask;
    unsigned int uiFreeCount;
    unsigned int uiLastFree;
};

// The first and last pass group of one shader's active list.
struct ActivePassIndexList {
    unsigned int uiFirst;
    unsigned int uiLast;
};

struct IndexHashTable142883280;
class IndexedHashEntries;
bool InsertHashIndexWithGrowth_142883280(IndexHashTable142883280* pTable, unsigned int auiIndex, IndexedHashEntries const* pEntries);

class BSBatchRenderer {
public:
    char m_pad0[8];                                                    // +0x000
    BSTArray<PassGroup, BSTArrayHeapAllocator> RenderPassA[13];         // +0x008
    PassMapEntry RenderPassMap[13];                                    // +0x140
    ActivePassIndexList kActivePassIndexListA[13];                     // +0x2e0

protected:
    void AddToPassMap(unsigned int& aruiGroupIndex, int aiShader, unsigned int auiPassEnum);
};

void BSBatchRenderer::AddToPassMap(unsigned int& aruiGroupIndex, int aiShader, unsigned int auiPassEnum)
{
    BSTArray<PassGroup, BSTArrayHeapAllocator>& passGroups = RenderPassA[aiShader];
    PassMapEntry& passMap = RenderPassMap[aiShader];

    unsigned int uiIndex = 0xffffffff;
    unsigned int uiEntry = passMap.puiTable[auiPassEnum & passMap.uiMask];
    if ((uiEntry & 0xffff0000) == 0xffff0000)
        goto add_new;
    {
        PassGroup* pGroups = passGroups.GetData();
        unsigned int uiCandidate = uiEntry >> 16;
        if (pGroups[uiCandidate].uiPass == auiPassEnum) {
            uiIndex = uiCandidate;
            if (uiCandidate != 0xffffffff)
                goto found;
        }

        while ((uiEntry & 0xffff) != 0xffff) {
            uiEntry = passMap.puiTable[uiEntry & 0xffff];
            uiCandidate = uiEntry >> 16;
            if (pGroups[uiCandidate].uiPass == auiPassEnum)
                uiIndex = uiCandidate;
            if (uiIndex == 0xffffffff)
                continue;
            break;
        }
    }

add_new:
    if (uiIndex == 0xffffffff) {
        unsigned int uiNew = passGroups.Add();
        if (uiNew != 0xffffffff) {
            PassGroup* pNew = &passGroups[uiNew];
            if (pNew) {
                pNew->uiNext = 0xffff;
                pNew->uiUnused = 0xffff;
                pNew->pCommandBuffer = 0;
                pNew->uiPass = 0;
            }
        }
        uiIndex = uiNew;
        passGroups[uiIndex].uiPass = auiPassEnum;
        InsertHashIndexWithGrowth_142883280((IndexHashTable142883280*)&passMap, uiIndex, (IndexedHashEntries const*)&passGroups);
    }

found:
    if (passGroups[uiIndex].pCommandBuffer == 0) {
        unsigned int uiLast = kActivePassIndexListA[aiShader].uiLast;
        if (uiLast == 0xffff)
            kActivePassIndexListA[aiShader].uiFirst = uiIndex;
        else
            passGroups[uiLast].uiNext = (unsigned short)uiIndex;
        kActivePassIndexListA[aiShader].uiLast = uiIndex;
        passGroups[uiIndex].uiNext = 0xffff;
    }

    aruiGroupIndex = uiIndex;
}
}   // namespace f4m_14287fe20
