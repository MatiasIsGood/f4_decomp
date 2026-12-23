#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkxSparselyAnimatedBool : public hkReferencedObject
{
public:
    hkArray<hkBool> m_bools;
    hkArray<float> m_times;
};

class hkxSparselyAnimatedInt : public hkReferencedObject
{
public:
    hkArray<int> m_ints;
    hkArray<float> m_times;
};

class hkxEnum;
class hkxSparselyAnimatedEnum : public hkxSparselyAnimatedInt
{
public:
    hkRefPtr<hkxEnum> m_enum;
};

struct hkxAttribute;
struct hkxAttributeGroup
{
    hkStringPtr m_name;
    hkArray<hkxAttribute> m_attributes;

    const hkxSparselyAnimatedBool* FUN_141a99b30(const char* name) const;
    const hkxSparselyAnimatedInt* FUN_141a99b50(const char* name) const;
    const hkxSparselyAnimatedEnum* FUN_141a99b70(const char* name) const;
    hkResult getIntValue(const char* name, bool warnIfNotFound, int& intOut) const;
};

int FUN_1416ddfb0(int id, const char* message, const char* file, int line);

// src: PC_PDB_2019 0x141a99480
hkResult hkxAttributeGroup::getIntValue(const char* name, bool warnIfNotFound, int& intOut) const
{
    if (const hkxSparselyAnimatedInt* attribute = FUN_141a99b50(name)) {
        intOut = attribute->m_ints[0];
        return HK_SUCCESS;
    }

    if (const hkxSparselyAnimatedBool* attribute = FUN_141a99b30(name)) {
        intOut = attribute->m_bools[0];
        return HK_SUCCESS;
    }

    if (const hkxSparselyAnimatedEnum* attribute = FUN_141a99b70(name)) {
        intOut = attribute->m_ints[0];
        return HK_SUCCESS;
    }

    if (warnIfNotFound) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Integer attribute " << name << " not found in " << m_name << " attribute group";
        FUN_1416ddfb0(static_cast<int>(0xabbaab81u), assertBuf, "Attributes\\hkxAttributeGroup.cpp", 87);
    }
    return HK_FAILURE;
}
