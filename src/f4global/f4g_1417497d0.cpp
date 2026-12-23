#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkClass
{
public:
    const char* getName() const;
};

class hkRootLevelContainer
{
public:
    class NamedVariant
    {
    public:
        void set(const char* name, const hkVariant& v);

        hkStringPtr m_name;
        hkStringPtr m_className;
        hkRefVariant m_variant;
    };
};

// src: PC_PDB_2019 0x1417497d0
void hkRootLevelContainer::NamedVariant::set(const char* name, const hkVariant& v)
{
    m_name = name;
    m_variant = v;
    m_className = m_variant.getClass() ? m_variant.getClass()->getName() : 0;
}
