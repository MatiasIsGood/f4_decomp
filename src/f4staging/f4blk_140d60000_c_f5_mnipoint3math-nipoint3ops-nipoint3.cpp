// src/f4staging/f4blk_140d60000_c_f5_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140d6c9a0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140d6c9a0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

namespace BSVisit { enum BSVisitControl { kContinue, kStop }; }

// src: reasoned name (the engine's intrusive smart pointer; flag-only layout, destructor releases)
template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiTexture : public NiRefObject {};
class NiAVObject;
class BSTempEffect;

// src: reasoned name (BSTArray<BSTempEffect*> as the game walks it: begin/end null for an empty array)
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* p) : pCurrent(p) {}
        T& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& rhs) const { return pCurrent != rhs.pCurrent; }
        T* pCurrent;
    };
    iterator begin() const { T* pFirst = 0; if (size) pFirst = static_cast<T*>(data); return pFirst; }
    iterator end() const { return !size ? 0 : static_cast<T*>(data) + size; }
};

namespace BSDeferredDecal {
    class BSDFDecal {
    public:
        char pad_0000[0x10];
        unsigned __int64 TextureHandles[10];   // 0x10 (BSTextureDB handles)
        char pad_0060[0x40];
        NiPoint3 kPosition;                    // 0xa0
    };
}

class BGSDecalManager {
public:
    BSDeferredDecal::BSDFDecal* GetDecal(BSTempEffect* apEffect) const;   // 0x140182560
    char pad_0000[0x21b8];
    BSTArray<BSTempEffect*> kDecalA;            // 0x21b8
    char pad_21d0[0x8];
    BSTArray<BSTempEffect*> kPermanentDecalA;   // 0x21d8
};
extern BGSDecalManager* DAT_1458d4660;   // BGSDecalManager::pinstanceS (src: pack data_names; no map name)

class PlayerCharacter {
public:
    char pad_0000[0xe00];
    unsigned char ucFlags;   // 0xe00
    bool IsUsingFastTravelLoad() const { return (ucFlags & 0x10) != 0; }
};
extern NiPointer<PlayerCharacter> pPlayer;   // 0x145aa4388

// BSTextureDB::GetTextureFromHandle(NiPointer<NiTexture>&, RHandleType<...>&) (map name; the handle type is not in the kit)
void FUN_141c979c0(NiPointer<NiTexture>& arspTexture, unsigned __int64& arHandle);

class TextureUpdateStage {
public:
    virtual bool Update();
    virtual BSVisit::BSVisitControl Run() = 0;
};
extern float DAT_145ac65a8[2];   // fLevelDistancesDegrade (src: pack data_names; no map name)
extern NiPoint3 DAT_145ac6638;   // src: reasoned name (the position degrade distances are measured from; no map name)

namespace BSShaderProperty {
    class ForEachVisitor {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture* apTexture) = 0;
    };
}
class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor {
public:
    virtual int operator()(NiTexture* apTexture);
    NiAVObject* pPlayer3d;
    NiAVObject* pPlayer3d1stPerson;
    unsigned int uiWantState;
    bool bDegradeAll;
    bool bForceUpgrade;
    bool bNoUpgrade;
    bool bCalculateWantState;
    unsigned int AdditionalDegrade;
};
class ProcessObjectsDecals : public ProcessObjects {
public:
    virtual BSVisit::BSVisitControl Run();
};

// src: PC_PDB_2019 0x140d6c9a0
BSVisit::BSVisitControl ProcessObjectsDecals::Run()
{
    // src: reasoned name (the per-decal step, inlined at both walks in the game)
    struct DecalVisitor {
        ProcessObjectsDecals* pOwner;
        int iResult;
        __forceinline void operator()(BSTempEffect* pEffect) {
            BSDeferredDecal::BSDFDecal* pDecal = DAT_1458d4660->GetDecal(pEffect);
            unsigned int uiLevel = 0;
            if (pPlayer && pPlayer->IsUsingFastTravelLoad())
                uiLevel = 2;
            else {
                float fDistance = (pDecal->kPosition - DAT_145ac6638).Length();
                while (uiLevel < 2 && fDistance > DAT_145ac65a8[uiLevel])
                    ++uiLevel;
            }
            pOwner->uiWantState = uiLevel;
            for (unsigned int i = 0; i < 10 && iResult == 1; ++i) {
                NiPointer<NiTexture> spTexture;
                FUN_141c979c0(spTexture, pDecal->TextureHandles[i]);
                iResult = (*pOwner)(spTexture);
            }
        }
    } kVisitor = { this, 1 };
    for (BSTempEffect* pEffect : DAT_1458d4660->kDecalA) {
        kVisitor(pEffect);
        if (kVisitor.iResult != 1) break;
    }
    if (kVisitor.iResult == 1) {
        for (BSTempEffect* pEffect : DAT_1458d4660->kPermanentDecalA) {
            kVisitor(pEffect);
            if (kVisitor.iResult != 1) break;
        }
    }
    return kVisitor.iResult == 1 ? BSVisit::kContinue : BSVisit::kStop;
}
}   // namespace f4m_140d6c9a0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
