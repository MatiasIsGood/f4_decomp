// src/f4staging/f4blk_140350000_6_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x140356380
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140356380 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiExtraData : public NiRefObject {
public:
    BSFixedString name;
};

class NiObjectNET {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class NiAVObject : public NiObjectNET {};

template<class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* apCurrent) : current(apCurrent) {}
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
private:
    const T* current;
};

template<class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    const_iterator begin() const {
        const T* result = 0;
        if (size) result = static_cast<const T*>(QBuffer());
        return const_iterator(result);
    }
    const_iterator end() const {
        const T* result = 0;
        if (size) result = static_cast<const T*>(QBuffer()) + size;
        return const_iterator(result);
    }

    template<class Func>
    int ForEach(const Func& functor) const {
        for (const T& item : *this) {
            int result = functor(item);
            if (result != 1) {
                return result;
            }
        }
        return 1;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSConnectPoint {
    class Parent;
    typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;

    class Parents : public NiExtraData {
    public:
        BSTArray<ParentPtr> parents;
    };

    template<class Func>
    bool ForEachParent(NiAVObject* apObject, const Func& arFunc);
}

class ParentVisitor;
extern int FUN_1403539d0(const ParentVisitor* visitor, const BSConnectPoint::ParentPtr& parent);

class ParentVisitor {
public:
    int operator()(const BSConnectPoint::ParentPtr& parent) const { return FUN_1403539d0(this, parent); }
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
};

extern BSFixedString DAT_146542bc0;

// src: PC_PDB_2019 0x140356380
template<>
bool BSConnectPoint::ForEachParent<ParentVisitor>(NiAVObject* apObject, const ParentVisitor& arFunc)
{
    bool found = false;
    const Parents* parents = apObject ? static_cast<Parents*>(apObject->GetExtraData(DAT_146542bc0)) : 0;
    if (parents) {
        ParentVisitor func = arFunc;
        parents->parents.ForEach(func);
        found = true;
    }
    return found;
}

}   // namespace f4m_140356380
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
