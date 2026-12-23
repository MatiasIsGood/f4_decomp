#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

class BGSInventoryInterface;
class FavoritesManager;

// src: PDB 1.10.155  BGSInventoryInterface singleton
extern BGSInventoryInterface* DAT_1458d4980;
// src: PDB 1.10.155  FavoritesManager singleton
extern FavoritesManager* DAT_145a5fc90;
// src: PDB 1.10.155  TESObjectREFR::pPlayerRefr - the player reference
extern TESObjectREFR* DAT_1459d6fd0;
// src: PDB 1.10.155  pPlayer - the player actor
extern Actor* DAT_145aa4388;
// src: RTTI  vftable of BSScript::Internal::CachedErrorMessageImpl<char const *>
extern const unsigned char DAT_142d8dce0[];
// the shared empty C string the engine substitutes for a null message
extern const char DAT_142c4bb83[];

class BGSInventoryItem;
class BSStringT;
class CachedErrorMessageImpl;
class TESContainer;

// src: PDB 1.10.155  BGSInventoryList: the owner's items, guarded by RWLock; DataA holds the BGSInventoryItem array
class BGSInventoryList
{
public:
    unsigned char pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 0x58
    unsigned char pad70[0x8];
    BSReadWriteLock RWLock;   // 0x78
};

namespace InventoryInterface
{
    // src: PDB 1.10.155  InventoryInterface::Handle: the ID of one item's inventory entry
    struct Handle
    {
        unsigned int uiID;   // 0x0
    };
}

// src: PDB 1.10.155  BSScript::ErrorLogger::Severity
namespace BSScript
{
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };

    // src: PDB 1.10.155  BSScript::IVirtualMachine: a vftable, then the reference count
    class IVirtualMachine
    {
    public:
        virtual void Unknown00() = 0;
        virtual void Unknown01() = 0;
        virtual void Unknown02() = 0;
        virtual void Unknown03() = 0;
        virtual void Unknown04() = 0;
        virtual void Unknown05() = 0;
        virtual void Unknown06() = 0;
        virtual void Unknown07() = 0;
        virtual void Unknown08() = 0;
        virtual void Unknown09() = 0;
        virtual void Unknown0A() = 0;
        virtual void Unknown0B() = 0;
        virtual void Unknown0C() = 0;
        virtual void Unknown0D() = 0;
        virtual void Unknown0E() = 0;
        virtual void Unknown0F() = 0;
        virtual void Unknown10() = 0;
        virtual void Unknown11() = 0;
        virtual void Unknown12() = 0;
        virtual void Unknown13() = 0;
        virtual void Unknown14() = 0;
        virtual void Unknown15() = 0;
        virtual void Unknown16() = 0;
        virtual void Unknown17() = 0;
        virtual void Unknown18() = 0;
        virtual void Unknown19() = 0;
        virtual void Unknown1A() = 0;
        virtual void Unknown1B() = 0;
        virtual void Unknown1C() = 0;
        virtual void Unknown1D() = 0;
        virtual void Unknown1E() = 0;
        virtual void Unknown1F() = 0;
        virtual void Unknown20() = 0;
        virtual void Unknown21() = 0;
        virtual void Unknown22() = 0;
        virtual void Unknown23() = 0;
        virtual void Unknown24() = 0;
        virtual void Unknown25() = 0;
        virtual void Unknown26() = 0;
        virtual void Unknown27() = 0;
        virtual void Unknown28() = 0;
        virtual void Unknown29() = 0;
        virtual void Unknown2A() = 0;
        virtual void Unknown2B() = 0;
        virtual void Unknown2C() = 0;
        virtual void Unknown2D() = 0;
        virtual void Unknown2E() = 0;
        virtual void Unknown2F() = 0;
        virtual void Unknown30() = 0;
        virtual void Unknown31() = 0;
        virtual void Unknown32() = 0;
        virtual void Unknown33() = 0;
        virtual void Unknown34() = 0;
        virtual void Unknown35() = 0;
        virtual void Unknown36() = 0;
        virtual void Unknown37() = 0;
        virtual void Unknown38() = 0;
        virtual void Unknown39() = 0;
        virtual void Unknown3A() = 0;
        virtual void Unknown3B() = 0;
        // src: CommonLibF4  slot 0x3c takes the message, the stack ID and the severity
        virtual void PostCachedErrorToLogger(const ::CachedErrorMessageImpl* apError, unsigned int auiStackID, Severity aeSeverity) const = 0;
    };
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

// src: PDB 1.10.155  BSScript::ICachedErrorMessage::ICachedErrorMessage
extern void FUN_14270a120(void* apThis);
// src: PDB 1.10.155  BSScript::ICachedErrorMessage::~ICachedErrorMessage
extern void FUN_14270a140(void* apThis);
// src: PDB 1.10.155  BSFixedString::BSFixedString
extern void FUN_141b41ca0(BSFixedString* apThis);
// src: PDB 1.10.155  BSFixedString::~BSFixedString
extern void FUN_141b41e60(BSFixedString* apThis);
// src: PDB 1.10.155  BSStringT<char,-1,DynamicMemoryManagementPol>::SPrintF
extern int FUN_14006e490(BSStringT* apThis, const char* apFormat, ...);
// src: PDB 1.10.155  BSScript::IVirtualMachine::PostErrorToLogger
extern void FUN_141394050(BSScript::IVirtualMachine* apVM, const char* apMessage, unsigned int auiStackID, int aeSeverity);
// src: PDB 1.10.155  TESObjectREFR::GetHandle
extern RefrHandle* FUN_140411410(TESObjectREFR* apThis, RefrHandle* apResult);
// src: PDB 1.10.155  InventoryInterface::Handle::Handle
extern void FUN_1401a33e0(InventoryInterface::Handle* apThis, const RefrHandle* apHandle, TESForm* apItem);
// src: PDB 1.10.155  InventoryInterface::Handle::~Handle
extern void FUN_1401a3530(InventoryInterface::Handle* apThis);
// src: PDB 1.10.155  FavoritesManager::CanFavorite
extern bool FUN_14126fc00(FavoritesManager* apThis, TESForm* apItem);
// src: PDB 1.10.155  FavoritesManager::SetQuickkeyItem
extern void FUN_14126ff20(FavoritesManager* apThis, InventoryInterface::Handle* apHandle, int aiUnk, int aiHotkey);
// src: PDB 1.10.155  BGSInventoryInterface::IsFavorite
extern bool FUN_1401a39c0(BGSInventoryInterface* apThis, unsigned int* apuiID, int aiUnk);
// src: PDB 1.10.155  TESObjectREFR::HasContainer
extern TESContainer* FUN_1404011f0(TESObjectREFR* apThis);
// src: PDB 1.10.155  BGSInventoryItem::GetScratchItem
extern BGSInventoryItem* FUN_1401a5f80();
// src: PDB 1.10.155  BSReadWriteLock::LockForRead
extern void FUN_141b10930(BSReadWriteLock* apThis);
// src: PDB 1.10.155  BSReadWriteLock::UnlockRead
extern void FUN_141b10bf0(BSReadWriteLock* apThis);

// the hotkey slot a walk marks as taken; the closure of <lambda_8d3d776e83064d999a207615cffbdb36>
struct HotkeyCapture
{
    char* pSlot;   // 0x0
};

// the container walk's functor: the item it hands on and the capture above; <lambda_16c8da74ebde66f40ec5bf77190664d2>
struct ContainerFunctor
{
    BGSInventoryItem* pItem;   // 0x0
    HotkeyCapture* pCapture;   // 0x8
};

// src: PDB 1.10.155  BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach
extern void FUN_141393960(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* apItems, const HotkeyCapture* apCapture);
// src: PDB 1.10.155  TESContainer::ForEachContainerObject
extern void FUN_141393b40(TESContainer* apThis, const ContainerFunctor* apFunctor);

// src: PDB 1.10.155  BSScript::Internal::CachedErrorMessageImpl<char const *>: a vftable, the message, and the
// interned copy of it that GetErrorMsg hands out
class CachedErrorMessageImpl
{
public:
    explicit CachedErrorMessageImpl(const char* apMessage)
    {
        FUN_14270a120(this);
        pVftable = DAT_142d8dce0;
        pMessage = apMessage;
        FUN_141b41ca0(&cachedMessage);
    }

    // Q14: the destructor is written out as a call because the original's body holds no exception frame
    void Release()
    {
        FUN_141b41e60(&cachedMessage);
        FUN_14270a140(this);
    }

    const void* pVftable;         // 0x0
    const char* pMessage;         // 0x8
    BSFixedString cachedMessage;  // 0x10
};

// src: PDB 1.10.155  BSStringT<char,-1,DynamicMemoryManagementPol>: the engine's scratch string
class BSStringT
{
public:
    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    // Q14: the destructor is written out as a call because the original's body holds no exception frame
    void Release(char* apString)
    {
        if (apString != nullptr)
            MemoryManager::Instance().Deallocate(apString, false);
    }

    const char* c_str() const { return pString != nullptr ? pString : DAT_142c4bb83; }

    char* pString;            // 0x0
    unsigned short sLen;      // 0x8
    unsigned short sMaxLen;   // 0xa
};

// a scoped read lock on a BSReadWriteLock: locks in the constructor, releases in Release
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b10930(pLock); }

    // Q14: the destructor is written out as a call because the original's body holds no exception frame
    void Release()
    {
        if (pLock != nullptr)
            FUN_141b10bf0(pLock);
    }

    BSReadWriteLock* pLock;   // 0x0
};

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x141388280
        // Puts the bound object on a quickkey slot, either the one the script asked for or the first free one.
        void mem_Actor_MarkItemAsFavorite(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* apItem, int aiHotkey)
        {
            if (apItem == nullptr)
            {
                CachedErrorMessageImpl error("Cannot favorite a None item");
                apVM->PostCachedErrorToLogger(&error, auiStackID, BSScript::kError);
                error.Release();
                return;
            }

            if (!apItem->IsBoundObject())
            {
                FUN_141394050(apVM, "Invalid Favorite Target", auiStackID, BSScript::kError);
                return;
            }

            // the slots run from 1 to 12; -1 asks for the first free one
            if (aiHotkey != -1 && (unsigned int)(aiHotkey - 1) > 0xb)
            {
                BSStringT errorText;
                FUN_14006e490(&errorText, "Invalid Favorite Slot: %d.  (Valid values are %d, 1-%d.)", aiHotkey, -1, 12);

                const char* pMessage = errorText.c_str();
                char* pString = errorText.pString;
                CachedErrorMessageImpl error(pMessage);
                apVM->PostCachedErrorToLogger(&error, auiStackID, BSScript::kError);
                error.Release();
                errorText.Release(pString);
                return;
            }

            if (apSelf != DAT_1459d6fd0 || apSelf->pInventoryList == nullptr)
                return;

            // the handle writes a BSPointerHandle into the byte the loop below reuses for its candidate slot
            char copenHotkey;
            InventoryInterface::Handle invHandle;
            FUN_1401a33e0(&invHandle, FUN_140411410(apSelf, (RefrHandle*)&copenHotkey), apItem);

            if (FUN_14126fc00(DAT_145a5fc90, apItem) &&
                !FUN_1401a39c0(DAT_1458d4980, &invHandle.uiID, -1))
            {
                copenHotkey = (char)aiHotkey;
                char iSlot = 0;
                for (; copenHotkey == -1; ++iSlot)
                {
                    if (iSlot > 12)
                        break;

                    copenHotkey = iSlot;

                    HotkeyCapture capture;
                    capture.pSlot = &copenHotkey;

                    BGSInventoryList* pInventoryList = DAT_145aa4388->pInventoryList;
                    if (pInventoryList != nullptr)
                    {
                        BSAutoReadLock lock(pInventoryList->RWLock);
                        FUN_141393960(&pInventoryList->DataA, &capture);
                        lock.Release();
                    }
                    else
                    {
                        TESContainer* pContainer = FUN_1404011f0(DAT_145aa4388);
                        if (pContainer != nullptr)
                        {
                            ContainerFunctor functor;
                            functor.pItem = FUN_1401a5f80();
                            functor.pCapture = &capture;
                            FUN_141393b40(pContainer, &functor);
                        }
                    }
                }

                // -2 stands for "no slot chosen", which the manager takes as slot 0
                FUN_14126ff20(DAT_145a5fc90, &invHandle, -1, copenHotkey != -2 ? copenHotkey : 0);
            }

            FUN_1401a3530(&invHandle);
        }
    }
}
