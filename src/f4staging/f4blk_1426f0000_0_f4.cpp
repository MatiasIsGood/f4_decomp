// src/f4staging/f4blk_1426f0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1426f0960
namespace f4m_1426f0960 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class BSFixedString {
public:
    ~BSFixedString();
    void* pData;
};

void* FUN_1412e9d00(void* apPointer, uint32_t auiFlags);
void* FUN_1426f2390(void* apPointer, uint32_t auiFlags);
void* FUN_1426f2430(void* apPointer, uint32_t auiFlags);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSScript {

class Object;
class Struct;
class Array;

class IComplexType {
public:
    virtual ~IComplexType();
    virtual uint32_t GetRawType() const;
};

class TypeInfo {
public:
    enum RawType {
        kNoneType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7,
        kArrayStart = 11,
        kArrayEnd = 17,
        kTypeEnd = 18
    };
    union Data {
        RawType eRawType;
        uint64_t uiValue;
        IComplexType* pComplex;
    };

    bool IsArray() const
    {
        uint32_t t = uData.eRawType;
        if (t >= kArrayStart && t <= kArrayEnd)
            return true;
        return t >= kTypeEnd && (t & 1);
    }
    bool IsComplexArray() const
    {
        uint32_t t = uData.eRawType;
        return (t >= kArrayStart && t <= kArrayEnd) || (uData.uiValue & 1);
    }
    
    __forceinline RawType GetRawTypeInl() const
    {
        uint32_t t = uData.eRawType;
        if (t < kTypeEnd)
            return (RawType)t;
        IComplexType* p = IsComplexArray() ? (IComplexType*)(uData.uiValue & ~(uint64_t)1) : uData.pComplex;
        return (RawType)(p->GetRawType() + (IsComplexArray() ? 10 : 0));
        
    }
    RawType GetRawType() const;

    Data uData;
};

class Variable {
public:
    ~Variable() { Cleanup(); }
    void Cleanup();

    TypeInfo VarType;
    uint64_t uiValue;

    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

}

// src: PC_PDB_2019 0x1426f0960
void BSScript::Variable::Cleanup()
{
    MemoryContextScope ctx(0x12);
    if (VarType.IsArray()) {
        FUN_1426f2390(&uiValue, 0);
    } else {
        TypeInfo::RawType t = VarType.GetRawTypeInl();
        if (t == TypeInfo::kString) {
            reinterpret_cast<BSFixedString*>(&uiValue)->~BSFixedString();
        } else if (VarType.GetRawType() == TypeInfo::kObject) {
        FUN_1412e9d00(&uiValue, 0);
    } else if (VarType.GetRawType() == TypeInfo::kStruct) {
        FUN_1426f2430(&uiValue, 0);
    } else if (VarType.GetRawType() == TypeInfo::kVar) {
        delete reinterpret_cast<Variable*>(uiValue);
    }
    }
    
    uiValue = 0;
}
}   // namespace f4m_1426f0960

// @f4 0x1426f0ad0
namespace f4m_1426f0ad0 {
// src: PC_PDB_2019 0x1426f0ad0

// src: PC_PDB_2019 (class name)
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
    void* Allocate(unsigned int auiSize) const;

    uint32_t uiUsed;
    uint32_t uiShift;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class E, class A, unsigned int N, unsigned int M>
class BSTBTreePolicy : public A {
public:
    struct Node {
        char pad00[0x30];
        Node* pChild;
        char pad38[0x30];
        uint32_t uiCount;
        char pad6c[0x14];
    };

    BSTBTreePolicy() : pRoot(0), pFree(0)
    {
        Node* pNode = static_cast<Node*>(this->Allocate(N));
        pNode->uiCount = 0;
        pNode->pChild = 0;
        pRoot = pNode;
    }
    ~BSTBTreePolicy();

    Node* pRoot;
    void* pFree;
};

// src: PC_PDB_2019 (class name)
template <class K>
class BSTScrapSet {
public:
    struct Entry {
        K key;
    };

    BSTBTreePolicy<K, K, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

namespace BSScript {
class Variable;

// src: PC_PDB_2019 (class name)
class Object {
    friend class Variable;
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiDepth) const;
};

// src: PC_PDB_2019 (class name)
class Struct {
    friend class Variable;
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiDepth) const;
};

// src: PC_PDB_2019 (class name)
class Array {
    friend class Variable;
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiDepth) const;
};

// src: PC_PDB_2019 (class name)
class IComplexType {
public:
    virtual ~IComplexType();
    virtual unsigned int GetRawType() const;
};

// src: PC_PDB_2019 (class name)
class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7,
        kArrayStart = 11,
        kArrayEnd = 17,
        kComplexStart = 18
    };

    RawType GetRawType() const;

    bool IsArray() const
    {
        uint32_t uiType = static_cast<uint32_t>(uiRawType);
        return (uiType >= kArrayStart && uiType <= kArrayEnd) || (uiType >= kComplexStart && (uiRawType & 1) != 0);
    }

    IComplexType* GetComplexType() const
    {
        return reinterpret_cast<IComplexType*>(IsArray() ? (uiRawType & ~1ui64) : uiRawType);
    }

    unsigned int GetUnmangledRawType() const
    {
        if (static_cast<uint32_t>(uiRawType) < kComplexStart) {
            return static_cast<uint32_t>(uiRawType);
        }
        return GetComplexType()->GetRawType() + (IsArray() ? 10 : 0);
    }

    unsigned __int64 uiRawType;
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    T* get() const { return pObject; }
    T* pObject;
};

extern BSTSmartPointer<Object> DAT_14671e5e0;
extern BSTSmartPointer<Struct> DAT_14671e5e8;
extern BSTSmartPointer<Array> DAT_14671e5f0;

// src: PC_PDB_2019 (class name)
class Variable {
public:
    bool IsArray() const { return VarType.IsArray(); }
    bool IsObject() const { return VarType.GetRawType() == TypeInfo::kObject; }
    bool IsStruct() const { return VarType.GetRawType() == TypeInfo::kStruct; }

    const BSTSmartPointer<Object>& GetObject() const
    {
        return *(IsObject() ? reinterpret_cast<const BSTSmartPointer<Object>*>(&uiValue) : &DAT_14671e5e0);
    }
    const BSTSmartPointer<Struct>& GetStruct() const
    {
        return *(IsStruct() ? reinterpret_cast<const BSTSmartPointer<Struct>*>(&uiValue) : &DAT_14671e5e8);
    }
    const BSTSmartPointer<Array>& GetArray() const
    {
        return *(IsArray() ? reinterpret_cast<const BSTSmartPointer<Array>*>(&uiValue) : &DAT_14671e5f0);
    }

    void SetToNone();

private:
    void ClearIfRefTo(unsigned __int64 auiRef);

public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 0x1426f0ad0
void Variable::ClearIfRefTo(unsigned __int64 auiRef)
{
    TypeInfo::RawType eType = VarType.GetRawType();
    if (eType != TypeInfo::kNone) {
        if ((VarType.IsArray() || eType == TypeInfo::kObject || eType == TypeInfo::kVar || eType == TypeInfo::kStruct) && !uiValue) {
            return;
        }
        unsigned int uiType = VarType.GetUnmangledRawType();
        BSTScrapSet<unsigned __int64> countedObjects;
        if (IsArray()) {
            Array* pArray = GetArray().get();
            if ((unsigned __int64)pArray == auiRef || pArray->CountRefsToRef(auiRef, countedObjects, 4)) {
                SetToNone();
            }
        } else if (uiType == TypeInfo::kObject) {
            Object* pObject = GetObject().get();
            if ((unsigned __int64)pObject == auiRef || pObject->CountRefsToRef(auiRef, countedObjects, 4)) {
                SetToNone();
            }
        } else if (uiType == TypeInfo::kStruct) {
            Struct* pStruct = GetStruct().get();
            if ((unsigned __int64)pStruct == auiRef || pStruct->CountRefsToRef(auiRef, countedObjects, 4)) {
                SetToNone();
            }
        }
    }
}
}
}   // namespace f4m_1426f0ad0

// @f4 0x1426f0fb0
namespace f4m_1426f0fb0 {
// src: PC_PDB_2019 0x1426f0fb0

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoMemContext {
    uint32_t uiOldContext;

    AutoMemContext(uint32_t uiNewContext) : uiOldContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = uiNewContext;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = uiOldContext;
    }
};

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BSScript {
    class Object {
    public:
        ~Object();
        void IncRef();
        uint32_t DecRef();

        static void operator delete(void* apMem) {
            MemoryManager::Instance().Deallocate(apMem, false);
        }
    };

    class Struct {
    public:
        ~Struct();

        static void operator delete(void* apMem) {
            MemoryManager::Instance().Deallocate(apMem, false);
        }

        long iRefCount;
    };

    class Array {
    public:
        ~Array();

        static void operator delete(void* apMem) {
            MemoryManager::Instance().Deallocate(apMem, false);
        }

        long iRefCount;
    };

    template <class T>
    struct BSTSmartPointerIntrusiveRefCount {
        static void Acquire(T* apObj) {
            _InterlockedIncrement(&apObj->iRefCount);
        }
        static void Release(T* apObj) {
            if (_InterlockedDecrement(&apObj->iRefCount) == 0) {
                delete apObj;
            }
        }
    };

    struct ObjectRefCountPolicy {
        static void Acquire(Object* apObj) {
            apObj->IncRef();
        }
        static void Release(Object* apObj) {
            if (apObj->DecRef() == 0) {
                delete apObj;
            }
        }
    };

    template <class T, class Policy = BSTSmartPointerIntrusiveRefCount<T> >
    class BSTSmartPointer {
    public:
        BSTSmartPointer(T* apObj) : pPointer(apObj) {
            if (pPointer) {
                Policy::Acquire(pPointer);
            }
        }

        BSTSmartPointer(const BSTSmartPointer& arOther) {
            T* p = arOther.pPointer;
            pPointer = p;
            if (p) {
                Policy::Acquire(p);
            }
        }

        ~BSTSmartPointer() {
            if (pPointer) {
                Policy::Release(pPointer);
            }
        }

        T* GetPtr() const { return pPointer; }

        T* pPointer;
    };

    class TypeInfo {
    public:
        enum RawType {
            kType_None = 0,
            kType_Object = 1,
            kType_String = 2,
            kType_Int = 3,
            kType_Float = 4,
            kType_Bool = 5,
            kType_Var = 6,
            kType_Struct = 7,
            kType_ArrayStart = 11,
            kType_ArrayEnd = 17,
            kType_DynamicStart = 18
        };

        TypeInfo() : uiRawType(0) {
            SetRawType(kType_None);
        }

        void SetRawType(RawType aeType) {
            *reinterpret_cast<uint32_t*>(&uiRawType) = static_cast<uint32_t>(aeType);
        }

        RawType GetRawType() const;

        bool IsArray() const {
            uint32_t uiType = static_cast<uint32_t>(uiRawType);
            return (uiType >= kType_ArrayStart && uiType <= kType_ArrayEnd) ||
                   (uiType >= kType_DynamicStart && (uiType & 1) != 0);
        }

        uint64_t uiRawType;
    };

    class Variable {
    public:
        Variable() : VarType(), uiValue(0) {}

        Variable(const Variable& arOther) : VarType(), uiValue(0) {
            Assign(arOther);
        }

        ~Variable() {
            Cleanup();
        }

        bool IsArray() const { return VarType.IsArray(); }
        bool IsString() const { return VarType.GetRawType() == TypeInfo::kType_String; }
        bool IsObject() const { return VarType.GetRawType() == TypeInfo::kType_Object; }
        bool IsStruct() const { return VarType.GetRawType() == TypeInfo::kType_Struct; }
        bool IsVar() const { return VarType.GetRawType() == TypeInfo::kType_Var; }
        bool IsNone() const { return VarType.GetRawType() == TypeInfo::kType_None; }

        const BSFixedString& GetString() const;
        BSTSmartPointer<Object, ObjectRefCountPolicy> GetObject() const;
        BSTSmartPointer<Struct> GetStruct() const;
        BSTSmartPointer<Array> GetArray() const;
        Variable AsVar() const;

        void SetObjectValue(const BSTSmartPointer<Object, ObjectRefCountPolicy>& arObj) {
            new (&uiValue) BSTSmartPointer<Object, ObjectRefCountPolicy>(arObj);
        }
        void SetStructValue(const BSTSmartPointer<Struct>& arStruct) {
            new (&uiValue) BSTSmartPointer<Struct>(arStruct);
        }
        void SetArrayValue(const BSTSmartPointer<Array>& arArray) {
            new (&uiValue) BSTSmartPointer<Array>(arArray);
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

    public:
        TypeInfo VarType;
        uint64_t uiValue;
    };
}

extern BSFixedString DAT_14671e5d8;
extern BSScript::BSTSmartPointer<BSScript::Object, BSScript::ObjectRefCountPolicy> DAT_14671e5e0;
extern BSScript::BSTSmartPointer<BSScript::Struct> DAT_14671e5e8;
extern BSScript::BSTSmartPointer<BSScript::Array> DAT_14671e5f0;

inline const BSFixedString& BSScript::Variable::GetString() const {
    if (IsString() && uiValue != 0) {
        return *reinterpret_cast<const BSFixedString*>(&uiValue);
    }
    return DAT_14671e5d8;
}

inline BSScript::BSTSmartPointer<BSScript::Object, BSScript::ObjectRefCountPolicy> BSScript::Variable::GetObject() const {
    return *(IsObject() ? reinterpret_cast<const BSTSmartPointer<Object, ObjectRefCountPolicy>*>(&uiValue) : &DAT_14671e5e0);
}

inline BSScript::BSTSmartPointer<BSScript::Struct> BSScript::Variable::GetStruct() const {
    return *(IsStruct() ? reinterpret_cast<const BSTSmartPointer<Struct>*>(&uiValue) : &DAT_14671e5e8);
}

inline BSScript::BSTSmartPointer<BSScript::Array> BSScript::Variable::GetArray() const {
    return *(IsArray() ? reinterpret_cast<const BSTSmartPointer<Array>*>(&uiValue) : &DAT_14671e5f0);
}

void BSScript::Variable::Assign(const Variable& arOther) {
    AutoMemContext memContext(0x12);
    Cleanup();

    if (arOther.IsArray()) {
        SetArrayValue(arOther.GetArray());
    } else if (arOther.IsString()) {
        BSFixedString sother(arOther.GetString());
        if (arOther.uiValue) { if (arOther.VarType.uiRawType) new (&uiValue) BSFixedString(sother); else new (&uiValue) BSFixedString(sother); } else new (&uiValue) BSFixedString(sother);
    } else if (arOther.IsObject()) {
        SetObjectValue(arOther.GetObject());
    } else if (arOther.IsStruct()) {
        SetStructValue(arOther.GetStruct());
    } else if (arOther.IsVar()) {
        Variable otherVar(arOther.AsVar());
        if (otherVar.IsNone()) {
            uiValue = 0;
        } else {
            uiValue = reinterpret_cast<uint64_t>(new Variable(otherVar));
        }
    } else {
        uiValue = arOther.uiValue;
    }

    VarType = arOther.VarType;
}
}   // namespace f4m_1426f0fb0
