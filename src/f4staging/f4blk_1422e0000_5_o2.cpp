// src/f4staging/f4blk_1422e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "BSFixedString.h"
#include <d3d11.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x1422e5010
namespace f4m_1422e5010 {
namespace Scaleform
{
    struct MemoryHeap
    {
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
        virtual void Free(void* ptr);
    };

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
            NoCaseKey(const String& str) : pStr(&str) {}
        };

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };

        DataDesc* GetData() const
        {
            return (DataDesc*)(HeapTypeBits & ~(size_t)3);
        }

        void Release();
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

void FUN_142122cc0(Scaleform::String* self, const char* pstr);
size_t FUN_142124630(const void* pdataIn, size_t size, size_t seed);
void FUN_142123730(Scaleform::String* self, const Scaleform::String& src);

inline void Scaleform::String::Release()
{
    DataDesc* data = GetData();
    if (_InterlockedExchangeAdd(&data->RefCount, -1) - 1 == 0)
    {
        DAT_146577eb0->Free(data);
    }
}

namespace Scaleform
{
    namespace GFx
    {
        class State
        {
        public:
            uint64_t vtbl;
            uint64_t refCount;
            uint64_t stateType;
        };

        class FontMapImpl;

        class FontMap : public State
        {
        public:
            enum MapFontFlags
            {
                MFF_Original = 0
            };

            class MapEntry
            {
            public:
                String Name;
                float ScaleFactor;
                MapFontFlags Flags;
            };

            FontMapImpl* pImpl;

            // src: PC_PDB_2019 0x1422e5010
            bool GetFontMapping(MapEntry* pentry, const char* pfontName);
        };

        struct FontMapNode
        {
            uint64_t keyOrNext;
            FontMap::MapEntry value;
            uint64_t pad18;
            uint64_t pad20;
        };

        struct FontMapTable
        {
            uint64_t entryCount;
            size_t sizeMask;
            uint64_t unk10;
            uint64_t unk18;
            FontMapNode entries[1];
        };

        class FontMapImpl
        {
        public:
            FontMapTable* pTable;

            inline FontMap::MapEntry* GetAlt(const String::NoCaseKey& key) const;
            inline FontMap::MapEntry* Get(const String& str) const
            {
                String::NoCaseKey key(str);
                return GetAlt(key);
            }
        };
    }
}

int64_t FUN_1422e45d0(const Scaleform::GFx::FontMapImpl* table, const Scaleform::String::NoCaseKey& key, size_t hash);

inline Scaleform::GFx::FontMap::MapEntry* Scaleform::GFx::FontMapImpl::GetAlt(const String::NoCaseKey& key) const
{
    if (pTable == 0)
        return 0;

    String::DataDesc* data = key.pStr->GetData();
    size_t hash = FUN_142124630(data->Data, data->Size & 0x7fffffffffffffffULL, 0x1505);
    int64_t index = FUN_1422e45d0(this, key, pTable->sizeMask & hash);
    if (index >= 0)
    {
        FontMapNode* node = &pTable->entries[index];
        return node ? &node->value : 0;
    }
    return 0;
}

bool Scaleform::GFx::FontMap::GetFontMapping(MapEntry* pentry, const char* pfontName)
{
    if (pImpl)
    {
        String fontName;
        FUN_142122cc0(&fontName, pfontName);

        MapEntry* found = pImpl->Get(fontName);

        fontName.Release();

        if (found)
        {
            FUN_142123730(&pentry->Name, found->Name);
            pentry->ScaleFactor = found->ScaleFactor;
            pentry->Flags = found->Flags;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1422e5010

// @f4 0x1422e54a0
namespace f4m_1422e54a0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_1422e4140(void*, void*, void*);

void FUN_1422e54a0(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_1422e4140(apArg1, apArg1, &tmp);
}
}   // namespace f4m_1422e54a0

// @f4 0x1422e5810
namespace f4m_1422e5810 {
struct LogMessageId { unsigned int Id; LogMessageId(unsigned int i) : Id(i) {} };

class Log
{
public:
    virtual void v0();
    virtual void LogMessageVarg(const LogMessageId& type, const char* pfmt, va_list argList);
};

class LogBase_Stream
{
public:
    virtual void vfn0();
    void FUN_1422e5810(const char* pfmt, ...) const;
};

Log* FUN_1422fa150(const LogBase_Stream* self);

void LogBase_Stream::FUN_1422e5810(const char* pfmt, ...) const
{
    va_list argList;
    va_start(argList, pfmt);
    Log* log = FUN_1422fa150(this);
    if (log)
        log->LogMessageVarg(LogMessageId(0x31000), pfmt, argList);
    va_end(argList);
}
}   // namespace f4m_1422e5810

// @f4 0x1422e5860
namespace f4m_1422e5860 {
// src: PC_PDB_2019 0x1422e5860 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { namespace Render { class TextureManager; } }

extern char DAT_143871930[];

namespace Scaleform {
namespace GFx {
class ImageCreator
{
public:
    ImageCreator(Scaleform::Render::TextureManager*);
    virtual ~ImageCreator();
    uint8_t pad08[0x18];
};
}
}


struct BSTHashMap_unsigned_int_BSScaleformImageLoader_T_3852
{
    BSTHashMap_unsigned_int_BSScaleformImageLoader_T_3852(void* aunk18) : unk0C(0), unk10(0), unk14(0), unk18(aunk18), unk28(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator
{
public:
    BSScaleformImageLoader(Scaleform::Render::TextureManager*);

    BSTHashMap_unsigned_int_BSScaleformImageLoader_T_3852 TextureDataMap;   // 20 BSTHashMap<unsigned int,BSScaleformImageLoader::TextureEntry,BSTDefaultScatterTable>
};

BSScaleformImageLoader::BSScaleformImageLoader(Scaleform::Render::TextureManager* apTextureManager)
    : Scaleform::GFx::ImageCreator(apTextureManager), TextureDataMap((void*)DAT_143871930)
{
}
}   // namespace f4m_1422e5860

// @f4 0x1422e58a0
namespace f4m_1422e58a0 {
extern void* DAT_142ee8420;
extern void* DAT_142eb8ff8;

void FUN_1422e66c0(void* subobject);
void* FUN_14210ec90(void*);
void FUN_14210ead0(void* object);

struct SubObject_1422e58a0 {
    uint64_t unk00;              
};

struct ImageLoaderState_1422e58a0 {
    void* vftable;               
    uint8_t unk08[0x10];         
    void* unk18;                 
    uint8_t unk20[0x08];         
    SubObject_1422e58a0 unk28;   
};

void FUN_1422e58a0(ImageLoaderState_1422e58a0* object)
{
    object->vftable = &DAT_142ee8420;
    FUN_1422e66c0(&object->unk28);
    if (object->unk18 != 0)
        FUN_14210ec90(object->unk18);
    object->vftable = &DAT_142eb8ff8;
    return FUN_14210ead0(object);
}
}   // namespace f4m_1422e58a0

// @f4 0x1422e5ab0
namespace f4m_1422e5ab0 {
struct GlobalState_1422e5ab0 {
    uint8_t unk000[0x1e0];
    uint32_t unk1e0;
};

extern GlobalState_1422e5ab0* DAT_1458d0898;

uint32_t FUN_1422fcea0();

uint32_t FUN_1422e5ab0()
{
    if (DAT_1458d0898->unk1e0 > 0)
        return FUN_1422fcea0();
    return 0;
}
}   // namespace f4m_1422e5ab0

// @f4 0x1422e5ad0
namespace f4m_1422e5ad0 {
class NiObject
{
public:
    virtual ~NiObject();

    unsigned int refCount; // src: modding community
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString name; // src: modding community
    void* controllers; // src: modding community
    void* extraData; // src: modding community
    unsigned short extraDataCount; // src: modding community
    unsigned short extraDataCapacity; // src: modding community
};

namespace BSGraphics
{
class Texture;

class Renderer
{
public:
    ID3D11Texture2D* GetScaleformTextureType(Texture* texture);
    ID3D11Texture2D* FUN_141d13990(int target);
    void GetTextureDimensions(Texture* texture, unsigned int& width, unsigned int& height);
};

// src: reasoned names for the depth-stencil target description
struct DepthStencilTargetProperties
{
    unsigned int width;
    unsigned int height;
    unsigned int arraySize;
    unsigned int sampleCount;
    unsigned int format;
    unsigned int flags;
    void* resource;
};

class RenderTargetManager
{
public:
    int FUN_141d33110(unsigned int target);

    DepthStencilTargetProperties depthStencilTargets[1];
};
}

extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::RenderTargetManager DAT_14384fd30;

class NiTexture : public NiObjectNET
{
public:
    BSFixedString fileName; // src: modding community
    BSGraphics::Texture* rendererTexture; // src: modding community
};

template <class T>
class NiPointer
{
public:
    T* object; // src: modding community
};

class BSScaleformExternalTexture
{
public:
    NiTexture* QGamebryoTexture() const;
    const char* GetTextureName() const;

    // src: PC_PDB_2019 0x1422e5ad0
    NiPointer<NiTexture> spGamebryoTexture;
    unsigned int uiRenderTarget;
    BSFixedString TexturePath;
};

namespace BSCRC32
{
// src: reasoned name for the case conversion mode used for texture paths
enum ForceCaseMode
{
    PreserveCase,
    ForceLowerCase
};

unsigned int GenerateCRC(unsigned int& crc, const char* __restrict data, ForceCaseMode forceCase, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace Scaleform
{
class RefCountVImpl
{
public:
    void AddRef();
    void Release();
};

namespace Render
{
class Texture : public RefCountVImpl
{
};

class Image;
class ImageBase;
class ImageSource;
class ImageUpdate;
class ImageSwizzler;
class MappedTextureBase;
class DepthStencilSurface;
class MemoryManager;
struct TextureFormat;
enum ImageFormat : int;

template <class T>
class Size
{
public:
    Size(T width, T height) : Width(width), Height(height) {}
    Size(const Size& other) : Width(other.Width), Height(other.Height) {}

    T Width;
    T Height;
};

// src: PC_PDB_2019 0x142143800
class TextureManager
{
public:
    virtual ~TextureManager();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void ProcessQueues();
    virtual bool CanCreateTextureCurrentThread() const;
    virtual ImageFormat GetDrawableImageFormat() const;
    virtual bool IsDrawableImageFormat(ImageFormat format) const;
    virtual ImageSwizzler& GetImageSwizzler() const;
    virtual void UpdateImage(Image* image);
    virtual void UpdateImage(ImageUpdate* update);
    virtual MappedTextureBase* mapTexture(Texture* texture);
    virtual MappedTextureBase* mapTexture(Texture* texture, unsigned int level, unsigned int count);
    virtual void unmapTexture(Texture* texture, bool applyUpdate);
    virtual MappedTextureBase* createMappedTexture();
    virtual MappedTextureBase& getDefaultMappedTexture();
    virtual bool isScanlineCompatible(const TextureFormat* format);
    virtual const TextureFormat* getTextureFormat(ImageFormat format) const;
    virtual void processInitTextures();
    virtual void processTextureKillList();
    virtual unsigned int GetTextureUseCaps(ImageFormat format);
    virtual DepthStencilSurface* CreateDepthStencilSurface(const Size<unsigned long>& size, MemoryManager* memory);
    virtual Texture* CreateTexture(ImageFormat format, unsigned int levels, const Size<unsigned long>& size,
                                   unsigned int use, ImageBase* image, MemoryManager* memory);
};

namespace D3D1x
{
class TextureManager : public Render::TextureManager
{
public:
    virtual DepthStencilSurface* CreateDepthStencilSurface(ID3D11Texture2D* surface);
    virtual Texture* CreateTexture(ID3D11Texture2D* surface, Size<unsigned long> size, ImageBase* image);
};
}
}

namespace GFx
{
// src: PC_PDB_2019 0x1422e5860
class ImageCreator
{
public:
    virtual ~ImageCreator();

protected:
    unsigned int refCount;
    void* heap;
    Render::TextureManager* pTextureManager;
};
}
}

struct BSTScatterTableDefaultKVStorage;
template <class Key>
struct BSTScatterTableDefaultHashPolicy;
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage = BSTScatterTableDefaultKVStorage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinimumCapacity>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

// src: PC_PDB_2019 0x1422e6240
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);

protected:
    const Entry* FindEntry(const Entry* entries, unsigned int hash, Key key) const
    {
        const Entry* match = 0;
        if (entries)
        {
            const Entry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return match;
    }

    // src: reasoned names for the scatter table state
    unsigned int size;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* endOfChain;
    const Entry* freeEntry;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const Entry* entry = this->FindEntry(entries, hash, key);
        const bool found = entry != 0;
        if (found)
            value.AcquireFrom(entry->value);
        return found;
    }

    void SetAt(const Key& key, const Value& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const unsigned int keyHash = hash;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, keyHash, key, value, previousValue))
            Rehash();
    }

protected:
    Entry* entries;

private:
    void Rehash();
};

template <class Key, class Value>
class BSTDefaultScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >, 8> >
{
};

template <class Key, class Value, template <class, class> class ScatterTable>
class BSTHashMap : public ScatterTable<Key, Value>
{
};

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator
{
public:
    bool AddTexture(BSScaleformExternalTexture& arTexture);

    // src: PC_PDB_2019 0x1422e5ad0
    class TextureEntry
    {
    public:
        TextureEntry() : pTexture(0), pGamebryoTexture(0), refCount(0) {}

        void AcquireFrom(const TextureEntry& other)
        {
            if (other.pTexture)
                other.pTexture->AddRef();
            NiTexture* gamebryoTexture = other.pGamebryoTexture;
            Scaleform::Render::Texture* scaleformTexture = other.pTexture;
            pGamebryoTexture = gamebryoTexture;
            const unsigned int registrationCount = other.refCount;
            pTexture = scaleformTexture;
            refCount = registrationCount;
        }

        // src: reasoned names for the stored textures and registration count
        Scaleform::Render::Texture* pTexture;
        NiTexture* pGamebryoTexture;
        unsigned int refCount;
    };

private:
    // src: reasoned name for the map's entry limit
    size_t textureDataLimit;
    BSTHashMap<unsigned int, TextureEntry, BSTDefaultScatterTable> TextureDataMap;
};

// src: PC_PDB_2019 0x1422e5ad0
bool BSScaleformImageLoader::AddTexture(BSScaleformExternalTexture& arTexture)
{
    bool added = false;
    const char* textureName = arTexture.GetTextureName();
    if (textureName && textureName[0])
    {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, textureName, BSCRC32::ForceLowerCase, 0);

        TextureEntry textureData;
        Scaleform::Render::Texture* texture = 0;
        if (TextureDataMap.GetAt(uicrc, textureData))
        {
            added = true;
            ++textureData.refCount;
            texture = textureData.pTexture;
        }
        else
        {
            unsigned int uitexWidth = 2048;
            unsigned int uitexHeight = 2048;
            ID3D11Texture2D* surface = 0;
            if (arTexture.QGamebryoTexture())
            {
                BSGraphics::Texture* rendererTexture = arTexture.QGamebryoTexture()->rendererTexture;
                if (rendererTexture)
                    surface = DAT_1461e0900.GetScaleformTextureType(rendererTexture);
            }
            else if (arTexture.uiRenderTarget)
            {
                surface = DAT_1461e0900.FUN_141d13990(DAT_14384fd30.FUN_141d33110(arTexture.uiRenderTarget));
                const BSGraphics::DepthStencilTargetProperties& properties =
                    DAT_14384fd30.depthStencilTargets[static_cast<int>(arTexture.uiRenderTarget)];
                uitexWidth = properties.width;
                uitexHeight = properties.height;
            }

            if (surface)
            {
                if (arTexture.QGamebryoTexture())
                    DAT_1461e0900.GetTextureDimensions(arTexture.QGamebryoTexture()->rendererTexture, uitexWidth, uitexHeight);

                Scaleform::Render::Size<unsigned long> size(uitexWidth, uitexHeight);
                Scaleform::Render::Texture* createdTexture = static_cast<Scaleform::Render::D3D1x::TextureManager*>(pTextureManager)->CreateTexture(surface, size, 0);
                if (createdTexture)
                    createdTexture->AddRef();
                texture = createdTexture;
                if (createdTexture)
                    createdTexture->Release();
                if (arTexture.QGamebryoTexture())
                    surface->Release();
                if (texture)
                    texture->AddRef();
            }
            textureData.pTexture = texture;
            textureData.pGamebryoTexture = arTexture.QGamebryoTexture();
            textureData.refCount = 1;
            if (texture)
                texture->Release();
        }

        if (texture)
        {
            TextureDataMap.SetAt(uicrc, textureData);
            if (textureData.pTexture)
                textureData.pTexture->Release();
            added = true;
        }
    }
    return added;
}
}   // namespace f4m_1422e5ad0

// @f4 0x1422e5fb0
namespace f4m_1422e5fb0 {
extern "C" {
void __fastcall FUN_14210ec90(void*);
}

struct RmVal {
    void* valPtr;
    uint8_t valTail[16];
    ~RmVal() {
        if (valPtr) {
            FUN_14210ec90(valPtr);
        }
    }
};
struct RmEntry {
    uint32_t key;
    uint32_t pad04;
    RmVal val;
    RmEntry* next;
    __forceinline void DestroyEntry() {
        next = 0;
        val.~RmVal();
    }
};

struct RmScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    RmEntry* sentinel;

    // src: PC_PDB_2019 0x1422e5fb0
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, void* matchFn);
};

bool RmScatterTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    RmEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1422e5fb0
