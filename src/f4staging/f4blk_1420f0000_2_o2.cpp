// src/f4staging/f4blk_1420f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1420f2040
namespace f4m_1420f2040 {
extern "C" bool FUN_1420f0ae0(void* self, const char* name);
extern "C" bool FUN_1420f0ea0(void* self, const char* name);
extern "C" void FUN_1420f1c20(void* self, int a, float b);
extern "C" float DAT_142c48d60;

struct Cls_1420f2040 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void FUN_1420f2040(Cls_1420f2040* self)
{
    if ((self->unk10 & 0x8f) == 0xa) {
        if (FUN_1420f0ae0(&self->unk08, "bUseShadedBackground")) {
            if (FUN_1420f0ea0(&self->unk08, "bUseShadedBackground")) {
                FUN_1420f1c20(self, 1, DAT_142c48d60);
            }
        }
    }
}
}   // namespace f4m_1420f2040

// @f4 0x1420f20d0
namespace f4m_1420f20d0 {
// src: PC_PDB_2019 0x1420f20d0
template <class T> class NiRect
{
public:
    T m_left, m_right, m_top, m_bottom;
};

struct BSTObjectArenaScrapAlloc {};

template <class T, class Allocator, unsigned int N> class BSTObjectArena : public Allocator
{
public:
    template <class A0, class A1> void Emplace(A0 aA0, A1 aA1)
    {
        new (Reserve()) T(aA0, aA1);
    }
private:
    void* Reserve();
public:
    char pad00[0x40];
};

template <class T> class BSTArray_1420f20d0
{
public:
    unsigned int size() const { return uiSize; }
    bool empty() const { return uiSize == 0; }
    T* begin() const { return uiSize == 0 ? 0 : pData; }
    T* end() const { return uiSize == 0 ? 0 : pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

class BSGFxDisplayObject
{
protected:
    float GetBlendedAlpha() const;
    char pad00[0x50];
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    struct ShaderFXBounds
    {
        ShaderFXBounds(const NiRect<float>& arRect, float afAlpha) : kRect(arRect), fAlpha(afAlpha) {}
        NiRect<float> kRect;
        float fAlpha;
    };
    bool ShouldProvideQuads() const;
private:
    NiRect<float> GetScreenSpaceBounds() const;
    void GetColorBoundRects(BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>& arOutArena) const;
    char pad50[0x40];
    BSTArray_1420f20d0<BSGFxShaderFXTarget*> ShaderFXObjectsA; // +0x90
};

void BSGFxShaderFXTarget::GetColorBoundRects(BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>& arOutArena) const
{
    if (ShouldProvideQuads())
    {
        if (!ShaderFXObjectsA.empty())
        {
            for (auto pChild : ShaderFXObjectsA)
                pChild->GetColorBoundRects(arOutArena);
        }
        else
        {
            arOutArena.Emplace(GetScreenSpaceBounds(), GetBlendedAlpha());
        }
    }
}
}   // namespace f4m_1420f20d0

// @f4 0x1420f2720
namespace f4m_1420f2720 {
// src: PC_PDB_2019 (NiRect<float>, 16 bytes)
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

// src: PC_PDB_2019 (NiColorA, 16 bytes)
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019 (struct UIShaderColors, 0x38 bytes); member names reasoned
struct UIShaderColors
{
    NiColorA kColor;            // 0x00
    NiColorA kBackgroundColor;  // 0x10
    NiColorA kColorAdd;         // 0x20
    float fBrightness;          // 0x30
    unsigned int uiFlags;       // 0x34 (bit 0: the target draws a background)
};

// src: PC_PDB_2019 (struct UIShaderFXInfo, 0x50 bytes, 16-byte aligned like its array's allocator)
struct __declspec(align(16)) UIShaderFXInfo
{
    UIShaderFXInfo(NiRect<float> aRect, UIShaderColors aColors) : kRenderQuad(aRect), kShaderColors(aColors) {}

    NiRect<float> kRenderQuad;      // 0x00
    UIShaderColors kShaderColors;   // 0x10
};

// src: PC_PDB_2019 (class names; the functor's vtable is bound in the shared symbol map)
template <int N>
struct BSTAlignedHeapArrayAllocator
{
    struct AllocatorFunctor;

    // the shared kit's name for BSTAlignedHeapArrayAllocator<16>::Allocator
    class BSTAlignedHeapArrayAllocator_Allocator
    {
    public:
        typedef AllocatorFunctor functor_type;

        void* pBuffer;
        unsigned int iAllocSize;
    };

    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator_Allocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator_Allocator* pAllocator;
    };
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class A1, class A2>
    uint32_t Add(A1 aArg1, A2 aArg2)
    {
        typename Allocator::functor_type kFunctor(this);
        const uint32_t uiIndex = AddUninitialized(kFunctor, this->iAllocSize, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            ::new (static_cast<T*>(this->pBuffer) + uiIndex) T(aArg1, aArg2);
        return uiIndex;
    }
};

// src: PC_PDB_2019 (class BSGFxDisplayObject, 0x50 bytes); only what is used here is declared
class BSGFxDisplayObject
{
protected:
    float GetAlphaNormalized() const;

    char pad00[0x50];
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    bool ShouldProvideQuads() const;

private:
    NiRect<float> GetScreenSpaceBounds() const;
    void GetBackgroundQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>& arBackgroundFXInfosA) const;

    void* pApplyColorUpdateSink;                                  // 0x50 (BSTEventSink<ApplyColorUpdateEvent>)
    UIShaderColors ShaderFX;                                      // 0x58
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 0x90
    unsigned int eHUDColorType;                                   // 0xA8
    unsigned int eBackgroundColorType;                            // 0xAC
};

// src: PC_PDB_2019 0x1420f2720
void BSGFxShaderFXTarget::GetBackgroundQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>& arBackgroundFXInfosA) const
{
    if (!ShouldProvideQuads())
        return;
    if (ShaderFX.uiFlags & 1)
    {
        UIShaderColors copyShaderFX = ShaderFX;
        copyShaderFX.kBackgroundColor.a = GetAlphaNormalized();
        arBackgroundFXInfosA.Add(GetScreenSpaceBounds(), copyShaderFX);
    }
    else
    {
        for (BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>::const_iterator kIter = ShaderFXObjectsA.begin(), kEnd = ShaderFXObjectsA.end(); kIter != kEnd; ++kIter)
            (*kIter)->GetBackgroundQuads(arBackgroundFXInfosA);
    }
}
}   // namespace f4m_1420f2720

// @f4 0x1420f2be0
namespace f4m_1420f2be0 {
extern "C" float DAT_146577dcc;
extern "C" float DAT_146577dd0;
extern "C" float DAT_146577dd4;
extern "C" float DAT_146577dd8;
extern "C" float DAT_146577ddc;
extern "C" float DAT_146577de0;
extern "C" float DAT_146577de4;
extern "C" float DAT_146577de8;
extern "C" float DAT_146577dec;

struct Target {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38,
             unk40, unk48, unk50, unk58, unk60;
    float f68;
    float f6c;
    float f70;
    uint32_t f74;
    uint64_t unk78, unk80, unk88, unk90, unk98, unka0;
    uint32_t unka8;
    uint32_t uac;
};

void FUN_1420f2be0(Target* p) {
    int v = (int)p->uac;
    if (!v) return;
    --v;
    switch (v) {
    case 0:
        p->f68 = DAT_146577de4;
        p->f6c = DAT_146577de8;
        p->f70 = DAT_146577dec;
        p->f74 = 0;
        break;
    case 1:
        p->f68 = DAT_146577dcc;
        p->f6c = DAT_146577dd0;
        p->f70 = DAT_146577dd4;
        p->f74 = 0;
        break;
    case 2:
        p->f68 = DAT_146577dd8;
        p->f6c = DAT_146577ddc;
        p->f70 = DAT_146577de0;
        p->f74 = v - 2;
        break;
    }
}
}   // namespace f4m_1420f2be0

// @f4 0x1420f2c90
namespace f4m_1420f2c90 {
#pragma pack(push, 4)
typedef struct {
    union { struct { unsigned int x; unsigned int y; }; unsigned long long xy; };
    unsigned int z;
} Result;
#pragma pack(pop)
struct Obj { char pad[0xa8]; int kind; };
extern "C" {
extern const unsigned int DAT_143848c20, DAT_143848c24, DAT_143848c28;
extern const Result DAT_146577d90;
extern const unsigned int DAT_146577d98, DAT_146577d9c, DAT_146577da0, DAT_146577da4;
extern const Result DAT_146577da8;
extern const unsigned int DAT_146577db0, DAT_146577db4, DAT_146577db8, DAT_146577dbc;
extern const Result DAT_146577dc0;
extern const unsigned int DAT_146577dc8;
}
// src: reasoned from switch table and field layout.
Result* FUN_1420f2c90(Obj* self, Result* out)
{
    out->x = 0; out->y = 0; out->z = 0;
    switch ((int)self->kind) {
    case 0: out->x = out->x; break;
    case 1: out->x=DAT_143848c20; out->y=DAT_143848c24; out->z=DAT_143848c28; break;
    case 2: out->xy=DAT_146577d90.xy; out->z=DAT_146577d98; break;
    case 3: out->x=DAT_146577d9c; out->y=DAT_146577da0; out->z=DAT_146577da4; break;
    case 4: out->xy=DAT_146577da8.xy; out->z=DAT_146577db0; break;
    case 5: out->x=DAT_146577db4; out->y=DAT_146577db8; out->z=DAT_146577dbc; break;
    case 6: out->xy=DAT_146577dc0.xy; out->z=DAT_146577dc8; break;
    case 7: out->x = out->x; break;
    default: break;
    }
    return out;
}
}   // namespace f4m_1420f2c90

// @f4 0x1420f2d90
namespace f4m_1420f2d90 {
// src: modding community (NiRect<float>)
struct NiRectF_1420f2d90
{
    NiRectF_1420f2d90(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}

    float left;   // 0x00
    float right;  // 0x04
    float top;    // 0x08
    float bottom; // 0x0C
};

// Offsets the rectangle (x by dx, y by dy) and scales the result (x by sx, y by sy).
NiRectF_1420f2d90 FUN_1420f2d90(const NiRectF_1420f2d90& rect, float dx, float dy, float sx, float sy)
{
    return NiRectF_1420f2d90((dx + rect.left) * sx, (dx + rect.right) * sx, (dy + rect.top) * sy, (dy + rect.bottom) * sy);
}
}   // namespace f4m_1420f2d90

// @f4 0x1420f2de0
namespace f4m_1420f2de0 {
// The 0x14-byte entry appended to the arena.  src: reasoned name
struct Quad
{
    uint32_t m_auData[4];
};

struct ArenaEntry
{
    Quad m_kData;    // 0x00
    float m_fValue;  // 0x10
};

// The arena the entries are allocated from.  src: reasoned name
struct Arena
{
    uint8_t m_auUnk000[0x38];
    int32_t m_iCount;      // 0x38
};

// Allocates one entry slot and advances the arena cursor.  src: reasoned name
extern "C" ArenaEntry* FUN_1420f44a0(Arena* pArena);

// Appends one entry and returns its index.  src: reasoned name
int32_t FUN_1420f2de0(Arena* pArena, const ArenaEntry* pEntry, float fValue)
{
    ArenaEntry* pNew = FUN_1420f44a0(pArena);
    if (pNew != NULL)
    {
        pNew->m_kData = pEntry->m_kData;
        pNew->m_fValue = fValue;
    }
    return pArena->m_iCount - 1;
}
}   // namespace f4m_1420f2de0

// @f4 0x1420f2e40
namespace f4m_1420f2e40 {
template <class T>
class NiRect {
public:
    T m_left;     // 00
    T m_right;    // 04
    T m_top;      // 08
    T m_bottom;   // 0c
};

class NiColorA {
public:
    float r, g, b, a;
};

struct UIShaderColors {
    NiRect<float> BackgroundQuad;   // 00
    NiColorA BackgroundColor;       // 10
    NiColorA ColorMultipliers;      // 20
    float ColorBrightness;          // 30
    int EnabledStates;              // 34
};

struct UIShaderFXInfo {
    UIShaderFXInfo(const NiRect<float>& aRect, const UIShaderColors& aColors) : RenderedRect(aRect), ShaderColors(aColors) {}
    NiRect<float> RenderedRect;     // 00
    UIShaderColors ShaderColors;    // 10
    uint64_t unk48;                 // 48
};

template <int ALIGN>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* pBuffer;        // 00
        uint32_t uiBufferSize;   // 08
    };
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        AllocatorFunctor(Allocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        Allocator* pAllocator;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class P0, class P1>
    uint32_t Add(P0 aP0, P1 aP1);
    template <class P0, class P1>
    static void ConstructItem(T* apItem, P0 aP0, P1 aP1) { new (apItem) T(aP0, aP1); }
};

// src: PC_PDB_2019 0x1420f2e40
template <>
template <>
uint32_t BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add<NiRect<float>, UIShaderColors>(NiRect<float> aP0, UIShaderColors aP1) {
    uint32_t uiCapacity = uiBufferSize;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor kFunctor(this);
    uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(UIShaderFXInfo));
    if (uiIndex != 0xffffffff)
        ConstructItem(&static_cast<UIShaderFXInfo*>(pBuffer)[uiIndex], aP0, aP1);
    return uiIndex;
}
}   // namespace f4m_1420f2e40

// @f4 0x1420f2fd0
namespace f4m_1420f2fd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1420f2fd0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1420f2fd0
