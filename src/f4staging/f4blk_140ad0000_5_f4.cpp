// src/f4staging/f4blk_140ad0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include <memory>

// @f4 0x140ad5170
namespace f4m_140ad5170 {
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
  bool IsManaged(unsigned bit) const { return (Type >> bit) & 1; }
  ~Value() {
    if (IsManaged(6)) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform
typedef Scaleform::GFx::Value FlashValue;
struct RawValue {
  void *object;
  unsigned type;
  void *value;
  unsigned __int64 dataAux;
};
class BSGFxObject {
public:
  RawValue value;
  char functionHandler[24];
  BSGFxObject(const FlashValue &);
  FlashValue GetElement(unsigned);
  unsigned GetArraySize() const;
  float GetMemberFloat(const char *) const;
  FlashValue GetMember(const char *) const;
};
struct HUDModeInitParams;
extern const HUDModeInitParams &FUN_140a4fb90();
class BSGFxDisplayObject : public BSGFxObject {
public:
  bool SetText(const char *);
  virtual ~BSGFxDisplayObject();
  char displayState[16];
};
struct ApplyColorUpdateEvent;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class BSGFxShaderFXTarget;
struct Targets {
  BSTArrayHeapAllocator shaderAllocator;
  BSTArrayBase shaderArray;
  void AddTarget(BSGFxShaderFXTarget *target) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&shaderAllocator);
    unsigned index = shaderArray.AddUninitialized(
        allocator, shaderAllocator.capacity, sizeof(target));
    new (static_cast<BSGFxShaderFXTarget **>(shaderAllocator.data) + index)
        BSGFxShaderFXTarget *(target);
  }
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject,
                            public BSTEventSink<ApplyColorUpdateEvent> {
public:
  char ShaderFX[56];
  Targets targets;
  unsigned colors[2];
  BSGFxShaderFXTarget(const FlashValue &);
};
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  char timerAndModes[56];
  float fFadePerSecond;
  char fadeState[12];
  HUDComponentBase(const FlashValue &, const char *, const HUDModeInitParams &);
};
class ShowingLongSubtitleEvent;
class ShowingWideSubtitleEvent;
class ShowingExperienceEvent;
template <class T> class BSTValueRequestEvent {};
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T>> {
public:
  bool value, engaged;
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } DataLock;
  BSTValueEventSource();
};
extern char *DAT_1458cec18;
extern char *DAT_145a60a40, *DAT_145a601c8;
extern char DAT_145a60ac0[], DAT_145a602b0[];
extern char *FUN_140a1e440(void *, void *);
extern char *FUN_140a048b0(void *, void *);
extern void FUN_140ad8bb0(void *, void *), FUN_140ad7970(void *);
extern void FUN_140ad8d60(void *, void *), FUN_140ad7a40(void *);
template <>
__forceinline BSTValueEventSource<
    ShowingLongSubtitleEvent>::BSTValueEventSource()
    : value(false), engaged(true) {

  if (!DAT_145a60a40)
    DAT_145a60a40 = FUN_140a1e440(DAT_145a60ac0, DAT_1458cec18 + 16);
  FUN_140ad8bb0(DAT_145a60a40 + 16, this);
  FUN_140ad7970(this);
}
template <>
__forceinline BSTValueEventSource<
    ShowingWideSubtitleEvent>::BSTValueEventSource()
    : value(false), engaged(true) {

  if (!DAT_145a601c8)
    DAT_145a601c8 = FUN_140a048b0(DAT_145a602b0, DAT_1458cec18 + 16);
  FUN_140ad8d60(DAT_145a601c8 + 16, this);
  FUN_140ad7a40(this);
}

class BSTValueEventSink_HUDSubtitleDisplayEvent {
public:
  char state[48];
  BSTValueEventSink_HUDSubtitleDisplayEvent();
};
extern unsigned FUN_140ad5b30(const BSGFxShaderFXTarget &);
class HUDSubtitleText : public HUDComponentBase {
public:
  BSGFxShaderFXTarget SpeakerName_tf, SubtitleText_tf;
  BSTValueEventSink_HUDSubtitleDisplayEvent SubtitleDisplayData;
  BSTValueEventSource<ShowingLongSubtitleEvent> ShowingLongSubtitle;
  BSTValueEventSource<ShowingWideSubtitleEvent> ShowingWideSubtitle;
  const unsigned OriginalFontSize;
  const float OriginalSubtitleWidth, OriginalSubtitleHeight, OriginalSubtitleX;
  bool LongSubtitle, WideSubtitle;
  HUDSubtitleText(const FlashValue &, const char *);
  virtual ~HUDSubtitleText();
};
// src: PC_PDB_2019 0x140ad5170
HUDSubtitleText::HUDSubtitleText(const FlashValue &arFlashObject,
                                 const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, FUN_140a4fb90()),
      SpeakerName_tf(GetMember("SpeakerName_tf")),
      SubtitleText_tf(GetMember("SubtitleText_tf")),
      OriginalFontSize(FUN_140ad5b30(SubtitleText_tf)),
      OriginalSubtitleWidth(SubtitleText_tf.GetMemberFloat("width")),
      OriginalSubtitleHeight(SubtitleText_tf.GetMemberFloat("height")),
      OriginalSubtitleX(SubtitleText_tf.GetMemberFloat("x")),
      LongSubtitle(false), WideSubtitle(false) {
  SpeakerName_tf.SetText(" ");
  SubtitleText_tf.SetText(" ");
  targets.AddTarget(&SpeakerName_tf);
  targets.AddTarget(&SubtitleText_tf);
}
}   // namespace f4m_140ad5170

// @f4 0x140ad5450
namespace f4m_140ad5450 {
extern SettingT<INISettingCollection> uMidSubtitleFontSize;
extern SettingT<INISettingCollection> uMinSubtitleFontSize;
extern SettingT<INISettingCollection> fMaxSubtitleWidth;
extern const float DAT_142c4b1a0; // Half of the width increase, applied to the text origin.
extern const float DAT_142c4b7a8; // Maximum width increase per pass.

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& rhs);
    ~BSFixedStringCS();
    const char* QString() const;

private:
    const void* entry;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* value, void* object);
        void ObjectRelease(Value* value, void* object);
    };

    Value(const Value& rhs)
        : objectInterface(0), type(rhs.type), data(rhs.data), auxiliary(rhs.auxiliary) {
        if (IsManagedValue()) {
            objectInterface = rhs.objectInterface;
            objectInterface->ObjectAddRef(this, data.object);
        }
    }

    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = 0;
        }
        type = 0;
    }

private:
    bool IsManagedValue() const { return (type & 0x40) != 0; }

    ObjectInterface* objectInterface;
    unsigned int type;
    union {
        void* object;
        double number;
    } data;
    uintptr_t auxiliary;
};
}
}

class BSGFxFunctionBase;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    BSGFxObject();
    BSGFxObject(const Scaleform::GFx::Value& value);
    bool Invoke(const char* name, Scaleform::GFx::Value* result);
    template <class T>
    void InvokeT(const char* name, T arg);
    int GetMemberInt(const char* name) const;
    void SetMemberString(const char* name, const char* value);
    void SetMemberUInt(const char* name, unsigned int value);
    void SetMemberFloat(const char* name, float value);

private:
    BSTArray<std::unique_ptr<BSGFxFunctionBase> > functions;
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    virtual void AppendShaderFXInfos();
    virtual void UpdateShaderFX();
    virtual void ResetShaderFX();
    bool SetText(const char* text);

    BSGFxObject object;

private:
    void* displayState;
    float width;
    float height;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
private:
    unsigned char shaderState[0x60];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual void UpdateDisplayObject();
    virtual void AdvanceDisplayObject();
    virtual void UpdateHUDColor();
    virtual bool Impl_IsVisible();
    virtual bool IsEnabledForHUDMode();
    void SetWidgetDisplayEnabled(bool enabled);

private:
    unsigned char widgetState[0x48];
};

struct HUDSubtitleDisplayData {
    BSFixedStringCS speaker;
    BSFixedStringCS subtitle;
};

class OptionalSubtitleData {
public:
    OptionalSubtitleData(const OptionalSubtitleData& rhs) : engaged(false) {
        if (rhs.engaged) {
            new (storage) HUDSubtitleDisplayData(rhs.Get());
            engaged = true;
        }
    }

    ~OptionalSubtitleData() { Reset(); }

    void Reset() {
        if (engaged) {
            Get().~HUDSubtitleDisplayData();
            engaged = false;
        }
    }

    bool HasValue() const { return engaged; }
    HUDSubtitleDisplayData& Get() { return *reinterpret_cast<HUDSubtitleDisplayData*>(storage); }
    const HUDSubtitleDisplayData& Get() const { return *reinterpret_cast<const HUDSubtitleDisplayData*>(storage); }

private:
    __declspec(align(8)) unsigned char storage[sizeof(HUDSubtitleDisplayData)];
    bool engaged;
};

class HUDSubtitleDisplayEvent {
public:
    typedef OptionalSubtitleData ValueType;
};

enum CopyEventDataAction {
    kClearDirty = 1,
    kClearValue = 2
};

template <class Event>
class BSTValueEventSink {
public:
    virtual ~BSTValueEventSink();

    struct BSTEventValueData {
        typename Event::ValueType value;
        bool dirty;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction action) {
        BSAutoLock<BSSpinLock> guard(lock);
        BSTEventValueData result(eventData);
        if (action & kClearDirty) {
            eventData.dirty = false;
        }
        if (action & kClearValue) {
            eventData.value.Reset();
        }
        return result;
    }

private:
    virtual void OnEvent();
    BSTEventValueData eventData;
    BSSpinLock lock;
};

class ShowingLongSubtitleEvent;
class ShowingWideSubtitleEvent;

struct SubtitleVisibility {
    bool value;
    bool engaged;

    bool AssignIfDifferent(const bool& rhs) {
        const bool hasValue = engaged;
        unsigned int equal;
        if (hasValue && value == rhs) {
            equal = 1;
        } else {
            equal = 0;
        }
        const bool changed = static_cast<unsigned char>(equal) == 0;
        if (changed) {
            value = rhs;
            if (!hasValue) {
                engaged = true;
            }
        }
        return changed;
    }
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();

    bool SetValueIfDifferent(bool& value) {
        BSAutoLock<BSSpinLock> guard(lock);
        const bool changed = current.AssignIfDifferent(value);
        if (changed) {
            BroadcastEvent();
        }
        return changed;
    }

private:
    virtual void OnValueRequested();
    SubtitleVisibility current;
    BSSpinLock lock;
};

class HUDSubtitleText : public HUDComponentBase {
protected:
    virtual void UpdateDisplayObject();

private:
    BSGFxShaderFXTarget speakerName;
    BSGFxShaderFXTarget subtitleText;
    BSTValueEventSink<HUDSubtitleDisplayEvent> displayEvent;
    BSTValueEventSource<ShowingLongSubtitleEvent> showingLong;
    BSTValueEventSource<ShowingWideSubtitleEvent> showingWide;
    unsigned int fontSize;
    float textWidth;
    float textHeight;
    float textX;
    bool isLong;
    bool isWide;
};

static inline Scaleform::GFx::Value GetTextFormat(BSGFxObject& text) {
    BSGFxObject format;
    text.Invoke("getTextFormat", &format);
    return format;
}

// src: PC_PDB_2019 0x140ad5450
void HUDSubtitleText::UpdateDisplayObject() {
    const auto event = displayEvent.CopyEventData(kClearDirty);
    const bool hasSubtitle = event.value.HasValue();

    if (event.dirty) {
        isLong = false;
        isWide = false;
        SetWidgetDisplayEnabled(hasSubtitle);
        if (hasSubtitle) {
            object.SetMemberString("VerticalAutoSize", "none");
            speakerName.SetText(event.value.Get().speaker.QString());
            subtitleText.SetText(event.value.Get().subtitle.QString());

            BSGFxObject& text = subtitleText.object;
            int maxScroll = text.GetMemberInt("maxScrollV");
            BSGFxObject format(GetTextFormat(text));
            format.SetMemberUInt("size", fontSize);
            text.InvokeT<Scaleform::GFx::Value>("setTextFormat", format);
            text.SetMemberFloat("width", textWidth);
            text.SetMemberFloat("height", textHeight);
            text.SetMemberFloat("x", textX);

            unsigned int size = fontSize;
            float width = textWidth;
            float x = textX;
            while (maxScroll > 1 && size > uMidSubtitleFontSize.uValue.u) {
                --size;
                format.SetMemberUInt("size", size);
                text.InvokeT<Scaleform::GFx::Value>("setTextFormat", format);
                maxScroll = text.GetMemberInt("maxScrollV");
            }
            if (maxScroll > 1) {
                const float centerShiftPerUnit = DAT_142c4b1a0;
                do {
                    const float maxWidth = fMaxSubtitleWidth.uValue.f;
                    if (width >= maxWidth) {
                        break;
                    }
                    const float availableWidth = maxWidth - width;
                    float addedWidth = DAT_142c4b7a8;
                    if (!(availableWidth > addedWidth)) {
                        addedWidth = availableWidth;
                    }
                    width += addedWidth;
                    x -= addedWidth * centerShiftPerUnit;
                    text.SetMemberFloat("width", width);
                    text.SetMemberFloat("x", x);
                    maxScroll = text.GetMemberInt("maxScrollV");
                } while (maxScroll > 1);

                while (maxScroll > 1 && size > uMinSubtitleFontSize.uValue.u) {
                    --size;
                    format.SetMemberUInt("size", size);
                    text.InvokeT<Scaleform::GFx::Value>("setTextFormat", format);
                    maxScroll = text.GetMemberInt("maxScrollV");
                }
            }

            isLong = text.GetMemberInt("numLines") > 2;
            isWide = width > textWidth;
            object.SetMemberString("VerticalAutoSize", "top");
        }
    }

    bool longVisible = isLong && IsEnabledForHUDMode();
    showingLong.SetValueIfDifferent(longVisible);
    bool wideVisible = isWide && IsEnabledForHUDMode();
    showingWide.SetValueIfDifferent(wideVisible);
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140ad5450
