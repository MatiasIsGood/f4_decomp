// src/f4staging/f4blk_141470000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <math.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14147b410
namespace f4m_14147b410 {
namespace BSScript {
class Object;
struct IObjectHandlePolicy;
}

template <>
class BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> {
public:
    BSScript::Object* pPtr;
};

template <class Sig>
class BSTThreadScrapFunction;

namespace GameScript {
namespace Internal {

class DistanceEventData : public BSIntrusiveRefCounted {
public:
    enum EventType {
        kEventType_LessThan = 0,
        kEventType_GreaterThan = 1
    };

    BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> pObject;
    unsigned __int64 hObj1;
    unsigned __int64 hObj2;
    float fDistanceSq;
    EventType eEventType;

    bool Update(BSScript::IObjectHandlePolicy const& aHandlePolicy, BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const&, TESObjectREFR*, TESObjectREFR*, float, EventType)> const& aSendEventFunctor) const;

private:
    // Q14: GetObjectA only writes through its out-parameter; marking it noalias preserves the game's single load of pobj2Refr across GetDistanceSqFromReference.
    __declspec(noalias) static bool GetObjectA(unsigned __int64 aHandle, BSScript::IObjectHandlePolicy const& aHandlePolicy, TESObjectREFR*& aOutObject);
};

}
}

extern float FUN_14040f6f0(TESObjectREFR const* aSelf, TESObjectREFR const* aRef, bool aAllowDisabled, bool aIgnoreSpace, bool aUse3D);
extern void FUN_14147e4b0(BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const&, TESObjectREFR*, TESObjectREFR*, float, GameScript::Internal::DistanceEventData::EventType)> const* aFunctor, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const& aObject, TESObjectREFR* aObj1, TESObjectREFR* aObj2, float aDistance, GameScript::Internal::DistanceEventData::EventType aEventType);

// src: PC_PDB_2019 0x14147b410
bool GameScript::Internal::DistanceEventData::Update(BSScript::IObjectHandlePolicy const& aHandlePolicy, BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const&, TESObjectREFR*, TESObjectREFR*, float, EventType)> const& aSendEventFunctor) const
{
    TESObjectREFR* pobj1Refr = nullptr;
    TESObjectREFR* pobj2Refr = nullptr;

    if (!GetObjectA(hObj1, aHandlePolicy, pobj1Refr))
        return false;
    if (!GetObjectA(hObj2, aHandlePolicy, pobj2Refr))
        return false;

    float fCurDistanceSq = FLT_MAX;
    if (pobj1Refr && pobj2Refr) {
        fCurDistanceSq = FUN_14040f6f0(pobj1Refr, pobj2Refr, true, false, true);
    } else if (!pobj1Refr && !pobj2Refr) {
        return false;
    }

    if ((eEventType == kEventType_LessThan && fCurDistanceSq != FLT_MAX && fCurDistanceSq <= fDistanceSq) ||
        (eEventType == kEventType_GreaterThan && (fCurDistanceSq == FLT_MAX || fCurDistanceSq >= fDistanceSq))) {
        FUN_14147e4b0(&aSendEventFunctor, pObject, pobj1Refr, pobj2Refr, sqrtf(fCurDistanceSq), eEventType);
        return true;
    }
    return false;
}
}   // namespace f4m_14147b410

// @f4 0x14147b960
namespace f4m_14147b960 {
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142d905d0[];
extern const char DAT_142db5e08[];
extern const char DAT_142db5e18[];
extern const char DAT_142db5e28[];

class BSFixedString {  // src: PDB 1.10.155
public:
    void* pData;  // BSStringPool::Entry*
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const char* aString) throw();
    const char* QString() const throw();
};

namespace BSScript {

struct IObjectHandlePolicy {  // src: PDB 1.10.155
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& aOut) const throw() = 0;
};

}  // namespace BSScript

struct BSStringT1024 {  // src: PDB 1.10.155
    char pMemberString[0x400];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern "C" {
void FUN_1426ec040(void* aObject, char* aBuffer, unsigned int aBufferSize, bool aForce) throw();
void FUN_140550b00(BSStringT1024* aDest, const char* aFormat, const char* a1, const char* a2,
                   const char* a3, const char* a4, double a5) throw();
}

namespace GameScript { namespace Internal {

class DistanceEventData {  // src: PDB 1.10.155
public:
    char base[8];
    void* pObject;
    unsigned __int64 hObj1;
    unsigned __int64 hObj2;
    float fDistanceSq;
    int eEventType;

    void ConvertToLogMessage(const BSScript::IObjectHandlePolicy& aHandlePolicy,
                             BSFixedString& arsMessage) const throw();
};

}}  // namespace GameScript::Internal

// src: PC_PDB_2019 0x14147b960
void GameScript::Internal::DistanceEventData::ConvertToLogMessage(
    const BSScript::IObjectHandlePolicy& aHandlePolicy,
    BSFixedString& arsMessage) const throw()
{
    BSStringT1024 smessageBuffer;
    char sobjectName[0x400];

    void* pPtr = this->pObject;
    if (pPtr != nullptr)
        FUN_1426ec040(pPtr, sobjectName, 0x400, false);
    else
        strcpy_s(sobjectName, 0x400, DAT_142d905d0);

    BSFixedString sobjString1;
    BSFixedString sobjString2;

    aHandlePolicy.ConvertHandleToString(this->hObj1, sobjString1);
    aHandlePolicy.ConvertHandleToString(this->hObj2, sobjString2);

    smessageBuffer.pString = nullptr;
    smessageBuffer.sLen = 0;
    smessageBuffer.sMaxLen = 0;

    float fDistV = sqrtf(this->fDistanceSq);

    const char* v8 = sobjString2.QString();
    const char* v9 = sobjString1.QString();
    const char* v10 = (this->eEventType == 0) ? DAT_142db5e08 : DAT_142db5e18;

    FUN_140550b00(&smessageBuffer, DAT_142db5e28, sobjectName, v9, v8, v10,
                  (double)fDistV);

    arsMessage = (smessageBuffer.pString != nullptr) ? smessageBuffer.pString : (const char*)DAT_142c4bb83;
    smessageBuffer.pString = nullptr;
}
}   // namespace f4m_14147b960
