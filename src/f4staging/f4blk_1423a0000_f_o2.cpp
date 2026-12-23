// src/f4staging/f4blk_1423a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x1423af0f0
namespace f4m_1423af0f0 {
struct Slot_1423af0f0 {
    uint8_t unk00[0x20];
};

struct Owner_1423af0f0 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
    uint64_t value60;
    uint64_t value68;
};

uint8_t* FUN_1420872e0(Slot_1423af0f0* slot, uint32_t* scratch, uint64_t* value);

void FUN_1423af0f0(Owner_1423af0f0* owner, uint32_t count, Slot_1423af0f0* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (count >= 1)
        FUN_1420872e0(&slots[0], &scratch, &owner->value40);
    if (count >= 2)
        FUN_1420872e0(&slots[1], &scratch, &owner->value48);
    if (count >= 3)
        FUN_1420872e0(&slots[2], &scratch, &owner->value50);
    if (count >= 4)
        FUN_1420872e0(&slots[3], &scratch, &owner->value58);
    if (count >= 5)
        FUN_1420872e0(&slots[4], &scratch, &owner->value60);
    if (count >= 6)
        FUN_1420872e0(&slots[5], &scratch, &owner->value68);
}
}   // namespace f4m_1423af0f0

// @f4 0x1423af230
namespace f4m_1423af230 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x14];
	unsigned int ufc;
};

unsigned __int64 FUN_142284170(unsigned __int64);

void FUN_1423af230(Object* apThis)
{
	unsigned __int64 r0 = FUN_142284170(apThis->ue0);
	unsigned __int64 v0 = r0;
	apThis->ufc = apThis->ufc | 0x10000;
}
}   // namespace f4m_1423af230

// @f4 0x1423af3e0
namespace f4m_1423af3e0 {
struct Block_1423af3e0
{
    char pad00[8];
    volatile long refCount;     // 0x08
};

class Pool_1423af3e0
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Release(Block_1423af3e0* block);   // slot 12
};

extern Pool_1423af3e0* DAT_146577eb0;

struct Handle_1423af3e0
{
    int64_t id;                 // 0x00
    char pad08[8];
    uint64_t taggedBlock;       // 0x10

    void FUN_1423af3e0();
};

void Handle_1423af3e0::FUN_1423af3e0()
{
    Block_1423af3e0* block = (Block_1423af3e0*)(taggedBlock & ~3ull);
    if (_InterlockedDecrement(&block->refCount) == 0)
        DAT_146577eb0->Release(block);
    id = -2;
}
}   // namespace f4m_1423af3e0

// @f4 0x1423af6f0
namespace f4m_1423af6f0 {
namespace Scaleform {
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void Release() const;

protected:
    long RefCount;
};

class WeakPtrProxy;
class RefCountWeakSupportImpl : public RefCountNTSImpl {
    WeakPtrProxy* pWeakProxy;
};

template <class T> class Ptr {
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

template <class T, unsigned PageShift, unsigned PagePoolSize, unsigned Stat> class ArrayPagedCC {
public:
    size_t GetSize() const { return Size; }
    const T& Back() const
    {
        const size_t index = Size - 1;
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

namespace GFx {
class ASIMEManager;
class MemoryContext;
struct MemoryParams;
class InteractiveObject;
class MovieDefImpl;
class Resource;
class CharacterDef;
class AvmDisplayObjBase;
struct CharacterCreateInfo;

class ResourceId {
public:
    enum IdType {
        Id_EmptyTextField = 0x10002
    };

    explicit ResourceId(IdType id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned Id;
};

class CharacterDef {
public:
    enum CharacterDefType { Character_Unknown };
};

struct CharacterCreateInfo {
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};

class MovieDefImpl {
public:
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId id);
};

class MovieImpl {
public:
    MovieDefImpl* GetMovieDefImpl() const { return pMovieDef; }

private:
    unsigned char movieState[0x48];
    MovieDefImpl* pMovieDef;
};

template <class T> class LogBase {
public:
    virtual ~LogBase();
};

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
};

class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase> {
public:
    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned char*>(this) +
                                                    sizeof(uint32_t) * AvmObjOffset);
    }

private:
    unsigned char displayState[0x4d];
    unsigned char AvmObjOffset;
};

class DisplayObject : public DisplayObjectBase {};

class ASSupport {
public:
    virtual ~ASSupport();
    virtual MovieImpl* CreateMovie(MemoryContext*);
    virtual Ptr<ASIMEManager> CreateASIMEManager();
    virtual MemoryContext* CreateMemoryContext(const char*, const MemoryParams&, bool);
    virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*,
                                                       ResourceId, CharacterDef::CharacterDefType);
};

namespace AS3 {
class VMAppDomain;
class VMAbcFile;
class AvmDisplayObj;
namespace Instances { namespace fl_display { class DisplayObject; } }

class MovieRoot {
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    ASSupport* GetASSupport() const { return pASSupport; }

private:
    unsigned char rootState[0x10];
    MovieImpl* pMovieImpl;
    ASSupport* pASSupport;
};

namespace Abc {
class File {
public:
    MovieDefImpl* GetMovieDefImpl() const { return pMovieDef; }

private:
    unsigned char fileState[0x170];
    MovieDefImpl* pMovieDef;
};
}

class VMAbcFile {
public:
    const Abc::File& GetAbcFile() const { return *pFile; }

private:
    unsigned char vmFileState[0x98];
    Abc::File* pFile;
};

class CallFrame {
public:
    const VMAbcFile& GetFile() const { return *pFile; }

private:
    unsigned char frameState[0x28];
    VMAbcFile* pFile;
    unsigned char executionState[0x58];
};

class VM {
public:
    typedef ArrayPagedCC<CallFrame, 6, 64, 329> CallStackType;
    const CallStackType& GetCallStack() const { return CallStack; }

private:
    unsigned char vmState[0xe8];
    CallStackType CallStack;
    unsigned char runtimeState[0x1c0];
};

class ASVM : public VM {
public:
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }

private:
    MovieRoot* pMovieRoot;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VMAppDomain& GetAppDomain() const;

private:
    unsigned char traitsState[0x80];
    VM* pVM;
};

class AvmDisplayObj : public AvmDisplayObjBase {
public:
    void AssignAS3Obj(Instances::fl_display::DisplayObject* object);
    void SetAppDomain(VMAppDomain& domain);
};

inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* object)
{
    if (!object)
        return nullptr;
    return static_cast<AvmDisplayObj*>(object->GetAvmObj());
}

namespace Instances {
namespace fl_display {
class DisplayObject {
public:
    virtual GFx::DisplayObject* CreateStageObject();

protected:
    const Traits& GetTraits() const { return *pTraits; }

    unsigned char objectState[0x20];
    const Traits* pTraits;
    unsigned char displayState[0x30];
    Ptr<GFx::DisplayObject> pDispObj;
};
}

namespace fl_text {
class TextField : public fl_display::DisplayObject {
protected:
    virtual GFx::DisplayObject* CreateStageObject();
};

// src: PC_PDB_2019 0x1423af6f0
GFx::DisplayObject* TextField::CreateStageObject()
{
    if (!pDispObj) {
        MovieRoot* root = static_cast<ASVM&>(GetTraits().GetVM()).GetMovieRoot();
        CharacterCreateInfo info = root->GetMovieImpl()->GetMovieDefImpl()->GetCharacterCreateInfo(
            ResourceId(ResourceId::Id_EmptyTextField));
        if (GetTraits().GetVM().GetCallStack().GetSize() > 0)
            info.pBindDefImpl = GetTraits().GetVM().GetCallStack().Back().GetFile().GetAbcFile().GetMovieDefImpl();
        pDispObj.Pick(static_cast<GFx::DisplayObject*>(root->GetASSupport()->CreateCharacterInstance(
            root->GetMovieImpl(), info, nullptr, ResourceId(ResourceId::Id_EmptyTextField),
            CharacterDef::Character_Unknown)));
        AvmDisplayObj* avm = ToAvmDisplayObj(pDispObj);
        avm->AssignAS3Obj(this);
        avm->SetAppDomain(GetTraits().GetAppDomain());
    }
    return pDispObj;
}
}
}
}
}
}
}   // namespace f4m_1423af6f0

// @f4 0x1423af8c0
namespace f4m_1423af8c0 {
// src: PC_PDB_2019 0x1423af8c0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            // A dynamically typed AS3 value: a tag at the front, the payload
            // behind it.
            class Value
            {
            public:
                // True when the value holds a reference counted object that
                // the collector has to visit.
                bool IsCollectible() const
                {
                    return (int)(Flags & 0x1f) > 10 && ((unsigned char)(Flags >> 9) & 1) == 0;
                }

                unsigned int Flags;     // +0x00
                char         m_payload[0x1c];
            };

            void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x38];     // +0x08
            };

            namespace Instances
            {
                namespace fl_text
                {
                    class TextFormat : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        Value                      mAlign;          // +0x40
                        Value                      mBlockIndent;    // +0x60
                        Value                      mBullet;         // +0x80
                        Value                      mBold;           // +0xa0
                        Value                      mColor;          // +0xc0
                        Value                      mFont;           // +0xe0
                        Value                      mItalic;         // +0x100
                        Value                      mIndent;         // +0x120
                        Value                      mKerning;        // +0x140
                        Value                      mLeading;        // +0x160
                        Value                      mLeftMargin;     // +0x180
                        Value                      mRightMargin;    // +0x1a0
                        Value                      mLetterSpacing;  // +0x1c0
                        Value                      mSize;           // +0x1e0
                        const RefCountBaseGC<328>* m_pTabStops;     // +0x200
                        Value                      mTarget;         // +0x208
                        Value                      mUnderline;      // +0x228
                        Value                      mUrl;            // +0x248
                    };
                }
            }
        }
    }
}

// Hands the object references this format owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_text::TextFormat::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (mAlign.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mAlign, pfnForEach);

    if (mBlockIndent.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBlockIndent, pfnForEach);

    if (mBullet.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBullet, pfnForEach);

    if (mBold.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBold, pfnForEach);

    if (mColor.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mColor, pfnForEach);

    if (mFont.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mFont, pfnForEach);

    if (mItalic.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mItalic, pfnForEach);

    if (mIndent.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mIndent, pfnForEach);

    if (mKerning.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mKerning, pfnForEach);

    if (mLeading.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLeading, pfnForEach);

    if (mLeftMargin.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLeftMargin, pfnForEach);

    if (mRightMargin.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mRightMargin, pfnForEach);

    if (mLetterSpacing.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLetterSpacing, pfnForEach);

    if (mSize.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mSize, pfnForEach);

    if (m_pTabStops)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pTabStops);

    if (mTarget.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mTarget, pfnForEach);

    if (mUnderline.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mUnderline, pfnForEach);

    if (mUrl.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mUrl, pfnForEach);
}
}   // namespace f4m_1423af8c0

// @f4 0x1423afba0
namespace f4m_1423afba0 {
class DispatchInterface1423afba0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

void FUN_1423afba0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value1 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue2 != 0)) {
        const uint64_t value3 = DAT_146577eb0;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        reinterpret_cast<DispatchInterface1423afba0_21*>(value3)->Invoke((value1 & 0xfffffffffffffffcULL));
        *reinterpret_cast<uint64_t*>(arg1) = 0xfffffffffffffffeULL;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0xfffffffffffffffeULL;
    return;
}
}   // namespace f4m_1423afba0

// @f4 0x1423afcc0
namespace f4m_1423afcc0 {
struct Object
{
    uint8_t unknown000[0xe0];
    uint64_t unknown0e0;
};

extern double DAT_142d46b20;

uint32_t FUN_142289840(uint64_t value);

double FUN_1423afcc0(Object* object)
{
    return (double)FUN_142289840(object->unknown0e0) * DAT_142d46b20;
}
}   // namespace f4m_1423afcc0

// @f4 0x1423afd80
namespace f4m_1423afd80 {
struct PlaybackTimer;
uint32_t FUN_142289ed0(PlaybackTimer* timer);

struct PlaybackState {
    unsigned char playbackData[0xe0];
    PlaybackTimer* timer;

    double FUN_1423afd80();
};

double PlaybackState::FUN_1423afd80()
{
    const uint32_t remainingTicks = FUN_142289ed0(timer);
    return remainingTicks * 0.05;
}
}   // namespace f4m_1423afd80

// @f4 0x1423aff30
namespace f4m_1423aff30 {
extern const float DAT_142c5b754;
extern const float DAT_142edf9e8;
extern const double DAT_142f05810;
extern const double DAT_142f05818;

struct ASStringNode {
    const char* pData;
    char metadata[0x10];
    unsigned RefCount;
};

struct StringManager {
    char storage[0x40];
    ASStringNode EmptyStringNode;
};

struct AS3StringManager {
    char builtins[0x208];
    StringManager* pStringManager;
};

struct TextVM {
    char header[0x10];
    AS3StringManager* StringManagerRef;
};

struct TextTraits {
    char header[0x80];
    TextVM* pVM;
};

struct TextValue {
    unsigned Flags;
    char details[0xc];
    void* object;
    char extra[8];

    bool HasValue() const
    {
        unsigned kind = Flags & 31;
        return kind != 0 && ((kind - 12 > 3 && kind != 10) || object != nullptr);
    }
};

struct ParagraphFormat {
    char tabStopsAndMetrics[0x18];
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin, RightMargin, PresentMask;
};

struct RenderTextFormat {
    char fontListAndHandle[0x20];
    void* Url;
    char fontData[0x18];
    unsigned Color;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
};

struct SparseTabStops {
    size_t Length;
};

struct TabStopsArray {
    char objectHeader[0x40];
    SparseTabStops values;
};

struct TextFormat {
    char objectHeader[0x28];
    TextTraits* pTraits;
    char instanceData[0x10];
    TextValue mAlign, mBlockIndent, mBullet, mBold, mColor, mFont, mItalic;
    TextValue mIndent, mKerning, mLeading, mLeftMargin, mRightMargin, mLetterSpacing, mSize;
    TabStopsArray* mTabStops;
    TextValue mTarget, mUnderline, mUrl;
};

struct CheckResult {
    bool success;
};

extern bool FUN_142086f10(const TextValue*);
extern void FUN_142087060(const TextValue*, CheckResult*, int*);
extern void FUN_1420872e0(const TextValue*, CheckResult*, double*);
extern void FUN_142087920(const TextValue*, CheckResult*, ASStringNode**);
extern void FUN_142088350(const TextValue*, CheckResult*, unsigned*);
extern void FUN_142124670(void**);
extern const TextValue* FUN_142181040(const SparseTabStops*, size_t);
extern void FUN_1421aca00(ASStringNode*);
extern void FUN_14226ed80(ParagraphFormat*, unsigned);
extern void FUN_14226f8d0(ParagraphFormat*);
extern void FUN_1422712d0(RenderTextFormat*, bool);
extern void FUN_1422715c0(RenderTextFormat*, const char*, size_t);
extern void FUN_1422718f0(RenderTextFormat*, bool);
extern void FUN_142271970(RenderTextFormat*, bool);
extern void FUN_142271b20(ParagraphFormat*, unsigned, size_t);
extern void FUN_142271b40(RenderTextFormat*, bool);
extern void FUN_142271b90(RenderTextFormat*, const char*, size_t);

// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::GetTextFormat
// src: PC_PDB_2019 0x1423aff30
void FUN_1423aff30(TextFormat* format, ParagraphFormat* parafmt, RenderTextFormat* fmt)
{
    size_t tabIndex = 0;
    AS3StringManager* strings = format->pTraits->pVM->StringManagerRef;
    CheckResult result;
    if (format->mAlign.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        FUN_142087920(&format->mAlign, &result, &value);
        ASStringNode* node = value;
        const char* text = node->pData;
        if (strcmp(text, "left") == 0) {
            parafmt->PresentMask &= 0xf9ff;
            parafmt->PresentMask |= 1;
        } else if (strcmp(text, "right") == 0) {
            parafmt->PresentMask &= 0xfbff;
            parafmt->PresentMask |= 0x201;
        } else if (strcmp(text, "center") == 0) {
            parafmt->PresentMask |= 0x601;
        } else if (strcmp(text, "justify") == 0) {
            parafmt->PresentMask &= 0xfdff;
            parafmt->PresentMask |= 0x401;
        } else {
            parafmt->PresentMask &= 0xf9fe;
        }
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }

    const int maximumIndent = 720;
    const int minimumIndent = -720;
    if (format->mBlockIndent.HasValue()) {
        int value;
        FUN_142087060(&format->mBlockIndent, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 2;
        parafmt->BlockIndent = static_cast<unsigned short>(clamped);
    } else {
        parafmt->PresentMask &= 0xfffd;
        parafmt->BlockIndent = 0;
    }

    if (format->mBold.HasValue())
        FUN_1422712d0(fmt, FUN_142086f10(&format->mBold));
    else {
        fmt->FormatFlags &= 0xfe;
        fmt->PresentMask &= 0xffef;
    }
    if (format->mItalic.HasValue())
        FUN_1422718f0(fmt, FUN_142086f10(&format->mItalic));
    else {
        fmt->FormatFlags &= 0xfd;
        fmt->PresentMask &= 0xffdf;
    }
    if (format->mUnderline.HasValue())
        FUN_142271b40(fmt, FUN_142086f10(&format->mUnderline));
    else {
        fmt->FormatFlags &= 0xfb;
        fmt->PresentMask &= 0xffbf;
    }
    if (format->mBullet.HasValue()) {
        if (FUN_142086f10(&format->mBullet))
            parafmt->PresentMask |= 0x8000;
        else
            parafmt->PresentMask &= 0x7fff;
        parafmt->PresentMask |= 0x80;
    } else {
        parafmt->PresentMask &= 0x7f7f;
    }
    if (format->mColor.HasValue()) {
        unsigned value;
        FUN_142088350(&format->mColor, &result, &value);
        fmt->Color &= 0xff000000;
        fmt->Color |= value & 0xffffff;
        fmt->PresentMask |= 1;
    } else {
        fmt->Color = 0xff000000;
        fmt->PresentMask &= 0xfffe;
    }
    if (format->mFont.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        FUN_142087920(&format->mFont, &result, &value);
        FUN_1422715c0(fmt, value->pData, size_t(-1));
        ASStringNode* node = value;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    } else {
        fmt->PresentMask &= 0xeffb;
    }
    if (format->mIndent.HasValue()) {
        int value;
        FUN_142087060(&format->mIndent, &result, &value);
        const int clamped = value < minimumIndent ? minimumIndent : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 4;
        parafmt->Indent = static_cast<short>(clamped);
    } else {
        parafmt->Indent = 0;
        parafmt->PresentMask &= 0xfffb;
    }
    if (format->mLeading.HasValue()) {
        int value;
        FUN_142087060(&format->mLeading, &result, &value);
        int leading = minimumIndent;
        if (value >= minimumIndent)
            leading = value > maximumIndent ? maximumIndent : value;
        parafmt->PresentMask |= 8;
        parafmt->Leading = static_cast<short>(leading);
    } else {
        parafmt->PresentMask &= 0xfff7;
        parafmt->Leading = 0;
    }
    if (format->mLeftMargin.HasValue()) {
        int value;
        FUN_142087060(&format->mLeftMargin, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 0x10;
        parafmt->LeftMargin = static_cast<unsigned short>(clamped);
    } else {
        parafmt->LeftMargin = 0;
        parafmt->PresentMask &= 0xffef;
    }
    if (format->mRightMargin.HasValue()) {
        int value;
        FUN_142087060(&format->mRightMargin, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 0x20;
        parafmt->RightMargin = static_cast<unsigned short>(clamped);
    } else {
        parafmt->RightMargin = 0;
        parafmt->PresentMask &= 0xffdf;
    }
    if (format->mSize.HasValue()) {
        int value;
        FUN_142087060(&format->mSize, &result, &value);
        if (value >= 0) {
            if (value < 128) {
                float pixels = static_cast<float>(static_cast<unsigned>(value));
                __int64 twips = pixels < DAT_142edf9e8 ? static_cast<__int64>(pixels * 20.0f) : 65535;
                fmt->PresentMask |= 8;
                fmt->FontSize = static_cast<unsigned short>(twips);
            } else {
                fmt->PresentMask |= 8;
                fmt->FontSize = 127 * 20;
            }
        }
    } else {
        fmt->FontSize = 0;
        fmt->PresentMask &= 0xfff7;
    }
    if (format->mUrl.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        FUN_142087920(&format->mUrl, &result, &value);
        FUN_142271b90(fmt, value->pData, size_t(-1));
        ASStringNode* node = value;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    } else {
        FUN_142124670(&fmt->Url);
        fmt->PresentMask &= 0xfeff;
    }
    if (format->mLetterSpacing.HasValue()) {
        double value;
        FUN_1420872e0(&format->mLetterSpacing, &result, &value);
        const double minimum = DAT_142f05818;
        double pixels = value;
        if (minimum > pixels)
            pixels = minimum;
        else if (pixels > DAT_142f05810)
            pixels = DAT_142f05810;
        fmt->PresentMask |= 2;
        fmt->LetterSpacing = static_cast<short>(static_cast<float>(pixels) * DAT_142c5b754);
    } else {
        fmt->LetterSpacing = 0;
        fmt->PresentMask &= 0xfffd;
    }
    if (format->mKerning.HasValue())
        FUN_142271970(fmt, FUN_142086f10(&format->mKerning));
    else {
        fmt->FormatFlags &= 0xf7;
        fmt->PresentMask &= 0xff7f;
    }
    if (format->mTabStops) {
        size_t length = format->mTabStops->values.Length;
        FUN_14226ed80(parafmt, static_cast<unsigned>(length));
        parafmt->PresentMask |= 0x40;
        for (; tabIndex < length; ++tabIndex) {
            double value;
            FUN_1420872e0(FUN_142181040(&format->mTabStops->values, tabIndex), &result, &value);
            FUN_142271b20(parafmt, static_cast<unsigned>(tabIndex), static_cast<__int64>(value));
        }
    } else {
        FUN_14226f8d0(parafmt);
        parafmt->PresentMask &= 0xffbf;
    }
}
}   // namespace f4m_1423aff30
