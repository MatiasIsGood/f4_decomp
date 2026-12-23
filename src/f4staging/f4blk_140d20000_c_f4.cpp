// src/f4staging/f4blk_140d20000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d2cbf0
namespace f4m_140d2cbf0 {
// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class NiAVObject : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// QueueWithOverflow<NiPointer<NiAVObject>,64>: a fixed ring of N items that spills into a list.  src: modding community (Buffout 4
// PDB, name)
class Actor3DQueue {
public:
    // QueueWithOverflow<NiPointer<NiAVObject>,64>::Pop  // src: modding community (Buffout 4 PDB)
    bool FUN_140d321f0(NiPointer<NiAVObject>& item);
};

// CleanupQueue<`anonymous namespace'::Actor3DQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: modding community (Buffout 4 PDB)
class Actor3DCleanupQueue {
public:
    bool CleanNextItem();

    uint8_t pad00[0x80];
    Actor3DQueue queue;
};

// Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool Actor3DCleanupQueue::CleanNextItem()
{
    NiPointer<NiAVObject> item;
    return queue.FUN_140d321f0(item);
}
}   // namespace f4m_140d2cbf0

// @f4 0x140d2cd70
namespace f4m_140d2cd70 {
// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class BSCloneReserver : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// A fixed ring of N items that spills into a list when full.  src: PC_PDB_2019 (class name)
template <class T, uint32_t N>
class QueueWithOverflow {
public:
    // QueueWithOverflow<NiPointer<BSCloneReserver>, 64>::Pop  // src: PC_PDB_2019 0x140d31d40
    bool Pop(T& item);
};

// CleanupQueue<`anonymous namespace'::CloneReserverQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: PC_PDB_2019 (class name; the policy classes are in an unnamed namespace)
class CloneReserverCleanupQueue {
public:
    bool CleanNextItem();

    uint8_t pad00[0x80];
    QueueWithOverflow<NiPointer<BSCloneReserver>, 64> queue;
};

// Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool CloneReserverCleanupQueue::CleanNextItem()
{
    NiPointer<BSCloneReserver> item;
    return queue.Pop(item);
}
}   // namespace f4m_140d2cd70

// @f4 0x140d2cff0
namespace f4m_140d2cff0 {
// The base of Gamebryo's reference-counted objects.  src: modding community (Buffout 4 PDB)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI
class BSTempEffect : public NiRefObject {
};

// A counted reference to a Gamebryo object.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    T* object;
};

// A fixed ring of N items that spills into a list when full.  src: PC_PDB_2019 (class name)
template <class T, uint32_t N>
class QueueWithOverflow {
public:
    // QueueWithOverflow<NiPointer<BSTempEffect>, 16>::Pop  // src: PC_PDB_2019 0x140d31ed0
    bool Pop(T& item);
};

// CleanupQueue<`anonymous namespace'::TempEffectQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>  src: PC_PDB_2019 (class name; the policy classes are in an unnamed namespace)
class TempEffectCleanupQueue {
public:
    bool CleanNextItem();

    uint8_t pad00[0x80];
    QueueWithOverflow<NiPointer<BSTempEffect>, 16> queue;
};

// Takes the next item off the queue and lets it go; returns whether there was one.  src: modding community (Buffout 4
// PDB)
bool TempEffectCleanupQueue::CleanNextItem()
{
    NiPointer<BSTempEffect> item;
    return queue.Pop(item);
}
}   // namespace f4m_140d2cff0
