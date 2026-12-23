// src/f4staging/f4blk_1416a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1416af090
namespace f4m_1416af090 {
struct EntryValue
{
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;

    EntryValue(const EntryValue& other)
        : unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10),
          unk14(other.unk14), unk18(other.unk18), unk1C(other.unk1C), unk20(other.unk20)
    {
    }
};

struct Entry
{
    uint32_t key;
    EntryValue value;

    Entry(uint32_t entryKey, const EntryValue& entryValue) : key(entryKey), value(entryValue) {}
};

struct EntryArray
{
    Entry* data;

    void FUN_1416af090(uint32_t start, uint32_t count, uint32_t key, const EntryValue& value);
};

// Constructs count entries from start on, each holding the same key and value.
void EntryArray::FUN_1416af090(uint32_t start, uint32_t count, uint32_t key, const EntryValue& value)
{
    Entry* entry = data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (entry) Entry(key, value);
        ++entry;
    }
}
}   // namespace f4m_1416af090

// @f4 0x1416af290
namespace f4m_1416af290 {
struct Container_1416af290 {
    uint8_t* data;
    uint64_t unk08;
    uint32_t count;
};

extern "C" bool FUN_1416af290(Container_1416af290* self, uint32_t* key)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            uint8_t* base = self->data;
            uint32_t value = *reinterpret_cast<uint32_t*>(base + offset);
            if (*key == value) {
                idx = i;
            }
            ++i;
            offset += 0x40;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_1416af290

// @f4 0x1416af2f0
namespace f4m_1416af2f0 {
struct Cls_1416af2f0 {
    void* data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool FUN_1416af2f0(Cls_1416af2f0* self, const uint32_t* key)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uintptr_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            uint8_t* base = static_cast<uint8_t*>(self->data);
            uint32_t value = *reinterpret_cast<uint32_t*>(base + offset);
            if (*key == value) {
                idx = i;
            }
            ++i;
            offset += 0x30;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_1416af2f0

// @f4 0x1416af350
namespace f4m_1416af350 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_1416af350(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416af350

// @f4 0x1416af370
namespace f4m_1416af370 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// class key unknown (no RTTI)
class AnimationBoneTransform {
public:
    uint8_t bytes[0x1C];
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamLoad<AnimationBoneTransform>(NiBinaryStream& stream, AnimationBoneTransform* values, uint32_t count)
{
    stream.Read(values, count * sizeof(AnimationBoneTransform));
}
}   // namespace f4m_1416af370

// @f4 0x1416af390
namespace f4m_1416af390 {
class Stream_1416af390 {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual uint64_t Read(void* buffer, uint64_t size);   // 0x28

    uint64_t position;   // 0x08
    void FUN_1416af390(void* buffer, uint32_t count);
};

void Stream_1416af390::FUN_1416af390(void* buffer, uint32_t count)
{
    position += Read(buffer, (uint64_t)count * 12);
}
}   // namespace f4m_1416af390

// @f4 0x1416af3c0
namespace f4m_1416af3c0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;

    void FUN_1416af3c0(void* buffer);
};

// Reads 1 bytes and moves on by what was read.
void Stream::FUN_1416af3c0(void* buffer)
{
    position += Read(buffer, 1);
}
}   // namespace f4m_1416af3c0

// @f4 0x1416af3e0
namespace f4m_1416af3e0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;

    void FUN_1416af3e0(void* buffer);
};

// Reads 28 bytes and moves on by what was read.
void Stream::FUN_1416af3e0(void* buffer)
{
    position += Read(buffer, 28);
}
}   // namespace f4m_1416af3e0

// @f4 0x1416af400
namespace f4m_1416af400 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;

    void FUN_1416af400(void* buffer);
};

// Reads 12 bytes and moves on by what was read.
void Stream::FUN_1416af400(void* buffer)
{
    position += Read(buffer, 12);
}
}   // namespace f4m_1416af400

// @f4 0x1416af420
namespace f4m_1416af420 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1416af420
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1416af420* m_next;     // 10

	ScatterEntry_1416af420(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1416af420* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1416b0ae0(ScatterEntry_1416af420* a_entry, ScatterEntry_1416af420* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1416af420
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1416af420* m_eolPtr;   // 10

	ScatterEntry_1416af420* FUN_1416b16e0(ScatterEntry_1416af420* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1416af420* Find(ScatterEntry_1416af420* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1416af420* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1416af420(ScatterEntry_1416af420* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1416af420::FUN_1416af420(ScatterEntry_1416af420* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1416af420* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1416af420(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1416af420* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1416af420* freeEntry = FUN_1416b16e0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1416af420* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1416b0ae0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1416af420* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1416af420), entry, sizeof(ScatterEntry_1416af420));
						prev->m_next = freeEntry;
						FUN_1416b0ae0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1416af420

// @f4 0x1416af590
namespace f4m_1416af590 {
extern "C" {
void FUN_141b10830(unsigned int* outSlot, void*, unsigned int);
unsigned char FUN_1416af420(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_1416b2510(void* self);
}

struct EntryOwner_1416af590
{
    char pad_0[0xd8];
    void* entryList_d8;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1416af590(EntryOwner_1416af590* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_1416af420(self, self->entryList_d8, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_1416b2510(self);
        result = FUN_1416af420(self, self->entryList_d8, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1416af590

// @f4 0x1416af630
namespace f4m_1416af630 {
struct AnimationBoneTransform;

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t size;
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage) throw();
ArrayCount* FUN_141b10d00(ArrayCount* count) throw();

struct TransformArray
{
    ArrayStorage storage;
    ArrayCount count;

    TransformArray() throw()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&count);
    }
};

class StanceReference
{
public:
    StanceReference() throw() : references(0) {}


private:
    uint32_t references;
};

template <class Transform>
class AnimationStanceData : public StanceReference
{
public:
    __forceinline AnimationStanceData() throw() {}
    virtual ~AnimationStanceData();

    AnimationStanceData* FUN_1416af630();

private:
    TransformArray sourceTransforms;
    TransformArray targetTransforms;
};

template <>
AnimationStanceData<AnimationBoneTransform>*
AnimationStanceData<AnimationBoneTransform>::FUN_1416af630()
{
    this->AnimationStanceData::AnimationStanceData();
    return this;
}
}   // namespace f4m_1416af630

// @f4 0x1416af680
namespace f4m_1416af680 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *allocator);
extern void FUN_141b10d00(BSTArrayBase *array);

struct AnimationStanceStorage {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;

  AnimationStanceStorage() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&elements);
  }
};

class NiPoint3 {};

class AnimationStanceDataBase {
public:
  AnimationStanceDataBase() : value(0) {}
  uint32_t value;
};

template <class T> class AnimationStanceData : public AnimationStanceDataBase {
public:
  AnimationStanceData();
  virtual ~AnimationStanceData();
  AnimationStanceStorage first;
  AnimationStanceStorage second;
};

// src: RTTI
template <> AnimationStanceData<NiPoint3>::AnimationStanceData() {}
}   // namespace f4m_1416af680

// @f4 0x1416af880
namespace f4m_1416af880 {
class BSFixedString;

extern const void* const DAT_142dc0c20;
extern const void* const DAT_142dc0c40;
void* FUN_1416ad630();
void FUN_1416b2720(void* creatorMap, const BSFixedString& name, void* creator);

// src: reasoned name (vtables AutoRegisterFactory / AutoRegisterCreator for AnimationStanceData<AnimationBoneTransform>)
const void** ConstructAnimationBoneTransformStanceCreator(const void** creator, const BSFixedString& name)
{
    *creator = &DAT_142dc0c20;
    const void** registered = creator;
    char* manager = static_cast<char*>(FUN_1416ad630());
    FUN_1416b2720(manager + 8, name, &registered);
    *creator = &DAT_142dc0c40;
    return creator;
}
}   // namespace f4m_1416af880

// @f4 0x1416af8d0
namespace f4m_1416af8d0 {
template <class T0>
class AnimationStanceData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IAnimationStanceData;
class NiPoint3;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1416b2720(BSFixedString& key, IBSTCreator<IAnimationStanceData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1416ad630();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > > : public BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IAnimationStanceData>* creator = this;
        FUN_1416ad630()->creators.FUN_1416b2720(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnimationStanceData<NiPoint3 >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > > : public AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnimationStanceData<NiPoint3 >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >(key)
{
}
}   // namespace f4m_1416af8d0

// @f4 0x1416af920
namespace f4m_1416af920 {
struct AnimationBoneTransform;
template <class T0>
class AnimationStanceData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IAnimationStanceData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1416b2720(BSFixedString& key, IBSTCreator<IAnimationStanceData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1416ad630();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IAnimationStanceData>* creator = this;
    FUN_1416ad630()->creators.FUN_1416b2720(key, creator);
}
}   // namespace f4m_1416af920

// @f4 0x1416af970
namespace f4m_1416af970 {
template <class T0>
class AnimationStanceData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IAnimationStanceData;
class NiPoint3;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1416b2720(BSFixedString& key, IBSTCreator<IAnimationStanceData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_1416ad630();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IAnimationStanceData>* creator = this;
    FUN_1416ad630()->creators.FUN_1416b2720(key, creator);
}
}   // namespace f4m_1416af970

// @f4 0x1416af9c0
namespace f4m_1416af9c0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1416af9c0: construct the array allocator and base, then return it.
void* FUN_1416af9c0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416af9c0

// @f4 0x1416af9e0
namespace f4m_1416af9e0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1416af9e0: construct the array allocator and base, then return it.
void* FUN_1416af9e0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416af9e0

// @f4 0x1416afab0
namespace f4m_1416afab0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1416afab0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1416afab0

// @f4 0x1416afae0
namespace f4m_1416afae0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1416afae0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1416afae0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1416afae0

// @f4 0x1416afd40
namespace f4m_1416afd40 {
struct Object;

struct Member28_Object
{
	char data[0x10];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	BSTArrayHeapAllocator k10;
	unsigned int u20;
	char pad24[0x4];
	Member28_Object k28;
	Member38_Object k38;
};

extern void* DAT_142dc0b38[];
extern void* DAT_142dc0a78[];
void FUN_1416b09f0(void*, unsigned char);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

void FUN_1416afd40(Object* apThis)
{
	apThis->pVtable = DAT_142dc0b38;
	FUN_1416b09f0(&apThis->k28, 1);
	FUN_141b10fc0(&apThis->k38);
	FUN_141b11250(&apThis->k28);
	if (apThis->k10.data)
	{
	apThis->k10.Deallocate();
	apThis->u20 = 0;
	}
	FUN_141b10fc0(&apThis->u20);
	FUN_141b11250(&apThis->k10);
	apThis->pVtable = DAT_142dc0a78;
}
}   // namespace f4m_1416afd40

// @f4 0x1416afdc0
namespace f4m_1416afdc0 {
uint64_t FUN_140e8d210(uint64_t, uint8_t);
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
uint64_t FUN_141b111f0(uint64_t);

extern unsigned char DAT_142dc0ae8[];
extern unsigned char DAT_142dc0a78[];

uint64_t FUN_1416afdc0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dc0ae8);
    FUN_140e8d210((arg1 + 0x28), 1);
    FUN_141b10fc0(arg1 + 0x38);
    FUN_141b11250(arg1 + 0x28);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value521 == 0)) {
        FUN_141b111f0(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
    }
    FUN_141b10fc0(arg1 + 0x20);
    FUN_141b11250(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dc0a78);
    return reinterpret_cast<uintptr_t>(DAT_142dc0a78);
}
}   // namespace f4m_1416afdc0

// @f4 0x1416afe40
namespace f4m_1416afe40 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1416afe40 {
    uint8_t unk00[0x30];
    void* ptr30;
};

extern "C" void FUN_1416afe40(Cls_1416afe40* self)
{
    void* p = self->ptr30;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
}
}   // namespace f4m_1416afe40

// @f4 0x1416afe80
namespace f4m_1416afe80 {
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void FUN_141b0f450(void* self, void* other);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void FUN_1416afe80(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1416afe80

// @f4 0x1416afed0
namespace f4m_1416afed0 {
// Does nothing (an empty override or callback).
void FUN_1416afed0()
{
}
}   // namespace f4m_1416afed0

// @f4 0x1416afee0
namespace f4m_1416afee0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const DAT_142dc0b80[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData_1416afee0(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = DAT_142dc0b80;
}
}   // namespace f4m_1416afee0

// @f4 0x1416afef0
namespace f4m_1416afef0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const DAT_142dc0b80[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData_1416afef0(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = DAT_142dc0b80;
}
}   // namespace f4m_1416afef0

// @f4 0x1416aff00
namespace f4m_1416aff00 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const DAT_142dc0b80[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData_1416aff00(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = DAT_142dc0b80;
}
}   // namespace f4m_1416aff00

// @f4 0x1416aff10
namespace f4m_1416aff10 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const DAT_142dc0b80[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData_1416aff10(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = DAT_142dc0b80;
}
}   // namespace f4m_1416aff10

// @f4 0x1416aff20
namespace f4m_1416aff20 {
void FUN_1416b09f0(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_1416aff20(void* apArg1)
{
    FUN_1416b09f0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1416aff20

// @f4 0x1416aff50
namespace f4m_1416aff50 {
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1416aff50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray::FUN_1416aff50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1416aff50
