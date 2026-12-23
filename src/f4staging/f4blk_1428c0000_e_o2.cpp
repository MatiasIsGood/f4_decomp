// src/f4staging/f4blk_1428c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1428ce030
namespace f4m_1428ce030 {
// Per-thread renderer shader state (at +0x1B70 of the renderer state block).
struct ShaderState {
    uint32_t unk000;
    uint32_t unk004;
    uint32_t dirtyFlags;      // 0x008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unk0C0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t addressMode[16]; // 0x0DC
    uint32_t filterMode[16];  // 0x11C
};

extern __declspec(thread) uint8_t* DAT_146a8cb20;
extern uint8_t* DAT_1461ddc68;

// The calling thread's state, or the default one.
inline ShaderState* GetShaderState()
{
    uint8_t* state = DAT_146a8cb20;
    if (state)
        return reinterpret_cast<ShaderState*>(state + 0x1B70);
    return reinterpret_cast<ShaderState*>(DAT_1461ddc68 + 0x1B70);
}

struct RendererInterface {
    void FUN_1428ce030(uint32_t slot, uint32_t address, uint32_t filter);
};

// Sets a sampler slot's two modes, marking the slot dirty when either changes.
void RendererInterface::FUN_1428ce030(uint32_t slot, uint32_t address, uint32_t filter)
{
    ShaderState* state = GetShaderState();
    if (state->addressMode[slot] != address) {
        state->addressMode[slot] = address;
        state->dirtyFlags |= 1 << slot;
    }
    if (state->filterMode[slot] != filter) {
        state->filterMode[slot] = filter;
        state->dirtyFlags |= 1 << slot;
    }
}
}   // namespace f4m_1428ce030

// @f4 0x1428ce190
namespace f4m_1428ce190 {
extern unsigned char DAT_143086cb0[];
extern unsigned char DAT_14309dd18[];
extern unsigned char DAT_14309dd38[];
extern unsigned char DAT_14309dd58[];
extern unsigned char DAT_14309dd78[];
extern unsigned char DAT_14309dd98[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_141b3d920(__int64);

void FUN_1428ce190(__int64 obj)
{
    __int64 value;
    unsigned int index;
    __int64 ptr;
    __int64 value2;
    unsigned int index2;
    __int64 ptr2;
    __int64 value3;
    unsigned int value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    value = (__int64)DAT_14309dd98;
    *(__int64*)obj = value;
    index = 0;
    if (0 < *(unsigned short*)((char*)obj + 0x82)) {
        do {
            ptr = (__int64)index << 3;
            value2 = *(__int64*)((char*)ptr + *(__int64*)((char*)obj + 0x78));
            if (value2 != 0) {
                if (*(int*)DAT_1438cce00 != 2) {
                    FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                }
                FUN_141b0f2e0((__int64)DAT_1438cc980, value2, 0);
                if (index >= *(unsigned short*)((char*)obj + 0x82)) {
                    *(unsigned short*)((char*)obj + 0x82) = (unsigned short)(index + 1);
                    goto done;
                }
                if (*(__int64*)((char*)ptr + *(__int64*)((char*)obj + 0x78)) != 0) {
                    *(unsigned short*)((char*)obj + 0x84) += (unsigned short)65535;
                }
                done:
                *(__int64*)((char*)ptr + *(__int64*)((char*)obj + 0x78)) = 0;
            }
            value = (unsigned int)*(unsigned short*)((char*)obj + 0x82);
            ++index;
        } while (index < (unsigned int)value);
    }
    index2 = 0;
    if (0 < *(unsigned short*)((char*)obj + 0x9a)) {
        do {
            ptr2 = (__int64)index2 << 3;
            value3 = *(__int64*)((char*)ptr2 + *(__int64*)((char*)obj + 0x90));
            if (value3 != 0) {
                if (*(int*)DAT_1438cce00 != 2) {
                    FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                }
                FUN_141b0f2e0((__int64)DAT_1438cc980, value3, 0);
                if (index2 >= *(unsigned short*)((char*)obj + 0x9a)) {
                    *(unsigned short*)((char*)obj + 0x9a) = (unsigned short)(index2 + 1);
                    goto done2;
                }
                if (*(__int64*)((char*)ptr2 + *(__int64*)((char*)obj + 0x90)) != 0) {
                    *(unsigned short*)((char*)obj + 0x9c) += (unsigned short)65535;
                }
                done2:
                *(__int64*)((char*)ptr2 + *(__int64*)((char*)obj + 0x90)) = 0;
            }
            value4 = *(unsigned short*)((char*)obj + 0x9a);
            ++index2;
        } while (index2 < value4);
    }
    value5 = *(__int64*)((char*)obj + 0x90);
    *(__int64*)((char*)obj + 0x88) = (__int64)DAT_14309dd78;
    FUN_141b3d920(value5);
    value6 = *(__int64*)((char*)obj + 0x78);
    *(__int64*)((char*)obj + 0x70) = (__int64)DAT_14309dd58;
    FUN_141b3d920(value6);
    value7 = *(__int64*)((char*)obj + 0x60);
    *(__int64*)((char*)obj + 0x58) = (__int64)DAT_14309dd38;
    FUN_141b3d920(value7);
    value8 = *(__int64*)((char*)obj + 0x48);
    *(__int64*)((char*)obj + 0x40) = (__int64)DAT_14309dd38;
    FUN_141b3d920(value8);
    value9 = *(__int64*)((char*)obj + 0x30);
    *(__int64*)((char*)obj + 0x28) = (__int64)DAT_14309dd18;
    FUN_141b3d920(value9);
    value10 = *(__int64*)((char*)obj + 0x18);
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_143086cb0;
    FUN_141b3d920(value10);
}
}   // namespace f4m_1428ce190

// @f4 0x1428ce3a0
namespace f4m_1428ce3a0 {
extern unsigned DAT_1467347b4;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;  // render-pass marker  // src: PDB 1.10.155

struct ImageSpaceEffect;
struct ImageSpaceEffectVtbl;
struct ImageSpaceEffectParam;
struct BSTriShape;

// NiTArray layout  // src: PDB 1.10.155
template <typename T>
struct NiTArray
{
    void* vftable;              // +0
    T** m_pBase;                // +8
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

// ImageSpaceEffect  // src: PDB 1.10.155
struct ImageSpaceEffect
{
    ImageSpaceEffectVtbl* vftable;                    // +0
    bool bIsActive;                                   // +8
    bool bParamsChanged;                              // +9
    char pad0[6];                                     // +0xA
    NiTArray<ImageSpaceEffect> pEffectList;           // +0x10
    NiTArray<ImageSpaceEffectParam> pEffectParamList; // +0x28
    NiTArray<void> pTextures;                         // +0x40
    NiTArray<void> pVSTextures;                       // +0x58
    NiTArray<void> pEffectInputs;                     // +0x70
    NiTArray<void> pEffectOutput;                     // +0x88
    bool bIsComputeShader;                            // +0xA0

    void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// vtable layout  // src: RTTI
struct ImageSpaceEffectVtbl
{
    void (*destructor)(ImageSpaceEffect*, int);                                     // +0x00
    void (*Render)(ImageSpaceEffect*, BSTriShape*, ImageSpaceEffectParam*);        // +0x08
    void (*Dispatch)(ImageSpaceEffect*, ImageSpaceEffectParam*, bool, int, void*); // +0x10
    void* slot18;                                                                   // +0x18
    void* slot20;                                                                   // +0x20
    void (*BorrowTextures)(ImageSpaceEffect*, ImageSpaceEffectParam*);             // +0x28
    void (*ReturnTextures)(ImageSpaceEffect*);                                     // +0x30
    void* slot38;                                                                   // +0x38
    void* slot40;                                                                   // +0x40
    void (*UpdateParams)(ImageSpaceEffect*, ImageSpaceEffectParam*);               // +0x48
    void (*SetRenderStates)(ImageSpaceEffect*, ImageSpaceEffectParam*);            // +0x50
    void (*RestoreRenderStates)(ImageSpaceEffect*, ImageSpaceEffectParam*);        // +0x58
};

extern void FUN_1428ce4e0(ImageSpaceEffect* apEffect);                         // AcquireRenderTargets  // src: PDB 1.10.155
extern void FUN_1428ce5d0(ImageSpaceEffect* apEffect);                         // ReleaseRenderTargets  // src: PDB 1.10.155
extern void FUN_1428ce670(ImageSpaceEffect* apEffect, unsigned int auiIndex);  // ApplyEffectTextures  // src: PDB 1.10.155

// Saves and sets the thread-local render marker for the duration of the render.
struct RenderMarkerGuard
{
    int saved;
    RenderMarkerGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 31; }
};

// ImageSpaceEffect::Render  // src: PDB 1.10.155
void ImageSpaceEffect::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    RenderMarkerGuard guard;
    unsigned int i;
    __int64 v9;
    ImageSpaceEffectParam* effectParam;
    ImageSpaceEffect* effect;

    this->vftable->BorrowTextures(this, apParam);
    FUN_1428ce4e0(this);

    for (i = 0; i < this->pEffectList.m_usSize; ++i)
    {
        FUN_1428ce670(this, i);
        this->vftable->UpdateParams(this, apParam);

        v9 = i;
        effectParam = this->pEffectParamList.m_pBase[v9];
        this->vftable->SetRenderStates(this, effectParam);

        effect = this->pEffectList.m_pBase[v9];
        if (!effect->bIsComputeShader)
            effect->vftable->Render(effect, apGeometry, effectParam);
        else
            effect->vftable->Dispatch(effect, effectParam, false, 0, nullptr);

        this->vftable->RestoreRenderStates(this, effectParam);
    }

    FUN_1428ce5d0(this);
    this->vftable->ReturnTextures(this);
    DAT_146a8c9c0 = guard.saved;
}
}   // namespace f4m_1428ce3a0

// @f4 0x1428ce4d0
namespace f4m_1428ce4d0 {
class ImageSpaceEffectVatsTarget;

void FUN_1428ce4d0(ImageSpaceEffectVatsTarget*)
{
}
}   // namespace f4m_1428ce4d0

// @f4 0x1428ce4e0
namespace f4m_1428ce4e0 {
// An entry tracked by the owner; each entry holds three signed handle slots and a state byte.
struct Entry {
    uint8_t pad00[0x10];
    int32_t handle0;
    int32_t handle1;
    int32_t handle2;
    uint8_t pad1C[8];
    uint8_t state;
};

// The owner: a plain array of entry pointers plus a 16-bit live count.
struct Owner {
    uint8_t pad00[0x48];
    Entry** items;
    uint16_t pad50;
    uint16_t count;
};

extern uint8_t DAT_14384fd30;

bool FUN_141d32d00(void* manager, int32_t handle);
void FUN_141d329d0(void* manager, int32_t handle);
bool FUN_141d32d20(void* manager, int32_t handle);
void FUN_141d32ae0(void* manager, int32_t handle);

void FUN_1428ce4e0(Owner* self)
{
    uint32_t count = self->count;
    for (uint32_t i = 2; i < count; ++i) {
        Entry* entry = self->items[i];
        if (entry->handle0 >= 0) {
            bool done = !FUN_141d32d00(&DAT_14384fd30, entry->handle0);
            entry->state = done;
            if (done)
                FUN_141d329d0(&DAT_14384fd30, entry->handle0);
        } else if (entry->handle1 >= 0) {
            bool done = !FUN_141d32d20(&DAT_14384fd30, entry->handle1);
            entry->state = done;
            if (done)
                FUN_141d32ae0(&DAT_14384fd30, entry->handle1);
        } else if (entry->handle2 >= 0) {
            bool done = !FUN_141d32d20(&DAT_14384fd30, entry->handle2);
            entry->state = done;
            if (done)
                FUN_141d32ae0(&DAT_14384fd30, entry->handle2);
        }
    }
}
}   // namespace f4m_1428ce4e0

// @f4 0x1428ce5d0
namespace f4m_1428ce5d0 {
struct HandlePool;
extern HandlePool DAT_14384fd30;
void FUN_141d32a40(HandlePool* pool, int index);
void FUN_141d32b50(HandlePool* pool, int index);

struct PendingEntry
{
    uint64_t unk00;
    uint64_t unk08;
    int primaryIndex;    // 10
    int secondaryIndex;  // 14
    int fallbackIndex;   // 18
    uint32_t unk1c;
    uint32_t unk20;
    bool pending;        // 24
};

struct PendingOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    PendingEntry** entries;  // 48
    uint16_t capacity;       // 50
    uint16_t count;          // 52

    void FUN_1428ce5d0();
};

void PendingOwner::FUN_1428ce5d0()
{
    uint32_t total = count;
    for (uint32_t i = 2; i < total; ++i)
    {
        PendingEntry* entry = entries[i];
        if (entry->pending)
        {
            if (entry->primaryIndex >= 0)
                FUN_141d32a40(&DAT_14384fd30, entry->primaryIndex);
            else if (entry->secondaryIndex >= 0)
                FUN_141d32b50(&DAT_14384fd30, entry->secondaryIndex);
            else if (entry->fallbackIndex >= 0)
                FUN_141d32b50(&DAT_14384fd30, entry->fallbackIndex);
        }
        entry->pending = false;
    }
}
}   // namespace f4m_1428ce5d0

// @f4 0x1428ce670
namespace f4m_1428ce670 {
// Fills one node's child array from two per-node index tables: entries from
// the node's first index up to its max size come from (object, arg) pairs,
// then the entries before the first index come from a plain index list.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct ChildLink
{
    uint32_t object;
    int32_t arg;
};

struct Node
{
    uint8_t pad0[0x40];
    PtrArray children;  // +0x40
    uint8_t pad58[0x4c];
    uint32_t first;     // +0xa4
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray nodes;     // +0x10
    uint8_t pad28[0x18];
    PtrArray objects;   // +0x40
    uint8_t pad58[0x18];
    PtrArray links;     // +0x70
    PtrArray indices;   // +0x88
};

void FUN_1428cdab0(void* object, int32_t arg);

void FUN_1428ce670(Owner* owner, uint32_t index)
{
    Node* node = (Node*)owner->nodes.base[index];
    ChildLink* links = (ChildLink*)owner->links.base[index];
    uint32_t* indices = (uint32_t*)owner->indices.base[index];
    uint32_t first = node->first;
    int32_t count = node->children.maxSize;
    for (int32_t i = first; i < count; ++i)
    {
        ChildLink* link = &links[i - first];
        if ((int32_t)link->object >= 0)
        {
            int32_t arg = link->arg;
            void* object = owner->objects.base[link->object];
            node->children.SetAt(i, object);
            if (object)
                FUN_1428cdab0(object, arg);
        }
    }
    for (uint32_t i = 0; i < first; ++i)
    {
        void* object = owner->objects.base[indices[i]];
        node->children.SetAt(i, object);
        if (object)
            FUN_1428cdab0(object, 0);
    }
}
}   // namespace f4m_1428ce670

// @f4 0x1428ce7e0
namespace f4m_1428ce7e0 {
struct ImageSpaceEffect;
struct ImageSpaceEffectParam;
struct ImageSpaceTexture;
struct EffectInput;

// Fixed-size array of pointers the engine manages itself.  src: PDB 1.10.155
template <class T>
struct NiTPrimitiveArray {
    void* vftable;
    T* data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t elementSize;
    uint16_t pad;
};

// One image-space post process pass and the render targets it feeds.  src: PDB 1.10.155
struct ImageSpaceEffect {
    void* vftable;
    bool bIsActive;
    bool bParamsChanged;
    char pad[6];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    NiTPrimitiveArray<ImageSpaceTexture*> pVSTextures;
    NiTPrimitiveArray<EffectInput*> pEffectInputs;
    NiTPrimitiveArray<int*> pEffectOutput;
    bool bIsComputeShader;
    unsigned int iNbOutput;
    bool bUseDynamicResolution;

    void SetEffectCount(unsigned int aiCount);  // src: PDB 1.10.155
};

void FUN_1428d0140(NiTPrimitiveArray<ImageSpaceEffect*>* pList, unsigned int aiCount);
void FUN_1428d0230(NiTPrimitiveArray<ImageSpaceEffectParam*>* pList, unsigned int aiCount);
void FUN_1428d0050(NiTPrimitiveArray<EffectInput*>* pList, unsigned int aiCount);
void FUN_1428cff60(NiTPrimitiveArray<int*>* pList, unsigned int aiCount);

// Resizes every per-pass array of this effect to the new pass count.
void ImageSpaceEffect::SetEffectCount(unsigned int aiCount)
{
    FUN_1428d0140(&pEffectList, aiCount);
    FUN_1428d0230(&pEffectParamList, aiCount);
    FUN_1428d0050(&pEffectInputs, aiCount);
    FUN_1428cff60(&pEffectOutput, aiCount);
}
}   // namespace f4m_1428ce7e0

// @f4 0x1428ce830
namespace f4m_1428ce830 {
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding an int.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray first;   // +0x10
    PtrArray second;  // +0x28
    uint8_t pad40[0x48];
    PtrArray third;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void FUN_1428ce830(Owner* owner, uint32_t index, Target* a, void* b, int value)
{
    owner->first.SetAt(index, a);
    owner->second.SetAt(index, b);
    int* rec = (int*)owner->third.base[index];
    if (rec == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        rec = (int*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
    }
    *rec = value;
    owner->third.SetAt(index, rec);
    a->dirty = 1;
}
}   // namespace f4m_1428ce830

// @f4 0x1428ce990
namespace f4m_1428ce990 {
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding 2 ints.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray first;   // +0x10
    PtrArray second;  // +0x28
    uint8_t pad40[0x48];
    PtrArray third;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void FUN_1428ce990(Owner* owner, uint32_t index, Target* a, void* b, int v0, int v1)
{
    owner->first.SetAt(index, a);
    owner->second.SetAt(index, b);
    int* rec = (int*)owner->third.base[index];
    if (rec == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        rec = (int*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
    }
    rec[0] = v0;
    rec[1] = v1;
    owner->third.SetAt(index, rec);
    a->dirty = 2;
}
}   // namespace f4m_1428ce990

// @f4 0x1428ceaf0
namespace f4m_1428ceaf0 {
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding 3 ints.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray first;   // +0x10
    PtrArray second;  // +0x28
    uint8_t pad40[0x48];
    PtrArray third;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void FUN_1428ceaf0(Owner* owner, uint32_t index, Target* a, void* b, int v0, int v1, int v2)
{
    owner->first.SetAt(index, a);
    owner->second.SetAt(index, b);
    int* rec = (int*)owner->third.base[index];
    if (rec == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        rec = (int*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
    }
    rec[0] = v0;
    rec[1] = v1;
    rec[2] = v2;
    owner->third.SetAt(index, rec);
    a->dirty = 3;
}
}   // namespace f4m_1428ceaf0

// @f4 0x1428cec60
namespace f4m_1428cec60 {
// Three parallel NiTArray-style pointer arrays (base, max size, size, effective size)
// filled at the same index; the third slot gets a small 16-byte record holding 4 ints.

struct PtrArray
{
    void* vtbl;
    void** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t esize;
    uint16_t growBy;

    void SetAt(uint32_t index, void* element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != 0)
                ++esize;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++esize;
        }
        else if (base[index] != 0)
        {
            --esize;
        }
        base[index] = element;
    }
};

struct Owner
{
    uint8_t pad0[0x10];
    PtrArray first;   // +0x10
    PtrArray second;  // +0x28
    uint8_t pad40[0x48];
    PtrArray third;   // +0x88
};

struct Target
{
    uint8_t pad0[0xa4];
    uint32_t dirty;   // +0xa4
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

void FUN_1428cec60(Owner* owner, uint32_t index, Target* a, void* b, int v0, int v1, int v2, int v3)
{
    owner->first.SetAt(index, a);
    owner->second.SetAt(index, b);
    int* rec = (int*)owner->third.base[index];
    if (rec == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        rec = (int*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
    }
    rec[0] = v0;
    rec[1] = v1;
    rec[2] = v2;
    rec[3] = v3;
    owner->third.SetAt(index, rec);
    a->dirty = 4;
}
}   // namespace f4m_1428cec60

// @f4 0x1428cedd0
namespace f4m_1428cedd0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t a, bool b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1428cedd0 {
    uint8_t unk00[0x78];
    void** data;
    uint8_t unk80[2];
    uint16_t unk82;
    uint16_t unk84;
};

extern "C" void FUN_1428cedd0(Cls_1428cedd0* self, uint32_t edx, uint32_t r8d, uint32_t r9d)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* rax = FUN_141b0efd0(&DAT_1438cc980, 8, 0, false);
    void* rdx = rax;
    *reinterpret_cast<uint32_t*>(rax) = r8d;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 4) = r9d;
    uint16_t cx = self->unk82;
    if (edx >= cx) {
        self->unk82 = static_cast<uint16_t>(edx + 1);
    } else {
        void** arr = self->data;
        if (arr[edx] != nullptr) {
            goto store;
        }
    }
    ++self->unk84;
store:
    self->data[edx] = rdx;
}
}   // namespace f4m_1428cedd0

// @f4 0x1428cee80
namespace f4m_1428cee80 {
extern "C" {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
}

// A slot record built by the index table on first use.
struct TableEntry
{
    uint32_t unk00;     // +0x00
    uint32_t unk04;     // +0x04
    uint32_t unk08;     // +0x08
    uint32_t unk0c;     // +0x0c
};

// The index table: a heap block of slot pointers, its high-water mark and
// the number of occupied slots.
struct IndexTable
{
    uint64_t unk00[15];         // +0x00 .. +0x77
    TableEntry** entries;       // +0x78
    uint16_t unk80;             // +0x80
    uint16_t capacity;          // +0x82
    uint16_t used;              // +0x84
};

void FUN_1428cee80(IndexTable* self, uint32_t index, uint32_t value1,
                   uint32_t value2, uint32_t value3, uint32_t value4)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    TableEntry* entry = (TableEntry*)DAT_1438cc980.Allocate(sizeof(TableEntry), 0, false);
    entry->unk04 = value3;
    entry->unk00 = value1;
    entry->unk08 = value2;
    entry->unk0c = value4;

    if (index >= self->capacity)
    {
        self->capacity = (uint16_t)(index + 1);
        ++self->used;
    }
    else if (self->entries[index] == nullptr)
    {
        ++self->used;
    }

    self->entries[index] = entry;
}
}   // namespace f4m_1428cee80

// @f4 0x1428cef40
namespace f4m_1428cef40 {
struct MemoryManager_1428cef40;
extern MemoryManager_1428cef40 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager_1428cef40* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager_1428cef40* manager, size_t size, uint32_t alignment, bool aligned);

struct SlotTable_1428cef40 {
    uint8_t unk00[0x78];
    void** slots;              
    uint8_t unk80[2];
    uint16_t capacity;         
    uint16_t count;            
};

struct Entry_1428cef40 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

void FUN_1428cef40(SlotTable_1428cef40* table, uint32_t index, uint32_t a, uint32_t b, uint32_t c,
                   uint32_t d, uint32_t e, uint32_t f)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Entry_1428cef40* entry = (Entry_1428cef40*)FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false);
    entry->unk04 = d;
    entry->unk00 = a;
    entry->unk0c = e;
    entry->unk08 = b;
    entry->unk10 = c;
    entry->unk14 = f;

    uint16_t capacity = table->capacity;
    if (index >= capacity) {
        table->capacity = (uint16_t)(index + 1);
    } else {
        if (table->slots[index] != 0)
            goto store;
    }
    ++table->count;

store:
    table->slots[index] = entry;
}
}   // namespace f4m_1428cef40
