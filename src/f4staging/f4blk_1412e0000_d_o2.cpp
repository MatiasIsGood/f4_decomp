// src/f4staging/f4blk_1412e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <memory>

// @f4 0x1412ed080
namespace f4m_1412ed080 {
struct NativeThunk_1412ed080
{
    void* unk00;                     
    void* target;                    
};

void FUN_1412f44a0(void* target, void** args, bool flag);

bool FUN_1412ed080(NativeThunk_1412ed080* thunk, void* a2, void* a3, void* a4,
                   void* a5, void* a6, void* a7, void* a8, void* a9)
{
    bool result = false;
    void* args[9];
    args[0] = &result;
    args[1] = &a2;
    args[2] = &a3;
    args[3] = &a4;
    args[4] = &a5;
    args[5] = &a6;
    args[6] = &a7;
    args[7] = &a8;
    args[8] = a9;
    FUN_1412f44a0(&thunk->target, args, true);
    return result;
}
}   // namespace f4m_1412ed080

// @f4 0x1412ed110
namespace f4m_1412ed110 {
namespace BSScript
{
    struct IVMSaveLoadInterface { virtual void Slot00(); };
    struct IHandleReaderWriter { virtual void Slot00(); };
}

struct StreamBuffer_1412ed110
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t* writePtr;
};

struct BSStorage_1412ed110
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual int WriteBytes(uint64_t size, void* data);
    uint64_t unk08;
    StreamBuffer_1412ed110* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSStorage_1412ed110;
struct HitFilter_1412ed110
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

int FUN_140466520(BSStorage_1412ed110* st, uint64_t size);
bool FUN_1412ec9e0(const HitFilter_1412ed110* f, const BSScript::IHandleReaderWriter& rw, BSStorage_1412ed110& st);

struct HitFilterSet_1412ed110
{
    uint64_t unk00;
    HitFilter_1412ed110* filters;
    uint64_t unk10;
    uint32_t count;
    uint32_t unk1C;

    HitFilter_1412ed110* begin() const { HitFilter_1412ed110* r = 0; if (count) r = filters; return r; }
    HitFilter_1412ed110* end() const { HitFilter_1412ed110* r = 0; if (count) r = filters + count; return r; }
    bool FUN_1412ed110(const BSScript::IVMSaveLoadInterface& f, const BSScript::IHandleReaderWriter& rw, BSStorage_1412ed110& st) const;
};

bool HitFilterSet_1412ed110::FUN_1412ed110(const BSScript::IVMSaveLoadInterface& f, const BSScript::IHandleReaderWriter& rw, BSStorage_1412ed110& st) const
{
    uint32_t n = count;
    int err;
    if (st.UseStreamBuffer && st.upStreamBuffer) {
        err = FUN_140466520(&st, 4);
        if (err == 0) {
            StreamBuffer_1412ed110* b = st.upStreamBuffer;
            *b->writePtr = n;
            ++b->writePtr;
        }
    } else {
        err = st.WriteBytes(4, &n);
    }
    bool ok = (err == 0);
    if (ok) {
        HitFilter_1412ed110* it = begin();
        HitFilter_1412ed110* last = end();
        for (; it != last; ++it) {
            ok = FUN_1412ec9e0(it, rw, st);
            if (!ok) break;
        }
    }
    return ok;
}
}   // namespace f4m_1412ed110

// @f4 0x1412ed1f0
namespace f4m_1412ed1f0 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int FUN_140466520(Object* object, int count);

bool FUN_1412ed1f0(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = FUN_140466520(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_1412ed1f0

// @f4 0x1412ed650
namespace f4m_1412ed650 {
struct Item_1412ed650;

bool FUN_1412ec830(Item_1412ed650* item, void* first, void* second, void* third, bool flagA, bool flagB, bool flagC,
                   bool flagD, void* context);

// Tests each visited item with the captured settings; stops at the first one that passes.
struct ItemTest_1412ed650
{
    int FUN_1412ed650(Item_1412ed650* item, bool& passed);

    bool& anyPassed;
    void*& first;           // 0x08
    void*& second;          // 0x10
    void*& third;           // 0x18
    bool& flagA;            // 0x20
    bool& flagB;            // 0x28
    bool& flagC;            // 0x30
    bool& flagD;            // 0x38
    void* context;          // 0x40
};

// Returns 1 to keep visiting, 0 once an item passes.
int ItemTest_1412ed650::FUN_1412ed650(Item_1412ed650* item, bool& passed)
{
    bool result = FUN_1412ec830(item, first, second, third, flagA, flagB, flagC, flagD, context);
    anyPassed = result;
    passed = result;
    return !result;
}
}   // namespace f4m_1412ed650

// @f4 0x1412ed720
namespace f4m_1412ed720 {
extern "C" bool FUN_1412ec9e0(void* self, void* a, void* b);

struct FUN_1412ed720_Struct {
    uint8_t* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bool FUN_1412ed720(FUN_1412ed720_Struct* self, void* param)
{
    uint8_t result = (uint8_t)FUN_1412ec9e0(param, self->unk08, self->unk10);
    *self->unk00 = result;
    return *self->unk00 != 0;
}
}   // namespace f4m_1412ed720

// @f4 0x1412ed7d0
namespace f4m_1412ed7d0 {
class Resource
{
public:
    virtual ~Resource();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void* GetHandle();
};

class Source
{
public:
    virtual void* Destroy(uint32_t flags);

    long unk08;
};

class SourceObject : public Source
{
public:
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual Resource* GetResource();
};

struct SourcePointer
{
    SourceObject* object;

    void Release()
    {
        if (_InterlockedDecrement(&object->unk08) == 0)
            object->Destroy(1);
    }
};

struct Manager
{
    uint8_t unk00;
};

extern Manager* DAT_1458d3308;

inline SourceObject* GetSource(Manager* manager)
{
    return *reinterpret_cast<SourceObject**>(reinterpret_cast<char*>(manager) + 0xb0);
}

struct HandleHolder
{
    void* handle;
    uint32_t unk08;
    bool unk0C;

    HandleHolder* FUN_1412ed7d0();
};

HandleHolder* HandleHolder::FUN_1412ed7d0()
{
    unk0C = true;
    unk08 = 0;
    SourcePointer source;
    source.object = 0;
    SourceObject* current = GetSource(DAT_1458d3308);
    if (current)
    {
        source.object = current;
        _InterlockedIncrement(&current->unk08);
    }
    handle = source.object->GetResource()->GetHandle();
    source.Release();
    return this;
}
}   // namespace f4m_1412ed7d0

// @f4 0x1412ed870
namespace f4m_1412ed870 {
// GameScript::`anonymous namespace'::MagicEffectApplyFilter::PassesFilter
// src: PC_PDB_2019 0x1412ed870
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    char pad[0x1a];
    unsigned char cFormType; // +0x1a
};

class TESObjectREFR;
class EffectSetting;
namespace BSScript { struct IObjectHandlePolicy { virtual ~IObjectHandlePolicy(); }; }

struct ListLambda_1412ed870
{
    bool* pbFound;
    const EffectSetting** ppEffect;
};

bool FUN_1412ec5b0(const TESObjectREFR& aCaster, unsigned __int64 auiHandle, const BSScript::IObjectHandlePolicy& aHandlePolicy); // FormPassesFilter
bool FUN_1412ec3e0(const EffectSetting* apEffect, TESForm* apForm);                                                                  // SimpleFormPassesFilter
void FUN_1412f71e0(TESForm* apList, ListLambda_1412ed870& arFunctor);                                                                // BGSListForm::ForEachIDAndItemInList<...>

namespace GameScript { namespace {

class MagicEffectApplyFilter
{
public:
    unsigned __int64 uiHandle;  // +0x00
    unsigned int uiFormID;      // +0x08
    bool bMatch;                // +0x0c
    bool PassesFilter(const TESObjectREFR& aCaster, const EffectSetting* apEffect, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
};

static inline bool CheckList_1412ed870(TESForm* apForm, bool& arbFound, const EffectSetting*& arpEffect)
{
    ListLambda_1412ed870 f = { &arbFound, &arpEffect };
    FUN_1412f71e0(apForm, f);
    return arbFound;
}

bool MagicEffectApplyFilter::PassesFilter(const TESObjectREFR& aCaster, const EffectSetting* apEffect, const BSScript::IObjectHandlePolicy& aHandlePolicy) const
{
    bool bPasses;
    if (FUN_1412ec5b0(aCaster, uiHandle, aHandlePolicy))
    {
        TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
        const EffectSetting* pEffect = apEffect;
        bool bFound = pForm == NULL;
        if (bFound || (pEffect && (pForm->cFormType == 0x5e ? CheckList_1412ed870(pForm, bFound, pEffect) : FUN_1412ec3e0(pEffect, pForm))))
            bPasses = true;
        else
            bPasses = false;
    }
    else
        bPasses = false;
    return bMatch ? bPasses : !bPasses;
}

}}
}   // namespace f4m_1412ed870

// @f4 0x1412ed930
namespace f4m_1412ed930 {
namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone
};
}

// The buffer a storage writes through when it is buffered.
struct BSStorageStreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    char* pCursor;
};

// Something data can be read from and written to.
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual BSStorageDefs::ErrorCode WriteImpl(unsigned __int64 auiSize, const void* apData);

    template <class T>
    BSStorageDefs::ErrorCode Write(const T& arValue)
    {
        if (m_bBuffered && m_pBuffer) {
            const BSStorageDefs::ErrorCode eError = PrepareStreamBuffer(sizeof(T));
            if (eError != BSStorageDefs::kErrorNone) {
                return eError;
            }
            BSStorageStreamBuffer* pBuffer = m_pBuffer;
            *reinterpret_cast<T*>(pBuffer->pCursor) = arValue;
            pBuffer->pCursor += sizeof(T);
            return BSStorageDefs::kErrorNone;
        }
        return WriteImpl(sizeof(T), &arValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    uint64_t unk08;
    BSStorageStreamBuffer* m_pBuffer;
    bool m_bBuffered;
};

namespace BSScript {
class IHandleReaderWriter {
public:
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual bool WriteHandle(BSStorage& arStorage, unsigned __int64 aHandle) const;
};
}

namespace GameScript {

bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

namespace {

// Chooses which magic effect applications a script hears about.
class MagicEffectApplyFilter {
public:
    bool Save(const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;

    unsigned __int64 m_hCaster;
    unsigned int m_uiEffectID;
    unsigned char m_ucMatch;
};

// src: PC_PDB_2019 0x1412ed930
bool MagicEffectApplyFilter::Save(const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const
{
    if (aHandleReaderWriter.WriteHandle(arStorage, m_hCaster) && WriteFormIDToSave(arStorage, m_uiEffectID)) {
        const bool bMatch = m_ucMatch != 0;
        if (arStorage.Write(bMatch) == BSStorageDefs::kErrorNone) {
            return true;
        }
    }
    return false;
}

}
}
}   // namespace f4m_1412ed930

// @f4 0x1412ed9f0
namespace f4m_1412ed9f0 {
struct SavedBinding;
struct BindingReader;
struct BindingFormat;

struct ReaderDispatch
{
    const void* bufferMethods[4];
    int32_t (*read)(BindingReader* reader, uint32_t size, void* destination);
};

struct FormatDispatch
{
    const void* formatMethods[3];
    bool (*readHeader)(BindingFormat* format, BindingReader* reader, SavedBinding* binding);
};

struct BindingReader
{
    const ReaderDispatch* dispatch;
};

struct BindingFormat
{
    const FormatDispatch* dispatch;
};

struct SavedBinding
{
    const void* dispatch;
    uint32_t formId;
    bool active;

    bool FUN_1412ed9f0(BindingFormat* format, BindingReader* reader);
};

bool FUN_1413594c0(BindingReader* reader, uint32_t* formId);

bool SavedBinding::FUN_1412ed9f0(BindingFormat* format, BindingReader* reader)
{
    const bool headerRead = format->dispatch->readHeader(format, reader, this) &&
                            FUN_1413594c0(reader, &formId);
    uint8_t activeByte = 0;
    uint8_t storedByte;
    bool success;
    if (headerRead && reader->dispatch->read(reader, sizeof(storedByte), &storedByte) == 0)
    {
        activeByte = storedByte;
        success = true;
    }
    else
    {
        success = false;
    }
    active = activeByte != 0;
    return success;
}
}   // namespace f4m_1412ed9f0

// @f4 0x1412eda80
namespace f4m_1412eda80 {
struct Source_1412eda80
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct Info_1412eda80
{
    uint32_t id;
    uint8_t flag;
};

struct Entry_1412eda80
{
    void* key;
    Info_1412eda80 info;

    bool Matches(const Entry_1412eda80& other) const
    {
        return key == other.key && info.id == other.info.id && info.flag == other.info.flag;
    }
};

struct EntryArray_1412eda80
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry_1412eda80* Items() { return static_cast<Entry_1412eda80*>(allocator.data); }

    uint32_t Find(const Entry_1412eda80& value)
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (Items()[index].Matches(value))
                found = index;
        }
        return found;
    }

    uint32_t Push(const Entry_1412eda80& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Entry_1412eda80));
        if (index != UINT32_MAX)
        {
            Entry_1412eda80* slot = Items() + index;
            if (slot)
                *slot = value;
        }
        return index;
    }
};

struct Registry_1412eda80
{
    uint8_t unk00[8];
    EntryArray_1412eda80 entries;
};

void FUN_1412eda80(Registry_1412eda80* registry, void* key, Source_1412eda80* source, bool flag)
{
    uint32_t id = source ? source->unk14 : 0;
    Entry_1412eda80 value;
    value.key = key;
    value.info.id = id;
    value.info.flag = flag;
    if (registry->entries.Find(value) == UINT32_MAX)
        registry->entries.Push(value);
}
}   // namespace f4m_1412eda80

// @f4 0x1412eddb0
namespace f4m_1412eddb0 {
namespace BSScript
{
	class IVMSaveLoadInterface;
	class IHandleReaderWriter;
}

namespace MemoryManager
{
	// A block handed out by the memory manager.  src: PDB 1.10.155
	struct AutoScrapBuffer
	{
		void* pPtr;
	};
}

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kOK = 0
	};

	enum SeekMode
	{
		kAbsolute = 0, // src: reasoned
		kCurrent,
		kEnd
	};

	// A scratch stream the game writes through directly.  src: PDB 1.10.155
	struct StreamBuffer
	{
		uint64_t Capacity;
		MemoryManager::AutoScrapBuffer Buffer;
		unsigned char* pHead;
	};
}

// The engine's intrusively refcounted base.  src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	unsigned int uiRefCount;
};

// A VM byte stream; save data is written through it.  src: PDB 1.10.155
class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage() {}
	virtual uint64_t GetSize() = 0;
	virtual uint64_t GetPosition() = 0;
	virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode eMode) = 0;
	virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, unsigned char* apData) = 0;
	virtual BSStorageDefs::ErrorCode Write(uint64_t auiSize, const unsigned char* apData) = 0;

	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

BSStorageDefs::ErrorCode FUN_140466520(BSStorage* apStorage, unsigned int auiSize);

namespace GameScript
{
	// One pending "magic effect applied" script event filter.  src: PDB 1.10.155
	struct MagicEffectApplyFilter
	{
		uint64_t hCasterHandle;
		unsigned int uiEffectFormID;
		bool bMatchFilter;
	};

	bool FUN_1412ed930(MagicEffectApplyFilter* apFilter, const BSScript::IHandleReaderWriter* aHandleReaderWriter, BSStorage* arStorage);

	// Refcounted set of those filters, held by the VM's registration map.  src: PDB 1.10.155
	class MagicEffectApplyFilterSet : public BSIntrusiveRefCounted
	{
	public:
		// BSTArray<MagicEffectApplyFilter, BSTArrayHeapAllocator> Filters;  src: PDB 1.10.155
		struct FilterArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			GameScript::MagicEffectApplyFilter* begin() const {
				GameScript::MagicEffectApplyFilter* p = nullptr;
				if (size != 0) {
					p = static_cast<GameScript::MagicEffectApplyFilter*>(data);
				}
				return p;
			}

			GameScript::MagicEffectApplyFilter* end() const {
				GameScript::MagicEffectApplyFilter* p = nullptr;
				if (size != 0) {
					p = static_cast<GameScript::MagicEffectApplyFilter*>(data) + size;
				}
				return p;
			}
		} Filters;

		bool FUN_1412eddb0(const BSScript::IVMSaveLoadInterface* __formal, const BSScript::IHandleReaderWriter* aHandleReaderWriter, BSStorage* arStorage);
	};
}

bool GameScript::MagicEffectApplyFilterSet::FUN_1412eddb0(const BSScript::IVMSaveLoadInterface* __formal, const BSScript::IHandleReaderWriter* aHandleReaderWriter, BSStorage* arStorage)
{
	BSStorageDefs::ErrorCode errorCode;
	unsigned int uiSize = Filters.size;

	if (!arStorage->UseStreamBuffer || arStorage->upStreamBuffer.get() == nullptr) {
		errorCode = arStorage->Write(4, reinterpret_cast<const unsigned char*>(&uiSize));
	} else {
		errorCode = FUN_140466520(arStorage, 4);
		if (errorCode == BSStorageDefs::kOK) {
			BSStorageDefs::StreamBuffer* pStreamBuffer = arStorage->upStreamBuffer.get();
			*reinterpret_cast<uint32_t*>(pStreamBuffer->pHead) = uiSize;
			pStreamBuffer->pHead += 4;
		}
	}

	bool bResult = errorCode == BSStorageDefs::kOK;
	if (bResult) {
		for (GameScript::MagicEffectApplyFilter* pFilter = Filters.begin(), *pFilterEnd = Filters.end(); pFilter != pFilterEnd; ++pFilter) {
			bResult = FUN_1412ed930(pFilter, aHandleReaderWriter, arStorage);
			if (!bResult) {
				break;
			}
		}
	}

	return bResult;
}
}   // namespace f4m_1412eddb0

// @f4 0x1412ede80
namespace f4m_1412ede80 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int FUN_140466520(Object* object, int count);

bool FUN_1412ede80(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = FUN_140466520(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_1412ede80
