// src/f4staging/f4blk_141110000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141115bc0
namespace f4m_141115bc0 {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	template <class U>
	BSTSmartPointer(const BSTSmartPointer<U>& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	~BSTSmartPointer()
	{
		if (ptr)
			ptr->DecRef();
	}

	T* ptr;
};

class SavedObject : public RefCountedBase
{
};

struct SaveBuffer;

// Stream that writes pathing objects into a save.  src: RTTI (PathingStreamSaveGame)
class PathingStreamSaveGame
{
public:
	void FUN_140f3fe10(SaveBuffer* a_buffer) throw();  // construct
	void FUN_140f3fe30() throw();  // destruct

	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Visit(const BSTSmartPointer<RefCountedBase>& a_object);  // 60

	SaveBuffer* buffer;  // 08
};

// Raw stack space the stream is constructed in: its constructor (0x140f3fe10) and destructor (0x140f3fe30) are not
// in the shared symbol map yet, so they are called by placeholder on this storage.
struct PathingStreamStorage
{
	uint64_t raw[2];
};

struct SaveBuffer
{
	void FUN_14108bbf0(void* a_value);
};

struct SavedField
{
	void FUN_1408aaa50(SaveBuffer* a_buffer);
};

struct SavedBlock
{
	void FUN_1411ece80(SaveBuffer* a_buffer);
};

// src: reasoned - saves the record: its object through a visitor, then its fields.
struct SavedRecord
{
	void FUN_141115bc0(SaveBuffer* a_buffer);

	BSTSmartPointer<SavedObject> object;  // 00
	uint64_t                     unk08;   // 08
	uint64_t                     unk10;   // 10
	uint64_t                     unk18;   // 18
	uint64_t                     unk20;   // 20
	uint64_t                     unk28;   // 28
	void*                        value;   // 30
	SavedField                   fieldA;  // 38
	uint8_t                      pad39[7];
	SavedField                   fieldB;  // 40
	uint8_t                      pad41[0x5F];
	SavedBlock                   block;   // A0
};

void SavedRecord::FUN_141115bc0(SaveBuffer* a_buffer)
{
	{
		PathingStreamStorage storage;
		PathingStreamSaveGame* stream = reinterpret_cast<PathingStreamSaveGame*>(&storage);
		stream->FUN_140f3fe10(a_buffer);
		stream->Visit(object);
		stream->FUN_140f3fe30();
	}
	a_buffer->FUN_14108bbf0(value);
	fieldA.FUN_1408aaa50(a_buffer);
	fieldB.FUN_1408aaa50(a_buffer);
	block.FUN_1411ece80(a_buffer);
}
}   // namespace f4m_141115bc0
