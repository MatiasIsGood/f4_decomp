// src/f4staging/f4blk_1426c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <vector>

// @f4 0x1426cb070
namespace f4m_1426cb070 {
namespace bnet {
class ElementNode;
class ErrorMessage;
enum BNetError : uint64_t { kSuccess = 0, kMissingField = 0x2000000000005ULL };
struct JsonSubString {
    const char* text;
    size_t length;
    JsonSubString() : text(0), length(0) {}
};
template<size_t N> struct MappingString {
    char *first, *last, *limit;
    size_t length;
    char local[N];
};
struct Publisher { uint64_t details[12]; };
struct Entitlement { uint64_t details[154]; };
struct EntitlementsType { enum Status { kUnknown }; };
struct BaseMapping {
    EntitlementsType::Status status;
    Publisher publisher;
    Entitlement entitlement;
    MappingString<40> buid;
    unsigned entitlementMappingID;
    MappingString<40> creationDate, modifyDate;
    MappingString<240> annotation;
};
template<class T, int> class Optional;
extern Optional<EntitlementsType::Status, 1> FUN_142606550(const char*);
struct Conversion {
    const char* name;
    const ElementNode* node;
    BNetError* result;
    ErrorMessage* errors;
};
extern bool FUN_1426c8f90(const Conversion*, const char*, Optional<EntitlementsType::Status,1> (*)(const char*), EntitlementsType::Status&, bool);
extern int FUN_14269fb10(const ElementNode*, const char*, const ElementNode**);
extern bool FUN_1426cb430(const ElementNode*, Publisher*, const char*, BNetError*, ErrorMessage*);
extern int FUN_1426a0030(const ElementNode*, const char*, JsonSubString*);
extern void FUN_1426a1070(const JsonSubString*, MappingString<40>*);
extern void FUN_1426629d0(const JsonSubString*, MappingString<40>*);
extern bool FUN_1426de910(const Conversion*, const char*, unsigned&, bool);
extern void FUN_1426c9530(const JsonSubString*, MappingString<240>*);
extern bool FUN_1426cb540(const ElementNode*, Entitlement*, BNetError*, ErrorMessage*);
extern ErrorMessage* FUN_142694bc0(ErrorMessage*, const char*, ...);
static inline bool missing(ErrorMessage& errors, BNetError& result, const char* name, const char* key) {
    FUN_142694bc0(&errors, "%s: \"%s\" not found in JSON", name, key);
    result = kMissingField;
    return false;
}

// src: STRING "ConvertBaseMapping"
bool ConvertBaseMapping(const ElementNode* node, BaseMapping& mapping, BNetError& result, ErrorMessage& errors) {
    const char* name = "ConvertBaseMapping";
    Conversion convertID;
    {
        Conversion convertEnum = {name, node, &result, &errors};
        convertID = convertEnum;
        if (!FUN_1426c8f90(&convertEnum, "status", FUN_142606550, mapping.status, false))
            return false;
    }
    const ElementNode* child;
    {
        if (!FUN_14269fb10(node, "publisher", &child)) {
            if (!FUN_1426cb430(child, &mapping.publisher, "publisherID", &result, &errors))
                return false;
        } else {
            return missing(errors, result, name, "publisher");
        }
    }
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "creationDate", &value))
            FUN_1426a1070(&value, &mapping.creationDate);
        else
            return missing(errors, result, name, "creationDate");
    }
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "modifyDate", &value))
            FUN_1426a1070(&value, &mapping.modifyDate);
    }
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "buid", &value))
            FUN_1426629d0(&value, &mapping.buid);
        else
            return missing(errors, result, name, "buid");
    }
    if (!FUN_1426de910(&convertID, "entitlementMappingID", mapping.entitlementMappingID, false))
        return false;
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "annotation", &value))
            FUN_1426c9530(&value, &mapping.annotation);
    }
    if (!FUN_14269fb10(node, "entitlement", &child))
        FUN_1426cb540(child, &mapping.entitlement, &result, &errors);
    else
        missing(errors, result, name, "entitlement");
    result = kSuccess;
    return true;
}
}
}   // namespace f4m_1426cb070

// @f4 0x1426cb2e0
namespace f4m_1426cb2e0 {
// Reads the "categoryID" field from a JSON object into the caller's output.
// src: string "categoryID" in the executable; generic reader at 0x1426cb430.
extern "C" bool FUN_1426cb430(void* context, void* record, const char* key, void* outValue, void* error);

bool ReadCategoryID(void* context, void* record, void* outValue, void* error) {
    return FUN_1426cb430(context, record, "categoryID", outValue, error);
}
}   // namespace f4m_1426cb2e0

// @f4 0x1426cb300
namespace f4m_1426cb300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x728];
    unsigned char m728;
    uint8_t pad729[0x7];
    unsigned char m730;
    uint8_t pad731[0x47];
    unsigned char m778;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

struct StackObj30
{
    const char* m0;
    void* m8;
    void* m10;
    void* m18;
};

void FUN_1426629d0(void*, void*);
void FUN_142694bc0(void*, const char*, const char*, const char*);
int FUN_1426a0030(void*, const char*, void*);
void FUN_1426a1070(void*, void*);
unsigned char FUN_1426cb070(void*, void*, void*, void*);
unsigned char FUN_1426de750(void*, const char*, void*, int);

void FUN_1426cb300(void* apArg1, Object* apArg2, Object2* apArg3, void* apArg4, unsigned char apArg5)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    tmp.m8 = apArg1;
    tmp.m0 = "ConvertConsumeResponse";
    tmp.m10 = apArg3;
    tmp.m18 = apArg4;
    if ((FUN_1426cb070(apArg1, apArg2, apArg3, apArg4)) != 0)
    {
        if (apArg5 == 0)
        {
            tmp2.m0 = 0;
            tmp2.m8 = 0;
            if ((FUN_1426a0030(apArg1, "consumptionDate", &tmp2)) == 0)
            {
                FUN_1426a1070(&tmp2, &apArg2->m730);
            }
            else
            {
                FUN_142694bc0(apArg4, "%s: \"%s\" not found in JSON", "ConvertConsumeResponse", "consumptionDate");
                apArg3->m0 = (void*)0x2000000000005;
                return;
            }
        }
        if ((FUN_1426de750(&tmp, "consumed", &apArg2->m728, 0)) != 0)
        {
            tmp2.m0 = 0;
            tmp2.m8 = 0;
            if ((FUN_1426a0030(apArg1, "consumptionSource", &tmp2)) == 0)
            {
                FUN_1426629d0(&tmp2, &apArg2->m778);
                apArg3->m0 = 0;
            }
            else
            {
                FUN_142694bc0(apArg4, "%s: \"%s\" not found in JSON", "ConvertConsumeResponse", "consumptionSource");
                apArg3->m0 = (void*)0x2000000000005;
            }
        }
    }
}
}   // namespace f4m_1426cb300

// @f4 0x1426cb430
namespace f4m_1426cb430 {
struct InputData_1426cb430 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
};

struct ConvertPair_1426cb430 {
    uint64_t unk00; 
    uint64_t unk08; 
    void* unk10;    
    void* unk18;    
};

struct ConvertContext_1426cb430 {
    ConvertPair_1426cb430 first;  
    ConvertPair_1426cb430 second; 
};

typedef void (*ConvertCallback_1426cb430)();

extern const char DAT_1430725e0[];
extern const char DAT_142df56c0[];
extern const char DAT_142d1edac[];
extern const char DAT_14306a278[];
extern "C" char DAT_142606550;

extern "C" bool FUN_1426c8f90(ConvertPair_1426cb430* context, const char* key, ConvertCallback_1426cb430 callback, InputData_1426cb430* input, bool flag);
extern "C" bool FUN_1426de910(ConvertPair_1426cb430* context, void* value, InputData_1426cb430* input, int flag);
extern "C" int FUN_1426a0030(void* object, const char* key, ConvertPair_1426cb430* context);
extern "C" void FUN_1426c9660(ConvertPair_1426cb430* context, InputData_1426cb430* input);
extern "C" void FUN_142694bc0(void* reporter, const char* format, const char* first, const char* second);

bool FUN_1426cb430(void* object, InputData_1426cb430* input, void* value, uint64_t* result, void* reporter)
{
    ConvertContext_1426cb430 context;
    const char* convertData = DAT_1430725e0;

    context.second.unk00 = (uint64_t)convertData;
    context.first.unk00 = (uint64_t)convertData;
    context.second.unk10 = result;
    context.first.unk10 = result;
    context.second.unk08 = (uint64_t)object;
    context.first.unk08 = (uint64_t)object;
    context.second.unk18 = reporter;
    context.first.unk18 = reporter;

    if (!FUN_1426c8f90(&context.first, DAT_142df56c0, (ConvertCallback_1426cb430)&DAT_142606550, input, false))
        return false;

    if (!FUN_1426de910(&context.second, value, (InputData_1426cb430 *)(&input->unk04), 0))
        return false;

    memset(&context.first, 0, 16);
    if (FUN_1426a0030(object, DAT_142d1edac, &context.first) == 0) {
        FUN_1426c9660(&context.first, (InputData_1426cb430 *)(&input->unk08));
        return true;
    }

    FUN_142694bc0(reporter, DAT_14306a278, convertData, DAT_142d1edac);
    *result = 0x2000000000005ull;
    return false;
}
}   // namespace f4m_1426cb430

// @f4 0x1426cb540
namespace f4m_1426cb540 {
// src: Reasoned names from the text fields and their spacing.
template <size_t InlineCapacity>
struct EntitlementText
{
    char* data;
    size_t length;
    size_t capacity;
    void* allocator;
    char inlineText[InlineCapacity];
};

// src: Reasoned layout for the platform collection.
struct EntitlementPlatformIDs
{
    uint64_t* data;
    size_t count;
    size_t capacity;
    void* allocator;
    uint64_t inlineIDs[4];
};

struct EntitlementPlatforms
{
    void* data;
    size_t count;
    size_t capacity;
};

// src: JSON keys identify the members of the entitlement record.
struct Entitlement
{
    EntitlementText<64> entitlementID;
    EntitlementText<200> description;
    EntitlementText<64> categoryID;
    EntitlementText<64> publisherID;
    EntitlementText<64> productID;
    EntitlementText<64> franchiseID;
    EntitlementText<80> businessID;
    EntitlementText<240> inGameID;
    uint32_t consolidatedStatus;
    bool stackable;
    bool consumable;
    bool expired;
    EntitlementPlatformIDs platformIDs;
    EntitlementPlatforms platforms;
};

struct JsonNode;
struct ConversionLogger;

// src: Reasoned name for the parsed text passed to the string converters.
struct JsonText
{
    const char* data;
    size_t length;
};

// src: Reasoned names for the two forms of a parsed field.
union JsonField
{
    const JsonNode* node;
    JsonText text;
};

struct ConversionSource
{
    const char* name;
    const JsonNode* json;
};

// src: Reasoned name for the shared context passed to field converters.
struct EntitlementConversion
{
    union
    {
        ConversionSource source;
        JsonText text;
    };
    uint64_t* error;
    ConversionLogger* logger;

    bool FUN_1426c8f90(const char* key, void (*converter)(), uint32_t& status, bool required) const;
    bool FUN_1426de750(const char* key, bool* value, bool required) const;
    bool FUN_1426c87e0(const char* key, void (*converter)(), EntitlementPlatformIDs* ids, bool required) const;
};

void FUN_142606550();
void FUN_1426cbe20();

void FUN_142694bc0(ConversionLogger* logger, const char* format, const char* functionName, const char* key);
bool FUN_1426cb430(const JsonNode* json, EntitlementText<64>* id, const char* key, uint64_t* error,
                   ConversionLogger* logger);
int FUN_14269fb10(const JsonNode* json, const char* key, const JsonNode** child);
int FUN_1426a0030(const JsonNode* json, const char* key, JsonText* text);
void FUN_1426c97c0(const JsonText* text, EntitlementText<200>* description);
void FUN_1426c9710(const JsonText* text, EntitlementText<80>* id);
void FUN_1426c9530(const JsonText* text, EntitlementText<240>* id);
void FUN_1426c9b60(const JsonText* text, EntitlementPlatforms* platforms);

// src: Reasoned name from the diagnostic and error assignment.
static inline void ReportMissingEntitlementField(ConversionLogger* logger, const char* functionName,
                                                  const char* key, uint64_t* error)
{
    FUN_142694bc0(logger, "%s: \"%s\" not found in JSON", functionName, key);
    *error = 0x2000000000005ULL;
}

// src: String "ConvertEntitlement".
void FUN_1426cb540(const JsonNode* json, Entitlement* result, uint64_t* error, ConversionLogger* logger)
{
    if (!FUN_1426cb430(json, &result->entitlementID, "entitlementID", error, logger))
        return;

    JsonField field;
    const char* functionName = "ConvertEntitlement";
    EntitlementConversion statusConversion;
    EntitlementConversion boolConversion;
    EntitlementConversion platformIDConversion;

    statusConversion.source.json = json;
    statusConversion.source.name = functionName;
    boolConversion.source.name = functionName;
    platformIDConversion.source.name = functionName;
    statusConversion.error = error;
    statusConversion.logger = logger;
    boolConversion.source.json = json;
    boolConversion.error = error;
    boolConversion.logger = logger;
    platformIDConversion.source.json = json;
    platformIDConversion.error = error;
    platformIDConversion.logger = logger;

    if (FUN_14269fb10(json, "category", &field.node) == 0) {
        if (!FUN_1426cb430(field.node, &result->categoryID, "categoryID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "category", error);
        return;
    }

    if (FUN_14269fb10(json, "publisher", &field.node) == 0) {
        if (!FUN_1426cb430(field.node, &result->publisherID, "publisherID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "publisher", error);
        return;
    }

    if (FUN_14269fb10(json, "product", &field.node) == 0) {
        if (!FUN_1426cb430(field.node, &result->productID, "productID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "product", error);
        return;
    }

    if (FUN_14269fb10(json, "franchise", &field.node) == 0) {
        if (!FUN_1426cb430(field.node, &result->franchiseID, "franchiseID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "franchise", error);
        return;
    }

    const uint64_t success = 0;

    field.text.data = nullptr;
    field.text.length = success;
    if (FUN_1426a0030(json, "description", &field.text) == 0) {
        FUN_1426c97c0(&field.text, &result->description);
    } else {
        ReportMissingEntitlementField(logger, functionName, "description", error);
        return;
    }

    field.text.data = nullptr;
    field.text.length = success;
    if (FUN_1426a0030(json, "businessID", &field.text) == 0)
        FUN_1426c9710(&field.text, &result->businessID);

    field.text.data = nullptr;
    field.text.length = success;
    if (FUN_1426a0030(json, "inGameID", &field.text) == 0)
        FUN_1426c9530(&field.text, &result->inGameID);

    if (!statusConversion.FUN_1426c8f90("consolidatedStatus", &FUN_142606550, result->consolidatedStatus, false))
        return;
    if (!boolConversion.FUN_1426de750("stackable", &result->stackable, false))
        return;
    if (!boolConversion.FUN_1426de750("consumable", &result->consumable, false))
        return;
    if (!boolConversion.FUN_1426de750("expired", &result->expired, false))
        return;

    platformIDConversion.FUN_1426c87e0("platformIDs", &FUN_1426cbe20, &result->platformIDs, true);

    field.text.data = nullptr;
    field.text.length = success;
    if (FUN_1426a0030(json, "platforms", &field.text) == 0) {
        statusConversion.text.data = field.text.data;
        statusConversion.text.length = field.text.length;
        FUN_1426c9b60(&statusConversion.text, &result->platforms);
    }

    *error = success;
}
}   // namespace f4m_1426cb540

// @f4 0x1426cb8f0
namespace f4m_1426cb8f0 {
void FUN_1426cb430(void* object, void* data, const char* fieldName, void* source, void* context);

void FUN_1426cb8f0(void* object, void* data, void* source, void* context)
{
    FUN_1426cb430(object, data, "franchiseID", source, context);
}
}   // namespace f4m_1426cb8f0

// @f4 0x1426cbdd0
namespace f4m_1426cbdd0 {
uint64_t FUN_1426cb070();
uint64_t FUN_1426de890(uint64_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1430723f8[];
extern unsigned char DAT_1430724d8[];

uint64_t FUN_1426cbdd0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    localState1.value3 = arg3;
    localState1.value4 = arg4;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_1430723f8);
    const uint64_t callResult1 = FUN_1426cb070();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = FUN_1426de890(reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(DAT_1430724d8), arg2 + 0x728, 0);
    return callResult2;
}
}   // namespace f4m_1426cbdd0

// @f4 0x1426cbe20
namespace f4m_1426cbe20 {
extern const char DAT_142c4bb83[]; // ""

// The request: its name and arguments.
struct Request_1426cbe20
{
    const char* name;
    void*       a;
    void**      out;
    void*       d;
};

void FUN_1426de910(Request_1426cbe20* request, const char* text, void* b, void* extra);

void FUN_1426cbe20(void* a, void* b, void** out, void* d)
{
    Request_1426cbe20 request;
    request.out = out;
    *out = NULL;
    request.name = "ConvertEntitlement-PlatformId";
    request.a = a;
    request.d = d;
    FUN_1426de910(&request, DAT_142c4bb83, b, NULL);
}
}   // namespace f4m_1426cbe20

// @f4 0x1426cbe70
namespace f4m_1426cbe70 {
extern char DAT_1430723b8[];
void FUN_1426cb430(unsigned __int64, unsigned __int64, void*, unsigned __int64, unsigned __int64);

void FUN_1426cbe70(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1426cb430(auiArg0, auiArg1, DAT_1430723b8, auiArg2, auiArg3);
}
}   // namespace f4m_1426cbe70

// @f4 0x1426cbe90
namespace f4m_1426cbe90 {
void* FUN_1426cb430(void* a, void* b, const char* name, void* c, void* d);

// Calls FUN_1426cb430 for the "publisherID" field.
void* FUN_1426cbe90(void* a, void* b, void* c, void* d)
{
    return FUN_1426cb430(a, b, "publisherID", c, d);
}
}   // namespace f4m_1426cbe90

// @f4 0x1426cbeb0
namespace f4m_1426cbeb0 {
struct _1426cbeb0_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_1425c2090(_1426cbeb0_Holder* self, size_t n);
extern "C" void __fastcall FUN_1425c2130(_1426cbeb0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426cbeb0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425c2090(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426cbeb0

// @f4 0x1426cbfa0
namespace f4m_1426cbfa0 {
struct _1426cbfa0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142626b60(_1426cbfa0_Holder* self, size_t n);
extern "C" void __fastcall FUN_142626cf0(_1426cbfa0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426cbfa0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426cbfa0
