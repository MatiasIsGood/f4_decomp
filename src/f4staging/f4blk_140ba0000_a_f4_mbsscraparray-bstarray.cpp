// src/f4staging/f4blk_140ba0000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140baafc0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140baafc0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;

namespace BSContainer {
enum ForEachResult { STOP, CONTINUE };
}

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR {
public:
    void IncRefCount() { handleRefObject.IncRefCount(); }
    void DecRefCount() { handleRefObject.DecRefCount(); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

template <class T>
class NiPointer;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& smartPointer);

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const BSPointerHandle<T>& handle) : m_pObject(0) { FUN_14000ac90(handle, *this); }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)   // Q14: the pointer is stored before and after counting
    {
        T* object = other.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t capacity) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T)); }
    ~BSTArray()
    {
        if (this->data) {
            DestroyItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }

    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data);
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&(*this)[index]) T(item);
        return index;
    }
    template <class F>
    void ForEach(F& function)
    {
                T* position = begin();
        T*& it = position;   // Q14: the walk goes through a reference
        for (T* last = end(); it != last; ++it) {
            if (function(*it) != BSContainer::CONTINUE)
                break;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t capacity) : BSTArray<T, BSScrapArrayAllocator>(capacity) {}
};

namespace BuildABot {
struct ModChoice;

struct ModTreeNode {
    uint64_t unk00[4];
    BSTArray<ModChoice*> choices;
    uint64_t unk38[2];
    uint32_t selected;
};

BSPointerHandle<TESObjectREFR> QBuildRobot();
}

class RobotModMenu;

// The functions below take the variables of ShouldShowModSlot they work on.
struct FindNode {
    const BGSKeyword*& keyword;
    unsigned char& index;
    BuildABot::ModTreeNode*& node;
    FindNode(const BGSKeyword*& a, unsigned char& b, BuildABot::ModTreeNode*& c) : keyword(a), index(b), node(c) {}
};

struct EvalContainer;
struct AddModChoices;
BSContainer::ForEachResult FUN_140bae510(const EvalContainer* function, NiPointer<TESObjectREFR>& container);
void FUN_140bae650(const AddModChoices* function, BuildABot::ModChoice* choice);

struct EvalContainer {
    RobotModMenu* menu;
    NiPointer<TESObjectREFR>& robot;
    bool& result;
    const BGSKeyword*& keyword;
    BuildABot::ModTreeNode*& node;
    EvalContainer(RobotModMenu* a, NiPointer<TESObjectREFR>& b, bool& c, const BGSKeyword*& d, BuildABot::ModTreeNode*& e)
        : menu(a), robot(b), result(c), keyword(d), node(e) {}
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& container) const { return FUN_140bae510(this, container); }
};

struct AddModChoices {
    RobotModMenu* menu;
    NiPointer<TESObjectREFR>& robot;
    BuildABot::ModChoice*& currentSelectedMod;
    bool& result;
    AddModChoices(RobotModMenu* a, NiPointer<TESObjectREFR>& b, BuildABot::ModChoice*& c, bool& d)
        : menu(a), robot(b), currentSelectedMod(c), result(d) {}
    void operator()(BuildABot::ModChoice* choice) const { FUN_140bae650(this, choice); }
};

class BuildABotManager;
extern BuildABotManager* DAT_145a5f8a8;
void FUN_140bb3850(BuildABotManager* manager, const FindNode& function);

class RobotModMenu {
protected:
    bool ShouldShowModSlot(const BGSKeyword* apKeyword, unsigned char aIndex);

    uint64_t unk000[28];
    NiPointer<TESObjectREFR> spInventoryRef;
};

// src: PC_PDB_2019 0x140baafc0
bool RobotModMenu::ShouldShowModSlot(const BGSKeyword* apKeyword, unsigned char aIndex)
{
    NiPointer<TESObjectREFR> sprobot(BuildABot::QBuildRobot());
    bool bretVal = false;
    BSScrapArray<NiPointer<TESObjectREFR> > containerToEvalA(1);
    containerToEvalA.Add(spInventoryRef);

    BuildABot::ModTreeNode* pnode = 0;
    FindNode findNode(apKeyword, aIndex, pnode);
    FUN_140bb3850(DAT_145a5f8a8, findNode);

    BuildABot::ModChoice* pcurrentSelectedMod = pnode && pnode->selected < pnode->choices.QSize() ? pnode->choices[pnode->selected] : 0;
    EvalContainer evalContainer(this, sprobot, bretVal, apKeyword, pnode);
    containerToEvalA.ForEach(evalContainer);

    if (!bretVal && pnode) {
        AddModChoices addModChoices(this, sprobot, pcurrentSelectedMod, bretVal);
        for (BuildABot::ModChoice* choice : pnode->choices) {
            if (choice)
                addModChoices(choice);
        }
    }
    return bretVal;
}
}   // namespace f4m_140baafc0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
