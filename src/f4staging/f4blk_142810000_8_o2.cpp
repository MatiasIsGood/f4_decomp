// src/f4staging/f4blk_142810000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142818210
namespace f4m_142818210 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_142818210 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_142818210(PointerArray_142818210* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_142818210

// @f4 0x142818510
namespace f4m_142818510 {
struct Object_142818510 {
    char pad00[0x38];
    char name[8];     // 38
    char target[8];   // 40
};
const char* FUN_141b41fe0(void* name);
void FUN_141c96040(const char* name, void* target, bool a, void* b, uint32_t c, uint32_t d, bool e, bool f, bool g);

// Runs FUN_141c96040 for the object's name and target.
void FUN_142818510(Object_142818510* object)
{
    FUN_141c96040(FUN_141b41fe0(object->name), object->target, true, 0, 0, 0, false, true, false);
}
}   // namespace f4m_142818510

// @f4 0x142818560
namespace f4m_142818560 {
// src: PC_PDB_2019 0x142818560

class NiTexture;

// Reference-counted engine base; the deleting destructor sits at vtable slot +8.
class NiRefObject
{
public:
    virtual void DestroyObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // +0x08
};

class NiTexture : public NiRefObject
{
public:
    unsigned char name[8];  // +0x10
    unsigned int uiFlags;   // +0x18
};

// A counted pointer whose assignment adds a reference to the new object and
// releases the old one.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;
        if (oldObject != other.m_pObject)
        {
            if (other.m_pObject)
                _InterlockedIncrement((long*)&other.m_pObject->m_uiRefCount);
            m_pObject = other.m_pObject;
            if (oldObject && _InterlockedDecrement((long*)&oldObject->m_uiRefCount) == 0)
                oldObject->DeleteThis();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The resource entry keeps the loaded texture in its Data member.
struct TextureEntry
{
    unsigned char nameId[0xC];      // +0x00
    unsigned int status;            // +0x0C
    void* stream;                   // +0x10
    TextureEntry* next;             // +0x18
    NiPointer<NiTexture> texture;   // +0x20
};

class BSLensFlareSpriteRenderData : public NiRefObject
{
public:
    void FinishTextureLoad();  // src: PC_PDB_2019 0x142818560

    unsigned char spriteData[0x28];        // +0x10
    unsigned char textureName[8];          // +0x38
    TextureEntry* volatile textureHandle;  // +0x40
    NiPointer<NiTexture> loadedTexture;    // +0x48
};

void BSLensFlareSpriteRenderData::FinishTextureLoad()
{
    TextureEntry* entry = textureHandle;
    unsigned int state = entry ? (entry->status & 0x70000000u) : 0;
    if (entry && (((state - 0x30000000u) & 0xEFFFFFFFu) == 0))
    {
        NiTexture* incoming = textureHandle->texture.m_pObject;
        NiTexture* outgoing = loadedTexture.m_pObject;
        if (outgoing != incoming)
        {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            loadedTexture.m_pObject = incoming;
            if (outgoing && _InterlockedDecrement((long*)&outgoing->m_uiRefCount) == 0)
                outgoing->DeleteThis();
        }
        loadedTexture.m_pObject->uiFlags &= ~0x40u;
    }
}
}   // namespace f4m_142818560
