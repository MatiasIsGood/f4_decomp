// src/f4staging/f4blk_140760000_6_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140766720
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140766720 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS


// src: PDB 1.10.155
class BSNavmeshObstacleData : public NiRefObject {};
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = rhs.m_pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* object = rhs.m_pObject;
            if (object)
                object->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = object;
        }
        return *this;
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    }
};

template <class T, class RefCount>
class BSTSmartPointer
{
    T* object;

public:
    BSTSmartPointer() : object(0) {}

    BSTSmartPointer(const BSTSmartPointer& rhs) : object(rhs.object)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }

    ~BSTSmartPointer()
    {
        RefCount::Release(object);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        if (object != rhs.object)
        {
            T* incoming = rhs.object;
            if (incoming)
                _InterlockedIncrement(reinterpret_cast<long*>(&incoming->uiRefCount));
            RefCount::Release(object);
            object = incoming;
        }
        return *this;
    }
};

typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> NavmeshPointer;

class BSNavmeshInfo
{
public:
    bool GetNavMesh(NavmeshPointer& spNavMesh) const;
};

enum OBSTACLE_TASK_TYPE
{
    OBSTACLE_TASK_ADD = 0x10,
    OBSTACLE_TASK_ADD_VARIANT = 0x11,
    OBSTACLE_TASK_REMOVE = 0x20,
    OBSTACLE_TASK_REMOVE_VARIANT = 0x21,
    OBSTACLE_TASK_ADD_DOOR = 0x30,
    OBSTACLE_TASK_REMOVE_DOOR = 0x40,
    OBSTACLE_TASK_GROUP_MASK = 0x30
};

enum OBSTACLE_TASK_RESULT { OBSTACLE_TASK_RESULT_SUCCESS, OBSTACLE_TASK_RESULT_FAILLURE };

class ObstacleTaskNavMeshOperation
{
public:
    NiPointer<BSNavmeshObstacleData> spObstacle;
    OBSTACLE_TASK_TYPE eType;
    OBSTACLE_TASK_RESULT eResult;
    NavmeshPointer spNavMesh;

    ObstacleTaskNavMeshOperation(
        const NiPointer<BSNavmeshObstacleData>& apObstacle,
        OBSTACLE_TASK_TYPE aeType, const NavmeshPointer& source)
    {
        spObstacle = apObstacle;
        eType = aeType;
        spNavMesh = source;
    }
    
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }

    T& operator[](unsigned int index)
    {
        return static_cast<T*>(Allocator::QBuffer())[index];
    }

    void Remove(unsigned int index, unsigned int count);

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int index = AddUninitialized(functor, Allocator::QAllocSize(), sizeof(T));
        new (&static_cast<T*>(Allocator::QBuffer())[index]) T(value);
    }
};

namespace BSTaskJobber
{
    class Task
    {
        uint8_t pad00[0x18];
    };
}

class ObstacleTaskData : public BSTaskJobber::Task
{
    BSNavmeshInfo* pInfo;
    NavmeshPointer spSrcMesh;
    NavmeshPointer spNewNavMesh;
    BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> Operations;

public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& apObstacle,
                      OBSTACLE_TASK_TYPE aeType);
};

// src: PC_PDB_2019 0x140766720
bool ObstacleTaskData::AddOperation(const NiPointer<BSNavmeshObstacleData>& apObstacle,
                                    OBSTACLE_TASK_TYPE aeType)
{
    switch (aeType)
    {
    case OBSTACLE_TASK_REMOVE:
    case OBSTACLE_TASK_REMOVE_VARIANT:
    {
        bool canAdd = true;
        for (unsigned int index = 0; index < Operations.GetSize(); ++index)
        {
            const ObstacleTaskNavMeshOperation& operation = Operations[index];
            if (operation.spObstacle.m_pObject == apObstacle.m_pObject)
            {
                if ((operation.eType & OBSTACLE_TASK_GROUP_MASK) == OBSTACLE_TASK_ADD)
                {
                    Operations.Remove(index, 1);
                    --index;
                }
                else
                {
                    canAdd = false;
                }
            }
        }
        if (!canAdd)
            return false;
        break;
    }
    case OBSTACLE_TASK_ADD:
    case OBSTACLE_TASK_ADD_VARIANT:
        for (unsigned int index = 0; index < Operations.GetSize(); ++index)
        {
            const ObstacleTaskNavMeshOperation& operation = Operations[index];
            if (operation.spObstacle.m_pObject == apObstacle.m_pObject &&
                (operation.eType & OBSTACLE_TASK_GROUP_MASK) == OBSTACLE_TASK_ADD)
                return false;
        }
        break;

    case OBSTACLE_TASK_ADD_DOOR:
        for (unsigned int index = 0; index < Operations.GetSize(); ++index)
        {
            const ObstacleTaskNavMeshOperation& operation = Operations[index];
            if (operation.spObstacle.m_pObject == apObstacle.m_pObject &&
                operation.eType == OBSTACLE_TASK_ADD_DOOR)
                return false;
        }
        break;

    case OBSTACLE_TASK_REMOVE_DOOR:
        for (unsigned int index = 0; index < Operations.GetSize(); ++index)
        {
            const ObstacleTaskNavMeshOperation& operation = Operations[index];
            if (operation.spObstacle.m_pObject == apObstacle.m_pObject &&
                operation.eType == OBSTACLE_TASK_REMOVE_DOOR)
                return false;
        }
        break;

    default:
        return false;
    }

    NavmeshPointer spmesh;
    if (pInfo->GetNavMesh(spmesh))
    {
        Operations.PushBack(ObstacleTaskNavMeshOperation(apObstacle, aeType, spmesh));
        return true;
    }
    return false;
}
}   // namespace f4m_140766720
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
