// src/f4staging/f4blk_1422e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422e3c60
namespace f4m_1422e3c60 {
// src: Scaleform GFx 4.3.28, Src/GFx/IME/GFx_IMEManager.cpp, IMEManagerBase::StartComposition
// src: PC_PDB_2019 0x1422e3c60

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* DAT_146577eb0;

namespace Scaleform {

typedef unsigned char  UByte;
typedef size_t         UPInt;
typedef __int64        SPInt;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount;  }
    void AddRef() const { RefCount++; }
    void Release() const;
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& r) : pObject(&r) {}
    Ptr(const Ptr<C>& p) : pObject(p.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator=(const Ptr<C>& p) { return SetPtr(p.pObject); }
    const Ptr<C>& SetPtr(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    void Clear() { if (pObject) pObject->Release(); pObject = 0; }
};

class WeakPtrProxy
{
public:
    void AddRef() { RefCount++; }
    void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
    bool IsAlive() const { return (pObject != 0); }
    RefCountNTSImpl* GetObject() const { return pObject; }
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
    int              RefCount;
    RefCountNTSImpl* pObject;
};

template<class C>
class WeakPtr
{
public:
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
    {
        C* pobject = 0;

        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObject();
                if (pobject->GetRefCount() == 0)
                    pobject = 0;
            }
            else
            {
                pProxy.Clear();
            }
        }
        return pobject;
    }
    mutable Ptr<WeakPtrProxy> pProxy;
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void i01(); virtual void i02(); virtual void i03(); virtual void i04(); virtual void i05(); virtual void i06(); virtual void i07(); virtual void i08(); virtual void i09(); virtual void i10(); virtual void i11(); virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15(); virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19(); virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23(); virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27(); virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31(); virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35(); virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39(); virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43(); virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47(); virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51(); virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55(); virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59(); virtual void i60(); virtual void i61(); virtual void i62(); virtual void i63(); virtual void i64(); virtual void i65(); virtual void i66(); virtual void i67(); virtual void i68(); virtual void i69(); virtual void i70(); virtual void i71(); virtual void i72(); virtual void i73(); virtual void i74(); virtual void i75(); virtual void i76(); virtual void i77(); virtual void i78(); virtual void i79(); virtual void i80();
    virtual int GetType() const;
};

class TextField : public InteractiveObject
{
public:
    enum { TextFieldType = 4 };
    bool  IsIMEEnabled() const;
    UPInt GetBeginIndex() const;
    UPInt GetEndIndex() const;
    void  ReplaceTextA(const wchar_t* pnewText, UPInt startPos, UPInt endPos, UPInt len);
    void  SetSelection(SPInt beginIndex, SPInt endIndex);
    void  CreateCompositionString();
};

struct FocusGroupDescr
{
    mutable WeakPtr<InteractiveObject> LastFocused;
    char                               pad[0x60 - 8];
};

class MovieImpl
{
public:
    char             pad0[0x2978];
    FocusGroupDescr  FocusGroups[1];
    char             pad4[0x2f54 - 0x29d8];
    UByte            FocusGroupIndexes[1];

    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }
    Ptr<InteractiveObject> GetFocusedCharacter(unsigned controllerIdx)
    {
        return Ptr<InteractiveObject>(GetFocusGroup(controllerIdx).LastFocused);
    }
};

class Movie;

class ASIMEManager
{
public:
    char       pad[0x80];
    TextField* pTextField;
    void SetTextFieldPtr(TextField* ptextfield) { pTextField = ptextfield; }
};

class IMEManagerBase : public RefCountVImpl
{
public:
    void StartComposition();
    ASIMEManager* GetASIMEManager() const { return pASIMEManager; }
private:
    char            pad[0x18 - 8];
    ASIMEManager*   pASIMEManager;
    Movie*          pMovie;
    char            pad2[8];
    Ptr<TextField>  pTextField;
    SPInt           CursorPosition;
};

void IMEManagerBase::StartComposition()
{
    if (pMovie)
    {
        Ptr<InteractiveObject> pfocusedCh = ((MovieImpl*)(pMovie))->GetFocusedCharacter(0);
        if (pfocusedCh && pfocusedCh->GetType() == TextField::TextFieldType)
        {
            Ptr<TextField> ptextFld = static_cast<TextField*>(pfocusedCh.GetPtr());
            if (ptextFld->IsIMEEnabled())
            {
                pTextField = ptextFld;
                GetASIMEManager()->SetTextFieldPtr(pTextField);
                UPInt begin = pTextField->GetBeginIndex();
                UPInt end   = pTextField->GetEndIndex();
                pTextField->ReplaceTextA(L"", begin, end, end - begin);

                CursorPosition = begin;
                pTextField->SetSelection(begin, begin);
                pTextField->CreateCompositionString();
            }
        }
    }
}

}}
}   // namespace f4m_1422e3c60
