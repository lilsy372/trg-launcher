#pragma once

#include <string>
#include <string_view>

namespace trg::hub {

void SetLanguage(std::string_view language);
std::string Translate(std::string_view text);

}  // namespace trg::hub
