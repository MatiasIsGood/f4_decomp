// src/f4staging/f4blk_1421b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421b2000
namespace f4m_1421b2000 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
    typedef uint8_t UInt8;

    template<typename T>
    int ReadU30(const T*& cp);

    class StringView
    {
    public:
        StringView(const UInt8* data) : Data(data) {}

        const UInt8* Data;
    };

    class Code
    {
    public:
        virtual ~Code();

        StringView code;
    };

    class Reader
    {
    public:
        Reader(const UInt8* data, size_t size) : Size(size), CP(data) {}

        bool Read(Code& obj);

        const size_t Size;
        const UInt8* CP;
    };

    // The method body is the U30 length followed by that many bytes of code.
    // src: PC_PDB_2019 0x1421b2000
    bool Reader::Read(Code& obj)
    {
        obj.code = StringView(CP);
        CP += ReadU30(CP);
        return true;
    }
} } } }
}   // namespace f4m_1421b2000

// @f4 0x1421b2a60
namespace f4m_1421b2a60 {
struct State_1421b2c80;

struct Stream_1421b2a60 {
    uint64_t unk00;
};

struct Values_1421b2a60 {
    uint32_t values[5];
};
uint32_t FUN_1421a8890(State_1421b2c80*);

bool FUN_1421b2a60(Stream_1421b2a60* stream, Values_1421b2a60* out)
{
    Stream_1421b2a60* reader = (Stream_1421b2a60*)((char*)stream + 8);
    out->values[0] = FUN_1421a8890((State_1421b2c80*)reader);
    out->values[1] = FUN_1421a8890((State_1421b2c80*)reader);
    out->values[2] = FUN_1421a8890((State_1421b2c80*)reader);
    out->values[3] = FUN_1421a8890((State_1421b2c80*)reader);
    out->values[4] = FUN_1421a8890((State_1421b2c80*)reader);
    return true;
}
}   // namespace f4m_1421b2a60

// @f4 0x1421b2ac0
namespace f4m_1421b2ac0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned short m20;
    unsigned short m22;
    uint8_t pad24[0x4];
    unsigned char m28;
    uint8_t pad29[0xb7];
    unsigned char me0;
    uint8_t pade1[0x17];
    unsigned char mf8;
    uint8_t padf9[0x17];
    unsigned char m110;
    uint8_t pad111[0x17];
    unsigned char m128;
    uint8_t pad129[0x17];
    unsigned char m140;
    uint8_t pad141[0x17];
    unsigned char m158;
};

extern "C" unsigned short FUN_1421a8620(void*);
extern "C" void FUN_1421a9290(void*, void*);
extern "C" unsigned char FUN_1421b2030(void*, void*);
extern "C" unsigned char FUN_1421b2d90(void*, void*);
extern "C" unsigned char FUN_1421b3110(void*, void*, void*);
extern "C" unsigned char FUN_1421b3520(void*, void*, void*, void*);
extern "C" unsigned char FUN_1421b3740(void*, void*, void*);
extern "C" unsigned char FUN_1421b3a70(void*, void*, void*);

bool FUN_1421b2ac0(Object* apArg1, Object2* apArg2)
{
    FUN_1421a9290(apArg2, apArg2);
    (&apArg2->m20)[0] = FUN_1421a8620(&apArg1->m8);
    unsigned short minor = FUN_1421a8620(&apArg1->m8);
    (&apArg2->m22)[0] = minor;
    if (minor == 0x2e && apArg2->m20 == 0x10)
    {
        if (!FUN_1421b2030(apArg1, &apArg2->m28))
            goto fail;
        if (!FUN_1421b2d90(apArg1, &apArg2->me0))
            goto fail;
        if (!FUN_1421b3a70(apArg1, &apArg2->m28, &apArg2->mf8))
            goto fail;
        if (!FUN_1421b3110(apArg1, &apArg2->m110, &apArg2->m128))
            goto fail;
        if (!FUN_1421b3740(apArg1, &apArg2->m110, &apArg2->m140))
            goto fail;
        if (!FUN_1421b3520(apArg1, &apArg2->m110, &apArg2->me0, &apArg2->m158))
            goto fail;
        return true;
    }
fail:
    return false;
}
}   // namespace f4m_1421b2ac0

// @f4 0x1421b2bc0
namespace f4m_1421b2bc0 {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int Stat, class Pol>
class ArrayLH_POD : public ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol>
{
public:
    typedef ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol> BaseType;

    void ResizeNoConstruct(uint64_t newSize)
    {
        if (newSize < this->Size)
        {
            if (newSize < (this->Policy.Capacity >> 1))
                this->Reserve(this, newSize);
        }
        else if (newSize > this->Policy.Capacity)
        {
            this->Reserve(this, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

namespace Instance {
class Interfaces : public NewOverrideBase<338>
{
public:
    ArrayLH_POD<int, 338, ArrayDefaultPolicy> info;
};
}

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(Instance::Interfaces& obj);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b2bc0
bool Reader::Read(Instance::Interfaces& obj)
{
    int count = ReadU30(CP);
    if ((uint64_t)(int64_t)count > obj.info.Policy.Capacity)
        obj.info.Reserve(&obj.info, count);
    for (int i = 0; i < count; ++i)
    {
        int val = ReadU30(CP);
        obj.info.PushBack(val);
    }
    return true;
}

} } } }
}   // namespace f4m_1421b2bc0

// @f4 0x1421b2c80
namespace f4m_1421b2c80 {
struct State_1421b2c80 {
    uint64_t unk00;
};

struct Object_1421b2c80 {
    uint32_t first;
    uint32_t second;
};

uint32_t FUN_1421a8890(State_1421b2c80* state);

bool FUN_1421b2c80(State_1421b2c80* state, Object_1421b2c80* output)
{
    State_1421b2c80* generator = &state[1];
    output->first = FUN_1421a8890(generator);
    output->second = FUN_1421a8890(generator);
    return true;
}
}   // namespace f4m_1421b2c80

// @f4 0x1421b2cc0
namespace f4m_1421b2cc0 {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int Stat, class Pol>
class ArrayLH_POD : public ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol>
{
public:
    typedef ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol> BaseType;

    void ResizeNoConstruct(uint64_t newSize)
    {
        if (newSize < this->Size)
        {
            if (newSize < (this->Policy.Capacity >> 1))
                this->Reserve(this, newSize);
        }
        else if (newSize > this->Policy.Capacity)
        {
            this->Reserve(this, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

namespace TraitInfo {
class MetaInfo : public NewOverrideBase<338>
{
public:
    ArrayLH_POD<long, 338, ArrayDefaultPolicy> info;
};
}

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(TraitInfo::MetaInfo& obj);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b2cc0
bool Reader::Read(TraitInfo::MetaInfo& obj)
{
    int count = ReadU30(CP);
    if ((uint64_t)(int64_t)count > obj.info.Policy.Capacity)
        obj.info.Reserve(&obj.info, count);
    for (int i = 0; i < count; ++i)
    {
        long val = ReadU30(CP);
        obj.info.PushBack(val);
    }
    return true;
}

} } } }
}   // namespace f4m_1421b2cc0

// @f4 0x1421b2f60
namespace f4m_1421b2f60 {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

class NamespaceSetInfo
{
public:
    const unsigned char* Data;
};

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(NamespaceSetInfo& obj);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b2f60
bool Reader::Read(NamespaceSetInfo& obj)
{
    obj.Data = CP;
    unsigned int count = ReadU30(CP);
    unsigned int i = 0;
    bool result = true;
    bool done = false;
    while (!done)
    {
        if (i >= count)
            done = true;
        else if (!ReadU30(CP))
        {
            result = false;
            done = true;
        }
        else
            ++i;
    }
    return result;
}

} } } }
}   // namespace f4m_1421b2f60
