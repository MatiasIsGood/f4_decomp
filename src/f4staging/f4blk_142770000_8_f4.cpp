// src/f4staging/f4blk_142770000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x142778980
namespace f4m_142778980 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t aIndex) const { return static_cast<const T*>(this->data)[aIndex]; }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (apPtr) RefManager<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr) { if (aOther.pPtr) RefManager<T>::Acquire(aOther.pPtr); }
    ~BSTSmartPointer() { T* pObject = pPtr; if (pObject) RefManager<T>::Release(pObject); }
    BSTSmartPointer& operator=(const BSTSmartPointer& aOther) { if (aOther.pPtr != pPtr) { T* pOld = pPtr; pPtr = aOther.pPtr; if (pPtr) RefManager<T>::Acquire(pPtr); if (pOld) RefManager<T>::Release(pOld); } return *this; }
    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

namespace BSScript {

class IComplexType;
class ObjectTypeInfo;
class Object;

class TypeInfo {
public:
    enum RawType : uint32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7,
        kNoneArray = 11,
        kVarArray = 17,
        kComplexBase = 18,
    };

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;

    // src: reasoned (raw arrays 11..17; complex types flag an array with bit 0)
    bool IsArray() const
    {
        if (uData.eRawType >= kNoneArray && uData.eRawType <= kVarArray)
            return true;
        return uData.eRawType >= kComplexBase && (uData.uiRaw & 1) != 0;
    }

    union {
        RawType eRawType;
        IComplexType* pComplexType;
        uint64_t uiRaw;
    } uData;
};

class Variable {
public:
    ~Variable() { Cleanup(); }

    Variable AsVar() const;
    const BSTSmartPointer<Object>& AsObjectReference() const;
    const BSTSmartPointer<class Array>& AsArrayReference() const;

    TypeInfo VarType;
    uint64_t uiValue;

private:
    void Cleanup();
};

class IComplexType : public BSIntrusiveRefCounted {
public:
    virtual ~IComplexType();
};

class ObjectTypeInfo : public IComplexType {
public:
    void* sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
};

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

namespace Internal {

class VirtualMachine {
public:
    bool CanCastObject(const BSTSmartPointer<ObjectTypeInfo>& aTargetType, const BSTSmartPointer<Object>& aSourceObj) const;
};

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    virtual ~IFuncCallQuery();
};

class CodeTasklet : public IFuncCallQuery {
private:
    bool VarIsType(const TypeInfo& aTargetType, const Variable& aSource) const;

public:
    void* pStack;
    VirtualMachine& rkVM;
};

// src: PC_PDB_2019 0x142778980
bool CodeTasklet::VarIsType(const TypeInfo& aTargetType, const Variable& aSource) const
{
    bool bResult = aSource.VarType.uData.uiRaw == aTargetType.uData.uiRaw;
    if (!bResult) {
        TypeInfo::RawType eSourceType = aSource.VarType.GetRawType();
        if (eSourceType == TypeInfo::kVar) {
            bResult = VarIsType(aTargetType, aSource.AsVar());
        } else if (aSource.VarType.IsArray() && aTargetType.IsArray()) {
            BSTSmartPointer<Array> spArray(aSource.AsArrayReference());
            if (spArray.pPtr) {
                spArray.pPtr->ElementsLock.Lock();
                if (spArray.pPtr->ElementsA.QSize() > 0) {
                    bResult = true;
                    TypeInfo elementType = aTargetType;
                    if (elementType.IsArray()) {
                        if (elementType.uData.eRawType >= TypeInfo::kComplexBase)
                            elementType.uData.uiRaw &= ~1ull;
                        else {
                            TypeInfo::RawType eElementRawType = elementType.uData.eRawType;
                            if (eElementRawType >= TypeInfo::kNoneArray && eElementRawType <= TypeInfo::kVarArray)
                                eElementRawType = TypeInfo::RawType(eElementRawType - 10);
                            elementType.uData.eRawType = eElementRawType;
                        }
                    }
                    for (uint32_t i = 0; bResult && i < spArray.pPtr->ElementsA.QSize(); ++i)
                        bResult = VarIsType(elementType, spArray.pPtr->ElementsA[i]);
                }
                spArray.pPtr->ElementsLock.Unlock();
            }
        } else if (aTargetType.GetRawType() == TypeInfo::kObject) {
            bResult = eSourceType == TypeInfo::kNone;
            if (!bResult && eSourceType == TypeInfo::kObject) {
                BSTSmartPointer<ObjectTypeInfo> ptargetObjType(aTargetType.GetObjectTypeInfo());
                const BSTSmartPointer<Object>& spSourceObj = aSource.AsObjectReference();
                if (spSourceObj.pPtr) {
                    bResult = rkVM.CanCastObject(ptargetObjType, spSourceObj);
                } else {
                    BSTSmartPointer<ObjectTypeInfo> spSourceType(aSource.VarType.GetObjectTypeInfo());
                    BSTSmartPointer<ObjectTypeInfo> spCurrent(spSourceType);
                    while (!bResult && spCurrent.pPtr) {
                        bResult = spCurrent.pPtr == ptargetObjType.pPtr;
                        spCurrent = spCurrent.pPtr->pParentTypeInfo;
                    }
                    spCurrent = ptargetObjType;
                    while (!bResult && spCurrent.pPtr) {
                        bResult = spCurrent.pPtr == spSourceType.pPtr;
                        spCurrent = spCurrent.pPtr->pParentTypeInfo;
                    }
                }
            }
        } else if (aTargetType.GetRawType() == TypeInfo::kStruct) {
            bResult = eSourceType == TypeInfo::kNone;
        }
    }
    return bResult;
}

}

}
}   // namespace f4m_142778980
