// src/f4staging/f4blk_142750000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x14275e1b0
namespace f4m_14275e1b0 {
void FUN_14274baa0();

int FUN_14275e1b0()
{
    FUN_14274baa0();
    return 1;
}
}   // namespace f4m_14275e1b0

// @f4 0x14275e1d0
namespace f4m_14275e1d0 {
uint64_t FUN_141b41ed0(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t FUN_14275e1d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    FUN_141b41ed0(value3 + (static_cast<uint64_t>(value2) * 8), arg2, value3, value2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 1);
    return 1;
}
}   // namespace f4m_14275e1d0

// @f4 0x14275e200
namespace f4m_14275e200 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }

    T* pObject;
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Stack: its state at 0x68, its id at 0x80)
    class Stack
    {
    public:
        char cData00[0x68];
        uint32_t uiState;            // 0x68
        char cData6C[0x80 - 0x6c];
        uint32_t uiStackID;          // 0x80
    };

    namespace Internal
    {
        class IFuncCallQuery;

        // src: PC_PDB_2019 (SuspendedStack, 16 bytes)
        struct SuspendedStack
        {
            BSTSmartPointer<Stack> pStack;                    // 0x00
            BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;   // 0x08
        };

        // src: reasoned (a B-tree set of stack IDs: 8 keys and 9 children per node)
        class StackIDSet
        {
        public:
            struct Node
            {
                uint32_t Keys[8];        // 0x00
                Node* Children[9];       // 0x20
                uint32_t uiCount;        // 0x68
            };

            bool Contains(uint32_t auiKey) const
            {
                for (const Node* pNode = pRoot; pNode; )
                {
                    const uint32_t uiCount = pNode->uiCount;
                    uint32_t uiLow = 0;
                    uint32_t uiHigh = uiCount;
                    while (uiLow < uiHigh)
                    {
                        const uint32_t uiMiddle = (uiLow + uiHigh) >> 1;
                        if (auiKey <= pNode->Keys[uiMiddle])
                            uiHigh = uiMiddle;
                        else
                            uiLow = uiMiddle + 1;
                    }
                    if (uiHigh < uiCount && pNode->Keys[uiHigh] == auiKey)
                        return true;
                    pNode = pNode->Children[uiHigh];
                }
                return false;
            }

            char cSetData[0x10];
            Node* pRoot;                 // 0x10
        };
        namespace
        {
            // Collects the suspended stacks that are in the set and still running (and marks them for removal).
            // src: PC_PDB_2019 (anonymous DeadlockedStacksCollectionFunctor)
            class DeadlockedStacksCollectionFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const SuspendedStack& akCurStack, bool& arbRemove);

                const StackIDSet* pWaiting;                                  // 0x00
                BSTArray<SuspendedStack, BSScrapArrayAllocator> Deadlocked;  // 0x08
            };

            // src: PC_PDB_2019 0x14275e200
            BSContainer::ForEachResult DeadlockedStacksCollectionFunctor::operator()(const SuspendedStack& akCurStack, bool& arbRemove)
            {
                const Stack* pStack = akCurStack.pStack.get();
                arbRemove = pStack && pWaiting->Contains(pStack->uiStackID) && pStack->uiState != 0;
                if (arbRemove)
                    Deadlocked.Add(akCurStack);
                return BSContainer::kContinue;
            }
        }
    }
}
}   // namespace f4m_14275e200

// @f4 0x14275e2d0
namespace f4m_14275e2d0 {
struct LoadedAsset
{
    uint32_t State() const
    {
        return ReadField(0x58);
    }

    uint32_t Id() const
    {
        return ReadField(0x80);
    }

private:
    uint32_t ReadField(size_t offset) const
    {
        const uint8_t* base = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<const uint32_t*>(base + offset);
    }
};

struct SourceStream;
struct AssetContext;
struct AssetIdTable;

struct AssetEvent
{
    uint32_t kind;
    LoadedAsset* asset;
    SourceStream* stream;
};

struct AssetVisitor
{
    AssetIdTable* visited;
    AssetContext* context;

    int FUN_14275e2d0(const AssetEvent& event);
};

void FUN_14024c670(AssetIdTable* table, const uint32_t& key, const uint32_t& value);
void FUN_1427053e0(LoadedAsset* asset, SourceStream* const& stream, AssetContext* context);

int AssetVisitor::FUN_14275e2d0(const AssetEvent& event)
{
    if (event.kind == 1 && event.asset->State() == 0)
    {
        const uint32_t id = event.asset->Id();
        FUN_14024c670(visited, id, id);
        FUN_1427053e0(event.asset, event.stream, context);
    }
    return 1;
}
}   // namespace f4m_14275e2d0

// @f4 0x14275e330
namespace f4m_14275e330 {
uint64_t FUN_14024c670(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1427053e0(uint64_t, uint64_t, uint64_t);

uint32_t FUN_14275e330(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x58);
    if (value2 != 0) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x80);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = value3;
    FUN_14024c670(value4, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_1427053e0(value8, arg2 + 0x8, value7);
    return 1;
}
}   // namespace f4m_14275e330

// @f4 0x14275e390
namespace f4m_14275e390 {
namespace BSContainer
{
enum ForEachResult
{
	kStop = 0,
	kContinue = 1
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
	T* pPtr;
};

namespace BSScript
{
class ErrorLogger;

class Stack
{
public:
	void DumpDebugInfo(ErrorLogger& arLogger) const; // src: PC_PDB_2019
};

// A B-tree of keys: every node holds up to eight sorted keys and one more child than keys.
// src: reasoned (the engine's BSTBTreePolicy, of which only the search is modelled here)
template <class Key>
class BSTBTree
{
public:
	struct Node
	{
		Key keys[8];
		Node* children[9];
		unsigned int uiCount;
	};

	struct NoOpFunctor
	{
		void operator()(const Key&) const {}
	};

	// Walks down from apNode: a binary search for the first key that is not below arKey, then either a hit
	// (the functor gets the stored key) or the child at that position.
	// src: PC_PDB_2019 (BSTBTreePolicy::Search<NoOpFunctor>; its kept copy for unsigned int keys is 0x14022a780)
	template <class Functor>
	static bool Search(const Node* apNode, const Key& arKey, Functor& arFunctor)
	{
		do
		{
			const unsigned int uiCount = apNode->uiCount;
			unsigned int uiLow = 0;
			unsigned int uiHigh = uiCount;
			while (uiLow < uiHigh)
			{
				const unsigned int uiMid = (uiLow + uiHigh) >> 1;
				if (arKey <= apNode->keys[uiMid])
				{
					uiHigh = uiMid;
				}
				else
				{
					uiLow = uiMid + 1;
				}
			}
			if (uiHigh < uiCount && apNode->keys[uiHigh] == arKey)
			{
				arFunctor(apNode->keys[uiHigh]);
				return true;
			}
			apNode = apNode->children[uiHigh];
		} while (apNode);
		return false;
	}

	char pad[0x10];
	Node* m_pRoot;

	// src: reasoned
	bool Contains(const Key& arKey) const
	{
		NoOpFunctor kFunctor;
		if (!m_pRoot)
		{
			return false;
		}
		return Search(m_pRoot, arKey, kFunctor);
	}
};

namespace Internal
{
namespace
{
// Dumps every stack that is not in the set of stacks already dumped.
class DumpRunningStacksFunctor
{
public:
	const BSTBTree<unsigned int>* pDumpedStacks; // src: reasoned
	ErrorLogger* pLogger;                        // src: reasoned

	BSContainer::ForEachResult operator()(
		unsigned int auiStackID,
		const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& akStack);
};

// src: PC_PDB_2019 0x14275e390
BSContainer::ForEachResult DumpRunningStacksFunctor::operator()(
	unsigned int auiStackID,
	const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& akStack)
{
	if (!pDumpedStacks->Contains(auiStackID))
	{
		akStack.pPtr->DumpDebugInfo(*pLogger);
	}
	return BSContainer::kContinue;
}
}
}
}
}   // namespace f4m_14275e390

// @f4 0x14275e440
namespace f4m_14275e440 {
uint64_t FUN_142794710(uint64_t, uint64_t);

uint32_t FUN_14275e440(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_142794710(value1, value2);
    return 1;
}
}   // namespace f4m_14275e440

// @f4 0x14275e470
namespace f4m_14275e470 {
struct Source_14275e470 {
    char pad00[8];
    void* target;  // 08
};
void FUN_142794710(void* target, void* value);

// Runs FUN_142794710 on the source's target at +8 (if any); answers 1.
uint32_t FUN_14275e470(void** value, Source_14275e470* source)
{
    void* target = source->target;
    if (target) {
        FUN_142794710(target, *value);
    }
    return 1;
}
}   // namespace f4m_14275e470

// @f4 0x14275e4a0
namespace f4m_14275e4a0 {
uint64_t FUN_142718290(uint64_t, uint64_t);

uint32_t FUN_14275e4a0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) + 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value2 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_142718290(value2, value3);
    return 1;
}
}   // namespace f4m_14275e4a0

// @f4 0x14275e4d0
namespace f4m_14275e4d0 {
uint64_t FUN_1426ec190(uint64_t, uint64_t);

uint32_t FUN_14275e4d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_1426ec190(value1, value2);
    return 1;
}
}   // namespace f4m_14275e4d0

// @f4 0x14275e500
namespace f4m_14275e500 {
uint64_t FUN_14271baf0(uint64_t, uint64_t);

uint32_t FUN_14275e500(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x14) + 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value2 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_14271baf0(value2, value3);
    return 1;
}
}   // namespace f4m_14275e500

// @f4 0x14275e530
namespace f4m_14275e530 {
uint64_t FUN_1426ec190(uint64_t, uint64_t);

uint32_t FUN_14275e530(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((value2 & 0xfffffffffffffffeULL) == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_1426ec190((value2 & 0xfffffffffffffffeULL), value3);
    return 1;
}
}   // namespace f4m_14275e530

// @f4 0x14275e560
namespace f4m_14275e560 {
struct Context_14275e560 {
    void* first;   // 00
    void* second;  // 08
};
void FUN_142704440(void* target, void* first, void* second);

// Runs FUN_142704440 on the target the third argument holds (if any); answers 1.
uint32_t FUN_14275e560(Context_14275e560* context, void* unused, void** target)
{
    void* object = *target;
    if (object) {
        FUN_142704440(object, context->first, context->second);
    }
    return 1;
}
}   // namespace f4m_14275e560

// @f4 0x14275e590
namespace f4m_14275e590 {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1  // src: reasoned name
    };
}

namespace BSScript
{
    class IVMSaveLoadInterface;

    class Object
    {
    public:
        void PreSave(IVMSaveLoadInterface& saveLoad) const;
    };

    namespace Internal
    {
        class AttachedScript
        {
        public:
            const Object* operator->() const
            {
                return reinterpret_cast<const Object*>(taggedObject & ~uintptr_t(1));
            }

            operator bool() const { return operator->() != nullptr; }

        private:
            uintptr_t taggedObject;  // src: reasoned name
        };
    }
}

template <class T>
class BSTSmallSharedArray
{
public:
    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        T InternalStorage;
    };
};

namespace BSScript
{
    namespace Internal
    {
        namespace
        {
            struct PreSaveFunctor
            {
                IVMSaveLoadInterface* saveLoad;  // src: reasoned name
                void* saveContext;               // src: reasoned name
                unsigned int scriptCount;        // src: reasoned name

                BSContainer::ForEachResult operator()(
                    unsigned __int64, const BSTSmallSharedArray<AttachedScript>& aList);
            };

            // src: PC_PDB_2019 0x14275e590
            BSContainer::ForEachResult PreSaveFunctor::operator()(
                unsigned __int64, const BSTSmallSharedArray<AttachedScript>& aList)
            {
                const AttachedScript* scripts =
                    aList.uiSize > 1 ? aList.pExternalStorage : &aList.InternalStorage;

                for (unsigned int index = 0; index < aList.uiSize; ++index)
                {
                    ++scriptCount;
                    const AttachedScript& script = scripts[index];
                    if (script)
                        script->PreSave(*saveLoad);
                }

                return BSContainer::kContinue;
            }
        }
    }
}
}   // namespace f4m_14275e590

// @f4 0x14275e600
namespace f4m_14275e600 {
uint64_t FUN_142795620(uint64_t, uint64_t);

uint32_t FUN_14275e600(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_142795620(value1, value2);
    return 1;
}
}   // namespace f4m_14275e600

// @f4 0x14275e630
namespace f4m_14275e630 {
// Step callback: advances the object (FUN_142795360 with the context's first value) and reports through `done`
// whether it has finished (its two counters at +0x14/+0x18 agree, or there is no object). Always returns 1.
// Real names unknown.

struct Object14275e630
{
    char unk00[0x14];
    uint32_t position;   // 14
    uint32_t end;        // 18
};

void FUN_142795360(Object14275e630* object, void* value);

struct Context14275e630
{
    void* value;   // 00
};

int32_t FUN_14275e630(Context14275e630* context, void* unused, Object14275e630** object, bool* done)
{
    if (*object) {
        FUN_142795360(*object, context->value);
        if (*object && (*object)->position - (*object)->end != 0) {
            *done = false;
            return 1;
        }
    }
    *done = true;
    return 1;
}
}   // namespace f4m_14275e630

// @f4 0x14275ebd0
namespace f4m_14275ebd0 {
// src: PDB name in the pack (BSScript/BSScriptInternalVirtualMachine.cpp)

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context
extern const char DAT_14307db30[];                  // format string for the error message

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    const char* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage
{
public:
    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };

    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    template <class T>
    __forceinline bool SaveData(T aData)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            StreamBuffer* pBuffer = pStreamBuffer;
            *(T*)pBuffer->pCurrent = aData;
            pBuffer->pCurrent += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* pStreamBuffer;    // 10
    bool bUseStreamBuffer;          // 18
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            delete pPtr;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long iRefCount;         // 08
        BSFixedString sName;    // 10
    };

    class Object
    {
    public:
        uint32_t uiFlags;                                // 00
        ObjectTypeInfo* GetTypeInfo() const { return spTypeInfo.pPtr; }

        BSTSmartPointer<ObjectTypeInfo> spTypeInfo;      // 08
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual const char* GetErrorMsgAsString() const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual const char* GetErrorMsgAsString() const;

            T kMessage;                       // 08
            mutable BSFixedString sCached;    // 10
        };

        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& arStorage, const BSFixedString& arString) const;
        };
    }
}

namespace BSScript
{
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual uint64_t GetSaveHandleForObject(const Object* apObject) const;
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void VirtualFunction12();
        virtual void VirtualFunction13();
        virtual void VirtualFunction14();
        virtual void VirtualFunction15();
        virtual void VirtualFunction16();
        virtual void VirtualFunction17();
        virtual void VirtualFunction18();
        virtual const Internal::WritableStringTable* GetWritableStringTable() const;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual void VirtualFunction08();
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void VirtualFunction12();
        virtual void VirtualFunction13();
        virtual void VirtualFunction14();
        virtual void VirtualFunction15();
        virtual void VirtualFunction16();
        virtual void VirtualFunction17();
        virtual void VirtualFunction18();
        virtual void VirtualFunction19();
        virtual void VirtualFunction20();
        virtual void VirtualFunction21();
        virtual void VirtualFunction22();
        virtual void VirtualFunction23();
        virtual void VirtualFunction24();
        virtual void VirtualFunction25();
        virtual void VirtualFunction26();
        virtual void VirtualFunction27();
        virtual void VirtualFunction28();
        virtual void VirtualFunction29();
        virtual void VirtualFunction30();
        virtual void VirtualFunction31();
        virtual void VirtualFunction32();
        virtual void VirtualFunction33();
        virtual void VirtualFunction34();
        virtual void VirtualFunction35();
        virtual void VirtualFunction36();
        virtual void VirtualFunction37();
        virtual void VirtualFunction38();
        virtual void VirtualFunction39();
        virtual void VirtualFunction40();
        virtual void VirtualFunction41();
        virtual void VirtualFunction42();
        virtual void VirtualFunction43();
        virtual void VirtualFunction44();
        virtual void VirtualFunction45();
        virtual void VirtualFunction46();
        virtual void VirtualFunction47();
        virtual void VirtualFunction48();
        virtual void VirtualFunction49();
        virtual void VirtualFunction50();
        virtual void VirtualFunction51();
        virtual void VirtualFunction52();
        virtual void VirtualFunction53();
        virtual void VirtualFunction54();
        virtual void VirtualFunction55();
        virtual void VirtualFunction56();
        virtual void VirtualFunction57();
        virtual void VirtualFunction58();
        virtual void VirtualFunction59();
        virtual void VirtualFunction60();
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;
    };

    namespace Internal
    {
        namespace
        {
            class WriteDetachedObjectTableFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObj) throw();

                BSStorage* pStorage;                    // 00
                IVMSaveLoadInterface* pSaveLoad;        // 08
                IVirtualMachine* pVM;                   // 10
                bool bSuccess;                          // 18
            };

            BSContainer::ForEachResult WriteDetachedObjectTableFunctor::operator()(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObj) throw()
            {
                BSFixedString sTypeName;
                uint64_t uiHandle = 0;
                if (akObj)
                {
                    uiHandle = pSaveLoad->GetSaveHandleForObject(akObj.pPtr);
                    ObjectTypeInfo* pTypeInfo = akObj->GetTypeInfo();
                    if (pTypeInfo)
                    {
                        BSTSmartPointer<ObjectTypeInfo> spTypeInfo(pTypeInfo);
                        sTypeName = spTypeInfo->sName;
                    }
                }

                bSuccess = bSuccess && pStorage->SaveData(uiHandle);
                bSuccess = bSuccess && pSaveLoad->GetWritableStringTable()->WriteString(*pStorage, sTypeName);
                if (!bSuccess)
                {
                    MemoryContextScope kScope(0x12);
                    char acBuffer[1024];
                    FormatTextBuffer(acBuffer, sizeof(acBuffer), DAT_14307db30, sTypeName.QString());
                    const IVirtualMachine* pLogger = pVM;
                    pLogger->PostCachedErrorToLogger(CachedErrorMessageImpl<char*>(acBuffer), ErrorLogger::kError);
                }
                return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
    }
}
}   // namespace f4m_14275ebd0

// @f4 0x14275edc0
namespace f4m_14275edc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2(void*, void*);
};

struct Object3
{
    void* m0; // +0x0
};

unsigned char FUN_1427956d0(void*, void*, void*);

unsigned int FUN_14275edc0(Object* apArg1, void* apArg2, Object3* apArg3)
{
    int value;
    int value2;
    if (apArg1->m18 != 0)
    {
        if ((apArg1->m8->vf2(apArg1->m0, apArg2)) != 0)
        {
            value = 0 + 1;
            goto L_3e;
        }
    }
    value = 0;
    L_3e: ;
    apArg1->m18 = value;
    value2 = 0 + 1;
    if ((uint8_t)value == 0 || (FUN_1427956d0(apArg3->m0, apArg1->m0, apArg1->m10)) == 0)
    {
        value2 = 0;
    }
    apArg1->m18 = value2;
    return ((uint8_t)value2 != 0);
}
}   // namespace f4m_14275edc0

// @f4 0x14275ee40
namespace f4m_14275ee40 {
struct DataRecord;
struct SaveStream;
struct SaveContext;

bool FUN_142730670(const DataRecord* record, SaveStream* stream, SaveContext* context);

enum VisitResult
{
    kStop,
    kContinue
};

struct RecordWriter
{
    SaveStream* stream;
    SaveContext* context;
    bool success;

    VisitResult FUN_14275ee40(const DataRecord* record);
};

VisitResult RecordWriter::FUN_14275ee40(const DataRecord* record)
{
    success = success && FUN_142730670(record, stream, context);
    return success ? kContinue : kStop;
}
}   // namespace f4m_14275ee40
