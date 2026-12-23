// src/f4staging/f4blk_140680000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14068aa60
namespace f4m_14068aa60 {
template <class T> class NiPointer {
public:
    T* ptr;
};
class NiTexture;
namespace BSTextureArray {
class StaticTexture {
public:
    bool PollLoadSlices() const;
};
}
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
struct FileID { uint32_t file, ext; };
struct ID : FileID { uint32_t dir; };
struct EntryBase {
    ID id;
    volatile long control;
    enum State { kQueued = 0x10000000, kLoading = 0x20000000 };
    State GetState() const { return static_cast<State>(control & 0x70000000); }
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class T, class Args> class Entry : public EntryBase {};
template <class E, class DB> class RHandleType {
public:
    E* entry;
    bool IsLoading() const
    {
        bool pending = false;
        if (entry) {
            const EntryBase::State state = entry->GetState();
            pending = state == EntryBase::kQueued || state == EntryBase::kLoading;
        }
        return pending;
    }
};
}
namespace BSFaceGenUtils {
typedef BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> > TextureTraits;
typedef BSResource::Entry<NiPointer<NiTexture>, TextureTraits::CArgs> TextureEntry;
class FaceGenData {
public:
    unsigned refCount;
    NiPointer<BSTextureArray::StaticTexture> textures[4];
    BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > texture;
};

// src: PC_PDB_2019 0x14068aa60
bool PollFaceCustomizationLoads(const FaceGenData& data)
{
    bool ready = !data.texture.IsLoading();
    for (unsigned i = 0; i < 4 && ready; ++i) {
        if (data.textures[i].ptr)
            ready &= data.textures[i].ptr->PollLoadSlices();
    }
    return ready;
}
}
}   // namespace f4m_14068aa60

// @f4 0x14068ad20
namespace f4m_14068ad20 {
extern char DAT_142c4bb83;
extern char DAT_142c4e2f8;
extern char DAT_142c5bf38;

int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);

// Generic: copy a path, cut it at its last dot, and format the result with a fixed suffix into the caller's buffer.
char* FUN_14068ad20(char* buffer, const char* path)
{
    char* result = 0;
    if (path != 0)
    {
        char scratch[0x104];
        strcpy_s(scratch, 0x104, path);
        char* dot = strrchr(scratch, '.');
        if (dot != 0)
        {
            *dot = 0;
            FUN_1400431d0(buffer, 0x104, &DAT_142c4e2f8, scratch, &DAT_142c4bb83, &DAT_142c5bf38);
            result = buffer;
        }
    }
    return result;
}
}   // namespace f4m_14068ad20

// @f4 0x14068ae40
namespace f4m_14068ae40 {
int FormatTextBuffer(char* apBuffer, unsigned long long auiSize, const char* apFormat, ...);
extern const char DAT_142c4bb83[];
struct BSFaceGenUtils { static const char* GetAsDDSFile(char* apDest, const char* apModel); };
// src: PC_PDB_2019 0x14068ae40
const char* BSFaceGenUtils::GetAsDDSFile(char* apDest, const char* apModel)
{
    const char* pResult = 0;
    if (apModel)
    {
        char acBuffer[0x104];
        strcpy_s(acBuffer, 0x104, apModel);
        char* pDot = strrchr(acBuffer, '.');
        if (pDot)
        {
            *pDot = 0;
            FormatTextBuffer(apDest, 0x104, "%s%s%s", acBuffer, DAT_142c4bb83, ".dds");
            pResult = apDest;
        }
    }
    return pResult;
}
}   // namespace f4m_14068ae40

// @f4 0x14068aed0
namespace f4m_14068aed0 {
extern "C" {
extern char DAT_142c4bb83[];
extern void* DAT_1458cd0a0;
}

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// A compact key derived from a model path: the file-name hash, the four-character
// extension tag and the directory hash, in that order.
struct PathKey {
    uint32_t fileNameHash;
    uint32_t extensionTag;
    uint32_t directoryHash;
};

extern "C" {
bool FUN_141b6f1e0(PathKey* key, const char* path);
bool FUN_141b6d300(void* registry, PathKey* key);
}

// Registers a model path with the archive service.  A path carrying an extension is
// rewritten to end in ".nif" before the key is built and looked up.
bool FUN_14068aed0(const char* source, bool useExtension)
{
    if (source) {
        PathKey key = {0, 0, 0};
        const char* path = nullptr;
        if (useExtension) {
            char buffer[260];
            char formatted[260];
            strcpy_s(buffer, sizeof(buffer), source);
            char* dot = strrchr(buffer, '.');
            if (dot) {
                *dot = '\0';
                FormatTextBuffer(formatted, sizeof(formatted), "%s%s%s", buffer, DAT_142c4bb83, ".nif");
                path = formatted;
            }
            FUN_141b6f1e0(&key, path);
            return FUN_141b6d300(DAT_1458cd0a0, &key);
        }
        bool registrationSkipped = true;
        return registrationSkipped;
    }
    return true;
}
}   // namespace f4m_14068aed0
