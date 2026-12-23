// src/f4staging/f4blk_1418c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418c1e10
namespace f4m_1418c1e10 {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};


void* FUN_1418c1e10(Object* apArg1)
{
    return &apArg1->me0;
}
}   // namespace f4m_1418c1e10

// @f4 0x1418c1e20
namespace f4m_1418c1e20 {
class hkbSceneModifier;
class hkbCharacter;
class hkbWorldListener;

// Havok's growing array: the block, the count and the capacity with its flags.
template <class T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Reference-counted pointer.
template <class T>
class hkRefPtr
{
public:
    T* m_ptr;
};

// The header every Havok reference-counted object carries.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    short m_referenceCount;            // 0x08
    unsigned short m_memSizeAndFlags;  // 0x0a
};

// Symbol names and their ids, as the behaviour linker keeps them.
class hkbSymbolLinker
{
public:
    ~hkbSymbolLinker();

    void* m_symbols;         // 0x00
    int m_symbolCount;       // 0x08
    int m_symbolCapacity;    // 0x0c
    void* m_mapData;         // 0x10
    int m_mapSize;           // 0x18
    int m_mapCapacity;       // 0x1c
    void* m_cache;           // 0x20
};

// Four-float vector of the SSE build the behaviour world keeps its directions in.
typedef __m128 hkVector4f;

class hkbWorld : public hkReferencedObject
{
public:
    void setUp(const hkVector4f& up);

    hkArray<hkRefPtr<hkbSceneModifier> > m_sceneModifiers;  // 0x10
    hkArray<hkbCharacter*> m_characters;                    // 0x20
    hkArray<hkbWorldListener*> m_listeners;                 // 0x30
    hkbSymbolLinker m_eventLinker;                          // 0x40
    hkbSymbolLinker m_variableLinker;                       // 0x68
    hkbSymbolLinker m_attributeLinker;                      // 0x90
    hkbSymbolLinker m_characterPropertyLinker;              // 0xb8
    hkVector4f m_up;                                        // 0xe0
};

// src: PC_PDB_2019 0x1418c1e20
void hkbWorld::setUp(const hkVector4f& up)
{
    m_up = up;
}
}   // namespace f4m_1418c1e20

// @f4 0x1418c1e40
namespace f4m_1418c1e40 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbWorld;

class hkbCharacter : public hkReferencedObject
{
public:
    void setWorld(hkbWorld* world);
    void activate();
};

class hkbWorldListener
{
public:
    virtual void Slot0();
    virtual void characterAddedCallback(hkbCharacter* character);
};

template <class T>
struct hkArray
{
    void pushBack(T v)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = v;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbWorld : public hkReferencedObject
{
public:
    void addCharacter(hkbCharacter* character, bool activateCharacter);

    char pad10[0x10];
    hkArray<hkbCharacter*> m_characters;        // 0x20
    hkArray<hkbWorldListener*> m_listeners;     // 0x30
};

// src: PC_PDB_2019 0x1418c1e40
void hkbWorld::addCharacter(hkbCharacter* character, bool activateCharacter)
{
    if (character)
    {
        character->addReference();
        m_characters.pushBack(character);
        character->setWorld(this);
        if (activateCharacter)
            character->activate();
        for (int i = 0; i < m_listeners.m_size; i++)
            m_listeners.m_data[i]->characterAddedCallback(character);
    }
}
}   // namespace f4m_1418c1e40

// @f4 0x1418c1f20
namespace f4m_1418c1f20 {
class hkbWorld;
class hkbCharacter;

class hkbAttachmentManager {
public:
    void detachCharacter(hkbCharacter* character);
};

class hkbCharacter : public hkReferencedObject {
public:
    void deactivate(bool deactivateBehavior);
    void setWorld(hkbWorld* world);
};

class hkbWorldListener {
public:
    virtual ~hkbWorldListener();
    virtual void characterAdded(hkbCharacter* character);
    virtual void characterRemoved(hkbCharacter* character);
};

class hkbWorld : public hkReferencedObject {
public:
    void removeCharacter(hkbCharacter* character, bool deactivate, bool deactivateBehavior);

private:
    char m_worldStateBeforeCharacters[0x10];
    hkArray<hkbCharacter*> m_characters;
    hkArray<hkbWorldListener*> m_listeners;
    char m_worldStateBeforeAttachmentManager[0xb0];
    hkbAttachmentManager* m_attachmentManager;
};

// src: PC_PDB_2019 0x1418c1f20
void hkbWorld::removeCharacter(hkbCharacter* character, bool deactivate, bool deactivateBehavior)
{
    const int characterIndex = m_characters.indexOf(character);
    if (m_attachmentManager)
        m_attachmentManager->detachCharacter(character);
    m_characters.removeAt(characterIndex);
    if (deactivate)
        character->deactivate(deactivateBehavior);
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->characterRemoved(character);
    character->setWorld(nullptr);
    character->removeReference();
}
}   // namespace f4m_1418c1f20
