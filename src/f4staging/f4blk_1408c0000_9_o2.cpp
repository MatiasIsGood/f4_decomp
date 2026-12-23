// src/f4staging/f4blk_1408c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1408c9cb0
namespace f4m_1408c9cb0 {
// src: PC_PDB_2019 0x1408c9cb0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0 and for unsigned short 0x140043f70, SaveSimpleData<unsigned int> 0x140041a70
// and <unsigned short> 0x140041a20)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned short), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

namespace CombatMathUtilities
{
    // src: PDB 1.10.155 (members, QValid, QType, QID, QFlags), as the game's own copies of the accessors read them
    // (0x1409b3290, 0x140879df0, 0x1401bb250)
    class Shape
    {
    public:
        bool QValid() const { return ucType < 0xFF; }
        unsigned char QType() const { return ucType; }
        unsigned short QID() const { return usID; }
        const CombatFlagsT<char>& QFlags() const { return Flags; }

    private:
        unsigned short usID;
        unsigned char ucType;
        CombatFlagsT<char> Flags;
    };

    // src: PDB 1.10.155 (members; the size, 0x40)
    struct ShapeData
    {
        unsigned int uiShapeTypeID;
        uint8_t unknown004[0x24];
        void (*pSaveFunction)(BGSSaveGameBuffer*, const Shape&);
        uint8_t unknown030[0x10];
    };

    void Save(BGSSaveGameBuffer* apSaveGameBuffer, const Shape& arShape);
}

// CombatMathUtilities::pShapeDataArray (src: PDB 1.10.155), the table of shape kinds by type, not named in the shared
// map
extern CombatMathUtilities::ShapeData* DAT_145a5cf48;

// Saves the shape's kind (an id that stays valid across versions, or all bits set for an invalid shape) and, for a
// valid shape, its id, its flags and then its own data through its kind's save function. The metadata argument is
// unused by these writes and the game's code shows no value for it: written 0.
void CombatMathUtilities::Save(BGSSaveGameBuffer* apSaveGameBuffer, const Shape& arShape)
{
    unsigned int uishapeTypeID = arShape.QValid() ? DAT_145a5cf48[arShape.QType()].uiShapeTypeID : 0xFFFFFFFF;
    apSaveGameBuffer->SaveData(&uishapeTypeID, sizeof(uishapeTypeID), 0);
    if (uishapeTypeID != 0xFFFFFFFF)
    {
        unsigned short usshapeID = arShape.QID();
        apSaveGameBuffer->SaveData(&usshapeID, sizeof(usshapeID), 0);
        arShape.QFlags().SaveGame(apSaveGameBuffer);
        DAT_145a5cf48[arShape.QType()].pSaveFunction(apSaveGameBuffer, arShape);
    }
}
}   // namespace f4m_1408c9cb0

// @f4 0x1408c9d80
namespace f4m_1408c9d80 {
extern "C"
{
    extern unsigned int DAT_145a5cf40;      // uiShapeTypeCounter
    extern unsigned __int64 DAT_145a5cf48;  // pShapeDataArray
}

struct BGSLoadGameBuffer;

struct CombatFlagsT  // src: PDB 1.10.155
{
    unsigned char value;
};

struct Shape  // src: PDB 1.10.155
{
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT Flags;
};

typedef void(__fastcall* ShapeLoadFunction)(BGSLoadGameBuffer*, Shape&);

struct ShapeData  // src: PDB 1.10.155
{
    unsigned int uiShapeTypeID;
    unsigned char padding[0x2C];
    ShapeLoadFunction pLoadFunction;
    unsigned char padding2[8];
};

extern "C"
{
    void FUN_140d06e20(BGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize);
    void FUN_1408aafe0(CombatFlagsT* apFlags, BGSLoadGameBuffer* apBuffer);
}

// CombatMathUtilities::Load  // src: PC_PDB_2019 0x1408c9d80
void FUN_1408c9d80(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape)
{
    unsigned int uishapeTypeID = 0;
    FUN_140d06e20(apLoadGameBuffer, &uishapeTypeID, sizeof(uishapeTypeID), sizeof(uishapeTypeID));

    if (uishapeTypeID != 0xFFFFFFFFu)
    {
        unsigned int typeIndex = 0;
        unsigned int i = 0;
        if (DAT_145a5cf40 != 0)
        {
            ShapeData* pShapeData = (ShapeData*)DAT_145a5cf48;
            for (; i < DAT_145a5cf40; ++i)
            {
                if (pShapeData->uiShapeTypeID == uishapeTypeID)
                {
                    typeIndex = i;
                    break;
                }
                ++pShapeData;
            }
        }
        arShape.ucType = (unsigned char)typeIndex;

        unsigned short usshapeID = 0;
        FUN_140d06e20(apLoadGameBuffer, &usshapeID, sizeof(usshapeID), sizeof(usshapeID));
        arShape.usID = usshapeID;

        FUN_1408aafe0(&arShape.Flags, apLoadGameBuffer);

        ShapeData* pShapeData = (ShapeData*)DAT_145a5cf48;
        pShapeData[arShape.ucType].pLoadFunction(apLoadGameBuffer, arShape);
    }
    else
    {
        arShape.ucType = 0xFF;
        return;
    }
}
}   // namespace f4m_1408c9d80

// @f4 0x1408c9e60
namespace f4m_1408c9e60 {
// A growable list of 160-byte entries. Two entries are stored inline at 0x08;
// the high bit of flags marks a heap block instead.  src: reasoned name
struct Entry {
    uint16_t formId;     // 0x00
    uint8_t  typeIndex;  // 0x02
    uint8_t  unk03;      // 0x03
    uint32_t unk04;      // 0x04
    uint32_t unk08;      // 0x08
    uint32_t unk0C;      // 0x0C
    uint32_t unk10;      // 0x10
    uint32_t unk14;      // 0x14
    uint32_t unk18;      // 0x18
    uint32_t unk1C;      // 0x1C
    uint32_t unk20;      // 0x20
    uint32_t unk24;      // 0x24
    uint32_t unk28;      // 0x28
    uint32_t unk2C;      // 0x2C
    uint32_t unk30;      // 0x30
    uint32_t unk34;      // 0x34
    uint32_t unk38;      // 0x38
    uint32_t unk3C;      // 0x3C
    uint32_t unk40;      // 0x40
    uint32_t unk44;      // 0x44
    uint32_t unk48;      // 0x48
    uint32_t unk4C;      // 0x4C
    uint32_t unk50;      // 0x50
    uint32_t unk54;      // 0x54
    uint32_t unk58;      // 0x58
    uint32_t unk5C;      // 0x5C
    uint32_t unk60;      // 0x60
    uint32_t unk64;      // 0x64
    uint32_t unk68;      // 0x68
    uint32_t unk6C;      // 0x6C
    uint32_t unk70;      // 0x70
    uint32_t unk74;      // 0x74
    uint32_t unk78;      // 0x78
    uint32_t unk7C;      // 0x7C
    uint32_t unk80;      // 0x80
    uint32_t unk84;      // 0x84
    uint32_t unk88;      // 0x88
    uint32_t unk8C;      // 0x8C
    uint32_t unk90;      // 0x90
    uint32_t unk94;      // 0x94
    uint32_t unk98;      // 0x98
    uint32_t unk9C;      // 0x9C
};

class EntryList {
public:
    Entry* Get(uint32_t index) {
        Entry* items = inlineItems;
        if (!(flags & 0x80000000u))
            items = heapItems;
        return &items[index];
    }

    uint32_t flags;                 // 0x00
    uint32_t unk04;                 // 0x04
    union {
        Entry* heapItems;           // 0x08
        Entry inlineItems[2];       // 0x08
    };
    uint32_t count;                 // 0x148
};

extern void FUN_140d09c70(void* writer, uint32_t value);
extern void FUN_1408c9cb0(void* writer, Entry* entry);

void FUN_1408c9e60(void* writer, EntryList* list) {
    FUN_140d09c70(writer, list->count);
    for (uint32_t index = 0; index < list->count; index++) {
        Entry* entry = list->Get(index);
        FUN_1408c9cb0(writer, entry);
    }
}
}   // namespace f4m_1408c9e60

// @f4 0x1408c9ee0
namespace f4m_1408c9ee0 {
// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadVariableSizedValue)
class BGSLoadGameBuffer {
public:
    uint32_t LoadVariableSizedValue();
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d0ef30[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown1408c9ee0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

namespace CombatMathUtilities {

// The common head of every combat shape.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint16_t usID;
    uint8_t ucType;
    int8_t Flags;
};

// Storage big enough for any shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class __declspec(align(16)) GenericShape {
public:
    GenericShape() { GetShape().ucType = 0xff; }

    Shape& GetShape() { return *reinterpret_cast<Shape*>(pBuffer); }

    uint8_t pBuffer[160];
};

// A BSTSmallArray<GenericShape, 2>.
class Unknown1408c9ee0Array {
public:
    GenericShape* Data()
    {
        if (allocator.capacityAndFlag & 0x80000000) {
            return reinterpret_cast<GenericShape*>(&local);
        }
        return static_cast<GenericShape*>(heap);
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[320];
    };
    BSTArrayBase base;
};

// A set of combat shapes.  src: PC_PDB_2019 CombatMathUtilities::ShapeCollection
class ShapeCollection {
public:
    Unknown1408c9ee0Array ShapeArray;
};

void Load(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape);
void Load(BGSLoadGameBuffer* apLoadGameBuffer, ShapeCollection& arShapeCollection);

// Reads the shapes of a collection from a save game.  src: PC_PDB_2019 0x1408c9ee0
void Load(BGSLoadGameBuffer* apLoadGameBuffer, ShapeCollection& arShapeCollection)
{
    arShapeCollection.ShapeArray.Clear();
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < count; ++i) {
        GenericShape shape;
        Load(apLoadGameBuffer, shape.GetShape());
        Unknown1408c9ee0Array& shapes = arShapeCollection.ShapeArray;
        Unknown1408c9ee0Functor functor;
        functor.vtable = DAT_142d0ef30;
        functor.allocator = &shapes.allocator;
        uint32_t index = shapes.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), shapes.allocator.capacityAndFlag & 0x7fffffff, sizeof(GenericShape));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&shapes.Data()[index]) GenericShape(shape);
        }
    }
}

}
}   // namespace f4m_1408c9ee0
