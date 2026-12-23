#include "f4_common.h"
#include "TESForm.h"
#include "Workshop_WorkshopMenuNode.h"

class TESConditionItem;
class ConstructibleItemArray;
class BGSSoundDescriptorForm;
class BGSLocalizedString;
class TESDataHandler;

// src: RTTI and the recipe's inherited sound component.
class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    BGSSoundDescriptorForm* pickupSound;
    BGSSoundDescriptorForm* putdownSound;
};

// src: RTTI and the recipe's inherited description component.
class TESDescription : public BaseFormComponent
{
public:
    unsigned int fileOffset;
    unsigned int chunkOffset;
    BGSLocalizedString* description;
};

// src: PC_PDB_2019 0x140243fc0
template <int KeywordType>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* keyword) const;
    const unsigned short* keywords;
    unsigned int count;
};

// src: RTTI and modding community recipe fields.
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    ConstructibleItemArray* requiredItems;
    TESConditionItem* conditions;
    TESForm* createdItem;
    BGSKeyword* workbenchKeyword;
    unsigned short createdCount;
    unsigned short priority;
    unsigned int recipeFlags;
    BGSTypedKeywordValueArray<9> filterKeywords;
};

// src: PC_PDB_2019 0x1404b0880
class BGSListForm : public TESForm
{
public:
    TESForm* GetItemAtIndex(unsigned int index);
};

namespace Workshop
{
    // src: PC_PDB_2019 0x1401f5a40
    bool WorkshopCanShowRecipe(BGSConstructibleObject* recipe, BGSKeyword* keyword);
}

namespace BSContainer
{
    // src: PC_PDB_2019 and the visitor's continue and stop results.
    enum ForEachResult : int { Stop, Continue };
}

// src: PC_PDB_2019 0x140bf9460
struct EntryAppender;
// Q14: The entry callback consumes only the low byte of its final argument.
BSContainer::ForEachResult FUN_140bf9460(const EntryAppender* append, TESForm* form, unsigned short row,
                                       unsigned short column, unsigned int uniqueID, unsigned char flags);

// src: PC_PDB_2019 0x140bfc5f0
struct lambda_0cff143973844d3e1b05509b97adb27c
{
    BGSConstructibleObject*& recipe;
    bool& hasArtObj;
    const EntryAppender& addEntry;
    Workshop::WorkshopMenuNode* const& entries;
    unsigned int& index;
    unsigned short& column;
    unsigned char& flags;
};

typedef lambda_0cff143973844d3e1b05509b97adb27c ArtObjectVisitor;

// src: PC_PDB_2019 0x140bfc5f0
class TESDataHandler
{
public:
    template <class Visitor>
    void ForEachFormOfType(ENUM_FORM_ID formType, const Visitor& visitor);
};

// src: The data handler singleton.
extern TESDataHandler* DAT_1458cf080;

// src: PC_PDB_2019 0x140bfa780
struct lambda_6287f40486250958315c197f118f8b01
{
    Workshop::WorkshopMenuNode*& category;
    const EntryAppender& addEntry;
    Workshop::WorkshopMenuNode* entries;
    unsigned int& index;
    unsigned short& column;
    unsigned char& flags;
    bool& added;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140bfa780
BSContainer::ForEachResult lambda_6287f40486250958315c197f118f8b01::operator()(TESForm* apForm) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    // Q14: Narrow the shifted flags before testing the deletion bit.
    if (apForm && !(static_cast<unsigned char>(apForm->iFormFlags >> 5) & 1))
    {
        BGSConstructibleObject* pobj = static_cast<BGSConstructibleObject*>(apForm);
        BGSKeyword* keyword = category->pFilterKeyword;
        const bool hasKeyword = keyword && pobj->filterKeywords.HasKeyword(keyword);
        if (hasKeyword)
        {
            const bool shouldDisplay = Workshop::WorkshopCanShowRecipe(pobj, category->pFilterKeyword);
            if (shouldDisplay || category->ChildA.size > 0)
            {
                const unsigned char listFormType = 0x5e;
                const ENUM_FORM_ID artObjectFormType = static_cast<ENUM_FORM_ID>(0x81);
                if (pobj->createdItem->cFormType == listFormType)
                {
                    TESForm* firstItem = static_cast<BGSListForm*>(pobj->createdItem)->GetItemAtIndex(0);
                    bool hasArtObj = false;
                    const ArtObjectVisitor visitor = {pobj, hasArtObj, addEntry, entries, index, column, flags};
                    DAT_1458cf080->ForEachFormOfType(artObjectFormType, visitor);
                    if (!hasArtObj)
                    {
                        unsigned short previousColumn = column++;
                        Workshop::WorkshopMenuNode* entry =
                            static_cast<Workshop::WorkshopMenuNode**>(entries->ChildA.data)[index];
                        FUN_140bf9460(&addEntry, firstItem, entry->uiRow, previousColumn, entry->uiUniqueID, flags);
                    }
                }
                else
                {
                    TESForm* displayForm;
                    if (category->ChildA.size <= 0 ||
                        !(displayForm = static_cast<Workshop::WorkshopMenuNode**>(category->ChildA.data)[0]->pForm))
                    {
                        displayForm = pobj->createdItem;
                    }

                    unsigned short previousColumn = column++;
                    Workshop::WorkshopMenuNode* entry =
                        static_cast<Workshop::WorkshopMenuNode**>(entries->ChildA.data)[index];
                    FUN_140bf9460(&addEntry, displayForm, entry->uiRow, previousColumn, entry->uiUniqueID, flags);
                }

                added = true;
                result = BSContainer::Stop;
            }
        }
    }

    return result;
}
