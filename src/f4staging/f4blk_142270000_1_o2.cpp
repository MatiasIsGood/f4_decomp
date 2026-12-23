// src/f4staging/f4blk_142270000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <new>

// @f4 0x142271210
namespace f4m_142271210 {
extern void FUN_14226dd80(uint64_t, uint64_t);

void FUN_142271210(int64_t argument1,uint64_t argument2)
{

  FUN_14226dd80((uint64_t)(argument1 + 0x18), (uint64_t)(&argument2));
  return;
}
}   // namespace f4m_142271210

// @f4 0x142271230
namespace f4m_142271230 {
extern void FUN_14226de60(uint64_t, uint64_t);

void FUN_142271230(int64_t argument1,uint64_t argument2)
{

  FUN_14226de60((uint64_t)(argument1 + 0x10), (uint64_t)(&argument2));
  return;
}
}   // namespace f4m_142271230

// @f4 0x1422712d0
namespace f4m_1422712d0 {
struct StateObject_1422712d0
{
    uint8_t unk00[0x38];
    void* unk38;
    uint8_t unk40[0x08];
    uint8_t flags48;
    uint8_t unk49;
    uint16_t flags4a;
};

void FUN_14210ec90(void* object);

void FUN_1422712d0(StateObject_1422712d0* self, uint8_t enable)
{
    uint16_t flags = self->flags4a;
    if (((uint8_t)(flags >> 11) & 1) != 0 && (self->flags48 & 1) != enable)
    {
        void* object = self->unk38;
        if (object != 0)
            FUN_14210ec90(object);
        self->unk38 = 0;
        self->flags4a &= 0xF7FF;
    }

    if (enable != 0)
        self->flags48 |= 1;
    else
        self->flags48 &= 0xFE;
    self->flags4a |= 0x10;
}
}   // namespace f4m_1422712d0

// @f4 0x142271490
namespace f4m_142271490 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0xa];
    unsigned short m4a;
};

void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);

void FUN_142271490(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2);
    }
    if (apArg1->m38 != 0)
    {
        FUN_14210ec90(apArg1->m38);
    }
    (&apArg1->m38)[0] = apArg2;
    apArg1->m4a |= 0x800;
}
}   // namespace f4m_142271490

// @f4 0x1422714e0
namespace f4m_1422714e0 {
struct TaggedString_1422714e0 {
    void* data;                       
};

struct Object_1422714e0 {
    uint8_t unk00[0x10];              
    TaggedString_1422714e0 string;    
    uint8_t unk18[0x20];              
    void* cleanup;                    
    uint8_t unk40[0x0a];              
    uint16_t flags;                   
};
void* FUN_142124f30(void*);
int FUN_1421246d0(const char*,const char*);
void FUN_14210ec90(void* target);
void FUN_142123730(TaggedString_1422714e0* dest, TaggedString_1422714e0* src);
extern "C" char* FUN_142936d2c(const char* str, int ch);

static inline char* stringData_1422714e0(void* tagged)
{
    return (char*)((uintptr_t)tagged & ~(uintptr_t)3) + 0xc;
}

void FUN_1422714e0(Object_1422714e0* self, TaggedString_1422714e0* other)
{
    if (((uint8_t)(self->flags >> 11) & 1) != 0) {
        void* first = FUN_142124f30((void*)&self->string);
        void* second = FUN_142124f30((void*)other);
        if (first != second || FUN_1421246d0((const char*)(stringData_1422714e0(self->string.data)), (const char*)(stringData_1422714e0(other->data)))) {
            if (self->cleanup)
                FUN_14210ec90(self->cleanup);
            self->cleanup = 0;
            self->flags &= 0xf7ff;
        }
    }

    FUN_142123730(&self->string, other);
    void* tagged = self->string.data;
    self->flags |= 4;
    if (!FUN_142936d2c(stringData_1422714e0(tagged), ','))
        self->flags |= 0x1000;
    else
        self->flags &= 0xefff;
}
}   // namespace f4m_1422714e0

// @f4 0x1422715c0
namespace f4m_1422715c0 {
extern const char* FUN_142936d2c(const char*, int);

namespace Scaleform {
struct String {
    uintptr_t taggedData;
    const char* text() const {
        return reinterpret_cast<const char*>(taggedData & ~uintptr_t(3)) + 12;
    }
    size_t FUN_142124f30() const;
    static int FUN_1421246e0(const char*, const char*, ptrdiff_t);
    void FUN_142124670();
    void FUN_142124140(const char*, ptrdiff_t);
};
struct FontHandle { void FUN_14210ec90(); };
namespace Render { namespace Text {
struct TextFormat {
    char formatHeader[16];
    String fontList;
    char textAttributes[32];
    FontHandle* font;
    char fontAttributes[10];
    unsigned short presentMask;
    bool hasFontHandle() const { return (presentMask & 0x800) != 0; }
    void SetFontList(const char*, size_t);
};

// src: PC_PDB_2019 0x1422715c0
void TextFormat::SetFontList(const char* names, size_t length) {
    if (length == size_t(-1))
        length = strlen(names);
    if (hasFontHandle() &&
        (fontList.FUN_142124f30() != length || String::FUN_1421246e0(fontList.text(), names, length))) {
        if (font)
            font->FUN_14210ec90();
        font = 0;
        presentMask &= ~0x800;
    }
    fontList.FUN_142124670();
    fontList.FUN_142124140(names, length);
    presentMask |= 4;
    if (!FUN_142936d2c(fontList.text(), ','))
        presentMask |= 0x1000;
    else
        presentMask &= ~0x1000;
}
}}
}
}   // namespace f4m_1422715c0

// @f4 0x1422717d0
namespace f4m_1422717d0 {
void FUN_1422714e0();

void FUN_1422717d0(void)
{
    FUN_1422714e0();
    return;
}
}   // namespace f4m_1422717d0

// @f4 0x1422717e0
namespace f4m_1422717e0 {
namespace Scaleform { namespace Render { namespace Text {

class TextFormat
{
public:
    void SetFontList(char const* pfontName, unsigned __int64 fontNameSz);
    void SetFontName(char const* pfontName, unsigned __int64 fontNameSz);
};

} } }

// src: PC_PDB_2019 0x1422717e0
void Scaleform::Render::Text::TextFormat::SetFontName(char const* pfontName, unsigned __int64 fontNameSz)
{
    if (fontNameSz == -1)
        fontNameSz = strlen(pfontName);
    SetFontList(pfontName, fontNameSz);
}
}   // namespace f4m_1422717e0

// @f4 0x142271800
namespace f4m_142271800 {
extern uint64_t FUN_142110020(uint64_t);
extern void FUN_1422716b0(uint64_t, uint64_t, uint64_t);

void FUN_142271800(uint64_t argument1,uint64_t argument2,int64_t argument3)
{
  if (argument3 == -1) {
    argument3 = FUN_142110020((uint64_t)(argument2));
  }
  FUN_1422716b0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_142271800

// @f4 0x142271840
namespace f4m_142271840 {
extern float DAT_142edf9e8;
extern float DAT_142c5b754;

struct Value_142271840
{
    uint8_t unk00[0x46];
    uint16_t field46;   
    uint8_t unk48[0x4a - 0x48];
    uint16_t flags4a;   
};

void FUN_142271840(Value_142271840* value, float amount)
{
    if (DAT_142edf9e8 > amount)
    {
        amount = amount * DAT_142c5b754;
        value->flags4a |= 8;
        value->field46 = (uint16_t)(int64_t)amount;
    }
    else
    {
        value->flags4a |= 8;
        value->field46 = 0xffff;
    }
}
}   // namespace f4m_142271840

// @f4 0x142271880
namespace f4m_142271880 {
// src: PC_PDB_2019 0x142271880
void FUN_142271880(void* self, unsigned int value) {
    unsigned short out = 0xffff;
    if (value <= 0x10000) out = (unsigned short)value;
    *(unsigned short*)((char*)self + 0x4a) |= 8;
    *(unsigned short*)((char*)self + 0x46) = out;
}
}   // namespace f4m_142271880

// @f4 0x1422718a0
namespace f4m_1422718a0 {
void FUN_14210ecb0(void* ptr);

struct RefCounted_1422718a0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;   
};

struct Object_1422718a0
{
    uint8_t unk00[0x30];
    RefCounted_1422718a0* ref;   
    uint8_t unk38[0x12];
    uint16_t flags;              
};

void FUN_1422718a0(Object_1422718a0* self, RefCounted_1422718a0* ref)
{
    if (ref != nullptr)
        ++ref->refCount;

    if (self->ref != nullptr)
        FUN_14210ecb0(self->ref);

    uint16_t* flags = &self->flags;
    self->ref = ref;
    *flags |= 0x200;
}
}   // namespace f4m_1422718a0

// @f4 0x1422718f0
namespace f4m_1422718f0 {
namespace Scaleform
{
    // Out-of-line reference release shared by the virtual ref-counted classes.
    class RefCountVImpl
    {
    public:
        void FUN_14210ec90();
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;

        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->FUN_14210ec90();
            pObject = p;
            return *this;
        }
    };

    struct StringDH
    {
        void* pData;
        void* pHeap;
    };

namespace Render
{
namespace Text
{
    class Allocator;
    class HTMLImageTagDesc;

    class FontHandle : public RefCountVImpl
    {
    };

    class TextFormat
    {
    public:
        Allocator* pAllocator;
        uint32_t RefCount;
        StringDH FontList;
        StringDH Url;
        Ptr<HTMLImageTagDesc> pImageDesc;
        Ptr<FontHandle> pFontHandle;
        uint32_t ColorV;
        int16_t LetterSpacing;
        uint16_t FontSize;
        uint8_t FormatFlags;
        uint16_t PresentMask;

        bool IsFontHandleSet() const { return (PresentMask >> 11) & 1; }
        bool IsItalic() const { return (FormatFlags >> 1) & 1; }
        void ClearFontHandle()
        {
            pFontHandle = 0;
            PresentMask &= ~0x800;
        }

        void SetItalic(bool italic);
    };

    // Sets the italic flag; a cached font handle that no longer fits the style is dropped.
    // src: PC_PDB_2019 0x1422718f0
    void TextFormat::SetItalic(bool italic)
    {
        if (IsFontHandleSet() && IsItalic() != italic)
            ClearFontHandle();
        if (italic)
            FormatFlags |= 2;
        else
            FormatFlags &= ~2;
        PresentMask |= 0x20;
    }
}
}
}
}   // namespace f4m_1422718f0

// @f4 0x142271970
namespace f4m_142271970 {
struct Object_142271970
{
    uint8_t unk00[0x48];
    uint8_t flags48;     
    uint8_t unk49;
    uint16_t flags4a;    
};

void FUN_142271970(Object_142271970* object, bool enabled)
{
    if (enabled)
        object->flags48 |= 8;
    else
        object->flags48 &= 0xf7;

    object->flags4a |= 0x80;
}
}   // namespace f4m_142271970

// @f4 0x142271990
namespace f4m_142271990 {
struct FlagsObject_142271990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint16_t unk1a;
    uint16_t value;     
    uint16_t unk1e;
    uint16_t unk20;
    uint16_t flags;     
};

void FUN_142271990(FlagsObject_142271990* object, uint16_t value)
{
    object->flags |= 8;
    object->value = value;
}
}   // namespace f4m_142271990

// @f4 0x1422719a0
namespace f4m_1422719a0 {
// src: REASONED 0x1422719a0 - paragraph-format setter: it stores one of the numeric format
// fields and sets its dirty bit in the flag word, exactly like its neighbours.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class ParagraphFormat
{
public:
    void FUN_1422719a0(unsigned short value);

private:
    unsigned __int64 m_unknown0[2];
    void* m_tabStops;
    unsigned int m_unknown18;
    unsigned short m_value1;
    unsigned short m_value2;
    unsigned short m_value3;
    unsigned short m_flags;
};

void ParagraphFormat::FUN_1422719a0(unsigned short value)
{
    m_flags |= 0x10;
    m_value2 = value;
}
}
}
}
}   // namespace f4m_1422719a0

// @f4 0x1422719b0
namespace f4m_1422719b0 {
struct Object_1422719b0
{
    uint8_t unk00[0x44];   
    uint16_t value;        
    uint8_t unk46[0x04];   
    uint16_t flags;        
};

void FUN_1422719b0(Object_1422719b0* object, uint16_t value)
{
    object->flags |= 2;
    object->value = value;
}
}   // namespace f4m_1422719b0

// @f4 0x1422719c0
namespace f4m_1422719c0 {
struct FlagsObject_1422719c0
{
    uint8_t unk00[0x20];
    uint16_t value;     
    uint16_t flags;     
};

void FUN_1422719c0(FlagsObject_1422719c0* object, uint16_t value)
{
    object->flags |= 0x20;
    object->value = value;
}
}   // namespace f4m_1422719c0

// @f4 0x1422719d0
namespace f4m_1422719d0 {
namespace Scaleform
{
	typedef size_t UPInt;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order; MSVC places the two Alloc overloads in reverse order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

	extern MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

	namespace Render
	{
		namespace Text
		{
			class Allocator;

			class ParagraphFormat
			{
			public:
				enum
				{
					PresentMask_TabStops = 0x40
				};

				void SetTabStops(unsigned num, ...);

				void FreeTabStops()
				{
					DAT_146577eb0->Free(pTabStops);
					pTabStops = 0;
				}
				void AllocTabStops(unsigned num)
				{
					FreeTabStops();
					pTabStops = (unsigned*)DAT_146577eb0->Alloc((num + 1) * sizeof(unsigned));
					pTabStops[0] = num;
				}
				void ClearTabStops()
				{
					FreeTabStops();
					PresentMask &= ~PresentMask_TabStops;
				}

				Allocator* pAllocator;
				unsigned RefCount;
				unsigned* pTabStops;
				unsigned short BlockIndent;
				short Indent;
				short Leading;
				unsigned short LeftMargin;
				unsigned short RightMargin;
				unsigned short PresentMask;
			};

			// src: PC_PDB_2019 0x1422719d0 (Scaleform 4 Text_Core.cpp)
			void ParagraphFormat::SetTabStops(unsigned num, ...)
			{
				if (num > 0)
				{
					if (!pTabStops || pTabStops[0] != num)
					{
						FreeTabStops();
						AllocTabStops(num);
					}
					va_list vl;
					va_start(vl, num);
					for (unsigned i = 0; i < num; ++i)
					{
						unsigned v = va_arg(vl, unsigned);
						pTabStops[i + 1] = v;
					}
					va_end(vl);
					PresentMask |= PresentMask_TabStops;
				}
				else
					ClearTabStops();
			}
		}
	}
}
}   // namespace f4m_1422719d0

// @f4 0x142271ad0
namespace f4m_142271ad0 {
struct MemoryManager_142276d00;

struct HandleObject_142271ad0
{
    uint64_t unk00;
    uint64_t unk08;
    void* handle;              
    uint64_t unk18;
    uint16_t unk20;
    uint16_t flags;            
};

class HandleManager_142271ad0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* handle);
};

extern MemoryManager_142276d00* DAT_146577eb0;

void FUN_14226f650(HandleObject_142271ad0* object, void* arg);

void FUN_142271ad0(HandleObject_142271ad0* object, uint32_t* count)
{
    if (count != 0 && *count > 0)
    {
        FUN_14226f650(object, count);
        object->flags |= 0x40;
        return;
    }

    (*reinterpret_cast<HandleManager_142271ad0**>(&DAT_146577eb0))->unk60(object->handle);
    object->handle = 0;
    object->flags &= 0xffbf;
}
}   // namespace f4m_142271ad0

// @f4 0x142271b20
namespace f4m_142271b20 {
void FUN_142271b20(int64_t argument1,uint32_t argument2,uint32_t argument3)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x10);
  if ((value1 != (uint32_t *)0x0) && (argument2 < *value1)) {
    value1[argument2 + 1] = argument3;
  }
  return;
}
}   // namespace f4m_142271b20

// @f4 0x142271b40
namespace f4m_142271b40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TextFormat
{
    uint8_t unknown000[0x48];
    uint8_t flags;
    uint16_t unknown04a;
};

void FUN_142271b40(TextFormat* object, bool underline)
{
    if (underline)
    {
        object->flags |= 4;
        object->unknown04a |= 0x40;
    }
    else
    {
        object->flags &= 0xfb;
        object->unknown04a |= 0x40;
    }
}
}   // namespace f4m_142271b40

// @f4 0x142271b60
namespace f4m_142271b60 {
extern void FUN_142123730(uint64_t);

void FUN_142271b60(int64_t argument1)
{
  FUN_142123730((uint64_t)(argument1 + 0x20));
  *(uint16_t *)(argument1 + 0x4a) = *(uint16_t *)(argument1 + 0x4a) | 0x100;
  return;
}
}   // namespace f4m_142271b60

// @f4 0x142271b90
namespace f4m_142271b90 {
extern void FUN_142124140(uint64_t, uint64_t, uint64_t);
extern void FUN_142124670(uint64_t);

void FUN_142271b90(int64_t argument1,int64_t argument2,int64_t argument3)
{
  if (argument3 == -1) {
    argument3 = -1;
    do {
      argument3 = argument3 + 1;
    } while (*(char *)(argument2 + argument3) != '\0');
  }
  FUN_142124670((uint64_t)(argument1 + 0x20));
  FUN_142124140((uint64_t)(argument1 + 0x20), (uint64_t)(argument2), (uint64_t)(argument3));
  *(uint16_t *)(argument1 + 0x4a) = *(uint16_t *)(argument1 + 0x4a) | 0x100;
  return;
}
}   // namespace f4m_142271b90

// @f4 0x142271c00
namespace f4m_142271c00 {
extern uint64_t FUN_142110020(uint64_t);
extern void FUN_142124240(uint64_t, uint64_t, uint64_t);
extern void FUN_142124670(uint64_t);

void FUN_142271c00(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  if (argument3 == -1) {
    argument3 = FUN_142110020((uint64_t)(argument2));
  }
  FUN_142124670((uint64_t)(argument1 + 0x20));
  FUN_142124240((uint64_t)(argument1 + 0x20), (uint64_t)(argument2), (uint64_t)(argument3));
  *(uint16_t *)(argument1 + 0x4a) = *(uint16_t *)(argument1 + 0x4a) | 0x100;
  return;
}
}   // namespace f4m_142271c00

// @f4 0x142271c70
namespace f4m_142271c70 {
bool FUN_142271c70(int64_t argument1,uint32_t *argument2)
{
  uint32_t *value1;
  int value2;

  value1 = *(uint32_t **)(argument1 + 0x10);
  if (value1 == argument2) {
    return true;
  }
  if ((value1 != (uint32_t *)0x0) && (argument2 != (uint32_t *)0x0)) {
    if (*value1 == *argument2) {
      value2 = memcmp((const void *)(value1 + 1), (const void *)(argument2 + 1), (size_t)(((uint64_t)*value1) << 2));
      return value2 == 0;
    }
  }
  return false;
}
}   // namespace f4m_142271c70

// @f4 0x142271cc0
namespace f4m_142271cc0 {
// src: PC_PDB_2019 0x142271cc0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members, constructor, IsEmpty, IsEndOfChain, GetCachedHash, Clear)
    template <class T, class Hashing>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const HashsetCachedEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void Clear() { NextInChain = -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, ConstIterator, Iterator, Begin, End)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        typedef HashSetBase<T, Hasher, AltHasher, Allocation, EntryType> OwnType;

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) const { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }

        struct ConstIterator
        {
            ConstIterator(const OwnType* owner, __int64 index) : pHash(owner), Index(index) {}

            // step to the next entry that is in use
            void operator++()
            {
                if (Index <= static_cast<__int64>(pHash->pTable->SizeMask))
                {
                    Index++;
                    while (static_cast<unsigned __int64>(Index) <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > static_cast<__int64>(pHash->pTable->SizeMask);
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const OwnType* pHash;
            __int64 Index;
        };

        struct Iterator : public ConstIterator
        {
            Iterator(const OwnType* owner, __int64 index) : ConstIterator(owner, index) {}

            T& operator*() const { return const_cast<OwnType*>(this->pHash)->E(this->Index).Value; }

            void Remove() { RemoveAlt(operator*()); }

            template <class Arg>
            void RemoveAlt(const Arg& key)
            {
                OwnType* owner = const_cast<OwnType*>(this->pHash);
                const unsigned __int64 hashValue = AltHasher()(key);
                __int64 index = hashValue & owner->pTable->SizeMask;

                EntryType* entry = &owner->E(index);

                // nothing to do for an empty slot or one taken by another chain
                if (entry->IsEmpty() || entry->GetCachedHash(owner->pTable->SizeMask) != static_cast<unsigned __int64>(index))
                {
                    return;
                }

                const __int64 homeIndex = index;
                __int64 before = -1;

                while (entry->GetCachedHash(owner->pTable->SizeMask) != static_cast<unsigned __int64>(homeIndex) || !(entry->Value == key))
                {
                    before = index;
                    index = entry->NextInChain;
                    if (index == -1)
                    {
                        return;
                    }
                    entry = &owner->E(index);
                }

                if (index == this->Index)
                {
                    if (homeIndex == index)
                    {
                        // the chain's head goes: its follower moves up into the head slot
                        if (!entry->IsEndOfChain())
                        {
                            EntryType* follower = &owner->E(entry->NextInChain);
                            entry->Clear();
                            ::new (entry) EntryType(*follower);
                            entry = follower;
                            --this->Index;
                        }
                    }
                    else
                    {
                        owner->E(before).NextInChain = entry->NextInChain;
                    }

                    entry->Clear();
                    owner->pTable->EntryCount--;
                }
            }
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }

            // the first entry in use
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetLH : public HashSet<T, Hasher, AltHasher, AllocatorLH<T, Id>, EntryType>
    {
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (HashFunctor and its members)
            class TextFormat
            {
            public:
                struct HashFunctor
                {
                    static unsigned __int64 CalcHash(const TextFormat& data);
                    unsigned __int64 operator()(const TextFormat* data) const { return CalcHash(*data); }
                };
            };

            // src: PDB 1.10.155 (members, TextFormatVisitor and its slots, VisitTextFormatCache)
            class Allocator
            {
            public:
                struct TextFormatVisitor
                {
                    virtual ~TextFormatVisitor();
                    virtual bool Visit(const TextFormat& format) = 0;
                };

                void VisitTextFormatCache(TextFormatVisitor& visitor);

                uint8_t unknown000[0x10];
                HashSetLH<TextFormat*, TextFormat::HashFunctor, TextFormat::HashFunctor, 74,
                          HashsetCachedEntry<TextFormat*, TextFormat::HashFunctor> > TextFormatStorage;
            };

            void Allocator::VisitTextFormatCache(TextFormatVisitor& visitor)
            {
                typedef HashSetLH<TextFormat*, TextFormat::HashFunctor, TextFormat::HashFunctor, 74,
                                  HashsetCachedEntry<TextFormat*, TextFormat::HashFunctor> > StorageType;

                // every cached format the visitor turns down (and every empty one) leaves the cache
                for (StorageType::Iterator it = TextFormatStorage.Begin(); it != TextFormatStorage.End(); ++it)
                {
                    TextFormat*& format = *it;
                    if (!format || !visitor.Visit(*format))
                    {
                        it.Remove();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142271cc0

// @f4 0x142271e80
namespace f4m_142271e80 {
struct AllocInfo_142271e80 {
    uint32_t StatId;
};

struct MemoryHeap_142271e80 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(uintptr_t size, const AllocInfo_142271e80* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo_142271e80* info);
};

extern MemoryHeap_142271e80* DAT_146577eb0;
extern uint8_t FUN_142040390(uintptr_t v);
extern uintptr_t FUN_14226f100(void* p);


struct Entry_142271e80 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    void* Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        
        NextInChain = -2;
    }
};

struct TableType_142271e80 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_142271e80 {
    TableType_142271e80* pTable;

    __forceinline Entry_142271e80& E(uintptr_t index) {
        return *(((Entry_142271e80*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void FUN_14226f440(HashSetBase_142271e80* self);
extern void FUN_14226e1c0(HashSetBase_142271e80* self, void* pmemAddr, void* const& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x142271e80
void HashSetBase_142271e80::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        FUN_14226f440(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (FUN_142040390(newSize - 1) + 1);
    }

    HashSetBase_142271e80 newHash;
    newHash.pTable = 0;
    AllocInfo_142271e80 info;
    info.StatId = 0x4au;
    newHash.pTable = (TableType_142271e80*)DAT_146577eb0->AllocAutoHeap(pmemAddr, sizeof(TableType_142271e80) + sizeof(Entry_142271e80) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry_142271e80* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = FUN_14226f100(e->Value);
                FUN_14226e1c0(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_142271e80

// @f4 0x142271fc0
namespace f4m_142271fc0 {
struct AllocInfo_142271fc0 {
    uint32_t StatId;
};

struct MemoryHeap_142271fc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(uintptr_t size, const AllocInfo_142271fc0* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo_142271fc0* info);
};

extern MemoryHeap_142271fc0* DAT_146577eb0;
extern uint8_t FUN_142040390(uintptr_t v);
extern uintptr_t FUN_14226f220(void* p);


struct Entry_142271fc0 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    void* Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        
        NextInChain = -2;
    }
};

struct TableType_142271fc0 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_142271fc0 {
    TableType_142271fc0* pTable;

    __forceinline Entry_142271fc0& E(uintptr_t index) {
        return *(((Entry_142271fc0*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void FUN_14226f4a0(HashSetBase_142271fc0* self);
extern void FUN_14226e310(HashSetBase_142271fc0* self, void* pmemAddr, void* const& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x142271fc0
void HashSetBase_142271fc0::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        FUN_14226f4a0(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (FUN_142040390(newSize - 1) + 1);
    }

    HashSetBase_142271fc0 newHash;
    newHash.pTable = 0;
    AllocInfo_142271fc0 info;
    info.StatId = 0x4au;
    newHash.pTable = (TableType_142271fc0*)DAT_146577eb0->AllocAutoHeap(pmemAddr, sizeof(TableType_142271fc0) + sizeof(Entry_142271fc0) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry_142271fc0* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = FUN_14226f220(e->Value);
                FUN_14226e310(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_142271fc0
