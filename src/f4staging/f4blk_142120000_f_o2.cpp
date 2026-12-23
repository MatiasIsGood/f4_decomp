// src/f4staging/f4blk_142120000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14212f200
namespace f4m_14212f200 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            unsigned short ReadU16();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian 16-bit value at the byte-aligned position.
// src: PC_PDB_2019 0x14212f200
unsigned short Scaleform::GFx::Stream::ReadU16()
{
    UnusedBits = 0;
    EnsureBufferSize(2);
    unsigned short val = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
    Pos += 2;
    return val;
}
}   // namespace f4m_14212f200

// @f4 0x14212f250
namespace f4m_14212f250 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            unsigned long ReadU32();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian 32-bit value at the byte-aligned position.
// src: PC_PDB_2019 0x14212f250
unsigned long Scaleform::GFx::Stream::ReadU32()
{
    UnusedBits = 0;
    EnsureBufferSize(4);
    UInt32 val = UInt32(pBuffer[Pos]) | (UInt32(pBuffer[Pos + 1]) << 8) | (UInt32(pBuffer[Pos + 2]) << 16) | (UInt32(pBuffer[Pos + 3]) << 24);
    Pos += 4;
    return val;
}
}   // namespace f4m_14212f250

// @f4 0x14212f360
namespace f4m_14212f360 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};


	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14212f360
	template <>
	void ArrayDataBase<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<unsigned long, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (unsigned long*)AllocatorGH<unsigned long, 2>::Realloc(Data, sizeof(unsigned long) * newCapacity);
			else
				Data = (unsigned long*)AllocatorGH<unsigned long, 2>::Alloc(pheapAddr, sizeof(unsigned long) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_14212f360

// @f4 0x14212f410
namespace f4m_14212f410 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14212f410
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_14212f410

// @f4 0x14212f490
namespace f4m_14212f490 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    void ResizeNoConstructImpl(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x14212f490
template <>
void ArrayDataBase<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
    ResizeNoConstructImpl(pheapAddr, newSize);
}
}   // namespace f4m_14212f490

// @f4 0x14212f5a0
namespace f4m_14212f5a0 {
extern uint16_t DAT_142eb5e00[];

uint32_t FUN_14212f5a0(wchar_t character)
{
    uint32_t kind = DAT_142eb5e00[character >> 8];
    if (kind == 0)
        return 0;
    if (kind == 1)
        return kind;
    uint32_t field = (character >> 4) & 0xf;
    uint32_t index = character & 0xf;
    uint32_t bits = DAT_142eb5e00[kind + field];
    return (bits & (1u << index)) != 0;
}
}   // namespace f4m_14212f5a0

// @f4 0x14212f5f0
namespace f4m_14212f5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void FUN_14212f5f0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m30 != 0)
    {
        FUN_14210ec90(apArg1->m30);
    }
    apArg1->m30 = apArg2;
}
}   // namespace f4m_14212f5f0

// @f4 0x14212f660
namespace f4m_14212f660 {
// src: PC_PDB_2019 0x14212f660
// Scaleform::GFx::ExporterInfoImpl::SetData

namespace Scaleform {

struct String {
    uint64_t Size;
    void operator=(const char* text);
};

struct ArrayDefaultPolicy {};

template <class T, int Growth>
struct AllocatorGH {};

template <class T, class Allocator, class Policy>
struct ArrayData {
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    void Resize(uint64_t count);
};

template <class T, int Growth, class Policy>
struct Array {
    ArrayData<T, AllocatorGH<T, Growth>, ArrayDefaultPolicy> Data;
};

struct AllocatorVTable {
    void* Reserved[12];
    void (*Deallocate)(void* instance, void* block);
};

struct AllocatorInstance {
    AllocatorVTable* VTable;
};

extern AllocatorInstance* DAT_146577eb0;

}  // namespace Scaleform

namespace Scaleform {
namespace GFx {
namespace FileTypeConstants {
enum FileFormatType : int {
    SWF = 0,
};
}

class ExporterInfoImpl {
public:
    void SetData(unsigned short version, FileTypeConstants::FileFormatType format,
                 const char* pname, const char* pprefix, unsigned int flags,
                 const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets);

private:
    FileTypeConstants::FileFormatType Format;
    uint64_t PrefixSize;
    uint64_t SWFNameSize;
    unsigned short Version;
    unsigned int Flags;
    String Prefix;
    String SWFName;
    Array<unsigned long, 2, ArrayDefaultPolicy> CodeOffsets;
};

void ExporterInfoImpl::SetData(unsigned short version, FileTypeConstants::FileFormatType format,
                               const char* pname, const char* pprefix, unsigned int flags,
                               const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets) {
    Version = version;
    Format = format;
    Prefix = pprefix ? pprefix : "";
    SWFName = pname ? pname : "";
    SWFNameSize = (SWFName.Size & ~3ull) + 12;
    PrefixSize = (Prefix.Size & ~3ull) + 12;
    Flags = flags;
    if (codeOffsets) {
        CodeOffsets.Data.Resize(codeOffsets->Data.Size);
        for (uint64_t i = 0; i < CodeOffsets.Data.Size; ++i)
            CodeOffsets.Data.Data[i] = codeOffsets->Data.Data[i];
    } else {
        if (CodeOffsets.Data.Size > 0) {
            if ((CodeOffsets.Data.Capacity & ~1ull) > 0) {
                void* block = CodeOffsets.Data.Data;
                if (block) {
                    AllocatorInstance* allocator = DAT_146577eb0;
                    allocator->VTable->Deallocate(allocator, block);
                    CodeOffsets.Data.Data = nullptr;
                }
                CodeOffsets.Data.Capacity = 0;
            }
        }
        CodeOffsets.Data.Size = 0;
    }
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14212f660

// @f4 0x14212f770
namespace f4m_14212f770 {
namespace Scaleform {

namespace Render {

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
};

template <class T>
struct Ptr
{
    Ptr& operator=(T* p) throw()
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    T* pObject;
};

class ImageSource : public ImageBase
{
public:
    char pad[8];
};

}

namespace GFx {

class ImageResource
{
public:
    class ImageDelegate : public Render::ImageBase
    {
    public:
        char pad08[0x20];
        Render::Ptr<Render::ImageBase> pOther;      // 0x28 in delegate (0x48 in resource)
    };

    void SetImageSource(Render::ImageSource* pimageSrc);

    char pad00[0x18];
    Render::ImageBase* pImage;          // 0x18
    ImageDelegate Delegate;             // 0x20
    char pad50[0x18];
};

// src: PC_PDB_2019 0x14212f770
void ImageResource::SetImageSource(Render::ImageSource* pimageSrc)
{
    if (pImage && pImage != &Delegate)
        pImage->Release();
    pImage = pimageSrc;
    Delegate.pOther = 0;
    if (pImage)
        pImage->AddRef();
}

}
}
}   // namespace f4m_14212f770

// @f4 0x14212f7d0
namespace f4m_14212f7d0 {
extern void FUN_14211d2f0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14211e120(uint64_t, uint64_t);
extern void FUN_1422f6ba0(uint64_t, uint64_t);

void FUN_14212f7d0(int64_t argument1,int64_t argument2,int64_t argument3)
{
  int value1;

  if (argument2 != 0) {
    if (argument3 == -1) {
      argument3 = -1;
      do {
        argument3 = argument3 + 1;
      } while (*(char *)(argument2 + argument3) != '\0');
    }
    value1 = (int)FUN_14211e120((uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    FUN_1422f6ba0((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)((int64_t)(value1 + 1)));
    FUN_14211d2f0((uint64_t)(**(uint64_t **)(argument1 + 8)), (uint64_t)(argument2), (uint64_t)(argument3));
    *(uint8_t *)(argument1 + 0x18) = *(uint8_t *)(argument1 + 0x18) | 1;
  }
  return;
}
}   // namespace f4m_14212f7d0

// @f4 0x14212f840
namespace f4m_14212f840 {
extern uint64_t FUN_142110020(uint64_t);
extern void FUN_142110030(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1422f6ba0(uint64_t, uint64_t);

void FUN_14212f840(int64_t argument1,int64_t argument2,int64_t argument3)
{
  if (argument2 != 0) {
    if (argument3 == -1) {
      argument3 = FUN_142110020((uint64_t)(argument2));
    }
    FUN_1422f6ba0((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(argument3 + 1));
    FUN_142110030((uint64_t)(**(uint64_t **)(argument1 + 8)), (uint64_t)(argument3 + 1), (uint64_t)(argument2), (uint64_t)(argument3));
    *(uint8_t *)(argument1 + 0x18) = *(uint8_t *)(argument1 + 0x18) | 1;
  }
  return;
}
}   // namespace f4m_14212f840

// @f4 0x14212f980
namespace f4m_14212f980 {
// Empty stub: returns immediately without touching any state.
void FUN_14212f980() {
}
}   // namespace f4m_14212f980

// @f4 0x14212f990
namespace f4m_14212f990 {
// Empty stub: returns immediately without touching any state.
void FUN_14212f990() {
}
}   // namespace f4m_14212f990

// @f4 0x14212f9a0
namespace f4m_14212f9a0 {
// src: PC_PDB_2019 0x14212f9a0

extern "C" char DAT_142eba5d0[];

namespace Scaleform {
namespace GFx {

class LoadProcess;
struct TagInfo;

class ExecuteTag {
public:
    void* vftable;
};

class SetBackgroundColorTag : public ExecuteTag {
public:
    char pad[8];

    SetBackgroundColorTag() {
        vftable = DAT_142eba5d0;
    }

    void Read(LoadProcess* p);
};

class DataAllocator {
    void* OverflowAlloc(size_t size);
public:
    void* pCurrent;
    size_t BytesLeft;

    void* Alloc(size_t size) {
        if (BytesLeft >= size) {
            void* p = pCurrent;
            pCurrent = (char*)pCurrent + size;
            BytesLeft -= size;
            return p;
        }
        return OverflowAlloc(size);
    }
};

namespace MovieDataDef {
    class LoadTaskData {
    public:
        char pad0[0x10];
        DataAllocator Allocator;
    };
}

class LoadProcess {
public:
    char pad0[0x38];
    MovieDataDef::LoadTaskData* pLoadData;

    template <class T>
    T* AllocTag() {
        T* p = (T*)pLoadData->Allocator.Alloc(sizeof(T));
        if (p) {
            new (p) T();
        }
        return p;
    }

    void AddExecuteTag(ExecuteTag* tag);
};

void GFx_SetBackgroundColorLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    SetBackgroundColorTag* pTag = p->AllocTag<SetBackgroundColorTag>();
    pTag->Read(p);
    p->AddExecuteTag(pTag);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14212f9a0

// @f4 0x14212fa10
namespace f4m_14212fa10 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual __int64 s10(int, int);
};

extern unsigned char g_142eba790[];
extern unsigned char g_142eba7e0[];
void FUN_14210ebf0(__int64);
void FUN_14210ec90(__int64);
__int64 FUN_1421341e0(__int64, __int64, __int64);
void FUN_142136380(__int64, __int64);
void FUN_1422fba80(__int64, __int64, int);
__int64 FUN_1422fc670(__int64, int);

void FUN_14212fa10(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1014;
    __int64 v1010;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1016;
    unsigned int v1017;
    __int64 v1018;
    unsigned int v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1024;
    __int64 v1025;
    __int64 v1023;
    __int64 v1026;
    __int64 v1028;
    __int64 v1027;
    unsigned int v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    __int64 v1036;
    __int64 v1035;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
    v1014 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)(v1004) + 56));
    if (v1005 != (__int64)0) {
        v1006 = (__int64)(v1005);
        FUN_14210ebf0((__int64)(v1006));
        v1007 = (__int64)(v1005 + (__int64)24);
        v1008 = (unsigned int)((int)2);
        v1009 = (__int64)FUN_1422fc670((__int64)(v1007), (int)((int)(v1008)));
        if (v1009 == (__int64)0) {
            v1011 = (__int64)(v1010 + (__int64)32);
            v1012 = (__int64)((__int64)g_142eba7e0);
            FUN_142136380((__int64)(v1011), (__int64)(v1012));
            v1013 = (__int64)(v1005);
            FUN_14210ec90((__int64)(v1013));
            return;
        }
        if ((int)*(int*)((char*)(v1014) + 8) > (int)0) {
            v1016 = (__int64)(*(__int64*)((char*)(v1010) + 56));
            v1017 = (unsigned int)((unsigned int)0);
            v1018 = (__int64)(*(__int64*)((char*)(v1016) + 56));
            v1020 = (unsigned int)(v1017 + (unsigned int)32);
            v1021 = (__int64)((vc0*)(v1018))->s10((int)((int)(v1020)), (int)((int)(v1017)));
            if (v1021 != (__int64)0) {
                v1022 = (__int64)(*(__int64*)((char*)(v1010) + 56));
                v1024 = (__int64)(*(int*)((char*)(v1014) + 8));
                v1025 = (__int64)(*(__int64*)((char*)(v1022) + 56));
                v1023 = (__int64)(v1021);
                v1026 = (__int64)FUN_1421341e0((__int64)(v1023), (__int64)(v1025), (__int64)(v1024));
                v1028 = (__int64)(v1026);
            } else {
                v1028 = (unsigned int)((unsigned int)0);
            }
            v1027 = (__int64)(*(__int64*)((char*)(v1010) + 1048));
            if (v1027 == (__int64)0) {
                v1027 = (__int64)(v1010 + (__int64)80);
            }
            v1029 = (unsigned int)(*(int*)((char*)(v1014) + 8));
            v1030 = (__int64)(*(__int64*)((char*)(v1028) + 16));
            FUN_1422fba80((__int64)(v1027), (__int64)(v1030), (int)((int)(v1029)));
            v1031 = (__int64)(v1028);
            FUN_14210ebf0((__int64)(v1031));
            v1032 = (__int64)(*(__int64*)((char*)(v1010) + 864));
            if (v1032 != (__int64)0) {
                if ((__int64)(v1028) & 1) { FUN_14210ec90((__int64)(v1032)); } else { FUN_14210ec90((__int64)(v1032)); }
            }
            v1033 = (__int64)(v1028);
            *(__int64*)((char*)(v1010) + 864) = (__int64)(v1028);
            FUN_14210ec90((__int64)(v1033));
        }
        v1034 = (__int64)(v1005);
        FUN_14210ec90((__int64)(v1034));
        return;
    }
    v1036 = (__int64)((__int64)g_142eba790);
    v1035 = (__int64)((__int64)(a0) + (__int64)32);
    FUN_142136380((__int64)(v1035), (__int64)(v1036));
    return;
}
}   // namespace f4m_14212fa10

// @f4 0x14212ff50
namespace f4m_14212ff50 {
// Scaleform GFx tag loader: only the members this function uses, at their real offsets.
namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef unsigned long  UInt32;

namespace Render {
class ImageSource;
namespace JPEG { class TablesHeader; }
}

namespace GFx {

enum TagType
{
    Tag_DefineBitsJpeg4 = 90
};

struct TagInfo
{
    TagType TagType;        // 00
    int     TagOffset;      // 04
    int     TagLength;      // 08
    int     TagDataOffset;  // 0C
};

class ResourceId
{
public:
    explicit ResourceId(unsigned id) : Id(id) { }
    ResourceId(const ResourceId& src) : Id(src.Id) { }

    unsigned Id;    // 00
};

template <class C>
class LogBase
{
public:
    virtual ~LogBase();

    void LogParse(const char* pfmt, ...) const;
    void LogError(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    void Align() { UnusedBits = 0; }
    void EnsureBufferSize(int size)
    {
        if ((int)(DataSize - Pos) < size)
            PopulateBuffer(size);
    }
    UInt16 ReadU16()
    {
        Align();
        EnsureBufferSize(2);
        UInt16 val = UInt16(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return val;
    }
    int Tell() const { return FilePos - DataSize + Pos; }

private:
    bool PopulateBuffer(int size);

public:
    uint64_t  uiUnknown08;      // meaning unknown
    uint64_t  uiUnknown10;      // meaning unknown
    uint64_t  uiUnknown18;      // meaning unknown
    uint64_t  uiUnknown20;      // meaning unknown
    UByte     CurrentByte;      // 28
    UByte     UnusedBits;       // 29
    uint64_t  uiUnknown30;      // meaning unknown (a string object)
    uint64_t  uiUnknown38;      // meaning unknown
    uint64_t  uiUnknown40;      // meaning unknown
    uint32_t  uiUnknown48;      // meaning unknown
    unsigned  Pos;              // 4C
    unsigned  DataSize;         // 50
    int       FilePos;          // 54
    uint64_t  uiUnknown58;      // meaning unknown
    UByte*    pBuffer;          // 60
    unsigned  BufferSize;       // 68
    UByte     BuiltinBuffer[512];   // 6C real built-in read buffer (the constructor sets BufferSize = 512)
    uint32_t  uiUnknown26C;     // meaning unknown
    uint64_t  uiUnknown270;     // meaning unknown
    uint64_t  uiUnknown278;     // meaning unknown
};


class MovieHeaderData
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown (a string)
    uint64_t uiUnknown58;   // meaning unknown (a string)
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
};

struct SWFProcessInfo
{
    Stream          Stream;         // 000
    MovieHeaderData Header;         // 280
    uint16_t        uiUnknown300;   // meaning unknown
    uint64_t        uiUnknown308;   // meaning unknown
};

class LoaderTask
{
public:
    virtual ~LoaderTask();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class MovieBindProcess;
class MovieDataDef
{
public:
    class LoadTaskData;
};
class TempBindData;
class ImportData;
class ResourceDataNode;
class FontDataUseNode;
class TimelineIODef;
class ExecuteTag;

template <class C>
class Ptr
{
public:
    C* pObject;
};

template <class T>
class Array
{
public:
    T*     Data;        // 00
    size_t Size;        // 08
    size_t Capacity;    // 10
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
    UInt16 ReadU16() { return GetStream()->ReadU16(); }
    UInt32 ReadU32();
    int Tell() { return GetStream()->Tell(); }
    void AddImageResource(ResourceId rid, Render::ImageSource* pimage);

    unsigned                    ParseFlags;             // 028
    Ptr<MovieBindProcess>       pBindProcess;           // 030
    Ptr<MovieDataDef::LoadTaskData> pLoadData;          // 038
    MovieDataDef*               pDataDef_Unsafe;        // 040
    uint64_t                    uiUnknown048;           // meaning unknown
    SWFProcessInfo              ProcessInfo;            // 050
    Ptr<Render::JPEG::TablesHeader> pJpegTables;            // 360
    unsigned                    LoadFlags;              // 368
    unsigned                    ImportIndex;            // 36C
    TempBindData*               pTempBindData;          // 370
    unsigned                    ImportDataCount;        // 378
    unsigned                    ResourceDataCount;      // 37C
    unsigned                    FontDataCount;          // 380
    ImportData*                 pImportDataLast;        // 388
    ImportData*                 pImportData;            // 390
    ResourceDataNode*           pResourceData;          // 398
    ResourceDataNode*           pResourceDataLast;      // 3A0
    FontDataUseNode*            pFontData;              // 3A8
    FontDataUseNode*            pFontDataLast;          // 3B0
    int                         LoadState;              // 3B8
    TimelineIODef*              pTimelineDef;           // 3C0
    Array<ExecuteTag*>          FrameTags[2];           // 3C8 real two-element array
    Array<ExecuteTag*>          InitActionTags;         // 3F8
    unsigned                    ASInitActionTagsNum;    // 410
    Stream*                     pAltStream;             // 418
};

// src: PC_PDB_2019 0x14212ff50
void GFx_DefineBitsJpeg3Loader(LoadProcess* p, const TagInfo& tagInfo)
{
    UInt16 characterId = p->ReadU16();
    UInt32 jpegSize = p->ReadU32();
    (void)jpegSize;

    if (tagInfo.TagType == Tag_DefineBitsJpeg4)
    {
        UInt16 deblocking = p->ReadU16();
        p->LogParse("  GFx_DefineBitsJpeg4Loader: charid = %d pos = %d deblocking = %d\n",
                    characterId, p->Tell(), deblocking);
    }
    else
    {
        p->LogParse("  GFx_DefineBitsJpeg3Loader: charid = %d pos = %d\n", characterId, p->Tell());
    }

    p->LogError("zlib or jpeglib are not linked - can't load jpeg+zipped image data!");
    p->AddImageResource(ResourceId(characterId), 0);
}

}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_14212ff50
