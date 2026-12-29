#include "../venta_zustand.h"
#include <cassert>
#include <cstdint>

int main() {
  // Alle neun Kombinationen aus Ist- und Soll-Stufe, zyklisch 1 -> 2 -> 3 -> 1.
  const int erwartet[3][3] = {{0, 1, 2}, {2, 0, 1}, {1, 2, 0}};
  for (int ist = 1; ist <= 3; ++ist) {
    for (int soll = 1; soll <= 3; ++soll) {
      int n = venta::schritte(ist, soll);
      assert(n == erwartet[ist - 1][soll - 1]);
      int stufe = ist;
      for (int i = 0; i < n; ++i) stufe = venta::naechste_stufe(stufe);
      assert(stufe == soll);
    }
  }
  // Zustandsmatrix einschließlich Wassermangel und nicht beobachtbarem Wasserstand.
  venta::Anzeige a{true, false, true, false, true, true, true, false, false, false};
  assert(venta::geraet(a) == venta::Geraet::AUS);
  assert(!venta::wasser_beobachtbar(a));
  assert(venta::beobachtete_stufe(a) == 0);
  a.power_ein = true;
  for (int i = 1; i <= 3; ++i) {
    a.fan1 = i == 1;
    a.fan2 = i == 2;
    a.fan3 = i == 3;
    assert(venta::geraet(a) == venta::Geraet::EIN);
    assert(venta::wasser_beobachtbar(a));
    assert(venta::beobachtete_stufe(a) == i);
  }
  a.warn_aktiv = true;
  a.fan1 = a.fan2 = a.fan3 = false;
  assert(venta::geraet(a) == venta::Geraet::WASSERMANGEL);
  assert(venta::beobachtete_stufe(a) == 0);
  a.warn_aktiv = false;
  assert(venta::geraet(a) == venta::Geraet::UNBEKANNT); // alle LFAN aus, aber kein LOFF
  a.fan1 = a.fan2 = true;
  assert(venta::geraet(a) == venta::Geraet::UNBEKANNT); // widersprüchlich
  a.fan2 = false;
  a.fan_stabil = false;
  assert(venta::geraet(a) == venta::Geraet::UNBEKANNT); // Übergang/Blinken
  a.fan_stabil = true;
  a.warn_stabil = false;
  assert(venta::geraet(a) == venta::Geraet::UNBEKANNT);
  assert(!venta::wasser_beobachtbar(a));
  a.warn_stabil = true;
  a.power_ein = false;
  assert(venta::geraet(a) == venta::Geraet::UNBEKANNT); // Aus plus aktive Lüfter-LED
  a.fan1 = false;
  a.power_bekannt = false;
  assert(venta::geraet(a) == venta::Geraet::UNBEKANNT);

  assert(venta::schritte(0, 2) == -1);
  assert(venta::schritte(2, 0) == -1);
  assert(venta::naechste_stufe(0) == 0);

  // Keine Stufe aus bloß fehlenden LFAN1/LFAN2 ableiten; Mehrfach-LEDs sind ungültig.
  for (int maske = 0; maske < 8; ++maske) {
    int stufe = venta::stufe((maske & 1) != 0, (maske & 2) != 0, (maske & 4) != 0);
    if (maske == 1) assert(stufe == 1);
    else if (maske == 2) assert(stufe == 2);
    else if (maske == 4) assert(stufe == 3);
    else assert(stufe == 0);
  }
  assert(!venta::ruhig(2499, 0));
  assert(venta::ruhig(2500, 0));
  assert(!venta::ruhig(3010, 1000)); // wiederholte Flanken: Blinken bleibt unbekannt
  assert(venta::ruhig(3500, 1000));
  // Auch nahe am millis()-Überlauf funktioniert die Stabilitätsprüfung.
  assert(venta::ruhig(2500, UINT32_MAX - 100));
}
