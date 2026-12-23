// src/f4staging/f4blk_140520000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x140523c40
namespace f4m_140523c40 {
class BSFixedString {
public:
  const char *data;
};
extern const char *FUN_141b41fe0(const BSFixedString *);

struct NiRTTI {
  const char *name;
  const NiRTTI *base;
};
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *value = other.ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
struct GraphicsTexture {
  char pad[0x3d];
  unsigned char levels;
};
class NiTexture : public NiObject {
public:
  BSFixedString name;
  char pad[0x10];
  NiTexture *next;
  char pad2[0x8];
  GraphicsTexture *rendererData;
};
extern const char *FUN_141ba5350(const NiTexture *);
extern NiTexture *DAT_145c08f60;
extern NiRTTI DAT_145c08f78;
extern char DAT_1461e0900;
extern void FUN_141d0f4d0(void *, void *, unsigned &, unsigned &);

class TESObjectCELL;
class TESForm;
struct FormMethods {
  void *formOperations[58];
  const char *(*GetFormEditorID)(const TESForm *);
};
class TESForm {
public:
  FormMethods *methods;
};
class TESWorldSpace : public TESForm {};
class TES {
public:
  char pad[0x48];
  int gridX;
  int gridY;
  char pad2[0x8];
  TESForm *interiorCell;
};
extern TES *DAT_145aa4288;
extern TESWorldSpace *FUN_1400f7a80(const TES *);

struct ScrapHeap;
struct MemoryManager {
  void FUN_141b0f450(unsigned *);
  ScrapHeap *FUN_141b0e470();
};
struct ScrapHeap {
  void *FUN_141b13f70(unsigned __int64, unsigned __int64);
  void FUN_141b14580(void *);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
static ScrapHeap *currentHeap() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  return DAT_1438cc980.FUN_141b0e470();
}
struct ScrapString {
  char *data;
  ScrapString() {
    data = static_cast<char *>(currentHeap()->FUN_141b13f70(512, 8));
    data[0] = 0;
  }
  void release() { currentHeap()->FUN_141b14580(data); }
};

struct BSSystemFile {
  unsigned state;
  void *file;
  ~BSSystemFile();
  void setStatus(unsigned code) { state = (state & 0x80000000u) | code; }
};
extern void FUN_141b46f50(BSSystemFile *, const char *, int, int, bool,
                          unsigned __int64, bool);
extern void FUN_141b46fa0(BSSystemFile *);
extern int FUN_141b47920(BSSystemFile *, const void *, unsigned __int64,
                         unsigned __int64 &);
inline BSSystemFile::~BSSystemFile() { FUN_141b46fa0(this); }

extern int FormatTextBuffer(char *, size_t, const char *, ...);

class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
extern bool FUN_1404e37d0(const SCRIPT_PARAMETER *, const char *, unsigned &,
                          TESObjectREFR *, TESObjectREFR *, Script *,
                          ScriptLocals *, ...);

class Script {
public:
  static bool DumpTexturePalette(const SCRIPT_PARAMETER *apParameters,
                                 const char *apCompiledParams,
                                 TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript,
                                 ScriptLocals *apScriptLocals,
                                 double &afReturnValue,
                                 unsigned &auiOffset);
};

// src: PC_PDB_2019 0x140523c40
bool Script::DumpTexturePalette(const SCRIPT_PARAMETER *apParameters,
                                const char *apCompiledParams,
                                TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals,
                                double &afReturnValue, unsigned &auiOffset) {
  ScrapString input;
  if (apParameters &&
      !FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &input)) {
    input.release();
    return false;
  }
  if (!input.data[0]) {
    if (DAT_145aa4288->interiorCell) {
      FormatTextBuffer(input.data, 512, "%s-INT-%s.txt", "TexDump",
                       DAT_145aa4288->interiorCell->methods->GetFormEditorID(
                           DAT_145aa4288->interiorCell));
    } else {
      TESWorldSpace *world = FUN_1400f7a80(DAT_145aa4288);
      if (world) {
        int y = DAT_145aa4288->gridY;
        int x = DAT_145aa4288->gridX;
        FormatTextBuffer(input.data, 512, "%s-%s.%i.%i.txt", "TexDump",
                         world->methods->GetFormEditorID(world), x, y);
      } else {
        FormatTextBuffer(input.data, 512, "%s-UNKNOWN.txt", "TexDump");
      }
    }
    if (!input.data[0]) {
      const char *src = "TexDump.txt";
      char *dst = input.data;
      while ((*dst++ = *src++))
        ;
    }
  }
  BSSystemFile outfile;
  FUN_141b46f50(&outfile, input.data, 2, 2, false, 0, false);
  input.release();
  if (!(outfile.state & 0x3fffffff)) {
    NiPointer<NiTexture> textures[3000];
    memset(textures, 0, sizeof(textures));
    for (NiTexture *tex = DAT_145c08f60; tex; tex = tex->next) {
      if (tex->rendererData) {
        __int64 slot = -1;
        int n = 0;
        size_t idx = 0;
        do {
          if (slot != -1)
            break;
          if (!textures[idx].ptr)
            slot = idx;
          idx++;
        } while (++n < 3000);
        if (slot != -1) {
          for (__int64 j = 2999; j > slot; j--)
            textures[j] = textures[j - 1];
          textures[slot] = tex;
        }
      }
    }
    int i = 0;
    NiPointer<NiTexture> *entry = textures;
    for (; i < 3000; i++, entry++) {
      NiTexture *tex = entry->ptr;
      if (!tex)
        continue;
      char name[260];
      bool rendered = false;
      bool source = false;
      for (const NiRTTI *rtti = tex->GetRTTI(); rtti; rtti = rtti->base) {
        if (rtti == &DAT_145c08f78) {
          source = true;
          break;
        }
      }
      if (source) {
        const char *path = FUN_141b41fe0(&tex->name);
        if (!path || !*path)
          path = FUN_141b41fe0(&tex->name);
        if (path && *path)
          strcpy_s(name, 260, path);
        else
          strcpy_s(name, 260, "UNNAMED SOURCE TEXTURE");
      } else {
        rendered = true;
        const char *path = FUN_141b41fe0(&tex->name);
        if (path && *path)
          FormatTextBuffer(name, 260, "RENDERED_TEXTURE (%s)", path);
        else
          FormatTextBuffer(name, 260, "RENDERED_TEXTURE (none)");
      }
      _strlwr_s(name, 260);
      const char *category = "SYSTEM";
      if (!rendered) {
        if (strstr(name, "\\armor\\") || strstr(name, "\\actors\\") ||
            strstr(name, "\\pipboy3000\\") || strstr(name, "\\weapons\\") ||
            strstr(name, "\\decals\\") || strstr(name, "\\projectiles\\"))
          category = "ACTOR";
        else if (strstr(name, "\\fonts\\") || strstr(name, "\\interface\\"))
          category = "MENUS";
        else if (strstr(name, "\\effects\\") || strstr(name, "\\gore\\"))
          category = "EFFECTS";
        else if (strstr(name, "\\sky\\"))
          category = "SKY";
        else if (strstr(name, "textures\\terrain\\"))
          category = "LOD";
        else
          category = !strstr(name, "\\water\\") ? "MISCREF" : "WATER";
      }
      const char *format = FUN_141ba5350(tex);
      unsigned levels = tex->rendererData->levels;
      unsigned ulscratch = 0;
      unsigned uiw, uih;
      FUN_141d0f4d0(&DAT_1461e0900, tex->rendererData, uiw, uih);
      char buf[512];
      FormatTextBuffer(buf, 512,
                       "%d:\t%s\t%s\t%ux%u\t%u\t%s\trefcount %u\t%u\t%s\r\n",
                       i + 1, category, name, uiw, uih, ulscratch, format,
                       tex->m_uiRefCount - 1, levels,
                       tex->GetRTTI()->name);
      unsigned __int64 written;
      outfile.setStatus(
          FUN_141b47920(&outfile, buf, strlen(buf) + 1, written));
    }
  }
  return true;
}
}   // namespace f4m_140523c40
