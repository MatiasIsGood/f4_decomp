// src/f4staging/f4blk_1413f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <intrin.h>

// @f4 0x1413fe0a0
namespace f4m_1413fe0a0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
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
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
	char pad08[0xb0];
	unsigned __int64 ub8;
};

extern unsigned __int64 DAT_145aa4288;
unsigned char FUN_1400f73a0(unsigned __int64, unsigned __int64, unsigned int);
unsigned char FUN_1403b5990(unsigned __int64, Object*);

unsigned char FUN_1413fe0a0(Object* apThis)
{
	unsigned __int64 r0 = apThis->V140();
	if (!r0)
	{
	unsigned char r1 = FUN_1400f73a0(DAT_145aa4288, apThis->ub8, 0);
	if ((unsigned char)r1)
	{
	unsigned char r2 = FUN_1403b5990(apThis->ub8, apThis);
	unsigned __int64 v0 = r2;
	if ((unsigned char)v0)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace f4m_1413fe0a0

// @f4 0x1413fe600
namespace f4m_1413fe600 {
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

	template <class T> __forceinline bool WriteData(T aData)
	{
		if (UseStreamBuffer && upStreamBuffer)
		{
			if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
				return false;
			BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
			*(T*)pBuffer->pCurrent = aData;
			pBuffer->pCurrent += sizeof(T);
			return true;
		}
		return Write(sizeof(T), &aData) == BSStorageDefs::kSuccess;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

	namespace
	{
		class DropRefFunctor
		{
		public:
			virtual ~DropRefFunctor();
			virtual bool SaveImpl(BSStorage& arStorage) const;

			char pad08[0x18 - 0x8];
			unsigned int uiRefFormID;
			unsigned short usCount;
			char cSilent;
		};

		// src: PC_PDB_2019 0x1413fe600 (Game/Script/Bindings/BGSTESObjectREFRBindings.cpp)
		bool DropRefFunctor::SaveImpl(BSStorage& arStorage) const
		{
			bool bResult = false;
			if (WriteFormIDToSave(arStorage, uiRefFormID))
			{
				if (arStorage.WriteData(usCount))
				{
					if (arStorage.WriteData(cSilent != 0))
						bResult = true;
				}
			}
			return bResult;
		}
	}
}

bool (GameScript::DropRefFunctor::*const keep_SaveImpl)(BSStorage&) const = &GameScript::DropRefFunctor::SaveImpl;
}   // namespace f4m_1413fe600

// @f4 0x1413fe700
namespace f4m_1413fe700 {
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int Read(uint32_t auiBytes, void* apBuffer) const;

    template <typename T>
    bool ReadValue(T& arValue) const
    {
        T value;
        if (Read(sizeof(T), &value) == 0)
        {
            arValue = value;
            return true;
        }
        return false;
    }
};

// Reference-counted object released through its first virtual function.
class RefCountedObject
{
public:
    virtual void DeleteThis(int32_t aiFlags);

    long iRefCount;

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class RefCountedPointer
{
public:
    RefCountedObject* pObject;

    RefCountedPointer& operator=(RefCountedObject* apObject)
    {
        RefCountedObject* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
};

struct ScriptGlobalState
{
    void* pVtable;
    uint8_t unk08[0xa8];
    RefCountedObject* pDropRefObject;
};

extern ScriptGlobalState* DAT_1458d3308;

namespace GameScript
{
bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& auiFormID);

namespace
{
class DropRefFunctor
{
public:
    virtual bool LoadImpl(const BSStorage& aStorage, unsigned int, bool&);

    void* pUnk08;
    RefCountedPointer spObject;
    unsigned int uiFormID;
    uint16_t usCount;
    bool bFlag;
};

// src: PC_PDB_2019 0x1413fe700
bool DropRefFunctor::LoadImpl(const BSStorage& aStorage, unsigned int, bool&)
{
    bool bLoaded = ReadFormIDFromSave(aStorage, uiFormID) && aStorage.ReadValue(usCount);
    uint8_t ucFlag = 0;
    bLoaded = bLoaded && aStorage.ReadValue(ucFlag);
    bFlag = ucFlag != 0;
    spObject = DAT_1458d3308->pDropRefObject;
    return bLoaded;
}
}
}
}   // namespace f4m_1413fe700

// @f4 0x1413fede0
namespace f4m_1413fede0 {
// Saves a form ID and a 16-bit value from an object to a save-game stream.

namespace BSStorageDefs {
    // src: PC_PDB_2019 (enum name)
    enum ErrorCode {
        kSuccess = 0,
        kBufferFull = 1
    };
}

// The buffer a storage fills before it flushes.  src: reasoned name
struct BSStorageStreamBuffer {
    size_t capacity;
    char* start;
    char* current;
};

// A save-game stream.  src: PC_PDB_2019 (class name)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t offset, int origin) const;
    virtual BSStorageDefs::ErrorCode Read(size_t size, char* buffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const char* buffer);

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        if (useStreamBuffer && streamBuffer) {
            BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
            if (error != BSStorageDefs::kSuccess) {
                return error;
            }
            BSStorageStreamBuffer* buffer = streamBuffer;
            *reinterpret_cast<T*>(buffer->current) = value;
            buffer->current += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const char*>(&value));
    }

protected:
    // src: PC_PDB_2019 0x140466520
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);

    uint32_t refCount;
    BSStorageStreamBuffer* streamBuffer;
    bool useStreamBuffer;
};

namespace GameScript {
    // src: PC_PDB_2019 0x141359470
    bool WriteFormIDToSave(BSStorage& storage, unsigned int formID);
}

// The object whose form ID and value are saved.  src: reasoned name
struct Unknown1413fede0Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t formID;
    uint16_t value;
};

bool FUN_1413fede0(Unknown1413fede0Object* object, BSStorage& storage)
{
    if (GameScript::WriteFormIDToSave(storage, object->formID)) {
        uint16_t value = object->value;
        if (storage.Write(value) == BSStorageDefs::kSuccess) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413fede0

// @f4 0x1413fee80
namespace f4m_1413fee80 {
struct RefCounted_1413fee80 {
    virtual void unk00(int flags) = 0;

    long refCount;
    uint32_t unk0c;
};

struct Global_1413fee80 {
    uint8_t unk00[0xb0];
    RefCounted_1413fee80* object;   
};

struct Reader_1413fee80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int unk20(uint32_t type, uint16_t* out);
};

struct Target_1413fee80 {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1413fee80* object;   
    uint32_t unk18;
    uint16_t value;                 
    uint8_t unk1e;                  
};

extern Global_1413fee80* DAT_1458d3308;

bool FUN_1413594c0(Reader_1413fee80* reader, void* data);

bool FUN_1413fee80(Target_1413fee80* target, Reader_1413fee80* reader)
{
    bool result;
    if (FUN_1413594c0(reader, &target->unk18)) {
        uint16_t value;
        if (reader->unk20(2, &value) == 0) {
            target->value = value;
            result = true;
        } else {
            result = false;
        }
    } else {
        result = false;
    }

    RefCounted_1413fee80* incoming = DAT_1458d3308->object;
    RefCounted_1413fee80* previous = target->object;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        target->object = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    target->unk1e = 0;
    return result;
}
}   // namespace f4m_1413fee80

// @f4 0x1413fef20
namespace f4m_1413fef20 {
char* FUN_140152c90(uint32_t);
void FUN_1413591a0(char*, uint16_t, char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413fef20(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0xC));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
    char* result4 = FUN_140152c90(value3);
    uint16_t value5 = *reinterpret_cast<uint16_t*>((arg0 + 0x1C));
    FUN_1413591a0(result4, value5, arg1, value2, value1, 0x2);
}
}   // namespace f4m_1413fef20
