// src/f4staging/f4blk_141320000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141323f50
namespace f4m_141323f50 {
namespace BSScript { class Object; class BoundScript; }
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    T* pObject;
};

namespace GameScript
{
    class ObjectBindPolicy
    {
    public:
        struct QueuedObject
        {
            QueuedObject(const QueuedObject& arOther);
            ~QueuedObject();

            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spObject;       // 0x00
            BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> spScript;  // 0x08
            BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> spScript2; // 0x10

            QueuedObject& operator=(const QueuedObject& arOther)
            {
                spObject = arOther.spObject;
                spScript = arOther.spScript;
                spScript2 = arOther.spScript2;
                return *this;
            }
        };
    };
}

template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther);

    uint32_t uiSize;    // 0x00
    union
    {
        T* pExternalStorage;            // 0x08
        unsigned char InternalStorage[24];
    };
};

// src: PC_PDB_2019 0x141323f50
template <>
BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>& BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::operator=(const BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>& arOther)
{
    typedef GameScript::ObjectBindPolicy::QueuedObject QO;
    if (arOther.uiSize == 1)
    {
        if (uiSize == 1)
            *reinterpret_cast<QO*>(InternalStorage) = *reinterpret_cast<const QO*>(arOther.InternalStorage);
        else
            new (InternalStorage) QO(*reinterpret_cast<const QO*>(arOther.InternalStorage));
    }
    else
    {
        if (uiSize == 1)
            reinterpret_cast<QO*>(InternalStorage)->~QO();
        pExternalStorage = arOther.pExternalStorage;
    }
    uiSize = arOther.uiSize;
    return *this;
}
}   // namespace f4m_141323f50
