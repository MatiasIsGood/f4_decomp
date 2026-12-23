// src/f4staging/f4blk_141b00000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141b0c080
namespace f4m_141b0c080 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};
namespace Json {
    // src: PC_PDB_2019 (class name); layout from jsoncpp (public source): value, type, comments, offsets.
    class Value {
    public:
        Value(const Value& other);

    private:
        union ValueHolder {
            long long int_;
            double real_;
            char* string_;
            void* map_;
        } value_;
        unsigned int type_;
        void* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}
template<class T> struct BSTListNode {
    BSTListNode* next;
    BSTListNode* previous;
    T value;
};
template<class T> class BSTListHeapAllocator {
protected:
    static BSTListNode<T>* AllocateNode() {
        return static_cast<BSTListNode<T>*>(MemoryManager::GetSingleton()->Allocate(sizeof(BSTListNode<T>), 0, false));
    }
};
template<class T, template<class> class A> class BSTList : public A<T> {
public:
    bool AddBack(const T& aValue);
private:
    BSTListNode<T>* pList;
};
// src: PC_PDB_2019 0x141b0c080
template<> bool BSTList<Json::Value, BSTListHeapAllocator>::AddBack(const Json::Value& aValue) {
    bool added = false;
    if (!pList) {
        pList = AllocateNode();
        if (pList) {
            pList->next = pList;
            pList->previous = pList;
        }
    }

    if (pList) {
        auto* entry = AllocateNode();
        if (entry) {
            new (&entry->value) Json::Value(aValue);
            entry->next = pList;
            entry->previous = pList->previous;
            pList->previous->next = entry;
            pList->previous = entry;
            added = true;
        }
    }
    return added;
}
}   // namespace f4m_141b0c080

// @f4 0x141b0cb00
namespace f4m_141b0cb00 {
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};
extern const void* DAT_142e0a838[];
extern const char DAT_142e0a848[];
extern unsigned int DAT_1438442c8;
extern unsigned int DAT_1438442e0;
extern unsigned int DAT_1438442f8;
extern void FUN_141b67820(void* listener, const BSFixedString& name, unsigned short port,
    unsigned int options, unsigned int bufferSize, unsigned int timeout);
// src: RTTI and executable string BSCompanionDirectListener identify the constructor.
void* ConstructCompanionDirectListener(void* listener)
{
    *static_cast<const void**>(listener) = DAT_142e0a838;

    FUN_141b67820(static_cast<char*>(listener) + 8, BSFixedString(DAT_142e0a848), 0x6978,
        DAT_1438442c8, DAT_1438442e0, DAT_1438442f8);
    return listener;
}
}   // namespace f4m_141b0cb00
