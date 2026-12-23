// src/f4staging/f4blk_142470000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142479080
namespace f4m_142479080 {
extern "C" void* FUN_142936d6e(void* d, const void* s, unsigned long long n);   // memmove, src: reasoned

// src: PC_PDB_2019 0x142479080 Scaleform::Render::ArrayReserveLH_Mov<Ptr<TextLayerPrimitive>,2>::insertSpot
class SysHeapLike {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern SysHeapLike* DAT_146577eb0;   // src: reasoned

struct MeshArr {
    unsigned long long Size;
    union {
        void* Data[2];
        struct { void** pData; unsigned long long Cap; };
    };
};

void** FUN_142478ee0(MeshArr* self, unsigned long long idx, void** old, unsigned long long oldSize, unsigned long long newCap);

void** FUN_142479080(MeshArr* self, unsigned long long index)
{
    unsigned long long n = self->Size;
    void** p;
    if (n < 2) {
        void** base = self->Data;
        if (index < n)
            FUN_142936d6e(base + index + 1, base + index, (n - index) * 8);
        p = (void**)self + (index + 1);
    } else if (n == 2) {
        void** r = FUN_142478ee0(self, index, self->Data, 2, 4);
        if (!r) return 0;
        p = r + index;
        self->pData = r;
        self->Cap = 4;
    } else if (n < self->Cap) {
        void** d = self->pData;
        if (index < n)
            FUN_142936d6e(d + index + 1, d + index, (n - index) * 8);
        p = self->pData + index;
    } else {
        unsigned long long newCap = (n + 4) & ~3ULL;
        void** r = FUN_142478ee0(self, index, self->pData, n, newCap);
        if (!r) return 0;
        p = r + index;
        DAT_146577eb0->Free(self->pData);
        self->pData = r;
        self->Cap = newCap;
    }
    ++self->Size;
    return p;
}
}   // namespace f4m_142479080

// @f4 0x142479190
namespace f4m_142479190 {
struct Counter_142479190 {
    uint8_t pad00[0x88];
    uint64_t count;             // 0x88
};

struct Target_142479190 {
    uint8_t pad00[0x38];
    void* handle;               // 0x38
};

struct Group_142479190 {
    uint8_t pad00[0x68];
    Target_142479190** items;   // 0x68
    uint64_t size;              // 0x70
};

Counter_142479190* FUN_142457830(void* handle);

struct Owner_142479190 {
    uint8_t pad00[0x40];
    uint64_t size;                      // 0x40
    union {
        Group_142479190* inlineData[2]; // 0x48
        Group_142479190** heapData;
    };

    void FUN_142479190();
};

void Owner_142479190::FUN_142479190()
{
    for (uint64_t i = 0; i < size; ++i) {
        Group_142479190* group = (size > 2 ? heapData : inlineData)[i];
        for (uint64_t j = 0; j < group->size; ++j)
            ++FUN_142457830(group->items[j]->handle)->count;
    }
}
}   // namespace f4m_142479190

// @f4 0x142479350
namespace f4m_142479350 {
namespace Scaleform {
namespace Render {

class RenderQueueItem;
class MeshCache;
class TextPrimitiveBundle;

class HAL {
    struct VTable {
        void* preMeshCacheMethods[62];
        MeshCache& (*GetMeshCache)(HAL* hal);
    };
    const VTable* pMethods;

public:
    MeshCache& GetMeshCache() { return pMethods->GetMeshCache(this); }
};

class TextMeshProvider {
    unsigned char meshState[0x90];
    TextPrimitiveBundle* pBundle;

public:
    TextPrimitiveBundle* GetBundle() const { return pBundle; }
    void AddToInUseList();
};

class TreeCacheText {
    unsigned char cacheState[0xb8];

public:
    TreeCacheText* pNextPending;
    TextMeshProvider* GetMeshProvider();
};

class BundleEntry {
    unsigned char sortState[0x38];

public:
    TreeCacheText* pSource;
};

class RenderQueueItem;
class RenderQueueEmitBuffer {
    RenderQueueItem* pItem;
};

class RenderQueueProcessor {
    HAL* pHAL;
    unsigned char processingState[0x100];
    RenderQueueEmitBuffer EmitBuffer;

public:
    HAL* GetHAL() const { return pHAL; }
    RenderQueueEmitBuffer& GetEmitBuffer() { return EmitBuffer; }
};

class PrimitivePrepareBuffer;
class TextPrepareBuffer {
    friend class TextPrimitiveBundle;
    RenderQueueItem* pItem;
    RenderQueueEmitBuffer* pEmitBuffer;
    HAL* pHAL;
    MeshCache* pMeshCache;
    TextPrimitiveBundle* pBundle;
    size_t LayerIndex;
    bool LayersPinned;
    bool LayersNeedRebuild;
    TreeCacheText* pPendingText;
    PrimitivePrepareBuffer* pLayerPrepareBuffer;

    void addTextFieldLayers(bool start);
};

class TextPrimitiveBundle {
    unsigned char bundleState[0x10];
    BundleEntry** Entries;
    size_t EntryCount;

    void startPrimitive(RenderQueueItem& item, TextPrepareBuffer* prepare, RenderQueueProcessor& processor);
};

// src: PC_PDB_2019 0x142479350
void TextPrimitiveBundle::startPrimitive(RenderQueueItem& item, TextPrepareBuffer* prepare,
                                         RenderQueueProcessor& processor)
{
    TreeCacheText* pending = nullptr;
    for (size_t index = 0; index < EntryCount; ++index) {
        TreeCacheText* text = Entries[index]->pSource;
        TextMeshProvider* mesh = text->GetMeshProvider();
        if (mesh && mesh->GetBundle() == this) {
            mesh->AddToInUseList();
        } else {
            text->pNextPending = pending;
            pending = text;
        }
    }

    HAL* hal = processor.GetHAL();
    prepare->pItem = &item;
    prepare->pHAL = hal;
    prepare->pEmitBuffer = &processor.GetEmitBuffer();
    MeshCache* meshCache = &hal->GetMeshCache();
    prepare->pBundle = this;
    prepare->pPendingText = pending;
    prepare->LayerIndex = 0;
    prepare->pMeshCache = meshCache;
    prepare->LayersPinned = false;
    prepare->LayersNeedRebuild = false;
    prepare->pLayerPrepareBuffer = nullptr;
    prepare->addTextFieldLayers(true);
}

}
}
}   // namespace f4m_142479350

// @f4 0x142479440
namespace f4m_142479440 {
// No real name is bound to 0x142479440 in the shared symbol map, so the
// address placeholder is kept.  // src: unknown (no RTTI or string binding)

struct ReleaseTarget {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    uint64_t slot07;
    uint64_t slot08;
    uint64_t slot09;
    uint64_t slot10;
    uint64_t slot11;
    uint64_t slot12;
    uint64_t slot13;
    uint64_t slot14;
    uint64_t slot15;
    uint64_t slot16;
    uint64_t refCount;              // 0x88
};

extern "C" ReleaseTarget* FUN_142457830(void* source);

struct GroupItem {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    void* source;                   // 0x38
};

struct ItemGroup {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    uint64_t slot07;
    uint64_t slot08;
    uint64_t slot09;
    uint64_t slot10;
    uint64_t slot11;
    uint64_t slot12;
    GroupItem** items;              // 0x68
    uint64_t itemCount;             // 0x70
};

struct GroupOwner {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    uint64_t slot07;
    uint64_t groupCount;            // 0x40
    void* groupsOrInline;           // 0x48
};

void FUN_142479440(GroupOwner* self)
{
    for (uint64_t i = 0; i < self->groupCount; ++i) {
        ItemGroup** groups;
        if (self->groupCount > 2)
            groups = static_cast<ItemGroup**>(self->groupsOrInline);
        else
            groups = reinterpret_cast<ItemGroup**>(&self->groupsOrInline);
        ItemGroup* group = groups[i];

        for (uint64_t j = 0; j < group->itemCount; ++j) {
            GroupItem* item = group->items[j];
            ReleaseTarget* target = FUN_142457830(item->source);
            --target->refCount;
        }
    }
}
}   // namespace f4m_142479440

// @f4 0x142479600
namespace f4m_142479600 {
struct Tag {};

void FUN_142937666(void*);

void FUN_142479600(void* apThis, void* apArg1, Tag)
{
    if (apThis != 0 && apArg1 != 0)
    {
        FUN_142937666(apArg1);
    }
}
}   // namespace f4m_142479600

// @f4 0x142479620
namespace f4m_142479620 {
void FUN_142479620(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x430) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x438) = arg3;
        *reinterpret_cast<uint64_t*>(arg1 + 0x440) = arg4;
    }
}
}   // namespace f4m_142479620

// @f4 0x142479640
namespace f4m_142479640 {
struct PngReadState;

void* FUN_142479640(const PngReadState* png)
{
    if (!png)
        return 0;

    const size_t errorContextOffset = 0x430;
    const unsigned char* state = reinterpret_cast<const unsigned char*>(png);
    return *reinterpret_cast<void* const*>(state + errorContextOffset);
}
}   // namespace f4m_142479640

// @f4 0x142479650
namespace f4m_142479650 {
void FUN_1424794d0(void*, int, int);

void FUN_142479650(void* apArg1)
{
    FUN_1424794d0(apArg1, 0, 0);
}
}   // namespace f4m_142479650

// @f4 0x142479690
namespace f4m_142479690 {
struct AllocManager_142479690
{
    uint8_t unk00[0x158];                                           
    uint32_t flags;                                                 
    uint8_t unk15c[0x2dc];                                         
    void* (*customAlloc)(void* manager, size_t size);               
};

extern "C" void* malloc(size_t size);

void FUN_14245fc40(void* manager, const char* message);

void* FUN_142479690(AllocManager_142479690* manager, size_t size)
{
    if (manager == 0 || size == 0)
        return 0;

    void* (*allocator)(void*, size_t) = manager->customAlloc;
    void* result;
    if (allocator != 0)
        result = allocator(manager, size);
    else
        result = malloc(size);

    if (result == 0 && (manager->flags & 0x100000) == 0) {
        FUN_14245fc40(manager, "Out of Memory");
        __assume(0);
    }

    return result;
}
}   // namespace f4m_142479690

// @f4 0x142479720
namespace f4m_142479720 {
struct Object;

struct Object
{
    uint8_t pad0[0x158];
    int m158;
    uint8_t pad15c[0x2dc];
    void* m438;
};

extern char DAT_14302b5c8[];

void* FUN_14245fc40(void*, const char*);
void* FUN_14293766c(void*);

void* FUN_142479720(Object* apArg1, void* apArg2)
{
    void* value6;
    int value;
    void* result;
    void* result2;
    void* result3;
    if (apArg1 == 0)
    {
        return 0;
    }
    value = apArg1->m158;
    apArg1->m158 = apArg1->m158 | 0x100000;
    if (apArg2 != 0)
    {
        void* value4;
        if (apArg1->m438 != 0)
        {
            result = ((void* (*)(Object*, void*))apArg1->m438)(apArg1, apArg2);
            value4 = result;
        }
        else
        {
            result2 = FUN_14293766c(apArg2);
            value4 = result2;
        }
        if (!(value4 == 0 && (apArg1->m158 & 0x100000) == 0))
        {
            value6 = value4;
            goto L_6d;
        }
        result3 = FUN_14245fc40(apArg1, DAT_14302b5c8);
        __debugbreak();
    }
    value6 = 0;
    L_6d: ;
    apArg1->m158 = value;
    return value6;
}
}   // namespace f4m_142479720

// @f4 0x142479890
namespace f4m_142479890 {
extern const char DAT_14302b740[];

void FUN_14245f8e0(void* context, const char* message);

int32_t FUN_142479890(void* context, const uint8_t* bytes)
{
    uint32_t value = (uint32_t)bytes[0];
    value = (value << 8) + bytes[1];
    value = (value << 8) + bytes[2];
    value = (value << 8) + bytes[3];

    if (value <= 0x7fffffff)
        return (int32_t)value;

    if (context != 0)
        FUN_14245f8e0(context, DAT_14302b740);
    return -1;
}
}   // namespace f4m_142479890

// @f4 0x142479a20
namespace f4m_142479a20 {
void FUN_142458ba0(void*, void*, void*);
void FUN_1424655e0(void*);

void FUN_142479a20(void* object, void* object2, void* object3)
{
    if (object != 0) {
        FUN_1424655e0(object);
        FUN_142458ba0(object, object2, object3);
    }
}
}   // namespace f4m_142479a20

// @f4 0x142479a70
namespace f4m_142479a70 {
// png_crc_error  // src: PDB 1.10.155
// Consumes the four CRC bytes that follow a PNG chunk and reports whether they
// disagree with the running CRC. When the caller's CRC handling already covers
// the check for this chunk, the bytes are still read but never compared.

struct png_state  // layout is private to the PNG reader
{
    char pad_000[0x158];
    unsigned int flags;      // 0x158: CRC handling action bits  // src: reasoned
    char pad_15c[0x210 - 0x15c];
    unsigned int mode;       // 0x210: reader mode bits  // src: reasoned
    char pad_214[0x254 - 0x214];
    unsigned int crc;        // 0x254: running CRC of the current chunk  // src: reasoned
    char pad_258[0x4b0 - 0x258];
    unsigned int chunk_state;  // 0x4b0  // src: reasoned
};

void FUN_1424655e0(void* png_ptr, unsigned char* data, unsigned int length);  // png_read_data  // src: PDB 1.10.155

int FUN_142479a70(void* png)
{
    png_state* png_ptr = (png_state*)png;
    unsigned char crc_bytes[4];
    int compare = 1;  // default: crc error

    if ((png_ptr->mode & 0x20000000) != 0)
    {
        if ((png_ptr->flags & 0x300) == 0x300)
            compare = 0;
    }
    else
    {
        if ((png_ptr->flags & 0x800) != 0)
            compare = 0;
    }

    png_ptr->chunk_state = 0x81;
    FUN_1424655e0(png_ptr, crc_bytes, 4);

    if (compare != 0)
    {
        unsigned int crc = crc_bytes[0];
        crc = (crc << 8) + crc_bytes[1];
        crc = (crc << 8) + crc_bytes[2];
        crc = (crc << 8) + crc_bytes[3];
        return (crc != png_ptr->crc);
    }

    return 0;
}
}   // namespace f4m_142479a70

// @f4 0x142479eb0
namespace f4m_142479eb0 {
__declspec(noreturn) void FUN_14245fcf0(void* context, const char* message);

// Characters between 'Z' and 'a' are punctuation, not letters.
static bool isGap(int c)
{
    if (c > 'Z')
        return c < 'a';
    return false;
}

// A chunk type is four ASCII letters, one per byte of the packed value.
void FUN_142479eb0(void* context, uint32_t chunkType)
{
    for (int i = 1; i <= 4; ++i) {
        int c = (unsigned char)chunkType;
        if ((unsigned)(c - 'A') > 57u || isGap(c))
            FUN_14245fcf0(context, "invalid chunk type");
        chunkType >>= 8;
    }
}
}   // namespace f4m_142479eb0
