
#include "../fmt_specifiers.hpp"

using namespace ymd;

using namespace fmt::specifiers;

namespace{
// Tests - CommonSpecifier
static_assert(CommonSpecifier::from_str("<").align_kind() == Alignment::Kind::Left);
static_assert(CommonSpecifier::from_str(">").align_kind() == Alignment::Kind::Right);
static_assert(CommonSpecifier::from_str("^").align_kind() == Alignment::Kind::Center);
static_assert(CommonSpecifier::from_str("+").sign_kind() == Signment::Kind::PositiveExplicit);
static_assert(CommonSpecifier::from_str("-").sign_kind() == Signment::Kind::NegativeOnly);
static_assert(CommonSpecifier::from_str(" ").sign_kind() == Signment::Kind::Space);
static_assert(CommonSpecifier::from_str("#").alternate());
static_assert(CommonSpecifier::from_str("010").zero_padding_flag() and CommonSpecifier::from_str("010").width() == 10);
static_assert(CommonSpecifier::from_str("100").width() == 100);
static_assert(CommonSpecifier::from_str("*<").pad_char() == '*' and CommonSpecifier::from_str("*<").align_kind() == Alignment::Kind::Left);
static_assert(CommonSpecifier::from_str("*>").pad_char() == '*' and CommonSpecifier::from_str("*>").align_kind() == Alignment::Kind::Right);
static_assert(CommonSpecifier::from_str("+010").sign_kind() == Signment::Kind::PositiveExplicit and
            CommonSpecifier::from_str("+010").zero_padding_flag() and
            CommonSpecifier::from_str("+010").width() == 10);
static_assert(CommonSpecifier::from_str("*<06").zero_padding_flag());
static_assert(CommonSpecifier::from_str("*<010").zero_padding_flag());
static_assert(CommonSpecifier::from_str("*<010.6").precision() == 6);

static_assert(CommonSpecifier::from_typed_str("*<010.6e").first.precision() == 6);
static_assert(CommonSpecifier::from_typed_str("*<010.6e").second == 'e');

static_assert(CommonSpecifier::from_typed_str("*<010.16g").first.precision() == 16);
static_assert(CommonSpecifier::from_typed_str("*<010.16g").second == 'g');
}