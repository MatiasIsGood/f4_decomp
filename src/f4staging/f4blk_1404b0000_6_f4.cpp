// src/f4staging/f4blk_1404b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1404b60f0
namespace f4m_1404b60f0 {
// The destructor of ConcreteFormFactory<BGSMessage, 108>: clears the factory slot of form type 108 (0x6c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404b60f0 {
public:
    virtual ~FormFactoryBase_1404b60f0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSMessage;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404b60f0 {
public:
    void FUN_1404b60f0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1404b60f0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMessage, 108>::FUN_1404b60f0();
}   // namespace f4m_1404b60f0

// @f4 0x1404b69c0
namespace f4m_1404b69c0 {

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_DNAM = 0x4d414e44,
    CHUNK_SNAM = 0x4d414e53,
    CHUNK_FLTV = 0x56544c46
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile), PC_PDB_2019 (m_actualChunkSize)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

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
    uint32_t unk2b0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// A scrap-heap block freed when it goes out of scope.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404b69c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BSIMusicTrack;

// A BSTArray<BSIMusicTrack*>.
struct Unknown1404b69c0Array {
    void Add(BSIMusicTrack* const& item)
    {
        Unknown1404b69c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSIMusicTrack*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<BSIMusicTrack**>(allocator.data) + index) BSIMusicTrack*(item);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESCondition;

// src: PC_PDB_2019 BSIMusicTrack
class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();

    uint32_t eTrackStatus;
};

// src: PC_PDB_2019 BGSMusicTrack
class BGSMusicTrack : public BSIMusicTrack {
public:
    bool IsConditionChunk(CHUNK_ID aeChunk);
    void LoadConditions(TESFile* apFile);

    TESCondition* pConditions;
};

// src: PC_PDB_2019 0x1404b69c0
class BGSMusicPaletteTrack : public BGSMusicTrack {
public:
    virtual void Load(TESFile* apFile);

    Unknown1404b69c0Array pLayersA[3];
    uint32_t pPlayingIndexA[3];
    float fDuration;
    float fFadeOutTime;
    uint64_t uiPlayTime;
    uint64_t uiPauseTime;
};

// Reads the track's layers (form ids, a zero starting the next layer), duration and fade-out time.
// src: PC_PDB_2019 0x1404b69c0
void BGSMusicPaletteTrack::Load(TESFile* apFile)
{
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        if (IsConditionChunk(eChunk)) {
            LoadConditions(apFile);
        } else {
            switch (eChunk) {
            case CHUNK_SNAM: {
                uint32_t uiLayer = 0;
                uint32_t uiSize = apFile->m_actualChunkSize;
                uint32_t uiCount = uiSize >> 2;
                MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
                uint32_t* pIDs = static_cast<uint32_t*>(buffer.pPtr);
                apFile->GetChunkData(pIDs, uiCount * 4);
                for (uint32_t i = 0; i < uiCount; ++i) {
                    if (pIDs[i] == 0) {
                        ++uiLayer;
                    } else {
                        pLayersA[uiLayer].Add(reinterpret_cast<BSIMusicTrack*>(static_cast<uintptr_t>(pIDs[i])));
                    }
                }
                break;
            }
            case CHUNK_DNAM:
                apFile->GetChunkData(&fFadeOutTime, 4);
                break;
            case CHUNK_FLTV:
                apFile->GetChunkData(&fDuration, 4);
                break;
            }
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
}
}   // namespace f4m_1404b69c0
