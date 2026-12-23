// src/f4staging/f4blk_1422b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422b2070
namespace f4m_1422b2070 {
namespace Scaleform
{

template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<T>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    operator T*() const { return pObject; }

    T* pObject;
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int SID>
struct AllocatorDH
{
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

template <class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayDataDH : public ArrayDataBase<T, AllocatorDH<T, SID>, SizePolicy>
{
public:
    const void* pHeap;
};

namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
};

class ASStringManager
{
public:
    void* pHeap;
    void* pStringNodePages;
    void* pFreeStringNodes;
    void* pTextBufferPages;
    void* pFreeTextBuffers;
    void* pLog;
    size_t AllocSize;
    size_t StringSetTable;
    size_t StringSetBuckets;
    size_t StringSetCount;
    size_t StringSetReserve;
    size_t StringSetMask;
    size_t StringSetFlags;
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }

    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    void Clear()
    {
        AssignNode(&pNode->pManager->EmptyStringNode);
    }

    ASStringNode* pNode;
};

namespace AS3
{

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e);
};

class VectorBaseBase
{
public:
    virtual ~VectorBaseBase();

    bool Fixed;
    VM* pVM;
};

template <class T>
class VectorBase : public VectorBaseBase
{
public:
    template <class RT>
    void Pop(RT& result);

    ArrayDataDH<T, 2> V;
};

}
}
}

// src: PC_PDB_2019 0x1422b2070
template <>
template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Pop<Scaleform::GFx::ASString>(
    Scaleform::GFx::ASString& result)
{
    if (Fixed) {
        VM* vm = pVM;
        vm->ThrowSecurityError(VM::Error(VM::eVectorFixedError, *vm));
    }

    if (!Fixed && static_cast<uint32_t>(V.Size) > 0) {
        ArrayDataDH<Ptr<GFx::ASStringNode>, 2>& arr = V;
        Ptr<GFx::ASStringNode> val(arr.Data[arr.Size - 1]);
        size_t oldSize = arr.Size;
        size_t newSize = oldSize - 1;
        arr.ResizeNoConstruct(arr.pHeap, newSize);
        if (newSize > oldSize) {
            Ptr<GFx::ASStringNode>* p = arr.Data + oldSize;
            size_t count = newSize - oldSize;
            while (count) {
                new (p) Ptr<GFx::ASStringNode>();
                ++p;
                --count;
            }
        }
        if (val)
            result.AssignNode(val);
        else
            result.Clear();
    }
}
}   // namespace f4m_1422b2070
