// src/f4staging/f4blk_1420d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420d20d0
namespace f4m_1420d20d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class AbsoluteIndex {
public:
    unsigned int Index;
    unsigned int pad04;
};

class Value {
public:
    unsigned long Flags;
    unsigned char pad08[8];
    unsigned long long value[2];
};

}
}
}

extern "C" void FUN_142080fd0(Scaleform::GFx::AS3::Value* self, const Scaleform::GFx::AS3::Value& other);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace TR {

class State {
public:
    unsigned char pad00[0x18];
    Scaleform::GFx::AS3::Value* Registers;
    unsigned char pad20[0x58];
    unsigned char* RegistersAlive;

    void SetRegister(Scaleform::GFx::AS3::AbsoluteIndex index, const Scaleform::GFx::AS3::Value& v);
};

}
}
}
}

// src: PC_PDB_2019 0x1420d20d0
void Scaleform::GFx::AS3::TR::State::SetRegister(Scaleform::GFx::AS3::AbsoluteIndex index, const Scaleform::GFx::AS3::Value& v)
{
    FUN_142080fd0(&Registers[index.Index], v);
    unsigned int slot = index.Index;
    unsigned int bit = slot & 7;
    unsigned char* bits = RegistersAlive + (slot >> 3);
    *bits |= static_cast<unsigned char>(1u << bit);
}
}   // namespace f4m_1420d20d0

// @f4 0x1420d2120
namespace f4m_1420d2120 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

void FUN_142080fd0(void*, void*, void*);

void FUN_1420d2120(Object* apArg1, int apArg2, void* apArg3, Tag)
{
    FUN_142080fd0((uint8_t*)apArg1->m68 + (((unsigned __int64)(unsigned int)apArg2) << 5), apArg3, apArg3);
}
}   // namespace f4m_1420d2120

// @f4 0x1420d2140
namespace f4m_1420d2140 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

void FUN_1420bdf30(void*, void*, void*);

void FUN_1420d2140(Object* apArg1, int apArg2, void* apArg3, Tag)
{
    FUN_1420bdf30((uint8_t*)apArg1->m68 + (((unsigned __int64)(unsigned int)apArg2) << 5), apArg3, apArg3);
}
}   // namespace f4m_1420d2140

// @f4 0x1420d2160
namespace f4m_1420d2160 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

void FUN_1421281b0(void*, void*);
void FUN_142128e20(void*);

void FUN_1420d2160(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1421281b0(apArg2, apArg2);
    }
    if (apArg1->mc8 != 0)
    {
        FUN_142128e20(apArg1->mc8);
    }
    apArg1->mc8 = apArg2;
}
}   // namespace f4m_1420d2160

// @f4 0x1420d21a0
namespace f4m_1420d21a0 {
struct RefCounted_1420d21a0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;   
};

struct Owner_1420d21a0
{
    char unk00[0x110];
    RefCounted_1420d21a0* item;   
};

void FUN_14210ecb0(RefCounted_1420d21a0* item);

void FUN_1420d21a0(Owner_1420d21a0* owner, RefCounted_1420d21a0* item)
{
    if (item != 0)
        ++item->refCount;

    RefCounted_1420d21a0* old = owner->item;
    if (old != 0)
        FUN_14210ecb0(old);

    owner->item = item;
}
}   // namespace f4m_1420d21a0

// @f4 0x1420d21f0
namespace f4m_1420d21f0 {
namespace Scaleform
{
	typedef unsigned long UInt32;
	typedef long SInt32;

	class MemoryHeap
	{
	public:
		virtual ~MemoryHeap();
		virtual void v08();
		virtual void v10();
		virtual void v18();
		virtual void v20();
		virtual void v28();
		virtual void v30();
		virtual void v38();
		virtual void v40();
		virtual void v48();
		virtual void v50();
		virtual void v58();
		virtual void Free(void* p);
	};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value;
			void FUN_1420c6890(Value* v); // Value::ReleaseInternal

			struct WeakProxy
			{
				int RefCount;
				void Release()
				{
					if (--RefCount == 0)
						DAT_146577eb0->Free(this);
				}
			};

			class Value
			{
			public:
				enum KindType
				{
					kUndefined = 0,
					kBoolean = 1,
					kInt = 2,
					kNamespace = 9,
					kKindMask = 0x1f
				};
				enum { kWeakRef = 0x200 };

				union VU
				{
					struct
					{
						union { SInt32 VInt; void* VP; } _1;
						union { void* VP; } _2;
					} VS;
					VU() {}
					VU(SInt32 v) { VS._1.VInt = v; }
				};

				KindType GetKind() const { return (KindType)(Flags & kKindMask); }
				bool IsRefCounted() const { return GetKind() > kNamespace; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

				void Release()
				{
					if (IsRefCounted())
					{
						if (IsWeakRef())
							ReleaseWeakRef();
						else
							FUN_1420c6890(this);
					}
				}

				void ReleaseWeakRef()
				{
					Bonus.pWeakProxy->Release();
					Bonus.pWeakProxy = 0;
					Flags &= ~(kKindMask | kWeakRef);
					value.VS._1.VP = 0;
					value.VS._2.VP = 0;
				}

				void SetSInt32(SInt32 v);

				UInt32 Flags;
				union { WeakProxy* pWeakProxy; } Bonus;
				VU value;
			};

			// src: PC_PDB_2019 0x1420d21f0
			void Value::SetSInt32(SInt32 v)
			{
				Release();
				SetKind(kInt);
				value = VU(v);
			}
		}
	}
}
}   // namespace f4m_1420d21f0

// @f4 0x1420d2270
namespace f4m_1420d2270 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;     // +0x00
    unsigned __int64 Bonus;  // +0x08

    union VU {
        VU(int v) : m_int(v) {}
        VU(unsigned v) : m_uint(v) {}
        VU(double v) : m_num(v) {}

        int m_int;
        unsigned int m_uint;
        double m_num;
        void* pV;
        unsigned char m_bytes[16];
    } value;   // +0x10

    void SetSInt32Unsafe(int v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420d2270
void Scaleform::GFx::AS3::Value::SetSInt32Unsafe(int v)
{
    Flags = (Flags & ~0x1Du) | 2u;
    value = v;
}
}   // namespace f4m_1420d2270

// @f4 0x1420d22c0
namespace f4m_1420d22c0 {
typedef void (*Callback1V)(uint64_t);
extern void FUN_142141140(uint64_t);
extern uint64_t FUN_142141880(uint64_t, uint64_t);

void FUN_1420d22c0(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;

  value2 = FUN_142141880((uint64_t)(argument1), (uint64_t)(0x400));
  if (argument2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(argument2 + 0x10) + 8)))((uint64_t)(argument2 + 0x10));
  }
  value1 = *(int64_t *)(value2 + 0x90);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *(int64_t *)(value2 + 0x90) = argument2;
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    FUN_142141140((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_1420d22c0

// @f4 0x1420d2490
namespace f4m_1420d2490 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

class ASString
{
    uint8_t unknown000[0x10];
};

namespace AS3 {

class AbsoluteIndex
{
public:
    uint32_t value;
    uint8_t unknown004[0x4];
};

class SlotInfo
{
public:
    uint8_t unknown000[0x38];
};

class Slots
{
public:
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint64_t unknown010;
};

}}}

Scaleform::GFx::AS3::SlotInfo& FUN_1420720d0(Scaleform::GFx::AS3::SlotInfo* target, const Scaleform::GFx::AS3::SlotInfo& info);
void FUN_1420d0190(Scaleform::GFx::AS3::Slots* slots, Scaleform::GFx::AS3::AbsoluteIndex index, const Scaleform::GFx::ASString& key);

void FUN_1420d2490(Scaleform::GFx::AS3::Slots* slots, Scaleform::GFx::AS3::AbsoluteIndex index, const Scaleform::GFx::ASString& key, const Scaleform::GFx::AS3::SlotInfo& info)
{
    uint64_t slotIndex = index.value - slots->unknown000;
    Scaleform::GFx::AS3::SlotInfo* destination = (Scaleform::GFx::AS3::SlotInfo*)(slots->unknown010 + 0x10) + slotIndex;
    FUN_1420720d0(destination, info);
    FUN_1420d0190(slots, index, key);
}
}   // namespace f4m_1420d2490

// @f4 0x1420d2520
namespace f4m_1420d2520 {
struct RefCounted_1420d0f30;

struct RefCounted_1420d2520
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};
void FUN_1421aca00(RefCounted_1420d0f30*);

void FUN_1420d2520(char* base, uint32_t offset, RefCounted_1420d2520* value)
{
    RefCounted_1420d2520** slot = (RefCounted_1420d2520**)(base + offset);
    RefCounted_1420d2520* previous = *slot;
    if (previous != 0 && --previous->refCount == 0)
        FUN_1421aca00((RefCounted_1420d0f30*)previous);
    *slot = value;
    if (value != 0)
        ++value->refCount;
}
}   // namespace f4m_1420d2520

// @f4 0x1420d2580
namespace f4m_1420d2580 {
extern void FUN_1420d32d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_1420d2580(int64_t argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)
{
  FUN_1420d32d0((uint64_t)(*(int64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(((uint64_t)argument3 - 1) +
                (uint64_t)*(uint32_t *)(*(int64_t *)(argument1 + 0x28) + 0x58)), (uint64_t)(argument4), (uint64_t)(argument1));
  return argument2;
}
}   // namespace f4m_1420d2580

// @f4 0x1420d25b0
namespace f4m_1420d25b0 {
void FUN_142080fd0(__int64, __int64);
__int64 FUN_1420d2630(__int64, __int64, __int64, __int64, __int64, __int64);

__int64 FUN_1420d25b0(__int64 obj, __int64 obj2, __int64 value, __int64 value2)
{
    __int64 value5;
    __int64 value6;
    __int64 value3 = *(__int64*)obj;
    __int64 value4 = (unsigned int)value3 & 3;
    if ((unsigned int)value4 != 0) {
        value5 = value4 - 1;
        if (value5 != 0) {
            if (value5 - 1 == 0) {
                *(unsigned char*)obj2 = 0;
                return obj2;
            }
            *(unsigned char*)obj2 = 1;
            return obj2;
        }
        FUN_142080fd0(value3 & -2, value2);
        *(unsigned char*)obj2 = 1;
        return obj2;
    }
    *(unsigned char*)obj2 = (unsigned char)(unsigned int)*(unsigned char*)FUN_1420d2630(value3, (__int64)&value6, value, value2, obj + 16, 0);
    return obj2;
}
}   // namespace f4m_1420d25b0
