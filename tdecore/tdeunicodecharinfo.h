#ifndef TDEUNICODEINFO_H
#define TDEUNICODEINFO_H

#include "tdelibs_export.h"
#include "tdeunicodedata.h"

#include <tqstring.h>

class TDECORE_EXPORT TDEUnicodeCharInfo
{
    public:
        explicit TDEUnicodeCharInfo(char32_t ch);
        TDEUnicodeCharInfo(TQChar ch);

        char32_t codepoint() const;

        // Lazily looked up and cached on first call.
        const TDEUnicodeData::Category *category() const;
        const TDEUnicodeData::Subcategory *subcategory() const;

    private:
        const char32_t m_codepoint;
        mutable const TDEUnicodeData::Category *m_category;
        mutable const TDEUnicodeData::Subcategory *m_subcategory;
};

#endif // TDEUNICODEINFO_H
