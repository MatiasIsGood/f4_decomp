// src/f4staging/f4blk_140160000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140161210
namespace f4m_140161210 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// A record header of a plugin file.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown140161210Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown140161210FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile::GetChunkData)
class TESFile {
public:
    bool GetChunkData(char* apData);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown140161210FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown140161210Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

namespace BSResource {
    // A resource's file name, extension and directory hashes.  src: PC_PDB_2019 (BSResource::ID)
    struct ID {
        ID(const ID& other) : file(other.file), ext(other.ext), dir(other.dir) {}

        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}

class ScrapHeap;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140161210Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown140161210Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTArray<T, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
struct Unknown140161210Array {
    void SetAllocSize(uint32_t newSize)
    {
        Unknown140161210Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, allocator.capacity, newSize, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown140161210Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(allocator.data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Reads the model's texture, add-on and material lists from the current chunk into the arrays.
// src: PC_PDB_2019 0x140161210 (LoadModelChildDataChunkIntoArrays_Helper<BSScrapArrayAllocator>, in an anonymous namespace)
void FUN_140161210(Unknown140161210Array<BSResource::ID>& arTextureA, unsigned char& aruiNumTexturesSRGB, Unknown140161210Array<uint32_t>& arAddOnsA, Unknown140161210Array<BSResource::ID>& arMaterialA, TESFile* apFile)
{
    if (apFile) {
        MemoryManager::AutoScrapBuffer tempbuf(apFile->m_actualChunkSize, 8);
        uint32_t* pHeader = static_cast<uint32_t*>(tempbuf.pPtr);
        apFile->GetChunkData(reinterpret_cast<char*>(pHeader));
        uint32_t uiHeaderCount = pHeader[0];
        uint32_t uiNumMaterials = 0;
        uint32_t uiNumTextures = uiHeaderCount > 0 ? pHeader[1] : 0;
        uint32_t uiNumAddOns = uiHeaderCount > 1 ? pHeader[2] : 0;
        aruiNumTexturesSRGB = static_cast<unsigned char>(uiHeaderCount > 2 ? pHeader[3] : 0);
        if (uiHeaderCount > 3) {
            uiNumMaterials = pHeader[4];
        }
        const uint32_t* pData = pHeader + (uiHeaderCount + 1);

        if (uiNumTextures) {
            if (arTextureA.base.size + uiNumTextures > arTextureA.allocator.capacity) {
                arTextureA.SetAllocSize(arTextureA.base.size + uiNumTextures);
            }
            const BSResource::ID* pTextures = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumTextures; ++i) {
                arTextureA.Add(pTextures[i]);
            }
            pData = reinterpret_cast<const uint32_t*>(pTextures + uiNumTextures);
        }
        if (uiNumAddOns) {
            if (arAddOnsA.base.size + uiNumAddOns > arAddOnsA.allocator.capacity) {
                arAddOnsA.SetAllocSize(arAddOnsA.base.size + uiNumAddOns);
            }
            for (uint32_t i = 0; i < uiNumAddOns; ++i) {
                arAddOnsA.Add(pData[i]);
            }
            pData += uiNumAddOns;
        }
        if (uiNumMaterials) {
            if (arMaterialA.base.size + uiNumMaterials > arMaterialA.allocator.capacity) {
                arMaterialA.SetAllocSize(arMaterialA.base.size + uiNumMaterials);
            }
            const BSResource::ID* pMaterials = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumMaterials; ++i) {
                arMaterialA.Add(pMaterials[i]);
            }
        }
    }
}
}   // namespace f4m_140161210

// @f4 0x140161520
namespace f4m_140161520 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// A record header of a plugin file.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown140161520Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown140161520FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile::GetChunkData)
class TESFile {
public:
    bool GetChunkData(char* apData);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown140161520FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown140161520Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

namespace BSResource {
    // A resource's file name, extension and directory hashes.  src: PC_PDB_2019 (BSResource::ID)
    struct ID {
        ID(const ID& other) : file(other.file), ext(other.ext), dir(other.dir) {}

        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140161520Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown140161520Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTArray<T, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
struct Unknown140161520Array {
    void SetAllocSize(uint32_t newSize)
    {
        Unknown140161520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, allocator.capacity, newSize, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown140161520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(allocator.data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads the model's texture, add-on and material lists from the current chunk into the arrays.
// src: PC_PDB_2019 0x140161520 (LoadModelChildDataChunkIntoArrays_Helper<BSTArrayHeapAllocator>, in an anonymous namespace)
void FUN_140161520(Unknown140161520Array<BSResource::ID>& arTextureA, unsigned char& aruiNumTexturesSRGB, Unknown140161520Array<uint32_t>& arAddOnsA, Unknown140161520Array<BSResource::ID>& arMaterialA, TESFile* apFile)
{
    if (apFile) {
        MemoryManager::AutoScrapBuffer tempbuf(apFile->m_actualChunkSize, 8);
        uint32_t* pHeader = static_cast<uint32_t*>(tempbuf.pPtr);
        apFile->GetChunkData(reinterpret_cast<char*>(pHeader));
        uint32_t uiHeaderCount = pHeader[0];
        uint32_t uiNumMaterials = 0;
        uint32_t uiNumTextures = uiHeaderCount > 0 ? pHeader[1] : 0;
        uint32_t uiNumAddOns = uiHeaderCount > 1 ? pHeader[2] : 0;
        aruiNumTexturesSRGB = static_cast<unsigned char>(uiHeaderCount > 2 ? pHeader[3] : 0);
        if (uiHeaderCount > 3) {
            uiNumMaterials = pHeader[4];
        }
        const uint32_t* pData = pHeader + (uiHeaderCount + 1);

        if (uiNumTextures) {
            if (arTextureA.base.size + uiNumTextures > arTextureA.allocator.capacity) {
                arTextureA.SetAllocSize(arTextureA.base.size + uiNumTextures);
            }
            const BSResource::ID* pTextures = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumTextures; ++i) {
                arTextureA.Add(pTextures[i]);
            }
            pData = reinterpret_cast<const uint32_t*>(pTextures + uiNumTextures);
        }
        if (uiNumAddOns) {
            if (arAddOnsA.base.size + uiNumAddOns > arAddOnsA.allocator.capacity) {
                arAddOnsA.SetAllocSize(arAddOnsA.base.size + uiNumAddOns);
            }
            for (uint32_t i = 0; i < uiNumAddOns; ++i) {
                arAddOnsA.Add(pData[i]);
            }
            pData += uiNumAddOns;
        }
        if (uiNumMaterials) {
            if (arMaterialA.base.size + uiNumMaterials > arMaterialA.allocator.capacity) {
                arMaterialA.SetAllocSize(arMaterialA.base.size + uiNumMaterials);
            }
            const BSResource::ID* pMaterials = reinterpret_cast<const BSResource::ID*>(pData);
            for (uint32_t i = 0; i < uiNumMaterials; ++i) {
                arMaterialA.Add(pMaterials[i]);
            }
        }
    }
}
}   // namespace f4m_140161520

// @f4 0x140161d00
namespace f4m_140161d00 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSFixedString {
public:
    // BSFixedString::operator<<(char*)  // src: modding community (Buffout 4 PDB)
    void FUN_141b41e70(char* value);
};

// src: RTTI (class key)
class TESModelTri {
public:
    void SetModel(char* value);

    uint8_t pad00[0x8];
    BSFixedString bSFixedString;
};

// Forwards to the bSFixedString in memory context 98.  src: modding community (Buffout 4 PDB)
void TESModelTri::SetModel(char* value)
{
    MemoryContextScope context(98);
    bSFixedString.FUN_141b41e70(value);
}
}   // namespace f4m_140161d00
