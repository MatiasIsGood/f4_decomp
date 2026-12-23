// src/f4staging/f4blk_1421e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x1421e71b0
namespace f4m_1421e71b0 {
struct UnkObject_1421e71b0 {
    uint8_t unk00[0x6a];
    uint16_t flags;  
};

void FUN_1421e71b0(UnkObject_1421e71b0* obj)
{
    obj->flags &= 0xfff3;
}
}   // namespace f4m_1421e71b0

// @f4 0x1421e71c0
namespace f4m_1421e71c0 {
namespace Scaleform {
class WeakPtrProxy;
template<class T, int Stat> class RefCountBaseWeakSupport {
    int RefCount;
    WeakPtrProxy* pWeakProxy;
public:
    virtual ~RefCountBaseWeakSupport();
};
template<class T> class Ptr {
    T* pObject;
public:
    T* GetPtr() const { return pObject; }
};

namespace Render {
class TreeCacheNode;
namespace ContextImpl {
class Context;
class EntryChange;
class EntryData {
protected:
    unsigned short Type;
    unsigned short Flags;
public:
    virtual ~EntryData();
};

class Entry {
    EntryChange* pChange;
    size_t RefCount;
    uintptr_t NativeAndFlags;
    TreeCacheNode* pRenderData;
    Entry* pParent;
    struct PropagateNode {
        PropagateNode* pPrev;
        PropagateNode* pNext;
    } Propagate;
protected:
    const EntryData* GetReadOnlyData() const;
};

struct EntryPage;
enum { EntryPageAlignment = 4096, EntriesPerPage = 72 };
struct SnapshotPage {
    SnapshotPage* pPrev;
    SnapshotPage* pNext;
    EntryPage* pEntryPage;
    SnapshotPage* pOlder;
    SnapshotPage* pNewer;
    EntryData* Data[EntriesPerPage];
};
struct EntryPage {
    EntryPage* pPrev;
    EntryPage* pNext;
    unsigned UseCount;
    Context* pContext;
    SnapshotPage* pActivePage;
    SnapshotPage* pDisplayPage;
    SnapshotPage* pCapturedPage;
    Entry Entries[EntriesPerPage];
};

inline const EntryData* Entry::GetReadOnlyData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(
        reinterpret_cast<uintptr_t>(this) & ~uintptr_t(EntryPageAlignment - 1));
    unsigned index = static_cast<unsigned>(this - page->Entries);
    return page->pActivePage->Data[index];
}
}

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
        enum { Has3D = 0x200 };
    public:
        bool Is3D() const { return (Flags & Has3D) != 0; }
    };
    bool Is3D() const { return static_cast<const NodeData*>(GetReadOnlyData())->Is3D(); }
};
}

namespace GFx {
class ASMovieRootBase;
class InteractiveObject;
class ResourceId { unsigned Id; };
template<class T> class LogBase {
public:
    virtual ~LogBase();
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>,
                          public LogBase<DisplayObjectBase> {
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned CreateFrame;
    union {
        InteractiveObject* pParent;
        DisplayObjectBase* pParentChar;
    };
    float LastHitTestX, LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
public:
    bool Is3D(bool inherit) const;
};

// src: PC_PDB_2019 0x1421e71c0
bool DisplayObjectBase::Is3D(bool inherit) const
{
    bool is3D = pRenNode.GetPtr() && pRenNode.GetPtr()->Is3D();
    if (inherit) {
        if (is3D)
            return true;
        if (pParentChar)
            return pParentChar->Is3D(inherit);
    }
    return is3D;
}
}
}
}   // namespace f4m_1421e71c0

// @f4 0x1421e7240
namespace f4m_1421e7240 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


bool FUN_1421e7240(Object* apArg1)
{
    return (apArg1->m20->m20 == 1);
}
}   // namespace f4m_1421e7240

// @f4 0x1421e7250
namespace f4m_1421e7250 {
bool FUN_1421e7250(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument2 + 0x38);
  while( true ) {
    if (value1 == 0) {
      return 0;
    }
    if (value1 == argument1) break;
    value1 = *(int64_t *)(value1 + 0x38);
  }
  return 1;
}
}   // namespace f4m_1421e7250

// @f4 0x1421e7280
namespace f4m_1421e7280 {
struct RefCounted_1421e7280
{
    uint64_t unk00;
    uint64_t refCount;
};

RefCounted_1421e7280* FUN_1421e6400();
bool FUN_1421ce600(RefCounted_1421e7280* object);
void FUN_142141350(RefCounted_1421e7280* object);

bool FUN_1421e7280()
{
    RefCounted_1421e7280* object = FUN_1421e6400();
    if (object != 0)
        ++object->refCount;

    bool result = FUN_1421ce600(object);

    if (object != 0 && --object->refCount == 0)
        FUN_142141350(object);

    return result;
}
}   // namespace f4m_1421e7280

// @f4 0x1421e7300
namespace f4m_1421e7300 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421e7300()
{
    return false;
}
}   // namespace f4m_1421e7300

// @f4 0x1421e7310
namespace f4m_1421e7310 {
// virtual bool Scaleform::GFx::DisplayObjectBase::IsVerboseAction() const
// src: PC_PDB_2019 0x1421e7310
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad[0x2f80];
    unsigned int Flag0 : 2;
    unsigned int VerboseAction : 1;
    bool IsVerboseAction() const { return VerboseAction; }
};

struct MovieDefRootNode;
class ASMovieRootBase
{
public:
    char pad[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase
{
public:
    virtual bool IsVerboseAction() const;
    char pad[0x18];
    ASMovieRootBase* pASRoot;
    char pad2[0x10];
    DisplayObjectBase* pParent;
    char pad3[0x6a - 0x40];
    unsigned short Flags2;
    bool IsTopLevel() const { return ((Flags2 >> 7) & 1) != 0; }

    MovieImpl* GetMovieImpl() const
    {
        const DisplayObjectBase* p = this;
        while (p)
        {
            if (p->IsTopLevel())
                return p->pASRoot->pMovieImpl;
            p = p->pParent;
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x1421e7310
bool DisplayObjectBase::IsVerboseAction() const
{
    return GetMovieImpl()->IsVerboseAction();
}

}}
}   // namespace f4m_1421e7310

// @f4 0x1421e7350
namespace f4m_1421e7350 {
// src: PC_PDB_2019 0x1421e7350

namespace Scaleform
{
namespace GFx
{

class MovieImpl
{
public:
    bool IsVerboseAction() const;

    unsigned char m_unk0000[0x2f80];  // 0x0000
    unsigned long Flags;              // 0x2f80
};

}  // namespace GFx
}  // namespace Scaleform

bool Scaleform::GFx::MovieImpl::IsVerboseAction() const
{
    return (Flags >> 2) & 1;
}
}   // namespace f4m_1421e7350

// @f4 0x1421e7360
namespace f4m_1421e7360 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421e7360()
{
    return true;
}
}   // namespace f4m_1421e7360

// @f4 0x1421e7370
namespace f4m_1421e7370 {
namespace Scaleform {
class WeakPtrProxy;
class RefCountWeakSupportImpl {
    int refCount;
    WeakPtrProxy* weakProxy;
public:
    virtual ~RefCountWeakSupportImpl();
};
namespace GFx {
template<class T> class LogBase {
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
};
class MovieImpl {
public:
    bool SuppressesActionErrors() const {
        const unsigned flags = *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x2f80);
        return (flags & 0x40) != 0;
    }
};
class ASMovieRootBase {
public:
    MovieImpl* GetMovieImpl() const {
        return *reinterpret_cast<MovieImpl* const*>(reinterpret_cast<const char*>(this) + 0x10);
    }
};
class InteractiveObject;
class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase> {
    ASMovieRootBase* movieRoot;
    InteractiveObject* GetParent() const {
        return *reinterpret_cast<InteractiveObject* const*>(reinterpret_cast<const char*>(this) + 0x38);
    }
    bool IsInteractiveObject() const {
        return (*reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x6a) & 0x80) != 0;
    }
    MovieImpl* FindMovie() const;
public:
    virtual bool IsVerboseActionErrors() const;
};
class InteractiveObject : public DisplayObjectBase {};

inline MovieImpl* DisplayObjectBase::FindMovie() const
{
    const DisplayObjectBase* object = this;
    while (object) {
        if (object->IsInteractiveObject())
            return object->movieRoot->GetMovieImpl();
        object = object->GetParent();
    }
    return 0;
}

// src: PC_PDB_2019 0x1421e7370
bool DisplayObjectBase::IsVerboseActionErrors() const
{
    return !FindMovie()->SuppressesActionErrors();
}
}}
}   // namespace f4m_1421e7370

// @f4 0x1421e7970
namespace f4m_1421e7970 {
struct Vec2_1421e7970 {
    float x; 
    float y; 
};

struct Vec3_1421e7970 {
    float x; 
    float y; 
    float z; 
};

void FUN_1421e73c0(void* self, void* out, Vec3_1421e7970* vec);

void* FUN_1421e7970(void* self, void* out, const Vec2_1421e7970* src)
{
    Vec3_1421e7970 vec;
    vec.x = src->x;
    vec.y = src->y;
    vec.z = 0.0f;
    FUN_1421e73c0(self, out, &vec);
    return out;
}
}   // namespace f4m_1421e7970

// @f4 0x1421e79f0
namespace f4m_1421e79f0 {
// src: PC_PDB_2019 0x1421e79f0

namespace Scaleform
{
namespace GFx
{
class EventId;

class DisplayObject
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();

    virtual bool OnEvent(const EventId& id);

private:
    // The object's state block is not described by the shared headers; the slot
    // number below selects where the event is handled.
    unsigned char m_state[0x65];
    unsigned char m_dispatchSlot;
};
}
}

bool Scaleform::GFx::DisplayObject::OnEvent(const EventId& id)
{
    if (m_dispatchSlot)
    {
        DisplayObject* target = (DisplayObject*)((char*)this + (size_t)m_dispatchSlot * 4);
        return target->OnEvent(id);
    }
    return false;
}
}   // namespace f4m_1421e79f0

// @f4 0x1421e7a10
namespace f4m_1421e7a10 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421e7a10()
{
    return false;
}
}   // namespace f4m_1421e7a10

// @f4 0x1421e7a20
namespace f4m_1421e7a20 {
// src: PC_PDB_2019 0x1421e7a20

namespace Scaleform
{
namespace GFx
{
class DisplayObject
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();

    virtual void OnEventLoad();

private:
    unsigned char m_state[0x62];
    unsigned short m_flags;
    unsigned char m_gap;
    unsigned char m_dispatchSlot;
};
}
}

void Scaleform::GFx::DisplayObject::OnEventLoad()
{
    m_flags = (unsigned short)(m_flags | 0x2000);
    if (m_dispatchSlot)
    {
        DisplayObject* target = (DisplayObject*)((char*)this + 4 * (size_t)m_dispatchSlot);
        target->OnEventLoad();
    }
}
}   // namespace f4m_1421e7a20

// @f4 0x1421e7a50
namespace f4m_1421e7a50 {
struct FlagsObject_1421e7a50
{
    uint8_t unk00[0x6a];
    uint16_t flags;      
};

void FUN_1421e7a50(FlagsObject_1421e7a50* object)
{
    object->flags |= 0x2000;
}
}   // namespace f4m_1421e7a50

// @f4 0x1421e7a60
namespace f4m_1421e7a60 {
typedef void (*Callback1V)(uint64_t);
extern void FUN_1421e7ab0(void);

void FUN_1421e7a60(int64_t argument1)
{
  uint8_t value1;

  FUN_1421e7ab0();
  if (*(int64_t *)(argument1 + 0x70) != 0) {
    *(uint64_t *)(*(int64_t *)(argument1 + 0x70) + 8) = 0;
  }
  value1 = *(uint8_t *)(argument1 + 0x6d);
  if (value1 == 0) {
    return;
  }
                     ((Callback1V)(*(uint64_t *)(*(int64_t *)(argument1 + (uint64_t)value1 * 4) + 0x50)))((uint64_t)(argument1 + (uint64_t)value1 * 4));
  return;
}
}   // namespace f4m_1421e7a60

// @f4 0x1421e7ab0
namespace f4m_1421e7ab0 {
namespace Scaleform {
namespace Render {
class TreeNode;
class TreeContainer;
class FilterSet;
class Context;
template <class T> class Matrix2x4;
template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Point;
template <class T> class Rect;
enum BlendMode : int;
} // namespace Render
template <class T> class Ptr;
namespace GFx {
class DisplayObjectBase;
class InteractiveObject;
class FontManager;
class MovieDefImpl;
class CharacterDef;
class MovieImpl {
  public:
    void RemoveTopmostLevelCharacter(DisplayObjectBase* character);
};
class ASMovieRootBase {
  public:
    void* vtable;
    int refCount;
    MovieImpl* movieImpl;
    MovieImpl* GetMovieImpl() const { return movieImpl; }
};
class EventId {
  public:
    enum { Event_Unload = 4 };
    unsigned Id, WcharCode, KeyCode;
    union {
        unsigned char AsciiCode, ButtonId;
        unsigned TouchID;
    };
    unsigned char RollOverCnt;
    signed char ControllerIndex;
    unsigned char KeysState;
    signed char MouseWheelDelta;
    EventId(unsigned id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), KeysState(0),
          MouseWheelDelta(0) {
        ControllerIndex = -1;
    }
};
class DisplayObjectBase {
    typedef Render::Matrix2x4<float> Matrix;
    typedef Render::Matrix3x4<float> Matrix3F;
    typedef Render::Matrix4x4<float> Matrix4F;
    typedef Render::Point<float> PointF;
    typedef Render::Rect<float> RectF;
    enum TopMostResult : int;
    struct TopMostDescr;
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::Context&) const = 0;
    virtual const Matrix& GetMatrix() const;
    virtual void SetMatrix(const Matrix&);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void SetMatrix3D(const Matrix3F&);
    virtual bool GetProjectionMatrix3D(Matrix4F*, bool) const;
    virtual void SetProjectionMatrix3D(const Matrix4F&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Matrix3F*, bool) const;
    virtual void SetViewMatrix3D(const Matrix3F&);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const RectF&);
    virtual void PropagateScale9GridExists();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(PointF);
    virtual PointF GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Render::FilterSet*);
    virtual const Render::FilterSet* GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
    virtual void ForceShutdown();
    virtual RectF GetBounds(const Matrix&) const;
    virtual RectF GetRectBounds(const Matrix&) const;
    virtual bool PointTestLocal(const PointF&, unsigned char) const;
    virtual TopMostResult GetTopMostMouseEntity(const PointF&, TopMostDescr*);
    virtual CharacterDef* GetCharacterDef() const = 0;
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual FontManager* GetFontManager() const;
    virtual InteractiveObject* GetTopParent(bool) const;
    virtual Render::TreeContainer* GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame(bool, float);
    virtual bool OnEvent(const EventId&);
    virtual void OnEventLoad();
    virtual bool OnUnloading();
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    union {
        InteractiveObject* pParent;
        DisplayObjectBase* pParentChar;
    };
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    void* pGeomData;
    void* pPerspectiveData;
    void* pIndXFormData;
    unsigned short ClipDepth, Flags;
    void SetUnloading(bool value = true) { value ? (Flags |= 0x1000) : (Flags &= ~0x1000); }
    bool IsTopmostLevelFlagSet() const { return (Flags & 2) != 0; }
    bool IsUnloaded() const { return (Flags & 16) != 0; }
    bool IsInteractiveObject() const { return (Flags & 128) != 0; }
    InteractiveObject* GetParent() const { return pParent; }
    const InteractiveObject* CharToInteractiveObject_Unsafe() const;
    MovieImpl* FindMovieImpl() const;
    friend class InteractiveObject;

  protected:
    virtual void OnEventUnload();
};
class InteractiveObject : public DisplayObjectBase {
  public:
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
};
inline const InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe() const {
    return static_cast<const InteractiveObject*>(this);
}
inline MovieImpl* DisplayObjectBase::FindMovieImpl() const {
    const DisplayObjectBase* node = this;
    while (node && !node->IsInteractiveObject())
        node = node->GetParent();
    if (node)
        return node->CharToInteractiveObject_Unsafe()->GetMovieImpl();
    return nullptr;
}
// src: PC_PDB_2019 0x1421e7ab0
void DisplayObjectBase::OnEventUnload() {
    SetUnloading();
    if (IsTopmostLevelFlagSet())
        FindMovieImpl()->RemoveTopmostLevelCharacter(this);
    if (!IsUnloaded()) {
        OnEvent(EventId::Event_Unload);
        Flags |= 0x10;
    }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e7ab0

// @f4 0x1421e7b40
namespace f4m_1421e7b40 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421e7b40()
{
    return true;
}
}   // namespace f4m_1421e7b40

// @f4 0x1421e7d20
namespace f4m_1421e7d20 {
struct ChildList;
struct Group;
struct Child;
struct Item;

Item* FUN_1422057b0(ChildList* list, Child* child);
void FUN_1422070b0(ChildList* list, Group* group, Item* item);
void FUN_1422065a0(ChildList* list, Group* group, Item* item);

// src: reasoned name
struct ChildList {
    char unknown000[8];
};

// src: reasoned name
struct Group {
    char unknown000[0x6a];
    uint16_t flags;
    char unknown06c[0xd8 - 0x6c];
    ChildList children;

    bool IsGroup() const { return (flags >> 9) & 1; }
    Group* AsGroup() { return IsGroup() ? this : 0; }
};

// src: reasoned name
struct Child {
    char unknown000[0x38];
    Group* parent;
    char unknown040[0x28];
    uint16_t pending;
};

// Flushes a child's pending change into its parent group.  src: reasoned name
void FUN_1421e7d20(Child* child)
{
    if (!child->pending)
        return;
    Group* group = child->parent ? child->parent->AsGroup() : 0;
    if (group) {
        Item* item = FUN_1422057b0(&group->children, child);
        FUN_1422070b0(&group->children, group, item);
        child->pending = 0;
        FUN_1422065a0(&group->children, group, item);
        return;
    }
    child->pending = 0;
}
}   // namespace f4m_1421e7d20

// @f4 0x1421e7de0
namespace f4m_1421e7de0 {
struct RefCounted_1421e3eb0;

struct RefObject_1421e7de0
{
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    int32_t refCount;                  
};

struct Source_1421e7de0
{
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    void* unk18;                       
    void* unk20;                       
    void* unk28;                       
    void* unk30;                       
    void* unk38;                       
    RefObject_1421e7de0 embedded;      
};

struct Self_1421e7de0
{
    void* unk00;                       
    void* unk08;                       
    RefObject_1421e7de0* first;        
    RefObject_1421e7de0* second;       
};
void FUN_1421aca00(RefCounted_1421e3eb0*);

void FUN_1421e7de0(Self_1421e7de0* self, Source_1421e7de0* source)
{
    RefObject_1421e7de0* object = &source->embedded;
    object->refCount += 2;
    RefObject_1421e7de0* oldFirst = self->first;
    if (--oldFirst->refCount == 0)
        FUN_1421aca00((RefCounted_1421e3eb0*)oldFirst);
    self->first = object;
    if (--object->refCount == 0)
        FUN_1421aca00((RefCounted_1421e3eb0*)object);
    object = self->first;
    ++object->refCount;
    RefObject_1421e7de0* oldSecond = self->second;
    if (--oldSecond->refCount == 0)
        FUN_1421aca00((RefCounted_1421e3eb0*)oldSecond);
    self->second = object;
}
}   // namespace f4m_1421e7de0

// @f4 0x1421e7e40
namespace f4m_1421e7e40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class DisplayObject;

struct Resolver
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual DisplayObject* unknown040(const void* handle);
};

struct MovieImpl
{
    uint8_t unknown000[0x18];
    Resolver* resolver;
};

struct CharacterHandle
{
    uint8_t unknown000[8];
    DisplayObject* character;
    uint8_t unknown010[8];
    uint8_t unknown018[8];
};

}
}

Scaleform::GFx::DisplayObject* FUN_1421e7e40(
    Scaleform::GFx::CharacterHandle const* handle,
    Scaleform::GFx::MovieImpl* movie)
{
    if (handle->character != nullptr)
        return handle->character;
    return movie->resolver->unknown040(&handle->unknown018);
}
}   // namespace f4m_1421e7e40

// @f4 0x1421e7e60
namespace f4m_1421e7e60 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }

    // Multiplies m in before this matrix (this = this * m).
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    Matrix2x4& PrependScaling(T sx, T sy)
    {
        return Prepend(Scaling(sx, sy));
    }

    void SetIdentity()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    void SetInverse(const Matrix2x4& m);

    void Invert()
    {
        Matrix2x4 m(*this);
        SetInverse(m);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 m(*this);
        m.Invert();
        return m;
    }

    // The matrix rotating by angle radians.
    // src: PC_PDB_2019 0x1421e7e60
    static Matrix2x4 Rotation(T angle)
    {
        T cosAngle = cosf(angle);
        T sinAngle = sinf(angle);
        return Matrix2x4(cosAngle, -sinAngle, 0, sinAngle, cosAngle, 0);
    }

    T M[2][4];
};

template Matrix2x4<float> Matrix2x4<float>::Rotation(float angle);

}
}
}   // namespace f4m_1421e7e60

// @f4 0x1421e7ed0
namespace f4m_1421e7ed0 {
namespace Scaleform { namespace Render {

template <class T>
struct Matrix3x4Data
{
    T M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    Matrix3x4() { memset(this->M, 0, sizeof(this->M)); }
    static Matrix3x4<T> RotationX(T angle);
};

// src: PC_PDB_2019 0x1421e7ed0
template <>
Matrix3x4<float> Matrix3x4<float>::RotationX(float angle)
{
    Matrix3x4<float> m;
    float c = cosf(angle);
    float s = sinf(angle);
    m.M[0][0] = 1;
    m.M[0][1] = 0;
    m.M[1][0] = 0;
    m.M[1][1] = c;
    m.M[2][0] = 0;
    m.M[0][2] = 0;
    m.M[2][1] = s;
    m.M[2][2] = c;
    m.M[1][2] = -s;
    return m;
}

} }
}   // namespace f4m_1421e7ed0

// @f4 0x1421e7f50
namespace f4m_1421e7f50 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix3x4
{
public:
    void Clear() { memset(M, 0, sizeof(M)); }

    // The matrix rotating by angle radians about the y axis.
    // src: PC_PDB_2019 0x1421e7f50
    static Matrix3x4 RotationY(T angle)
    {
        Matrix3x4 m;
        m.Clear();
        T cosAngle = cosf(angle);
        T sinAngle = sinf(angle);
        m.M[0][0] = cosAngle;
        m.M[1][0] = 0;
        m.M[2][0] = -sinAngle;
        m.M[0][1] = 0;
        m.M[1][1] = 1;
        m.M[2][1] = 0;
        m.M[0][2] = sinAngle;
        m.M[1][2] = 0;
        m.M[2][2] = cosAngle;
        return m;
    }

    T M[3][4];
};

template Matrix3x4<float> Matrix3x4<float>::RotationY(float angle);

}
}
}   // namespace f4m_1421e7f50

// @f4 0x1421e7fd0
namespace f4m_1421e7fd0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix3x4
{
public:
    void Clear() { memset(M, 0, sizeof(M)); }

    // The matrix rotating by angle radians about the z axis.
    // src: PC_PDB_2019 0x1421e7fd0
    static Matrix3x4 RotationZ(T angle)
    {
        Matrix3x4 m;
        m.Clear();
        T cosAngle = cosf(angle);
        T sinAngle = sinf(angle);
        m.M[0][0] = cosAngle;
        m.M[1][0] = sinAngle;
        m.M[2][0] = 0;
        m.M[0][1] = -sinAngle;
        m.M[1][1] = cosAngle;
        m.M[2][1] = 0;
        m.M[0][2] = 0;
        m.M[1][2] = 0;
        m.M[2][2] = 1;
        return m;
    }

    T M[3][4];
};

template Matrix3x4<float> Matrix3x4<float>::RotationZ(float angle);

}
}
}   // namespace f4m_1421e7fd0
