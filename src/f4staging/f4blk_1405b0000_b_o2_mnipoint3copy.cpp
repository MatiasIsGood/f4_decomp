// src/f4staging/f4blk_1405b0000_b_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

// @f4 0x1405bb310
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1405bb310 {
// src: PC_PDB_2019 0x1405bb310
#define NIPOINT3COPY_SPECIAL_MEMBERS

enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;

    void ExpandBuffer(uint32_t auiNewSize);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiStartPos);
    void SaveFormID(const TESForm* apForm, uint32_t auiStartPos = 0);
    void SaveVariableSizedValue(uint32_t auiValue);

    template <typename T>
    void SaveData(const T* apData, uint32_t auiSize = sizeof(T), uint32_t auiStartPos = 0) {
        if (auiSize == sizeof(T) && auiStartPos == 0) {
            T kData = *apData;
            uint32_t uiNewPos = uiBufferPosition + sizeof(T);
            if (uiNewPos > uiBufferSize) {
                ExpandBuffer(uiNewPos);
            }
            *reinterpret_cast<T*>(pBuffer + uiBufferPosition) = kData;
            uiBufferPosition = uiNewPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiStartPos);
        }
    }
};

#pragma pack(push, 1)
struct BGSSaveFormHeader {
    uint8_t cFormID[3];
    uint32_t uiChangeFlags;
    uint8_t cType;
    uint8_t cVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormHeader kHeader;

    bool HasChangeFlag(uint32_t auiBit) const {
        return ((kHeader.uiChangeFlags >> auiBit) & 1u) != 0;
    }
};

struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

namespace BGSCharacterTint {
    namespace Template {
        class Groups;
    }

    class Entries {
    public:
        uint8_t cPad00[0x10];
        uint32_t uiSize;

        void SaveGame(const Template::Groups& arGroups, BGSSaveFormBuffer* apBuffer) const;
    };
}

class TESRace : public TESForm {
public:
    struct FaceRelatedData {
        BGSCharacterTint::Template::Groups* pTintGroups;
    };

    uint8_t cPad20[0x698 - sizeof(TESForm)];
    FaceRelatedData* pFaceRelatedData[2];
};

struct MorphSliderMap {
    struct Entry {
        uint32_t uiKey;
        float fVal;
        Entry* pNext;
    };

    struct iterator {
        Entry* pCur;
        Entry* pEnd;

        iterator(Entry* apCur, Entry* apEnd) : pCur(apCur), pEnd(apEnd) {}

        iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        const Entry& operator*() const {
            return *pCur;
        }

        bool operator!=(const iterator& arOther) const {
            return pCur != arOther.pCur;
        }
        void SkipEmpty() {
            while (pCur < pEnd && !pCur->pNext && Step(pCur)) {}
        }
    };

    uint8_t cPad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint8_t cPad14[0x14];
    Entry* pEntries;

        static bool Step(Entry*& rpCur) { ++rpCur; return true; }
    iterator begin() const {
        Entry* pCur = 0;
        Entry* pEnd = 0;
        if (pEntries) {
            pCur = pEntries;
            pEnd = pEntries + uiSize;
            while (pCur < pEnd && !pCur->pNext && Step(pCur)) {}
        }
        return iterator(pCur, pEnd);
    }

    iterator end() const {
        if (pEntries) {
            return iterator(pEntries + uiSize, pEntries + uiSize);
        }
        return iterator(0, 0);
    }
};

struct MorphRegionMap {
    struct SaveMorphFunctor {
        BGSSaveFormBuffer** ppBuffer;
    };

    struct TableKernel {
        uint32_t uiPad0;
        uint32_t uiSize;
        uint32_t uiFreeCount;

        void FUN_1405c70a0(const SaveMorphFunctor& arFunc) const;
    };

    uint64_t ullPad00;
    TableKernel kTable;
};

class TESActorBase : public TESForm {
public:
    uint8_t cPad20[0x70 - sizeof(TESForm)];
    uint8_t cActorBaseFlags;
    uint8_t cPad71[0x1b8 - 0x71];

    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
    SEX GetSex() const;
};

struct FloatConstIterator {
    const float* pCur;
    FloatConstIterator(const float* apCur) : pCur(apCur) {}
    const float& operator*() const { return *pCur; }
    FloatConstIterator& operator++() { ++pCur; return *this; }
    bool operator!=(const FloatConstIterator& arOther) const { return pCur != arOther.pCur; }
};

struct FloatArray : BSTArray<float, BSTArrayHeapAllocator> {
        FloatConstIterator begin() const {
        const float* p = 0;
        if (size != 0) {
            p = static_cast<const float*>(data);
        }
        return FloatConstIterator(p);
    }
    FloatConstIterator end() const {
        const float* p = 0;
        if (size != 0) {
            p = static_cast<const float*>(data) + size;
        }
        return FloatConstIterator(p);
    }
};

class TESNPC : public TESActorBase {
public:
    struct HeadRelatedData {
        TESForm* pHairColor;
        TESForm* pFaceDetails;
        TESForm* pFaceTextureSet;
    };

    TESRace* pRace;
    uint8_t cPad1c0[0x238 - 0x1c0];
    uint8_t cUnk238[8];
    TESForm* pClass;
    HeadRelatedData* pHeadRelatedData;
    uint8_t cPad250[0x268 - 0x250];
    TESRace* pOriginalRace;
    uint8_t cPad270[0x278 - 0x270];
    NiPoint3 kMorphWeight;
    uint8_t cPad284[0x2b0 - 0x284];
    TESForm* pDefaultOutfit;
    TESForm* pSleepOutfit;
    uint8_t cPad2c0[0x2d0 - 0x2c0];
    TESForm** ppHeadParts;
    FloatArray* pFaceMorphs;
    MorphRegionMap* pMorphRegionData;
    uint8_t cNumHeadParts;
    uint8_t cPad2e9;
    uint8_t cTintR;
    uint8_t cTintG;
    uint8_t cTintB;
    uint8_t cTintA;
    uint8_t cPad2ee[0x2f8 - 0x2ee];
    MorphSliderMap* pMorphSliderValues;
    BGSCharacterTint::Entries* pTintEntries;

    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
};

void TESNPC::SaveGame(BGSSaveFormBuffer* apBuffer) {
    TESActorBase::SaveGame(apBuffer);

    if (apBuffer->HasChangeFlag(24)) {
        uint8_t cFemale = cActorBaseFlags & 1;
        apBuffer->SaveData(&cFemale);
    }

    if (apBuffer->HasChangeFlag(9)) {
        apBuffer->SaveData(cUnk238, 8, 0);
    }

    if (apBuffer->HasChangeFlag(10)) {
        apBuffer->SaveFormID(pClass, 0);
    }

    if (apBuffer->HasChangeFlag(25)) {
        apBuffer->SaveFormID(pRace, 0);
        apBuffer->SaveFormID(pOriginalRace, 0);
    }

    if (apBuffer->HasChangeFlag(11)) {
        if (pHeadRelatedData) {
            bool bHas = true;
            apBuffer->SaveData(&bHas);
            apBuffer->SaveFormID(pHeadRelatedData->pHairColor, 0);
            apBuffer->SaveFormID(pHeadRelatedData->pFaceDetails, 0);

            NiColorA kColor;
            kColor.r = static_cast<float>(cTintR) * (1.0f / 255.0f);
            kColor.g = static_cast<float>(cTintG) * (1.0f / 255.0f);
            kColor.b = static_cast<float>(cTintB) * (1.0f / 255.0f);
            kColor.a = static_cast<float>(cTintA) * (1.0f / 255.0f);

            uint32_t uiColor =
                (static_cast<uint8_t>(static_cast<uint32_t>(kColor.b * 255.0f)) |
                (static_cast<uint32_t>(kColor.a * 255.0f) << 8));
            uiColor = (uiColor << 8) | static_cast<uint8_t>(static_cast<uint32_t>(kColor.g * 255.0f));
            uiColor = (uiColor << 8) | static_cast<uint8_t>(static_cast<uint32_t>(kColor.r * 255.0f));
            apBuffer->SaveData(&uiColor);

            apBuffer->SaveFormID(pHeadRelatedData->pFaceTextureSet, 0);
        } else {
            bool bHas = false;
            apBuffer->SaveData(&bHas);
        }

        apBuffer->SaveVariableSizedValue(cNumHeadParts);
        for (uint32_t i = 0; i < cNumHeadParts; ++i) {
            apBuffer->SaveFormID(ppHeadParts[i], 0);
        }

        bool bHasMorphs = (pMorphSliderValues != 0 && (pMorphSliderValues->uiSize - pMorphSliderValues->uiFreeCount) != 0);
        apBuffer->SaveData(&bHasMorphs);
        if (bHasMorphs) {
            uint32_t uiCount = pMorphSliderValues->uiSize - pMorphSliderValues->uiFreeCount;
            apBuffer->SaveData(&uiCount);
                        for (MorphSliderMap::iterator kIt = pMorphSliderValues->begin(), kEnd = pMorphSliderValues->end(); kIt != kEnd; ++kIt) {
                uint32_t uiKey = kIt.pCur->uiKey;
                float fVal = kIt.pCur->fVal;
                apBuffer->SaveData(&uiKey);
                apBuffer->SaveData(&fVal);
            }
        }

        uint32_t uiRegionCount = pMorphRegionData ? (pMorphRegionData->kTable.uiSize - pMorphRegionData->kTable.uiFreeCount) : 0;
        apBuffer->SaveData(&uiRegionCount);
        if (uiRegionCount) {
            MorphRegionMap::SaveMorphFunctor kFunc = { &apBuffer };
            pMorphRegionData->kTable.FUN_1405c70a0(kFunc);
        }

                BGSCharacterTint::Template::Groups* pGroups = 0;
        if (pTintEntries && pTintEntries->uiSize != 0) {
            TESRace* pCurRace = pRace;
            if (pCurRace) {
                TESRace::FaceRelatedData* pFace = pCurRace->pFaceRelatedData[GetSex()];
                if (pFace) {
                    pGroups = pFace->pTintGroups;
                }
            }
        }
        if (pGroups) {
            pTintEntries->SaveGame(*pGroups, apBuffer);
        } else {
            uint32_t uiZero = 0;
            apBuffer->SaveData(&uiZero);
        }
    }

    if (apBuffer->HasChangeFlag(14)) {
        uint32_t uiTmp = pFaceMorphs ? pFaceMorphs->size : 0;
        uint32_t uiCount = uiTmp;
        apBuffer->SaveData(&uiCount);
        if (uiCount) {
                        for (float fVal : *pFaceMorphs) {
                apBuffer->SaveData(&fVal);
            }
        }
        apBuffer->SaveData(&kMorphWeight);
    }

    if (apBuffer->HasChangeFlag(12)) {
        apBuffer->SaveFormID(pDefaultOutfit, 0);
    }

    if (apBuffer->HasChangeFlag(13)) {
        apBuffer->SaveFormID(pSleepOutfit, 0);
    }
}
}   // namespace f4m_1405bb310
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
