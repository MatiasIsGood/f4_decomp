// src/f4staging/f4blk_141400000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141401220
namespace f4m_141401220 {
struct StreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

class Stream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int Write(uint64_t size, const void* data);

    uint64_t unk08;
    StreamBuffer* buffer;
    uint8_t buffered;
};

struct Owner {
    uint8_t pad00[0x10];
    uint32_t first;
    uint32_t second;
    uint32_t value;
    uint8_t flag;
};

int FUN_140466520(Stream* s, uint64_t size);
bool FUN_14135b960(Stream* s, void* data);
bool FUN_141359470(Stream* s, uint32_t value);

bool FUN_141401220(Owner* self, Stream* stream)
{
    if (FUN_14135b960(stream, &self->first)) {
        if (FUN_141359470(stream, self->second)) {
            {
                uint32_t word = self->value;
                if (stream->buffered && stream->buffer) {
                    if (FUN_140466520(stream, 4))
                        return false;
                    StreamBuffer* b = stream->buffer;
                    *(uint32_t*)b->cursor = word;
                    b->cursor += 4;
                } else {
                    if (stream->Write(4, &word))
                        return false;
                }
            }
            {
                uint8_t byte = self->flag;
                if (stream->buffered && stream->buffer) {
                    if (FUN_140466520(stream, 1))
                        return false;
                    StreamBuffer* b = stream->buffer;
                    *b->cursor = byte;
                    b->cursor += 1;
                } else {
                    if (stream->Write(1, &byte))
                        return false;
                }
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141401220

// @f4 0x141401330
namespace f4m_141401330 {
class Stream_141401330
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Read(uint32_t size, void* out);     // slot 4 (+0x20)
};

class Counted_141401330
{
public:
    virtual ~Counted_141401330();
    long refCount;                  // 0x08
};

struct Globals_141401330
{
    char pad00[0xb0];
    Counted_141401330* object;      // 0xb0
};

extern Globals_141401330* DAT_1458d3308;

bool FUN_14135ba10(Stream_141401330* stream, void* out, void* arg);
bool FUN_1413594c0(Stream_141401330* stream, void* out);

class DropObjectFunctor_141401330
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool FUN_141401330(Stream_141401330* stream, uint32_t version, void* arg);

    char pad08[8];
    uint32_t first;                 // 0x10
    uint32_t second;                // 0x14
    uint32_t third;                 // 0x18
    uint8_t flag;                   // 0x1c
    Counted_141401330* object;      // 0x20
};

bool DropObjectFunctor_141401330::FUN_141401330(Stream_141401330* stream, uint32_t version, void* arg)
{
    bool ok;
    uint32_t value;
    if (FUN_14135ba10(stream, &first, arg) && FUN_1413594c0(stream, &second) && stream->Read(4, &value) == 0)
    {
        third = value;
        ok = true;
    }
    else
    {
        ok = false;
    }
    if (version >= 0x11)
    {
        uint8_t b;
        if (ok && stream->Read(1, &b) == 0)
        {
            flag = b;
            ok = true;
        }
        else
        {
            ok = false;
        }
    }
    else
    {
        flag = 0;
    }
    Counted_141401330* newObject = DAT_1458d3308->object;
    Counted_141401330* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        object = newObject;
        if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0)
            delete oldObject;
    }
    return ok;
}
}   // namespace f4m_141401330

// @f4 0x141401640
namespace f4m_141401640 {
struct ByteSink {
    void* field_00;
    void* field_08;
    uint8_t* cursor;
};

// Stand-in for the request object passed to the functor. Slot 5 of its vtable is virtual.
class RagdollRequest {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int mode, bool* flag);

    void* field_08;
    ByteSink* sink;
    bool field_18;
};

// src: RTTI (GameScript::anonymous namespace ForceAddRemoveRagdollFunctor)
class ForceAddRemoveRagdollFunctor {
public:
    bool FUN_141401640(RagdollRequest* request);

    void* vtable;
    void* field_08;
    void* field_10;
    uint64_t field_18;
    bool field_20;
};

extern "C++" int FUN_140466520(RagdollRequest* request, int mode);
bool FUN_14135b960(RagdollRequest* request, void* reference);

bool ForceAddRemoveRagdollFunctor::FUN_141401640(RagdollRequest* request)
{
    if (FUN_14135b960(request, &field_10)) {
        bool flag = field_20 != 0;
        if (request->field_18 != 0 && request->sink != nullptr) {
            if (FUN_140466520(request, 1) == 0) {
                ByteSink* sink = request->sink;
                *sink->cursor = flag;
                sink->cursor++;
                return true;
            }
            return false;
        }
        if (request->VirtualSlot5(1, &flag) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141401640

// @f4 0x1414016e0
namespace f4m_1414016e0 {
// An object shared through a reference count and deleted through its virtual destructor.
class CountedObject {
public:
    virtual ~CountedObject() throw();

    void IncRef() throw() { _InterlockedIncrement(&refCount); }
    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    volatile long refCount;
};

// Holds one reference to a counted object.
struct CountedPointer {
    void Assign(CountedObject* other) throw()
    {
        CountedObject* previous = object;
        if (other != previous) {
            if (other) {
                other->IncRef();
            }
            object = other;
            if (previous) {
                previous->DecRef();
            }
        }
    }

    CountedObject* object;
};

// The buffer saved data is read from; its fifth virtual function reads bytes and returns zero on success.
class LoadBuffer {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual int32_t Read(uint32_t size, void* destination) throw();

    bool ReadByte(uint8_t& value) throw()
    {
        uint8_t loaded;
        if (Read(1, &loaded) == 0) {
            value = loaded;
            return true;
        }
        return false;
    }
};

struct HandlePolicy;
bool FUN_14135ba10(LoadBuffer* buffer, uint64_t* handle, HandlePolicy* policy) throw();

// The script system; it owns the counted object the functor keeps a reference to.
struct ScriptSystem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    CountedObject* machine;
};

extern ScriptSystem* DAT_1458d3308;

struct RagdollFunctor {
    bool FUN_1414016e0(LoadBuffer* buffer, void* unused, HandlePolicy* policy) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t handle;
    CountedPointer machine;
    bool add;
};

// Loads the functor: its handle and its flag from the buffer, and the machine from the script system.
bool RagdollFunctor::FUN_1414016e0(LoadBuffer* buffer, void* unused, HandlePolicy* policy) throw()
{
    uint8_t value = 0;
    bool loaded = FUN_14135ba10(buffer, &handle, policy) && buffer->ReadByte(value);
    add = value != 0;
    machine.Assign(DAT_1458d3308->machine);
    return loaded;
}
}   // namespace f4m_1414016e0

// @f4 0x141401a00
namespace f4m_141401a00 {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* pStart;
    char* pEnd;
    char* pCurrent;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(const T& arValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = arValue;
            char* pNext = pBuffer->pCurrent + sizeof(T);
            pBuffer->pCurrent = pNext;
            *reinterpret_cast<T*>(pNext - sizeof(T)) = kValue;
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &arValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

namespace GameScript
{
bool SaveObjectReferenceHandle(BSStorage& arStorage, const BSPointerHandle<TESObjectREFR>& arHandle);

// Saves a scripted ApplyHavokImpulse.  src: PC_PDB_2019 (`anonymous namespace'::ApplyHavokImpulseFunctor)
class ApplyHavokImpulseFunctor
{
public:
    virtual ~ApplyHavokImpulseFunctor();
    virtual bool SaveImpl(BSStorage& arStorage) const;

    unsigned __int64 uiFunctorData;
    BSPointerHandle<TESObjectREFR> hTarget;
    float fDirectionX;
    float fDirectionY;
    float fDirectionZ;
    float fMagnitude;
};

// src: PC_PDB_2019 0x141401a00
bool ApplyHavokImpulseFunctor::SaveImpl(BSStorage& arStorage) const
{
    bool bResult = false;
    if (SaveObjectReferenceHandle(arStorage, hTarget))
    {
        float fValue = fDirectionX;
        if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
        {
            fValue = fDirectionY;
            if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
            {
                fValue = fDirectionZ;
                if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
                {
                    fValue = fMagnitude;
                    if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
                        bResult = true;
                }
            }
        }
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_141401a00

// @f4 0x141401be0
namespace f4m_141401be0 {
// Loads this object from a_stream: the base data at +0x10, then four floats (+0x14..+0x20), each read as 4 bytes;
// afterwards it refreshes the counted pointer at +0x28 from the global object's +0xB0. Returns whether every read
// succeeded.

class RefCounted
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

class LoadStream
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t Read(uint32_t a_size, void* a_out);  // 20

	bool FUN_14135ba10(void* a_base, void* a_arg);
};

struct Globals1458d3308
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	RefCounted* current;  // B0
};

extern Globals1458d3308* DAT_1458d3308;

struct Loadable141401be0
{
	bool FUN_141401be0(LoadStream* a_stream, void* a_unused, void* a_arg);

	uint64_t unk00;        // 00
	uint64_t unk08;        // 08
	uint32_t base;         // 10
	float value14;         // 14
	float value18;         // 18
	float value1C;         // 1C
	float value20;         // 20
	uint32_t unk24;        // 24
	RefCounted* current;   // 28
};

bool Loadable141401be0::FUN_141401be0(LoadStream* a_stream, void* a_unused, void* a_arg)
{
	bool result;
	float value;
	__declspec(align(8)) float second;
	__declspec(align(8)) float third;
	__declspec(align(8)) float fourth;
	if (a_stream->FUN_14135ba10(&base, a_arg) && a_stream->Read(4, &value) == 0) {
		value14 = value;
		if (a_stream->Read(4, &second) == 0) {
			value18 = second;
			if (a_stream->Read(4, &third) == 0) {
				value1C = third;
				if (a_stream->Read(4, &fourth) == 0) {
					value20 = fourth;
					result = true;
					goto done;
				}
			}
		}
	}
	result = false;
done:
	RefCounted* object = DAT_1458d3308->current;
	RefCounted* old = current;
	if (object != old) {
		if (object)
			_InterlockedIncrement(&object->refCount);
		current = object;
		if (old && _InterlockedDecrement(&old->refCount) == 0)
			old->DeleteThis(1);
	}
	return result;
}
}   // namespace f4m_141401be0
