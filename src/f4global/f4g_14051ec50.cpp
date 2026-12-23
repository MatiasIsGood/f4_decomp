#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"

#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
class BSSystemFile;
class ModelLoader;
class NiBinaryStream;
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
extern int BSsprintf(char * apDest, unsigned __int64 auiSize, char const * apFormat, ...);
extern void FUN_1400e3b60(ModelLoader *self, class NiBinaryStream * apFile, unsigned int auiMinReferences);
extern unsigned __int64 FUN_141b3f290(NiBinaryStream *self, char const * pBuffer);
extern void FUN_14053fa00(void *self, void * aFunctor);
extern int FUN_141b47920(BSSystemFile const *self, void const * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiWrite);
extern bool FUN_141c973c0(char const * apNameText, void * arResult);
extern void FUN_141d0f4d0(void *self, void * apTexture, unsigned int & arWidth, unsigned int & arHeight);
extern int FUN_141d0f620(void *self, void * apTexture);
extern bool FUN_141b6e100(void * apEntry);
extern void FUN_1400f06c0(void *self, void * apEntry);

struct MemoryManagerFile {
    void *streamState[2];
    MemoryManagerFile(const char *);
    virtual ~MemoryManagerFile();
};
// The call passes the output file and a false flag after the memory manager.
extern unsigned FUN_141b0e8e0(MemoryManager *, MemoryManagerFile *, bool);
extern ModelLoader *DAT_1458cee90;

class BSSystemFile {
public:
    enum AccessMode { Write = 1 };
    enum OpenMode { CreateAlways = 2 };
    unsigned flags;
    void *handle;
    BSSystemFile(const char *, AccessMode, OpenMode, bool, size_t, bool);
    ~BSSystemFile();
};

extern void FUN_141b3f1a0(NiBinaryStream *);
class NiBinaryStream {
public:
    ~NiBinaryStream() { FUN_141b3f1a0(this); }
    const void *vft;
    size_t m_uiAbsoluteCurrentPos;
};
extern void FUN_141b3f180(NiBinaryStream *);
extern const void *DAT_142c9c448[];
class OutputStreamBase : public NiBinaryStream {
public:
    OutputStreamBase() { FUN_141b3f180(this); vft = DAT_142c9c448; }
};
class OutputInfoStream : public OutputStreamBase {
public:
    char buffer[512];
    BSSystemFile file;
    unsigned used;
    OutputInfoStream(const char *name)
      : file(name, BSSystemFile::Write, BSSystemFile::CreateAlways, false, 0, false), used(0) {}
    ~OutputInfoStream() {
        vft = DAT_142c9c448;
        if (used) {
            size_t written = 0;
            unsigned err = FUN_141b47920(&file, buffer, used, written);
            file.flags = (file.flags & 0x80000000) | err;
            used = 0;
        }
    }
};
struct FaceReadGuard {
    BSReadWriteLock *lock;
    FaceReadGuard(BSReadWriteLock *p) : lock(p) { lock->LockForRead(); }
    ~FaceReadGuard() { if (lock) lock->UnlockRead(); }
};
struct FaceModelMap {
    char faceData[0x34b8];
    char models[0x28];
    BSReadWriteLock lock;
};
extern FaceModelMap *DAT_1458d0880;
struct OutputFaceGenModelsToFile {
    char line[520];
    NiBinaryStream *stream;
};
struct NiRTTI {
    const char *name;
    const NiRTTI *base;
};
class NiTexture : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const;
    BSFixedString m_kName;
    unsigned uiFlags;
    NiTexture *m_pkPrev, *m_pkNext;
    void *spStream, *pRendererTexture;
    bool isSource() const;
};
extern NiTexture *DAT_145c08f60;
extern NiRTTI DAT_145c08f78;
inline bool NiTexture::isSource() const {
    for (const NiRTTI *r = GetRTTI(); r; r = r->base)
        if (r == &DAT_145c08f78) return true;
    return false;
}
struct TextureRef : NiPointer<NiTexture> {
    void set(const TextureRef& source) {
        NiTexture *old = m_pObject;
        NiTexture *value = source.m_pObject;
        assign(old, value);
    }
    void assign(NiTexture *old, NiTexture *value) {
        if (old != value) {
            if (value) value->IncRefCount();
            m_pObject = value;
            if (old) old->DecRefCount();
        }
    }
    void set(NiTexture *value) { assign(m_pObject, value); }
    ~TextureRef() {
        NiTexture *old = m_pObject;
        if (old) old->DecRefCount();
    }
};
struct TextureEntry { unsigned id[3], ctrl; };
struct TextureDatabase {
    char cache[0x22700];
    struct ReleaseQueue {
        unsigned __int64 lock;
        TextureEntry *head, **tail;
    };
    struct EntryBucketQueue {
        ReleaseQueue buckets[64];
        volatile unsigned uiStep;
        void Push(TextureEntry *pEntry, unsigned delay) {
            delay += uiStep;
            FUN_1400f06c0(&buckets[delay & 63], pEntry);
        }
    } releaseQueue;
};
extern TextureDatabase *DAT_1458d0800;
extern char DAT_1461e0900[];
struct TextureHandle {
    TextureEntry *entry;
    TextureHandle() : entry(0) {}
    ~TextureHandle() {
        TextureEntry *released = entry;
        if (released) {
            TextureDatabase *db = DAT_1458d0800;
            if (FUN_141b6e100(released))
                db->releaseQueue.Push(released, 63);
        }
    }
};
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned &,
        TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, ...);
    static bool OutputMemStats(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *,
        TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned &);
};

// src: PC_PDB_2019 0x14051ec50
bool Script::OutputMemStats(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset) {
    char buf[512] = "", input[260] = "";
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, buf);
    strcpy_s(input, sizeof(input), buf);
    BSsprintf(buf, sizeof(buf), "MemStats%s.mhd", input);
    MemoryManagerFile outfile(buf);
    FUN_141b0e8e0(&MemoryManager::Instance(), &outfile, false);
    BSsprintf(buf, sizeof(buf), "ModelDump%s.txt", input);
    {
        OutputInfoStream file(buf);
        FUN_1400e3b60(DAT_1458cee90, &file, 0);
        OutputFaceGenModelsToFile fileFunctor;
        fileFunctor.stream = &file;
        FUN_141b3f290(&file, "BSFaceGenModelMap contents\n");
        FaceModelMap *map = DAT_1458d0880;
        FaceReadGuard guard(&map->lock);
        FUN_14053fa00(map->models, &fileFunctor);
    }
    TextureRef pLargestTex[1024];
    memset(pLargestTex, 0, sizeof(pLargestTex));
    for (NiTexture *ptemp = DAT_145c08f60; ptemp; ptemp = ptemp->m_pkNext) {
        int insert = -1;
        int i = 0;
        do {
            if (insert != -1) break;
            if (!pLargestTex[i].m_pObject) insert = i;
        } while (++i < 1024);
        if (insert != -1) {
            for (int j = 1023; j > insert; --j) pLargestTex[j].set(pLargestTex[j-1]);
            pLargestTex[insert].set(ptemp);
        }
    }
    BSsprintf(buf, sizeof(buf), "TextureDump%s.txt", input);
    OutputInfoStream file(buf);
    int i = 0;
    for (TextureRef *slot = pLargestTex; i < 1024; ++i, ++slot) {
        NiTexture *tex = slot->m_pObject;
        if (!tex) continue;
        bool rendered = false;
        char filename[260];
        if (!tex->isSource()) {
            rendered = true;
            const char *ptextext = tex->m_kName.QString();
            if (ptextext && *ptextext) BSsprintf(filename, sizeof(filename), "RENDERED_TEXTURE (%s)", ptextext);
            else BSsprintf(filename, sizeof(filename), "RENDERED_TEXTURE (none)");
        } else {
            const char *ptextext = tex->m_kName.QString();
            if (!ptextext || !*ptextext) ptextext = tex->m_kName.QString();
            if (ptextext && *ptextext) strcpy_s(filename, sizeof(filename), ptextext);
            else strcpy_s(filename, sizeof(filename), "UNNAMED SOURCE TEXTURE");
        }
        _strlwr_s(filename, sizeof(filename));
        const char *category = "SYSTEM";
        if (!rendered) {
            if (strstr(filename,"\\armor\\") || strstr(filename,"\\actors\\") || strstr(filename,"\\pipboy3000\\") ||
                strstr(filename,"\\weapons\\") || strstr(filename,"\\decals\\") || strstr(filename,"\\projectiles\\")) category = "ACTOR";
            else if (strstr(filename,"\\fonts\\") || strstr(filename,"\\interface\\")) category = "MENUS";
            else if (strstr(filename,"\\effects\\") || strstr(filename,"\\gore\\")) category = "EFFECTS";
            else if (strstr(filename,"\\sky\\")) category = "SKY";
            else if (strstr(filename,"\\lod\\")) category = "LOD";
            else category = !strstr(filename,"\\water\\") ? "MISCREF" : "WATER";
        }
        const char *type = tex->GetRTTI()->name;
        TextureHandle texHandle;
        bool cached = false;
        unsigned handleCount = 0;
        if (tex->m_kName.QString()) {
            cached = FUN_141c973c0(tex->m_kName.QString(), &texHandle);
            if (cached) handleCount = texHandle.entry->ctrl & 0x7ffffff;
        }
        unsigned uiheight = 0, uiwidth = 0;
        FUN_141d0f4d0(DAT_1461e0900, tex->pRendererTexture, uiwidth, uiheight);
        unsigned textureBytes = 0;
        char line[512];
        BSsprintf(line, sizeof(line), "%d:\t%s\t%s\t%ux%u\t%u\t%i\trefcount %u\t%s\t%s\tIn DB: %d\tHandle Count %u\r\n",
            i + 1, category, filename, uiwidth, uiheight, textureBytes,
            FUN_141d0f620(DAT_1461e0900, tex->pRendererTexture),
            tex->GetRefCount() - 1, "?", type, cached, handleCount);
        FUN_141b3f290(&file, line);
    }
    return true;
}
