#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"

class NiTexture : public NiRefObject
{
};

class TexturePointer : public NiPointer<NiTexture>
{
  public:
    TexturePointer(const TexturePointer& rhs)
    {
        m_pObject = rhs.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    void Release(NiTexture* p)
    {
        if (p)
            p->DecRefCount();
    }
    ~TexturePointer() { Release(m_pObject); }
    TexturePointer& operator=(const TexturePointer& rhs)
    {
        NiTexture* old = m_pObject;
        NiTexture* pObject = rhs.m_pObject;
        if (old != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            Release(old);
        }
        return *this;
    }
};

namespace BSResource
{
enum ErrorCode
{
    RC_NOT_EXIST = 1,
    RC_INVALID = 8
};
struct ID
{
    unsigned file, ext, dir;
    ID(const char* apPath);
};
struct EntryBase
{
    ID id;
    unsigned ctrl;
    char links[16];
};
struct TextureEntry : EntryBase
{
    TexturePointer data;
};
struct ReleaseQueue
{
    size_t lock;
    TextureEntry *head, **tail;
};
extern void FUN_1400f06c0(ReleaseQueue* self, TextureEntry* apEntry);
struct EntryBucketQueue
{
    ReleaseQueue buckets[64];
    volatile unsigned step;
    void enqueue(TextureEntry* entry, unsigned bucket) { FUN_1400f06c0(&buckets[bucket % 64], entry); }
    void release(TextureEntry* entry) { enqueue(entry, step + 63); }
};
struct TextureDB
{
    char state[0x180];
    char cache[0x22700 - 0x180];
    EntryBucketQueue releaseQueue;
};
struct TextureHandle
{
    TextureEntry* entry;
    TextureHandle() : entry(0) {}
    ~TextureHandle();
    bool operator==(const TextureHandle& rhs) const { return entry == rhs.entry; }
    TexturePointer GetData() const { return entry->data; }
};
} // namespace BSResource
using namespace BSResource;

extern TextureDB* DAT_1458d0800;
extern const char* DAT_143788cd0[][4];
extern void FUN_140cb9e00(const TextureEntry&);
extern TextureEntry* FUN_140cb2a20(void* self, const ID& arID, void (&arFunctor)(const TextureEntry&));
extern TextureHandle& FUN_140125320(TextureHandle* self, TextureEntry* apRhs);
namespace BSResource
{
struct EntryDBBaseUtil
{
    static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
}

inline TextureHandle::~TextureHandle()
{
    if (entry)
    {
        TextureDB* db = DAT_1458d0800;
        if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            db->releaseQueue.release(entry);
    }
}
enum SEX
{
    MALE,
    FEMALE
};
// The call reads the target NPC directly and returns its sex as an enum.
class TESNPC
{
  public:
    SEX GetSex();
};

struct TextureArrayArgs
{
    unsigned uiIndex;
    SEX eSex;
};
extern void FUN_140cb3ce0(TextureDB*, TextureHandle*, const TextureArrayArgs&);

static __forceinline ErrorCode RequestTexture(TextureDB* db, TextureHandle& handle, const ID& id)
{
    ErrorCode result = RC_INVALID;
    TextureEntry* entry = FUN_140cb2a20(db->cache, id, FUN_140cb9e00);
    if (entry)
    {
        if (handle.entry == entry)
            FUN_140125320(&handle, 0);
        result = EntryDBBaseUtil::RequestUserCreateAction(entry);
    }
    TextureEntry* old = handle.entry;
    if (entry != old)
    {
        handle.entry = entry;
        if (old)
        {
            TextureDB* rdb = DAT_1458d0800;
            if (EntryDBBaseUtil::ReleaseEntryAction(old))
                rdb->releaseQueue.release(old);
        }
    }
    return result;
}

namespace BSFaceGenUtils
{
struct FaceGenData
{
    unsigned uiRefCount;
    TexturePointer spTextureArrays[4];
};
}

class Actor;
class BGSChargenUtils
{
  public:
    char eventSource[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    char pad[0x520 - 0x68];
    TextureHandle CharacterCustomizationTextureArraysHandles[4];
    BSFaceGenUtils::FaceGenData* spCustomizationData;

  private:
    void GenerateCharacterCustomizationTextureArrays();
};

// src: PC_PDB_2019 0x140cb0f60
void BGSChargenUtils::GenerateCharacterCustomizationTextureArrays()
{
    SEX eSex = pTargetNPC->GetSex();
    for (unsigned i = 0; i < 4; ++i)
    {
        TextureHandle& handle = CharacterCustomizationTextureArraysHandles[i];
        if (handle == TextureHandle())
        {
            TextureDB* db = DAT_1458d0800;
            ErrorCode result = RequestTexture(db, handle, ID(DAT_143788cd0[eSex][i]));
            if (result == RC_NOT_EXIST)
            {
                TextureArrayArgs args = {i, eSex};
                FUN_140cb3ce0(DAT_1458d0800, &CharacterCustomizationTextureArraysHandles[i], args);
            }
        }
        TexturePointer spTexture = handle.GetData();
        spCustomizationData->spTextureArrays[i] = spTexture;
    }
}
