// src/f4staging/f4blk_140210000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>

// @f4 0x1402118e0
namespace f4m_1402118e0 {
// src: modding community, form type IDs
enum WorkshopFormType {
    Keyword = 4,
    FormList = 0x5e,
    ConstructibleObject = 0x8f
};

namespace BSContainer {
// src: PC_PDB_2019, container callback result
enum ForEachResult { Stop, Continue };
}

class BGSListForm : public TESForm {
public:
    // src: PC_PDB_2019
    TESForm* GetItemAtIndex(unsigned int index);
    unsigned int QSizeOfArray() const;
};

// src: PC_PDB_2019, the const iterator returned by BSTArray
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element) : element(element) {}

    const T& operator*() const { return *element; }
    BSTArrayConstIterator operator+(size_t count) const
    {
        return BSTArrayConstIterator(element + count);
    }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    const T* element;
};

// src: RTTI and shared array layout
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data) + size);
    }

    // src: PC_PDB_2019, visit the elements until the callback stops
    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& visitor) const
    {
        for (auto current = begin(), last = end(); current != last; ++current) {
            if (visitor(*current) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    // src: reasoned name, append an element to the heap array
    void Add(const T& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned int index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != UINT32_MAX) {
            T* slot = static_cast<T*>(data) + index;
            if (slot)
                *slot = item;
        }
    }
};

struct BGSHotloadCompletedEvent;
template <class Event> class BSTEventSink;
class TESObjectList;

// src: modding community, event-source layout
template <class Event>
struct BSTEventSource {
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingUnregistrations;
    BSSpinLock lock;
    bool notifying;
};

// src: modding community, partial layout through the constructible object array
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent> {
public:
    bool singletonInitialized;
    TESObjectList* objectList;
    BSTArray<TESForm*> formArrays[ConstructibleObject + 1];
};

class BGSConstructibleObject;
namespace Workshop {
// src: PC_PDB_2019 class name, members named for their use in the menu tree
class WorkshopMenuNode {
public:
    WorkshopMenuNode();
    ~WorkshopMenuNode();
    bool CheckForValidChildren(BGSListForm* list);

    // src: reasoned names, node allocation and destruction use the default heap
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* storage)
    {
        MemoryManager::Instance().Deallocate(storage, false);
    }

    TESForm* keyword;
    WorkshopMenuNode* parent;
    BSTArray<WorkshopMenuNode*> children;
    BGSConstructibleObject* recipe;
    BGSConstructibleObject* sourceRecipe;
    TESForm* object;
    unsigned int uniqueID;
    unsigned short depth;
    unsigned short childIndex;
    bool selected;
};
}

using Workshop::WorkshopMenuNode;

// src: reasoned names for the menu-building captures

struct RecipeVisitor {
    RecipeVisitor(TESForm*& keyword, bool& show, WorkshopMenuNode*& child, unsigned short& depth)
        : keyword(keyword), show(show), child(child), depth(depth) {}

    // the inner lambda's out-of-line body (no decorated name in the map)
    BSContainer::ForEachResult FUN_140211bf0(TESForm* recipe) const;

    BSContainer::ForEachResult operator()(TESForm* recipe) const
    {
        return recipe ? FUN_140211bf0(recipe) : BSContainer::Continue;
    }

    TESForm*& keyword;
    bool& show;
    WorkshopMenuNode*& child;
    unsigned short& depth;
};

struct FormListVisitor {
    FormListVisitor(WorkshopMenuNode* parent, unsigned short& depth) : parent(parent), depth(depth) {}

    WorkshopMenuNode* parent;
    unsigned short& depth;
};

// src: PC_PDB_2019
void* AllocateDefaultAlignedBytes(size_t size);
extern TESDataHandler* DAT_1458cf080; // pinstanceS
extern unsigned int DAT_1458df624; // uiUniqueID
void FUN_1402258a0(BGSListForm* list, const FormListVisitor& visitor);


class lambda_73129c84541bfde391f8dbef643cbd40 {
public:
    BSContainer::ForEachResult operator()(TESForm* apForm) const;

    WorkshopMenuNode* parent;
    unsigned short& depth;
};

// src: PC_PDB_2019 0x1402118e0
BSContainer::ForEachResult lambda_73129c84541bfde391f8dbef643cbd40::operator()(TESForm* apForm) const
{
    if (apForm) {
        const unsigned int formType = apForm->cFormType;
        if (formType != Keyword) {
            if (formType == FormList) {
                BGSListForm* list = static_cast<BGSListForm*>(apForm);
                if (list->QSizeOfArray() && parent->CheckForValidChildren(list)) {
                    TESForm* keyword = list->GetItemAtIndex(0);
                    if (keyword && keyword->cFormType == Keyword) {
                        WorkshopMenuNode* child = ::new (AllocateDefaultAlignedBytes(sizeof(WorkshopMenuNode))) WorkshopMenuNode;
                        const unsigned int uniqueID = DAT_1458df624 + 1;
                        child->keyword = keyword;
                        child->uniqueID = uniqueID;
                        DAT_1458df624 = uniqueID;
                        child->parent = parent;
                        child->depth = depth;
                        child->childIndex = static_cast<unsigned short>(parent->children.size);
                        parent->children.Add(child);

                        unsigned short nextDepth = static_cast<unsigned short>(depth + 1);
                        FUN_1402258a0(list, FormListVisitor(child, nextDepth));
                    }
                }
            }
        } else {
            if (apForm != parent->keyword) {
                bool bshow = false;
                WorkshopMenuNode* pchild = new WorkshopMenuNode;
                const unsigned int uniqueID = DAT_1458df624 + 1;
                pchild->uniqueID = uniqueID;
                DAT_1458df624 = uniqueID;

                DAT_1458cf080->formArrays[ConstructibleObject].ForEach(RecipeVisitor(apForm, bshow, pchild, depth));

                if (bshow) {
                    pchild->keyword = apForm;
                    pchild->parent = parent;
                    pchild->depth = depth;
                    pchild->childIndex = static_cast<unsigned short>(parent->children.size);
                    parent->children.Add(pchild);
                } else {
                    delete pchild;
                }
            }

        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1402118e0
