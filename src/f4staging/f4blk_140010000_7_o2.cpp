// src/f4staging/f4blk_140010000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140017870
namespace f4m_140017870 {
extern int DAT_1438cce04;
void* FUN_140d89690(void*, void*);
void FUN_140025040(void*, void*);

struct A {
    char pad[0x9c];
    int field9c;
};

struct Arg2 {
    void* field0;
    A* field8;
};

void FUN_140017870(void*, Arg2* arg2)
{
    A* a = arg2->field8;
    if (a->field9c != DAT_1438cce04)
        return;
    void** p0 = (void**)arg2->field0;
    void* b = *p0;
    void* tmp;
    void* r = FUN_140d89690(b, &tmp);
    a->field9c = *(int*)r;
    FUN_140025040((char*)b + 0x170, (char*)a + 8);
}
}   // namespace f4m_140017870

// @f4 0x140017a80
namespace f4m_140017a80 {
class BGSProcedureRange; // src: RTTI
class IProcedure;        // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureRange, IProcedure>        ProcedureRangeCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_1458ceae0;
extern "C" uint64_t      DAT_1458ceaf8;
extern "C" uint32_t      DAT_1458ceb00;
extern "C" void          DAT_142b51d70();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureRangeFactory() // src: RTTI
{
    DAT_1458ceae0.Assign( "Range" );

    if ( ( DAT_1458ceb00 & 1 ) == 0 )
    {
        DAT_1458ceb00 |= 1;
        void* self = new ( &DAT_1458ceaf8 )
            AutoRegisterFactory<ProcedureRangeCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_1458ceae0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_1458ceae0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_1458ceaf8 ) AutoRegisterCreator<BGSProcedureRange, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142b51d70 );
    }
}
}   // namespace f4m_140017a80
