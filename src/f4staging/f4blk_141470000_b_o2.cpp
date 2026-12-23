// src/f4staging/f4blk_141470000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x14147b520
namespace f4m_14147b520 {
namespace BSScript
{
	class Object;

	// The interface the VM hands to handlers while a game is saved.  src: PDB 1.10.155
	struct IVMSaveLoadInterface
	{
	public:
		virtual ~IVMSaveLoadInterface() {}
		virtual void Unk_01() {}                                                      // 0x08
		virtual void Unk_02() {}                                                      // 0x10
		virtual void Unk_03() {}                                                      // 0x18
		virtual void Unk_04() {}                                                      // 0x20
		virtual void Unk_05() {}                                                      // 0x28
		virtual void Unk_06() {}                                                      // 0x30
		virtual void Unk_07() {}                                                      // 0x38
		virtual unsigned __int64 GetSaveHandleForObject(const Object* apObject) = 0;  // 0x40
	};

	// Converts object handles to and from their serialised form.  src: PDB 1.10.155
	struct IHandleReaderWriter
	{
	public:
		virtual ~IHandleReaderWriter() {}
		virtual unsigned __int64 ReadHandle() const = 0;                                  // 0x08
		virtual bool WriteHandle(void* apStorage, unsigned __int64 auiHandle) const = 0;  // 0x10
	};
}

// A refcounted smart pointer to a VM object.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointer
{
	T* pPtr;  // 0x00
};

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

	// The scratch stream the game writes through directly.  src: PDB 1.10.155
	struct StreamBuffer
	{
		unsigned __int64 Capacity;
		MemoryManager::AutoScrapBuffer Buffer;
		unsigned char* pHead;
	};
}

// The engine's intrusively refcounted base.  src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	unsigned int uiRefCount;
};

class BSStorage;

// Makes room in (or appends to) the stream buffer.  src: PDB 1.10.155
BSStorageDefs::ErrorCode FUN_140466520(BSStorage* apStorage, unsigned int auiSize);

// A VM byte stream; save data is written through it.  src: PDB 1.10.155
class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage() {}
	virtual unsigned __int64 GetSize() = 0;
	virtual unsigned __int64 GetPosition() = 0;
	virtual int Seek(__int64 aiOffset, int aeMode) = 0;
	virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, unsigned char* apData) = 0;
	virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const unsigned char* apData) = 0;

	// Serialises one value, straight into the stream buffer when there is one.  src: PDB 1.10.155
	template <class T>
	BSStorageDefs::ErrorCode Write(T arValue);

	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

template <class T>
BSStorageDefs::ErrorCode BSStorage::Write(T arValue)
{
	if (UseStreamBuffer && upStreamBuffer.get() != nullptr) {
		BSStorageDefs::ErrorCode eError = FUN_140466520(this, sizeof(T));
		if (eError != 0) {
			return eError;
		}
		BSStorageDefs::StreamBuffer* pStreamBuffer = upStreamBuffer.get();
		*reinterpret_cast<T*>(pStreamBuffer->pHead) = arValue;
		pStreamBuffer->pHead += sizeof(T);
		return BSStorageDefs::kOK;
	}

	return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&arValue));
}

namespace GameScript
{
	namespace Internal
	{
		// What happened to the watched object.  src: PDB 1.10.155
		enum EventType : __int32
		{
			kNone = 0,
			kEntered,
			kLeft
		};

		// One pending distance event: the watched object, both parties and the distance.  src: PDB 1.10.155
		struct DistanceEventData : BSIntrusiveRefCounted
		{
			BSTSmartPointer<BSScript::Object> pObject;  // 0x08
			unsigned __int64 hObj1;                     // 0x10
			unsigned __int64 hObj2;                     // 0x18
			float fDistanceSq;                          // 0x20
			EventType eEventType;                       // 0x24
		};
	}
}

// src: PDB 1.10.155 -- GameScript::Internal::DistanceEventData::Save
bool FUN_14147b520(
	GameScript::Internal::DistanceEventData* apEvent,
	BSStorage* arStorage,
	BSScript::IVMSaveLoadInterface* apSaveLoad,
	const BSScript::IHandleReaderWriter* apHandleReaderWriter)
{
	if (arStorage->Write(apSaveLoad->GetSaveHandleForObject(apEvent->pObject.pPtr)) != 0) {
		return false;
	}

	if (!apHandleReaderWriter->WriteHandle(arStorage, apEvent->hObj1)) {
		return false;
	}
	if (!apHandleReaderWriter->WriteHandle(arStorage, apEvent->hObj2)) {
		return false;
	}

	if (arStorage->Write(static_cast<unsigned char>(apEvent->eEventType)) != 0) {
		return false;
	}

	if (arStorage->Write(apEvent->fDistanceSq) == 0) {
		return true;
	}

	return false;
}
}   // namespace f4m_14147b520

// @f4 0x14147bae0
namespace f4m_14147bae0 {
struct VObject {
    virtual void Unk_00();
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
    virtual __int64 Unk_32();
};

extern unsigned char DAT_142db5f40[];
void FUN_141b41ca0(__int64);
void FUN_141b41e60(__int64);
int FUN_141b42170(__int64);
__int64 FUN_1426ec110(__int64);
void FUN_14270a120(__int64);
void FUN_14270a140(__int64);
void FUN_14270a8f0(__int64, __int64, int);
unsigned char FUN_142710cc0(__int64, __int64);

void FUN_14147bae0(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
    } locals;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    value4 = *(__int64*)((char*)obj + 8);
    if (value4 != 0) {
        if (FUN_1426ec110(value4) == value2) {
            if ((unsigned int)FUN_141b42170(value3) != 0) {
                if (FUN_142710cc0(value3, *(__int64*)((char*)obj + 8)) == 0) goto done;
            }
            locals.fourth = value;
            locals.fifth = value3;
            locals.sixth = obj2;
            locals.seventh = obj;
            value5 = ((VObject*)obj2)->Unk_32();
            value6 = (__int64)&locals;
            value7 = value5;
            FUN_14270a120(value6);
            locals.first = (__int64)DAT_142db5f40;
            value8 = (__int64)&locals.fourth;
            value9 = (__int64)&locals.third;
            locals.second = value8;
            FUN_141b41ca0(value9);
            FUN_14270a8f0(value7, (__int64)&locals, 0);
            FUN_141b41e60((__int64)&locals.third);
            FUN_14270a140((__int64)&locals);
        }
    }
    done:
    return;
}
}   // namespace f4m_14147bae0

// @f4 0x14147bcc0
namespace f4m_14147bcc0 {
extern char DAT_142db5db0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_14147bcc0(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_142db5db0, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_14147bcc0
