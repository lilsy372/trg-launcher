#include "localization.h"

#include <iostream>
#include <string>
#include <string_view>

namespace {

bool Expect(const char* label, const std::string& actual, std::string_view expected) {
  if (actual == expected) return true;
  std::cerr << label << ": expected \"" << expected << "\", got \"" << actual << "\"\n";
  return false;
}

}  // namespace

int main() {
  using trg::hub::SetLanguage;
  using trg::hub::Translate;
  int failures = 0;

  SetLanguage("pt-BR");
  failures += !Expect("pt-BR Play", Translate("Play"), "Jogar");
  failures += !Expect("pt-BR exact message", Translate("Please wait until the download finishes."),
                      "Aguarde o término do download.");

  SetLanguage("en");
  failures += !Expect("English Play", Translate("Play"), "Play");
  failures += !Expect("English fallback", Translate("An unknown message"), "An unknown message");

  SetLanguage("es");
  failures += !Expect("Spanish Play", Translate("Play"), "Jugar");
  failures += !Expect("Spanish dynamic message", Translate("Please wait until another process finishes."),
                      "Espera a que another process termine.");

  SetLanguage("de");
  failures += !Expect("German Play", Translate("Play"), "Spielen");
  failures += !Expect("German release notes", Translate("Version 1.2 release notes"), "Versionshinweise 1.2");

  SetLanguage("unsupported");
  failures += !Expect("unsupported language fallback", Translate("Play"), "Jogar");
  return failures == 0 ? 0 : 1;
}
