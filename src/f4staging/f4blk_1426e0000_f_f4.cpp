// src/f4staging/f4blk_1426e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1426ef070
namespace f4m_1426ef070 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs);

    const char* data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext
{
    uint32_t value;
};

struct ScriptTypeInfo
{
    uint32_t FUN_1404de1a0() const;

    uint64_t raw;
};

struct ScriptVariable
{
    void FUN_1426f0960();
    void FUN_1426ef070(const BSFixedString& text);

    ScriptTypeInfo type;
    void* value;
};

void ScriptVariable::FUN_1426ef070(const BSFixedString& text)
{
    if (type.FUN_1404de1a0() == 2)
    {
        SavedContext saved = { DAT_146a8c9c0 };
        DAT_146a8c9c0 = 0x12;
        FUN_1426f0960();
        new (&value) BSFixedString(text);
        DAT_146a8c9c0 = saved.value;
    }
}
}   // namespace f4m_1426ef070

// @f4 0x1426ef370
namespace f4m_1426ef370 {
class MemoryManager;
namespace BSScript {
class TypeInfo;
class Variable;
}
namespace BSScript {
class TypeInfo {
public:
    enum RawType {};
public:
    BSScript::TypeInfo::RawType GetRawType() const;
};
class Variable {
public:
    void FromVar(BSScript::Variable const & apValue);
private:
    void Cleanup();
    void Assign(BSScript::Variable const &);
};
}
class MemoryManager {
    friend class BSScript::Variable;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1426ef370
void BSScript::Variable::FromVar(BSScript::Variable const & apValue)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&apValue;
    uint32_t RVar2;
    uint8_t *this_00;

    RVar2 = ((uint32_t)(((BSScript::TypeInfo *)((uint8_t *)self))->GetRawType()));
    if ((RVar2 == 6) && (RVar2 = ((uint32_t)(((BSScript::TypeInfo *)((uint8_t *)a1))->GetRawType())), RVar2 != 6)) {
        MemoryContextScope ctx0(0x12);
        ((BSScript::Variable *)(self))->Cleanup();
        RVar2 = ((uint32_t)(((BSScript::TypeInfo *)((uint8_t *)a1))->GetRawType()));
        if (RVar2 == 0) {
            *(uint64_t *)(self + 8) = 0;
        }
        else {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            uint8_t *mem = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x10, 0, false)));
            if (mem != (uint8_t *)0x0) {
                *(uint64_t *)mem = 0;
                *(uint32_t *)mem = 0;
                *(uint64_t *)(mem + 8) = 0;
                ((BSScript::Variable *)(mem))->Assign(*(BSScript::Variable const *)(a1));
                this_00 = mem;
            }
            else {
                this_00 = 0;
            }
            *(uint8_t **)(self + 8) = this_00;
        }
    }
    return;
}
}   // namespace f4m_1426ef370

// @f4 0x1426ef530
namespace f4m_1426ef530 {
// src: PC_PDB_2019 0x1426ef530

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    void* pData;
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class ObjectTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }

    char pad00[0x10];
    BSFixedString sName;
};

// src: PC_PDB_2019 (class name)
class StructTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }

    char pad00[0x10];
    BSFixedString sName;
};

namespace Internal {
// src: PC_PDB_2019 (class name)
class WritableStringTable {
public:
    void AddToStringTable(const BSFixedString& aString);
};
}

// src: PC_PDB_2019 (class name)
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual Internal::WritableStringTable& GetWritableStringTable();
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

    TypeInfo() : uiRawType(0) { SetRawType(kNone); }
    void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiRawType) = static_cast<uint32_t>(aeType); }

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;
    StructTypeInfo* GetStructTypeInfo() const;
    ObjectTypeInfo* GetArrayObjectTypeInfo() const;
    StructTypeInfo* GetArrayStructTypeInfo() const;

    bool IsArray() const
    {
        uint32_t uiType = static_cast<uint32_t>(uiRawType);
        return (uiType >= kArrayStart && uiType <= kArrayEnd) || (uiType >= kComplexStart && (uiRawType & 1) != 0);
    }

    IComplexType* GetComplexType() const
    {
        return reinterpret_cast<IComplexType*>(IsArray() ? (uiRawType & ~1ui64) : uiRawType);
    }

    __forceinline unsigned int GetUnmangledRawType() const
    {
        if (static_cast<uint32_t>(uiRawType) < kComplexStart) {
            return static_cast<uint32_t>(uiRawType);
        }
        return GetComplexType()->GetRawType() + (IsArray() ? 10 : 0);
    }

    unsigned __int64 uiRawType;
};

class Variable;
extern Variable DAT_14671e5f8;

// src: PC_PDB_2019 (class name)
class Variable {
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(const Variable& arOther) : VarType(), uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }

    bool IsArray() const { return VarType.IsArray(); }
    bool IsVar() const { return VarType.GetRawType() == TypeInfo::kVar; }

    const BSFixedString& AsStringReference() const;
    Variable AsVar() const
    {
        if (IsVar() && uiValue) {
            return *reinterpret_cast<const Variable*>(uiValue);
        }
        return DAT_14671e5f8;
    }

    void PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const;

private:
    void Assign(const Variable& arOther);
    void Cleanup();

public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 0x1426ef530
void Variable::PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const
{
    TypeInfo::RawType eType = VarType.GetRawType();
    if (IsArray()) {
        if (VarType.IsArray()) {
            unsigned int uiElement = VarType.GetUnmangledRawType();
            if (uiElement >= TypeInfo::kArrayStart && uiElement <= TypeInfo::kArrayEnd) {
                uiElement -= 10;
            }
            if (uiElement == TypeInfo::kObject) {
                ObjectTypeInfo* pInfo = VarType.GetArrayObjectTypeInfo();
                if (pInfo) {
                    arSaveLoadInterface.GetWritableStringTable().AddToStringTable(pInfo->GetName());
                }
            } else if (uiElement == TypeInfo::kStruct) {
                StructTypeInfo* pInfo = VarType.GetArrayStructTypeInfo();
                if (pInfo) {
                    arSaveLoadInterface.GetWritableStringTable().AddToStringTable(pInfo->GetName());
                }
            }
        }
    } else if (eType == TypeInfo::kObject) {
        ObjectTypeInfo* pInfo = VarType.GetObjectTypeInfo();
        if (pInfo) {
            arSaveLoadInterface.GetWritableStringTable().AddToStringTable(pInfo->GetName());
        }
    } else if (eType == TypeInfo::kStruct) {
        StructTypeInfo* pInfo = VarType.GetStructTypeInfo();
        if (pInfo) {
            arSaveLoadInterface.GetWritableStringTable().AddToStringTable(pInfo->GetName());
        }
    } else if (eType == TypeInfo::kString) {
        const BSFixedString& sString = AsStringReference();
        arSaveLoadInterface.GetWritableStringTable().AddToStringTable(sString);
    } else if (eType == TypeInfo::kVar) {
        Variable kVar = AsVar();
        kVar.PreSave(arSaveLoadInterface);
    }
}
}
}   // namespace f4m_1426ef530

// @f4 0x1426ef6f0
namespace f4m_1426ef6f0 {
// src: PC_PDB_2019 0x1426ef6f0

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    void* pData;
};

namespace BSStorageDefs {
// src: PC_PDB_2019 (enum name)
enum ErrorCode {
    kSuccess = 0
};
// src: PC_PDB_2019 (class name)
struct StreamBuffer {
    char pad00[0x10];
    char* pPos;
};
}

// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const char* apData);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

// src: PC_PDB_2019 (class name)
template <>
__forceinline BSStorageDefs::ErrorCode BSStorage::Write<unsigned char>(unsigned char aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(aValue));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<unsigned char*>(pBuffer->pPos) = aValue;
                pBuffer->pPos += sizeof(aValue);
            }
        } else {
            eResult = Write(sizeof(aValue), reinterpret_cast<const char*>(&aValue));
        }
        return eResult;
    }

namespace BSScript {
// src: PC_PDB_2019 (class name)
class Object {
public:
    ~Object();
    void IncRef();
    unsigned int DecRef();
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

// src: PC_PDB_2019 (class name)
class Struct {
public:
    ~Struct();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (class name)
class Array;

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) pPtr->IncRef(); }
    ~BSTSmartPointer() { if (pPtr && pPtr->DecRef() == 0) delete pPtr; }
    T* get() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

// src: PC_PDB_2019 (class name)
class ObjectTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }
    char pad00[0x10];
    BSFixedString sName;
};

// src: PC_PDB_2019 (class name)
class StructTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }
    char pad00[0x10];
    BSFixedString sName;
};

namespace Internal {
// src: PC_PDB_2019 (class name)
class WritableStringTable {
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& aString) const;
};
}

// src: PC_PDB_2019 (class name)
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void unk01() const;
    virtual void unk02() const;
    virtual void unk03() const;
    virtual void unk04() const;
    virtual void unk05() const;
    virtual void unk06() const;
    virtual void unk07() const;
    virtual unsigned __int64 GetObjectSaveID(Object* apObject) const;
    virtual void unk09() const;
    virtual void unk10() const;
    virtual void unk11() const;
    virtual unsigned __int64 GetStructSaveID(Struct* apStruct) const;
    virtual void unk13() const;
    virtual void unk14() const;
    virtual unsigned __int64 GetArraySaveID(Array* apArray) const;
    virtual void unk16() const;
    virtual void unk17() const;
    virtual void unk18() const;
    virtual const Internal::WritableStringTable& GetWritableStringTable() const;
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

    TypeInfo() : uiRawType(0) { SetRawType(kNone); }
    void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiRawType) = static_cast<uint32_t>(aeType); }

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;
    StructTypeInfo* GetStructTypeInfo() const;
    ObjectTypeInfo* GetArrayObjectTypeInfo() const;
    StructTypeInfo* GetArrayStructTypeInfo() const;

    bool IsArray() const
    {
        uint32_t uiType = static_cast<uint32_t>(uiRawType);
        return (uiType >= kArrayStart && uiType <= kArrayEnd) || (uiType >= kComplexStart && (uiRawType & 1) != 0);
    }

    IComplexType* GetComplexType() const
    {
        return reinterpret_cast<IComplexType*>(IsArray() ? (uiRawType & ~1ui64) : uiRawType);
    }

    __forceinline unsigned int GetUnmangledRawType() const
    {
        if (static_cast<uint32_t>(uiRawType) < kComplexStart) {
            return static_cast<uint32_t>(uiRawType);
        }
        return GetComplexType()->GetRawType() + (IsArray() ? 10 : 0);
    }

    unsigned __int64 uiRawType;
};

class Variable;
extern Variable DAT_14671e5f8;
extern BSTSmartPointer<Object> DAT_14671e5e0;
extern BSTSmartPointer<Struct> DAT_14671e5e8;
extern BSTSmartPointer<Array> DAT_14671e5f0;

// src: PC_PDB_2019 (class name)
class Variable {
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(const Variable& arOther) : VarType(), uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }

    bool IsArray() const { return VarType.IsArray(); }
    bool IsObject() const { return VarType.GetRawType() == TypeInfo::kObject; }
    bool IsStruct() const { return VarType.GetRawType() == TypeInfo::kStruct; }
    bool IsVar() const { return VarType.GetRawType() == TypeInfo::kVar; }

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

    const BSFixedString& AsStringReference() const;
    Variable AsVar() const
    {
        if (IsVar() && uiValue) {
            return *reinterpret_cast<const Variable*>(uiValue);
        }
        return DAT_14671e5f8;
    }

    bool WriteVariable(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface) const;

private:
    void Assign(const Variable& arOther);
    void Cleanup();

public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 0x1426ef6f0
bool Variable::WriteVariable(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface) const
{
    bool bResult = arStorage.Write<unsigned char>(static_cast<unsigned char>(VarType.GetRawType())) == BSStorageDefs::kSuccess;
    if (IsArray()) {
        if (VarType.IsArray()) {
            unsigned int uiElement = VarType.GetUnmangledRawType();
            if (uiElement >= TypeInfo::kArrayStart && uiElement <= TypeInfo::kArrayEnd) {
                uiElement -= 10;
            }
            if (uiElement == TypeInfo::kObject) {
                ObjectTypeInfo* pInfo = VarType.GetArrayObjectTypeInfo();
                bResult = pInfo && bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, pInfo->GetName());
            } else if (uiElement == TypeInfo::kStruct) {
                StructTypeInfo* pInfo = VarType.GetArrayStructTypeInfo();
                bResult = pInfo && bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, pInfo->GetName());
            }
        }
        unsigned __int64 uiID = 0;
        Array* pArray = GetArray().get();
        if (pArray) {
            uiID = aSaveLoadInterface.GetArraySaveID(pArray);
        }
        bResult = bResult && arStorage.Write<unsigned __int64>(uiID) == BSStorageDefs::kSuccess;
    } else {
        switch (VarType.GetRawType()) {
        case TypeInfo::kObject: {
            ObjectTypeInfo* pInfo = VarType.GetObjectTypeInfo();
            bResult = pInfo && bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, pInfo->GetName());
            Object* pObject = GetObject().get();
            if (pObject) {
                pObject->IncRef();
            }
            unsigned __int64 uiID = 0;
            if (pObject) {
                uiID = aSaveLoadInterface.GetObjectSaveID(pObject);
            }
            bResult = bResult && arStorage.Write<unsigned __int64>(uiID) == BSStorageDefs::kSuccess;
            if (pObject && pObject->DecRef() == 0) {
                delete pObject;
            }
        } break;
        case TypeInfo::kString:
            bResult = bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, AsStringReference());
            break;
        case TypeInfo::kVar:
            bResult = bResult && AsVar().WriteVariable(arStorage, aSaveLoadInterface);
            break;
        case TypeInfo::kStruct: {
            StructTypeInfo* pInfo = VarType.GetStructTypeInfo();
            bResult = pInfo && bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, pInfo->GetName());
            Struct* pStruct = GetStruct().get();
            if (pStruct) {
                pStruct->IncRef();
            }
            unsigned __int64 uiID = 0;
            if (pStruct) {
                uiID = aSaveLoadInterface.GetStructSaveID(pStruct);
            }
            bResult = bResult && arStorage.Write<unsigned __int64>(uiID) == BSStorageDefs::kSuccess;
            if (pStruct && pStruct->DecRef() == 0) {
                delete pStruct;
            }
        } break;
        default:
            bResult = bResult && arStorage.Write<unsigned int>(static_cast<unsigned int>(uiValue)) == BSStorageDefs::kSuccess;
            break;
        }
    }
    return bResult;
}
}
}   // namespace f4m_1426ef6f0

// @f4 0x1426efb50
namespace f4m_1426efb50 {
// src: PC_PDB_2019 0x1426efb50 BSScript::Variable::ReadVariable (BSScript/BSScriptVariable.cpp)

extern "C" uint32_t _tls_index;
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RC = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (T* p = pPtr) { if (p->DecRef() == 0) delete p; } }
    operator T*() const { return pPtr; }
    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t uiRefCount;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk_08() const;
    virtual void Unk_10() const;
    virtual void Unk_18() const;
    virtual int Read(uint64_t auiBytes, void* apBuffer) const;
};

template <class T> inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T temp;
    if (aStorage.Read(sizeof(T), &temp) != 0)
        return false;
    arValue = temp;
    return true;
}

extern const void* const DAT_143079d90;
extern const void* const DAT_143079d78;
extern const void* const DAT_143079dd8;
extern const void* const DAT_143079dc0;
extern const void* const DAT_143079da8;

namespace BSScript {
class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};
class StructTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~StructTypeInfo();
};
class Object {
public:
    ~Object();
    uint32_t DecRef();
    void IncRef();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
class Struct {
public:
    ~Struct();
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    uint32_t uiRefCount;
};
class Array {
public:
    ~Array();
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    uint32_t uiRefCount;
};

class TypeInfo {
public:
    enum RawType {
        kNoType, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
        kArrayStart = 11, kObjectArray = 11, kStringArray, kIntArray, kFloatArray, kBoolArray, kVarArray, kStructArray,
        kArrayEnd
    };
    TypeInfo() { data.pComplexType = 0; data.eRawType = kNoType; }
    TypeInfo(RawType aType) { data.pComplexType = 0; data.eRawType = aType; }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& apType, bool abArray);
    TypeInfo(const BSTSmartPointer<StructTypeInfo>& apType, bool abArray);
    void Clear() { data.pComplexType = 0; data.eRawType = kNoType; }
    RawType GetRawType() const;
    bool IsArray() const
    {
        const uint32_t uiType = data.eRawType;
        if (uiType - kArrayStart <= kStructArray - kArrayStart)
            return true;
        if (uiType >= kArrayEnd && (uiType & 1))
            return true;
        return false;
    }
    union {
        RawType eRawType;
        void* pComplexType;
    } data;
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};

namespace Internal {
class ReadableStringTable {
public:
    bool ReadString(const BSStorage& aStorage, BSFixedString& arString) const;
};
class __declspec(novtable) LambdaErrorMessage : public ICachedErrorMessage {
public:
    LambdaErrorMessage(const void* const* apVtable, const void* apLambda)
        : pLambda((*reinterpret_cast<const void* const**>(this) = apVtable, apLambda)) {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const;
    const void* pLambda;
    BSFixedString sMessage;
};
}

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk_01() const; virtual void Unk_02() const; virtual void Unk_03() const;
    virtual void Unk_04() const; virtual void Unk_05() const; virtual void Unk_06() const;
    virtual void Unk_07() const; virtual void Unk_08() const; virtual void Unk_09() const;
    virtual bool GetObject(uint64_t auiHandle, const TypeInfo& aType, BSTSmartPointer<Object>& arObject) const;
    virtual void Unk_0B() const; virtual void Unk_0C() const; virtual void Unk_0D() const;
    virtual bool GetStruct(uint64_t auiHandle, BSTSmartPointer<Struct>& arStruct) const;
    virtual void Unk_0F() const; virtual void Unk_10() const;
    virtual bool GetArray(uint64_t auiHandle, BSTSmartPointer<Array>& arArray) const;
    virtual void Unk_12() const; virtual void Unk_13() const; virtual void Unk_14() const;
    virtual const Internal::ReadableStringTable& GetReadableStringTable() const;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03(); virtual void Unk_04();
    virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07();
    virtual bool GetScriptObjectType(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& arType);
    virtual void Unk_09(); virtual void Unk_0A(); virtual void Unk_0B(); virtual void Unk_0C();
    virtual void Unk_0D(); virtual void Unk_0E(); virtual void Unk_0F(); virtual void Unk_10();
    virtual void Unk_11(); virtual void Unk_12();
    virtual bool GetScriptStructType(const BSFixedString& asName, BSTSmartPointer<StructTypeInfo>& arType);
    virtual void Unk_14(); virtual void Unk_15(); virtual void Unk_16(); virtual void Unk_17();
    virtual void Unk_18(); virtual void Unk_19(); virtual void Unk_1A(); virtual void Unk_1B();
    virtual void Unk_1C(); virtual void Unk_1D(); virtual void Unk_1E(); virtual void Unk_1F();
    virtual void Unk_20(); virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23();
    virtual void Unk_24(); virtual void Unk_25(); virtual void Unk_26(); virtual void Unk_27();
    virtual void Unk_28(); virtual void Unk_29(); virtual void Unk_2A(); virtual void Unk_2B();
    virtual void Unk_2C(); virtual void Unk_2D(); virtual void Unk_2E(); virtual void Unk_2F();
    virtual void Unk_30(); virtual void Unk_31(); virtual void Unk_32(); virtual void Unk_33();
    virtual void Unk_34(); virtual void Unk_35(); virtual void Unk_36(); virtual void Unk_37();
    virtual void Unk_38(); virtual void Unk_39(); virtual void Unk_3A(); virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);
};

class Variable {
public:
    Variable() : uiValue(0) {}
    ~Variable() { Cleanup(); }
    bool ReadVariable(const BSStorage& aStorage, const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid);
    void FromObject(const BSTSmartPointer<Object>& apObject);
    void FromString(const BSFixedString& asString);
    void FromVar(const Variable& aVar);
    void FromStruct(const BSTSmartPointer<Struct>& apStruct);
    void FromArray(const BSTSmartPointer<Array>& apArray);
    void SetToNone();
private:
    void Cleanup();
public:
    TypeInfo VarType;
    uint64_t uiValue;
};

void Variable::FromObject(const BSTSmartPointer<Object>& apObject)
{
    if (VarType.GetRawType() == TypeInfo::kObject) {
        MemoryContextScope scope(0x12);
        Cleanup();
        Object* p = apObject.pPtr;
        uiValue = reinterpret_cast<uint64_t>(p);
        if (p)
            p->IncRef();
        scope.Restore();
    }
}

void Variable::FromStruct(const BSTSmartPointer<Struct>& apStruct)
{
    if (VarType.GetRawType() == TypeInfo::kStruct) {
        MemoryContextScope scope(0x12);
        Cleanup();
        Struct* p = apStruct.pPtr;
        uiValue = reinterpret_cast<uint64_t>(p);
        if (p)
            p->IncRef();
        scope.Restore();
    }
}

void Variable::FromArray(const BSTSmartPointer<Array>& apArray)
{
    if (VarType.IsArray()) {
        MemoryContextScope scope(0x12);
        Cleanup();
        Array* p = apArray.pPtr;
        uiValue = reinterpret_cast<uint64_t>(p);
        if (p)
            p->IncRef();
        scope.Restore();
    }
}

bool Variable::ReadVariable(const BSStorage& aStorage, const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid)
{
    MemoryContextScope scope(0x12);
    Cleanup();

    bool bthisVariableIsValid;
    unsigned char ucType = 0;
    bool bresult = ReadValue(aStorage, ucType)
        && (ucType <= TypeInfo::kStruct || (ucType >= TypeInfo::kArrayStart && ucType < TypeInfo::kArrayEnd));
    bool bdataValid = true;
    bthisVariableIsValid = true;
    if (bresult)
        VarType = TypeInfo(static_cast<TypeInfo::RawType>(ucType));
    else
        VarType.Clear();

    if (ucType == TypeInfo::kObject || ucType == TypeInfo::kObjectArray) {
        BSTSmartPointer<ObjectTypeInfo> pobjType;
        BSFixedString stypeName;
        bresult = bresult && aSaveLoadInterface.GetReadableStringTable().ReadString(aStorage, stypeName);
        if (arVM.GetScriptObjectType(stypeName, pobjType) && pobjType) {
            VarType = TypeInfo(pobjType, ucType == TypeInfo::kObjectArray);
        } else {
            bthisVariableIsValid = false;
            const BSFixedString* const pname = &stypeName;
            Internal::LambdaErrorMessage msg(&DAT_143079d78, &pname);
            arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
        }
    } else if (ucType == TypeInfo::kStruct || ucType == TypeInfo::kStructArray) {
        BSTSmartPointer<StructTypeInfo> pstructType;
        BSFixedString stypeName;
        bresult = bresult && aSaveLoadInterface.GetReadableStringTable().ReadString(aStorage, stypeName);
        if (arVM.GetScriptStructType(stypeName, pstructType) && pstructType) {
            VarType = TypeInfo(pstructType, ucType == TypeInfo::kStructArray);
        } else {
            bthisVariableIsValid = false;
            const BSFixedString* const pname = &stypeName;
            Internal::LambdaErrorMessage msg(&DAT_143079d90, &pname);
            arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
        }
    }

    if (VarType.IsArray()) {
        uint64_t uiobjHandle = 0;
        bresult = bresult && ReadValue(aStorage, uiobjHandle);
        if (bresult) {
            if (!uiobjHandle) {
                FromArray(BSTSmartPointer<Array>());
            } else {
                BSTSmartPointer<Array> parray;
                if (aSaveLoadInterface.GetArray(uiobjHandle, parray) && parray) {
                    FromArray(parray);
                } else {
                    bdataValid = false;
                    const uint64_t* const phandle = &uiobjHandle;
                    Internal::LambdaErrorMessage msg(&DAT_143079da8, &phandle);
                    arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
                }
            }
        }
    } else {
        switch (VarType.GetRawType()) {
        case TypeInfo::kObject: {
            uint64_t uiobjHandle = 0;
            bresult = bresult && ReadValue(aStorage, uiobjHandle);
            if (bresult) {
                if (!uiobjHandle) {
                    FromObject(BSTSmartPointer<Object>());
                } else {
                    BSTSmartPointer<Object> pobj;
                    if (aSaveLoadInterface.GetObject(uiobjHandle, VarType, pobj) && pobj) {
                        FromObject(pobj);
                    } else {
                        bdataValid = false;
                        const uint64_t* const phandle = &uiobjHandle;
                        Internal::LambdaErrorMessage msg(&DAT_143079dc0, &phandle);
                        arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
                    }
                }
            }
            break;
        }
        case TypeInfo::kString: {
            BSFixedString sstring;
            bresult = bresult && aSaveLoadInterface.GetReadableStringTable().ReadString(aStorage, sstring);
            if (bresult)
                FromString(sstring);
            break;
        }
        case TypeInfo::kVar: {
            Variable internalVar;
            bresult = bresult && internalVar.ReadVariable(aStorage, aSaveLoadInterface, arVM, bdataValid);
            if (bresult)
                FromVar(internalVar);
            break;
        }
        case TypeInfo::kStruct: {
            uint64_t uistructHandle = 0;
            bresult = bresult && ReadValue(aStorage, uistructHandle);
            if (bresult) {
                if (!uistructHandle) {
                    FromStruct(BSTSmartPointer<Struct>());
                } else {
                    BSTSmartPointer<Struct> pstruct;
                    if (aSaveLoadInterface.GetStruct(uistructHandle, pstruct) && pstruct) {
                        FromStruct(pstruct);
                    } else {
                        bdataValid = false;
                        const uint64_t* const phandle = &uistructHandle;
                        Internal::LambdaErrorMessage msg(&DAT_143079dd8, &phandle);
                        arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
                    }
                }
            }
            break;
        }
        default: {
            uint32_t uiData = 0;
            bresult = bresult && ReadValue(aStorage, uiData);
            uiValue = uiData;
            break;
        }
        }
    }

    if (!bthisVariableIsValid)
        VarType = TypeInfo();
    if (!bresult || !bdataValid || !bthisVariableIsValid)
        SetToNone();
    arbDataValid = arbDataValid && bdataValid && bthisVariableIsValid;
    scope.Restore();
    return bresult;
}
}
}   // namespace f4m_1426efb50
