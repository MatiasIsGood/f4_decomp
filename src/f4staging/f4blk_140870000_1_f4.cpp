// src/f4staging/f4blk_140870000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x140871540
namespace f4m_140871540 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);
    const char* QString() const;

private:
    const char* pData;
};

struct __type_info_node;

class type_info
{
public:
    __declspec(dllimport) const char* _name_internal_method(__type_info_node* apRoot) const;
};

template <class T>
class CombatBehaviorTreeValueNode
{
public:
    static const BSFixedString& GetClassType();
};

extern BSFixedString DAT_145a5c7b8;
extern unsigned int DAT_145a5c7c0;
void FUN_142bc50a0();
extern "C" int atexit(void (*apFunc)());

extern type_info DAT_14374dd48;
extern __type_info_node DAT_1467347b8;

// src: PC_PDB_2019 0x140871540
template <>
const BSFixedString& CombatBehaviorTreeValueNode<unsigned int>::GetClassType()
{
    BSFixedString& type = DAT_145a5c7b8;
    if (!(DAT_145a5c7c0 & 1)) {
        DAT_145a5c7c0 |= 1;
        new (&type) BSFixedString;
        atexit(FUN_142bc50a0);
    }

    const char* ptype = type.QString();
    if (!ptype || !*ptype) {
        char name[260] = "CombatBehaviorTreeValueNode - ";
        strcat_s(name, sizeof(name), DAT_14374dd48._name_internal_method(&DAT_1467347b8));
        type = BSFixedString(name);
    }
    return type;
}
}   // namespace f4m_140871540

// @f4 0x140871640
namespace f4m_140871640 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);
    const char* QString() const;

private:
    const char* pData;
};

struct __type_info_node;

class type_info
{
public:
    __declspec(dllimport) const char* _name_internal_method(__type_info_node* apRoot) const;
};

template <class T>
class CombatBehaviorTreeValueNode
{
public:
    static const BSFixedString& GetClassType();
};

extern BSFixedString DAT_145a5c7c8;
extern unsigned int DAT_145a5c7d0;
void FUN_142bc50b0();
extern "C" int atexit(void (*apFunc)());

extern type_info DAT_14374dd60;
extern __type_info_node DAT_1467347b8;

// src: PC_PDB_2019 0x140871640
template <>
const BSFixedString& CombatBehaviorTreeValueNode<float>::GetClassType()
{
    BSFixedString& type = DAT_145a5c7c8;
    if (!(DAT_145a5c7d0 & 1)) {
        DAT_145a5c7d0 |= 1;
        new (&type) BSFixedString;
        atexit(FUN_142bc50b0);
    }

    const char* ptype = type.QString();
    if (!ptype || !*ptype) {
        char name[260] = "CombatBehaviorTreeValueNode - ";
        strcat_s(name, sizeof(name), DAT_14374dd60._name_internal_method(&DAT_1467347b8));
        type = BSFixedString(name);
    }
    return type;
}
}   // namespace f4m_140871640
