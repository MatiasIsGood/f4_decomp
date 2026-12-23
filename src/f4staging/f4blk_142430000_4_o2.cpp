// src/f4staging/f4blk_142430000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x142434940
namespace f4m_142434940 {
namespace Scaleform {

template <class T, int N> struct AllocatorLH {};

struct RefCountVImpl_Base
{
    virtual ~RefCountVImpl_Base();
    int RefCount;
};

void FUN_14210ec90(void* obj);      // RefCountVImpl::Release

template <class T>
class Ptr
{
public:
    Ptr& operator=(int)
    {
        T* old = pObject;
        if (old)
            FUN_14210ec90(old);
        pObject = 0;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T>
class List
{
public:
    void Clear() { Root.pNext = Root.pPrev = static_cast<T*>(&Root); }
    ListNode<T> Root;
};

namespace Render {

struct VectorGlyphShapeFields : public RefCountVImpl_Base
{
    char pad[0x28 - 0x10];
};

struct VectorGlyphShape : public VectorGlyphShapeFields, public ListNode<VectorGlyphShape>
{
    struct PtrHashFunctor {};
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();
    void* pTable;
};

template <class C, class HashF>
class HashsetCachedEntry {};

namespace Render {

class FontCacheHandleManager : public RefCountVImpl_Base
{
public:
    void DestroyAllFonts();
};

struct RQCacheInterface
{
    void* pad0;
    void* pOwner;
};

struct GlyphQueue
{
    void Clear();
    char data[0x148];
};

struct GlyphTextureMapper
{
    bool bValid;
    char pad01[0x7b];
    uint32_t Value;
};

struct TextureUpdatePacker
{
    char pad00[8];
    uint32_t CurX;                          // 0x08
    uint32_t CurY;                          // 0x0c
    uint32_t Count;                         // 0x10
};

struct PagedArray
{
    char pad00[8];
    void* pPages;                           // 0x08
    char pad10[0x28 - 0x10];
};

struct UnsafeArray
{
    char pad00[8];
    void* pData;                            // 0x08
    char pad10[0x18 - 0x10];
};

class GlyphCache
{
public:
    void Destroy();
    void UnpinAllSlots();

    char pad00[0x80];
    uint32_t MaxNumTextures;                // 0x80
    char pad84[0x98 - 0x84];
    GlyphTextureMapper Textures[32];        // 0x98
    GlyphQueue Queue;                       // 0x1098
    uint32_t Method;                        // 0x11e0
    TextureUpdatePacker UpdatePacker;       // 0x11e4
    char pad11f8[0x1200 - 0x11f8];
    PagedArray GlyphsToUpdate;              // 0x1200
    UnsafeArray RectsToUpdate;              // 0x1228
    char pad1240[0x1270 - 0x1240];
    Ptr<FontCacheHandleManager> pFontHandleManager;     // 0x1270
    RQCacheInterface* pRQCaches;            // 0x1278
    char pad1280[0x1288 - 0x1280];
    List<VectorGlyphShape> VectorGlyphShapeList;        // 0x1288
    HashSetBase<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor, VectorGlyphShape::PtrHashFunctor,
                AllocatorLH<Ptr<VectorGlyphShape>, 2>,
                HashsetCachedEntry<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor> > VectorGlyphCache;  // 0x1298
};

// src: PC_PDB_2019 0x142434940
void GlyphCache::Destroy()
{
    UnpinAllSlots();
    Queue.Clear();
    for (unsigned int i = 0; i < MaxNumTextures; ++i)
    {
        Textures[i].bValid = false;
        Textures[i].Value = 0;
    }
    UpdatePacker.CurX = 0;
    UpdatePacker.CurY = 0;
    UpdatePacker.Count = 0;
    GlyphsToUpdate.pPages = 0;
    RectsToUpdate.pData = 0;
    VectorGlyphShapeList.Clear();
    VectorGlyphCache.Clear();
    if (pFontHandleManager)
    {
        pFontHandleManager->DestroyAllFonts();
        pFontHandleManager = 0;
    }
    if (pRQCaches)
    {
        pRQCaches->pOwner = 0;
        pRQCaches = 0;
    }
}

} }
}   // namespace f4m_142434940

// @f4 0x142434ab0
namespace f4m_142434ab0 {
extern void FUN_14246ca30(void* value);

void FUN_142434ab0(void*, void* value)
{
    FUN_14246ca30(value);
}
}   // namespace f4m_142434ab0

// @f4 0x142434ac0
namespace f4m_142434ac0 {
extern void FUN_14246ca30(void* value);

void FUN_142434ac0(void*, void* value)
{
    FUN_14246ca30(value);
}
}   // namespace f4m_142434ac0

// @f4 0x142434ad0
namespace f4m_142434ad0 {
uint32_t FUN_142434ad0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1) + 0x200);
    *reinterpret_cast<uint8_t*>(arg3) = (*reinterpret_cast<const uint8_t*>(arg3) + static_cast<uint8_t>(static_cast<uint32_t>(value2)));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1) + 0x100);
    *reinterpret_cast<uint8_t*>(arg3 + 0x1) = (*reinterpret_cast<const uint8_t*>(arg3 + 0x1) + static_cast<uint8_t>(static_cast<uint32_t>(value4)));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1));
    *reinterpret_cast<uint8_t*>(arg3 + 0x2) = (*reinterpret_cast<const uint8_t*>(arg3 + 0x2) + static_cast<uint8_t>(static_cast<uint32_t>(value6)));
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1) + 0x100);
    *reinterpret_cast<uint8_t*>(arg3 + 0x3) = (*reinterpret_cast<const uint8_t*>(arg3 + 0x3) + static_cast<uint8_t>(static_cast<uint32_t>(value8)));
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + arg1) + 0x200);
    *reinterpret_cast<uint8_t*>(arg3 + 0x4) = (*reinterpret_cast<const uint8_t*>(arg3 + 0x4) + static_cast<uint8_t>(static_cast<uint32_t>(value10)));
    return static_cast<uint32_t>(value10);
}
}   // namespace f4m_142434ad0

// @f4 0x142434b10
namespace f4m_142434b10 {
// Does nothing (an empty override or callback).
void FUN_142434b10()
{
}
}   // namespace f4m_142434b10

// @f4 0x142434b20
namespace f4m_142434b20 {
struct Object;

struct Member1098_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1098];
	Member1098_Object k1098;
};

unsigned __int64 FUN_142474080(void*, unsigned __int64);
unsigned __int64 FUN_142473f90(void*, unsigned __int64, unsigned __int64);
void FUN_142469d60(unsigned __int64, unsigned __int64);

unsigned __int64 FUN_142434b20(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_142474080(&apThis->k1098, auiArg2);
	if (r0)
	{
	unsigned __int64 r1 = FUN_142473f90(&apThis->k1098, r0, auiArg1);
	FUN_142469d60(auiArg1, r1);
	}
	return r0;
}
}   // namespace f4m_142434b20

// @f4 0x142434ba0
namespace f4m_142434ba0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ChildObject
{
    uint8_t unknown000[0x10];
    VirtualObject virtualObject;
};

struct ObjectHolder
{
    VirtualObject* object;
    uint8_t unknown008[0x8];
    ChildObject* child;
};

void FUN_142434ba0(ObjectHolder* holder)
{
    ChildObject* child = holder->child;
    if (child != NULL)
        child->virtualObject.unknown010();
    holder->object = (VirtualObject*)-2;
}
}   // namespace f4m_142434ba0

// @f4 0x142434c40
namespace f4m_142434c40 {
// src: PC_PDB_2019 0x142434c40
// Scaleform::Render::GlyphCache::GetCachedFontSize: snaps a screen font size to a cached raster size (quarter steps
// for optimized-readability glyphs, the size ramp otherwise) unless an exact fit is asked for, then clamps sizes a
// little over the largest slot down to the slot.

extern const unsigned int DAT_1438a2e34[];  // the font size ramp

namespace Scaleform
{
namespace Render
{
struct GlyphParam
{
    enum
    {
        OptRead = 1
    };

    bool IsOptRead() const { return (Flags & OptRead) != 0; }

    void* pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;
};

struct GlyphCacheParams
{
    char pad00[0x1c];
    float MaxRasterScale;
    char pad20[0x18];
};

class GlyphCache
{
public:
    float GetCachedFontSize(const GlyphParam& gp, float screenSize, bool exactFit) const;

    char pad000[0x20];
    GlyphCacheParams Param;
    char pad058[0x84 - 0x58];
    unsigned int MaxSlotHeight;
    unsigned int SlotPadding;
    char pad08c[0x12b0 - 0x8c];
    unsigned char SizeIndex[256];
};

float GlyphCache::GetCachedFontSize(const GlyphParam& gp, float screenSize, bool exactFit) const
{
    if (!exactFit)
    {
        if (!gp.IsOptRead())
        {
            unsigned int size = unsigned(floorf(screenSize));
            size += (size + 3) / 4;
            screenSize = float((size > 255) ? 255 : DAT_1438a2e34[SizeIndex[size]]);
        }
        else
        {
            screenSize = floorf(screenSize * 4.0f + 0.5f) * 0.25f;
        }
    }
    float maxSize = float(MaxSlotHeight - 2 * SlotPadding);
    if (maxSize * Param.MaxRasterScale >= screenSize)
    {
        if (maxSize >= screenSize)
            return screenSize;
        screenSize = maxSize;
    }
    return screenSize;
}
}
}
}   // namespace f4m_142434c40

// @f4 0x142434d00
namespace f4m_142434d00 {
extern unsigned int DAT_1438a2e34[256];

namespace Scaleform {
namespace Render {

class GlyphRaster {
    char reserved[0x38];
public:
    unsigned int HintedSize; // +0x38
};

class GlyphCache {
    char reserved0[0x84];
public:
    unsigned int MaxSlotHeight; // +0x84
    unsigned int SlotPadding;   // +0x88
private:
    char reserved1[0x12b0 - 0x8c];
public:
    unsigned char FontSizeMap[256]; // +0x12b0

    float GetCachedShadowSize(float screenSize, const GlyphRaster* ras) const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142434d00
float Scaleform::Render::GlyphCache::GetCachedShadowSize(float screenSize, const Scaleform::Render::GlyphRaster* ras) const
{
    if (ras)
        return float(ras->HintedSize);

    unsigned int index = (unsigned int)floorf(screenSize);
    unsigned int shadowSize = 255u;
    if (index <= 255u)
        shadowSize = DAT_1438a2e34[FontSizeMap[index]];

    unsigned int maxSize = MaxSlotHeight - 2u * SlotPadding;
    float fshadow = float(shadowSize);
    float fmax = float(maxSize);
    return (fmax >= fshadow) ? fshadow : fmax;
}
}   // namespace f4m_142434d00

// @f4 0x142434db0
namespace f4m_142434db0 {
struct Element_142434db0
{
    void* unk00;                  
    uint8_t unk08[0x78];          
};

struct Object_142434db0
{
    uint8_t unk00[0x108];         
    Element_142434db0 items[35];  
    uint8_t unk1288[0x18];        
    void* unk12a0;                
    void* unk12a8;                
};

void* FUN_142434db0(Object_142434db0* object, int selector, uint32_t index)
{
    switch (selector)
    {
    case 0: return object->unk12a0;
    case 1: return object->unk12a0;
    case 2: return object->items[index].unk00;
    case 3: return object->items[index].unk00;
    case 4: return object->items[index].unk00;
    case 5: return 0;
    case 6: return 0;
    case 7: return 0;
    case 8: return object->unk12a0;
    case 9: return object->unk12a0;
    case 10: return object->unk12a0;
    case 11: return object->unk12a8;
    case 12: return object->unk12a0;
    case 13: return object->unk12a0;
    default: return 0;
    }
}
}   // namespace f4m_142434db0

// @f4 0x142434e30
namespace f4m_142434e30 {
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
    uint64_t unk68;
    void* unk70;
};

void* FUN_142434e30(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_142434e30

// @f4 0x142434e40
namespace f4m_142434e40 {
// The two helpers operate on the handle stored in a Slot.  They are bound
// by address in the shared symbol map.
void FUN_14210ebf0(void* handle);
void FUN_14210ec90(void* handle);

// A slot: a 4-byte id followed by an 8-byte handle (16 bytes overall).
struct Slot {
    uint32_t id;
    void* handle;
};

// Container with its slot array pointer at offset 0x30.
struct SlotContainer {
    char reserved[0x30];
    Slot* slots;
};

// FUN_142434e40: copy the 1-based slot `index` of `self` into `out`,
// transferring ownership of the handle.
void FUN_142434e40(SlotContainer* self, uint32_t index, Slot* out) {
    Slot* src = &self->slots[index - 1];
    out->id = src->id;
    if (src->handle)
        FUN_14210ebf0(src->handle);
    if (out->handle)
        FUN_14210ec90(out->handle);
    out->handle = src->handle;
}
}   // namespace f4m_142434e40

// @f4 0x142434e90
namespace f4m_142434e90 {
struct Object_142434e90
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

// Returns the 32-bit field at offset 0x38.
uint32_t FUN_142434e90(const Object_142434e90* object)
{
    return object->value;
}
}   // namespace f4m_142434e90

// @f4 0x142434ea0
namespace f4m_142434ea0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142434ea0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142434ea0

// @f4 0x142434eb0
namespace f4m_142434eb0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142434eb0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142434eb0

// @f4 0x142434ec0
namespace f4m_142434ec0 {
extern "C" float DAT_142c6a45c;

float FUN_142434ec0(uint8_t* obj)
{
    struct Target {
        uint8_t unk00[0xA];
        uint16_t val;
    };
    Target* target = (Target*)obj;
    float factor = DAT_142c6a45c;
    float fval = (float)target->val;
    return fval * factor;
}
}   // namespace f4m_142434ec0

// @f4 0x142434ee0
namespace f4m_142434ee0 {
// Scaleform::Render::Rasterizer::GetGamma1 // src: PDB 1.10.155
// Returns the rasterizer's Gamma1 correction factor, stored at offset 0x34.
struct Rasterizer {
    unsigned char pad00[0x34]; // fields before Gamma1 are unused here
    float Gamma1;              // src: PDB 1.10.155
};

float FUN_142434ee0(Rasterizer* rasterizer)
{
    return rasterizer->Gamma1;
}
}   // namespace f4m_142434ee0

// @f4 0x142434ef0
namespace f4m_142434ef0 {
struct Obj {
    char m_pad[0x38];
    float m_value;
};

float FUN_142434ef0(Obj* self) { return self->m_value; }
}   // namespace f4m_142434ef0

// @f4 0x142434f00
namespace f4m_142434f00 {
struct HashKey_142434f00
{
    uint64_t value;      
    uint16_t unk08;      
    uint8_t unk0a;       
    uint8_t unk0b;       
    uint16_t unk0c;      
    uint16_t unk0e;      
};

uint64_t FUN_142434f00(const HashKey_142434f00* key)
{
    uint64_t value = key->value;
    uint64_t hash = key->unk0b;
    hash ^= key->unk0e;
    hash ^= key->unk0c;
    hash ^= key->unk0a;
    hash ^= key->unk08;
    hash ^= value >> 6;
    hash ^= value;
    return hash;
}
}   // namespace f4m_142434f00

// @f4 0x142434f40
namespace f4m_142434f40 {
struct Record_142434f40
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int FUN_142434f40(const Record_142434f40* record)
{
    return record->unk18;
}
}   // namespace f4m_142434f40

// @f4 0x142434f50
namespace f4m_142434f50 {
struct Record_142434f50
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int FUN_142434f50(const Record_142434f50* record)
{
    return record->unk14;
}
}   // namespace f4m_142434f50

// @f4 0x142434f60
namespace f4m_142434f60 {
struct Record_142434f60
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
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
int FUN_142434f60(const Record_142434f60* record)
{
    return record->unk78;
}
}   // namespace f4m_142434f60

// @f4 0x142434f70
namespace f4m_142434f70 {
struct InputContainer
{
    uint8_t unk00[0xf8];
    uint64_t data_ptr;
};

extern "C" void* FUN_142434f70(InputContainer* self, uint32_t index)
{
    uint64_t base = static_cast<uint64_t>(index) << 7;
    InputContainer* target = reinterpret_cast<InputContainer*>(reinterpret_cast<uint8_t*>(self) + base);
    void* ptr = reinterpret_cast<void*>(target->data_ptr);

    if (ptr != nullptr)
    {
        return ptr;
    }

    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(target) + 0x100);
}
}   // namespace f4m_142434f70

// @f4 0x142434fa0
namespace f4m_142434fa0 {
// Reasoned: the object at 0x60, or the fallback at 0x68.
struct FUN_142434fa0_Object
{
    void* FUN_142434fa0() const;

    uint8_t unk00[0x60];
    void*   primary;  // 0x60
    void*   fallback; // 0x68
};

void* FUN_142434fa0_Object::FUN_142434fa0() const
{
    return primary ? primary : fallback;
}
}   // namespace f4m_142434fa0

// @f4 0x142434fb0
namespace f4m_142434fb0 {
struct Obj {
    char m_pad[0x18];
    float m_value;
};

float FUN_142434fb0(Obj* self) { return self->m_value; }
}   // namespace f4m_142434fb0

// @f4 0x142434fc0
namespace f4m_142434fc0 {
struct Obj {
    char m_pad[0x1c];
    float m_value;
};

float FUN_142434fc0(Obj* self) { return self->m_value; }
}   // namespace f4m_142434fc0

// @f4 0x142434fd0
namespace f4m_142434fd0 {
// FUN_142434fd0: 45 bytes.
// Lazy cached count getter: a signed short cached at offset 0x20
// starts out zero, in which case FUN_1424686a0 is called to fill it
// in. A zero or negative cache reads as zero; a positive cached
// value is returned as-is. Only the cached field is modelled; the
// shared headers do not define the enclosing class yet.

struct CachedShortObject
{
    char reserved[0x20];
    short cachedValue;
};

void FUN_1424686a0(CachedShortObject* object);

int FUN_142434fd0(CachedShortObject* object)
{
    if (object->cachedValue == 0)
        FUN_1424686a0(object);
    if (object->cachedValue <= 0)
        return 0;
    return object->cachedValue;
}
}   // namespace f4m_142434fd0
