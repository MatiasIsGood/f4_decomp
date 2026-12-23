// src/f4staging/f4blk_141aa0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141aa3660
namespace f4m_141aa3660 {
struct Node_141aa3660 {
    uint8_t unk00[0x80];
    void* key;                
};

struct Container_141aa3660 {
    uint8_t unk00[0x60];
    Node_141aa3660** items;   
    int32_t count;            
};

int FUN_141654840(void* key, void* context);

bool FUN_141aa3660(Container_141aa3660* container, void* context, int32_t* index)
{
    int32_t start = *index;
    if (container->count > start)
    {
        if (FUN_141654840(container->items[start]->key, context) == 0)
            return true;
    }

    int32_t i = 0;
    if (container->count > 0)
    {
        do
        {
            if (FUN_141654840(container->items[i]->key, context) == 0)
            {
                *index = i;
                return true;
            }
            ++i;
        } while (i < container->count);
    }
    return false;
}
}   // namespace f4m_141aa3660

// @f4 0x141aa3720
namespace f4m_141aa3720 {
class FUN_141aa3720_Listener
{
public:
    void unknown000(uint32_t index, float value);
};

class FUN_141aa3720_Object
{
public:
    void FUN_141aa3720(int32_t index, float value);

    float values[12];
    uint32_t states[12];
    FUN_141aa3720_Listener** listeners;
    int32_t listenerCount;
};

void FUN_141aa3720_Object::FUN_141aa3720(int32_t index, float value)
{
    int64_t slot = index;
    int32_t pos = 0;
    float scaled = value;
    states[slot] = pos;
    scaled *= values[slot];
    values[slot] = scaled;
    for (; pos < listenerCount; ++pos)
        listeners[pos]->unknown000(index, value);
}
}   // namespace f4m_141aa3720

// @f4 0x141aa3dd0
namespace f4m_141aa3dd0 {
// src: PC_PDB_2019 0x141aa3dd0
namespace hkString { int strCmp(const char* string1, const char* string2); }

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkxNode
{
public:
    char pad[0x60];
    hkxNode** m_childrenData;  // +0x60 (hkArray<hkRefPtr<hkxNode> >)
    int m_childrenSize;        // +0x68
    int m_childrenCapacity;
    char pad70[0x10];
    const char* m_name;        // +0x80
};

hkxNode* FUN_141aa3dd0(hkxNode* node, const char* name, hkBool returnFirstIfNotFound)
{
    for (int i = 0; i < node->m_childrenSize; ++i)
    {
        hkxNode* child = node->m_childrenData[i];
        if (hkString::strCmp(name, child->m_name) == 0)
            return node->m_childrenData[i];
    }
    if (returnFirstIfNotFound && node->m_childrenSize > 0)
        return node->m_childrenData[0];
    return 0;
}
}   // namespace f4m_141aa3dd0

// @f4 0x141aa3e70
namespace f4m_141aa3e70 {
namespace hkString { int strCmp(const char*, const char*); }
struct NamedObject { char objectState[0x80]; const char* name; };
template<class T> struct hkArray { T* data; int size; unsigned capacity; int getSize() const { return size; } const T& operator[](int i) const { return data[i]; } };
struct ObjectCollection { char collectionState[0x60]; hkArray<NamedObject*> objects; NamedObject* FUN_141aa3e70(const char*, NamedObject*) const; };
NamedObject* ObjectCollection::FUN_141aa3e70(const char* name, NamedObject* previous) const {
    const int initialCount = objects.getSize();
    int index = 0;
    for (; index < initialCount; ++index) {
        if (objects[index] == previous) break;
    }
    for (++index; index < objects.getSize(); ++index) {
        if (hkString::strCmp(name, objects[index]->name) == 0)
            return objects[index];
    }
    return 0;
}
}   // namespace f4m_141aa3e70
