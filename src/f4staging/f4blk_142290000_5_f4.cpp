// src/f4staging/f4blk_142290000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142295ef0
namespace f4m_142295ef0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::OnFocus
// src: PC_PDB_2019 0x142295ef0

namespace Scaleform {

typedef unsigned char      UInt8;
typedef unsigned int       UInt32;
typedef unsigned long long UPInt;
typedef long long          SPInt;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr(const T& r) : pObject(const_cast<T*>(&r)) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator T*() const { return pObject; }
};

namespace Render {

class TreeNode {};
class TreeText : public TreeNode { public: void NotifyLayoutChanged(); };

template<class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template<> class __declspec(align(16)) RectData<float> {
public:
    float x1, y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {
public:
    void SetRect(T a, T b, T c, T d) { x1 = a; y1 = b; x2 = c; y2 = d; }
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(T a, T b, T c, T d) { SetRect(a, b, c, d); }
    Rect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    Rect<T>& operator=(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
};
typedef Rect<float> RectF;

template<class T> class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};
template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};
typedef Matrix2x4<float> Matrix2F;

inline float TwipsToPixels(float x) { return x * 0.05f; }
inline RectF TwipsToPixels(const RectF& x)
{
    return RectF(TwipsToPixels(x.x1), TwipsToPixels(x.y1), TwipsToPixels(x.x2), TwipsToPixels(x.y2));
}

namespace Text {

class StyledText
{
public:
    UPInt GetLength() const;
};

class DocView;
class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void AddDrawCursorInfo();
    virtual bool IsReadOnly() const;
    char     pad[0x8];
    DocView* pDocView;
    char     pad2[0xa0 - 0x18];
    unsigned short Flags;
    bool IsSelectable() const { return (Flags & 0x2) != 0; }
    bool HasCursor() const { return !IsReadOnly(); }
};

class DocView
{
public:
    void SetSelection(UPInt startPos, UPInt endPos, bool highlight = true);
    char           pad0[0x10];
    StyledText*    pStyledText;
    char           pad1[0xd8 - 0x18];
    EditorKitBase* pEditorKit;
    char           pad2[0x148 - 0xe0];
    UInt8          Flags;
    bool HasEditorKit() const { return pEditorKit != 0; }
    EditorKitBase* GetEditorKit() const { return pEditorKit; }
    bool IsMultiline() const { return (Flags & 0x4) != 0; }
    UPInt GetLength() const { return pStyledText->GetLength(); }
};

}
}

namespace GFx {

namespace Text {
class EditorKit : public Render::Text::EditorKitBase
{
public:
    void OnSetFocus();
    void OnKillFocus();
    void ClearSelection();
};
inline void EditorKit::ClearSelection() { pDocView->SetSelection(0, 0); }
}

class InteractiveObject;

enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};

class State : public RefCountVImpl
{
};

class VirtualKeyboardInterface : public State
{
public:
    virtual void OnInputTextfieldFocusIn(bool multiline, const Render::RectF& textBox);
    virtual void OnInputTextfieldFocusOut();
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, State* pstate);
    virtual State* GetStateAddRef(int state) const;
    Ptr<VirtualKeyboardInterface> GetVirtualKeyboardInterface() const
    {
        return *(VirtualKeyboardInterface*) GetStateAddRef(9);
    }
};

class MovieBase
{
public:
    virtual void vm0();
    char pad[8];
};

class MovieImpl : public MovieBase, public StateBag
{
public:
};

class ASRootStandIn
{
public:
    virtual ~ASRootStandIn();
    char       pad[0x8];
    MovieImpl* pMovieImpl;
};

class TextFieldDef
{
public:
    char           pad[0x80];
    unsigned short Flags;
    bool WasStatic() const   { return (Flags & 0x1000) != 0; }
    bool IsReadOnly() const  { return (Flags & 0x8) != 0; }
    bool IsSelectable() const { return (Flags & 0x20) != 0; }
};

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual Render::RectF GetBounds(const Render::Matrix2F& t) const;
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88();
    void GetWorldMatrix(Render::Matrix2F* pmat) const;
    Render::Matrix2F GetWorldMatrix() const { Render::Matrix2F m; GetWorldMatrix(&m); return m; }
    Render::TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }

    char           pad0[0x18];
    ASRootStandIn* pASRoot;
    char           pad1[0xd8 - 0x28];
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum FocusEventType { KillFocus = 0, SetFocus = 1 };
    virtual bool IsFocusEnabled(FocusMovedType fmt = GFx_FocusMovedByKeyboard) const;
    virtual void OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    bool IsInPlayList() const;
    void FUN_1422040a0();
    void AddToPlayList() { FUN_1422040a0(); }
    template <class T> void ModifyOptimizedPlayListLocal();
};

class TextField : public InteractiveObject
{
public:
    enum
    {
        Flags_AlwaysShowSelection = 0x200,
        Flags_NoAutoSelection     = 0x400,
        Flags_ForceOneTimeAdvance = 0x4000
    };

    virtual void OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    void SetSelection(SPInt startIndex, SPInt endIndex);
    void ResetBlink(bool state, bool resetTimer);

    TextFieldDef*          GetTextFieldDef() const { return pDef; }
    GFx::Text::EditorKit*  GetEditorKit() const { return static_cast<GFx::Text::EditorKit*>(pDocument->GetEditorKit()); }
    bool IsSelectable() const
    {
        return (GetEditorKit()) ? GetEditorKit()->IsSelectable() : GetTextFieldDef()->IsSelectable();
    }
    bool IsReadOnly() const
    {
        return (GetEditorKit()) ? GetEditorKit()->IsReadOnly() : GetTextFieldDef()->IsReadOnly();
    }
    bool IsNoAutoSelection() const { return (Flags2 & Flags_NoAutoSelection) != 0; }
    bool DoesAlwaysShowSelection() const { return (Flags2 & Flags_AlwaysShowSelection) != 0; }
    bool IsMultiline() const { return pDocument->IsMultiline(); }
    void SetForceOneTimeAdvance(bool v = true) { (v) ? Flags2 |= Flags_ForceOneTimeAdvance : Flags2 &= (~Flags_ForceOneTimeAdvance); }
    void SetDirtyFlag()
    {
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    TextFieldDef*          pDef;
    Render::Text::DocView* pDocument;
    char                   pad6[0xfc - 0xe8];
    UInt32                 Flags2;
    char                   pad7[0x128 - 0x100];
    unsigned               FocusedControllerIdx;
};

void TextField::OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh,
                        unsigned controllerIdx, FocusMovedType fmt)
{
    if (pDef->WasStatic())
        return;

    if (IsSelectable())
    {
        if (event == InteractiveObject::SetFocus)
        {
            if (!IsNoAutoSelection() && fmt == GFx_FocusMovedByKeyboard)
            {
                UPInt len = pDocument->GetLength();
                SetSelection(0, (SPInt)len);
            }
            FocusedControllerIdx = controllerIdx;
            if (pDocument->HasEditorKit())
            {
                GetEditorKit()->OnSetFocus();
                SetDirtyFlag();

                VirtualKeyboardInterface* vki = GetMovieImpl()->GetVirtualKeyboardInterface();
                if (vki)
                {
                    Render::RectF worldRect = Render::TwipsToPixels(GetBounds(GetWorldMatrix()));
                    vki->OnInputTextfieldFocusIn(IsMultiline(), worldRect);
                }
            }
        }
        else if (event == InteractiveObject::KillFocus)
        {
            FocusedControllerIdx = ~0u;
            if (pDocument->HasEditorKit())
            {
                if (!DoesAlwaysShowSelection())
                    GetEditorKit()->ClearSelection();

                GetEditorKit()->OnKillFocus();
                SetDirtyFlag();

                VirtualKeyboardInterface* vki = GetMovieImpl()->GetVirtualKeyboardInterface();
                if (vki)
                    vki->OnInputTextfieldFocusOut();
            }
        }
    }

    if (!IsReadOnly() || IsSelectable())
    {
        if (event == InteractiveObject::SetFocus)
        {
            ResetBlink(1, 1);
        }
        else
        {
            ResetBlink(0, 0);
        }

        InteractiveObject::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);

        if (pDocument->HasEditorKit() && GetEditorKit()->HasCursor())
        {
            SetForceOneTimeAdvance();
            if (!IsInPlayList())
                AddToPlayList();
            ModifyOptimizedPlayListLocal<TextField>();
        }
    }
    else
    {
        if (event == InteractiveObject::KillFocus || IsFocusEnabled(fmt))
            InteractiveObject::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);
    }
}

}
}
}   // namespace f4m_142295ef0
