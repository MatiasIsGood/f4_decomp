// src/f4staging/f4blk_1421b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421b8470
namespace f4m_1421b8470 {
struct Container_1421b4d60;

struct Object_1421b8470 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table_1421b8470 {
    uint64_t* entries;
};

struct Object2_1421b8470 {
    uint64_t first;
    uint64_t second;
};
int64_t FUN_1421b50c0(Container_1421b4d60*);

bool FUN_1421b8470(Table_1421b8470* table, void* unused, Object2_1421b8470* out)
{
    int64_t index = FUN_1421b50c0((Container_1421b4d60*)table);
    if (index >= 0)
    {
        Object_1421b8470* entry = (Object_1421b8470*)((unsigned char*)table->entries + (index * 5 + 4) * 8);
        if (entry != 0)
        {
            if (out != 0) {
                out->first = entry->unk08;
                out->second = entry->unk10;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1421b8470

// @f4 0x1421b8590
namespace f4m_1421b8590 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1421b8590(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421b8590

// @f4 0x1421b85a0
namespace f4m_1421b85a0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421b85a0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421b85a0()
{
    return form;
}
}   // namespace f4m_1421b85a0

// @f4 0x1421b85b0
namespace f4m_1421b85b0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421b85b0()
{
    return false;
}
}   // namespace f4m_1421b85b0

// @f4 0x1421b85c0
namespace f4m_1421b85c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1421b85c0();
};

int BGSActionData::FUN_1421b85c0() {
    return 0;
}
}   // namespace f4m_1421b85c0

// @f4 0x1421b85d0
namespace f4m_1421b85d0 {
// src: PC_PDB_2019 0x1421b85d0
namespace Scaleform {
class Locale {
public:
    unsigned long GetPositiveSign() const;
};
}

unsigned long Scaleform::Locale::GetPositiveSign() const
{
    return *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace f4m_1421b85d0

// @f4 0x1421b85e0
namespace f4m_1421b85e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1421b85e0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421b85e0

// @f4 0x1421b85f0
namespace f4m_1421b85f0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421b85f0()
{
    return false;
}
}   // namespace f4m_1421b85f0

// @f4 0x1421b8600
namespace f4m_1421b8600 {
// FUN_1421b8600: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1421b8600(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421b8600

// @f4 0x1421b8610
namespace f4m_1421b8610 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* FUN_1421b8610(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m20;
    apArg2->m8 = apArg1->m28;
    return apArg2;
}
}   // namespace f4m_1421b8610

// @f4 0x1421b8630
namespace f4m_1421b8630 {
typedef uint64_t (*Callback0R)(void);

int64_t * FUN_1421b8630(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;

  value2 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x28)))();
  value1 = argument1[5];
  argument2[1] = value2;
  *argument2 = value1;
  return argument2;
}
}   // namespace f4m_1421b8630

// @f4 0x1421b8660
namespace f4m_1421b8660 {
typedef uint64_t (*Callback0R)(void);

int64_t * FUN_1421b8660(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;

  value2 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x28)))();
  value1 = argument1[5];
  argument2[1] = value2;
  *argument2 = value1;
  return argument2;
}
}   // namespace f4m_1421b8660

// @f4 0x1421b8690
namespace f4m_1421b8690 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    void* m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* FUN_1421b8690(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m38;
    apArg2->m8 = apArg1->m40;
    return apArg2;
}
}   // namespace f4m_1421b8690

// @f4 0x1421b86b0
namespace f4m_1421b86b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* FUN_1421b86b0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    apArg2->m8 = apArg1->m20;
    return apArg2;
}
}   // namespace f4m_1421b86b0

// @f4 0x1421b86d0
namespace f4m_1421b86d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    void* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* FUN_1421b86d0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m28;
    apArg2->m8 = apArg1->m30;
    return apArg2;
}
}   // namespace f4m_1421b86d0

// @f4 0x1421b86f0
namespace f4m_1421b86f0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, size_t N, class Policy>
class ArrayPOD {};

namespace MsgFormat {

class fmt_record {};

template <class T, size_t N, class Allocator>
struct StackArray {
    unsigned __int64 Size;
    ArrayPOD<T, N, Allocator> DynamicArray;
    char StaticArray[384];

    unsigned __int64 GetSize() const;
};

// src: PC_PDB_2019 0x1421b86f0
template <class T, size_t N, class Allocator>
unsigned __int64 StackArray<T, N, Allocator>::GetSize() const
{
    return Size;
}

template unsigned __int64 StackArray<fmt_record, 16, ArrayPOD<fmt_record, 2, ArrayDefaultPolicy> >::GetSize() const;

} // namespace MsgFormat
} // namespace Scaleform
}   // namespace f4m_1421b86f0

// @f4 0x1421b8700
namespace f4m_1421b8700 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_1421b8700(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1421b8700

// @f4 0x1421b8710
namespace f4m_1421b8710 {
struct Obj_1421b8710
{
    char pad[64];
    __int64 f;
};

__int64 FUN_1421b8710(Obj_1421b8710* p)
{
    return p->f;
}
}   // namespace f4m_1421b8710

// @f4 0x1421b8720
namespace f4m_1421b8720 {
struct Object_1421b8720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

unsigned char* FUN_1421b8720(Object_1421b8720* object)
{
    return reinterpret_cast<unsigned char*>(reinterpret_cast<uintptr_t>(object) - object->unk28) + 0x5c;
}
}   // namespace f4m_1421b8720

// @f4 0x1421b8730
namespace f4m_1421b8730 {
struct Obj_1421b8730
{
    char pad[64];
    __int64 f;
    __int64 FUN_1421b8730();
};

__int64 Obj_1421b8730::FUN_1421b8730()
{
    return f;
}
}   // namespace f4m_1421b8730

// @f4 0x1421b8740
namespace f4m_1421b8740 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_1421b8740();
};

// FUN_1421b8740: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_1421b8740()
{
    return this->unk20;
}
}   // namespace f4m_1421b8740

// @f4 0x1421b8750
namespace f4m_1421b8750 {
struct Obj_1421b8750
{
    char pad[48];
    __int64 f;
};

__int64 FUN_1421b8750(Obj_1421b8750* p)
{
    return p->f;
}
}   // namespace f4m_1421b8750

// @f4 0x1421b8760
namespace f4m_1421b8760 {
// src: PC_PDB_2019 0x1421b8760
struct ScaleformLongFormatter {
    unsigned __int64 unk00;  // 0x00
    unsigned __int64 unk08;  // 0x08
    unsigned __int64 unk10;  // 0x10
    unsigned __int64 unk18;  // 0x18
    unsigned __int64 unk20;  // 0x20
    const char* pStr;        // 0x28
    unsigned __int64 unk30;  // 0x30
    unsigned __int64 unk38;  // 0x38
    unsigned __int64 unk40;  // 0x40
    unsigned __int64 unk48;  // 0x48

    unsigned __int64 FUN_1421b8760() const;
};

unsigned __int64 ScaleformLongFormatter::FUN_1421b8760() const
{
    return (const char*)this - pStr + 0x5C;
}
}   // namespace f4m_1421b8760

// @f4 0x1421b8770
namespace f4m_1421b8770 {
// FUN_1421b8770: reads a 32-bit value at the object's first field and
// returns it.
int FUN_1421b8770(int* self)
{
    return *self;
}
}   // namespace f4m_1421b8770

// @f4 0x1421b8780
namespace f4m_1421b8780 {
// FUN_1421b8780: reads a 32-bit value at the object's first field and
// returns it.
int FUN_1421b8780(int* self)
{
    return *self;
}
}   // namespace f4m_1421b8780

// @f4 0x1421b8790
namespace f4m_1421b8790 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_1421b8790(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_1421b8790

// @f4 0x1421b87a0
namespace f4m_1421b87a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_1421b87a0(Object* apArg1)
{
    return (apArg1->m8 != 0);
}
}   // namespace f4m_1421b87a0

// @f4 0x1421b87b0
namespace f4m_1421b87b0 {
// src: PC_PDB_2019 0x1421b87b0
namespace Scaleform {

struct LongFormatter {
    unsigned __int64 unk08;    // offset 0x08
    const char* pData;        // offset 0x10

    virtual void InitString(char* pbuffer, unsigned __int64 size) const;
};

void LongFormatter::InitString(char* pbuffer, unsigned __int64 size) const
{
    const unsigned char* pHeader = reinterpret_cast<const unsigned char*>(this) - 8;
    if (*pHeader)
        memcpy(pbuffer, pData, size);
}

} // namespace Scaleform
}   // namespace f4m_1421b87b0

// @f4 0x1421b87d0
namespace f4m_1421b87d0 {
// src: PC_PDB_2019 0x1421b87d0
void FUN_1421b87d0(const void* self, char* pbuffer, unsigned __int64 size)
{
    if (*(const unsigned char*)((const char*)self - 8))
        memcpy(pbuffer, *(const void* const*)((const char*)self + 0x10), size);
}
}   // namespace f4m_1421b87d0

// @f4 0x1421b87f0
namespace f4m_1421b87f0 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef unsigned char UByte;

	namespace Alg
	{
		template <class T> inline T Min(const T a, const T b) { return (a < b) ? a : b; }
	}

	class StringDataPtr
	{
	public:
		const char* pStr;
		UPInt Size;

		const char* ToCStr() const { return pStr; }
		UPInt GetSize() const { return Size; }
	};

	class String
	{
	public:
		struct InitStruct
		{
			virtual void InitString(char* pbuffer, UPInt size) const = 0;
		};
	};

	class LocaleProvider;

	class MsgFormat : public String::InitStruct
	{
	public:
		class Formatter
		{
		public:
			virtual ~Formatter();
			virtual void Parse(const StringDataPtr& str);
			virtual void Convert();
			virtual void Unused3();
			virtual StringDataPtr GetResult() const;
		};

		enum RecType
		{
			eStrType,
			eParamStrType,
			eFmtType
		};

		struct str_ptr
		{
			const char* Str;
			UByte Len;
		};

		union fmt_value
		{
			str_ptr t_str;
			Formatter* t_fmt;
		};

		class fmt_record
		{
		public:
			RecType GetType() const { return RecType; }
			const fmt_value& GetValue() const { return Value; }

			RecType RecType;
			fmt_value Value;
		};

		// The first 16 records live in the object, the rest on the heap.
		template <class T, int N, class A> class StackArray
		{
		public:
			const T& operator[](UPInt i) const { return i < N ? Static[i] : Heap[i - N]; }
			UPInt GetSize() const { return Size; }

			UPInt Size;
			T* Heap;
			UPInt HeapSize;
			UPInt HeapPolicy;
			T Static[N];
		};

		UByte EscapeChar;
		UByte FirstArgNum;
		unsigned short NonPosParamNum;
		unsigned short UnboundFmtrInd;
		UPInt StrSize;
		__int64 DataInd;
		const LocaleProvider* pLocaleProvider;
		struct Sink
		{
			int Type;
			void* pData;
			UPInt Size;
		} Result;
		StackArray<fmt_record, 16, void> Data;

		virtual void InitString(char* pbuffer, UPInt size) const;
	};

	// src: PC_PDB_2019 0x1421b87f0
	void MsgFormat::InitString(char* pbuffer, UPInt size) const
	{
		const UPInt n = Data.GetSize();
		for (UPInt i = 0; size > 0 && i < n; ++i)
		{
			const fmt_record& r = Data[i];
			switch (Data[i].GetType())
			{
			case eStrType:
				{
					const UPInt str_len = Alg::Min(size, (UPInt)r.GetValue().t_str.Len);
					memcpy(pbuffer, r.GetValue().t_str.Str, str_len);
					size -= str_len;
					pbuffer += str_len;
				}
				break;
			case eFmtType:
				if (r.GetValue().t_fmt)
				{
					const StringDataPtr str = r.GetValue().t_fmt->GetResult();
					const UPInt str_len = Alg::Min(size, str.GetSize());
					memcpy(pbuffer, str.ToCStr(), str_len);
					size -= str_len;
					pbuffer += str_len;
				}
				break;
			default:
				break;
			}
		}
	}
}
}   // namespace f4m_1421b87f0

// @f4 0x1421b8900
namespace f4m_1421b8900 {
// Checking whether a UTF-8 string holds nothing but white space.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;

extern const UInt16 DAT_142eb5e00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

namespace UTF8Util {
UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
}

class StringDataPtr
{
public:
    const char* ToCStr() const { return pStr; }
    UPInt GetSize() const { return Size; }

    const char* pStr;
    UPInt Size;
};

// src: PC_PDB_2019 0x1421b8900
bool IsSpace(StringDataPtr str)
{
    const char* p = str.ToCStr();
    const char* pend = p + str.GetSize();
    if (p != pend)
    {
        do
        {
            UInt32 c = UTF8Util::DecodeNextChar_Advance0(&p);
            if (c == 0 || !SFiswspace((wchar_t)c))
                return false;
        } while (p < pend);
    }
    return true;
}

}
}   // namespace f4m_1421b8900

// @f4 0x1421b8990
namespace f4m_1421b8990 {
// src: PC_PDB_2019 0x1421b8990 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min)
        template <class T>
        inline T Min(T a, T b)
        {
            return (a < b) ? a : b;
        }
    }

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorGH_POD
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, ToCStr, GetSize)
    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        unsigned __int64 GetSize() const { return Size; }

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (InitStruct, AssignString)
    class String
    {
    public:
        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char* buffer, unsigned __int64 size) const = 0;
        };

        void AssignString(const InitStruct& source, unsigned __int64 size);

        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (members, GetSize, Reserve, AppendString)
    class StringBuffer
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        void Reserve(unsigned __int64 size);
        void AppendString(const char* text, __int64 length = -1);

        char* pData;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (slots)
    class FmtResource
    {
    public:
        virtual ~FmtResource();
        virtual void unknown008();
    };

    // src: PDB 1.10.155 (base, slots)
    class Formatter : public FmtResource
    {
    public:
        virtual void unknown010();
        virtual void unknown018();
        virtual StringDataPtr GetResult() const = 0;
        virtual unsigned __int64 GetSize() const = 0;
    };

    // src: PDB 1.10.155 (base, members, nested types, slots, GetStrSize, Evaluate, MakeString)
    class MsgFormat : private String::InitStruct
    {
    public:
        enum ERecType
        {
            eStrType = 0,
            eParamStrType = 1,
            eFmtType = 2
        };

        struct str_ptr
        {
            const char* Str;
            unsigned char Len;
            uint8_t unknown009[0x7];
        };

        struct fmt_ptr
        {
            Scaleform::Formatter* Formatter;
            uint8_t unknown008[0x8];
        };

        union fmt_value
        {
            str_ptr String;
            fmt_ptr Formatter;
            uint8_t unknown000[0x10];
        };

        class fmt_record
        {
        public:
            ERecType GetType() const { return RecType; }
            const fmt_value& GetValue() const { return RecValue; }

            ERecType RecType;
            fmt_value RecValue;
        };

        class Sink
        {
        public:
            enum DataType
            {
                tStr = 0,
                tStrBuffer = 1,
                tDataPtr = 2
            };

            struct StrDataType
            {
                const char* pStr;
                unsigned __int64 Size;
            };

            union SinkDataType
            {
                Scaleform::String* pStr;
                StringBuffer* pStrBuffer;
                StrDataType DataPtr;
                uint8_t unknown000[0x10];
            };

            DataType Type;
            SinkDataType SinkData;
        };

        // the first records live in the object itself, the rest in a dynamic array
        template <class T, int Count, class Dynamic>
        class StackArray
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 index)
            {
                if (index < Count)
                {
                    return reinterpret_cast<T*>(StaticArray)[index];
                }
                return DynamicArray[index - Count];
            }

            unsigned __int64 Size;
            Dynamic DynamicArray;
            char StaticArray[Count * sizeof(T)];
        };

        virtual void InitString(char* buffer, unsigned __int64 size) const;

        unsigned __int64 GetStrSize() const { return StrSize; }

        uint8_t unknown008[0x8];
        unsigned __int64 StrSize;
        uint8_t unknown018[0x10];
        const Sink Result;
        StackArray<fmt_record, 16, ArrayPOD<fmt_record, 2, ArrayDefaultPolicy> > Data;

    private:
        void Evaluate(unsigned __int64 index);
        void MakeString();
    };

    void MsgFormat::MakeString()
    {
        StrSize = 0;
        const unsigned __int64 count = Data.GetSize();

        // add up the lengths of the pieces
        for (unsigned __int64 index = 0; index < count; ++index)
        {
            const fmt_value& value = Data[index].GetValue();

            switch (Data[index].GetType())
            {
            case eStrType:
                StrSize += value.String.Len;
                break;
            case eFmtType:
                {
                    // evaluating the formatter settles what it depends on
                    Evaluate(index);

                    const Formatter* const formatter = value.Formatter.Formatter;
                    if (formatter)
                    {
                        StrSize += formatter->GetSize();
                    }
                }
                break;
            default:
                break;
            }
        }

        // hand the text to the sink
        switch (Result.Type)
        {
        case Sink::tStr:
            Result.SinkData.pStr->AssignString(*this, GetStrSize());
            break;
        case Sink::tStrBuffer:
            {
                StringBuffer& buffer = *Result.SinkData.pStrBuffer;
                const unsigned __int64 pieces = Data.GetSize();

                buffer.Reserve(buffer.GetSize() + GetStrSize());

                for (unsigned __int64 index = 0; index < pieces; ++index)
                {
                    const fmt_value& value = Data[index].GetValue();

                    switch (Data[index].GetType())
                    {
                    case eStrType:
                        buffer.AppendString(value.String.Str, value.String.Len);
                        break;
                    case eFmtType:
                        {
                            const Formatter* const formatter = value.Formatter.Formatter;
                            if (formatter)
                            {
                                StringDataPtr text = formatter->GetResult();
                                buffer.AppendString(text.ToCStr(), text.GetSize());
                            }
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
            break;
        case Sink::tDataPtr:
            {
                const Sink::StrDataType& target = Result.SinkData.DataPtr;
                char* text = const_cast<char*>(target.pStr);
                InitString(text, target.Size);

                // the text always ends with a zero
                const unsigned __int64 size = Alg::Min(target.Size - 1, GetStrSize());
                text[size] = '\0';
            }
            break;
        }
    }
}
}   // namespace f4m_1421b8990

// @f4 0x1421b8b50
namespace f4m_1421b8b50 {
// src: PC_PDB_2019 0x1421b8b50 (function name, class names)
// src: PDB 1.10.155 (member names, parameter name, virtual function names, layouts)
namespace Scaleform
{
    class StringDataPtr
    {
    public:
        StringDataPtr() : pStr(0), Size(0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    class FmtResource
    {
    public:
        struct TAttrs;
    };

    class ResouceProvider;

    class ResourceFormatter
    {
    public:
        class ValueType
        {
        public:
            uint8_t unknown000[0x18];
        };

    private:
        StringDataPtr MakeString(const FmtResource::TAttrs& attrs) const;

        uint8_t unknown000[0x18];
        const ValueType Value;
        const ResouceProvider* pRP;
    };

    class ResouceProvider
    {
    public:
        virtual ~ResouceProvider();
        virtual unsigned int Reflect(const ResourceFormatter::ValueType&, const FmtResource::TAttrs**) const = 0;
        virtual StringDataPtr MakeString(const ResourceFormatter::ValueType&, const FmtResource::TAttrs&) const = 0;
    };

    StringDataPtr ResourceFormatter::MakeString(const FmtResource::TAttrs& attrs) const
    {
        if (pRP)
        {
            return pRP->MakeString(Value, attrs);
        }
        return StringDataPtr();
    }
}
}   // namespace f4m_1421b8b50

// @f4 0x1421b8b90
namespace f4m_1421b8b90 {
// src: PC_PDB_2019 0x1421b8b90

namespace Scaleform {

class MsgFormat {
public:
    struct ParamInfo {
        uint64_t field00;
        uint8_t field08;
        uint8_t ArgNum;
        uint8_t pad0A[6];
    };

    struct StackData {
        uint32_t Type;
        uint32_t pad04;
        ParamInfo Value;
    };

    struct StackArray {
        size_t Size;
        StackData* DynamicData;
        uint64_t DynamicSize;
        uint64_t DynamicCap;
        StackData StaticData[16];

        const StackData& operator[](size_t ind) const {
            if (ind < 16) {
                return StaticData[ind];
            }
            return DynamicData[ind - 16];
        }
    };

    uint8_t pad00[8];
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned short NonPosParamNum;
    unsigned short UnboundFmtrInd;
    unsigned short pad0E;
    uint64_t StrSize;
    int64_t DataInd;
    const void* pLocaleProvider;
    uint8_t Result[24];
    StackArray Data;

    bool NextFormatter();
};

bool MsgFormat::NextFormatter() {
    bool bFirstFmtr = true;
    DataInd = -1;
    const size_t size = Data.Size;
    for (size_t i = UnboundFmtrInd; i < size; ++i) {
        const StackData& d = Data[i];
        if (d.Type == 1) {
            ParamInfo p = d.Value;
            if (p.ArgNum == FirstArgNum) {
                if (bFirstFmtr) {
                    ++UnboundFmtrInd;
                }
                DataInd = static_cast<int64_t>(i);
                return true;
            }
            if (bFirstFmtr) {
                bFirstFmtr = false;
            }
        } else if (bFirstFmtr) {
            ++UnboundFmtrInd;
        }
    }
    return false;
}

}
}   // namespace f4m_1421b8b90

// @f4 0x1421b8c30
namespace f4m_1421b8c30 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b8c30
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform { namespace Alg {
template <typename T>   inline const T PMin(const T a, const T b)
{
    typedef char assertion_failed___FILE___74[2*!!(sizeof(T) == sizeof(UPInt))-1] ;;
    return (a < b) ? a : b;
}
}}
namespace Scaleform {
class String
{
public:
    struct InitStruct
    {
        virtual ~InitStruct() ;
    };
};
class StringDataPtr
{
public:
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    bool        IsEmpty() const { return GetSize() == 0; }
    StringDataPtr  GetTrimLeft(UPInt size) const
    {
        size = Alg::PMin(GetSize(), size);
        return StringDataPtr(ToCStr() + size, GetSize() - size);
    }
    StringDataPtr GetNextToken(char separator = ':') const;
    StringDataPtr& TrimLeft(UPInt size)
    {
        size = Alg::PMin(GetSize(), size);
        pStr += size;
        Size -= size;
        return *this;
    }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
class MsgFormat;
class FmtResource
{
public:
    virtual ~FmtResource() ;
public:
    struct TAttrs
    {
    };
public:
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};
class Formatter : public FmtResource
{
public:
    virtual void Parse(const StringDataPtr& str);
protected:
    MsgFormat& GetParent()
    {
        return *pParentFmt;
    }
private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};
class BoolFormatter : public Formatter
{
public:
    virtual void        Parse(const StringDataPtr& str);
private:
    bool            Value:1;
    bool            SwitchStmt:1;
    StringDataPtr   result;
};
class ResouceProvider;
class ResourceFormatter : public Formatter
{
public:
    class ValueType
    {
    public:
        explicit ValueType(int rc);
    private:
        union ResourceType
        {
            const char*         RStr;
            UPInt               RLong;
        };
        ResourceType            Resource;
        const bool              IsString;
        const ResouceProvider*  RC_Provider;
    };
};
class FormatterFactory
{
public:
    virtual ~FormatterFactory() ;
public:
    struct Args
    {
        Args(MsgFormat&f, const StringDataPtr& n, const ResourceFormatter::ValueType& v)
            : Fmt(f), Name(n), Value(v)
        {
        }
        MsgFormat&                             Fmt;
        const StringDataPtr&                   Name;
        const ResourceFormatter::ValueType&    Value;
    };
public:
    virtual Formatter* MakeFormatter(const Args& args) const = 0;
};
class LocaleProvider : public FormatterFactory
{
};
class MsgFormat : String::InitStruct
{
public:
    bool ReplaceFormatter(Formatter* oldf, Formatter* newf, bool allocated);
    const LocaleProvider* GetLocaleProvider() const
    {
        return pLocaleProvider;
    }
private:
    UInt8                   EscapeChar;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
};
}
namespace Scaleform {
void BoolFormatter::Parse(const StringDataPtr& str)
{
    StringDataPtr token = str.GetNextToken();
    Formatter* impl_ptr = 0;
    const char* s = token.ToCStr();
    if (!s || token.IsEmpty())
        return;
    if (s[0] == 's' && s[1] == 'w')
    {
        StringDataPtr tmpStr = str.GetTrimLeft(token.GetSize() + 1);
        result = tmpStr.GetNextToken();
        if (!Value)
        {
            tmpStr.TrimLeft(result.GetSize() + 1);
            result = tmpStr.GetNextToken();
        }
        SwitchStmt = true;
    } else if (GetParent().GetLocaleProvider())
    {
        FormatterFactory::Args args(GetParent(), token, ResourceFormatter::ValueType(Value));
        impl_ptr = GetParent().GetLocaleProvider()->MakeFormatter(args);
    }
    if (impl_ptr)
    {
        StringDataPtr impl_param_str = str.GetTrimLeft(token.GetSize() + 1);
        if (!impl_param_str.IsEmpty())
        {
            impl_ptr->Parse(impl_param_str);
        }
        if (!GetParent().ReplaceFormatter(this, impl_ptr, true))
            ((void)0);
    }
}
ResourceFormatter::ValueType::ValueType(int rc)
: IsString(true)
, RC_Provider(0)
{
    Resource.RStr = reinterpret_cast<const char*>(rc);
}
}
}   // namespace f4m_1421b8c30
