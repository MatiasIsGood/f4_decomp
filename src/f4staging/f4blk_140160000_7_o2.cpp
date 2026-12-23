// src/f4staging/f4blk_140160000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140167220
namespace f4m_140167220 {
extern "C" void FUN_140168b20(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140166890 {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void FUN_140167220(Cls_140166890* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        FUN_140168b20(p);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
        self->ptr08 = nullptr;
    }
}
}   // namespace f4m_140167220

// @f4 0x140167830
namespace f4m_140167830 {
// src: PC_PDB_2019 (form component hierarchy)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
};

class SpellItem : public TESForm
{
};

class TESLevSpell : public TESForm
{
};

class TESShout : public TESForm
{
};

class TESSpellList : public BaseFormComponent
{
public:
    bool AddSpell(TESForm* apSpellIn);
    bool AddSpell(SpellItem* apSpell);
    bool AddSpell(TESLevSpell* apLevSpell);
    bool AddSpell(TESShout* apShout);

private:
    struct SpellData;
    SpellData* pSpellData;
};

extern __declspec(thread) bool DAT_146a8c6f9;

// src: PC_PDB_2019 0x140167830
bool TESSpellList::AddSpell(TESForm* apSpellIn)
{
    bool added = true;
    if (DAT_146a8c6f9)
    {
        AddSpell(static_cast<SpellItem*>(apSpellIn));
    }
    else if (SpellItem* spell = dynamic_cast<SpellItem*>(apSpellIn))
    {
        added = AddSpell(spell);
    }
    else if (TESLevSpell* leveledSpell = dynamic_cast<TESLevSpell*>(apSpellIn))
    {
        added = AddSpell(leveledSpell);
    }
    else if (TESShout* shout = dynamic_cast<TESShout*>(apSpellIn))
    {
        added = AddSpell(shout);
    }
    return added;
}
}   // namespace f4m_140167830

// @f4 0x140167930
namespace f4m_140167930 {
class SpellItem;
class TESLevSpell;
class TESShout;

class BaseFormComponent
{
public:
	const void* const* vtable;
};

class TESSpellList : public BaseFormComponent
{
public:
	struct SpellData
	{
		SpellItem** pSpells;
		TESLevSpell** pLevSpells;
		TESShout** pShouts;
		uint32_t iNumSpells;
		uint32_t iNumLevSpells;
		uint32_t iNumShouts;
	};

	void RemoveSpell(SpellItem* apSpell, bool abMaintainOrder);

	SpellData* pSpellData;
};

// src: PC_PDB_2019 0x140167930
void TESSpellList::RemoveSpell(SpellItem* apSpell, bool abMaintainOrder)
{
	if (pSpellData)
	{
		for (uint32_t i = 0; i < pSpellData->iNumSpells; ++i)
		{
			if (pSpellData->pSpells[i] == apSpell)
			{
				if (abMaintainOrder)
				{
					for (uint32_t j = i; j < pSpellData->iNumSpells - 1; ++j)
					{
						pSpellData->pSpells[j] = pSpellData->pSpells[j + 1];
					}
				}
				else
				{
					pSpellData->pSpells[i] = pSpellData->pSpells[pSpellData->iNumSpells - 1];
				}
				i = pSpellData->iNumSpells--;
			}
		}
	}
}
}   // namespace f4m_140167930

// @f4 0x1401679d0
namespace f4m_1401679d0 {
// addr: 0x1401679d0
// src: reasoned from disassembly shape

class TESLevSpell_1401679d0;

struct SpellData_1401679d0
{
    void** pSpellItems;
    TESLevSpell_1401679d0** pLevSpells;
    void** pShouts;
    uint32_t uiSpellItemCount;
    uint32_t uiLevSpellCount;
    uint32_t uiShoutCount;
    uint32_t unk24;
};

class TESSpellList_1401679d0
{
public:
    void* vtbl;
    SpellData_1401679d0* pSpellData;
};

void FUN_1401679d0(TESSpellList_1401679d0* self, TESLevSpell_1401679d0* apSpell, bool abMaintainOrder)
{
    if (!self->pSpellData)
        return;

    for (uint32_t i = 0; i < self->pSpellData->uiLevSpellCount; ++i)
    {
        if (self->pSpellData->pLevSpells[i] == apSpell)
        {
            TESLevSpell_1401679d0** pSlot = &self->pSpellData->pLevSpells[i];
            if (abMaintainOrder)
            {
                for (uint32_t j = i; j < self->pSpellData->uiLevSpellCount - 1; ++j)
                {
                    i = j + 1;
                    self->pSpellData->pLevSpells[j] = self->pSpellData->pLevSpells[i];
                }
            }
            else
            {
                *pSlot = self->pSpellData->pLevSpells[self->pSpellData->uiLevSpellCount - 1];
            }
            i = self->pSpellData->uiLevSpellCount--;
        }
    }
}
}   // namespace f4m_1401679d0

// @f4 0x140167a80
namespace f4m_140167a80 {
// addr: 0x140167a80
// src: PC_PDB_2019 0x140167a80
// src: public symbol name, PC_PDB_2019 0x140167a80
// TESSpellList::RemoveSpell(TESShout*, bool)

class TESShout_140167a80;

// TESSpellList::SpellData
struct SpellData_140167a80
{
    void** pSpellItems;                  // 0x00
    void** pLevSpells;                   // 0x08
    TESShout_140167a80** pShouts;        // 0x10
    uint32_t uiSpellItemCount;           // 0x18
    uint32_t uiLevSpellCount;            // 0x1C
    uint32_t uiShoutCount;               // 0x20
    uint32_t unk24;                      // 0x24
};

// TESSpellList
struct TESSpellList_140167a80
{
    void* pVtable;                       // 0x00
    SpellData_140167a80* pSpellData;     // 0x08

    void FUN_140167a80(TESShout_140167a80* apSpell, bool abMaintainOrder);
};

void TESSpellList_140167a80::FUN_140167a80(TESShout_140167a80* apSpell, bool abMaintainOrder)
{
    if (!pSpellData)
        return;

    for (uint32_t i = 0; i < pSpellData->uiShoutCount; ++i)
    {
        if (pSpellData->pShouts[i] == apSpell)
        {
            if (abMaintainOrder)
            {
                for (uint32_t j = i; j < pSpellData->uiShoutCount - 1; ++j)
                    pSpellData->pShouts[j] = pSpellData->pShouts[j + 1];
            }
            else
            {
                pSpellData->pShouts[i] = pSpellData->pShouts[pSpellData->uiShoutCount - 1];
            }

            i = pSpellData->uiShoutCount--;
        }
    }
}
}   // namespace f4m_140167a80

// @f4 0x140167b30
namespace f4m_140167b30 {
struct TESForm;

struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t m1a;
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cec50[];
extern unsigned char DAT_1436d7ed8[];
extern unsigned char DAT_1436d7f00[];
void FUN_140167930(void*, void*, unsigned char);
void FUN_1401679d0(void*, void*, unsigned char);
void FUN_140167a80(void*, void*, unsigned char);
void* FUN_142936c62(void*, int, void*, void*, int);

void FUN_140167b30(void* apThis, TESForm* apSpell, unsigned char abMaintainOrder)
{
    uint32_t type = apSpell->m1a;
    unsigned char maintain = abMaintainOrder;
    TESForm* form = apSpell;
    void* self = apThis;
    if (type != 0x19)
    {
        if (type != 0x55)
        {
            if (type != 0x7b)
            {
                return;
            }
            void* spell = FUN_142936c62(form, 0, DAT_1436cb140, DAT_1436d7f00, 0);
            FUN_140167a80(self, spell, maintain);
            return;
        }
        void* spell = FUN_142936c62(form, 0, DAT_1436cb140, DAT_1436d7ed8, 0);
        FUN_1401679d0(self, spell, maintain);
        return;
    }
    void* spell = FUN_142936c62(form, 0, DAT_1436cb140, DAT_1436cec50, 0);
    FUN_140167930(self, spell, maintain);
}
}   // namespace f4m_140167b30

// @f4 0x140167ce0
namespace f4m_140167ce0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class SpellItem : public TESForm
{
};

class TESLevSpell : public TESForm
{
};

class TESShout : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (TESSpellList)
class TESSpellList : public BaseFormComponent
{
public:
    // src: PC_PDB_2019 (TESSpellList::SpellData)
    struct SpellData
    {
        // src: reasoned name
        SpellItem** pSpells;        // 00
        // src: reasoned name
        TESLevSpell** pLevSpells;   // 08
        // src: reasoned name
        TESShout** pShouts;         // 10
        // src: reasoned name
        uint32_t iNumSpells;        // 18
        // src: reasoned name
        uint32_t iNumLevSpells;     // 1c
        // src: reasoned name
        uint32_t iNumShouts;        // 20
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    SpellData* pSpellData;          // 08
};

// src: PC_PDB_2019 0x140167ce0
void TESSpellList::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    if (!apSaveGameBuffer->GetChangeFlag(4))
        return;
    uint32_t count = pSpellData ? pSpellData->iNumSpells : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pSpells[i], 0);
    count = pSpellData ? pSpellData->iNumLevSpells : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pLevSpells[i], 0);
    count = pSpellData ? pSpellData->iNumShouts : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pShouts[i], 0);
}
}   // namespace f4m_140167ce0
