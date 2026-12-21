#include "pci_general/pitch_gate.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

int main() {
  auto require = [](bool ok, const char* what) { if (!ok) throw std::runtime_error(what); };
  const double thr = 0.4;
  require(pitch_gate::passes(0.5, 0.0, INFINITY, thr), "no cam_pitch yet: the carrot moves on");
  require(pitch_gate::passes(0.5, 0.0, pitch_gate::kStaleS + 0.1, thr), "a stale one: moves on");
  require(pitch_gate::passes(0.5, 0.0, NAN, thr), "an unreadable age: moves on");
  require(!pitch_gate::passes(0.5, 0.0, 0.05, thr), "a fresh one far off: the carrot waits");
  require(pitch_gate::passes(0.5, 0.3, 0.05, thr), "a fresh one within thr: moves on");
  require(!pitch_gate::passes(-0.5, 0.0, 0.05, thr), "far off upward: waits");
  std::cout << "Pitch gate tests passed\n";
}
