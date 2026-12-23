#include "f4_common.h"

extern void (*DAT_1465a34c0)(void*);
void operator delete(void* p) throw();

namespace bnet {

class ExternalAuthInfo
{
public:
    virtual ~ExternalAuthInfo()
    {
        if (m_handle)
        {
            DAT_1465a34c0(m_handle);
            m_handle = 0;
            m_size = 0;
            m_capacity = 0;
        }
    }

    void* m_unused;         // 0x08
    void* m_handle;         // 0x10
    void* m_size;           // 0x18
    void* m_capacity;       // 0x20
};

class Base_FUN_1426befa0
{
public:
    virtual ~Base_FUN_1426befa0() throw();

    char pad08[0x180 - 0x8];
};

class ExternalAuthenticationFlow : public Base_FUN_1426befa0
{
public:
    void* FUN_14266ca60(uint32_t flags);

    ExternalAuthInfo m_info;        // 0x180
};

void* ExternalAuthenticationFlow::FUN_14266ca60(uint32_t flags)
{
    this->ExternalAuthenticationFlow::~ExternalAuthenticationFlow();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
