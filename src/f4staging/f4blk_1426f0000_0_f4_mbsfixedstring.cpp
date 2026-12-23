// src/f4staging/f4blk_1426f0000_0_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1426f03e0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1426f03e0 {
// src: PC_PDB_2019 0x1426f03e0
#define BSFIXEDSTRING_SPECIAL_MEMBERS

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

namespace BSScript {
class IComplexType;
// src: PC_PDB_2019 (class name)
class Object {
public:
    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
};

// src: PC_PDB_2019 (class name)
class Struct {
public:
    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
};

// src: PC_PDB_2019 (class name)
class Array {
public:
    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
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

    TypeInfo() { uData.pComplexTypeInfo = 0; uData.eRawType = kNone; }

    RawType GetRawType() const;

    bool QIsArrayType() const
    {
        unsigned int uiType = static_cast<unsigned int>(uData.eRawType);
        return (uiType >= kArrayStart && uiType <= kArrayEnd) || (uiType >= kComplexStart && (reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo) & 1) != 0);
    }

    union
    {
        RawType eRawType;
        IComplexType* pComplexTypeInfo;
    } uData;
};

class BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (class name)
template <class TObjectType, class TSmartPointerPolicy>
class BSTSmartPointer {
public:
    TObjectType* GetPtr() const { return pPtr; }
    TObjectType* operator->() const { return pPtr; }

    TObjectType* pPtr;
};

class Variable;
extern BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> DAT_14671e5e0;   // the empty object pointer
extern BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> DAT_14671e5e8;   // the empty struct pointer
extern BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> DAT_14671e5f0;   // the empty array pointer
extern Variable DAT_14671e5f8;   // the none value

// src: PC_PDB_2019 (class name)
class Variable {
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(const Variable& arOther) : VarType(), uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }

    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const
    {
        return *(VarType.GetRawType() == TypeInfo::kObject ? reinterpret_cast<const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>*>(&uiValue) : &DAT_14671e5e0);
    }
    const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& AsStructReference() const
    {
        return *(VarType.GetRawType() == TypeInfo::kStruct ? reinterpret_cast<const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>*>(&uiValue) : &DAT_14671e5e8);
    }
    const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const
    {
        return *(VarType.QIsArrayType() ? reinterpret_cast<const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>*>(&uiValue) : &DAT_14671e5f0);
    }
    int AsInt() const { return VarType.GetRawType() == TypeInfo::kInt ? *reinterpret_cast<const int*>(&uiValue) : 0; }
    float AsFloat() const;
    bool AsBool() const;
    const BSFixedString& AsStringReference() const;

    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abQuoteStringType, bool abObjectHandleOnly) const;

private:
    void Assign(const Variable& arOther);
    void Cleanup();

public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 0x1426f03e0
void Variable::CastToString(char* asBuffer, unsigned int auiBufferSize, bool abQuoteStringType, bool abObjectHandleOnly) const
{
    unsigned int uiLength = auiBufferSize - 1;   // the usable buffer length; recomputing it at each use measures 860 bytes
    if (asBuffer) {
        if (VarType.QIsArrayType()) {
            const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& spArray = AsArrayReference();
            if (spArray.GetPtr()) {
                spArray->CastToString(asBuffer, auiBufferSize, abObjectHandleOnly);
            } else {
                strncpy_s(asBuffer, (rsize_t)uiLength + 1, "[]", uiLength);
            }
        } else {
            switch (VarType.GetRawType()) {
            case TypeInfo::kNone:
                strncpy_s(asBuffer, (rsize_t)uiLength + 1, "None", uiLength);
                break;
            case TypeInfo::kObject: {
                const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& spObject = AsObjectReference();
                if (spObject.GetPtr()) {
                    spObject->CastToString(asBuffer, auiBufferSize, abObjectHandleOnly);
                } else {
                    strncpy_s(asBuffer, (rsize_t)uiLength + 1, "None", uiLength);
                }
                break;
            }
            case TypeInfo::kStruct: {
                const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& spStruct = AsStructReference();
                if (spStruct.GetPtr()) {
                    spStruct->CastToString(asBuffer, auiBufferSize, abObjectHandleOnly);
                } else {
                    strncpy_s(asBuffer, (rsize_t)uiLength + 1, "None", uiLength);
                }
                break;
            }
            case TypeInfo::kInt:
                FormatTextBuffer(asBuffer, auiBufferSize, "%d", AsInt());
                break;
            case TypeInfo::kFloat:
                FormatTextBuffer(asBuffer, auiBufferSize, "%f", AsFloat());
                break;
            case TypeInfo::kBool:
                strncpy_s(asBuffer, (rsize_t)uiLength + 1, AsBool() ? "True" : "False", uiLength);
                break;
            case TypeInfo::kString:
                if (abQuoteStringType) {
                    if (auiBufferSize >= 3) {
                        BSFixedString sstringValue(AsStringReference());
                        if (sstringValue.QString()) {
                            unsigned int uiMax = auiBufferSize - 3;   // the longest quoted content that fits; spelling it out at each use measures 848 bytes
                            const char* asString = sstringValue.QString();   // Q14: the string pointer for the length test, kept for the bytes (the PDB lists no such local); 856 B with it (exact), 848 B without
                            if (strlen(asString) > uiMax) {
                                asBuffer[0] = '"';
                                strncpy_s(asBuffer + 1, (rsize_t)uiMax + 1, sstringValue.QString(), uiMax);
                                asBuffer[auiBufferSize - 2] = '"';
                            } else {
                                FormatTextBuffer(asBuffer, auiBufferSize, "\"%s\"", sstringValue.QString());
                            }
                        } else {
                            strncpy_s(asBuffer, (rsize_t)uiLength + 1, "\"\"", uiLength);
                        }
                    }
                } else {
                    strncpy_s(asBuffer, (rsize_t)uiLength + 1, AsStringReference().QString(), uiLength);
                }
                break;
            case TypeInfo::kVar: {
                Variable varValue(VarType.GetRawType() == TypeInfo::kVar && uiValue ? *reinterpret_cast<const Variable*>(uiValue) : DAT_14671e5f8);
                varValue.CastToString(asBuffer, auiBufferSize, abQuoteStringType, abObjectHandleOnly);
                break;
            }
            default:
                strncpy_s(asBuffer, (rsize_t)uiLength + 1, "<unknown type>", uiLength);
                break;
            }
        }
        asBuffer[uiLength] = 0;
    }
}
}
}   // namespace f4m_1426f03e0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
