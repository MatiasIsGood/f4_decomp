// src/f4staging/f4blk_1422c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c9020
namespace f4m_1422c9020 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};
}
}
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c9020
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                FUN_1420c6b30(&name);
            else
                FUN_1420c6890(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    const unsigned int uiValue = ind.Index - 1;
    if ((name.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&name);
        else
            FUN_1420c6890(&name);
    }
    name.Flags &= 0xffffffe3;
    name.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = uiValue;
    name.value = temp;
}
}   // namespace f4m_1422c9020

// @f4 0x1422c90b0
namespace f4m_1422c90b0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};
}
}
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c90b0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                FUN_1420c6b30(&name);
            else
                FUN_1420c6890(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    const unsigned int uiValue = ind.Index - 1;
    if ((name.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&name);
        else
            FUN_1420c6890(&name);
    }
    name.Flags &= 0xffffffe3;
    name.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = uiValue;
    name.value = temp;
}
}   // namespace f4m_1422c90b0

// @f4 0x1422c9770
namespace f4m_1422c9770 {
struct Data_1422c9770
{
    uint32_t value;   
    uint32_t unk04;   
    uint64_t unk08;   
};

struct FlagsStruct_1422c9770
{
    uint32_t flags;   
    uint32_t unk04;   
    uint64_t unk08;   
    Data_1422c9770 data; 
};

struct SourceObject_1422c9770
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint32_t* values; 
};

void FUN_1420c6b30(FlagsStruct_1422c9770* flags);
void FUN_1420c6890(FlagsStruct_1422c9770* flags);

void FUN_1422c9770(SourceObject_1422c9770* source, uint32_t index, FlagsStruct_1422c9770* flags)
{
    uint32_t value = source->values[index];
    uint32_t flagsValue = flags->flags;

    int lowBits = (int)(flagsValue & 0x1f);
    if (lowBits > 9)
    {
        if (((uint8_t)(flagsValue >> 9) & 1) != 0)
            FUN_1420c6b30(flags);
        else
            FUN_1420c6890(flags);
    }

    flags->flags &= 0xffffffe2;
    flags->flags |= 2;

    Data_1422c9770 data;
    data.value = value;
    flags->data = data;
}
}   // namespace f4m_1422c9770

// @f4 0x1422c97d0
namespace f4m_1422c97d0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    virtual void GetValue(unsigned long ind, Value& v) const;

    unsigned char m_pad_0008[0x10];         // +0x08
    T* m_pData;                             // +0x18
};
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c97d0
template <class T>
void Scaleform::GFx::AS3::VectorBase<T>::GetValue(unsigned long ind, Scaleform::GFx::AS3::Value& v) const
{
    const unsigned int uiValue = static_cast<unsigned int>(m_pData[ind]);
    if ((v.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(v.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&v);
        else
            FUN_1420c6890(&v);
    }
    v.Flags &= 0xffffffe3;
    v.Flags |= 3;
    Value::VU temp;
    temp.uiValue = uiValue;
    v.value = temp;
}

template class Scaleform::GFx::AS3::VectorBase<unsigned long>;
}   // namespace f4m_1422c97d0

// @f4 0x1422c9830
namespace f4m_1422c9830 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    virtual void GetValue(unsigned long ind, Value& v) const;

    unsigned char m_pad_0008[0x10];         // +0x08
    T* m_pData;                             // +0x18
};
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c9830
template <>
void Scaleform::GFx::AS3::VectorBase<double>::GetValue(unsigned long ind, Scaleform::GFx::AS3::Value& v) const
{
    const double dValue = m_pData[ind];
    if ((v.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(v.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&v);
        else
            FUN_1420c6890(&v);
    }
    v.Flags &= 0xffffffe4;
    v.Flags |= 4;
    Value::VU temp;
    temp.dValue = dValue;
    v.value = temp;
}

template class Scaleform::GFx::AS3::VectorBase<double>;
}   // namespace f4m_1422c9830

// @f4 0x1422c9890
namespace f4m_1422c9890 {
struct TableHolder_1422c9890
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** entries;   
};

void FUN_142081180(void* target, void* entry);

void FUN_1422c9890(TableHolder_1422c9890* holder, uint32_t index, void* target)
{
    void* entry = holder->entries[index];
    FUN_142081180(target, entry);
}
}   // namespace f4m_1422c9890

// @f4 0x1422c98b0
namespace f4m_1422c98b0 {
extern void FUN_142080fd0(uint64_t, uint64_t);

void FUN_1422c98b0(int64_t argument1,uint32_t argument2,uint64_t argument3)
{
  FUN_142080fd0((uint64_t)(argument3), (uint64_t)((uint64_t)argument2 * 0x20 + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1422c98b0

// @f4 0x1422c98d0
namespace f4m_1422c98d0 {
// addr: 0x1422c98d0
// src: reasoned from the instruction sequence

struct TableHolder_1422c98d0 {
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint32_t* table;
};

struct Record_1422c98d0 {
    uint64_t first;
    uint64_t second;
};

struct Target_1422c98d0 {
    uint32_t flags;
    uint8_t pad04[12];
    Record_1422c98d0 data;
};

void FUN_1422c98d0(TableHolder_1422c98d0* holder, uint32_t idx, Target_1422c98d0* out)
{
    Record_1422c98d0 local;
    *(uint32_t*)&local.first = holder->table[idx];
    out->flags = (out->flags & 0xFFFFFFE2u) | 2u;
    out->data = local;
}
}   // namespace f4m_1422c98d0

// @f4 0x1422c9910
namespace f4m_1422c9910 {
// addr: 0x1422c9910
// src: reasoned from instruction semantics

struct IndexTable_1422c9910 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t* indices;
};

struct Data_1422c9910 {
    uint32_t x;
    uint32_t y;
    uint64_t z;
};

struct FlagsObject_1422c9910 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    Data_1422c9910 data;
};

void FUN_1422c9910(IndexTable_1422c9910* table, uint32_t index, FlagsObject_1422c9910* object)
{
    Data_1422c9910 d;
    d.x = table->indices[index];

    object->flags = (object->flags & 0xffffffe3) | 3;
    object->data = d;
}
}   // namespace f4m_1422c9910

// @f4 0x1422c9950
namespace f4m_1422c9950 {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value {
public:
    struct V1U {
        double VNumber;
        double VNumber2;
    };
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    V1U value;

    __forceinline void SetNumber(double n) {
        V1U tmp;
        tmp.VNumber = n;
        Flags = (Flags & ~0x1fu) | 4u;
        value = tmp;
    }
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    void* pVM;
    T* Data;
    size_t Size;
    void GetValueUnsafe_1422c9950(uint32_t ind, Value& v) const;
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<double>::GetValueUnsafe_1422c9950(uint32_t ind, Value& v) const {
    v.SetNumber(Data[ind]);
}
}   // namespace f4m_1422c9950

// @f4 0x1422c9990
namespace f4m_1422c9990 {
struct TableHolder_1422c9990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** entries;   
};

void FUN_1420814e0(void* target, void* entry);

void FUN_1422c9990(TableHolder_1422c9990* holder, uint32_t index, void* target)
{
    void* entry = holder->entries[index];
    FUN_1420814e0(target, entry);
}
}   // namespace f4m_1422c9990

// @f4 0x1422c99b0
namespace f4m_1422c99b0 {
extern void FUN_142081400(uint64_t, uint64_t);

void FUN_1422c99b0(int64_t argument1,uint32_t argument2,uint64_t argument3)
{
  FUN_142081400((uint64_t)(argument3), (uint64_t)((uint64_t)argument2 * 0x20 + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1422c99b0

// @f4 0x1422c99d0
namespace f4m_1422c99d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1b8];
    void* m1b8; // +0x1b8
};


void* FUN_1422c99d0(Object* apArg1)
{
    return apArg1->m1b8;
}
}   // namespace f4m_1422c99d0

// @f4 0x1422c99e0
namespace f4m_1422c99e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool FUN_1422c99e0(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c99e0

// @f4 0x1422c9a50
namespace f4m_1422c9a50 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool FUN_1422c9a50(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c9a50

// @f4 0x1422c9ac0
namespace f4m_1422c9ac0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool FUN_1422c9ac0(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c9ac0

// @f4 0x1422c9b30
namespace f4m_1422c9b30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool FUN_1422c9b30(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c9b30

// @f4 0x1422c9ba0
namespace f4m_1422c9ba0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool FUN_1422c9ba0(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& name, bool flag)
{
    unsigned long index;
    if (Scaleform::GFx::AS3::GetVectorInd(name, index).unknown000 != 0)
        return index < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(name, flag);
}
}   // namespace f4m_1422c9ba0

// @f4 0x1422c9d20
namespace f4m_1422c9d20 {
extern uint64_t FUN_1420d6340(uint64_t, uint64_t);

void FUN_1422c9d20(int64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4)
{
  char value1;
  uint64_t value2;
  int64_t value3;

  value2 = (uint64_t)argument4;
  if (value2 < *(uint32_t *)(argument1 + 0x20)) {
    value3 = value2 << 5;
    do {
      value1 = (char)FUN_1420d6340((uint64_t)(*(int64_t *)(argument1 + 0x18) + value3), (uint64_t)(argument3));
      if (value1 != '\0') {
        *argument2 = (int)value2;
        return;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x20;
    } while (value2 < *(uint32_t *)(argument1 + 0x20));
  }
  *argument2 = 0xffffffff;
  return;
}
}   // namespace f4m_1422c9d20

// @f4 0x1422c9db0
namespace f4m_1422c9db0 {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<long>;

}
}
}
}   // namespace f4m_1422c9db0

// @f4 0x1422c9e90
namespace f4m_1422c9e90 {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<unsigned long>;

}
}
}
}   // namespace f4m_1422c9e90

// @f4 0x1422c9f70
namespace f4m_1422c9f70 {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
    operator double() const
    {
        return value.Number;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<double>;

}
}
}
}   // namespace f4m_1422c9f70
