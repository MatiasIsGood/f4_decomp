// src: PC_PDB_2019 0x1412c9f10 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member and method names, layouts)
#include "f4_common.h"
#include "BSScrapArray.h"

// Private stand-ins until include/ has the types.

struct BSAnimationGraphEvent;

// src: PDB 1.10.155 (the event sink)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

// src: PDB 1.10.155 (RegisterSink with its parameter), shared map name
template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

// the scrap allocator's const buffer accessor, which BSScrapArray.h declares, with the body of the game's own copy
// (0x140036310); the game's code inlines it
inline const void* BSScrapArrayAllocator::QBuffer() const
{
    return data;
}

// src: PDB 1.10.155 (member, the constructors and the destructor); the copy constructor member-wise and the
// destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (the array over the shared BSScrapArray.h and BSTArray.h base types: QEmpty, the const begin and
// end); the inline members with their bodies as the template defines them; an empty array gives null iterators
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }

    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (the scrap array)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// the sentinel entry every empty scatter table points to, a global the shared map does not name
extern unsigned char DAT_14380af44;

// src: PDB 1.10.155 (the callback list map's members, as one stand-in: uiSize, uiAvail, uiLastFree, pTerminator, pTable;
// the name is ours)
class CallbackListMap
{
public:
    CallbackListMap() : uiSize(0), uiAvail(0), uiLastFree(0), pTerminator(&DAT_14380af44), pTable(0) {}

    uint8_t unknown000[4];
    unsigned int uiSize;
    unsigned int uiAvail;
    unsigned int uiLastFree;
    unsigned char* pTerminator;
    uint8_t unknown010[8];
    unsigned char* pTable;
};

namespace GameScript
{
namespace Internal
{
// src: PDB 1.10.155 (member and the constructor)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (bases, members and the constructor with its parameters)
class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    AnimationCallbacks(unsigned int auiFormID, const BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>& aEventSourcesA);

    virtual int ProcessEvent(const BSAnimationGraphEvent& arEvent, void* apSource);

    unsigned int uiFormID;
    uint8_t unknown010[8];
    CallbackListMap kCallbackList;
};

AnimationCallbacks::AnimationCallbacks(unsigned int auiFormID,
                                       const BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>& aEventSourcesA)
    : uiFormID(auiFormID)
{
    for (BSTArrayConstIterator<BSTEventSource<BSAnimationGraphEvent>*> it = aEventSourcesA.begin(),
                                                                      itEnd = aEventSourcesA.end();
         it != itEnd; ++it)
    {
        if (*it)
            (*it)->RegisterSink(this);
    }
}
}
}



