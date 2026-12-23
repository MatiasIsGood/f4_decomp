#include <algorithm>

extern int FUN_14259b780(const char*, const char*);

template <size_t N>
struct AccountText {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char inlineText[N];

    size_t capacity() const { return limit - first; }
    const char* text() const {
        return capacity() ? first : inlineText;
    }
};

struct ExternalAccount {
    AccountText<40> accountID;
    AccountText<64> externalID;
    bool operator<(const ExternalAccount& other) const {
        return FUN_14259b780(externalID.text(), other.externalID.text()) < 0;
    }
};
extern void FUN_142663bd0(ExternalAccount* first, ExternalAccount* pivot, ExternalAccount* last);
extern void FUN_142664bc0(ExternalAccount& left, ExternalAccount& right);

namespace std {
    template<> inline void _Median(ExternalAccount* first, ExternalAccount* pivot, ExternalAccount* last) {
        FUN_142663bd0(first, pivot, last);
    }
    template<> inline void iter_swap(ExternalAccount* left, ExternalAccount* right) {
        FUN_142664bc0(*left, *right);
    }
}

// src: Partition of account records returned by ExternalServiceRetrieveAccountRequest.
template std::pair<ExternalAccount*, ExternalAccount*> std::_Unguarded_partition(ExternalAccount*, ExternalAccount*);
