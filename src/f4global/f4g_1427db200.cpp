#include "BSFixedString.h"
#include "NiPointer_NiTexture.h"
#include "NiRefObject.h"
namespace BSGraphics {
class Texture;
}
class NiTexture : public NiRefObject {
  public:
    static NiTexture *CreateEmpty(const BSFixedString &, bool, bool);
    char textureState[0x28];
    BSGraphics::Texture *pRendererTexture;
};
typedef NiPointer<NiTexture> TexturePtr;
static inline void Assign(TexturePtr &dest, NiTexture *texture) {
    NiTexture *old = dest.m_pObject;
    if (old != texture) {
        if (texture)
            texture->IncRefCount();
        dest.m_pObject = texture;
        if (old)
            old->DecRefCount();
    }
}

static inline void Assign(TexturePtr &dest, const TexturePtr &src) {
    NiTexture *old = dest.m_pObject;
    if (old != src.m_pObject) {
        if (src.m_pObject)
            src.m_pObject->IncRefCount();
        dest.m_pObject = src.m_pObject;
        if (old)
            old->DecRefCount();
    }
}

struct OwnedTexture : TexturePtr {
    OwnedTexture() { m_pObject = 0; }
    OwnedTexture(const TexturePtr &src) {
        NiTexture *texture = src.m_pObject;
        if (texture)
            texture->IncRefCount();
        m_pObject = texture;
    }
    ~OwnedTexture() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};
namespace BSResource {
enum ErrorCode {};
}

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
namespace BSTextureDB {
struct NameContext {
    char buffer[264];
    const char *name;
    NameContext(const char *);
    ~NameContext();
};
} // namespace BSTextureDB
namespace BSResource {
struct ID {
    unsigned directory, file, extension;
    ID(const char *);
};
} // namespace BSResource
struct TextureEntry {
    BSResource::ID id;
    volatile unsigned state;
    char entryState[16];
    TexturePtr texture;
    __forceinline bool loading() const {
        unsigned s = state & 0x70000000;
        return s == 0x10000000 || s == 0x20000000;
    }
    __forceinline bool ready() const {
        unsigned s = state & 0x70000000;
        return s == 0x30000000 || s == 0x40000000;
    }
};
// The cache and its queues pass their entry directly to these routines.
extern void FUN_140cb9e00(const TextureEntry &);
extern TextureEntry *FUN_140cb2a20(void *, const BSResource::ID &, void (&)(const TextureEntry &));
extern BSResource::ErrorCode FUN_141b6e170(TextureEntry *);
// The demand decision is compared as a 32-bit action code.
extern int FUN_141b6e290(TextureEntry *);
extern void FUN_141b6dca0(TextureEntry *);
extern bool FUN_141b6e100(TextureEntry *);
extern void FUN_1400f06c0(void *, TextureEntry *);
struct CreateTexture {
    BSResource::ErrorCode &ec;
    const BSFixedString &filename;
    const BSResource::ID &id;
};
namespace BSResource {
class Stream {
  public:
    virtual ~Stream();
    unsigned fileSize;
    long flags;
};
}
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    typedef BSResource::Stream Stream;
    Stream *ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        if (ptr) {
            Stream *stream = ptr;
            long previous, next, flags = stream->flags;
            do {
                previous = flags;
                next = flags - 0x1000;
                flags = _InterlockedCompareExchange(&stream->flags, next, previous);
            } while (flags != previous);
            if (!(next & 0xfffff000))
                delete stream;
        }
    }
};
namespace BSResource {
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamHandle;
}
extern BSResource::ErrorCode FUN_141b7d440(const char *, BSResource::StreamHandle &, bool, void *);
class BSResourceNiBinaryStream {
  public:
    BSResourceNiBinaryStream(const BSResource::StreamHandle &, bool, bool);
    virtual ~BSResourceNiBinaryStream();
    char streamState[0x28];
};
namespace BSGraphics {
class Renderer {
  public:
    Texture *Create3DTextureFrom2D(BSResourceNiBinaryStream &);
    void IncRef(Texture *);
};
extern Renderer gRenderer;
}
extern BSGraphics::Texture *DAT_146542018;
// The closure passes the three captured references through its first argument.
// @f4-second-body 0x1427e16d0
void FUN_1427e16d0(CreateTexture *create, TexturePtr &arspTexture) {
    Assign(arspTexture, NiTexture::CreateEmpty(create->filename, false, false));
    BSResource::StreamHandle spstream;
    create->ec = FUN_141b7d440(create->filename.QString(), spstream, false, 0);
    if (!create->ec) {
        BSResourceNiBinaryStream stream(spstream, false, false);
        NiTexture *texture = arspTexture.m_pObject;
        texture->pRendererTexture = BSGraphics::gRenderer.Create3DTextureFrom2D(stream);
    }
    if (!arspTexture.m_pObject->pRendererTexture) {
        BSGraphics::gRenderer.IncRef(DAT_146542018);
        arspTexture.m_pObject->pRendererTexture = DAT_146542018;
    }
}
struct TextureDB {
    char header[0x180];
    char cache[0x22700 - 0x180];
    struct Queue {
        size_t lock;
        TextureEntry *head;
        TextureEntry **tail;
    };
    struct ReleaseQueueSet {
        Queue Buckets[64];
        volatile unsigned uiStep;
        void Push(TextureEntry *entry, unsigned delay) {
            delay += uiStep;
            delay &= 63;
            FUN_1400f06c0(&Buckets[delay], entry);
        }
    } ReleaseQueueData;
};
extern TextureDB *DAT_1458d0800;
struct TextureHandle {
    TextureEntry *entry;
    TextureHandle() : entry(0) {}
    __forceinline bool loading() const { return entry && entry->loading(); }
    __forceinline bool ready() const { return entry && entry->ready(); }
    ~TextureHandle() {
        if (!entry)
            return;
        TextureDB *db = DAT_1458d0800;
        if (FUN_141b6e100(entry))
            db->ReleaseQueueData.Push(entry, 63);
    }
};
class ImageSpaceManager {
  public:
    static BSResource::ErrorCode GetOrCreateLUTDataTexture(TexturePtr &, const BSFixedString &);
};
// src: PC_PDB_2019 0x1427db200
BSResource::ErrorCode ImageSpaceManager::GetOrCreateLUTDataTexture(TexturePtr &arspOutTexture,
                                                                   const BSFixedString &arFilename) {
    BSResource::ErrorCode ec;
    BSTextureDB::NameContext ctx(arFilename.QString());
    BSResource::ID id(ctx.name);
    TextureHandle handle;
    int result = 8;
    TextureEntry *entry = FUN_140cb2a20(DAT_1458d0800->cache, id, FUN_140cb9e00);
    if (entry) {
        result = FUN_141b6e170(entry);
        handle.entry = entry;
    }
    ec = BSResource::ErrorCode(result);
    if (result == 1) {
        CreateTexture create = {ec, arFilename, id};
        if (handle.entry && FUN_141b6e290(handle.entry) == 1) {
            OwnedTexture texture;
            FUN_1427e16d0(&create, texture);
            Assign(handle.entry->texture, texture);
            FUN_141b6dca0(handle.entry);
        }
        Assign(arspOutTexture, handle.entry->texture.m_pObject);
    } else if (result == 6) {
        unsigned spins = 0;
        do {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else
                Sleep(1);
        } while (handle.loading());
        Assign(arspOutTexture, handle.ready() ? OwnedTexture(handle.entry->texture) : OwnedTexture());
    } else if (result == 0) {
        Assign(arspOutTexture, handle.entry->texture.m_pObject);
    }
    return ec;
}
