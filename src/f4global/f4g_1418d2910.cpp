#include "hkPlanarPrelude.h"

class hkbVariableValue
{
public:
    template <class T>
    T get() const
    {
        return *reinterpret_cast<const T*>(&m_value);
    }

    int m_value;
};

class hkbVariableBindingSetUtils
{
public:
    template <class Variable, class Member>
    struct VariableToMemberCopier;
};

template <>
struct hkbVariableBindingSetUtils::VariableToMemberCopier<short, hkBool>
{
    static bool copy(hkbVariableValue& variable, int bitIndex, hkBool* member, bool reverse);
};

// src: PC_PDB_2019 0x1418d2910
bool hkbVariableBindingSetUtils::VariableToMemberCopier<short, hkBool>::copy(
    hkbVariableValue& variable, int, hkBool* member, bool reverse)
{
    if (reverse)
    {
        variable.m_value = static_cast<bool>(*member);
        return false;
    }

    const hkBool previous = *member;
    *member = variable.get<short>() != 0;
    return previous != *member;
}
