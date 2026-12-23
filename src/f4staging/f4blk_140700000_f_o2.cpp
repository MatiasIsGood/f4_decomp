// src/f4staging/f4blk_140700000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14070f110
namespace f4m_14070f110 {
extern "C" void FUN_140716ee0(void* self, void* ptr);

struct Cls_14070f110_1 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x10];
    void* ptr28;
    uint8_t unk30[0x30];
};

struct Cls_14070f110_2 {
    uint8_t unk00[0x48];
    void (*fn48)();
};

extern "C" void FUN_14070f110(void* self, void* a2, void* a3)
{
    Cls_14070f110_1* p = *reinterpret_cast<Cls_14070f110_1**>(reinterpret_cast<uint8_t*>(a2) + 8);
    if (p->ptr28 == nullptr && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x30) == 0) {
        Cls_14070f110_2* v = *reinterpret_cast<Cls_14070f110_2**>(self);
        v->fn48();
    }
    void* rdx = p->ptr10;
    if (rdx != nullptr) {
        FUN_140716ee0(a3, rdx);
    }
}
}   // namespace f4m_14070f110

// @f4 0x14070f160
namespace f4m_14070f160 {
extern "C" int FUN_140db8920(void* self);
extern "C" void FUN_140711460(void* self, void* arg);
extern "C" void FUN_14070f300(void* self, void* arg);

extern "C" void FUN_14070f160(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300) == nullptr) {
        return;
    }
    int result = FUN_140db8920(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        FUN_140711460(self, arg);
        return;
    }
    FUN_14070f300(self, arg);
}
}   // namespace f4m_14070f160

// @f4 0x14070f1d0
namespace f4m_14070f1d0 {
class BGSProcedureUseWeapon; // src: RTTI
class IProcedure;            // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>    ProcedureUseWeaponCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03220;
extern "C" uint64_t      DAT_145a05a80;
extern "C" uint32_t      DAT_145a05a88;
extern "C" void          DAT_142bbc3a0();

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

void RegisterProcedureUseWeaponFactory() // src: RTTI
{
    DAT_145a03220.Assign( "UseWeapon" );

    if ( ( DAT_145a05a88 & 1 ) == 0 )
    {
        DAT_145a05a88 |= 1;
        void* self = new ( &DAT_145a05a80 )
            AutoRegisterFactory<ProcedureUseWeaponCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03220.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03220, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05a80 )
            AutoRegisterCreator<BGSProcedureUseWeapon, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbc3a0 );
    }
}
}   // namespace f4m_14070f1d0
