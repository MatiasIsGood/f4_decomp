// src/f4staging/f4blk_1420a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420a9140
#pragma push_macro("AT_END")
namespace f4m_1420a9140 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct GlobalSlotIndex {
    unsigned long Index;
    GlobalSlotIndex(unsigned long i) : Index(i) {}
};

struct DynNode {
    intptr_t NextInChain;
    void* KeyName;
    unsigned long long ValueKind;
    unsigned long long ValueData;
    unsigned long long ValueExtra;
    unsigned long long Spare1;
    unsigned long long Spare2;
    unsigned long long Spare3;
};

struct DynTable {
    unsigned long long EntryCount;
    unsigned long long SizeMask;
    DynNode Entries[1];
};

struct DynAttrsHash {
    DynTable* pTable;
};

struct RefCountBase {
    virtual void Destroy();
    unsigned long RefCount;
    unsigned long Flags;
    void* Owner;
    void* Spare;
    void* Spare2;
    void* pTraits;
};

struct Object : RefCountBase {
    DynAttrsHash DynAttrs;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1420a9140
GlobalSlotIndex Object::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    const DynAttrsHash* hash = &DynAttrs;
    if (!hash->pTable)
        hash = 0;
    else {
        unsigned long long first = 0;
        while (first <= hash->pTable->SizeMask && hash->pTable->Entries[first].NextInChain == -2)
            ++first;
    }
    long long i = ind.Index ? (long long)(unsigned long)(ind.Index - 1) : -1;
#define AT_END (!hash || !hash->pTable || i > (long long)hash->pTable->SizeMask)
    if (!AT_END) {
        ++i;
        while ((unsigned long long)i <= hash->pTable->SizeMask && hash->pTable->Entries[i].NextInChain == -2)
            ++i;
        while (!AT_END && (hash->pTable->Entries[i].ValueKind & 1)) {
            ++i;
            while ((unsigned long long)i <= hash->pTable->SizeMask && hash->pTable->Entries[i].NextInChain == -2)
                ++i;
        }
        if (!AT_END)
            return GlobalSlotIndex((unsigned long)(i + 1));
    }
    return GlobalSlotIndex(0);
}

}}}
}   // namespace f4m_1420a9140
#pragma pop_macro("AT_END")

// @f4 0x1420a9220
namespace f4m_1420a9220 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class IntervalTimer
{
public:
    unsigned long FUN_1420a9220(uint64_t elapsed, uint64_t limit) const;

    uint8_t unknown000[0x50];
    uint32_t unknown050;
    uint32_t unknown054;
    uint32_t unknown058;
    uint8_t unknown05c[0x4];
    uint32_t unknown060;
};

}
}

}

unsigned long Scaleform::GFx::AS3::IntervalTimer::FUN_1420a9220(uint64_t elapsed, uint64_t limit) const
{
    uint32_t active = unknown054;
    if (active != 0 && unknown050 >= active)
        return 0;

    uint32_t count = unknown058;
    uint32_t scaled = 10 * count;
    if ((uint64_t)scaled < limit)
        count = (uint32_t)limit / 10;

    if (count == 0)
        return 0;

    uint32_t offset = (uint32_t)elapsed - unknown060;
    return (count + offset) / count * count;
}
}   // namespace f4m_1420a9220

// @f4 0x1420a9270
namespace f4m_1420a9270 {
struct Obj_1420a9270
{
    char pad[96];
    __int64 f;
    __int64 FUN_1420a9270();
};

__int64 Obj_1420a9270::FUN_1420a9270()
{
    return f;
}
}   // namespace f4m_1420a9270

// @f4 0x1420a9280
namespace f4m_1420a9280 {
struct Source_1420a9280 {
    int32_t unk00;
    int32_t index;
};

struct Table_1420a9280 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t base;
};

uint64_t FUN_1420a9280(Source_1420a9280* source, Table_1420a9280* table)
{
    return (uint64_t)source->index * 16 + table->base;
}
}   // namespace f4m_1420a9280

// @f4 0x1420a9290
namespace f4m_1420a9290 {
struct Obj_1420a9290
{
    char pad[4];
    int f;
};

int FUN_1420a9290(Obj_1420a9290* p)
{
    return p->f;
}
}   // namespace f4m_1420a9290

// @f4 0x1420a92a0
namespace f4m_1420a92a0 {
// src: PC_PDB_2019 0x1420a92a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Abc
{
namespace Code
{

enum OpCode
{
    OpCode_First
};

}  // namespace Code
}  // namespace Abc

// The tracer is not part of the shared headers, so only what this accessor touches is declared.
class Tracer
{
private:
    Abc::Code::OpCode GetNextOrigOpCode(unsigned __int64 bcp) const;

    unsigned char m_unk000[0x48];      // 0x00
    const unsigned char* m_pOrigCode;  // 0x48: one opcode byte per bytecode position
};

Abc::Code::OpCode Tracer::GetNextOrigOpCode(unsigned __int64 bcp) const
{
    return (Abc::Code::OpCode)m_pOrigCode[bcp];
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420a92a0

// @f4 0x1420a92b0
namespace f4m_1420a92b0 {
// src: PC_PDB_2019 0x1420a92b0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASString;
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetSlotInfoNum, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                    return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
                }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
                }


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    return Slots::FindSlotInfo(name, ns);
                }


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value)
                {
                    return GetTraits().GetSlotValueUnsafe(value, AbsoluteIndex(ind, GetTraits()), this);
                }


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x1420a92b0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            GlobalSlotIndex Traits::GetNextPropertyIndex(GlobalSlotIndex ind)
            {
                while (ind.Get() < GetSlotInfoNum())
                {
                    ++ind;

                    if (GetSlotInfo(AbsoluteIndex(ind)).IsDontEnum())
                        continue;

                    return ind;
                }

                return GlobalSlotIndex(0);
            }

        }
    }
}
}   // namespace f4m_1420a92b0

// @f4 0x1420a9350
namespace f4m_1420a9350 {
namespace Scaleform { namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    unsigned long Pad04;
    union BonusU
                {
                    struct WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
    uint64_t ValueLo;
    uint64_t ValueHi;

    void Assign(const ASString& s);
};

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

struct DynAttrsEntry
{
    int64_t NextInChain;
    uint64_t HashValue;
    uint64_t KeyFlags;
    ASString Name;
    Value Val;
};

struct DynAttrsTable
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct DynAttrsHash
{
    struct ConstIterator
    {
        ConstIterator(const DynAttrsHash* h, int64_t i) : pHash(h), Index(i) {}

        const DynAttrsHash* pHash;
        int64_t Index;
    };

    const DynAttrsEntry& E(uint64_t i) const { return *(((const DynAttrsEntry*)(pTable + 1)) + i); }
    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);
        uint64_t i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).NextInChain == -2)
            i0++;
        return ConstIterator(this, i0);
    }

    DynAttrsTable* pTable;
};

class Object
{
public:
    virtual ~Object();
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

    uint64_t RefCount;
    uint64_t Field10;
    uint64_t Field18;
    uint64_t Field20;
    void* pTraits;
    DynAttrsHash DynAttrs;
    void* pUserDataHolder;
};

// src: PC_PDB_2019 0x1420a9350
void Object::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
{
    DynAttrsHash::ConstIterator it = DynAttrs.Begin();
    it.Index = ind.Index - 1;
    name.Assign(it.pHash->E(it.Index).Name);
}

} } }
}   // namespace f4m_1420a9350

// @f4 0x1420a93b0
namespace f4m_1420a93b0 {
struct Tag {};

struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(unsigned __int64, void*);
};


void FUN_1420a93b0(Object* apArg1, void* apArg2, int apArg3, Tag)
{
    if (apArg3 != 0)
    {
        apArg1->vf5(((unsigned __int64)(unsigned int)apArg3) - 1, apArg2);
    }
}
}   // namespace f4m_1420a93b0

// @f4 0x1420a93d0
namespace f4m_1420a93d0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
template<class T> int ReadU30(const T* code, unsigned __int64& pos);
template<class T> int ReadS24(const T* code, unsigned __int64& pos);
}
}
}
}

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Tracer
{
    unsigned char pad[0x48];
    const unsigned char* pCode;
    unsigned __int64 CodeEnd;

    unsigned __int64 GetNextSwitchStmt(unsigned __int64& bcp) const;
};

}
}
}

extern "C" {
struct SwitchOpInfo
{
    unsigned char argCount;
    unsigned char flags;
};
extern SwitchOpInfo DAT_142ec3b20[];
}

// src: PC_PDB_2019 0x1420a93d0
unsigned __int64 Scaleform::GFx::AS3::Tracer::GetNextSwitchStmt(unsigned __int64& bcp) const
{
    using Scaleform::GFx::AS3::Abc::ReadU30;
    using Scaleform::GFx::AS3::Abc::ReadS24;

    if (bcp < CodeEnd)
    {
        const SwitchOpInfo* table = DAT_142ec3b20;
        while (bcp < CodeEnd)
        {
            unsigned __int64 start = bcp;
            int opcode = (unsigned char)pCode[start];
            bcp = start + 1;
            const SwitchOpInfo& info = table[opcode];

            if (info.flags & 8)
                ReadU30(pCode, bcp);
            if (info.flags & 4)
                ReadU30(pCode, bcp);

            int combined = (int)(unsigned char)((info.flags >> 1) | info.flags);
            if ((combined & 4) == 0)
            {
                switch (opcode)
                {
                case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
                case 20: case 21: case 22: case 23: case 24: case 25: case 26:
                    ReadS24(pCode, bcp);
                    break;

                case 27:
                {
                    ReadS24(pCode, bcp);
                    int caseCount = ReadU30(pCode, bcp);
                    if (caseCount >= 0)
                    {
                        unsigned __int64 cases = (unsigned int)(caseCount + 1);
                        do
                        {
                            ReadS24(pCode, bcp);
                        } while (--cases);
                    }
                    return start;
                }

                case 36:
                    ++bcp;
                    break;

                case 239:
                    ++bcp;
                    ReadU30(pCode, bcp);
                    ++bcp;
                    ReadU30(pCode, bcp);
                    break;

                default:
                {
                    int n = (signed char)(info.argCount << 4) >> 4;
                    switch (n)
                    {
                    case 1: ReadU30(pCode, bcp); break;
                    case 2: ReadU30(pCode, bcp); ReadU30(pCode, bcp); break;
                    }
                    break;
                }
                }
            }
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1420a93d0

// @f4 0x1420a9540
namespace f4m_1420a9540 {
// addr: 0x1420a9540
// src: reasoned from disassembly and shared symbol map

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
template <class T>
int ReadU30(const T* data, unsigned __int64& value);
}}}}

struct Frame_1420a9540 {
    unsigned __int64 pad00;
    unsigned __int64 pad08;
    unsigned __int64 pad10;
    unsigned __int64 pad18;
    unsigned __int64 pad20;
    unsigned __int64 pad28;
    unsigned __int64 pad30;
    unsigned __int64 pad38;
    unsigned __int64 pad40;
    const unsigned char* bytes;
    unsigned __int64 pad50;
    unsigned __int64 pad58;
    unsigned __int64 pad60;
    const unsigned __int64* counts;
    unsigned __int64 count;
};

void FUN_1420a9540(Frame_1420a9540* frame, unsigned __int64 index)
{
    unsigned __int64 value = frame->counts[frame->count - index - 1] + 1;
    Scaleform::GFx::AS3::Abc::ReadU30<unsigned char>(frame->bytes, value);
}
}   // namespace f4m_1420a9540

// @f4 0x1420a95a0
namespace f4m_1420a95a0 {
extern int DAT_146577d30;
extern int DAT_146577d50;
extern void* DAT_146577d38;
extern void* DAT_146577d40;
void FUN_142936bcc(void (*)());
void FUN_142c010a0();

void* FUN_1420a95a0()
{
    if ((DAT_146577d50 & 1) == 0)
    {
        DAT_146577d30 = 0xc;
        DAT_146577d50 = DAT_146577d50 | 1;
        DAT_146577d38 = 0;
        DAT_146577d40 = 0;
        FUN_142936bcc(FUN_142c010a0);
    }
    return &DAT_146577d30;
}
}   // namespace f4m_1420a95a0

// @f4 0x1420a96e0
namespace f4m_1420a96e0 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern Heap* DAT_146577eb0;
struct DisplayObject { char pad[8]; int32_t RefCount; };
struct WeakPtrProxy { int32_t RefCount; int32_t pad; DisplayObject* pObject; };
struct WeakPtr { WeakPtrProxy* pProxy; };
DisplayObject* FUN_1420a96e0(WeakPtr* self)
{
    WeakPtrProxy* proxy = self->pProxy;
    if (proxy) {
        DisplayObject* obj = proxy->pObject;
        if (obj) {
            if (obj->RefCount != 0)
                return obj;
        } else {
            if (--proxy->RefCount == 0)
                DAT_146577eb0->Free(proxy);
            self->pProxy = 0;
        }
    }
    return 0;
}
}   // namespace f4m_1420a96e0

// @f4 0x1420a9730
namespace f4m_1420a9730 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern Heap* DAT_146577eb0;
struct DisplayObject { char pad[8]; int32_t RefCount; };
struct WeakPtrProxy { int32_t RefCount; int32_t pad; DisplayObject* pObject; };
struct WeakPtr { WeakPtrProxy* pProxy; };
DisplayObject* FUN_1420a9730(WeakPtr* self)
{
    WeakPtrProxy* proxy = self->pProxy;
    if (proxy) {
        DisplayObject* obj = proxy->pObject;
        if (obj) {
            if (obj->RefCount != 0)
                return obj;
        } else {
            if (--proxy->RefCount == 0)
                DAT_146577eb0->Free(proxy);
            self->pProxy = 0;
        }
    }
    return 0;
}
}   // namespace f4m_1420a9730

// @f4 0x1420a97c0
namespace f4m_1420a97c0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420a97c0() {
}
}   // namespace f4m_1420a97c0

// @f4 0x1420a97d0
namespace f4m_1420a97d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420a97d0() {
}
}   // namespace f4m_1420a97d0

// @f4 0x1420a97e0
namespace f4m_1420a97e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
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
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual unsigned char vf63(void*, unsigned char);
    int m8; // +0x8
};

void FUN_1420b1420(void*, int, void*);
void FUN_14210ecb0(void*);

bool FUN_1420a97e0(Object* apArg1, void* apArg2, void* apArg3)
{
    void* tmp;
    unsigned char result = apArg1->m18->vf63(apArg3, 1);
    if (result != 0)
    {
        void* value3 = apArg1->m18;
        if (apArg1->m18 != 0)
        {
            void* value2 = apArg1->m18;
            ++apArg1->m18->m8;
            value3 = value2;
        }
        tmp = value3;
        FUN_1420b1420(apArg2, 0, &tmp);
        if (value3 != 0)
        {
            FUN_14210ecb0(value3);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1420a97e0

// @f4 0x1420a9d40
namespace f4m_1420a9d40 {
extern void FUN_142063a30(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_14206e100(uint64_t);
extern void FUN_142090720(uint64_t);

int64_t FUN_1420a9d40(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;
  uint8_t buffer148 [320];

  value1 = *(int64_t *)(argument1 + 0x28);
  value2 = (int64_t)*(int *)(argument2 + 0x30) * 0x38 + *(int64_t *)(argument1 + 0xd0);
  if (*(int64_t *)(value2 + 0x10) == 0) {
    FUN_142063a30((uint64_t)(buffer148), (uint64_t)(*(uint64_t *)(value1 + 0x30)), (uint64_t)(argument2), (uint64_t)(value2));
    if (*(char *)(value1 + 0xa8) == '\0') {
      FUN_142090720((uint64_t)(buffer148));
    }
    FUN_14206e100((uint64_t)(buffer148));
  }
  return value2 + 8;
}
}   // namespace f4m_1420a9d40

// @f4 0x1420a9eb0
namespace f4m_1420a9eb0 {
extern int FUN_1421a88e0(const unsigned char *, unsigned __int64 &);
extern int FUN_1421a8790(const unsigned char *, unsigned __int64 &);
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
struct Multiname {
  int Ind, NextIndex, NameIndex, Kind;
};
struct File {
  char headerAndConstantPool[176];
  const Multiname* const_multiname;
};
namespace Code {
enum OpCode { op_nop = 2 };
}
}
struct VMAbcFile {
  char state[152];
  const Abc::File* File;
};
struct CallFrame {
  char stackState[40];
  VMAbcFile* pFile;
};
struct OpcodeInfo {
  signed char operandCount : 4;
  unsigned char canThrow : 1;
  unsigned char pop : 2;
  unsigned char : 1;
  unsigned char push : 2;
  unsigned char pop_args : 1;
  unsigned char pop_mn : 1;
};
extern const OpcodeInfo DAT_142ec3b20[256];
class Tracer {
  char state[32];
  CallFrame* CF;
  char methodState[32];
  const unsigned char* pCode;
  unsigned __int64 CodeEnd;
  Abc::Code::OpCode GetOrigValueConsumer(unsigned __int64) const;
};
// src: PC_PDB_2019 0x1420a9eb0
Abc::Code::OpCode Tracer::GetOrigValueConsumer(unsigned __int64 bcp) const {
  Abc::Code::OpCode opcode = Abc::Code::op_nop;
  int depth = 1;
  while (bcp < CodeEnd) {
    opcode = static_cast<Abc::Code::OpCode>(pCode[bcp++]);
    if (opcode == 16) {
      int jump = FUN_1421a8790(pCode, bcp);
      bcp += jump;
      continue;
    }
    const OpcodeInfo& info = DAT_142ec3b20[opcode];
    depth -= info.pop;
    if (info.pop_mn) {
      int index = FUN_1421a88e0(pCode, bcp);
      switch (CF->pFile->File->const_multiname[index].Kind) {
      case 5: case 13: depth -= 2; break;
      case 1: case 6: case 9: case 14: --depth; break;
      }
    }
    if (info.pop_args) {
      int count = FUN_1421a88e0(pCode, bcp);
      if (opcode == 0x55) depth -= 2 * count;
      else depth -= count;
    }
    if (depth <= 0) break;
    depth += DAT_142ec3b20[opcode].push;
    if (info.pop_mn | info.pop_args) continue;
    switch (opcode) {
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26: {
      FUN_1421a8790(pCode, bcp);
      break;
    }
    case 27: {
      FUN_1421a8790(pCode, bcp);
      int last = FUN_1421a88e0(pCode, bcp);
      for (int i = 0; i <= last; ++i)
        FUN_1421a8790(pCode, bcp);
      break;
    }
    case 36:
      ++bcp;
      break;
    case 239:
      ++bcp;
      FUN_1421a88e0(pCode, bcp);
      ++bcp;
      FUN_1421a88e0(pCode, bcp);
      break;
    default:
      switch (DAT_142ec3b20[opcode].operandCount) {
      case 2:
        FUN_1421a88e0(pCode, bcp);
      case 1:
        FUN_1421a88e0(pCode, bcp);
      }
    }
  }
  return opcode;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a9eb0
