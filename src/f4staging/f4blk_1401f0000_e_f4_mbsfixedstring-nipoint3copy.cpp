// src/f4staging/f4blk_1401f0000_e_f4_mbsfixedstring-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1401fe530
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1401fe530 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    NiPoint3A(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
    const NiPoint3A& operator=(const __m128& kV) { _mm_store_ps(&x, kV); return *this; }
    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const
    {
        return NiPoint3A(_mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(fScalar)));
    }

    NiPoint3A operator+(const NiPoint3A& pt) const
    {
        return NiPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
    }

    float pad_000c;
};

class NiMatrix3
{
public:
    // Q14: accumulate each component with += and y's middle term first to match VC++ 2012 scheduling
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        NiPoint3A kResult;
        float fX = m_pEntry[0].v.x * pt.x;
        fX += m_pEntry[1].v.x * pt.y;
        fX += m_pEntry[2].v.x * pt.z;
        float fY = m_pEntry[1].v.y * pt.y;
        fY += m_pEntry[0].v.y * pt.x;
        fY += m_pEntry[2].v.y * pt.z;
        float fZ = m_pEntry[0].v.z * pt.x;
        fZ += m_pEntry[1].v.z * pt.y;
        fZ += m_pEntry[2].v.z * pt.z;
        kResult.x = fX;
        kResult.y = fY;
        kResult.z = fZ;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    // Q14: outer NiPoint3A copy reproduces the game's extra aligned temp store when inlined
    NiPoint3A operator*(const NiPoint3& kPoint) const
    {
        return NiPoint3A((m_Rotate * kPoint) * m_fScale + NiPoint3A(m_Translate));
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiExtraData;

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    NiExtraData* GetExtraData(const BSFixedString& arName) const;

    unsigned int m_uiRefCount; // 0x08
    unsigned int uiPad0C;      // 0x0C
    BSFixedString m_kName;     // 0x10
    void* m_spControllers;     // 0x18
    void* m_extra;             // 0x20
};

class NiAVObject : public NiObjectNET
{
public:
    void* m_parent;        // 0x28
    NiTransform m_local;   // 0x30
    NiTransform m_world;   // 0x70
    NiBound m_kWorldBound; // 0xB0
};

struct BSIntrusiveRefCounted
{
public:
    unsigned int IncRef()
    {
        return static_cast<unsigned int>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)));
    }
    unsigned int DecRef()
    {
        return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)));
    }

protected:
    ~BSIntrusiveRefCounted() {}

public:
    unsigned int uiRefCount;
};

namespace BSConnectPoint
{
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString kParent; // 0x08
        BSFixedString kName;   // 0x10
        float fRotW;           // 0x18
        float fRotX;           // 0x1C
        float fRotY;           // 0x20
        float fRotZ;           // 0x24
        NiPoint3 kPos;         // 0x28
        float fScale;          // 0x34
    };
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        apObj->IncRef();
    }
    static unsigned int Release(T* apObj)
    {
        return apObj->DecRef();
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && RefManager<T>::Release(pPtr) == 0)
        {
            T* p = pPtr;
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            T* pOld = pPtr;
            if (arOther.pPtr)
                RefManager<T>::Acquire(arOther.pPtr);
            pPtr = arOther.pPtr;
            if (pOld && RefManager<T>::Release(pOld) == 0)
            {
                pOld->~T();
                MemoryManager::Instance().Deallocate(pOld, false);
            }
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSConnectPoint
{
    class Parents
    {
    public:
        BSTSmartPointer<Parent> FindMatch(const BSFixedString& arName, const char* apParent) const;
    };
}

class TESObjectREFR
{
public:
    virtual void vfunc000(); virtual void vfunc001(); virtual void vfunc002(); virtual void vfunc003();
    virtual void vfunc004(); virtual void vfunc005(); virtual void vfunc006(); virtual void vfunc007();
    virtual void vfunc008(); virtual void vfunc009(); virtual void vfunc010(); virtual void vfunc011();
    virtual void vfunc012(); virtual void vfunc013(); virtual void vfunc014(); virtual void vfunc015();
    virtual void vfunc016(); virtual void vfunc017(); virtual void vfunc018(); virtual void vfunc019();
    virtual void vfunc020(); virtual void vfunc021(); virtual void vfunc022(); virtual void vfunc023();
    virtual void vfunc024(); virtual void vfunc025(); virtual void vfunc026(); virtual void vfunc027();
    virtual void vfunc028(); virtual void vfunc029(); virtual void vfunc030(); virtual void vfunc031();
    virtual void vfunc032(); virtual void vfunc033(); virtual void vfunc034(); virtual void vfunc035();
    virtual void vfunc036(); virtual void vfunc037(); virtual void vfunc038(); virtual void vfunc039();
    virtual void vfunc040(); virtual void vfunc041(); virtual void vfunc042(); virtual void vfunc043();
    virtual void vfunc044(); virtual void vfunc045(); virtual void vfunc046(); virtual void vfunc047();
    virtual void vfunc048(); virtual void vfunc049(); virtual void vfunc050(); virtual void vfunc051();
    virtual void vfunc052(); virtual void vfunc053(); virtual void vfunc054(); virtual void vfunc055();
    virtual void vfunc056(); virtual void vfunc057(); virtual void vfunc058(); virtual void vfunc059();
    virtual void vfunc060(); virtual void vfunc061(); virtual void vfunc062(); virtual void vfunc063();
    virtual void vfunc064(); virtual void vfunc065(); virtual void vfunc066(); virtual void vfunc067();
    virtual void vfunc068(); virtual void vfunc069(); virtual void vfunc070(); virtual void vfunc071();
    virtual void vfunc072(); virtual void vfunc073(); virtual void vfunc074(); virtual void vfunc075();
    virtual void vfunc076(); virtual void vfunc077(); virtual void vfunc078(); virtual void vfunc079();
    virtual void vfunc080(); virtual void vfunc081(); virtual void vfunc082(); virtual void vfunc083();
    virtual void vfunc084(); virtual void vfunc085(); virtual void vfunc086(); virtual void vfunc087();
    virtual void vfunc088(); virtual void vfunc089(); virtual void vfunc090(); virtual void vfunc091();
    virtual void vfunc092(); virtual void vfunc093(); virtual void vfunc094(); virtual void vfunc095();
    virtual void vfunc096(); virtual void vfunc097(); virtual void vfunc098(); virtual void vfunc099();
    virtual void vfunc100(); virtual void vfunc101(); virtual void vfunc102(); virtual void vfunc103();
    virtual void vfunc104(); virtual void vfunc105(); virtual void vfunc106(); virtual void vfunc107();
    virtual void vfunc108(); virtual void vfunc109(); virtual void vfunc110(); virtual void vfunc111();
    virtual void vfunc112(); virtual void vfunc113(); virtual void vfunc114(); virtual void vfunc115();
    virtual void vfunc116(); virtual void vfunc117(); virtual void vfunc118(); virtual void vfunc119();
    virtual void vfunc120(); virtual void vfunc121(); virtual void vfunc122(); virtual void vfunc123();
    virtual void vfunc124(); virtual void vfunc125(); virtual void vfunc126(); virtual void vfunc127();
    virtual void vfunc128(); virtual void vfunc129(); virtual void vfunc130(); virtual void vfunc131();
    virtual void vfunc132(); virtual void vfunc133(); virtual void vfunc134(); virtual void vfunc135();
    virtual void vfunc136(); virtual void vfunc137(); virtual void vfunc138(); virtual void vfunc139();
    virtual NiAVObject* Get3D() const;

    void GetTransform(NiTransform& arTransform) const;

    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    void* pParentCell;  // 0xB8
    NiPoint3A Angle;    // 0xC0
    NiPoint3A Location; // 0xD0
};

extern BSFixedString DAT_1458d5458;
extern BSFixedString DAT_146542bc0;

// Q14: GetSpecialSnapPoint lives in Workshop.cpp right above CalcPreferredGrabPtWS; its body lets VC++ 2012
// prove sprecenterPt does not escape across GetTransform and Get3D, hoisting its pointer load into rbx.
// @f4-second-body 0x1401fe3e0
bool FUN_1401fe3e0(const TESObjectREFR& arRef, const BSFixedString& arName, BSTSmartPointer<BSConnectPoint::Parent>& arOut)
{
    bool bFound = false;
    NiAVObject* p3D = arRef.Get3D();
    if (p3D)
    {
        BSConnectPoint::Parents* pParents = reinterpret_cast<BSConnectPoint::Parents*>(p3D->GetExtraData(DAT_146542bc0));
        if (pParents)
        {
            BSTSmartPointer<BSConnectPoint::Parent> spMatch = pParents->FindMatch(arName, 0);
            if (spMatch.pPtr)
            {
                arOut = spMatch;
                bFound = true;
            }
        }
    }
    return bFound;
}

namespace
{
    // src: PC_PDB_2019 0x1401fe530
    void CalcPreferredGrabPtWS(const TESObjectREFR& arRef, NiPoint3& arOutGrabPt)
    {
        BSTSmartPointer<BSConnectPoint::Parent> sprecenterPt;
        if (FUN_1401fe3e0(arRef, DAT_1458d5458, sprecenterPt))
        {
            NiTransform krefrTransform;
            arRef.GetTransform(krefrTransform);
            arOutGrabPt = krefrTransform * sprecenterPt->kPos;
        }
        else
        {
            const NiAVObject* p3D = arRef.Get3D();
            arOutGrabPt = p3D ? p3D->m_kWorldBound.m_kCenter : arRef.Location;
        }
    }
}
}   // namespace f4m_1401fe530
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
