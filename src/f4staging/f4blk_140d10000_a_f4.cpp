// src/f4staging/f4blk_140d10000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140d1a050
namespace f4m_140d1a050 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern SettingT<INISettingCollection> iCollisionSoundTimeDelta;

class MemoryManager {
public:
    void Deallocate(void* storage, bool aligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

template <class T>
class BSTListNode {
public:
    BSTListNode* next;
    BSTListNode* previous;
    T value;

    void Unlink() {
        previous->next = next;
        next->previous = previous;
        previous = nullptr;
        next = nullptr;
    }
};

class BSTListHeapAllocator {};

template <class T, class Allocator>
class BSTList {
    typedef BSTListNode<T> Node;

public:
    class Iterator {
    public:
        explicit Iterator(Node* node) : node(node) {}
        bool operator!=(const Iterator& other) const { return node != other.node; }
        const T& operator*() const { return node->value; }
        ~Iterator() {}

    private:
        friend class BSTList;
        Node* node;
    };

    Iterator begin() const { return Iterator(sentinel ? sentinel->next : nullptr); }
    Iterator end() const { return Iterator(sentinel); }

    Iterator erase(Iterator position) {
        Node* node = position.node;
        Node* next = node->next;
        node->Unlink();
        MemoryManager::GetSingleton()->Deallocate(node, false);
        return Iterator(next);
    }

private:
    Node* sentinel;
};

class BGSImpactManager {
public:
    void CleanCollisionSoundHistory(unsigned __int64 timestamp);

private:
    struct CollisionSoundHistoryItem {
        unsigned int firstMaterial;
        unsigned int secondMaterial;
        unsigned __int64 timestamp;
    };

    unsigned char managerState[0x20];
    BSTList<CollisionSoundHistoryItem, BSTListHeapAllocator> collisionSoundHistory;
};

// src: PC_PDB_2019 0x140d1a050
void BGSImpactManager::CleanCollisionSoundHistory(unsigned __int64 timestamp) {
    auto item = collisionSoundHistory.begin();
    while (item != collisionSoundHistory.end() &&
           timestamp - (*item).timestamp > static_cast<unsigned int>(iCollisionSoundTimeDelta.uValue.i))
        item = collisionSoundHistory.erase(item);
}
}   // namespace f4m_140d1a050

// @f4 0x140d1a130
namespace f4m_140d1a130 {
class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class NiPoint3A
{
public:
    float x, y, z, w;
};

class TESObjectREFR;

class TESForm
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual const char* GetFormEditorID();
};

class BGSImpactDataSet : public TESForm
{
};

struct ImpactDataSetArray
{
    class Iterator
    {
    public:
        Iterator(BGSImpactDataSet** apItem) : item(apItem) {}
        BGSImpactDataSet* operator*() const { return *item; }
        void operator++() { ++item; }
        bool operator!=(const Iterator& arOther) const { return item != arOther.item; }
        BGSImpactDataSet** item;
    };

    Iterator begin()
    {
        BGSImpactDataSet** first = 0;
        if (base.size)
            first = (BGSImpactDataSet**)allocator.data;
        return Iterator(first);
    }
    Iterator end()
    {
        BGSImpactDataSet** last;
        if (!base.size)
            last = 0;
        else
            last = (BGSImpactDataSet**)allocator.data + base.size;
        return Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESDataHandler
{
public:
    uint8_t unk00[0xa28];
    ImpactDataSetArray impactDataSets;
};

extern TESDataHandler* DAT_1458cf080;

class BGSImpactManager
{
public:
    bool PlayImpactEffect(TESObjectREFR* apRefObject, const char* apString, const char* apNodeString,
                          const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
    bool PlayImpactEffect(TESObjectREFR* apRefObject, BGSImpactDataSet* apImpactDataSet, const BSFixedString& arNodeString,
                          const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
};

struct FindImpactDataSetByName
{
    FindImpactDataSetByName(const char* apString) : name(apString), result(0) {}
    bool operator()(BGSImpactDataSet* apImpactDataSet)
    {
        if (!apImpactDataSet)
            return false;
        const char* pSearchName = name.QString();
        if (_stricmp(pSearchName, apImpactDataSet->GetFormEditorID()))
            return false;
        result = apImpactDataSet;
        return true;
    }

    BSFixedString name;
    BGSImpactDataSet* result;
};

template <class Functor>
__forceinline void ForEachImpactDataSet(Functor& func)
{
    for (BGSImpactDataSet* pCurrent : DAT_1458cf080->impactDataSets)
    {
        if (func(pCurrent))
            break;
    }
}

// src: PC_PDB_2019 0x140d1a130
bool BGSImpactManager::PlayImpactEffect(TESObjectREFR* apRefObject, const char* apString, const char* apNodeString,
                                        const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation)
{
    FindImpactDataSetByName func(apString);
    ForEachImpactDataSet(func);
    return PlayImpactEffect(apRefObject, func.result, BSFixedString(apNodeString), aPickDir, afPickLength,
                            abApplyNodeRotation, abUseNodeLocalRotation);
}
}   // namespace f4m_140d1a130
