// src/f4staging/f4blk_140b90000_0_f4_mbstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140b90970
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140b90970 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BGSInventoryItem;
class ExtraDataList;
class TESForm;
class TESObjectREFR;
class TESObjectBOOK;

class NiMatrix3 {
public:
    float entry[3][4];
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
};
extern BGSInventoryInterface* DAT_1458d4980;
extern const ExtraDataList* FUN_1401a6e50(const BGSInventoryItem* self, unsigned int auiIndex);

class DynamicMemoryManagementPol;
template <class T, int N, class Pol>
class BSStringT {
public:
    char* pString;
    uint16_t usLen;
    uint16_t usMaxLen;
    BSStringT() : pString(0), usLen(0), usMaxLen(0) {}
    ~BSStringT() {
        char* pBuffer = pString;
        if (pBuffer)
            MemoryManager::Instance().Deallocate(pBuffer, false);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class TESDescription {
public:
    unsigned __int64 descriptionData[2];
    void GetDescription(BSString& arOutString, const TESForm* apForm) const;
};

class Inventory3DManager {
public:
    float GetModelScale() const;
    NiMatrix3 GetModelRotation() const;
    NiPoint3 GetModelTranslate() const;
};

class PipboyManager {
public:
    unsigned __int64 managerData[8];
    Inventory3DManager Inventory3D;
};
extern PipboyManager* DAT_1459d9dd0;

class BookMenu {
public:
    static void OpenBookMenu(const BSString& astrBookText, const ExtraDataList* apExtraDataList, TESObjectREFR* apBookREFR,
                             TESObjectBOOK* apBookObject, NiPoint3 aLocation, const NiMatrix3& aRotation, float afScale,
                             bool abInWorld);
};

struct ObjectRefHandle {
    unsigned int id;
    ObjectRefHandle() {}
};

class TESBoundObject {
public:
    unsigned __int64 formData[0x1d];
};

struct BSTSmallArrayHeapAllocatorCore {
    unsigned int capacity : 31;
    unsigned int bLocal : 1;
    void* pHeap;
    unsigned __int64 localBuffer;
    BSTSmallArrayHeapAllocatorCore() { capacity = 0; bLocal = 1; }
    void Deallocate();
};

struct StackArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~StackArray() {
        if (bLocal || pHeap) {
            Deallocate();
            size = 0;
        }
    }
};

struct RemoveItemData {
    StackArray stackData;
    TESBoundObject* pItem;
    unsigned int uiCount;
    int eReason;
    __m128i vTarget;
    unsigned __int64 dropLoc;
    explicit RemoveItemData(TESBoundObject* apItem)
        : pItem(apItem), uiCount(1), eReason(0), vTarget(_mm_setzero_si128()), dropLoc(0) {}
};

class PlayerCharacter {
public:
    struct ScopedInventoryChangeMessageContext {
        bool bFlagA;
        bool bFlagB;
        ScopedInventoryChangeMessageContext(bool abA, bool abB);
        ~ScopedInventoryChangeMessageContext();
    };
};

class TESObjectREFR {
public:
    virtual void ObjectMethod0();
    virtual void ObjectMethod1();
    virtual void ObjectMethod2();
    virtual void ObjectMethod3();
    virtual void ObjectMethod4();
    virtual void ObjectMethod5();
    virtual void ObjectMethod6();
    virtual void ObjectMethod7();
    virtual void ObjectMethod8();
    virtual void ObjectMethod9();
    virtual void ObjectMethod10();
    virtual void ObjectMethod11();
    virtual void ObjectMethod12();
    virtual void ObjectMethod13();
    virtual void ObjectMethod14();
    virtual void ObjectMethod15();
    virtual void ObjectMethod16();
    virtual void ObjectMethod17();
    virtual void ObjectMethod18();
    virtual void ObjectMethod19();
    virtual void ObjectMethod20();
    virtual void ObjectMethod21();
    virtual void ObjectMethod22();
    virtual void ObjectMethod23();
    virtual void ObjectMethod24();
    virtual void ObjectMethod25();
    virtual void ObjectMethod26();
    virtual void ObjectMethod27();
    virtual void ObjectMethod28();
    virtual void ObjectMethod29();
    virtual void ObjectMethod30();
    virtual void ObjectMethod31();
    virtual void ObjectMethod32();
    virtual void ObjectMethod33();
    virtual void ObjectMethod34();
    virtual void ObjectMethod35();
    virtual void ObjectMethod36();
    virtual void ObjectMethod37();
    virtual void ObjectMethod38();
    virtual void ObjectMethod39();
    virtual void ObjectMethod40();
    virtual void ObjectMethod41();
    virtual void ObjectMethod42();
    virtual void ObjectMethod43();
    virtual void ObjectMethod44();
    virtual void ObjectMethod45();
    virtual void ObjectMethod46();
    virtual void ObjectMethod47();
    virtual void ObjectMethod48();
    virtual void ObjectMethod49();
    virtual void ObjectMethod50();
    virtual void ObjectMethod51();
    virtual void ObjectMethod52();
    virtual void ObjectMethod53();
    virtual void ObjectMethod54();
    virtual void ObjectMethod55();
    virtual void ObjectMethod56();
    virtual void ObjectMethod57();
    virtual void ObjectMethod58();
    virtual void ObjectMethod59();
    virtual void ObjectMethod60();
    virtual void ObjectMethod61();
    virtual void ObjectMethod62();
    virtual void ObjectMethod63();
    virtual void ObjectMethod64();
    virtual void ObjectMethod65();
    virtual void ObjectMethod66();
    virtual void ObjectMethod67();
    virtual void ObjectMethod68();
    virtual void ObjectMethod69();
    virtual void ObjectMethod70();
    virtual void ObjectMethod71();
    virtual void ObjectMethod72();
    virtual void ObjectMethod73();
    virtual void ObjectMethod74();
    virtual void ObjectMethod75();
    virtual void ObjectMethod76();
    virtual void ObjectMethod77();
    virtual void ObjectMethod78();
    virtual void ObjectMethod79();
    virtual void ObjectMethod80();
    virtual void ObjectMethod81();
    virtual void ObjectMethod82();
    virtual void ObjectMethod83();
    virtual void ObjectMethod84();
    virtual void ObjectMethod85();
    virtual void ObjectMethod86();
    virtual void ObjectMethod87();
    virtual void ObjectMethod88();
    virtual void ObjectMethod89();
    virtual void ObjectMethod90();
    virtual void ObjectMethod91();
    virtual void ObjectMethod92();
    virtual void ObjectMethod93();
    virtual void ObjectMethod94();
    virtual void ObjectMethod95();
    virtual void ObjectMethod96();
    virtual void ObjectMethod97();
    virtual void ObjectMethod98();
    virtual void ObjectMethod99();
    virtual void ObjectMethod100();
    virtual void ObjectMethod101();
    virtual void ObjectMethod102();
    virtual void ObjectMethod103();
    virtual void ObjectMethod104();
    virtual void ObjectMethod105();
    virtual void ObjectMethod106();
    virtual void ObjectMethod107();
    virtual void ObjectMethod108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);
};
extern TESObjectREFR* DAT_145aa4388;

class TESObjectBOOK : public TESBoundObject {
public:
    TESDescription description;
    unsigned __int64 bookData[0x0f];
    unsigned char ucFlags;
    bool Read(TESObjectREFR* apActionRef);
};

class PipboyInventoryMenu {
public:
    static bool ReadItem(TESBoundObject* apObj, unsigned int aHandleID, unsigned int auiStackID, bool& arItemWasConsumed);
};

// src: PC_PDB_2019 0x140b90970
bool PipboyInventoryMenu::ReadItem(TESBoundObject* apObj, unsigned int aHandleID, unsigned int auiStackID, bool& arItemWasConsumed)
{
    TESObjectBOOK* pBook = static_cast<TESObjectBOOK*>(apObj);
    if (!(pBook->ucFlags & 4)) {
        const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(aHandleID);
        const ExtraDataList* pExtra = pItem ? FUN_1401a6e50(pItem, auiStackID) : 0;
        BSString booktext;
        pBook->description.GetDescription(booktext, 0);
        Inventory3DManager* pManager = &DAT_1459d9dd0->Inventory3D;
        BookMenu::OpenBookMenu(booktext, pExtra, 0, pBook, pManager->GetModelTranslate(), pManager->GetModelRotation(),
                               pManager->GetModelScale(), false);
        arItemWasConsumed = false;
        return true;
    }
    if (pBook->Read(DAT_145aa4388)) {
        PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
        RemoveItemData data(pBook);
        DAT_145aa4388->RemoveItem(data);
        arItemWasConsumed = true;
        return true;
    }
    return false;
}
}   // namespace f4m_140b90970
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
