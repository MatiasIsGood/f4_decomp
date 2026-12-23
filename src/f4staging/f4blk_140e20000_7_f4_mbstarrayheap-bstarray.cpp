// src/f4staging/f4blk_140e20000_7_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140e27040
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e27040 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and local names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies (0x140011fe0,
// 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, SetAllocSize, Add, AddUninitialized
// and ConstructItems with their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    bool SetAllocSize(unsigned int aiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), aiAllocSize,
                                          sizeof(T));
    }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (members, the constructor from the two values and the copy constructor it declares, with their
// parameters)
template <class FirstType, class SecondType>
struct BSTTuple
{
    BSTTuple(const FirstType& arFirst, const SecondType& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (the virtual destructor, members, GetFormID and GetFormByNumericID; GetFormID with the body of the
// game's own copy 0x1400234c0); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return iFormID; }
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);

private:
    uint8_t unknown008[0xC];
    unsigned int iFormID;
    uint8_t unknown018[0x8];
};

// src: PDB 1.10.155 (base; the size, 0x190); a private stand-in until include/ has it
class ActorValueInfo : public TESForm
{
private:
    uint8_t unknown020[0x170];
};

// src: PDB 1.10.155 (LoadVariableSizedValue, LoadDataEndian, LoadFormID and the member template LoadFormID with their
// parameters and local); the template with the body of the game's own copy of its ActorValueInfo instance in this unit
// (0x140e27370); a private stand-in until include/ has it
class BGSLoadGameBuffer
{
public:
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
    bool LoadFormID(unsigned int& aiFormID);

    template <class T>
    bool LoadFormID(T*& arpForm)
    {
        unsigned int iformID = 0;
        bool result = LoadFormID(iformID);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(iformID));
        return result;
    }

private:
    uint8_t unknown000[0x28];
};

// src: PDB 1.10.155 (base; the size, 0x50); a private stand-in until include/ has it
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
private:
    uint8_t unknown028[0x28];
};

namespace
{
// `anonymous namespace'::LoadValueData for a float (src: PDB 1.10.155, function and parameter names): the value read as
// one endian-swapped float
void LoadValueData(BGSLoadFormBuffer* apLoadGameBuffer, float& arIntoData)
{
    apLoadGameBuffer->LoadDataEndian(&arIntoData, sizeof(float), sizeof(float));
}
}

// `anonymous namespace'::LoadActorValueData<float> (src: PDB 1.10.155, function, parameter and local names), the
// instance for float values, under its placeholder because a function template in the anonymous namespace cannot be
// bound. Reads a count, makes room for that many more entries, then reads each actor value and its value and adds the
// pair for every actor value that still exists.
void FUN_140e27040(BGSLoadFormBuffer* apLoadGameBuffer,
                   BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>& arIntoData)
{
    const unsigned int count = apLoadGameBuffer->LoadVariableSizedValue();
    if (count)
    {
        const unsigned int newSize = arIntoData.size + count;
        if (newSize > arIntoData.QAllocSize())
            arIntoData.SetAllocSize(newSize);

        for (unsigned int i = 0; i < count; ++i)
        {
            const ActorValueInfo* actorValue;
            apLoadGameBuffer->LoadFormID(actorValue);
            float data;
            LoadValueData(apLoadGameBuffer, data);
            if (actorValue)
            {
                BSTTuple<unsigned int, float> kitem(actorValue->GetFormID(), data);
                arIntoData.Add(kitem);
            }
        }
    }
}
}   // namespace f4m_140e27040
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e271c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e271c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and local names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies (0x140011fe0,
// 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, SetAllocSize, Add, AddUninitialized
// and ConstructItems with their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    bool SetAllocSize(unsigned int aiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), aiAllocSize,
                                          sizeof(T));
    }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (members, the constructor from the two values and the copy constructor it declares, with their
// parameters)
template <class FirstType, class SecondType>
struct BSTTuple
{
    BSTTuple(const FirstType& arFirst, const SecondType& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (the virtual destructor, members, GetFormID and GetFormByNumericID; GetFormID with the body of the
// game's own copy 0x1400234c0); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return iFormID; }
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);

private:
    uint8_t unknown008[0xC];
    unsigned int iFormID;
    uint8_t unknown018[0x8];
};

// src: PDB 1.10.155 (base; the size, 0x190); a private stand-in until include/ has it
class ActorValueInfo : public TESForm
{
private:
    uint8_t unknown020[0x170];
};

// src: PDB 1.10.155 (LoadVariableSizedValue, LoadDataEndian, LoadFormID and the member template LoadFormID with their
// parameters and local); the template with the body of the game's own copy of its ActorValueInfo instance in this unit
// (0x140e27370); a private stand-in until include/ has it
class BGSLoadGameBuffer
{
public:
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
    bool LoadFormID(unsigned int& aiFormID);

    template <class T>
    bool LoadFormID(T*& arpForm)
    {
        unsigned int iformID = 0;
        bool result = LoadFormID(iformID);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(iformID));
        return result;
    }

private:
    uint8_t unknown000[0x28];
};

// src: PDB 1.10.155 (member, the default and copy constructors with its parameter; the constructors with the bodies of
// the game's own copies 0x140e257e0 and 0x140e25800); a private stand-in until include/ has it
struct Modifiers
{
    Modifiers()
    {
        for (int i = 0; i < 3; ++i)
            fModifiers[i] = 0.0f;
    }

    Modifiers(const Modifiers& arThat)
    {
        for (int i = 0; i < 3; ++i)
            fModifiers[i] = arThat.fModifiers[i];
    }

    float fModifiers[3];
};

// src: PDB 1.10.155 (base; the size, 0x50); a private stand-in until include/ has it
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
private:
    uint8_t unknown028[0x28];
};

namespace
{
// `anonymous namespace'::LoadValueData for modifiers (src: PDB 1.10.155, function and parameter names): each of the
// three values read as an endian-swapped float
void LoadValueData(BGSLoadFormBuffer* apLoadGameBuffer, Modifiers& arIntoData)
{
    for (int i = 0; i < 3; ++i)
        apLoadGameBuffer->LoadDataEndian(&arIntoData.fModifiers[i], sizeof(float), sizeof(float));
}
}

// `anonymous namespace'::LoadActorValueData<Modifiers> (src: PDB 1.10.155, function, parameter and local names), the
// instance for modifier values, under its placeholder because a function template in the anonymous namespace cannot be
// bound. Reads a count, makes room for that many more entries, then reads each actor value and its value and adds the
// pair for every actor value that still exists.
void FUN_140e271c0(BGSLoadFormBuffer* apLoadGameBuffer,
                   BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>& arIntoData)
{
    const unsigned int count = apLoadGameBuffer->LoadVariableSizedValue();
    if (count)
    {
        const unsigned int newSize = arIntoData.size + count;
        if (newSize > arIntoData.QAllocSize())
            arIntoData.SetAllocSize(newSize);

        for (unsigned int i = 0; i < count; ++i)
        {
            const ActorValueInfo* actorValue;
            apLoadGameBuffer->LoadFormID(actorValue);
            Modifiers data;
            LoadValueData(apLoadGameBuffer, data);
            if (actorValue)
            {
                BSTTuple<unsigned int, Modifiers> kitem(actorValue->GetFormID(), data);
                arIntoData.Add(kitem);
            }
        }
    }
}
}   // namespace f4m_140e271c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
