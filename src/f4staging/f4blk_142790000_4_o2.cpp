// src/f4staging/f4blk_142790000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <memory>
#include "BSTArray.h"

// @f4 0x1427940a0
namespace f4m_1427940a0 {
void FUN_142794100();

void FUN_1427940a0(void)
{
    FUN_142794100();
    return;
}
}   // namespace f4m_1427940a0

// @f4 0x1427940b0
namespace f4m_1427940b0 {
uint64_t FUN_142794100();

uint32_t FUN_1427940b0(uint64_t arg1, uint64_t arg2)
{
    FUN_142794100();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value2;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg2 + 0x8);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(static_cast<uint32_t>(value4));
    const uint16_t value6 = *reinterpret_cast<const uint16_t*>(arg2 + 0xa);
    *reinterpret_cast<uint16_t*>(arg1 + 0xa) = static_cast<uint16_t>(static_cast<uint32_t>(value6));
    *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = 0;
    return 0;
}
}   // namespace f4m_1427940b0

// @f4 0x142794100
namespace f4m_142794100 {
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" void FUN_141b0f450(void* cbuffer, unsigned int* fence);
extern "C" void FUN_141b0f2e0(void* cbuffer, void* memory, bool zero);

class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

namespace BSScript {

struct TypeInfo
{
    uint64_t rawType;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

namespace Internal {

class VDescTable
{
public:
    void RemoveTable();

    BSTTuple<BSFixedString, TypeInfo>* pEntries;    // 0x00
    unsigned short usParamCount;                    // 0x08
    unsigned short usTotalEntries;                  // 0x0a
};

// src: PC_PDB_2019 0x142794100
void VDescTable::RemoveTable()
{
    if (pEntries)
    {
        char* block = (char*)pEntries - 8;
        int count = *(int*)block;
        BSTTuple<BSFixedString, TypeInfo>* slot = pEntries + count;
        while (--count >= 0)
        {
            --slot;
            slot->first.~BSFixedString();
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, block, false);
        pEntries = 0;
    }
}

}}
}   // namespace f4m_142794100

// @f4 0x142794390
namespace f4m_142794390 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
void* FUN_141b0e470(MemoryManager* manager);
void FUN_141b14580(void* heap, void* block);

// Frees the held block into the current heap (FUN_141b0e470) of the engine heap manager.
void FUN_142794390(void** holder)
{
    if (*holder) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), *holder);
    }
}
}   // namespace f4m_142794390

// @f4 0x1427943f0
namespace f4m_1427943f0 {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_LOWER = 2
    };

    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeForceCase, unsigned int auiInitialValue);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;

    BSTTuple() : First(), Second() {}
};

namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() { MakeNone(); }

        void MakeNone()
        {
            uData.pComplexType = 0;
            uData.eType = kNone;
        }

        union
        {
            void* pComplexType;
            RawType eType;
        } uData;
    };

}

// Stand-ins for the function-local `static const BSTTuple<BSFixedString, TypeInfo> kEmpty;` in VDescTable::GetName
// (DAT_14671e6e8), its init guard (0x14671e6f8) and its atexit destructor stub (0x142c074e0): the shared symbol map
// has no names for them.
extern BSTTuple<BSFixedString, BSScript::TypeInfo> DAT_14671e6e8;
extern unsigned int DAT_14671e6f8;
extern "C" void DAT_142c074e0();

namespace BSScript
{

    namespace Internal
    {
        class VDescTable
        {
        public:
            const BSFixedString& GetName(unsigned int auiIndex) const
            {
                if (auiIndex < usTotalEntries)
                    return pEntries[auiIndex].First;
                else
                {
                    if (!(DAT_14671e6f8 & 1))
                    {
                        DAT_14671e6f8 |= 1;
                        ::new (static_cast<void*>(&DAT_14671e6e8)) BSTTuple<BSFixedString, TypeInfo>;
                        atexit(DAT_142c074e0);
                    }
                    return DAT_14671e6e8.First;
                }
            }

            BSTTuple<BSFixedString, TypeInfo>* pEntries;
            unsigned short usParamCount;
            unsigned short usTotalEntries;
        };

        class StackIndexMap
        {
        public:
            struct Slot
            {
                unsigned int uiIndex;
            };

            static const unsigned int uiEmptySlot = 0x1ffff;

            bool GetIndex(const VDescTable& arDescTable, const BSFixedString& arKey, unsigned int& aruiIndex) const;

            Slot* pkSlots;
            unsigned int uiSize;
        };

        // Builds on an earlier contributor's best_1 (2026-12-04, r12/r13 swap): a bool result variable fixes the registers.
        // src: PC_PDB_2019 0x1427943f0
        bool StackIndexMap::GetIndex(const VDescTable& arDescTable, const BSFixedString& arKey, unsigned int& aruiIndex) const
        {
            bool bResult = false;
            aruiIndex = 0;
            if (pkSlots)
            {
                unsigned int uiStart;
                unsigned int uiMask = uiSize - 1;
                unsigned int uiCRC;
                const char* pKey = arKey.QString();
                BSCRC32::GenerateCRC(uiCRC, pKey, BSCRC32::FORCE_CASE_LOWER, 0);
                uiStart = uiCRC & uiMask;
                uiCRC = uiStart;
                unsigned int uiSlotIdx = uiStart;
                unsigned int uiEntryIdx = pkSlots[uiStart].uiIndex;
                if (uiEntryIdx != uiEmptySlot)
                {
                    bool bFound;
                    do
                    {
                        bFound = (arDescTable.GetName(uiEntryIdx) == arKey);
                        if (bFound)
                        {
                            aruiIndex = uiEntryIdx;
                            break;
                        }
                        uiSlotIdx = (uiSlotIdx + 1) & uiMask;
                        uiEntryIdx = pkSlots[uiSlotIdx].uiIndex;
                    } while (uiEntryIdx != uiEmptySlot && uiSlotIdx != uiStart);
                    bResult = bFound;
                }
            }
            return bResult;
        }
    }
}
}   // namespace f4m_1427943f0

// @f4 0x142794560
namespace f4m_142794560 {
struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

// src: reasoned - vector deleting destructor of a 16-byte element type (count stored 8 bytes before the array).
struct PooledElement
{
	~PooledElement() { FUN_141b41e60(); }

	void FUN_141b41e60() throw();  // destructor body
	void* FUN_142794560(uint32_t a_flags);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

void* PooledElement::FUN_142794560(uint32_t a_flags)
{
	if (a_flags & 2) {
		int32_t* header = reinterpret_cast<int32_t*>(this) - 2;
		int32_t count = *header;
		PooledElement* element = this + count;
		while (--count >= 0)
			(--element)->~PooledElement();
		if (a_flags & 1)
			MemoryManager::GetSingleton().Deallocate(header, false);
		return header;
	}
	this->~PooledElement();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace f4m_142794560

// @f4 0x142794650
namespace f4m_142794650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142794650(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142794650

// @f4 0x1427946e0
namespace f4m_1427946e0 {
void* FUN_141b41fe0(void* name);
void FUN_141b10470(uint32_t* result, void* text, uint32_t mode, uint32_t seed);

// The hash of the name (FUN_141b10470, mode 2) masked to the table size.
uint32_t FUN_1427946e0(void* name, uint32_t mask)
{
    uint32_t hash;
    FUN_141b10470(&hash, FUN_141b41fe0(name), 2, 0);
    return hash & mask;
}
}   // namespace f4m_1427946e0

// @f4 0x142794870
namespace f4m_142794870 {
class BSFixedString;
extern "C" void FUN_141b41e60(BSFixedString*);
extern "C" void FUN_141b10d00(BSTArrayBase*);
extern "C" void FUN_141b10fc0(BSTArrayBase*);

// src: PC_PDB_2019, WriteQuery callees
class BSFixedString
{
public:
    BSFixedString();

    static const BSFixedString& QEmptyString();

private:
    const char* data;
};

// src: PC_PDB_2019, BSStorage layout
class BSIntrusiveRefCounted
{
public:
    long refCount;
};

// src: PC_PDB_2019, PrepareStreamBuffer signature and BSStorage layout
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };

    class StreamBuffer
    {
    public:
        unsigned char* begin; // src: reasoned name, stream buffer start
        unsigned char* end; // src: reasoned name, stream buffer limit
        unsigned char* cursor; // src: reasoned name, current write position

        void Write(uint64_t size, const void* bytes)
        {
            memcpy(cursor, bytes, size);
            cursor += size;
        }
    };
}

// src: PC_PDB_2019, WriteQuery parameter layout
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void StorageSlot1() = 0;
    virtual void StorageSlot2() = 0;
    virtual void StorageSlot3() = 0;
    virtual void StorageSlot4() = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* data) = 0; // src: reasoned name, writes raw bytes

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        return HasStreamBuffer() ? WriteBuffered(value) :
            Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

private:
    bool HasStreamBuffer() const
    {
        return UseStreamBuffer && upStreamBuffer;
    }

    template <class T>
    BSStorageDefs::ErrorCode WriteBuffered(const T& value)
    {
        BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
        if (error != BSStorageDefs::kSuccess)
            return error;

        upStreamBuffer->Write(sizeof(T), &value);
        return BSStorageDefs::kSuccess;
    }

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// src: reasoned name, initializes the scrap allocator's fields before the array base
class ScrapArrayStorage : public BSScrapArrayAllocator
{
protected:
    ScrapArrayStorage()
    {
        heap = 0;
        data = 0;
        capacity = 0;
    }
};

// src: PC_PDB_2019, WriteQuery and array callee layouts
template <class T>
class BSScrapArray : public ScrapArrayStorage, public BSTArrayBase
{
public:
    BSScrapArray() { FUN_141b10d00(this); }

    void Destroy()
    {
        T* element = static_cast<T*>(data);
        if (element)
        {
            if (size != 0)
            {
                size_t remaining = size;
                do
                {
                    element->Destroy();
                    ++element;
                }
                while (--remaining != 0);
            }

            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    uint32_t GetSize() const { return size; } // src: reasoned name, array element count
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

template <class T> class BSTSmartPointer;

namespace BSScript
{
    class IVMSaveLoadInterface;

    // src: PC_PDB_2019, WriteVariable and Cleanup
    class Variable
    {
    public:
        Variable() : type(), value() {}
        void Destroy() { Cleanup(); }

        bool WriteVariable(BSStorage& storage, const IVMSaveLoadInterface& saveLoadInterface) const;

    private:
        // src: reasoned name, the type can be represented by an enum or a type pointer
        union Type
        {
            Type() : objectType(0) { rawType = 0; }
            const void* objectType;
            uint32_t rawType;
        };

        void Cleanup();

        Type type;
        uint64_t value;
    };

    // src: reasoned name, script object type with an interned name
    class ObjectTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ObjectTypeInfo();
        BSFixedString name;
    };

    namespace Internal
    {
        // src: PC_PDB_2019, WriteString callee
        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& storage, const BSFixedString& text) const;
        };
    }

    // src: PC_PDB_2019, WriteQuery parameter layout
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void SaveLoadSlot1() = 0;
        virtual void SaveLoadSlot2() = 0;
        virtual void SaveLoadSlot3() = 0;
        virtual void SaveLoadSlot4() = 0;
        virtual void SaveLoadSlot5() = 0;
        virtual void SaveLoadSlot6() = 0;
        virtual void SaveLoadSlot7() = 0;
        virtual void SaveLoadSlot8() = 0;
        virtual void SaveLoadSlot9() = 0;
        virtual void SaveLoadSlot10() = 0;
        virtual void SaveLoadSlot11() = 0;
        virtual void SaveLoadSlot12() = 0;
        virtual void SaveLoadSlot13() = 0;
        virtual void SaveLoadSlot14() = 0;
        virtual void SaveLoadSlot15() = 0;
        virtual void SaveLoadSlot16() = 0;
        virtual void SaveLoadSlot17() = 0;
        virtual void SaveLoadSlot18() = 0;
        virtual const Internal::WritableStringTable& GetWritableStringTable() const = 0; // src: reasoned name, supplies the table used for writes
    };

    namespace Internal
    {
        // src: PC_PDB_2019, WriteQuery owner layout
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual ~IFuncCallQuery();
            bool WriteQuery(BSStorage& arkStorage, const IVMSaveLoadInterface& akSaveLoadInterface) const;

        private:
            enum CallType { kDefaultCall }; // src: reasoned name, serialized call kind

            virtual bool GetCallInfo(CallType& callType, BSTSmartPointer<ObjectTypeInfo>& objectType,
                                     BSFixedString& funcName, Variable& self,
                                     BSScrapArray<Variable>& args) const = 0; // src: reasoned name, outputs the call to serialize
        };
    }
}

// src: reasoned name, ownership through the pointee's reference count
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pointer(0) {}

    void Release()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    operator bool() const { return pointer != 0; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x142794870
bool BSScript::Internal::IFuncCallQuery::WriteQuery(
    BSStorage& arkStorage, const BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const
{
    CallType ecallType = kDefaultCall;
    BSTSmartPointer<ObjectTypeInfo> pobjType;
    BSFixedString sfuncName;
    Variable kself;
    BSScrapArray<Variable> kargs;
    const WritableStringTable& stringTable = akSaveLoadInterface.GetWritableStringTable();

    bool success = GetCallInfo(ecallType, pobjType, sfuncName, kself, kargs);
    success = success && arkStorage.Write(static_cast<uint8_t>(ecallType)) == BSStorageDefs::kSuccess;

    if (pobjType)
        success = success && stringTable.WriteString(arkStorage, pobjType->name);
    else
        success = success && stringTable.WriteString(arkStorage, BSFixedString::QEmptyString());

    success = success && stringTable.WriteString(arkStorage, sfuncName);
    success = success && kself.WriteVariable(arkStorage, akSaveLoadInterface);
    success = success && arkStorage.Write(kargs.GetSize()) == BSStorageDefs::kSuccess;

    for (uint32_t index = 0; index < kargs.GetSize() && success; ++index)
        success = kargs[index].WriteVariable(arkStorage, akSaveLoadInterface);

    // Q14: Release query temporaries explicitly in reverse construction order.
    kargs.Destroy();
    kself.Destroy();
    FUN_141b41e60(&sfuncName);
    pobjType.Release();
    return success;
}
}   // namespace f4m_142794870

// @f4 0x142794f50
namespace f4m_142794f50 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSScript::Variable>: a BSTArray<BSScript::Variable, BSScrapArrayAllocator>.
class BSScript_VariableScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_VariableScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_VariableScrapArray* BSScript_VariableScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSScript::Variable) */);
    return this;
}
}   // namespace f4m_142794f50

// @f4 0x142794fc0
namespace f4m_142794fc0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
class BSScript_VariableScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_VariableScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_VariableScrapBSTArray* BSScript_VariableScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSScript::Variable) */);
    return this;
}
}   // namespace f4m_142794fc0
