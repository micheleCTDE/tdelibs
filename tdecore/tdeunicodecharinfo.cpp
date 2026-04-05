#include "tdeunicodecharinfo.h"

#include "tdeunicodedata.h"

TDEUnicodeCharInfo::TDEUnicodeCharInfo(char32_t ch)
    : m_codepoint(ch),
      m_category(nullptr),
      m_subcategory(nullptr)
{
}

TDEUnicodeCharInfo::TDEUnicodeCharInfo(TQChar ch)
    : m_codepoint(ch.unicode()),
      m_category(nullptr),
      m_subcategory(nullptr)
{
}

char32_t TDEUnicodeCharInfo::codepoint() const
{
    return m_codepoint;
}

const TDEUnicodeData::Category *TDEUnicodeCharInfo::category() const
{
    if (!m_category)
        m_category = TDEUnicodeData::instance()->findCategory(m_codepoint);
    return m_category;
}

const TDEUnicodeData::Subcategory *TDEUnicodeCharInfo::subcategory() const
{
    if (!m_subcategory)
    {
        // Reuse the cached category to avoid re-searching the category list.
        const TDEUnicodeData::Category *cat = category();
        m_subcategory = cat
            ? TDEUnicodeData::instance()->findSubcategory(cat, m_codepoint)
            : nullptr;
    }
    return m_subcategory;
}
