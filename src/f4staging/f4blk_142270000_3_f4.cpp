// src/f4staging/f4blk_142270000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x142273250
namespace f4m_142273250 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef unsigned char UByte;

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

	template <class T, int SID> struct AllocatorGH_POD
	{
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	struct ArrayDefaultPolicy
	{
		UPInt Capacity;
	};

	template <class T, class Allocator, class SizePolicy> struct ArrayData
	{
		ArrayData() : Data(0), Size(0) { Policy.Capacity = 0; }
		~ArrayData()
		{
			if (Data)
				Allocator::Free(Data);
		}
		void Resize(UPInt newSize);

		T* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	template <class T, int SID = 2> class ArrayPOD
	{
	public:
		void Resize(UPInt newSize) { Data.Resize(newSize); }
		T* GetDataPtr() { return Data.Data; }

		ArrayData<T, AllocatorGH_POD<T, SID>, ArrayDefaultPolicy> Data;
	};

	template <class C> class Ptr
	{
	public:
		C* operator->() const { return pObject; }

		C* pObject;
	};

	namespace GFx
	{
		class LoadStates;

		class LoadQueueEntry
		{
		public:
			char pad00[0x25];
			bool Canceled;
		};

		class ASMovieRootBase
		{
		public:
			virtual void V00();
			virtual void V01();
			virtual void V02();
			virtual void V03();
			virtual void V04();
			virtual void V05();
			virtual void V06();
			virtual void V07();
			virtual void V08();
			virtual void V09();
			virtual void V10();
			virtual void V11();
			virtual void V12();
			virtual void V13();
			virtual void V14();
			virtual void V15();
			virtual void V16();
			virtual void V17();
			virtual void V18();
			virtual void V19();
			virtual void V20();
			virtual void V21();
			virtual void V22();
			virtual void V23();
			virtual void V24();
			virtual void V25();
			virtual void V26();
			virtual void V27();
			virtual void V28();
			virtual void V29();
			virtual void V30();
			virtual void V31();
			virtual void V32();
			virtual void V33();
			virtual void V34();
			virtual void V35();
			virtual void V36();
			virtual void V37();
			virtual void ProcessLoadBinary(LoadQueueEntry* pEntry, LoadStates* pls, const ArrayPOD<UByte>& data, UPInt fileLen,
				bool succeeded);
		};

		class MovieImpl
		{
		public:
			char pad00[0x18];
			Ptr<ASMovieRootBase> pASMovieRoot;
		};

		class LoadBinaryTask
		{
		public:
			bool GetData(ArrayPOD<UByte>* data, int& fileLen, bool& succeeded) const
			{
				if (Done != 1)
					return false;
				data->Resize(DataSize);
				memcpy(data->GetDataPtr(), pData, DataSize);
				fileLen = FileLen;
				succeeded = Succeeded;
				return true;
			}

			char pad00[0x30];
			UByte* pData;
			UPInt DataSize;
			char pad40[0x48 - 0x40];
			int FileLen;
			volatile unsigned Done;
			bool Succeeded;
		};

		class LoadQueueEntryMT
		{
		public:
			virtual ~LoadQueueEntryMT();
			virtual bool LoadFinished() = 0;

			LoadQueueEntryMT* pNext;
			LoadQueueEntryMT* pPrev;
			MovieImpl* pMovieImpl;
			LoadQueueEntry* pQueueEntry;
		};

		class LoadQueueEntryMT_LoadBinary : public LoadQueueEntryMT
		{
		public:
			virtual bool LoadFinished();

			Ptr<LoadBinaryTask> pTask;
			Ptr<LoadStates> pLoadStates;
		};

		// src: PC_PDB_2019 0x142273250 (Scaleform 4 GFx_PlayerTasks.cpp)
		bool LoadQueueEntryMT_LoadBinary::LoadFinished()
		{
			ArrayPOD<UByte> data;
			int fileLen;
			bool succeeded;
			bool btaskDone = pTask->GetData(&data, fileLen, succeeded);
			if (pQueueEntry->Canceled && btaskDone)
				return true;
			if (!btaskDone)
				return false;
			pMovieImpl->pASMovieRoot->ProcessLoadBinary(pQueueEntry, pLoadStates.pObject, data, fileLen, succeeded);
			return true;
		}
	}
}
}   // namespace f4m_142273250

// @f4 0x142273320
namespace f4m_142273320 {
// src: PC_PDB_2019 0x142273320
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerTasks.cpp line 170 (LoadQueueEntryMT_LoadVars::LoadFinished)
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerTasks.cpp line 139 (LoadVarsTask::GetData, inlined in the original)
// Layouts: GFx_PlayerTasks.h (LoadQueueEntryMT, LoadQueueEntryMT_LoadVars, LoadVarsTask), SF_RefCount.h (Ptr)
// Note: volatile is copied from the library's own declaration: Done (GFx/GFx_PlayerTasks.h:188)

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

namespace GFx {

class MemoryHeapStub
{
public:
    virtual void Reserved0() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void Reserved3() { }
    virtual void Reserved4() { }
    virtual void Reserved5() { }
    virtual void Reserved6() { }
    virtual void Reserved7() { }
    virtual void Reserved8() { }
    virtual void Reserved9() { }
    virtual void Reserved10() { }
    virtual void Reserved11() { }
    virtual void Free(void* p);
};

extern MemoryHeapStub* DAT_146577eb0;

struct DataDescStub
{
    UPInt Reserved0;
    long  RefCount;
};

class String
{
public:
    union
    {
        DataDescStub* pData;
        UPInt         HeapTypeBits;
    };
    String() { FUN_142122ec0(); }
    ~String()
    {
        DataDescStub* p = (DataDescStub*)(HeapTypeBits & ~UPInt(3));
        if (_InterlockedDecrement(&p->RefCount) == 0)
            DAT_146577eb0->Free(p);
        return;
    }
    void FUN_142122ec0();
    String& operator=(const String& o) { FUN_142123730(o); return *this; }
    void FUN_142123730(const String& o);
};

class LoadStates { };

class LoadVarsTask
{
public:
    char     Stub0[0x30];
    String   Data;
    int      FileLen;
    // Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerTasks.h:188 (LoadVarsTask::Done)
    volatile unsigned Done;
    bool     Succeeded;

    bool GetData(String* data, int* fileLen, bool* succeeded) const
    {
        if (Done != 1)
            return false;
        *data = Data;
        *fileLen = (int)FileLen;
        *succeeded = Succeeded;
        return true;
    }
};

class LoadQueueEntry
{
public:
    char Stub0[0x25];
    bool Canceled;
    uint8_t Stub1[0x2];
};

class MovieImpl;

class ASMovieRootBase
{
public:
    virtual void Reserved0() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void Reserved3() { }
    virtual void Reserved4() { }
    virtual void Reserved5() { }
    virtual void Reserved6() { }
    virtual void Reserved7() { }
    virtual void Reserved8() { }
    virtual void Reserved9() { }
    virtual void Reserved10() { }
    virtual void Reserved11() { }
    virtual void Reserved12() { }
    virtual void Reserved13() { }
    virtual void Reserved14() { }
    virtual void Reserved15() { }
    virtual void Reserved16() { }
    virtual void Reserved17() { }
    virtual void Reserved18() { }
    virtual void Reserved19() { }
    virtual void Reserved20() { }
    virtual void Reserved21() { }
    virtual void Reserved22() { }
    virtual void Reserved23() { }
    virtual void Reserved24() { }
    virtual void Reserved25() { }
    virtual void Reserved26() { }
    virtual void Reserved27() { }
    virtual void Reserved28() { }
    virtual void Reserved29() { }
    virtual void Reserved30() { }
    virtual void Reserved31() { }
    virtual void Reserved32() { }
    virtual void Reserved33() { }
    virtual void Reserved34() { }
    virtual void Reserved35() { }
    virtual void Reserved36() { }
    virtual void ProcessLoadVarsMT(LoadQueueEntry* pqueueEntry, LoadStates* pls, String& data, __int64 fileLen, char succeeded);
};

class MovieImpl
{
public:
    char Stub0[0x18];
    ASMovieRootBase* pASMovieRoot;
    char Stub1[0x8];
};

class LoadQueueEntryMT
{
public:
    virtual ~LoadQueueEntryMT() { }
    LoadQueueEntryMT* __restrict pPrev;
    LoadQueueEntryMT* pNext;
    MovieImpl*        pMovieImpl;
    LoadQueueEntry*   pQueueEntry;
};

class LoadQueueEntryMT_LoadVars : public LoadQueueEntryMT
{
    Ptr<LoadVarsTask> pTask;
    Ptr<LoadStates>   pLoadStates;

public:
    bool LoadFinished();
};

bool LoadQueueEntryMT_LoadVars::LoadFinished()
{
    String data;
    int32_t       fileLen;
    bool      succeeded;

    bool btaskDone = pTask->GetData(&data, &fileLen, &succeeded);
    if (pQueueEntry->Canceled && btaskDone != 0)
        return true;
    if (btaskDone == false)
        return false;
    pMovieImpl->pASMovieRoot->ProcessLoadVarsMT(pQueueEntry, pLoadStates.GetPtr(), data, (unsigned long long)fileLen, (char)succeeded);
    return true;
}

} // namespace GFx

} // namespace Scaleform
}   // namespace f4m_142273320

// @f4 0x142273740
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142273740 {
#define SF_NOVTABLE __declspec(novtable)

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
// Scaleform::GFx::Button vftables (primary, secondary base at +0x18)
extern const void* const DAT_142edfa80[];
extern const void* const DAT_142edfe30[];

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { DAT_146577eb0->Free(p); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
    };

    template <class T, class AllocatorType, class ArrayDataType>
    class ArrayBase
    {
    public:
        ArrayDataType Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<T, AllocatorLH<T, SID>, ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    namespace Render
    {
        class ContextImpl
        {
        public:
            class Entry
            {
            public:
                void Release()
                {
                    if (--RefCount == 0)
                        destroyHelper();
                }

            protected:
                void destroyHelper();

            public:
                void* pNext;
                UPInt RefCount;
            };
        };

        class TreeContainer : public ContextImpl::Entry
        {
        };

        template <class C>
        class Ptr
        {
        public:
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }

            C* pObject;
        };
    }

    namespace GFx
    {
        class DisplayObjectBase : public RefCountNTSImpl
        {
        };

        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();

            char pad08[0x18 - 0x08];
            // vfptr of the secondary base subobject at +0x18
            const void* const* SecondaryVfptr;
            char pad20[0xe0 - 0x20];
        };

        class SF_NOVTABLE Button : public InteractiveObject
        {
        public:
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const void* pRecord;
            };

            struct StateCharacters
            {
                Render::Ptr<Render::TreeContainer> RenderNode;
                ArrayLH<CharToRec> Characters;
            };

            virtual ~Button();

            StateCharacters States[4];
        };

        // src: PC_PDB_2019 0x142273740
        Button::~Button()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142edfa80;
            SecondaryVfptr = DAT_142edfe30;
        }
    }
}
}   // namespace f4m_142273740
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142273800
namespace f4m_142273800 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    template<class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ~ArrayDataBase();

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class Entry
            {
            public:
                void Release()
                {
                    if (--RefCount == 0)
                        destroyHelper();
                }

            protected:
                void destroyHelper();

                void* pNext;
                UPInt RefCount;
            };
        }

        class TreeContainer : public ContextImpl::Entry
        {
        };
    }

    namespace GFx
    {
        class Button
        {
        public:
            struct CharToRec;

            class StateCharacters
            {
            public:
                ~StateCharacters();

                Ptr<Render::TreeContainer> pRenNode;
                ArrayLH<CharToRec, 2>      Characters;
            };
        };

        // src: PC_PDB_2019 0x142273800
        Button::StateCharacters::~StateCharacters()
        {
        }
    }
}
}   // namespace f4m_142273800
