// src/f4staging/f4blk_140330000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14033b110
namespace f4m_14033b110 {
// Sets a door form's data to its defaults: no sounds, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;

// src: RTTI (TESObjectDOOR)
class TESObjectDOOR
{
public:
    void FUN_14033b110();

    unsigned char unknown000[0x118];
    BGSSoundDescriptorForm* openSound;
    BGSSoundDescriptorForm* closeSound;
    BGSSoundDescriptorForm* loopSound;
    int8_t flags;
};

void TESObjectDOOR::FUN_14033b110()
{
    openSound = 0;
    closeSound = 0;
    loopSound = 0;
    flags = 0;
}
}   // namespace f4m_14033b110

// @f4 0x14033b250
namespace f4m_14033b250 {
extern void* DAT_142c496c8[];

struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct ScratchChunk
{
    void* data;
};

struct FullNameComponent
{
    void** dispatch;
    const char* name;
};

struct DescriptionComponent
{
    void** dispatch;
    uint64_t descriptionOffset;
    uint64_t descriptionLength;
};

struct ModelComponent
{
    void** dispatch;
    const char* modelPath;
    void* textures;
    void* materials;
    void* alternateTextures;
    uint64_t materialSwap;
    uint64_t colorRemapIndex;
    float colorRemapScale;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct BoundDoor : ObjectForm { char boundData[0x48]; };
struct Destructible { void** dispatch; void* data; void* flags; };
struct DestinationArray : BSTArrayHeapAllocator, BSTArrayBase
{

};

struct Door : BoundDoor, FullNameComponent, ModelComponent, Destructible
{
    char keywordData[0x28];
    uint64_t terminal;
    uint64_t openingState;
    const char* openText;
    const char* closeText;
    uint64_t openSound, closeSound, loopSound;
    unsigned char flags;
    DestinationArray destinations;
    bool FUN_14033b250(PluginFile*);
};
extern __declspec(thread) int32_t DAT_146a8c9c0;
unsigned char FUN_1401312a0(PluginFile*);
void FUN_1401b30b0(void*,PluginFile*);
void FUN_1401410d0(void*,PluginFile*);
void FUN_140139650(Destructible*,PluginFile*);
void FUN_140154520(Door*, PluginFile*);
void FUN_140153d70(Door*, bool);
int32_t FUN_1401316e0(PluginFile*);
bool FUN_140131730(PluginFile*);
bool FUN_1401317f0(PluginFile*, void*, uint32_t);
void FUN_140154230(Door*, PluginFile*);
void FUN_1401600f0(ModelComponent*, PluginFile*);
void FUN_141b0ecc0(ScratchChunk*, uint64_t, uint64_t);
void FUN_141b0ed40(ScratchChunk*);
void FUN_140159870(FullNameComponent*, PluginFile*);
void FUN_140051400(void*, PluginFile*);
void FUN_1401544d0(Door*, PluginFile*);
enum SubrecordType
{
    kMODC = 0x43444f4d,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODS = 0x53444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kDAMC = 0x434d4144,
    kVMAD = 0x44414d56,
    kEDID = 0x44494445,
    kOBND = 0x444e424f,
    kDSTD = 0x44545344,
    kOBTE = 0x4554424f,
    kFULL = 0x4c4c5546,
    kOBML = 0x4c4d424f,
    kANAM = 0x4d414e41,
    kBNAM = 0x4d414e42,
    kCNAM = 0x4d414e43,
    kFNAM = 0x4d414e46,
    kONAM = 0x4d414e4f,
    kSNAM = 0x4d414e53,
    kTNAM = 0x4d414e54,
    kNTRM = 0x4d52544e,
    kPTRN = 0x4e525450,
    kOBLT = 0x544c424f,
    kSTCP = 0x50435453,
    kDEST = 0x54534544,
    kKSIZ = 0x5a49534b
};
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

bool Door::FUN_14033b250(PluginFile* file)
{
    AllocationContext allocation;
    allocation.Enter(98);
    if (FUN_1401312a0(file) != 32) {
        allocation.Leave();
        return false;
    }
    FUN_140154520(this, file);
    FUN_140153d70(this, false);

    int32_t chunk = FUN_1401316e0(file);

    typedef void (*ReadComponent)(Door*, PluginFile*);
    typedef void (*SetEditorID)(Door*, const char*);
    typedef void* (*GetObjectTemplate)(Door*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            FUN_140154230(this, file);
            break;
        case kMODC: {
            float colorRemap = 0.0f;
            FUN_1401317f0(file, &colorRemap, sizeof(colorRemap));
            static_cast<ModelComponent*>(this)->colorRemapScale = colorRemap;
            break;
        }
        case kMODD:
        case kMODL:
        case kMODT:
        case kMOSD:
            FUN_1401600f0(static_cast<ModelComponent*>(this), file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            FUN_141b0ecc0(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            FUN_1401317f0(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            FUN_141b0ed40(&text);
            context.Leave();
            break;
        }
        case kFULL:
            FUN_140159870(static_cast<FullNameComponent*>(this), file);
            break;
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                FUN_140051400(objectTemplate, file);
            break;
        }
        case kMODS: {
            uint32_t materialSwapID = 0;
            FUN_1401317f0(file, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            FUN_1401544d0(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kANAM: {
            uint32_t id = 0;
            FUN_1401317f0(file, &id, sizeof(id));
            closeSound = id;
            break;
        }
        case kBNAM: {
            uint32_t id = 0;
            FUN_1401317f0(file, &id, sizeof(id));
            loopSound = id;
            break;
        }
        case kSNAM: {
            uint32_t id = 0;
            FUN_1401317f0(file, &id, sizeof(id));
            openSound = id;
            break;
        }
        case kNTRM: {
            uint32_t id = 0;
            FUN_1401317f0(file, &id, sizeof(id));
            terminal = id;
            break;
        }

        case kTNAM: {
            uint32_t id = 0;
            FUN_1401317f0(file, &id, sizeof(id));
            uint64_t destination = id;
            DestinationArray& array = destinations;
            uint32_t slot;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
                slot = array.AddUninitialized(allocator, array.capacity, sizeof(destination));
                // Target temporary allocator teardown resets its base dispatch.
                *reinterpret_cast<void***>(&allocator)=DAT_142c496c8;
            }
            new (static_cast<uint64_t*>(array.data) + slot) uint64_t(destination);
            break;
        }
        case kFNAM:
            FUN_1401317f0(file, &flags, sizeof(flags));
            break;
        case kONAM:
            FUN_1401b30b0(&openText, file);
            break;
        case kCNAM:
            FUN_1401b30b0(&closeText, file);
            break;
        case kDAMC:
        case kDSTD:
        case kDEST:
            FUN_140139650(static_cast<Destructible*>(this), file);
            break;
        case kKSIZ:
            FUN_1401410d0(keywordData, file);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }

    allocation.Leave();
    return true;
}
}   // namespace f4m_14033b250
