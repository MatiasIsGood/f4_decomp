// src/f4staging/f4blk_1406a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1406ab230
namespace f4m_1406ab230 {
// addr: 0x1406ab230
// src: PC_PDB_2019 0x1406ab230
// src: public symbol name, PC_PDB_2019 0x1406ab230
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName> constructor

// BSFixedString
struct BSFixedString_1406ab230 {
    uint64_t data;

    // constructor body
    void FUN_141b41ca0();

    BSFixedString_1406ab230() // forwards to the constructor body
    {
        FUN_141b41ca0();
    }
};

// PackageLocation
struct PackageLocation_1406ab230;

// PackageLocation constructor
PackageLocation_1406ab230* FUN_1407264f0(void* mem);

struct BGSPackageDataPointerTemplate_1406ab230 {
    void* vtableAIWorldLocationHandle;
    void* vtablePackageData;
    uint64_t name;
    PackageLocation_1406ab230* Pointer;
};

extern "C" {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_142cee8d8[];
extern void* DAT_142cee908[];
extern void* DAT_142cee978[];
extern void* DAT_142cee9a8[];
void FUN_141b0f450(char* name, uint32_t* state);
void* FUN_141b0efd0(char* manager, uint64_t size, uint32_t alignment, bool aligned);
}

BGSPackageDataPointerTemplate_1406ab230* FUN_1406ab230(BGSPackageDataPointerTemplate_1406ab230* self)
{
    self->vtableAIWorldLocationHandle = DAT_142cee8d8;
    self->vtablePackageData = DAT_142cee908;
    self->name = 1;
    new (&self->name) BSFixedString_1406ab230;
    self->vtableAIWorldLocationHandle = DAT_142cee978;
    self->vtablePackageData = DAT_142cee9a8;
    self->Pointer = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    self->Pointer = mem ? FUN_1407264f0(mem) : 0;
    return self;
}
}   // namespace f4m_1406ab230

// @f4 0x1406ab760
namespace f4m_1406ab760 {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// FUN_1406ab760: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void FUN_1406ab760(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace f4m_1406ab760

// @f4 0x1406ab7f0
namespace f4m_1406ab7f0 {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// src: RTTI
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle() {}
};

// src: RTTI
class IAITarget : public IAIWorldLocationHandle {
};

// src: RTTI
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// A package data value with a name.  src: RTTI (BGSNamedPackageData<IAITarget>)
template <class T>
class BGSNamedPackageData : public T, public IPackageData {
public:
    virtual ~BGSNamedPackageData();

    BSFixedString name;
};

template <class T>
BGSNamedPackageData<T>::~BGSNamedPackageData() {
    reinterpret_cast<uintptr_t&>(name.data) &= ~static_cast<uintptr_t>(3);
}

template class BGSNamedPackageData<IAITarget>;
}   // namespace f4m_1406ab7f0

// @f4 0x1406ab840
namespace f4m_1406ab840 {
// Destructor body of BGSNamedPackageData<IPackageData> (src: RTTI vtable names).

class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
};

class IPackageData
{
public:
    virtual ~IPackageData() {}
    virtual void ResetValue();
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    // The low two bits of the name pointer hold flags; they are cleared before release.
    ~BGSNamedPackageData()
    {
        name.data = reinterpret_cast<void*>(reinterpret_cast<unsigned __int64>(name.data) & ~static_cast<unsigned __int64>(3));
    }

    virtual void ResetValue();

    BSFixedString name;
};

void FUN_1406ab840(BGSNamedPackageData<IPackageData>* a_this)
{
    a_this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace f4m_1406ab840

// @f4 0x1406ab9c0
namespace f4m_1406ab9c0 {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// FUN_1406ab9c0: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void FUN_1406ab9c0(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace f4m_1406ab9c0

// @f4 0x1406aba00
namespace f4m_1406aba00 {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// FUN_1406aba00: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void FUN_1406aba00(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace f4m_1406aba00

// @f4 0x1406abac0
namespace f4m_1406abac0 {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// FUN_1406abac0: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void FUN_1406abac0(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace f4m_1406abac0

// @f4 0x1406abb00
namespace f4m_1406abb00 {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// FUN_1406abb00: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void FUN_1406abb00(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace f4m_1406abb00

// @f4 0x1406abb40
namespace f4m_1406abb40 {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// FUN_1406abb40: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void FUN_1406abb40(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace f4m_1406abb40
