// src/f4staging/f4blk_141340000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14134c1a0
namespace f4m_14134c1a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aData)
	{
		BSStorageDefs::ErrorCode eResult;
		if (UseStreamBuffer && upStreamBuffer)
		{
			eResult = FUN_140466520(sizeof(T));
			if (eResult == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			eResult = Write(sizeof(T), &aData);
		return eResult;
	}

protected:
	BSStorageDefs::ErrorCode FUN_140466520(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	namespace QuestMgrInternal
	{
		struct ScriptWithStage_14134b5e0
		{
			bool FUN_14134b5e0(BSStorage& arStorage) const;

			char pad[0x18];
		};

		struct ScriptIterator
		{
			ScriptIterator(ScriptWithStage_14134b5e0* ap) : p(ap) {}
			bool operator!=(const ScriptIterator& o) const { return p != o.p; }
			void operator++() { ++p; }
			ScriptWithStage_14134b5e0& operator*() const { return *p; }
			ScriptWithStage_14134b5e0* p;
		};

		struct ScriptArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			ScriptIterator begin() const { return ScriptIterator(!size ? 0 : (ScriptWithStage_14134b5e0*)data); }
			ScriptIterator end() const { return ScriptIterator(!size ? 0 : (ScriptWithStage_14134b5e0*)data + size); }
		};

		__forceinline bool SaveScripts(const ScriptArray& arArray, BSStorage& arStorage)
		{
			bool bSaved = true;
			ScriptIterator it = arArray.begin();
			ScriptIterator itEnd = arArray.end();
			if (it != itEnd)
			{
				bSaved = true;
				do
				{
					if (!(*it).FUN_14134b5e0(arStorage))
					{
						bSaved = false;
						break;
					}
					++it;
				} while (it != itEnd);
			}
			return bSaved;
		}
		class WaitingOnProcessEventScripts
		{
		public:
			bool Save_14134c1a0(BSStorage& arkStorage) const;

			unsigned int uiRefCount;
			ScriptArray kScripts;
		};

		// src: PC_PDB_2019 0x14134c1a0 (Game/Script/EventHandlers/BGSGameScriptQuestCallbackMgr.cpp)
		bool WaitingOnProcessEventScripts::Save_14134c1a0(BSStorage& arkStorage) const
		{
			bool bResult = arkStorage.WriteData(kScripts.size) == BSStorageDefs::kSuccess;
			if (bResult)
				bResult = SaveScripts(kScripts, arkStorage);
			return bResult;
		}
	}
}
}   // namespace f4m_14134c1a0

// @f4 0x14134c840
namespace f4m_14134c840 {
// The growable byte buffer owned by a stream.  src: the vtable layout in the executable
struct StreamBuffer {
    uint8_t* begin;   // +0x00
    uint8_t* end;     // +0x08
    uint8_t* pos;     // +0x10
};

struct Stream;

struct StreamVtbl {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t (*write)(Stream* self, uint32_t size, void* data);  // +0x28
};

struct Stream {
    StreamVtbl* vtbl;     // +0x00
    uint32_t unk08;
    uint32_t unk0C;
    StreamBuffer* buffer; // +0x10
    bool flag18;          // +0x18
};

// The per-context record that tracks pending writes.  src: modding community
struct WriteRecord {
    uint32_t field00;   // +0x00
    uint32_t field04;   // +0x04
    uint32_t field08;   // +0x08
    uint32_t field0C;   // +0x0C
    uint32_t field10;   // +0x10
    uint32_t field14;   // +0x14
    uint32_t field18;   // +0x18
    uint32_t field1C;   // +0x1C
    void* entries;      // +0x20
};

struct WriteContext {
    uint64_t unk00;
    uint64_t unk08;
    WriteRecord record; // +0x10
};

struct NotifyArgs {
    bool flag0;     // +0x00
    bool flag1;     // +0x01
    uint16_t unk02;
    uint32_t unk04;
    Stream* stream; // +0x08
};

uint32_t FUN_140466520(Stream* stream, uint32_t size);
uint32_t FUN_14134da10(WriteRecord* record, NotifyArgs* args);

bool FUN_14134c840(WriteContext* ctx, Stream* stream) {
    WriteRecord* rec = &ctx->record;
    uint32_t value = rec->field04 - rec->field08;
    uint32_t r;

    if (stream->flag18 && stream->buffer) {
        r = FUN_140466520(stream, 4);
        if (r == 0) {
            StreamBuffer* buf = stream->buffer;
            *(uint32_t*)buf->pos = value;
            buf->pos += 4;
        }
    } else {
        r = stream->vtbl->write(stream, 4, &value);
    }

    bool ok = (r == 0);
    if (ok) {
        NotifyArgs args;
        args.flag0 = true;
        args.flag1 = false;
        args.stream = stream;
        FUN_14134da10(rec, &args);
        ok = args.flag0;
    }
    return ok;
}
}   // namespace f4m_14134c840

// @f4 0x14134cc90
namespace f4m_14134cc90 {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aData)
	{
		BSStorageDefs::ErrorCode eResult;
		if (UseStreamBuffer && upStreamBuffer)
		{
			eResult = FUN_140466520(sizeof(T));
			if (eResult == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			eResult = Write(sizeof(T), &aData);
		return eResult;
	}

protected:
	BSStorageDefs::ErrorCode FUN_140466520(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	namespace QuestMgrInternal
	{
		struct ScriptWithStage_14134b5e0
		{
			bool FUN_14134b5e0(BSStorage& arStorage) const;

			char pad[0x18];
		};

		struct ScriptIterator
		{
			ScriptIterator(ScriptWithStage_14134b5e0* ap) : p(ap) {}
			bool operator!=(const ScriptIterator& o) const { return p != o.p; }
			void operator++() { ++p; }
			ScriptWithStage_14134b5e0& operator*() const { return *p; }
			ScriptWithStage_14134b5e0* p;
		};

		struct ScriptArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			ScriptIterator begin() const { return ScriptIterator(!size ? 0 : (ScriptWithStage_14134b5e0*)data); }
			ScriptIterator end() const { return ScriptIterator(!size ? 0 : (ScriptWithStage_14134b5e0*)data + size); }
		};

		__forceinline bool SaveScripts(const ScriptArray& arArray, BSStorage& arStorage)
		{
			bool bSaved = true;
			ScriptIterator it = arArray.begin();
			ScriptIterator itEnd = arArray.end();
			if (it != itEnd)
			{
				bSaved = true;
				do
				{
					if (!(*it).FUN_14134b5e0(arStorage))
					{
						bSaved = false;
						break;
					}
					++it;
				} while (it != itEnd);
			}
			return bSaved;
		}
		class WaitingOnProcessEventScripts
		{
		public:
			bool Save(BSStorage& arkStorage) const;

			unsigned int uiRefCount;
			ScriptArray kScripts;
		};

		// src: PC_PDB_2019 0x14134cc90 (Game/Script/EventHandlers/BGSGameScriptQuestCallbackMgr.cpp)
		bool WaitingOnProcessEventScripts::Save(BSStorage& arkStorage) const
		{
			bool bResult = arkStorage.WriteData(kScripts.size) == BSStorageDefs::kSuccess;
			if (bResult)
				bResult = SaveScripts(kScripts, arkStorage);
			return bResult;
		}
	}
}
}   // namespace f4m_14134cc90
