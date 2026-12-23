// src/f4staging/f4blk_1420c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>

// @f4 0x1420c9010
namespace f4m_1420c9010 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MethodBodyInfo
{
public:
    class ExceptionInfo
    {
    public:
        unsigned long from;
        unsigned long to;
        unsigned long target;
        unsigned long exc_type_ind;
        unsigned long var_name_ind;
    };
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c9010
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1420c9010

// @f4 0x1420c90b0
namespace f4m_1420c90b0 {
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
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { namespace AS3 { struct Multiname { char data[0x30]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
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

	// src: PC_PDB_2019 0x1420c90b0
	template <>
	void ArrayDataBase<GFx::AS3::Multiname, AllocatorLH<GFx::AS3::Multiname, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::AS3::Multiname, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::AS3::Multiname*)Alloc::Realloc(Data, sizeof(GFx::AS3::Multiname) * capacity);
			else
				Data = (GFx::AS3::Multiname*)Alloc::Alloc(pheapAddr, sizeof(GFx::AS3::Multiname) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_1420c90b0

// @f4 0x1420c9150
namespace f4m_1420c9150 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c9150
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Value, AllocatorDH<Scaleform::GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::Value, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1420c9150

// @f4 0x1420c91f0
namespace f4m_1420c91f0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c91f0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Value, AllocatorGH<Scaleform::GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::Value, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1420c91f0

// @f4 0x1420c9290
namespace f4m_1420c9290 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c9290
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Value, AllocatorLH<Scaleform::GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Value, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1420c9290

// @f4 0x1420c9330
namespace f4m_1420c9330 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c9330
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Value, AllocatorLH<Scaleform::GFx::AS3::Value, 331>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Value, 331> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1420c9330

// @f4 0x1420c96a0
namespace f4m_1420c96a0 {
// src: PC_PDB_2019 0x1420c96a0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (Construct, a header template with out-of-line copies at 0x142051ae0 and 0x142051b00)
    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (members, Extra, KindType's kUndefined, default constructors)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                Value() : Flags(kUndefined) {}

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];
            };

            // src: PDB 1.10.155 (members)
            class VRFBase
            {
            public:
                unsigned short ReservedNum;
                Value* pRF;
            };

            // src: PDB 1.10.155 (base, members, Page and its members, PushSize, GetSize, NewPage, Reserve)
            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page
                {
                    // the saved sizes are kept as a stack of words after the page's values
                    void PushSize(unsigned short size)
                    {
                        reinterpret_cast<unsigned short*>(Values + PageSize)[CurrPos++] = size;
                    }

                    unsigned short CurrPos;
                    unsigned short PageSize;
                    unsigned short ReservedNum;
                    Value* pCurrent;
                    Page* pNext;
                    Page* pPrev;
                    Value Values[1];
                };

                void Reserve(unsigned short n);
                unsigned short GetSize() const
                {
                    return static_cast<unsigned short>(ReservedNum - (pRF - pCurrentPage->Values));
                }

            private:
                Page* NewPage(unsigned short pageSize);

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            void ValueRegisterFile::Reserve(unsigned short n)
            {
                unsigned short previousSize = 0;

                if (ReservedNum + n <= pCurrentPage->PageSize)
                {
                    // room left in this page: move the window forward
                    previousSize = GetSize();
                    pRF = pCurrentPage->Values + ReservedNum;
                    ReservedNum += n;
                }
                else
                {
                    // start a new page after the current one, saving the current state in it
                    Page* page = NewPage(n);
                    page->pNext = 0;
                    page->pPrev = pCurrentPage;
                    pCurrentPage->pNext = page;
                    pCurrentPage->ReservedNum = ReservedNum;
                    pCurrentPage->pCurrent = pRF;
                    pCurrentPage = page;
                    pRF = pCurrentPage->Values;
                    ReservedNum = n;
                }

                pCurrentPage->PushSize(previousSize);

                // the reserved registers start out undefined
                for (unsigned int i = 0; i < n; ++i)
                {
                    Construct<Value>(pRF + i);
                }
            }
        }
    }
}
}   // namespace f4m_1420c96a0

// @f4 0x1420c97b0
namespace f4m_1420c97b0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
    unsigned long Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct VU { uintptr_t first, second; } value;
};

class VSBase {
protected:
    Value* pCurrent;
    Value* pStack;
};

class ValueStack : public VSBase {
    struct Page {
        unsigned short ReservationNum, PageSize;
        Value* pFirst;
        Value* pCurrent;
        Page* pNext;
        Page* pPrev;
        Value Values[1];

        const Value* GetEnd() const { return Values + PageSize; }
    };
    Page* pCurrentPage;
    Page* pReserved;
    Page* NewPage(unsigned short n);
public:
    void Reserve(unsigned short n);
};

// src: PC_PDB_2019 0x1420c97b0
void ValueStack::Reserve(unsigned short n) {
    if (pCurrent + n < pCurrentPage->GetEnd()) {
        pStack = pCurrent + 1;
    } else {
        Page* page = NewPage(n);
        page->pNext = 0;
        page->pPrev = pCurrentPage;
        pCurrentPage->pNext = page;
        pCurrentPage->pCurrent = pCurrent;
        pCurrentPage = page;
        pStack = pCurrentPage->Values;
        pCurrent = pStack - 1;
    }
    // Q14: Count the reservation once, after selecting its page.
    ++pCurrentPage->ReservationNum;
}
}}}
}   // namespace f4m_1420c97b0

// @f4 0x1420c9840
namespace f4m_1420c9840 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_1420c9840(int64_t *argument1,uint64_t *argument2,char argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)*argument1;
  if (value1 != argument2) {
    if ((value1 != (uint64_t *)0x0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value1));
    }
    *argument1 = (int64_t)argument2;
  }
  if ((argument2 == (uint64_t *)0x0) || (argument3 == '\0')) {
    *(uint8_t *)(argument1 + 1) = 0;
  }
  else {
    *(uint8_t *)(argument1 + 1) = 1;
  }
  return;
}
}   // namespace f4m_1420c9840

// @f4 0x1420c98d0
namespace f4m_1420c98d0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_1420c98d0(int64_t *argument1,uint64_t *argument2,char argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)*argument1;
  if (value1 != argument2) {
    if ((value1 != (uint64_t *)0x0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value1));
    }
    *argument1 = (int64_t)argument2;
  }
  if ((argument2 == (uint64_t *)0x0) || (argument3 == '\0')) {
    *(uint8_t *)(argument1 + 1) = 0;
  }
  else {
    *(uint8_t *)(argument1 + 1) = 1;
  }
  return;
}
}   // namespace f4m_1420c98d0

// @f4 0x1420c9960
namespace f4m_1420c9960 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_1420c9960(int64_t *argument1,uint64_t *argument2,char argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)*argument1;
  if (value1 != argument2) {
    if ((value1 != (uint64_t *)0x0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value1));
    }
    *argument1 = (int64_t)argument2;
  }
  if ((argument2 == (uint64_t *)0x0) || (argument3 == '\0')) {
    *(uint8_t *)(argument1 + 1) = 0;
  }
  else {
    *(uint8_t *)(argument1 + 1) = 1;
  }
  return;
}
}   // namespace f4m_1420c9960

// @f4 0x1420c99f0
namespace f4m_1420c99f0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_142067a20(uint64_t);

void FUN_1420c99f0(int64_t *argument1,int64_t argument2,char argument3)
{
  int64_t value1;

  value1 = *argument1;
  if (value1 != argument2) {
    if ((value1 != 0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      FUN_142067a20((uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value1));
    }
    *argument1 = argument2;
  }
  if ((argument2 == 0) || (argument3 == '\0')) {
    *(uint8_t *)(argument1 + 1) = 0;
  }
  else {
    *(uint8_t *)(argument1 + 1) = 1;
  }
  return;
}
}   // namespace f4m_1420c99f0

// @f4 0x1420c9a70
namespace f4m_1420c9a70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;

void FUN_1420c9a70(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    void* value3 = apArg1->m0;
    if ((void*)apArg1->m0 != (void*)apArg2)
    {
        void* value2 = apArg1->m0;
        if (apArg1->m0 != 0 && apArg1->m8 != 0)
        {
            Object2* value = apArg1->m0;
            apArg1->m8 = 0;
            if (value->m0 != 0)
            {
                DAT_146577eb0->vf12(value->m0);
            }
            DAT_146577eb0->vf12(value);
            value2 = value;
        }
        apArg1->m0 = (Object2*)apArg2;
        value3 = value2;
    }
    if (apArg2 != 0 && apArg3 != 0)
    {
        apArg1->m8 = 1;
    }
    else
    {
        apArg1->m8 = 0;
    }
}
}   // namespace f4m_1420c9a70

// @f4 0x1420c9b00
namespace f4m_1420c9b00 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    virtual void vf0(int, unsigned char);
};


void FUN_1420c9b00(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->m0 != apArg2)
    {
        if (apArg1->m0 != 0)
        {
            if (apArg1->m8 != 0)
            {
                Object2* value = apArg1->m0;
                apArg1->m8 = 0;
                value->vf0(1, apArg3);
            }
        }
        apArg1->m0 = (Object2*)apArg2;
    }
    if (apArg2 != 0)
    {
        if (apArg3 != 0)
        {
            apArg1->m8 = 1;
            return;
        }
    }
    apArg1->m8 = 0;
}
}   // namespace f4m_1420c9b00

// @f4 0x1420c9b70
namespace f4m_1420c9b70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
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
    virtual void vf12(void*, unsigned char);
};

extern Object2* DAT_146577eb0;

void FUN_1420c9b70(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->m0 != apArg2)
    {
        if (apArg1->m0 != 0)
        {
            if (apArg1->m8 != 0)
            {
                void* value = apArg1->m0;
                apArg1->m8 = 0;
                DAT_146577eb0->vf12(value, apArg3);
            }
        }
        apArg1->m0 = apArg2;
    }
    if (apArg2 != 0)
    {
        if (apArg3 != 0)
        {
            apArg1->m8 = 1;
            return;
        }
    }
    apArg1->m8 = 0;
}
}   // namespace f4m_1420c9b70

// @f4 0x1420c9bf0
namespace f4m_1420c9bf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_14208f620(void*, void*, unsigned char);

void FUN_1420c9bf0(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    void* value3 = apArg1->m0;
    if ((void*)apArg1->m0 != (void*)apArg2)
    {
        void* value2 = apArg1->m0;
        if (apArg1->m0 != 0 && apArg1->m8 != 0)
        {
            Object2* value = apArg1->m0;
            apArg1->m8 = 0;
            FUN_14208f620(value->m8, value->m10, apArg3);
            DAT_146577eb0->vf12(value->m8);
            DAT_146577eb0->vf12(value);
            value2 = value;
        }
        apArg1->m0 = (Object2*)apArg2;
        value3 = value2;
    }
    if (apArg2 != 0 && apArg3 != 0)
    {
        apArg1->m8 = 1;
    }
    else
    {
        apArg1->m8 = 0;
    }
}
}   // namespace f4m_1420c9bf0

// @f4 0x1420c9c90
namespace f4m_1420c9c90 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_142085e10(void);

void FUN_1420c9c90(int64_t argument1,int64_t *argument2)
{
  FUN_142085e10();
  ((Callback2V)(*(uint64_t *)(*argument2 + 0x30)))((uint64_t)(argument2), (uint64_t)(0x20000));
  *(int64_t *)(argument1 + 0x28) = argument2[0xc];
  return;
}
}   // namespace f4m_1420c9c90

// @f4 0x1420c9d20
namespace f4m_1420c9d20 {
void FUN_1420cad90(void* array, void* owner, uint64_t newSize);

struct Item16_1420c9d20 {
    void* unk00;
    void* unk08;
};

struct ArrayOwner_1420c9d20 {
    Item16_1420c9d20* items;
    uint64_t size;
};

void FUN_1420c9d20(ArrayOwner_1420c9d20* owner, uint64_t newSize)
{
    uint64_t oldSize = owner->size;
    FUN_1420cad90(owner, owner, newSize);

    if (newSize > oldSize) {
        Item16_1420c9d20* item = &owner->items[oldSize];
        uint64_t remaining = newSize - oldSize;
        while (remaining != 0) {
            if (item != 0)
                item->unk00 = 0;
            ++item;
            --remaining;
        }
    }
}
}   // namespace f4m_1420c9d20

// @f4 0x1420c9da0
namespace f4m_1420c9da0 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cb580(Object* object, Object* other, uint64_t count);

void FUN_1420c9da0(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cb580(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420c9da0

// @f4 0x1420c9e00
namespace f4m_1420c9e00 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1420cb710(Object* object, Object* other, uint64_t count);

void FUN_1420c9e00(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1420cb710(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1420c9e00

// @f4 0x1420c9e70
namespace f4m_1420c9e70 {
struct RefCounted_1420c9e70
{
    uint8_t unk00[0x18];
    long refCount;              
};

struct Object_1420c9e70
{
    RefCounted_1420c9e70** data;   
    uint64_t size;                 
    uint64_t unk10;
    RefCounted_1420c9e70* fill;    
};

void FUN_1420cbd80(Object_1420c9e70* array, Object_1420c9e70* source, uint64_t count);

void FUN_1420c9e70(Object_1420c9e70* array, uint64_t count)
{
    uint64_t oldSize = array->size;
    FUN_1420cbd80(array, array, count);

    if (count > oldSize)
    {
        RefCounted_1420c9e70** slot = array->data + oldSize;
        uint64_t remaining = count - oldSize;
        while (remaining != 0)
        {
            if (slot != 0)
            {
                RefCounted_1420c9e70* fill = array->fill;
                *slot = fill;
                ++fill->refCount;
            }
            ++slot;
            --remaining;
        }
    }
}
}   // namespace f4m_1420c9e70

// @f4 0x1420c9ed0
namespace f4m_1420c9ed0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }

    template<class T, unsigned int N>
    class AllocatorDH;

    class ArrayDefaultPolicy;

    template<class T, class A, class P>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(const void* heap, unsigned __int64 newSize);
    };

    template<class T, class A, class P>
    class ArrayDataDH : public ArrayDataBase<T, A, P>
    {
    public:
        uint8_t pad18[0x18];
        const void* pHeap;
    };

    template<class D>
    class ArrayBase
    {
    public:
        D Data;
        void Resize(unsigned __int64 newSize);
    };
}

void FUN_1420cbf50(void* obj, const void* heap, unsigned __int64 newSize);

// src: PC_PDB_2019 0x1420c9ed0
void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::AS3::Value, Scaleform::AllocatorDH<Scaleform::GFx::AS3::Value, 2>, Scaleform::ArrayDefaultPolicy> >::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = *(unsigned __int64*)((uint8_t*)this + 8);
    FUN_1420cbf50(this, Data.pHeap, newSize);
    if (newSize > oldSize)
    {
        uint8_t* dest = *(uint8_t**)this + (oldSize << 5);
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                {
                    *(uint32_t*)dest = 0;
                    *(uint64_t*)(dest + 8) = 0;
                }
                dest += 0x20;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_1420c9ed0

// @f4 0x1420c9f50
namespace f4m_1420c9f50 {
// src: PC_PDB_2019 0x1420c9f50

namespace Scaleform {
template <typename T, int SID>
struct AllocatorGH_POD {};

struct ArrayDefaultPolicy {};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayDataBase {
    T* Data;
    uint64_t Size;
    uint64_t Capacity;

    void Reserve(const void* pheapAddr, uint64_t newCapacity);
};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(uint64_t newSize);
};
} // namespace Scaleform

void target_1420c9f50(Scaleform::ArrayData<uint8_t, Scaleform::AllocatorGH_POD<uint8_t, 2>, Scaleform::ArrayDefaultPolicy>* self, uint64_t newSize) {
    if (newSize < self->Size) {
        if (newSize < (self->Capacity >> 1)) {
            self->Reserve(self, newSize);
            self->Size = newSize;
            return;
        }
    } else if (newSize > self->Capacity) {
        self->Reserve(self, newSize + (newSize >> 2));
        self->Size = newSize;
        return;
    }
    self->Size = newSize;
}
}   // namespace f4m_1420c9f50
