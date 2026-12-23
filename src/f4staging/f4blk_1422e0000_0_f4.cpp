// src/f4staging/f4blk_1422e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422e0410
namespace f4m_1422e0410 {
extern void FUN_1422df4a0(void *, const char *, const char *, const char *,
                          unsigned, const char *);
extern void FUN_1422df370(void *, const char *, const char *, const char *,
                          unsigned, const char *, const char *, const char *,
                          unsigned);
extern void FUN_1422dd480(void *, const void *, const void *);
extern void FUN_14210ec90(void *);
extern const char DAT_142c4bb83[], DAT_142ee7e88[], DAT_142db94f8[];

namespace Scaleform {
class MemoryHeap {
public:
  struct Methods {
    void *inherited[10];
    void *(*Alloc)(MemoryHeap *, size_t, void *);
  } *methods;
  void *Alloc(size_t size) { return methods->Alloc(this, size, 0); }
};
extern MemoryHeap *DAT_146577eb0;
class StringBuffer {
public:
  char *pData;
  size_t Size, BufferSize, GrowSize;
  bool LengthIsSize;
  MemoryHeap *pHeap;
  StringBuffer(MemoryHeap *);
  ~StringBuffer();
  void AppendString(const char *, __int64);
};
namespace Render {
class Font;
namespace Text {
class FontManagerBase {
public:
  void *methods;
  size_t RefCount;
  struct FontSearchPathInfo {
    int Indent;
    StringBuffer Info;
  };
};
class FontHandle {
public:
  virtual ~FontHandle();
  int RefCount;
  FontManagerBase *pFontManager;
  unsigned OverridenFontFlags;
  void *FontName;
  float FontScaleFactor;
  Font *pFont;
  FontHandle(FontManagerBase *, Font *, const char *, unsigned);
};
} // namespace Text
} // namespace Render
namespace GFx {
class MovieDef;
class FontResource {
public:
  char resourceState[24];
  Render::Font *pFont;
};
class FontHandle : public Render::Text::FontHandle {
public:
  MovieDef *pSourceMovieDef;
  FontHandle(const FontHandle &);
  FontHandle(Render::Text::FontManagerBase *manager, Render::Font *font,
             const char *name)
      : Render::Text::FontHandle(manager, font, name, 0) {}
  virtual ~FontHandle();
};
extern void FUN_1422df580(void *, const char *);
struct FontOwner {
  FontHandle *ptr;
  explicit FontOwner(FontHandle *font) : ptr(font) {}
  ~FontOwner() { if (ptr) FUN_14210ec90(ptr); }
};
class FontManager : public Render::Text::FontManagerBase {

  struct FontSet {
    void *table;
  } CreatedFonts;

protected:
  FontHandle *FindOrCreateHandle(const char *, unsigned, FontResource **,
                                 FontSearchPathInfo *);

  FontHandle *CreateFontHandleFromName(const char *, unsigned,
                                       FontSearchPathInfo *);
};
// src: PC_PDB_2019 0x1422e0410
FontHandle *
FontManager::CreateFontHandleFromName(const char *pfontName,
                                      unsigned matchFontFlags,
                                      FontSearchPathInfo *searchInfo) {
  int indent = 0;
  FontHandle *key;
  if (searchInfo) {
    indent = searchInfo->Indent;
    FUN_1422df4a0(searchInfo, "Searching for font: \"", pfontName,
                  DAT_142ee7e88, matchFontFlags, DAT_142c4bb83);
  }
  FontResource *pfoundFont = 0;
  FontHandle *phandle =
      FindOrCreateHandle(pfontName, matchFontFlags, &pfoundFont, searchInfo);
  if (!phandle && (matchFontFlags & 3)) {
    unsigned plainFlags = matchFontFlags & ~3u;
    if (searchInfo) {
      ++searchInfo->Indent;
      FUN_1422df4a0(searchInfo, "Searching for font: \"", pfontName,
                    DAT_142ee7e88, plainFlags, DAT_142c4bb83);
    }
    FontOwner owner(FindOrCreateHandle(pfontName, plainFlags, 0, searchInfo));
    FontHandle *plain = owner.ptr;
    if (plain) {
      key = new (DAT_146577eb0->Alloc(sizeof(FontHandle))) FontHandle(*plain);
      phandle = key;
      phandle->OverridenFontFlags |= matchFontFlags & 3;
      if (!searchInfo)
        FUN_1422dd480(&CreatedFonts, &CreatedFonts, &key);
      else
        FUN_1422df370(searchInfo, "Font \"", pfontName, DAT_142ee7e88,
                      matchFontFlags, " will be generated from \"", pfontName,
                      DAT_142db94f8, plainFlags);
    }
  }
  if (searchInfo)
    searchInfo->Indent = indent;
  if (phandle)
    return phandle;
  FontResource *found = pfoundFont;
  if (found) {
    if (searchInfo) {
      StringBuffer message(DAT_146577eb0);
      message.AppendString("Empty font: \"", -1);
      message.AppendString(pfontName, -1);
      message.AppendString("\" is created", -1);
      FUN_1422df580(searchInfo, message.pData ? message.pData : DAT_142c4bb83);
    }
    void *storage = DAT_146577eb0->Alloc(sizeof(FontHandle));
    if (storage) {
      key = new (storage) FontHandle(searchInfo ? 0 : this, found->pFont, pfontName);
      phandle = key;
      key->pSourceMovieDef = 0;
    } else {
      key = phandle = 0;
    }
    if (!searchInfo)
      FUN_1422dd480(&CreatedFonts, &CreatedFonts, &key);
  }
  if (!phandle)
    FUN_1422df580(searchInfo, "Font not found.");
  return phandle;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422e0410
