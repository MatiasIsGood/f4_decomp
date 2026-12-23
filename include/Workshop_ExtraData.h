// Workshop_ExtraData.h: Workshop::ExtraData (shared/misc/workshop.h, class, 0x58), on BSExtraData.h
// Prep wave, 9 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
// Methods: the ones the PDB links to a 1.10.163 address, declared out of line (the ForEachPowerGrid lambda templates are left
// out). Its table (??_7ExtraData@Workshop@@6B@, 0x142c52b48) overrides only the destructor.
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray_inst.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESFile;
class TESForm;
class TESObjectREFR;
namespace PowerUtils { class PowerGrid; }

namespace Workshop
{
    struct DeletedItemInfo;

    class ExtraData : public BSExtraData
    {
    public:
        ExtraData();   // 0x1400a9190
        virtual ~ExtraData();   // 0x1401f67e0
        void AddItem(TESObjectREFR& arRefr);   // 0x1401f6890
        void RemoveItem(TESObjectREFR& arRefr);   // 0x1401f69c0
        void AddConnection(TESObjectREFR& arRefr0, TESObjectREFR& arRefr1, TESObjectREFR* apConnectionRefr);   // 0x1401f6e20
        void RemoveConnection(TESObjectREFR& arRefr0, TESObjectREFR& arRefr1, TESObjectREFR* apConnectionRefr, bool abUpdatePowerOnRemoval);   // 0x1401f7440
        bool AreDirectlyConnected(TESObjectREFR& arRefr0, TESObjectREFR& arRefr1);   // 0x1401f77d0
        bool IsPowered(TESObjectREFR& arRefr);   // 0x1401f7840
        PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR& arRefr);   // 0x1401f7950
        const PowerUtils::PowerGrid* const GetPowerGrid(TESObjectREFR& arRefr) const;   // 0x1401f79f0
        bool UpdateWirelessConnection(TESObjectREFR& arRefr);   // 0x1401f7a90
        void AddDeletedItem(unsigned int aFormID, unsigned int aCount);   // 0x1401f7bf0
        void AddDeletedItem(const TESObjectREFR& arRefr);   // 0x1401f7d20
        unsigned int FindDeletedItem(unsigned int auiFormID) const;   // 0x1401f7d70
        unsigned int FindDeletedItem(const TESObjectREFR& arRefr) const;   // 0x1401f7dc0
        bool UseDeletedItem(const TESObjectREFR& arRefr);   // 0x1401f7e50
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);   // 0x1401f7ef0
        void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);   // 0x1401f8020
        void FinishLoadGame(TESObjectREFR& arRefr);   // 0x1401f8300
        void Revert();   // 0x1401f8350
        void Load(TESFile* apFile);   // 0x1401f8390
        void InitItem(TESForm* apOwner);   // 0x1401f84f0

    private:
        void CleanUpEmptyPowerGrids();   // 0x1401f8550

    public:
        PowerUtils::PowerGrid* pCurrentPowerGrid;   // 0x18
        BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;   // 0x20
        BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;   // 0x38
        int PowerRating;   // 0x50
        bool OffGridItems;   // 0x54
    };
}
