#include "NiPoint3A.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <intrin.h>

class TESObjectREFR;
class NiAVObject;
class NiExtraData;

extern void FUN_141b41e60(BSFixedString *self);   // BSFixedString::~BSFixedString (not in the PDB mapping; named from the call site)

extern const float DAT_142c48d60;   // the pool constant 1.0f, bound by address
extern BSFixedString DAT_146542bc0;   // the connect-point extra data key GetExtraData is asked for, bound by address

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiTransform {
public:
    NiTransform() { m_fScale = DAT_142c48d60; }
    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

namespace BSConnectPoint {
class Parent {
public:
    long uiRefCount;   // 0x00 (BSIntrusiveRefCounted)
    BSFixedString strParent;    // 0x08
    BSFixedString strName;      // 0x10
    NiQuaternion kRotation;     // 0x18
    NiPoint3 kTranslation;      // 0x28
    ~Parent() {
        FUN_141b41e60(&strName);
        FUN_141b41e60(&strParent);
    }
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};
}

// BSTSmartPointer with its intrusive reference policy (bssystem/bstsmartpointer.h). The kit's
// BSTSmartPointer_BSConnectPoint_Parent_... header is layout only (no destructor or assignment), so this is a
// private stand-in with the same layout (one pointer, 0x8) and the same mangled name.
template<class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T *apObj) { _InterlockedIncrement(&apObj->uiRefCount); }
    // __forceinline: the game inlines every release (deleting destructor included); a plain inline stays out of line
    static __forceinline void Release(T *apObj) {
        if (_InterlockedDecrement(&apObj->uiRefCount) == 0)
            delete apObj;
    }
};

template<class T, template<class> class RM> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T *p = pPtr;
        if (p)
            RM<T>::Release(p);
    }
    BSTSmartPointer &operator=(const BSTSmartPointer &arRhs) {
        T *pNew = arRhs.pPtr;
        if (pNew != pPtr) {
            T *pOld = pPtr;
            if (pNew)
                RM<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RM<T>::Release(pOld);
        }
        return *this;
    }
    operator T *() const { return pPtr; }
    T *operator->() const { return pPtr; }
    T *pPtr;
};

typedef BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> ParentPtr;

namespace BSConnectPoint {
class Parents {
public:
    ParentPtr FindMatch(const BSFixedString &arName, const char *apSuffix) const;   // 0x141d67a30
};
}

extern NiExtraData *FUN_141b97a10(const NiAVObject *self, const BSFixedString &kKey);   // NiObjectNET::GetExtraData
extern void FUN_140408850(const TESObjectREFR *self, NiTransform &arOutTransform);   // TESObjectREFR::GetTransform
extern void FUN_1401a27b0(const NiQuaternion *self, NiMatrix3 &rot);   // NiQuaternion::ToRotation
extern bool FUN_141b926f0(const NiMatrix3 *self, float &rfZAngle, float &rfXAngle, float &rfYAngle);   // NiMatrix3::ToEulerAnglesZXY

// TESObjectREFR::Get3D, virtual slot 0x460 (the kit TESObjectREFR has no virtual list)
static inline NiAVObject *Get3D(const TESObjectREFR &arRefr)
{
    return (*(NiAVObject *(***)(const TESObjectREFR *))&arRefr)[0x460 / 8](&arRefr);
}

// @f4-second-body 0x1401fe3e0
bool FUN_1401fe3e0(const TESObjectREFR &arRefr, const BSFixedString &arString, ParentPtr &arspPoint)
{
    // `anonymous namespace'::GetSpecialSnapPoint (same unit), proven EQUAL at its own address; p3D and pParents are
    // not PDB locals: the game's source reaches them through inline calls the PDB does not list
    bool bResult = false;
    NiAVObject *p3D = Get3D(arRefr);
    if (p3D) {
        const BSConnectPoint::Parents *pParents = (const BSConnectPoint::Parents *)FUN_141b97a10(p3D, DAT_146542bc0);
        if (pParents) {
            ParentPtr ppoint = pParents->FindMatch(arString, 0);
            if (ppoint) {
                arspPoint = ppoint;
                bResult = true;
            }
        }
    }
    return bResult;
}

// The engine's SSE vector arithmetic (its NiPoint3A holds an __m128 in this build; the kit's NiPoint3A is the plain
// 16-byte layout without alignment or operators, so the SIMD value is a separate stand-in, not a copy of NiPoint3A)
// The aligned stand-in carries NiPoint3A's members the kit lacks: the NiPoint3 -> NiPoint3A conversion as a
// constructor and the SSE operators as members.
struct __declspec(align(16)) SimdPoint : public NiPoint3A {
    SimdPoint() {}
    SimdPoint(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; }
    SimdPoint(__m128 v) { _mm_store_ps(&x, v); }
    __m128 Get() const { return _mm_load_ps(&x); }
    SimdPoint operator+(const SimdPoint &b) const { return SimdPoint(_mm_add_ps(Get(), b.Get())); }
    SimdPoint operator*(float s) const { return SimdPoint(_mm_mul_ps(Get(), _mm_set_ps1(s))); }
};
static inline SimdPoint operator*(const NiMatrix3 &m, const NiPoint3 &p)
{
    SimdPoint r;
    r.x = p.x * m.m_pEntry[0][0] + p.y * m.m_pEntry[1][0] + p.z * m.m_pEntry[2][0];
    r.y = p.x * m.m_pEntry[0][1] + p.y * m.m_pEntry[1][1] + p.z * m.m_pEntry[2][1];
    r.z = p.x * m.m_pEntry[0][2] + p.y * m.m_pEntry[1][2] + p.z * m.m_pEntry[2][2];
    return r;
}
// Gamebryo's NiTransform point transform, in its own operand order: ((rotate * point) * scale) + translate
static inline SimdPoint operator*(const NiTransform &t, const NiPoint3 &p)
{
    return (t.m_Rotate * p) * t.m_fScale + SimdPoint(t.m_Translate);
}
// NiPoint3A -> NiPoint3 assignment. The vector is taken by value: the game keeps that parameter copy as a second
// 16-byte store of the sum ([rbp-0x40] beside the result at [rbp-0x50]).
static inline void Assign(NiPoint3 &arOut, SimdPoint a)
{
    __m128 v = a.Get();
    arOut.x = _mm_cvtss_f32(v);
    arOut.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
    arOut.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
}

// src: PC_PDB_2019 0x1401fe710
// (the game's function is in an anonymous namespace; written at file scope so it is emitted)
bool GetSpecialCoordinate(const TESObjectREFR &arRefr, const BSFixedString &arString, NiPoint3 &arCoordinate, float *apZRotation)
{
    ParentPtr ppoint;
    bool bResult = FUN_1401fe3e0(arRefr, arString, ppoint);
    if (bResult && ppoint) {
        NiTransform krefrTransform;
        FUN_140408850(&arRefr, krefrTransform);
        Assign(arCoordinate, krefrTransform * ppoint->kTranslation);
        if (apZRotation) {
            NiMatrix3 rot;
            FUN_1401a27b0(&ppoint->kRotation, rot);
            float ry, rx;
            FUN_141b926f0(&rot, *apZRotation, rx, ry);
        }
    }
    return bResult;
}
