// src/f4staging/f4blk_142290000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422920b0
namespace f4m_1422920b0 {
struct ScaleformHeap;
extern ScaleformHeap *DAT_146577eb0;
struct ScaleformHeap {
  void Free(void *p) {
    typedef void (*FreeFn)(ScaleformHeap *, void *);
    (*reinterpret_cast<FreeFn **>(this))[12](this, p);
  }
};
struct RefObject {
  void *methods;
  int refs;
};
extern void FUN_14210ecb0(RefObject *);
struct StringData {
  size_t length;
  long refs;
  char text[1];
};
struct UrlString;
extern void FUN_142122ec0(UrlString *);
extern void FUN_142124670(UrlString *);
extern void FUN_142123730(UrlString *, const UrlString &);
extern size_t FUN_142124f30(const UrlString *);
struct UrlString {
  size_t value;
  StringData *data() const {
    return reinterpret_cast<StringData *>(value & ~size_t(3));
  }
  bool empty() const { return !(data()->length & (~size_t(0) >> 1)); }
  ~UrlString() {
    StringData *s = data();
    if (!_InterlockedDecrement(&s->refs))
      DAT_146577eb0->Free(s);
  }
};
struct TextFormat {
  void *methods;
  int refs;
  char fields[20];
  UrlString url;
  char style[0x4a - 0x28];
  unsigned short flags;
};
extern void FUN_14226ea00(TextFormat *);
struct StyledTextRun {
  void *text;
  size_t index, length;
  TextFormat *format;
};
struct TextBuffer {
  void *data;
  size_t size;
};
struct FormatRunIterator {
  StyledTextRun run;
  char state[24];
  TextBuffer *buffer;
  size_t index;
  ~FormatRunIterator() {
    TextFormat *f = run.format;
    if (f && !--f->refs) {
      FUN_14226ea00(f);
      DAT_146577eb0->Free(f);
    }
  }
};
struct Paragraph {
  char layout[0x38];
  size_t start;
};
extern void FUN_14227c720(Paragraph *, FormatRunIterator *);
extern const StyledTextRun &FUN_1422779a0(FormatRunIterator *);
extern void FUN_142277cb0(FormatRunIterator *);
struct StyledText : RefObject {
  char document[8];
  Paragraph **paragraphs;
  unsigned count;
};
extern StyledText *FUN_142279f20(StyledText *, size_t, size_t);
struct UrlRange {
  size_t start, length;
  StyledText *text;
  unsigned HitCount, OverCount;
  ~UrlRange() {
    if (text)
      FUN_14210ecb0(text);
  }
};
struct ZoneArray {
  void *data;
  size_t size, capacity;
};
extern void FUN_142297a70(ZoneArray *, const void *, size_t);
extern void FUN_142292e10(ZoneArray *, __int64, size_t);
extern void FUN_142298af0(ZoneArray *, const UrlRange &);
struct Holder {
  void *methods;
  ZoneArray zones;
  struct MouseStateType {
    unsigned UrlZoneIndex;
    bool OverBit, HitBit;
  } MouseState[1];
};
struct DocView {
  char view[16];
  StyledText *text;
  StyledText *GetStyledText() const { return text; }
};
struct TextField {
  char display[0xe0];
  DocView *doc;
  char state[0x20];
  Holder *css;
};
// Rebuild the clickable URL ranges from the document's format runs.
void FUN_1422920b0(TextField *field) {
  if (!field->css)
    return;
  memset(field->css->MouseState, 0, sizeof(field->css->MouseState));
  ZoneArray &zones = field->css->zones;
  FUN_142297a70(&zones, &zones, 0);
  StyledText *doc = field->doc->GetStyledText();
  UrlString current;
  FUN_142122ec0(&current);
  size_t start = 0, length = 0;
  unsigned count = doc->count;
  for (unsigned i = 0; i < count; ++i) {
    Paragraph *para = i < doc->count ? doc->paragraphs[i] : 0;
    FormatRunIterator it;
    FUN_14227c720(para, &it);
    for (; it.index < it.buffer->size; FUN_142277cb0(&it)) {
      size_t pos = FUN_1422779a0(&it).index + para->start;
      TextFormat *format = FUN_1422779a0(&it).format;
      if (!(format->flags & 256) || !FUN_142124f30(&format->url))
        continue;
      if (!current.empty()) {
        if (pos == start + length &&
            !strcmp(current.data()->text,
                    FUN_1422779a0(&it).format->url.data()->text))
          length += FUN_1422779a0(&it).length;
        else {
          StyledText *copy =
              FUN_142279f20(field->doc->GetStyledText(), start, start + length);
          ZoneArray &zones = field->css->zones;
          FUN_142292e10(&zones, start, length);
          {
            UrlRange range;
            range.start = start;
            range.length = length;
            if (copy)
              ++copy->refs;
            range.text = copy;
            range.HitCount = 0;
            range.OverCount = 0;
            FUN_142298af0(&zones, range);
          }
          FUN_142124670(&current);
          if (copy)
            FUN_14210ecb0(copy);
        }
      }
      if (current.empty()) {
        start = pos;
        length = FUN_1422779a0(&it).length;
        FUN_142123730(&current, FUN_1422779a0(&it).format->url);
      }
    }
  }
  if (!current.empty()) {
    StyledText *copy =
        FUN_142279f20(field->doc->GetStyledText(), start, start + length);
    ZoneArray &zones = field->css->zones;
    FUN_142292e10(&zones, start, length);
    {
      UrlRange range;
      range.start = start;
      range.length = length;
      if (copy)
        ++copy->refs;
      range.text = copy;
      range.HitCount = 0;
      range.OverCount = 0;
      FUN_142298af0(&zones, range);
    }

    if (copy)
      FUN_14210ecb0(copy);
  }
}
}   // namespace f4m_1422920b0

// @f4 0x1422927a0
namespace f4m_1422927a0 {
namespace Scaleform {
class MemoryHeap {
public:
    struct AllocInfo {
        unsigned StatId;
        explicit AllocInfo(unsigned statId) : StatId(statId) {}
    };

private:
    virtual ~MemoryHeap();
    virtual void GetNameSlot();
    virtual void HeapSlot02();
    virtual void HeapSlot03();
    virtual void HeapSlot04();
    virtual void HeapSlot05();
    virtual void HeapSlot06();
    virtual void HeapSlot07();
    virtual void HeapSlot08();
    virtual void HeapSlot09();
    virtual void HeapSlot10();
    virtual void HeapSlot11();

public:
    virtual void Free(void*);

private:
    virtual void HeapSlot13();

public:
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
};

extern "C" MemoryHeap* DAT_146577eb0;

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

protected:
    int RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

template <class T> class Ptr {
    T* pObject;

public:
    Ptr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    Ptr(T& object) : pObject(&object) {}
    Ptr(const Ptr& other) : pObject(other.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }

    Ptr& operator=(T& object)
    {
        if (pObject)
            pObject->Release();
        pObject = &object;
        return *this;
    }

    Ptr& operator=(T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Render { namespace Text {
class EditorKitBase : public RefCountVImpl {};

class DocView {
    unsigned char documentState[0xd8];
    Ptr<EditorKitBase> pEditorKit;

public:
    EditorKitBase* GetEditorKit() const { return pEditorKit.GetPtr(); }
};
}}

namespace GFx {
class State : public RefCountVImpl {
public:
    enum StateType { State_Clipboard = 0x19, State_TextKeyMap = 0x1a };
};
class Clipboard : public State {};
class TextKeyMap : public State {};

class StateBag {
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(State::StateType, State*);
    virtual State* GetStateAddRef(State::StateType) const;

    Ptr<Clipboard> GetClipboard() const
    {
        return *static_cast<Clipboard*>(GetStateAddRef(State::State_Clipboard));
    }

    Ptr<TextKeyMap> GetTextKeyMap() const
    {
        return *static_cast<TextKeyMap*>(GetStateAddRef(State::State_TextKeyMap));
    }
};

class Movie : public RefCountVImpl, public StateBag {};
class MovieImpl : public Movie {};

class ASMovieRootBase {
    unsigned char rootState[0x10];

public:
    MovieImpl* pMovieImpl;
};

class TextFieldDef {
    unsigned char definitionState[0x80];
    unsigned short Flags;

    enum FlagBits { ReadOnlyBit = 3, SelectableBit = 5 };

public:
    bool IsReadOnly() const { return (static_cast<unsigned char>(Flags >> ReadOnlyBit) & 1) != 0; }
    bool IsSelectable() const { return (static_cast<unsigned char>(Flags >> SelectableBit) & 1) != 0; }
};

namespace Text {
class EditorKit : public Render::Text::EditorKitBase {
    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
    Ptr<TextKeyMap> pKeyMap;
    unsigned char editorState[0x78];
    unsigned short Flags;
    unsigned char editorTail[0xe];

    enum EditorFlags { Flag_ReadOnly = 1, Flag_Selectable = 2, Flag_RichClipboard = 4 };

public:
    EditorKit(Render::Text::DocView* document);

    void* operator new(size_t size, const void* owner, unsigned statId)
    {
        const MemoryHeap::AllocInfo info(statId);
        return DAT_146577eb0->AllocAutoHeap(owner, size, &info);
    }

    void operator delete(void* storage, const void*, unsigned)
    {
        DAT_146577eb0->Free(storage);
    }

    void SetReadOnly(bool value)
    {
        if (value)
            Flags |= Flag_ReadOnly;
        else
            Flags &= ~Flag_ReadOnly;
    }

    void SetSelectable(bool value)
    {
        if (value)
            Flags |= Flag_Selectable;
        else
            Flags &= ~Flag_Selectable;
    }

    void SetClipboard(Clipboard* clipboard) { pClipboard = clipboard; }
    void SetKeyMap(TextKeyMap* keyMap) { pKeyMap = keyMap; }

    void SetRichClipboard(bool value)
    {
        if (value)
            Flags |= Flag_RichClipboard;
        else
            Flags &= ~Flag_RichClipboard;
    }
};
}

class DisplayObjectBase {
    unsigned char displayState[0x20];
    ASMovieRootBase* pASRoot;

protected:
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
};

class TextField : public DisplayObjectBase {
    unsigned char textFieldState[0xb0];
    TextFieldDef* pDef;
    Render::Text::DocView* pDocument;
    unsigned char documentState[0x14];
    unsigned int : 8;
    unsigned int RichClipboard : 1;

    bool IsRichClipboard() const { return RichClipboard; }

public:
    Ptr<Text::EditorKit> CreateEditorKit();
};

// src: PC_PDB_2019 0x1422927a0
Ptr<Text::EditorKit> TextField::CreateEditorKit()
{
    Ptr<Text::EditorKit> editor = static_cast<Text::EditorKit*>(pDocument->GetEditorKit());
    if (!editor) {
        editor = *new (this, 0x4a) Text::EditorKit(pDocument);
        if (pDef->IsReadOnly())
            editor->SetReadOnly(true);
        if (pDef->IsSelectable())
            editor->SetSelectable(true);
        const Ptr<Clipboard> clipboard = GetMovieImpl()->GetStateBagImpl()->GetClipboard();
        editor->SetClipboard(clipboard);
        const Ptr<TextKeyMap> keyMap = GetMovieImpl()->GetStateBagImpl()->GetTextKeyMap();
        editor->SetKeyMap(keyMap);
        if (IsRichClipboard())
            editor->SetRichClipboard(true);
        else
            editor->SetRichClipboard(false);
    }
    return editor;
}
}
}
}   // namespace f4m_1422927a0

// @f4 0x142292a20
namespace f4m_142292a20 {
// src: PDB 1.10.155

extern "C" void FUN_14210ecb0(void* p);

struct MemHeap_142292a20 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr);
};
extern "C" MemHeap_142292a20* DAT_146577eb0;

struct StrData_142292a20 {
    size_t Size;
    volatile long RefCount;
};

struct String_142292a20 {
    size_t HeapTypeBits;
    ~String_142292a20() {
        StrData_142292a20* d = reinterpret_cast<StrData_142292a20*>(HeapTypeBits & ~static_cast<size_t>(3));
        if (_InterlockedDecrement(&d->RefCount) == 0) {
            DAT_146577eb0->Free(d);
        }
    }
};

struct ImagePtr_142292a20 {
    void* pRef;
    ~ImagePtr_142292a20() {
        if (pRef) FUN_14210ecb0(pRef);
    }
};

struct Elem_142292a20 {
    ImagePtr_142292a20 img;
    String_142292a20 s08;
    uint64_t f10;
    String_142292a20 s18;
    uint64_t f20[4];
};

struct CtorMov_142292a20 {
    static void DestructArray_142292a20(Elem_142292a20* p, size_t count);
};

void CtorMov_142292a20::DestructArray_142292a20(Elem_142292a20* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~Elem_142292a20();
    }
}
}   // namespace f4m_142292a20
