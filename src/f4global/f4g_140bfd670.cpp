#include "IKeywordFormBase.h"
#include "TESForm.h"
#include "Workshop_WorkshopMenuNode.h"

using Workshop::WorkshopMenuNode;
enum WorkshopFormType { ActorForm = 0x2d, ArtObjectForm = 0x81, RecipeForm = 0x8f };

class BGSKeywordForm : public BaseFormComponent {
  public:
    // The secondary interface takes a keyword and optional instance data in slot one.
    struct KeywordOperations {
        void (*Destroy)(IKeywordFormBase *, unsigned);
        bool (*HasKeyword)(const IKeywordFormBase *, const BGSKeyword *, const void *);
    };

    bool HasKeyword(const BGSKeyword *keyword, const void *instanceData) const {
        const IKeywordFormBase &base = keywordInterface;
        const KeywordOperations *operations;
        memcpy(&operations, &base, sizeof(operations));
        return operations->HasKeyword(&base, keyword, instanceData);
    }

    // The art object passes the secondary subobject directly, without a nullable base conversion.
    IKeywordFormBase keywordInterface;
    BGSKeyword **ppKeywords;
    unsigned int numKeywords;
};

class BGSArtObject : public TESForm {
  public:
    char boundObjectData[0x68 - sizeof(TESForm)];
    BGSKeywordForm keywords;
};

class TESNPC : public TESForm {
  public:
    char actorComponents[0x158 - sizeof(TESForm)];
    BGSKeywordForm keywords;
};

class BGSConstructibleObject : public TESForm {
  public:
    char craftingComponents[0x60 - sizeof(TESForm)];
    TESForm *pCreatedItem;
};
extern BGSArtObject *FUN_1402e7e30(const BGSConstructibleObject *);
extern bool FUN_1401f6510(BGSConstructibleObject *);

typedef BSTArray<TESForm *, BSTArrayHeapAllocator> FormArray;
class TESDataHandler {
  public:
    char handlerState[0x68];
    FormArray pFormArrayA[159];
};
extern TESDataHandler *DAT_1458cf080;

// The callback consumes a 16-bit row and column and a single visibility byte.
struct SelectItem;
extern int FUN_140bf9460(const SelectItem *, TESForm *, unsigned short, unsigned short, unsigned, bool);
struct WireVisitor {
    SelectItem &add;
    WorkshopMenuNode *&node;
    bool &visible;
    unsigned short &column;
};
extern void FUN_140bfca20(TESDataHandler *, int, const WireVisitor &);
struct RecipeVisitor {
    WorkshopMenuNode *&parent;
    SelectItem &add;
    WorkshopMenuNode *owner;
    unsigned &index;
    unsigned short &column;
    bool &visible;
    bool &found;
};
extern int FUN_140bfa780(const RecipeVisitor *, TESForm *);
struct KeywordVisitor {
    BGSArtObject *&art;
    bool &special;
    SelectItem &add;
    TESForm *&form;
    WorkshopMenuNode *const &owner;
    unsigned &index;
    bool &visible;
    unsigned short &column;
    unsigned short &row;
    bool &found;
    int &result;
};
extern void FUN_140bfcb40(const BGSKeywordForm *, const KeywordVisitor &);

struct ActorArtVisitor {
    WorkshopMenuNode *&node;
    TESForm **pactor;
    bool &special;
    SelectItem &add;
    WorkshopMenuNode *owner;
    unsigned &index;
    bool &visible;
    unsigned short &column;
    unsigned short &row;
    bool &found;

    __forceinline int operator()(TESForm *form) const {
        TESForm *&actor = *pactor;
        int result = 1;
        BGSArtObject *art = static_cast<BGSArtObject *>(form);
        if (node->pRecipe) {
            KeywordVisitor visit = {art,     special, add, form,  owner, index,
                                    visible, column,  row, found, result};
            FUN_140bfcb40(&static_cast<TESNPC *>(actor)->keywords, visit);
        }
        return result;
    }
};

static inline bool Empty(const FormArray &forms) { return forms.size == 0; }
static inline TESForm **Begin(const FormArray &forms) {
    return Empty(forms) ? nullptr : static_cast<TESForm **>(forms.data);
}
static inline TESForm **End(const FormArray &forms) {
    return Empty(forms) ? nullptr : static_cast<TESForm **>(forms.data) + forms.size;
}

template <class Visitor> static __forceinline void ForEachForm(WorkshopFormType type, const Visitor &visit) {
    FormArray &forms = DAT_1458cf080->pFormArrayA[type];
    TESForm **begin = Begin(forms);
    TESForm **end = End(forms);
    for (; begin != end; ++begin)
        if (*begin && !visit(*begin))
            break;
}

struct FindRecipe {
    RecipeVisitor visitor;
    __forceinline int operator()(TESForm *form) const { return FUN_140bfa780(&visitor, form); }
};
static __forceinline WorkshopMenuNode *&ChildAt(WorkshopMenuNode *owner, unsigned index) {
    return static_cast<WorkshopMenuNode **>(owner->ChildA.data)[index];
}

namespace Workshop {
// The child pointer is the receiver of each recursive call. The shared node declaration omits this visitor
// template.
// src: PC_PDB_2019 0x140bfd670
void VisitSelectedChildren(WorkshopMenuNode *owner, SelectItem &arForEachFunc, unsigned short auiRow,
                           bool bVisitAllChildren, bool abVisible) {
    unsigned short uicolumn = 0;
    for (unsigned uiindex = 0; uiindex < owner->ChildA.size; ++uiindex) {
        bool bfound = false;
        if (ChildAt(owner, uiindex)->pRecipe) {
            bool biconSpecialCase =
                ChildAt(owner, uiindex)->pForm && (ChildAt(owner, uiindex)->pForm->cFormType == ActorForm ||
                                                   FUN_1402e7e30(ChildAt(owner, uiindex)->pRecipe));
            bool wire = FUN_1401f6510(ChildAt(owner, uiindex)->pRecipe);
            if (ChildAt(owner, uiindex)->pForm && !biconSpecialCase && !wire) {
                FUN_140bf9460(&arForEachFunc, ChildAt(owner, uiindex)->pForm, ChildAt(owner, uiindex)->uiRow,
                              ChildAt(owner, uiindex)->uiColumn, ChildAt(owner, uiindex)->uiUniqueID,
                              abVisible);
                ++uicolumn;
            } else {
                WorkshopMenuNode *pnode = ChildAt(owner, uiindex);
                TESForm *selected;
                if (!biconSpecialCase)
                    selected = ChildAt(owner, uiindex)->pRecipe->pCreatedItem;
                else
                    selected = ChildAt(owner, uiindex)->pForm;
                TESForm *pform = selected;
                if (FUN_1402e7e30(ChildAt(owner, uiindex)->pRecipe)) {
                    FUN_140bf9460(&arForEachFunc, FUN_1402e7e30(ChildAt(owner, uiindex)->pRecipe),
                                  ChildAt(owner, uiindex)->uiRow, ChildAt(owner, uiindex)->uiColumn,
                                  ChildAt(owner, uiindex)->uiUniqueID, abVisible);
                    ++uicolumn;
                } else if (pform->cFormType == ActorForm) {
                    ActorArtVisitor visit = {pnode,   &pform,    biconSpecialCase, arForEachFunc, owner,
                                             uiindex, abVisible, uicolumn,         auiRow,        bfound};
                    ForEachForm(ArtObjectForm, visit);
                } else if (wire) {
                    WireVisitor visit = {arForEachFunc, pnode, abVisible, uicolumn};
                    FUN_140bfca20(DAT_1458cf080, ArtObjectForm, visit);
                } else {
                    FUN_140bf9460(&arForEachFunc, pnode->pRecipe->pCreatedItem, pnode->uiRow, pnode->uiColumn,
                                  pnode->uiUniqueID, abVisible);
                    ++uicolumn;
                }
            }
        } else if (ChildAt(owner, uiindex)->pFilterKeyword) {
            for (WorkshopMenuNode *pnode = ChildAt(owner, uiindex); !bfound && pnode;
                 pnode = pnode->pParent) {
                FormArray &forms = DAT_1458cf080->pFormArrayA[ArtObjectForm];
                TESForm **it = Begin(forms);
                TESForm **end = End(forms);
                for (; it != end; ++it) {
                    BGSArtObject *art = static_cast<BGSArtObject *>(*it);
                    if (art && art->keywords.HasKeyword(pnode->pFilterKeyword, nullptr)) {
                        unsigned short col = uicolumn++;
                        WorkshopMenuNode *display = ChildAt(owner, uiindex);
                        FUN_140bf9460(&arForEachFunc, art, display->uiRow, col, display->uiUniqueID,
                                      abVisible);
                        bfound = true;
                        break;
                    }
                }
                if (!bfound) {
                    FindRecipe visit = {{pnode, arForEachFunc, owner, uiindex, uicolumn, abVisible, bfound}};
                    ForEachForm(RecipeForm, visit);
                }
            }
        }
        WorkshopMenuNode *next = ChildAt(owner, uiindex);
        if (next->bSelected || bVisitAllChildren)
            VisitSelectedChildren(next, arForEachFunc, auiRow + 1, bVisitAllChildren, next->bSelected);
    }
}
} // namespace Workshop
