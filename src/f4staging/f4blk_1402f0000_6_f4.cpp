// src/f4staging/f4blk_1402f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402f6bc0
namespace f4m_1402f6bc0 {
class TESFile {
public:
    uint8_t unk00[0x2b8];
    uint32_t uiChunkSize;
    bool GetChunkData(void* apBuffer, uint32_t auiMaxSize);
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType { kType0 = 0, kTypeN = 4 };
    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class MemoryManager {
public:
    struct AutoScrapBuffer {
        void* pBuffer;
        AutoScrapBuffer(size_t auiSize, size_t auiAlign);
        ~AutoScrapBuffer();
    };
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
    friend struct TypedKeywordValue;
public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAlign);
};

extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;

struct TypedKeywordValue {
    uint16_t usKeywordIndex;
    __forceinline TypedKeywordValue() : usKeywordIndex(0xFFFF) {}
    void* operator new[](size_t auiSize) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
};

static __forceinline BGSKeyword* ResolveKeyword(uint32_t auiFormID, TESForm* apForm) {
    if (auiFormID && apForm) {
        TESForm::AddCompileIndex(auiFormID, apForm->GetFile(-1));
        return dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(auiFormID));
    }
    return reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(auiFormID));
}

template <int N>
class BGSTypedKeywordValueArray {
public:
    TypedKeywordValue* pArray;
    uint32_t uiSize;

    void LoadData(TESFile* apFile, TESForm* apForm);
};

// src: PC_PDB_2019 0x1402f6bc0
template <>
void BGSTypedKeywordValueArray<4>::LoadData(TESFile* apFile, TESForm* apForm) {
    uiSize = apFile->uiChunkSize >> 2;
    if (uiSize) {
        pArray = new TypedKeywordValue[uiSize];
        MemoryManager::AutoScrapBuffer kBuf(static_cast<size_t>(uiSize) * 4, 8);
        uint32_t* pIDs = static_cast<uint32_t*>(kBuf.pBuffer);
        apFile->GetChunkData(pIDs, uiSize * 4);
        for (uint32_t i = 0; i < uiSize; ++i) {
            TypedKeywordValue* pDst = &pArray[i];
            BGSKeyword* pKw = ResolveKeyword(pIDs[i], apForm);
            if (pKw) {
                pDst->usKeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKw, static_cast<BGSKeyword::KeywordType>(4));
            }
        }
    }
}
}   // namespace f4m_1402f6bc0

// @f4 0x1402f6d60
namespace f4m_1402f6d60 {
class TESFile {
public:
    uint8_t unk00[0x2b8];
    uint32_t uiChunkSize;
    bool GetChunkData(void* apBuffer, uint32_t auiMaxSize);
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType { kType0 = 0, kTypeN = 5 };
    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class MemoryManager {
public:
    struct AutoScrapBuffer {
        void* pBuffer;
        AutoScrapBuffer(size_t auiSize, size_t auiAlign);
        ~AutoScrapBuffer();
    };
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
    friend struct TypedKeywordValue;
public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAlign);
};

extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;

struct TypedKeywordValue {
    uint16_t usKeywordIndex;
    __forceinline TypedKeywordValue() : usKeywordIndex(0xFFFF) {}
    void* operator new[](size_t auiSize) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
};

static __forceinline BGSKeyword* ResolveKeyword(uint32_t auiFormID, TESForm* apForm) {
    if (auiFormID && apForm) {
        TESForm::AddCompileIndex(auiFormID, apForm->GetFile(-1));
        return dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(auiFormID));
    }
    return reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(auiFormID));
}

template <int N>
class BGSTypedKeywordValueArray {
public:
    TypedKeywordValue* pArray;
    uint32_t uiSize;

    void LoadData(TESFile* apFile, TESForm* apForm);
};

// src: PC_PDB_2019 0x1402f6d60
template <>
void BGSTypedKeywordValueArray<5>::LoadData(TESFile* apFile, TESForm* apForm) {
    uiSize = apFile->uiChunkSize >> 2;
    if (uiSize) {
        pArray = new TypedKeywordValue[uiSize];
        MemoryManager::AutoScrapBuffer kBuf(static_cast<size_t>(uiSize) * 4, 8);
        uint32_t* pIDs = static_cast<uint32_t*>(kBuf.pBuffer);
        apFile->GetChunkData(pIDs, uiSize * 4);
        for (uint32_t i = 0; i < uiSize; ++i) {
            TypedKeywordValue* pDst = &pArray[i];
            BGSKeyword* pKw = ResolveKeyword(pIDs[i], apForm);
            if (pKw) {
                pDst->usKeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKw, static_cast<BGSKeyword::KeywordType>(5));
            }
        }
    }
}
}   // namespace f4m_1402f6d60
