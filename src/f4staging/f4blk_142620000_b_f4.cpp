// src/f4staging/f4blk_142620000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14262b6c0
namespace f4m_14262b6c0 {
struct Worker_14262ca40;
void FUN_14262c960(Worker_14262ca40*);
extern void (*DAT_1465a34c0)(void*);

struct Element_14262b6c0
{
    ~Element_14262b6c0() {}
    void* value;
};

struct List_14262b6c0
{
    ~List_14262b6c0()
    {
        if (first) {
            for (Element_14262b6c0* it = first; it != last; ++it) {
                it->~Element_14262b6c0();
            }
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }

    Element_14262b6c0* first;
    Element_14262b6c0* last;
    Element_14262b6c0* end;
};

struct Thread_14262b6c0
{
    ~Thread_14262b6c0()
    {
        if (running) {
            FUN_14262c960(reinterpret_cast<Worker_14262ca40*>(this));
            running = false;
        }
    }

    unsigned char state[0x128];
    bool running;
};

struct Object_14262b6c0
{
    unsigned char head[8];
    List_14262b6c0 list;
    unsigned char gap20[0x18];
    Thread_14262b6c0 thread;
};

void FUN_14262b6c0(Object_14262b6c0* object)
{
    if (object) {
        object->~Object_14262b6c0();
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14262b6c0

// @f4 0x14262b720
namespace f4m_14262b720 {
struct Worker_14262ca40;
void FUN_14262c960(Worker_14262ca40*);
extern void (*DAT_1465a34c0)(void*);

struct Element_14262b720
{
    ~Element_14262b720() {}
    void* value;
};

struct List_14262b720
{
    ~List_14262b720()
    {
        if (first) {
            for (Element_14262b720* it = first; it != last; ++it) {
                it->~Element_14262b720();
            }
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }

    Element_14262b720* first;
    Element_14262b720* last;
    Element_14262b720* end;
};

struct Thread_14262b720
{
    ~Thread_14262b720()
    {
        if (running) {
            FUN_14262c960(reinterpret_cast<Worker_14262ca40*>(this));
            running = false;
        }
    }

    unsigned char state[0x128];
    bool running;
};

struct Object_14262b720
{
    unsigned char head[8];
    List_14262b720 list;
    unsigned char gap20[0x18];
    Thread_14262b720 thread;
};

void FUN_14262b720(Object_14262b720* object)
{
    if (object) {
        object->~Object_14262b720();
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14262b720
