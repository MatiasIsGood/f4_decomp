// src/f4staging/f4blk_141c00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c04ee0
namespace f4m_141c04ee0 {
struct ContactEvent;
typedef uint32_t (*ContactCallback)(ContactEvent* event);

struct ContactData
{
    ContactCallback Callback() const
    {
        const size_t callbackOffset = 0x50;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const ContactCallback*>(storage + callbackOffset);
    }
};

struct ContactObject
{
    ContactData* Data() const
    {
        const size_t contactDataOffset = 0x100;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ContactData* const*>(storage + contactDataOffset);
    }
};

struct ContactPoint
{
    float x;
    float y;
    float z;

    void CopyFrom(const ContactPoint& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

struct ContactEvent
{
    ContactObject* first;
    ContactObject* second;
    ContactObject* firstFallback;
    ContactObject* secondFallback;
    void* firstShape;
    void* secondShape;
    ContactPoint firstPoint;
    ContactPoint secondPoint;
};

inline ContactData* FindData(ContactObject* object, ContactObject* const& fallback)
{
    ContactData* data = object->Data();
    if (!data)
        data = fallback->Data();
    return data;
}

uint32_t FUN_141c04ee0(void* dispatcher, ContactEvent& event)
{
    uint32_t firstResult = 0;
    uint32_t secondResult = 0;
    if (event.first)
    {
        ContactData* data = FindData(event.first, event.firstFallback);
        if (data)
        {
            ContactCallback callback = data->Callback();
            if (callback)
                firstResult = callback(&event);
        }
    }

    ContactObject* second = event.second;
    if (second)
    {
        ContactData* data = FindData(second, event.secondFallback);
        if (data)
        {
            ContactCallback callback = data->Callback();
            if (callback)
            {
                ContactObject* first = event.first;
                event.first = second;
                event.second = first;

                ContactPoint point;
                point.CopyFrom(event.firstPoint);
                event.firstPoint.CopyFrom(event.secondPoint);
                event.secondPoint.CopyFrom(point);
                secondResult = callback(&event);
            }
        }
    }

    if (firstResult || secondResult)
        return firstResult == 2 || secondResult == 2 ? 2 : 1;
    return 0;
}
}   // namespace f4m_141c04ee0
