#pragma once
#include <cstdint>

// Reine Zustandslogik für die Venta-LEDs. true bedeutet: Eingang ist LOW/LED aktiv.
namespace venta {
constexpr uint32_t LED_RUHE_MS = 2500;  // nach letzter LED-Flanke; typische Blinkmuster bleiben unbekannt

inline bool ruhig(uint32_t jetzt, uint32_t letzte_flanke) {
  return static_cast<uint32_t>(jetzt - letzte_flanke) >= LED_RUHE_MS;
}

// Genau eine der drei LEDs muss aktiv sein. 0 bedeutet ungültig/unbekannt.
inline int stufe(bool fan1, bool fan2, bool fan3) {
  if (fan1 && !fan2 && !fan3) return 1;
  if (!fan1 && fan2 && !fan3) return 2;
  if (!fan1 && !fan2 && fan3) return 3;
  return 0;
}

struct Anzeige {
  bool power_bekannt, power_ein;
  bool warn_bekannt, warn_aktiv, warn_stabil;
  bool fan_bekannt, fan_stabil, fan1, fan2, fan3;
};

enum class Geraet { UNBEKANNT, AUS, EIN, WASSERMANGEL };

inline bool wasser_beobachtbar(const Anzeige &a) {
  return a.power_bekannt && a.power_ein && a.warn_bekannt && a.warn_stabil;
}

inline int beobachtete_stufe(const Anzeige &a) {
  if (!wasser_beobachtbar(a) || a.warn_aktiv || !a.fan_bekannt || !a.fan_stabil) return 0;
  return stufe(a.fan1, a.fan2, a.fan3);
}

inline Geraet geraet(const Anzeige &a) {
  if (!a.power_bekannt) return Geraet::UNBEKANNT;
  if (!a.power_ein) {
    if (!a.warn_bekannt || !a.warn_stabil || !a.fan_bekannt || !a.fan_stabil ||
        a.warn_aktiv || a.fan1 || a.fan2 || a.fan3) return Geraet::UNBEKANNT;
    return Geraet::AUS;
  }
  if (!wasser_beobachtbar(a)) return Geraet::UNBEKANNT;
  if (a.warn_aktiv) return Geraet::WASSERMANGEL;
  return beobachtete_stufe(a) ? Geraet::EIN : Geraet::UNBEKANNT;
}

inline int naechste_stufe(int stufe) { return stufe >= 1 && stufe <= 3 ? stufe % 3 + 1 : 0; }

// Gültige Zustände benötigen 0, 1 oder 2 Tastendrücke, nie mehr.
inline int schritte(int von, int nach) {
  if (von < 1 || von > 3 || nach < 1 || nach > 3) return -1;
  return (nach - von + 3) % 3;
}
}  // namespace venta
