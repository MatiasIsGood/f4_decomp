// src/f4staging/f4blk_140f90000_2_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140f921f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f921f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arOther);

    const char* QString() const;
    uint32_t QLength() const;
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol {};

template <class T, uint32_t N, class AllocPolicy>
class BSStringT {
public:
    BSStringT(const char* apString) : pData(0), sLength(0), sMaxLength(0) {
        Set(apString, 0);
    }
    ~BSStringT() {
        pData = 0;
    }

    bool Set(const char* apString, size_t aiLength);
    const char* Get() const { return pData ? pData : ""; }

    T pBuffer[N];
    T* pData;
    uint16_t sLength;
    uint16_t sMaxLength;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount) {
        T* pItem = static_cast<T*>(Allocator::QBuffer()) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pItem->~T();
            ++pItem;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apPtr) {
        if (apPtr) {
            apPtr->IncRefCount();
        }
    }

    template <class T>
    static void Release(T* apPtr) {
        if (apPtr && apPtr->DecRefCount() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        if (pObject) {
            RefCountPolicy::Release(pObject);
        }
    }

    T* pObject;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }

    long DecRefCount() {
        return _InterlockedDecrement(&uiRefCount);
    }

    long uiRefCount;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void IAnimationGraphManagerHolder_02();
    virtual void ModifyInitialAnimationStateImpl(bool abFirstPerson);
    virtual bool GetAnimationGraphManagerImpl(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arManager) const;

    bool GetAnimationGraphManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arManager) const {
        return GetAnimationGraphManagerImpl(arManager);
    }
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void TESForm_01();
    virtual void TESForm_02();
    virtual void TESForm_03();
    virtual void TESForm_04();
    virtual void TESForm_05();
    virtual void TESForm_06();
    virtual void TESForm_07();
    virtual void TESForm_08();
    virtual void TESForm_09();
    virtual void TESForm_0A();
    virtual void TESForm_0B();
    virtual void TESForm_0C();
    virtual void TESForm_0D();
    virtual void TESForm_0E();
    virtual void TESForm_0F();
    virtual void TESForm_10();
    virtual void TESForm_11();
    virtual void TESForm_12();
    virtual void TESForm_13();
    virtual void TESForm_14();
    virtual void TESForm_15();
    virtual void TESForm_16();
    virtual void TESForm_17();
    virtual void TESForm_18();
    virtual void TESForm_19();
    virtual void TESForm_1A();
    virtual void TESForm_1B();
    virtual void TESForm_1C();
    virtual void TESForm_1D();
    virtual void TESForm_1E();
    virtual void TESForm_1F();
    virtual void TESForm_20();
    virtual void TESForm_21();
    virtual void TESForm_22();
    virtual void TESForm_23();
    virtual void TESForm_24();
    virtual void TESForm_25();
    virtual void TESForm_26();
    virtual void TESForm_27();
    virtual void TESForm_28();
    virtual void TESForm_29();
    virtual void TESForm_2A();
    virtual void TESForm_2B();
    virtual void TESForm_2C();
    virtual void TESForm_2D();
    virtual void TESForm_2E();
    virtual void TESForm_2F();
    virtual void TESForm_30();
    virtual void TESForm_31();
    virtual void TESForm_32();
    virtual void TESForm_33();
    virtual void TESForm_34();
    virtual void TESForm_35();
    virtual void TESForm_36();
    virtual void TESForm_37();
    virtual void TESForm_38();
    virtual void TESForm_39();
    virtual void TESForm_3A();
    virtual void TESForm_3B();
    virtual void TESForm_3C();
    virtual void TESForm_3D();
    virtual void TESForm_3E();
    virtual void TESForm_3F();
    virtual void TESForm_40();
    virtual void TESForm_41();
    virtual void TESForm_42();
    virtual void TESForm_43();
    virtual void TESForm_44();
    virtual void TESForm_45();
    virtual void TESForm_46();
    virtual void TESForm_47();
    virtual void TESForm_48();
    virtual void TESForm_49();
    virtual void TESForm_4A();
    virtual void TESForm_4B();
    virtual void TESForm_4C();
    virtual void TESForm_4D();
    virtual void TESForm_4E();
    virtual void TESForm_4F();
    virtual void TESForm_50();
    virtual void TESForm_51();
    virtual void TESForm_52();
    virtual void TESForm_53();
    virtual void TESForm_54();
    virtual void TESForm_55();
    virtual void TESForm_56();
    virtual void TESForm_57();
    virtual void TESForm_58();
    virtual void TESForm_59();
    virtual void TESForm_5A();
    virtual void TESForm_5B();
    virtual void TESForm_5C();
    virtual void TESForm_5D();
    virtual void TESForm_5E();
    virtual void TESForm_5F();
    virtual void TESForm_60();
    virtual void TESForm_61();
    virtual void TESForm_62();
    virtual void TESForm_63();
    virtual void TESForm_64();
    virtual void TESForm_65();
    virtual void TESForm_66();
    virtual void TESForm_67();
    virtual void TESForm_68();
    virtual void TESForm_69();
    virtual void TESForm_6A();
    virtual void TESForm_6B();
    virtual void TESForm_6C();
    virtual void TESForm_6D();
    virtual void TESForm_6E();
    virtual void TESForm_6F();
    virtual void TESForm_70();
    virtual void TESForm_71();
    virtual void TESForm_72();
    virtual void TESForm_73();
    virtual void TESForm_74();
    virtual void TESForm_75();
    virtual void TESForm_76();
    virtual void TESForm_77();
    virtual void TESForm_78();
    virtual void TESForm_79();
    virtual void TESForm_7A();
    virtual void TESForm_7B();
    virtual void TESForm_7C();
    virtual void TESForm_7D();
    virtual void TESForm_7E();
    virtual void TESForm_7F();
    virtual void TESForm_80();
    virtual void TESForm_81();
    virtual void TESForm_82();
    virtual void TESForm_83();
    virtual void TESForm_84();
    virtual void TESForm_85();
    virtual void TESForm_86();
    virtual void TESForm_87();
    virtual void TESForm_88();
    virtual void TESForm_89();
    virtual void TESForm_8A();
    virtual void TESForm_8B();
    virtual void TESForm_8C();
    virtual void TESForm_8D();
    virtual bool IsInThirdPerson() const;

    uint64_t formPadding[8];
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {};

class PlayerCharacter : public Actor {};

extern PlayerCharacter* DAT_145aa4388;

class BGSKeyword {
public:
    enum KeywordType {
        kKeywordType_Furniture = 7,
        kKeywordType_Weapon = 13
    };
};

class TESIdleForm {
public:
    uint64_t headerPadding[11];
    BSFixedString animFileName;
};

class BGSActionData {
public:
    virtual ~BGSActionData();
    virtual void BGSActionData_01();
    virtual void BGSActionData_02();
    virtual void BGSActionData_03();
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    uint64_t actionInputData[4];
    BSFixedString sEvent;
    BSFixedString sEvent2;
    uint32_t uiUnk38;
    void* pUnk40;
    TESIdleForm* pTargetIdle;
    uint32_t uiUnk50;
    uint32_t uiUnk54;
    uint32_t uiActionFlags;
};

class TESActionData : public BGSActionData {};

namespace ActorUtils {
const BGSKeyword* GetKeywordForType(const Actor& arActor, BGSKeyword::KeywordType aeType);
}

extern "C" void FUN_140f93fb0(
    const BSFixedString& arAnimFilePath,
    const Actor& arActor,
    BSStringT<char, 260, FixedLengthMemoryManagementPol>& arFullPath,
    const BGSKeyword* apKeyword1,
    const BGSKeyword* apKeyword2,
    bool abAllowActiveButReleasedRoots,
    BSScrapArray<BSFixedString>& arAnimationPathA,
    int32_t aiUnknown,
    bool abUnknown,
    void* apUnknown,
    bool abIsFirstPerson);

namespace {
bool RunActionOnActorHelper(
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arManager,
    TESActionData& arActionData,
    const BSFixedString& arAnimPath);
}

namespace BGSAnimationSystemUtils {
bool RunActionOnActorGetFile(
    Actor& arActor,
    TESActionData& arActionData,
    BSFixedString& arDynamicAnimationFilename,
    bool abAllowActiveButReleasedRoots);
}

// src: PC_PDB_2019 0x140f921f0
bool BGSAnimationSystemUtils::RunActionOnActorGetFile(
    Actor& arActor,
    TESActionData& arActionData,
    BSFixedString& arDynamicAnimationFilename,
    bool abAllowActiveButReleasedRoots) {
    bool bSuccess = false;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
    if (arActor.GetAnimationGraphManager(spmanager)) {
        arActionData.uiActionFlags = 1;
        if (arActionData.DoIt() && arActionData.sEvent.QLength()) {
            BSFixedString animFilePath(arActionData.pTargetIdle ? arActionData.pTargetIdle->animFileName
                                                                : BSFixedString::QEmptyString());
            BSStringT<char, 260, FixedLengthMemoryManagementPol> animFullFilePath(animFilePath.QString());
            const BGSKeyword* pKeyword1 =
                ActorUtils::GetKeywordForType(arActor, BGSKeyword::kKeywordType_Furniture);
            const BGSKeyword* pKeyword2 =
                ActorUtils::GetKeywordForType(arActor, BGSKeyword::kKeywordType_Weapon);
            BSScrapArray<BSFixedString> animationPathA;
            FUN_140f93fb0(
                animFilePath,
                arActor,
                animFullFilePath,
                pKeyword1,
                pKeyword2,
                abAllowActiveButReleasedRoots,
                animationPathA,
                -1,
                false,
                0,
                &arActor == DAT_145aa4388 && !DAT_145aa4388->IsInThirdPerson());
            BSFixedString animOutPath(animFullFilePath.Get());
            if (RunActionOnActorHelper(spmanager, arActionData, animOutPath)) {
                arDynamicAnimationFilename = animOutPath;
                bSuccess = true;
            }
        }
    }
    return bSuccess;
}
}   // namespace f4m_140f921f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
