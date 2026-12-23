// src/f4staging/f4blk_1422a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422a3180
namespace f4m_1422a3180 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class GlobalSlotIndex
{
public:
    unsigned long Index;

    bool IsValid() const { return Index != 0; }
    unsigned long Get() const { return Index; }
};

class Value
{
public:
    void Assign(const Value& other);
    bool MakeStrongRef();

private:
    unsigned long Flags;
    unsigned long FlagsPad;
    uint64_t Bonus;
    uint64_t ValueLow;
    uint64_t ValueHigh;
};

struct HashNode
{
    Value First;
    Value Second;
};

struct HashsetCachedNodeEntry
{
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashLH
{
    TableType* pTable;

    HashsetCachedNodeEntry& E(uint64_t index) const
    {
        return ((HashsetCachedNodeEntry*)(pTable + 1))[index];
    }

    struct ConstIterator
    {
        const HashLH* pHash;
        uint64_t Index;

        ConstIterator(const HashLH* hash, uint64_t idx) : pHash(hash), Index(idx) {}

        const HashNode& operator*() const
        {
            return pHash->E(Index).Value;
        }

        const HashNode* operator->() const
        {
            return &pHash->E(Index).Value;
        }
    };

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        uint64_t idx = 0;
        while (idx <= pTable->SizeMask && E(idx).IsEmpty())
            ++idx;
        return ConstIterator(this, idx);
    }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object();

private:
    uint64_t RefCount;
    uint64_t TraitsPtr;
    uint64_t DynAttrsPtr;
    uint64_t Unused0;
    uint64_t Unused1;
    uint64_t Unused2;
    uint64_t Unused3;
};
} // namespace fl

namespace fl_utils
{
class Dictionary : public fl::Object
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

private:
    bool WeakKeys;
    HashLH ValueH;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a3180
void Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (!ind.IsValid())
        return;

    Scaleform::GFx::AS3::HashLH::ConstIterator it = ValueH.Begin();
    it.Index = ind.Get() - 1;
    name.Assign(it->First);
    if (WeakKeys)
        name.MakeStrongRef();
}
}   // namespace f4m_1422a3180

// @f4 0x1422a3690
namespace f4m_1422a3690 {
struct Context_1422a0cd0;
struct Element_1422a0cd0;
struct Found_1422a0cd0;

struct Inner_1422a3690
{
    uint8_t unk00[0x1a8];       
    void* unk1a8;               
};

struct Holder_1422a3690
{
    uint8_t unk00[0x80];        
    Inner_1422a3690* unk80;     
};

struct Source_1422a3690
{
    uint8_t unk00[0x28];        
    Holder_1422a3690* unk28;    
    uint8_t unk30[0x10];        
    bool flag40;                
};

struct SubItem_1422a3690
{
    uint8_t unk00[0x30];        
};

struct Item_1422a3690
{
    uint8_t unk00[0x20];        
    SubItem_1422a3690 sub20;    
};

struct ItemArray_1422a3690
{
    uint8_t unk00[0x08];        
    int64_t count;              
    uint8_t unk10[0x10];        
    Item_1422a3690 items[1];    
};

struct Wrapper_1422a3690
{
    ItemArray_1422a3690* array; 
};

struct Bundle_1422a3690
{
    Wrapper_1422a3690* wrapper; 
    int64_t index;              
};

bool FUN_142086ea0(void* arg, void* value);
void FUN_1422a1680(Context_1422a0cd0*,Found_1422a0cd0*,void*);
bool FUN_1420b5ec0(Item_1422a3690* item);
void FUN_14229e8d0(Found_1422a0cd0*,Element_1422a0cd0*);
void FUN_142080fd0(void* arg, SubItem_1422a3690* sub);

bool* FUN_1422a3690(Source_1422a3690* source, bool* result, void* arg3, void* arg4)
{
    bool changed = false;
    Holder_1422a3690* holder = source->unk28;
    Inner_1422a3690* inner = holder->unk80;
    void* value = inner->unk1a8;
    if (FUN_142086ea0(arg3, value)) {
        Bundle_1422a3690 bundle;
        FUN_1422a1680((Context_1422a0cd0*)source, (Found_1422a0cd0*)&bundle, arg3);
        Wrapper_1422a3690* wrapper = bundle.wrapper;
        if (wrapper != 0 && wrapper->array != 0) {
            int64_t index = bundle.index;
            if (index <= wrapper->array->count) {
                if (!source->flag40 || FUN_1420b5ec0(&wrapper->array->items[index])) {
                    FUN_142080fd0(arg4, &wrapper->array->items[index].sub20);
                    changed = true;
                } else {
                    FUN_14229e8d0((Found_1422a0cd0*)&bundle, (Element_1422a0cd0*)(&wrapper->array->items[index]));
                }
            }
        }
    }
    *result = changed;
    return result;
}
}   // namespace f4m_1422a3690

// @f4 0x1422a3a20
namespace f4m_1422a3a20 {
// src: PC_PDB_2019 0x1422a3a20 (function name, class names)
// src: PDB 1.10.155 (member names, parameter and local names, layouts, base classes)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Multiname;

            class CheckResult
            {
            public:
                CheckResult(bool result);

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PC_PDB_2019 0x1420a1d40
            CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

            class Object
            {
            public:
                // src: PC_PDB_2019 0x1420b01a0
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                uint8_t unknown008[0x38];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_utils
                {
                    class ByteArray : public fl::Object
                    {
                    public:
                        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                        uint8_t unknown040[0x8];
                        unsigned long Length;
                    };

                    bool ByteArray::HasProperty(const Multiname& prop_name, bool check_prototype)
                    {
                        unsigned long ind;
                        if (GetArrayInd(prop_name, ind))
                        {
                            return ind < Length;
                        }
                        return AS3::Object::HasProperty(prop_name, check_prototype);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422a3a20

// @f4 0x1422a3d30
namespace f4m_1422a3d30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};


void FUN_1422a3d30(Object* apArg1)
{
    apArg1->m10->vf7();
}
}   // namespace f4m_1422a3d30

// @f4 0x1422a3de0
namespace f4m_1422a3de0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee2220[];
Object* FUN_142080150(void*, void*);
void FUN_142166f40(Object*, void*);

void* FUN_1422a3de0(Object2* apArg1, void* apArg2)
{
    Object* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        result->m40 = 0;
        result->m0 = DAT_142ee2220;
        apArg1->m0 = result;
        result->m48 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422a3de0

// @f4 0x1422a3e60
namespace f4m_1422a3e60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    char pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee25f0[];
Object* FUN_142080150(void*, void*);
void FUN_142166f40(Object*, void*);

void* FUN_1422a3e60(Object2* __restrict apArg1, void* apArg2)
{
    Object* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        result->m40 = -1;
        result->m0 = DAT_142ee25f0;
        result->m48 = -1;
        result->m50 = -1;
        result->m58 = -1;
        result->m60 = -1;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422a3e60
