// src/f4staging/f4blk_140280000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14028f7d0
namespace f4m_14028f7d0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// What one kind of region data has in common.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class TESRegionData {
public:
    TESRegionData();
    virtual ~TESRegionData();

    uint64_t unknown08;
};

// The sounds of a region.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class TESRegionDataSound : public TESRegionData {
public:
    TESRegionDataSound();

    ~TESRegionDataSound();
    void* music;
    BSTArray sounds;
};

// src: modding community (Buffout 4 PDB)
TESRegionDataSound::TESRegionDataSound() : music(0)
{
}
}   // namespace f4m_14028f7d0

// @f4 0x14028f880
namespace f4m_14028f880 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BGSMusicType;
class TESRegionSound;

class TESRegionData
{
public:
    TESRegionData(const TESRegionData& arData);
    virtual ~TESRegionData();
    virtual void InitData();
    virtual void ClearData();
    virtual int GetType() const;

    bool bOverride;
    bool bIgnore;
    unsigned char cPriority;
};

class TESRegionDataSound : public TESRegionData
{
public:
    TESRegionDataSound(const TESRegionData& arData);
    virtual ~TESRegionDataSound();

    void SetMusicType(BGSMusicType* apMusicType)
    {
        if (apMusicType != pMusicType)
            pMusicType = apMusicType;
    }

    BGSMusicType* pMusicType;
    BSTArray<TESRegionSound*> SoundsA;
};

// src: PC_PDB_2019 0x14028f880
TESRegionDataSound::TESRegionDataSound(const TESRegionData& arData) : TESRegionData(arData)
{
    if (arData.GetType() == 7)
        SetMusicType(static_cast<const TESRegionDataSound&>(arData).pMusicType);
}
}   // namespace f4m_14028f880

// @f4 0x14028f8f0
namespace f4m_14028f8f0 {
// src: PC_PDB_2019 0x14028f8f0
// TESRegionDataSound::~TESRegionDataSound() (Shared/Regions/TESRegionDataSound.cpp): clears the sound list, frees it,
// then the TESRegionData part.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class BGSMusicType;
class TESRegionSound;

// src: PC_PDB_2019 (TESRegionData, reduced; its destructor is out of line)
class TESRegionData
{
public:
    virtual ~TESRegionData();

    char unk08[0x10 - 0x08];
};

// src: PC_PDB_2019 (TESRegionDataSound)
class TESRegionDataSound : public TESRegionData
{
public:
    virtual ~TESRegionDataSound();

    void ClearSoundList();

    BGSMusicType* pMusicType;                                   // 10
    BSTArray<TESRegionSound*, BSTArrayHeapAllocator> SoundsA;   // 18
};

TESRegionDataSound::~TESRegionDataSound()
{
    ClearSoundList();
}
}   // namespace f4m_14028f8f0

// @f4 0x14028fdc0
namespace f4m_14028fdc0 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

class BGSSoundDescriptorForm;

// One sound of a region's sound data.  src: PC_PDB_2019 TESRegionSound
struct TESRegionSound {
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    BGSSoundDescriptorForm* pSound;
    uint32_t uiFlags;
    float fChance;
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile), PC_PDB_2019 (m_actualChunkSize)
class TESFile {
public:
    template <class T>
    bool GetChunkDataStructArrayStream(T* apData, uint32_t auiCount);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint32_t m_actualChunkSize;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14028fdc0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown14028fdc0Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTArray<TESRegionSound*>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown14028fdc0Array {
    void SetAllocSize(uint32_t newSize)
    {
        Unknown14028fdc0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, allocator.capacity, newSize, sizeof(TESRegionSound*));
    }

    void Add(TESRegionSound* const& item)
    {
        Unknown14028fdc0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESRegionSound*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            TESRegionSound** slot = static_cast<TESRegionSound**>(allocator.data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads the region's sounds from the current chunk and adds a copy of each to arSoundsA.
// src: PC_PDB_2019 0x14028fdc0 (LoadRegionSoundArray, in an anonymous namespace)
void FUN_14028fdc0(Unknown14028fdc0Array& arSoundsA, TESFile* apFile)
{
    uint32_t uiCount = apFile->m_actualChunkSize / 12;
    if (uiCount) {
        MemoryManager::AutoScrapBuffer buffer(uiCount * sizeof(TESRegionSound), 8);
        TESRegionSound* pSounds = static_cast<TESRegionSound*>(buffer.pPtr);
        apFile->GetChunkDataStructArrayStream(pSounds, uiCount);
        arSoundsA.SetAllocSize(arSoundsA.base.size + uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            TESRegionSound* pSound = new TESRegionSound(pSounds[i]);
            arSoundsA.Add(pSound);
        }
    }
}
}   // namespace f4m_14028fdc0
